#include "repository/repository.h"
#include "utils/file_utils.h"
#include <filesystem>
#include <iostream>

namespace mygit::repository {

bool Repository::init() {
    try {
        std::filesystem::path git_dir = ".git";
        
        // Return true if already initialized to avoid crash
        if (std::filesystem::exists(git_dir)) {
            std::cout << "Repository already initialized." << std::endl;
            return true;
        }

        std::filesystem::create_directories(git_dir / "objects");
        std::filesystem::create_directories(git_dir / "refs" / "heads");

        std::string head_content = "ref: refs/heads/main\n";
        utils::writeBinaryFile(git_dir / "HEAD", head_content);

        // index is an empty file initially
        utils::writeBinaryFile(git_dir / "index", "");

        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error initializing repository: " << e.what() << std::endl;
        return false;
    }
}

bool Repository::exists() const {
    std::filesystem::path git_dir = ".git";
    return std::filesystem::exists(git_dir) && std::filesystem::is_directory(git_dir);
}

} // namespace mygit::repository
