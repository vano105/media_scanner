#include "json_writer.hpp"
#include "scanner.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>

namespace {

std::atomic<bool> g_stop{false};

void onSignal(int) { g_stop.store(true); }

struct Options {
    std::filesystem::path path;
    std::chrono::seconds interval{10};
    std::filesystem::path output;
};

void printUsage(const char* prog) {
    std::cout <<
        "Usage: " << prog << " [options]\n"
        "\n"
        "Options:\n"
        "  -p, --path PATH       directory to scan (default: $HOME)\n"
        "  -i, --interval SEC    scan interval in seconds (default: 10)\n"
        "  -o, --output FILE     output JSON file\n"
        "                        (default: <PATH>/.media_files)\n"
        "  -h, --help            show this help and exit\n";
}

std::filesystem::path defaultHome() {
    if (const char* h = std::getenv("HOME")) return h;
    return std::filesystem::current_path();
}

Options parseArgs(int argc, char** argv) {
    Options o;
    o.path = defaultHome();

    auto need = [&](int& i, const char* name) -> std::string {
        if (i + 1 >= argc) {
            std::cerr << "error: option " << name
                      << " requires an argument\n";
            std::exit(2);
        }
        return argv[++i];
    };

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "-h" || a == "--help") {
            printUsage(argv[0]);
            std::exit(0);
        } else if (a == "-p" || a == "--path") {
            o.path = need(i, "--path");
        } else if (a == "-i" || a == "--interval") {
            try {
                o.interval = std::chrono::seconds(std::stoll(need(i, "--interval")));
            } catch (...) {
                std::cerr << "error: --interval expects an integer\n";
                std::exit(2);
            }
            if (o.interval.count() <= 0) {
                std::cerr << "error: --interval must be positive\n";
                std::exit(2);
            }
        } else if (a == "-o" || a == "--output") {
            o.output = need(i, "--output");
        } else {
            std::cerr << "error: unknown option: " << a << "\n";
            printUsage(argv[0]);
            std::exit(2);
        }
    }

    if (o.output.empty()) o.output = o.path / ".media_files";
    return o;
}

void writeAtomic(const std::filesystem::path& dst, const std::string& content) {
    auto tmp = dst;
    tmp += ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) {
            std::cerr << "[main] cannot open " << tmp << " for writing\n";
            return;
        }
        out.write(content.data(), static_cast<std::streamsize>(content.size()));
    }
    std::error_code ec;
    std::filesystem::rename(tmp, dst, ec);
    if (ec) {
        std::cerr << "[main] rename " << tmp << " -> " << dst
                  << " failed: " << ec.message() << "\n";
        std::filesystem::remove(tmp, ec);
    }
}

void waitInterruptible(std::chrono::seconds total) {
    using namespace std::chrono;
    const auto deadline = steady_clock::now() + total;
    while (!g_stop.load() && steady_clock::now() < deadline) {
        std::this_thread::sleep_for(milliseconds(200));
    }
}

} // namespace

int main(int argc, char** argv) {
    const Options opts = parseArgs(argc, argv);

    std::signal(SIGINT,  onSignal);
    std::signal(SIGTERM, onSignal);

    std::error_code ec;
    if (!std::filesystem::is_directory(opts.path, ec)) {
        std::cerr << "error: '" << opts.path.string()
                  << "' is not a directory\n";
        return 1;
    }

    media::Scanner scanner(opts.path);

    std::cout << "Scanning '" << opts.path.string()
              << "' every " << opts.interval.count() << "s"
              << "; output: " << opts.output.string()
              << ".\nPress Ctrl+C to stop.\n";

    while (!g_stop.load()) {
        try {
            auto files = scanner.scan();
            std::string json = media::toJson(files);
            writeAtomic(opts.output, json);
        } catch (const std::exception& e) {
            std::cerr << "[main] scan iteration failed: " << e.what() << "\n";
        }
        waitInterruptible(opts.interval);
    }

    std::cout << "Stopped.\n";
    return 0;
}