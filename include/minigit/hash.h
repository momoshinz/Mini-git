#ifndef MINIGIT_HASH_H
#define MINIGIT_HASH_H

#include <string>
#include <string_view>

namespace minigit
{
    std::string sha256(std::string_view data);
}

#endif
