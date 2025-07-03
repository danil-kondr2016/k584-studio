#ifndef CODEWORD_H
#define CODEWORD_H

#include <cstddef>
#include <limits>

// Since unsinged long long is at least 64 bits, it will be OK to
// use 64 as a constant.

typedef unsigned long long CodeWord;
constexpr int CODEWORD_WIDTH = 64;

#endif // CODEWORD_H
