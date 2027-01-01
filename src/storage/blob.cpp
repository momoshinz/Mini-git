#include "minigit/blob.h"
#include "minigit/hash.h"

namespace minigit
{
    Blob::Blob(const std::string &data)
    {
        content = data;
    }

    const std::string &Blob::getContent() const
    {
        return content;
    }

    std::string Blob::getHash() const
    {
        return sha256(content);
    }
}