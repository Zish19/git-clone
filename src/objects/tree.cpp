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

std::optional<Tree> Tree::parse(const std::string& raw_content) {
    size_t null_pos = raw_content.find('\0');
    if (null_pos == std::string::npos) return std::nullopt;

    std::string content = raw_content.substr(null_pos + 1);
    std::istringstream stream(content);
    std::string line;
    std::vector<index::IndexEntry> entries;

    while (std::getline(stream, line)) {
        if (line.empty()) continue;
        // Format: 100644 filepath hash
        size_t first_space = line.find(' ');
        if (first_space == std::string::npos) continue;
        
        size_t last_space = line.find_last_of(' ');
        if (last_space == std::string::npos || last_space == first_space) continue;

        std::string filepath = line.substr(first_space + 1, last_space - first_space - 1);
        std::string hash = line.substr(last_space + 1);
        
        // MVP: size is unknown from tree, defaulting to 0. 
        // Real git gets size from the blob itself.
        entries.push_back({filepath, hash, 0});
    }

    return Tree(entries);
}

} // namespace mygit::objects
