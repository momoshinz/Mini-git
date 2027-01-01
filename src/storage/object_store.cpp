#include "minigit/object_store.h"

#include <fstream>
#include <stdexcept>
#include <sstream>

namespace minigit
{
    ObjectStore::ObjectStore( const std::filesystem::path &repositoryPath)
    {
        objectsPath = repositoryPath / "objects";

        std::filesystem::create_directories(objectsPath);
    }

    bool ObjectStore::isValidHash(const std::string &hash) const
    {
        if (hash.size() != 64)
            return false;

        for (char c : hash)
        {
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
            {
                return false;
            }
        }

        return true;
    }

    bool ObjectStore::exists(
        const std::string &hash) const
    {
        if (!isValidHash(hash))
            return false;

        return std::filesystem::exists(objectsPath / hash);
    }

    std::string ObjectStore::storeBlob(const Blob &blob)
    {
        std::string hash = blob.getHash();

        if (exists(hash))
            return hash;

        std::filesystem::path objectPath = objectsPath / hash;

        std::ofstream file(objectPath,std::ios::binary);

        if (!file)
            throw std::runtime_error("Failed to create object file!" );

        file.write(
            blob.getContent().data(),
            static_cast<std::streamsize>(blob.getContent().size())
        );

        if (!file)
            throw std::runtime_error( "Failed to write object data!");

        file.close();

        return hash;
    }

    Blob ObjectStore::readBlob(const std::string &hash) const
    {
        if (!isValidHash(hash))
            throw std::invalid_argument("Invalid object hash!");

        std::filesystem::path objectPath = objectsPath / hash;

        std::ifstream file(objectPath,std::ios::binary);

        if (!file)
        throw std::runtime_error("Object not found!");

        std::ostringstream buffer;

        buffer << file.rdbuf();

        if (file.bad())
        throw std::runtime_error("Failed to read object!");

        return Blob(buffer.str());
    }
}