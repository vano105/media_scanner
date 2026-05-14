#include "scanner.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <system_error>
#include <unordered_set>

namespace media {
namespace {

const std::unordered_set<std::string> kAudioExt = {
    ".mp3", ".wav", ".flac", ".ogg", ".oga", ".m4a", ".aac",
    ".wma", ".opus", ".aiff", ".alac", ".ape"
};
const std::unordered_set<std::string> kVideoExt = {
    ".mp4", ".m4v", ".avi", ".mkv", ".mov", ".wmv", ".flv",
    ".webm", ".mpg", ".mpeg", ".3gp", ".ts", ".mts", ".m2ts"
};
const std::unordered_set<std::string> kImageExt = {
    ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".tiff", ".tif",
    ".webp", ".svg", ".ico", ".heic", ".heif"
};

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

} // namespace

Scanner::Scanner(std::filesystem::path root) : root_(std::move(root)) {}

MediaFiles Scanner::scan() const {
    MediaFiles result;
    std::error_code ec;

    namespace fs = std::filesystem;
    fs::recursive_directory_iterator it(
        root_,
        fs::directory_options::skip_permission_denied,
        ec);

    if (ec) {
        std::cerr << "[scanner] cannot open " << root_
                  << ": " << ec.message() << std::endl;
        return result;
    }

    const fs::recursive_directory_iterator end;
    for (; it != end; it.increment(ec)) {
        if (ec) {
            std::cerr << "[scanner] iteration warning: "
                      << ec.message() << std::endl;
            ec.clear();
            continue;
        }

        const auto& entry = *it;

        std::error_code st_ec;
        if (!entry.is_regular_file(st_ec) || st_ec) {
            continue;
        }

        const auto& path = entry.path();
        std::string ext = toLower(path.extension().string());
        if (ext.empty()) continue;

        std::error_code rel_ec;
        fs::path rel = fs::relative(path, root_, rel_ec);
        std::string name = rel_ec ? path.filename().string()
                                  : rel.generic_string();

        if (kAudioExt.count(ext)) {
            result.audio.push_back(std::move(name));
        } else if (kVideoExt.count(ext)) {
            result.video.push_back(std::move(name));
        } else if (kImageExt.count(ext)) {
            result.images.push_back(std::move(name));
        }
    }

    std::sort(result.audio.begin(),  result.audio.end());
    std::sort(result.video.begin(),  result.video.end());
    std::sort(result.images.begin(), result.images.end());

    return result;
}

} // namespace media