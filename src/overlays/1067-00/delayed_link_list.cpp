#include "include_asm.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/link_system.h"

/**
 * @brief Advance a nonnegative countdown and report whether it has expired.
 * @param delay Countdown to update; negative values remain disabled.
 * @return True once the countdown reaches zero.
 */
static inline bool update_delay(float& delay)
{
    if (delay < 0.0f)
    {
        return false;
    }

    if (delay > 0.0f)
    {
        delay -= g_frame_ticks;

        if (delay > 0.0f)
        {
            return false;
        }

        delay = 0.0f;
    }

    return true;
}

// TODO: Lib's destructor is out of line elsewhere but inlined here, so it is only inline in this unit.
/** @brief Destroy the array and release both buffers. */
inline LibClass173050::~LibClass173050()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/** @brief Destroy the link list. */
FieldDelayedLinkList::~FieldDelayedLinkList()
{
}

// TODO: The field keeps its own copy of this destructor right after its first user.
/** @brief Release the buffer's allocation. */
inline LibClass173070::~LibClass173070()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

/**
 * @brief Report the list kind.
 * @return Five.
 */
s32 FieldDelayedLinkList::get_default_list_kind()
{
    return 5;
}

/** @brief Count the start delay down, then update the links. */
void FieldDelayedLinkList::update()
{
    float previous = delay;

    if (update_delay(delay))
    {
        if (previous > 0.0f)
        {
            LibClass173050::func_00428670();
        }

        LibClass173050::update();
    }
}
