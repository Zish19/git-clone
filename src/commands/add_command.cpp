#include "commands/add_command.h"
#include "objects/blob.h"
#include "utils/file_utils.h"

#include <iostream>

namespace mygit::commands {

bool AddCommand::execute(const std::string& target) {
    if (!index_manager_.load()) {
        return false;
    }

    bool success = false;
    if (target == ".") {
        success = addAllFiles();
    } else {
        std::filesystem::path target_path(target);
        if (!std::filesystem::exists(target_path)) {
            std::cerr << "Error: pathspec '" << target << "' did not match any files\n";
            return false;
        }
        success = addSingleFile(target_path);
    }

    if (success) {
        index_manager_.save();
    }
    return success;
}

bool AddCommand::addSingleFile(const std::filesystem::path& path) {
    if (std::filesystem::is_directory(path)) {
        // Technically `git add <dir>` adds all files inside. 
        // For Day 2 MVP, we focus on files. If a user does `mygit add folder`,
        // we can iterate through it. Let's handle it for completeness.
        bool all_success = true;
        for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
            if (entry.is_regular_file()) {
                if (!addSingleFile(entry.path())) {
                    all_success = false;
                }
            }
        }
        return all_success;
    }

    // Read file
    auto content_opt = utils::readFile(path);
    if (!content_opt) {
        std::cerr << "Error: Could not read file: " << path << "\n";
        return false;
    }

    const std::string& content = content_opt.value();
    objects::Blob blob(content);
    std::string new_hash = blob.hash();
    uintmax_t size = std::filesystem::file_size(path);
    std::string normalized_path = normalizePath(path);

    // Change detection
    if (index_manager_.contains(normalized_path)) {
        if (index_manager_.getHash(normalized_path) == new_hash) {
            std::cout << "File unchanged, skipping: " << normalized_path << "\n";
            return true;
        }
    }

    // Store object
    if (!object_store_.store(blob)) {
        std::cerr << "Error: Failed to store object for " << normalized_path << "\n";
        return false;
    }

    // Update index
    index_manager_.addEntry(normalized_path, new_hash, size);
    std::cout << "Added " << normalized_path << " to staging area\n";

    return true;
}

bool AddCommand::addAllFiles() {
    bool all_success = true;

    auto it = std::filesystem::recursive_directory_iterator(".");
    auto end = std::filesystem::recursive_directory_iterator();

    while (it != end) {
        if (it->is_directory()) {
            std::string dir_name = it->path().filename().string();
            if (dir_name == ".git" || dir_name == "build" || dir_name == ".vs") {
                it.disable_recursion_pending(); // Skip recursing into this directory
                ++it;
                continue;
            }
        } else if (it->is_regular_file()) {
            // Convert to relative path by stripping the leading "./" or ".\"
            std::filesystem::path rel_path = std::filesystem::relative(it->path(), ".");
            if (!addSingleFile(rel_path)) {
                all_success = false;
            }
        }
        ++it;
    }

    return all_success;
}

std::string AddCommand::normalizePath(const std::filesystem::path& path) const {
    // path.generic_string() returns the path with '/' as directory separator
    // If the path starts with "./", we can strip it for cleaner index entries
    std::string gen = path.generic_string();
    if (gen.substr(0, 2) == "./") {
        return gen.substr(2);
    }
    return gen;
}

} // namespace mygit::commands
