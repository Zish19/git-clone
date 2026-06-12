#ifndef GITCLONE_OBJECTS_BLOB_H
#define GITCLONE_OBJECTS_BLOB_H

#include <string>
#include <optional>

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

    /**
     * Parses a raw serialized blob back into the original file content.
     * Strips the 'blob <size>\0' header.
     */
    static std::optional<std::string> parse(const std::string& raw_content);

private:
    std::string content_;
};

} // namespace mygit::objects

#endif // GITCLONE_OBJECTS_BLOB_H
