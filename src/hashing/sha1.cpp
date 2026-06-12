#include "hashing/sha1.h"
#include <openssl/evp.h>
#include <iomanip>
#include <sstream>
#include <vector>

namespace mygit::hashing {

std::string SHA1Hasher::hash(const std::string& data) {
    EVP_MD_CTX* context = EVP_MD_CTX_new();
    if (!context) {
        return ""; // In a production app, we might throw an exception here
    }

    if (EVP_DigestInit_ex(context, EVP_sha1(), nullptr) != 1) {
        EVP_MD_CTX_free(context);
        return "";
    }

    if (EVP_DigestUpdate(context, data.data(), data.size()) != 1) {
        EVP_MD_CTX_free(context);
        return "";
    }

    unsigned int hash_length = 0;
    std::vector<unsigned char> hash_result(EVP_MAX_MD_SIZE);
    
    if (EVP_DigestFinal_ex(context, hash_result.data(), &hash_length) != 1) {
        EVP_MD_CTX_free(context);
        return "";
    }

    EVP_MD_CTX_free(context);

    std::ostringstream oss;
    for (unsigned int i = 0; i < hash_length; ++i) {
        oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(hash_result[i]);
    }

    return oss.str();
}

} // namespace mygit::hashing
