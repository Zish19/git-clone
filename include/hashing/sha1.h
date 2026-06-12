#ifndef GITCLONE_HASHING_SHA1_H
#define GITCLONE_HASHING_SHA1_H

#include <string>

namespace mygit::hashing {

class SHA1Hasher {
public:
    /**
     * Computes the SHA-1 hash of the given string data.
     * Returns a 40-character hex-encoded string.
     */
    static std::string hash(const std::string& data);
};

} // namespace mygit::hashing

#endif // GITCLONE_HASHING_SHA1_H
