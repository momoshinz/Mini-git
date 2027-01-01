#include "minigit/tree.h"
#include "minigit/hash.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

namespace minigit
{
    void Tree::addEntry(const TreeEntry &entry)
    {
        entries.push_back(entry);
    }

    std::string Tree::serialize() const
    {
        std::vector<TreeEntry> sortedEntries = entries;

        std::sort(sortedEntries.begin(), sortedEntries.end(),
                  [](const TreeEntry &a, const TreeEntry &b)
                  {
                      return a.name < b.name;
                  });

        std::ostringstream result;

        for (const auto &entry : sortedEntries)
        {
            result << entry.name << '\0' << entry.type << '\0'
                   << entry.hash << '\n';
        }
        return result.str();
    }

    std::string Tree::getHash() const
    {
        return sha256(serialize());
    }

    void Tree::deserialize(const std::string &data)
    {
        entries.clear();

        std::istringstream input(data);

        std::string name;
        std::string type;
        std::string hash;

        while (std::getline(input, name, '\0'))
        {
            if (!std::getline(input, type, '\0'))
                throw std::runtime_error("Invalid tree data!");

            if (!std::getline(input, hash))
                throw std::runtime_error("Invalid tree data!");

            entries.push_back({name, type, hash});
        }
    }
}
