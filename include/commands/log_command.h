#ifndef GITCLONE_COMMANDS_LOG_COMMAND_H
#define GITCLONE_COMMANDS_LOG_COMMAND_H

namespace mygit::commands {

class LogCommand {
public:
    /**
     * Executes the 'mygit log' command.
     * Returns true on success, false on failure.
     */
    bool execute();
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_LOG_COMMAND_H
