#ifndef MINIGIT_OBJECT_STORE_H
#define MINIGIT_OBJECT_STORE_H

#include <string>
#include <filesystem>
#include "minigit/tree.h"
#include "minigit/blob.h"

namespace minigit
{
    class ObjectStore
    {
    private:
        std::filesystem::path objectsPath;

        bool isValidHash(const std::string &hash) const;

    public:
        explicit ObjectStore(const std::filesystem::path &repositoryPath);

        std::string storeBlob(const Blob &blob);

        Blob readBlob(const std::string &hash) const;

        bool exists(const std::string &hash) const;

        std::string storeTree(const Tree &tree);

        Tree readTree(const std::string &hash) const;
    };
}

#endif