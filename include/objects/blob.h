#ifndef GITCLONE_OBJECTS_BLOB_H
#define GITCLONE_OBJECTS_BLOB_H

#include <string>

namespace mygit::objects {

class Blob {
public:
    explicit Blob(const std::string& content);

    /**
     * Serializes the blob content into Git's object format:
     * blob <size>\0<content>
     */
    std::string serialize() const;

    /**
     * Generates the SHA-1 hash of the serialized blob.
     */
    std::string hash() const;

private:
    std::string content_;
};

} // namespace mygit::objects

#endif // GITCLONE_OBJECTS_BLOB_H
