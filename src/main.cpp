#include "minigit/object_store.h"
#include <iostream>
#include <exception>

int main()
{
    try
    {
        std::filesystem::path repositoryPath = "test_repository/.minigit";

        minigit::ObjectStore store(repositoryPath);

        minigit::Blob original("Hello Mini-Git!");

        std::string hash = store.storeBlob(original);

        std::cout << "Stored hash: " << hash << '\n';

        std::cout << "Exists: " << store.exists(hash) << '\n';

        minigit::Blob loaded = store.readBlob(hash);

        std::cout << "Loaded content: "
                  << loaded.getContent() << '\n';

        std::cout << "Loaded hash: "
                  << loaded.getHash() << '\n';
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}