#ifndef MINIGIT_TREE_H
#define MINIGIT_TREE_H

#include <string>
#include <vector>

namespace minigit
{
    struct TreeEntry
    {
        std::string name;
        std::string type;
        std::string hash;
    };

    class Tree
    {
    private:
        std::vector<TreeEntry> entries;

    public:
        void addEntry(const TreeEntry &entry);

        std::string serialize() const;

        std::string getHash() const;

        void deserialize(const std::string &data);
    };
}

#endif