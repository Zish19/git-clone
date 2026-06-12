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

} // namespace mygit::objects
