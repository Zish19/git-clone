#ifndef GITCLONE_STORAGE_OBJECT_STORE_H
#define GITCLONE_STORAGE_OBJECT_STORE_H

#include "objects/blob.h"
#include <string>

namespace mygit::storage {

class ObjectStore {
public:
    /**
     * Stores the blob in the .git/objects directory.
     * Prevents duplicates by checking if the hash file already exists.
     * Auto-creates the 2-character subdirectory.
    /**
     * Stores a raw serialized object in the .git/objects directory.
     * Prevents duplicates by checking if the hash file already exists.
     * Auto-creates the 2-character subdirectory.
     * Returns true on success, false otherwise.
     */
    bool store(const std::string& hash, const std::string& serialized_content);
    bool store(const objects::Blob& blob);
};

} // namespace mygit::storage

#endif // GITCLONE_STORAGE_OBJECT_STORE_H
