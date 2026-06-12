#ifndef GITCLONE_OBJECTS_TREE_H
#define GITCLONE_OBJECTS_TREE_H

#include "index/index_manager.h"
#include <string>
#include <vector>
#include <optional>

namespace mygit::objects {

class Tree {
public:
    /**
     * Initializes a tree object with the given index entries.
     */
    explicit Tree(const std::vector<index::IndexEntry>& entries);

    /**
     * Serializes the tree content into Git's object format:
     * tree <size>\0<content>
     * where content is a sorted list of entries:
     * 100644 filepath <hash>\n
     */
    std::string serialize() const;

    /**
     * Generates the SHA-1 hash of the serialized tree.
     */
    std::string hash() const;

    /**
     * Parses a raw serialized tree back into a Tree object.
     */
    static std::optional<Tree> parse(const std::string& raw_content);

    /**
     * Gets the parsed entries.
     */
    const std::vector<index::IndexEntry>& getEntries() const { return entries_; }

private:
    std::vector<index::IndexEntry> entries_;
};

} // namespace mygit::objects

#endif // GITCLONE_OBJECTS_TREE_H
