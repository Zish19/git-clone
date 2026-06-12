#ifndef GITCLONE_CLI_COMMAND_PARSER_H
#define GITCLONE_CLI_COMMAND_PARSER_H

#include <vector>
#include <string>

namespace mygit::cli {

class CommandParser {
public:
    explicit CommandParser(int argc, char* argv[]);

    /**
     * Parses the command line arguments and dispatches to the correct handler.
     * Returns true if execution succeeded, false otherwise.
     */
    bool execute();

private:
    std::vector<std::string> args_;

    bool handleInit();
    bool handleHashObject();
    bool handleAdd();
    bool handleCommit();
    bool handleLog();
    bool handleBranch();
    bool handleCheckout();
    bool handleStatus();
    void printUsage() const;
};

} // namespace mygit::cli

#endif // GITCLONE_CLI_COMMAND_PARSER_H
