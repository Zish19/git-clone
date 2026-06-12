#ifndef GITCLONE_COMMANDS_COMMIT_COMMAND_H
#define GITCLONE_COMMANDS_COMMIT_COMMAND_H

#include <string>

namespace mygit::commands {

class CommitCommand {
public:
    /**
     * Executes the 'mygit commit -m <message>' command.
     * Returns true on success, false on failure.
     */
    bool execute(const std::string& message);
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_COMMIT_COMMAND_H
