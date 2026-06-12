#include "cli/command_parser.h"
#include "repository/repository.h"
#include "objects/blob.h"
#include "storage/object_store.h"
#include "utils/file_utils.h"
#include "commands/add_command.h"
#include "commands/commit_command.h"
#include "commands/log_command.h"
#include "commands/branch_command.h"
#include "commands/checkout_command.h"
#include "commands/status_command.h"

#include <iostream>

namespace mygit::cli {

CommandParser::CommandParser(int argc, char* argv[]) {
    for (int i = 1; i < argc; ++i) {
        args_.push_back(argv[i]);
    }
}

bool CommandParser::execute() {
    if (args_.empty()) {
        printUsage();
        return false;
    }

    const std::string& command = args_[0];

    if (command == "init") {
        return handleInit();
    } else if (command == "hash-object") {
        return handleHashObject();
    } else if (command == "add") {
        return handleAdd();
    } else if (command == "commit") {
        return handleCommit();
    } else if (command == "log") {
        return handleLog();
    } else if (command == "branch") {
        return handleBranch();
    } else if (command == "checkout") {
        return handleCheckout();
    } else if (command == "status") {
        return handleStatus();
    } else {
        std::cerr << "Unknown command: " << command << "\n";
        printUsage();
        return false;
    }
}

bool CommandParser::handleInit() {
    repository::Repository repo;
    if (repo.init()) {
        std::cout << "Initialized empty GitClone++ repository" << std::endl;
        return true;
    }
    return false;
}

bool CommandParser::handleHashObject() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    if (args_.size() < 2) {
        std::cerr << "Error: hash-object requires a file path.\n";
        printUsage();
        return false;
    }

    const std::string& file_path = args_[1];

    auto content = utils::readFile(file_path);
    if (!content) {
        std::cerr << "Error: Could not read file: " << file_path << "\n";
        return false;
    }

    objects::Blob blob(content.value());
    storage::ObjectStore store;

    if (store.store(blob)) {
        std::cout << "Stored blob\n";
        std::cout << "SHA1: " << blob.hash() << std::endl;
        return true;
    } else {
        std::cerr << "Error: Failed to store object.\n";
        return false;
    }
}

bool CommandParser::handleAdd() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    if (args_.size() < 2) {
        std::cerr << "Error: add requires a file path or '.'.\n";
        printUsage();
        return false;
    }

    const std::string& target = args_[1];
    commands::AddCommand add_cmd;
    return add_cmd.execute(target);
}

bool CommandParser::handleCommit() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    if (args_.size() < 3 || args_[1] != "-m") {
        std::cerr << "Error: commit requires a message.\nUsage: mygit commit -m \"<message>\"\n";
        return false;
    }

    const std::string& message = args_[2];
    commands::CommitCommand commit_cmd;
    return commit_cmd.execute(message);
}

bool CommandParser::handleLog() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    commands::LogCommand log_cmd;
    return log_cmd.execute();
}

bool CommandParser::handleBranch() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    commands::BranchCommand branch_cmd;
    if (args_.size() >= 3) {
        return branch_cmd.execute(args_[2]); // branch name
    } else {
        return branch_cmd.execute(std::nullopt); // list branches
    }
}

bool CommandParser::handleCheckout() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    if (args_.size() < 3) {
        std::cerr << "Error: checkout requires a branch name.\nUsage: mygit checkout <branch>\n";
        return false;
    }

    const std::string& branch_name = args_[2];
    commands::CheckoutCommand checkout_cmd;
    return checkout_cmd.execute(branch_name);
}

bool CommandParser::handleStatus() {
    repository::Repository repo;
    if (!repo.exists()) {
        std::cerr << "Error: Not a GitClone++ repository.\nRun `mygit init` first.\n";
        return false;
    }

    commands::StatusCommand status_cmd;
    return status_cmd.execute();
}

void CommandParser::printUsage() const {
    std::cout << "Usage:\n"
              << "  mygit init\n"
              << "  mygit hash-object <file>\n"
              << "  mygit add <file|.>\n"
              << "  mygit commit -m \"<message>\"\n"
              << "  mygit log\n"
              << "  mygit branch [<name>]\n"
              << "  mygit checkout <branch>\n"
              << "  mygit status\n";
}

} // namespace mygit::cli
