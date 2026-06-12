#include "objects/tree.h"
#include "hashing/sha1.h"
#include <algorithm>
#include <sstream>

namespace mygit::objects {

Tree::Tree(const std::vector<index::IndexEntry>& entries) : entries_(entries) {
    // Sort lexicographically by filepath to ensure deterministic hashes
    std::sort(entries_.begin(), entries_.end(),
              [](const index::IndexEntry& a, const index::IndexEntry& b) {
                  return a.filepath < b.filepath;
              });
}

std::string Tree::serialize() const {
    std::ostringstream content_stream;
    for (const auto& entry : entries_) {
        // Simplified tree format: 100644 filepath <hash>\n
        // Real Git stores the hash as 20 bytes of raw binary, but we use the hex string for MVP simplicity.
        content_stream << "100644 " << entry.filepath << " " << entry.hash << "\n";
    }

    std::string content = content_stream.str();
    std::string header = "tree " + std::to_string(content.size());
    header.push_back('\0');
    
    return header + content;
}

std::string Tree::hash() const {
    std::string serialized = serialize();
    return hashing::SHA1Hasher::hash(serialized);
}

} // namespace mygit::objects
