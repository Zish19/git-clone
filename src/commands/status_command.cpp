#include "commands/status_command.h"
#include "repository/head_resolver.h"
#include "index/index_manager.h"
#include "objects/commit.h"
#include "objects/tree.h"
#include "objects/blob.h"
#include "utils/file_utils.h"

#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

namespace mygit::commands {

bool StatusCommand::execute() {
    // 1. Resolve HEAD and print header
    repository::HeadResolver head_resolver;
    std::string current_ref = head_resolver.getCurrentRef();
    
    if (head_resolver.isDetached()) {
        std::cout << "HEAD detached at " << current_ref.substr(0, 7) << "\n\n";
    } else {
        std::string branch_name = current_ref.starts_with("refs/heads/") ? current_ref.substr(11) : current_ref;
        std::cout << "On branch " << branch_name << "\n\n";
    }

    // 2. Load Index
    index::IndexManager index_manager;
    index_manager.load();
    const auto& index_entries = index_manager.getEntries();
    
    std::unordered_map<std::string, index::IndexEntry> index_map;
    std::unordered_set<std::string> tracked_paths;
    for (const auto& entry : index_entries) {
        index_map[entry.filepath] = entry;
        tracked_paths.insert(entry.filepath);
    }

    // 3. Load HEAD Tree (if exists)
    std::unordered_map<std::string, std::string> head_tree_map;
    auto current_commit_opt = head_resolver.getCurrentCommit();
    if (current_commit_opt) {
        std::string commit_hash = current_commit_opt.value();
        std::filesystem::path commit_path = std::filesystem::path(".git") / "objects" / commit_hash.substr(0, 2) / commit_hash.substr(2);
        auto commit_content = utils::readFile(commit_path);
        if (commit_content) {
            auto commit = objects::Commit::parse(commit_content.value());
            if (commit) {
                std::string tree_hash = commit->getTreeHash();
                std::filesystem::path tree_path = std::filesystem::path(".git") / "objects" / tree_hash.substr(0, 2) / tree_hash.substr(2);
                auto tree_content = utils::readFile(tree_path);
                if (tree_content) {
                    auto tree = objects::Tree::parse(tree_content.value());
                    if (tree) {
                        for (const auto& entry : tree->getEntries()) {
                            head_tree_map[entry.filepath] = entry.hash;
                        }
                    }
                }
            }
        }
    }

    // 4. Classify Files
    std::vector<std::string> staged_modified;
    std::vector<std::string> staged_deleted;
    std::vector<std::string> staged_new;
    
    std::vector<std::string> modified_not_staged;
    std::vector<std::string> deleted_not_staged;
    
    std::vector<std::string> untracked;

    // Staged Changes (Compare Index vs HEAD Tree)
    for (const auto& [filepath, entry] : index_map) {
        if (head_tree_map.find(filepath) == head_tree_map.end()) {
            staged_new.push_back(filepath);
        } else if (head_tree_map[filepath] != entry.hash) {
            staged_modified.push_back(filepath);
        }
    }
    for (const auto& [filepath, hash] : head_tree_map) {
        if (index_map.find(filepath) == index_map.end()) {
            staged_deleted.push_back(filepath);
        }
    }

    // Unstaged Changes (Compare Working Directory vs Index)
    for (const auto& [filepath, entry] : index_map) {
        if (!std::filesystem::exists(filepath)) {
            deleted_not_staged.push_back(filepath);
        } else {
            uintmax_t current_size = std::filesystem::file_size(filepath);
            if (current_size != entry.size) {
                modified_not_staged.push_back(filepath);
            } else {
                auto content_opt = utils::readFile(filepath);
                if (content_opt) {
                    objects::Blob blob(content_opt.value());
                    if (blob.hash() != entry.hash) {
                        modified_not_staged.push_back(filepath);
                    }
                }
            }
        }
    }

    // Untracked Files (Compare Working Directory vs Tracked Paths)
    for (auto it = std::filesystem::recursive_directory_iterator("."); it != std::filesystem::recursive_directory_iterator(); ++it) {
        if (it->is_directory()) {
            std::string dir_name = it->path().filename().string();
            if (dir_name == ".git" || dir_name == "build" || dir_name == ".vs") {
                it.disable_recursion_pending();
            }
            continue;
        }

        if (it->is_regular_file()) {
            std::filesystem::path rel_path = std::filesystem::relative(it->path(), ".");
            std::string normalized_path = rel_path.generic_string();
            if (tracked_paths.find(normalized_path) == tracked_paths.end()) {
                untracked.push_back(normalized_path);
            }
        }
    }

    // 5. Output
    bool has_staged = !staged_new.empty() || !staged_modified.empty() || !staged_deleted.empty();
    bool has_unstaged = !modified_not_staged.empty() || !deleted_not_staged.empty();
    bool has_untracked = !untracked.empty();

    if (!has_staged && !has_unstaged && !has_untracked) {
        std::cout << "Nothing to commit, working tree clean\n";
        return true;
    }

    if (has_staged) {
        std::cout << "Changes to be committed:\n";
        
        std::vector<std::string> staged_output;
        for (const auto& file : staged_new) staged_output.push_back("  new file:   " + file);
        for (const auto& file : staged_modified) staged_output.push_back("  modified:   " + file);
        for (const auto& file : staged_deleted) staged_output.push_back("  deleted:    " + file);
        
        std::sort(staged_output.begin(), staged_output.end());
        for (const auto& line : staged_output) std::cout << line << "\n";
        std::cout << "\n";
    }

    if (has_unstaged) {
        std::cout << "Changes not staged for commit:\n";
        
        std::vector<std::string> unstaged_output;
        for (const auto& file : modified_not_staged) unstaged_output.push_back("  modified:   " + file);
        for (const auto& file : deleted_not_staged) unstaged_output.push_back("  deleted:    " + file);
        
        std::sort(unstaged_output.begin(), unstaged_output.end());
        for (const auto& line : unstaged_output) std::cout << line << "\n";
        std::cout << "\n";
    }

    if (has_untracked) {
        std::cout << "Untracked files:\n";
        std::sort(untracked.begin(), untracked.end());
        for (const auto& file : untracked) {
            std::cout << "  " << file << "\n";
        }
        std::cout << "\n";
    }

    return true;
}

} // namespace mygit::commands
