#ifndef GITCLONE_OBJECTS_COMMIT_H
#define GITCLONE_OBJECTS_COMMIT_H

#include <string>
#include <optional>
#include <chrono>

namespace mygit::objects {

class Commit {
public:
    Commit(const std::string& tree_hash, 
           const std::optional<std::string>& parent_hash,
           const std::string& author_name,
           const std::string& author_email,
           const std::string& message);

    /**
     * Serializes the commit into Git's object format:
     * commit <size>\0<content>
     */
    std::string serialize() const;

    /**
     * Generates the SHA-1 hash of the serialized commit.
     */
    std::string hash() const;
    
    // Getters for LogCommand traversal
    std::string getTreeHash() const { return tree_hash_; }
    std::optional<std::string> getParentHash() const { return parent_hash_; }
    std::string getAuthor() const { return author_name_; }
    std::string getMessage() const { return message_; }
    uint64_t getTimestamp() const { return timestamp_; }

    /**
     * Parses a raw serialized commit back into a Commit object.
     * Useful for the log command.
     */
    static std::optional<Commit> parse(const std::string& raw_content);

private:
    std::string tree_hash_;
    std::optional<std::string> parent_hash_;
    std::string author_name_;
    std::string author_email_;
    std::string message_;
    uint64_t timestamp_;
};

} // namespace mygit::objects

#endif // GITCLONE_OBJECTS_COMMIT_H
