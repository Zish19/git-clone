#ifndef GITCLONE_COMMANDS_STATUS_COMMAND_H
#define GITCLONE_COMMANDS_STATUS_COMMAND_H

namespace mygit::commands {

class StatusCommand {
public:
    /**
     * Executes the 'mygit status' command.
     * Returns true on success, false on failure.
     */
    bool execute();
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_STATUS_COMMAND_H
