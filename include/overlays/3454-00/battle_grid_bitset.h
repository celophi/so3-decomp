#ifndef SO3_OVERLAYS_3454_00_BATTLE_GRID_BITSET_H
#define SO3_OVERLAYS_3454_00_BATTLE_GRID_BITSET_H

#include "types.h"
#include "main/main.h"
#include "overlays/3454-00/battle_allocation.h"

/** Bit set that marks which cells or slots of a pool are in use, with vtable D_15D3A0 after its data. */
class BattleGridBitset
{
public:
    /** @brief Start empty, with no words. */
    BattleGridBitset() : bits(0), borrowed(0)
    {
    }

    /**
     * @brief Allocate word storage for a bit count.
     * @param count Number of bits.
     */
    BattleGridBitset(u32 count)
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
        bits = BATTLE_NEW(52, D_3E08B8) u64[words];
        borrowed = 0;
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
    void clear_bit(u32 index)
    {
        u32 word = index >> 6;
        u32 bit = index & 63;
        bits[word] &= ~((u64)1 << bit);
    }

    /**
     * @brief Read one bit.
     * @param index Bit to read.
     * @return Whether the bit is set.
     */
    bool test(u32 index) const
    {
        u32 word = index >> 6;
        u32 bit = index & 63;
        return (bits[word] >> bit) & 1;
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
    virtual ~BattleGridBitset();
};

#endif
