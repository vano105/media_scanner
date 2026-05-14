#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace media {

struct MediaFiles {
    std::vector<std::string> audio;
    std::vector<std::string> video;
    std::vector<std::string> images;
};

class Scanner {
public:
    explicit Scanner(std::filesystem::path root);
    MediaFiles scan() const;

private:
    std::filesystem::path root_;
};

} // namespace media