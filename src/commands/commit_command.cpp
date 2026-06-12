#include "commands/commit_command.h"
#include "index/index_manager.h"
#include "objects/tree.h"
#include "objects/commit.h"
#include "storage/object_store.h"
#include "repository/head_resolver.h"
#include "utils/file_utils.h"

#include <iostream>

namespace mygit::commands {

bool CommitCommand::execute(const std::string& message) {
    if (message.empty()) {
        std::cerr << "Aborting commit due to empty commit message.\n";
        return false;
    }

    index::IndexManager index_manager;
    if (!index_manager.load()) {
        std::cerr << "Failed to load index.\n";
        return false;
    }

    const auto& entries = index_manager.getEntries();
    if (entries.empty()) {
        std::cout << "Nothing to commit.\n";
        return false;
    }

    // 1. Create and store Tree object
    objects::Tree tree(entries);
    std::string tree_hash = tree.hash();
    
    storage::ObjectStore store;
    if (!store.store(tree_hash, tree.serialize())) {
        std::cerr << "Failed to store tree object.\n";
        return false;
    }

    // 2. Resolve parent commit
    repository::HeadResolver head_resolver;
    std::optional<std::string> parent_hash = head_resolver.getCurrentCommit();

    // 3. Validation: Clean working tree
    if (parent_hash) {
        // We need to read the parent commit to get its tree hash
        std::filesystem::path parent_path = std::filesystem::path(".git") / "objects" / parent_hash->substr(0, 2) / parent_hash->substr(2);
        auto parent_content_opt = utils::readFile(parent_path);
        if (parent_content_opt) {
            auto parent_commit = objects::Commit::parse(parent_content_opt.value());
            if (parent_commit && parent_commit->getTreeHash() == tree_hash) {
                std::cout << "Nothing to commit, working tree clean.\n";
                return true; // Not an error, just nothing to do
            }
        }
    }

    // 4. Create and store Commit object
    std::string author_name = "Shivam";
    std::string author_email = "shiv@example.com";
    
    objects::Commit commit(tree_hash, parent_hash, author_name, author_email, message);
    std::string commit_hash = commit.hash();

    if (!store.store(commit_hash, commit.serialize())) {
        std::cerr << "Failed to store commit object.\n";
        return false;
    }

    // 5. Update active ref
    if (!head_resolver.updateRef(commit_hash)) {
        std::cerr << "Failed to update branch reference.\n";
        return false;
    }

    std::cout << "[" << head_resolver.getCurrentRef() << " " << commit_hash.substr(0, 7) << "] " << message << "\n";
    return true;
}

} // namespace mygit::commands
