#ifndef HELPER_H
#define HELPER_H

#include <cstdint>

#include "globals.hpp"

// Macro to convert a wide character to lowercase
#define TO_LOWERCASE_WC(wc) (((wc) >= L'A' && (wc) <= L'Z') ? (L'a' + ((wc) - L'A')) : (wc))

namespace helper
{
    inline uint32_t wchar_hash_inline(const wchar_t *input)
    {
        uint32_t hash = W_CHAR_CONSTANT;
        while (*input)
        {
            hash = ((hash << 5) + hash) + TO_LOWERCASE_WC(*input);
            ++input;
        }
        return hash;
    }

    inline uint32_t char_hash_inline(const char *input)
    {
        unsigned int hash = C_HASH_CONSTANT;
        while (*input)
        {
            hash = ((hash << 5) + hash) + (*input);
            ++input;
        }

        return hash;
    }
}

#endif