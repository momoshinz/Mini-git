#ifndef MINIGIT_BLOB_H
#define MINIGIT_BLOB_H

#include <string>

namespace minigit
{
    class Blob
    {
        private:
            std::string content;

        public:
            Blob(const std::string &data);

            const std::string &getContent() const;

            std::string getHash() const;
    };
}
#endif
