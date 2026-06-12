#include "cli/command_parser.h"

int main(int argc, char* argv[]) {
    mygit::cli::CommandParser parser(argc, argv);
    
    if (parser.execute()) {
        return 0; // Success
    } else {
        return 1; // Error or invalid usage
    }
}
