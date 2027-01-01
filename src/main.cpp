#include "minigit/hash.h"

#include <iostream>

int main()
{
    std::string input = "hello";

    std::cout << "Input: " << input << '\n';
    std::cout << "SHA-256: " << minigit::sha256(input) << '\n';

    return 0;
}
