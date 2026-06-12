#ifndef GITCLONE_COMMANDS_ADD_COMMAND_H
#define GITCLONE_COMMANDS_ADD_COMMAND_H

#include <string>
#include <filesystem>
#include "index/index_manager.h"
#include "storage/object_store.h"

namespace mygit::commands {

class AddCommand {
public:
    /**
     * Executes the 'mygit add' command for the given target.
     * Target can be a specific file or "." for all files.
     * Returns true on success, false on failure.
     */
    bool execute(const std::string& target);

private:
    index::IndexManager index_manager_;
    storage::ObjectStore object_store_;

    bool addSingleFile(const std::filesystem::path& path);
    bool addAllFiles();
    std::string normalizePath(const std::filesystem::path& path) const;
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_ADD_COMMAND_H
