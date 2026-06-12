#include "objects/commit.h"
#include "hashing/sha1.h"
#include <sstream>
#include <vector>

namespace mygit::objects {

Commit::Commit(const std::string& tree_hash, 
               const std::optional<std::string>& parent_hash,
               const std::string& author_name,
               const std::string& author_email,
               const std::string& message)
    : tree_hash_(tree_hash), 
      parent_hash_(parent_hash), 
      author_name_(author_name), 
      author_email_(author_email), 
      message_(message) {
    
    auto now = std::chrono::system_clock::now();
    timestamp_ = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();
}

std::string Commit::serialize() const {
    std::ostringstream content_stream;
    
    content_stream << "tree " << tree_hash_ << "\n";
    if (parent_hash_) {
        content_stream << "parent " << parent_hash_.value() << "\n";
    }
    
    content_stream << "author " << author_name_ << " <" << author_email_ << "> " << timestamp_ << "\n";
    content_stream << "committer " << author_name_ << " <" << author_email_ << "> " << timestamp_ << "\n";
    content_stream << "\n" << message_ << "\n";

    std::string content = content_stream.str();
    std::string header = "commit " + std::to_string(content.size());
    header.push_back('\0');
    
    return header + content;
}

std::string Commit::hash() const {
    std::string serialized = serialize();
    return hashing::SHA1Hasher::hash(serialized);
}

std::optional<Commit> Commit::parse(const std::string& raw_content) {
    // Strip the "commit <size>\0" header
    size_t null_pos = raw_content.find('\0');
    if (null_pos == std::string::npos) return std::nullopt;
    
    std::string content = raw_content.substr(null_pos + 1);
    std::istringstream stream(content);
    std::string line;
    
    std::string tree_hash;
    std::optional<std::string> parent_hash = std::nullopt;
    std::string author_name;
    std::string author_email;
    uint64_t timestamp = 0;
    std::string message;
    
    bool reading_message = false;
    std::ostringstream msg_stream;

    while (std::getline(stream, line)) {
        if (reading_message) {
            msg_stream << line << "\n";
            continue;
        }

        if (line.empty()) {
            reading_message = true;
            continue;
        }

        if (line.starts_with("tree ")) {
            tree_hash = line.substr(5);
        } else if (line.starts_with("parent ")) {
            parent_hash = line.substr(7);
        } else if (line.starts_with("author ")) {
            // Simplified parsing for MVP: author Shivam <email> 12345
            std::string author_info = line.substr(7);
            size_t lt_pos = author_info.find('<');
            size_t gt_pos = author_info.find('>');
            if (lt_pos != std::string::npos && gt_pos != std::string::npos) {
                author_name = author_info.substr(0, lt_pos - 1);
                author_email = author_info.substr(lt_pos + 1, gt_pos - lt_pos - 1);
                std::string ts_str = author_info.substr(gt_pos + 2);
                try {
                    timestamp = std::stoull(ts_str);
                } catch(...) {}
            }
        }
    }
    
    // Trim trailing newline from message
    message = msg_stream.str();
    if (!message.empty() && message.back() == '\n') {
        message.pop_back();
    }

    Commit c(tree_hash, parent_hash, author_name, author_email, message);
    c.timestamp_ = timestamp; // Override with parsed timestamp
    return c;
}

} // namespace mygit::objects
