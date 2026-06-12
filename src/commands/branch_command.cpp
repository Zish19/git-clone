#include "commands/branch_command.h"
#include "repository/head_resolver.h"
#include "utils/file_utils.h"

#include <iostream>
#include <filesystem>

namespace mygit::commands {

bool BranchCommand::execute(const std::optional<std::string>& branch_name) {
    if (branch_name.has_value()) {
        return createBranch(branch_name.value());
    } else {
        return listBranches();
    }
}

bool BranchCommand::createBranch(const std::string& branch_name) {
    repository::HeadResolver head_resolver;
    auto current_commit_opt = head_resolver.getCurrentCommit();

    if (!current_commit_opt) {
        std::cerr << "fatal: not a valid object name: 'HEAD'\n";
        return false;
    }

    std::filesystem::path branch_path = std::filesystem::path(".git") / "refs" / "heads" / branch_name;
    
    if (std::filesystem::exists(branch_path)) {
        std::cerr << "fatal: A branch named '" << branch_name << "' already exists.\n";
        return false;
    }

    if (!utils::writeBinaryFile(branch_path, current_commit_opt.value() + "\n")) {
        std::cerr << "fatal: failed to write branch reference.\n";
        return false;
    }

    return true;
}

bool BranchCommand::listBranches() {
    repository::HeadResolver head_resolver;
    std::string current_ref = head_resolver.getCurrentRef();
    
    std::string active_branch;
    if (current_ref.starts_with("refs/heads/")) {
        active_branch = current_ref.substr(11);
    }

    std::filesystem::path heads_dir = std::filesystem::path(".git") / "refs" / "heads";
    
    if (!std::filesystem::exists(heads_dir)) {
        return true;
    }

    for (const auto& entry : std::filesystem::directory_iterator(heads_dir)) {
        if (entry.is_regular_file()) {
            std::string branch_name = entry.path().filename().string();
            if (branch_name == active_branch) {
                std::cout << "* " << branch_name << "\n";
            } else {
                std::cout << "  " << branch_name << "\n";
            }
        }
    }

    if (head_resolver.isDetached()) {
        std::cout << "* (HEAD detached at " << current_ref.substr(0, 7) << ")\n";
    }

    return true;
}

} // namespace mygit::commands
