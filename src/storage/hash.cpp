#include "minigit/hash.h"
#include <openssl/evp.h>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace minigit
{
    std::string sha256(std::string_view data)
    {
        unsigned char hash[EVP_MAX_MD_SIZE];
        unsigned int hashLength = 0;

        EVP_MD_CTX *context = EVP_MD_CTX_new();

        if (context == nullptr)
            throw std::runtime_error("Failed to create hash context!");

        bool success =
            EVP_DigestInit_ex(context, EVP_sha256(), nullptr) == 1 &&
            EVP_DigestUpdate(context, data.data(), data.size()) == 1 &&
            EVP_DigestFinal_ex(context, hash, &hashLength) == 1;

        EVP_MD_CTX_free(context);

        if (!success)
            throw std::runtime_error("SHA-256 calculation failed!");

        std::ostringstream result;

        result << std::hex << std::setfill('0');

        for (unsigned int i = 0; i < hashLength; ++i)
            result << std::setw(2) << static_cast<int>(hash[i]);

        return result.str();
    }
}
