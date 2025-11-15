#ifndef CONSTEXPR_H
#define CONSTEXPR_H

#include "helper.hpp"

constexpr uint32_t char_hash(const char *input)
{
    unsigned int hash = C_HASH_CONSTANT;
    while (*input)
    {
        hash = ((hash << 5) + hash) + (*input);
        ++input;
    }

    return hash;
}

constexpr uint32_t wchar_hash(const wchar_t *input)
{
    uint32_t hash = W_CHAR_CONSTANT;
    while (*input)
    {
        hash = ((hash << 5) + hash) + TO_LOWERCASE_WC(*input);
        ++input;
    }
    return hash;
}

// Helper macro for hashing.
#define C_HASH(str) (char_hash(str))
#define W_HASH(str) (wchar_hash(str))

#endif