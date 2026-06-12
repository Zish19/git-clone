#ifndef GITCLONE_COMMANDS_CHECKOUT_COMMAND_H
#define GITCLONE_COMMANDS_CHECKOUT_COMMAND_H

#include <string>

namespace mygit::commands {

class CheckoutCommand {
public:
    /**
     * Executes the 'mygit checkout <branch>' command.
     * Returns true on success, false on failure.
     */
    bool execute(const std::string& branch_name);
};

} // namespace mygit::commands

#endif // GITCLONE_COMMANDS_CHECKOUT_COMMAND_H
