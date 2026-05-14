#include "json_writer.hpp"

#include <cstdio>
#include <sstream>

namespace media {
namespace {

std::string escape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 2);
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b";  break;
            case '\f': out += "\\f";  break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x",
                                  static_cast<unsigned char>(c));
                    out += buf;
                } else {
                    out += c;
                }
        }
    }
    return out;
}

void writeArray(std::ostringstream& os,
                const std::vector<std::string>& items) {
    if (items.empty()) {
        os << "[]";
        return;
    }
    os << "[\n";
    for (size_t i = 0; i < items.size(); ++i) {
        os << "    \"" << escape(items[i]) << "\"";
        if (i + 1 < items.size()) os << ",";
        os << "\n";
    }
    os << "  ]";
}

} // namespace

std::string toJson(const MediaFiles& files) {
    std::ostringstream os;
    os << "{\n";
    os << "  \"audio\": ";  writeArray(os, files.audio);  os << ",\n";
    os << "  \"video\": ";  writeArray(os, files.video);  os << ",\n";
    os << "  \"images\": "; writeArray(os, files.images); os << "\n";
    os << "}\n";
    return os.str();
}

} // namespace media