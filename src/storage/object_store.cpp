#include "storage/object_store.h"
#include "utils/file_utils.h"
#include <filesystem>
#include <iostream>

namespace mygit::storage {

bool ObjectStore::store(const objects::Blob& blob) {
    return store(blob.hash(), blob.serialize());
}

bool ObjectStore::store(const std::string& hash, const std::string& serialized_content) {
    if (hash.length() != 40) {
        return false;
    }

    std::string dir_name = hash.substr(0, 2);
    std::string file_name = hash.substr(2);

    std::filesystem::path objects_dir = std::filesystem::path(".git") / "objects";
    std::filesystem::path target_dir = objects_dir / dir_name;
    std::filesystem::path target_path = target_dir / file_name;

    // Check if the object already exists
    if (std::filesystem::exists(target_path)) {
        return true; // Already stored
    }

    // Attempt to write the binary object
    if (!utils::writeBinaryFile(target_path, serialized_content)) {
        return false;
    }

    return true;
}

} // namespace mygit::storage
