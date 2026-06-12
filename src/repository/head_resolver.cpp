#include "repository/head_resolver.h"
#include "utils/file_utils.h"
#include <filesystem>
#include <iostream>

namespace mygit::repository {

std::string HeadResolver::getCurrentRef() const {
    std::filesystem::path head_path = std::filesystem::path(".git") / "HEAD";
    auto content_opt = utils::readFile(head_path);
    if (!content_opt) {
        return "refs/heads/main"; // fallback if something is corrupted
    }

    std::string content = content_opt.value();
    // Trim newlines
    content.erase(content.find_last_not_of(" \n\r\t") + 1);

    const std::string prefix = "ref: ";
    if (content.starts_with(prefix)) {
        return content.substr(prefix.length());
    }
    
    // In detached HEAD state, it just contains a hash.
    // We assume non-detached state for Day 3.
    return "refs/heads/main";
}

std::optional<std::string> HeadResolver::getCurrentCommit() const {
    std::string current_ref = getCurrentRef();
    std::filesystem::path ref_path = std::filesystem::path(".git") / current_ref;

    auto content_opt = utils::readFile(ref_path);
    if (!content_opt || content_opt.value().empty()) {
        return std::nullopt;
    }

    std::string content = content_opt.value();
    content.erase(content.find_last_not_of(" \n\r\t") + 1);
    
    return content;
}

bool HeadResolver::updateRef(const std::string& hash) {
    std::string current_ref = getCurrentRef();
    std::filesystem::path ref_path = std::filesystem::path(".git") / current_ref;
    
    // Append a newline to mimic real Git
    return utils::writeBinaryFile(ref_path, hash + "\n");
}

} // namespace mygit::repository
