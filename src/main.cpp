#include "minigit/object_store.h"

#include <iostream>
#include <exception>

int main()
{
    try
    {
        std::filesystem::path repositoryPath = "test_repository/.minigit";

        minigit::ObjectStore store(repositoryPath);

        minigit::Tree original;

        original.addEntry({"main.cpp", "blob", "111aaa"});
        original.addEntry({"README.md", "blob", "222bbb"});
        original.addEntry({"src", "tree", "333ccc"});

        std::string originalHash = store.storeTree(original);

        std::cout << "Original Tree Hash: "
                  << originalHash << '\n';

        minigit::Tree loaded = store.readTree(originalHash);

        std::cout << "Loaded Tree Hash: "
                  << loaded.getHash() << '\n';

        std::cout << "Loaded Tree Content:\n"
                  << loaded.serialize() << '\n';

        std::cout << "Hashes equal: "
                  << (originalHash == loaded.getHash())
                  << '\n';
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}