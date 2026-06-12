#include "objects/blob.h"
#include "hashing/sha1.h"

namespace mygit::objects {

Blob::Blob(const std::string& content) : content_(content) {}

std::string Blob::serialize() const {
    std::string header = "blob " + std::to_string(content_.size());
    header.push_back('\0');
    return header + content_;
}

std::string Blob::hash() const {
    std::string serialized = serialize();
    return hashing::SHA1Hasher::hash(serialized);
}

std::optional<std::string> Blob::parse(const std::string& raw_content) {
    size_t null_pos = raw_content.find('\0');
    if (null_pos == std::string::npos) return std::nullopt;

    return raw_content.substr(null_pos + 1);
}

} // namespace mygit::objects
