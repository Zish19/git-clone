#include "index/index_manager.h"
#include "utils/file_utils.h"
#include <filesystem>
#include <sstream>
#include <iostream>

namespace mygit::index {

IndexManager::IndexManager() {}

bool IndexManager::load() {
    std::filesystem::path index_path = std::filesystem::path(".git") / "index";
    if (!std::filesystem::exists(index_path)) {
        return true; // No index yet, which is fine
    }

    auto content = utils::readFile(index_path);
    if (!content) {
        std::cerr << "Failed to read .git/index" << std::endl;
        return false;
    }

    entries_.clear();
    std::istringstream stream(content.value());
    std::string line;

    while (std::getline(stream, line)) {
        if (line.empty()) continue;

        size_t first_pipe = line.find('|');
        if (first_pipe == std::string::npos) continue;

        size_t second_pipe = line.find('|', first_pipe + 1);
        if (second_pipe == std::string::npos) continue;

        std::string filepath = line.substr(0, first_pipe);
        std::string hash = line.substr(first_pipe + 1, second_pipe - first_pipe - 1);
        
        uintmax_t size = 0;
        try {
            size = std::stoull(line.substr(second_pipe + 1));
        } catch (...) {
            // If size parsing fails, default to 0
            size = 0;
        }

        entries_.push_back({filepath, hash, size});
    }

    return true;
}

bool IndexManager::save() const {
    std::filesystem::path index_path = std::filesystem::path(".git") / "index";
    std::ostringstream out;

    for (const auto& entry : entries_) {
        out << entry.filepath << "|" << entry.hash << "|" << entry.size << "\n";
    }

    return utils::writeBinaryFile(index_path, out.str());
}

void IndexManager::addEntry(const std::string& filepath, const std::string& hash, uintmax_t size) {
    for (auto& entry : entries_) {
        if (entry.filepath == filepath) {
            entry.hash = hash;
            entry.size = size;
            return;
        }
    }
    entries_.push_back({filepath, hash, size});
}

bool IndexManager::contains(const std::string& filepath) const {
    for (const auto& entry : entries_) {
        if (entry.filepath == filepath) {
            return true;
        }
    }
    return false;
}

std::optional<std::string> IndexManager::getHash(const std::string& filepath) const {
    for (const auto& entry : entries_) {
        if (entry.filepath == filepath) {
            return entry.hash;
        }
    }
    return std::nullopt;
}

} // namespace mygit::index
