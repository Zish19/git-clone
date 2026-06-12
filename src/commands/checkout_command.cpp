#include "commands/checkout_command.h"
#include "repository/head_resolver.h"
#include "index/index_manager.h"
#include "objects/commit.h"
#include "objects/tree.h"
#include "objects/blob.h"
#include "hashing/sha1.h"
#include "utils/file_utils.h"

#include <iostream>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>

namespace mygit::commands {

bool CheckoutCommand::execute(const std::string& branch_name) {
    repository::HeadResolver head_resolver;
    std::string current_ref = head_resolver.getCurrentRef();
    std::string expected_ref = "refs/heads/" + branch_name;

    if (current_ref == expected_ref) {
        std::cout << "Already on '" << branch_name << "'\n";
        return true;
    }

    std::filesystem::path branch_path = std::filesystem::path(".git") / "refs" / "heads" / branch_name;
    if (!std::filesystem::exists(branch_path)) {
        std::cerr << "Error: Branch does not exist.\n";
        return false;
    }

    auto branch_commit_hash_opt = utils::readFile(branch_path);
    if (!branch_commit_hash_opt || branch_commit_hash_opt.value().empty()) {
        std::cerr << "fatal: branch is empty.\n";
        return false;
    }
    std::string branch_commit_hash = branch_commit_hash_opt.value();
    branch_commit_hash.erase(branch_commit_hash.find_last_not_of(" \n\r\t") + 1);

    // Load Index to check working tree changes
    index::IndexManager index_manager;
    index_manager.load();
    const auto& current_entries = index_manager.getEntries();

    std::unordered_map<std::string, std::string> current_tree_files;
    for (const auto& entry : current_entries) {
        current_tree_files[entry.filepath] = entry.hash;
    }

    // Load Target Commit and Tree
    std::filesystem::path commit_path = std::filesystem::path(".git") / "objects" / branch_commit_hash.substr(0, 2) / branch_commit_hash.substr(2);
    auto commit_content_opt = utils::readFile(commit_path);
    if (!commit_content_opt) {
        std::cerr << "fatal: could not read commit object.\n";
        return false;
    }

    auto commit = objects::Commit::parse(commit_content_opt.value());
    if (!commit) return false;

    std::string target_tree_hash = commit->getTreeHash();
    std::filesystem::path tree_path = std::filesystem::path(".git") / "objects" / target_tree_hash.substr(0, 2) / target_tree_hash.substr(2);
    auto tree_content_opt = utils::readFile(tree_path);
    if (!tree_content_opt) return false;

    auto tree = objects::Tree::parse(tree_content_opt.value());
    if (!tree) return false;

    std::unordered_map<std::string, std::string> target_tree_files;
    for (const auto& entry : tree->getEntries()) {
        target_tree_files[entry.filepath] = entry.hash;
    }

    // Safety Validation 1: Check for uncommitted modifications in tracked files
    for (const auto& [filepath, hash] : current_tree_files) {
        if (std::filesystem::exists(filepath)) {
            auto disk_content_opt = utils::readFile(filepath);
            if (disk_content_opt) {
                objects::Blob disk_blob(disk_content_opt.value());
                if (disk_blob.hash() != hash) {
                    std::cerr << "Error: Uncommitted changes detected.\nCommit or stash before checkout.\n";
                    return false;
                }
            }
        }
    }

    // Safety Validation 2: Check for untracked files being overwritten
    for (const auto& [target_filepath, _] : target_tree_files) {
        if (std::filesystem::exists(target_filepath) && current_tree_files.find(target_filepath) == current_tree_files.end()) {
            std::cerr << "Error: Untracked files would be overwritten by checkout.\n";
            return false;
        }
    }

    // Restore working directory
    // 1. Delete obsolete files (in current index but NOT in target tree)
    for (const auto& [filepath, _] : current_tree_files) {
        if (target_tree_files.find(filepath) == target_tree_files.end()) {
            std::filesystem::remove(filepath);
        }
    }

    // 2. Write new files
    for (const auto& [filepath, hash] : target_tree_files) {
        // Skip writing if it's already exactly the same in index and on disk
        if (current_tree_files.count(filepath) && current_tree_files[filepath] == hash && std::filesystem::exists(filepath)) {
            continue;
        }

        std::filesystem::path object_path = std::filesystem::path(".git") / "objects" / hash.substr(0, 2) / hash.substr(2);
        auto blob_content_opt = utils::readFile(object_path);
        if (blob_content_opt) {
            auto raw_content_opt = objects::Blob::parse(blob_content_opt.value());
            if (raw_content_opt) {
                std::filesystem::path fp(filepath);
                if (fp.has_parent_path()) {
                    std::filesystem::create_directories(fp.parent_path());
                }
                utils::writeBinaryFile(filepath, raw_content_opt.value());
            }
        }
    }

    // 3. Rewrite Index (clear existing and rewrite based on target tree)
    // For MVP, we will directly rewrite .git/index file manually since IndexManager 
    // does not expose clear() and add() directly.
    std::string index_content;
    for (const auto& entry : tree->getEntries()) {
        uintmax_t size = 0;
        if (std::filesystem::exists(entry.filepath)) {
            size = std::filesystem::file_size(entry.filepath);
        }
        index_content += entry.filepath + "|" + entry.hash + "|" + std::to_string(size) + "\n";
    }
    utils::writeBinaryFile(std::filesystem::path(".git") / "index", index_content);

    // 4. Update HEAD
    std::string head_content = "ref: " + expected_ref + "\n";
    utils::writeBinaryFile(std::filesystem::path(".git") / "HEAD", head_content);

    std::cout << "Switched to branch '" << branch_name << "'\n";
    return true;
}

} // namespace mygit::commands
