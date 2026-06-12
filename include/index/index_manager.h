#ifndef GITCLONE_INDEX_INDEX_MANAGER_H
#define GITCLONE_INDEX_INDEX_MANAGER_H

#include <string>
#include <vector>
#include <optional>

namespace mygit::index {

struct IndexEntry {
    std::string filepath;
    std::string hash;
    uintmax_t size;
};

class IndexManager {
public:
    IndexManager();

    /**
     * Loads the current .git/index file into memory.
     * Returns true if loaded successfully (or if it doesn't exist yet).
     */
    bool load();

    /**
     * Saves the current entries to the .git/index file.
     * Returns true on success.
     */
    bool save() const;

    /**
     * Adds a new entry or updates an existing one.
     */
    void addEntry(const std::string& filepath, const std::string& hash, uintmax_t size);

    /**
     * Checks if a file is already tracked.
     */
    bool contains(const std::string& filepath) const;

    /**
     * Retrieves the hash of a tracked file.
     */
    std::optional<std::string> getHash(const std::string& filepath) const;

    /**
     * Returns all index entries.
     */
    const std::vector<IndexEntry>& getEntries() const { return entries_; }

private:
    std::vector<IndexEntry> entries_;
};

} // namespace mygit::index

#endif // GITCLONE_INDEX_INDEX_MANAGER_H
