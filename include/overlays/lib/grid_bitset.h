#ifndef SO3_OVERLAYS_LIB_GRID_BITSET_H
#define SO3_OVERLAYS_LIB_GRID_BITSET_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/debug_allocation.h"

#ifdef LIB_DEBUG_BUILD
extern const char g_afx_h_name[];
#endif

/** Bit set of the grid's active cells, with vtable D_173F58 in main data after its data. */
class LibGridBitset
{
public:
    /** @brief Start empty, with no words. */
    LibGridBitset() : bits(0), borrowed(0)
    {
    }

    /**
     * @brief Allocate word storage for a bit count.
     * @param count Number of bits.
     */
    LibGridBitset(u32 count)
    {
        bits = 0;
        borrowed = 0;
        resize(count);
    }

    /**
     * @brief Replace the word storage with room for a bit count.
     * @param count Number of bits.
     */
    void resize(u32 count)
    {
        if (!borrowed)
        {
            delete[] bits;
        }

        this->count = count;
        words = (count + 63) >> 6;
        bits = LIB_NEW(52, g_afx_h_name) u64[words];
        borrowed = 0;
    }

    /**
     * @brief Read one bit.
     * @param index Bit to read.
     * @return Whether the bit is set.
     */
    bool test(u32 index) const
    {
        u32 bit = index & 63;
        return (bits[index >> 6] >> bit) & 1;
    }

    /**
     * @brief Set one bit.
     * @param index Bit to set.
     */
    void set_bit(u32 index)
    {
        u32 word = index >> 6;
        bits[word] |= (u64)1 << (index & 63);
    }

    /**
     * @brief Clear one bit.
     * @param index Bit to clear.
     */
    void clear_bit(s32 index)
    {
        u32 word = (u32)index >> 6;
        u32 bit = index & 63;
        bits[word] &= ~((u64)1 << bit);
    }

    /** @brief Clear every word. */
    void clear()
    {
        s32 total = words;

        for (s32 i = 0; i < total; i++)
        {
            bits[i] = 0;
        }
    }

    s32 count;
    s32 words;
    u64* bits;
    bool borrowed;

    /** @brief Free the words unless they're borrowed. */
    virtual ~LibGridBitset()
    {
        if (!borrowed)
        {
            delete[] bits;
        }
    }
};

/**
 * @brief Test the next bit of a set and move on to the bit after it.
 * @param word Word the bit is in, reloaded after its last bit.
 * @param mask Bit to test, moved on.
 * @param word_index Index of the next word, updated.
 * @param words Words of the set.
 * @return Nonzero if the bit is set.
 */
static inline u64 lib_take_next_bit(u64& word, u64& mask, s32& word_index, const u64* const& words)
{
    u64 bit = word & mask;
    mask <<= 1;

    if (!mask)
    {
        mask = 1;
        word = words[word_index++];
    }

    return bit;
}

#endif
