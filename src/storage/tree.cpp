#include "minigit/tree.h"
#include "minigit/hash.h"
#include <algorithm>
#include <sstream>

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
}