#include "minigit/tree.h"

#include <iostream>

int main()
{
    minigit::Tree tree1;
    minigit::Tree tree2;

    tree1.addEntry({"z.cpp", "blob", "111aaa"});
    tree1.addEntry({"main.cpp", "blob", "222bbb"});
    tree1.addEntry({"src", "tree", "333ccc"});

    tree2.addEntry({"src", "tree", "333ccc"});
    tree2.addEntry({"z.cpp", "blob", "111aaa"});
    tree2.addEntry({"main.cpp", "blob", "222bbb"});

    minigit::Tree tree3;

    tree3.addEntry({"z.cpp", "blob", "111aaa"});
    tree3.addEntry({"main.cpp", "blob", "999xxx"});
    tree3.addEntry({"src", "tree", "333ccc"});

    std::cout << "Tree 1:\n";
    std::cout << tree1.serialize() << '\n';

    std::cout << "Tree 2:\n";
    std::cout << tree2.serialize() << '\n';

    std::cout << "Tree 1 Hash: " << tree1.getHash() << '\n';
    std::cout << "Tree 2 Hash: " << tree2.getHash() << '\n';

    std::cout << "Hashes equal: "
              << (tree1.getHash() == tree2.getHash())
              << '\n';

    std::cout << "\nTree 3 Hash: " << tree3.getHash() << '\n';

    std::cout << "Tree 1 and Tree 3 equal: "
              << (tree1.getHash() == tree3.getHash())
              << '\n';

    return 0;
}