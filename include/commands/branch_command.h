#ifndef GITCLONE_COMMANDS_BRANCH_COMMAND_H
#define GITCLONE_COMMANDS_BRANCH_COMMAND_H

#include <string>
#include <optional>

namespace mygit::commands {

class BranchCommand {
public:
    /**
     * Executes the 'mygit branch' command.
     * If branch_name is provided, creates a new branch.
     * If branch_name is empty, lists all branches.
     * Returns true on success, false on failure.
     */
    bool execute(const std::optional<std::string>& branch_name);

private:
    bool createBranch(const std::string& branch_name);
    bool listBranches();
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_BRANCH_COMMAND_H
