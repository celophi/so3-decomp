#include "include_asm.h"
#include "align.h"
#include "overlays/1070-00/debug_build.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/lib/render_buffer.h"

extern u8 g_builtin_dtt_data[];

/**
 * @brief Delete an allocation and clear its slot.
 * @param allocation Slot holding the allocation; left unchanged when null.
 */
static inline void free_allocation(void*& allocation)
{
    if (allocation != 0)
    {
        ::operator delete(allocation);
        allocation = 0;
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldMenuResources::get_default_list_kind()
{
    return 14;
}

/** @brief Detach the object and queue it for disposal. */
void FieldMenuResources::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Do nothing. */
void FieldMenuResources::update()
{
}

/**
 * @brief Get the size of a save icon.
 * @param index Icon index, below FIELD_MENU_SAVE_ICON_COUNT.
 * @return Size in bytes.
 */
s32 FieldMenuResources::get_save_icon_size(s32 index) const
{
    return save_icon_sizes[index];
}

/**
 * @brief Get a save icon's data.
 * @param index Icon index, below FIELD_MENU_SAVE_ICON_COUNT.
 * @return The icon file, or null when it isn't loaded.
 */
void* FieldMenuResources::get_save_icon(s32 index) const
{
    return save_icons[index];
}

/**
 * @brief Take over a loaded save icon.
 * @param allocation Allocation holding the icon.
 * @param size Size in bytes.
 * @param index Icon index.
 * @return One when taken, or zero when the index or size is invalid or the icon is already loaded.
 */
u8 FieldMenuResources::attach_save_icon(void* allocation, s32 size, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > FIELD_MENU_SAVE_ICON_COUNT - 1)
    {
        return 0;
    }

    if (size <= 0)
    {
        return 0;
    }

    if (save_icon_allocations[index] != 0)
    {
        return 0;
    }

    void*& slot = save_icon_allocations[index];
    save_icon_sizes[index] = size;
    slot = allocation;
    save_icons[index] = align_128(slot);
    return 1;
}

/**
 * @brief Find a picture's frame list in the frame table.
 * @param index Picture number.
 * @return The picture's DTT chunk, or null when there is no such picture.
 */
LibResourceChunkHeader* FieldMenuResources::find_frames(s32 index) const
{
    if (index < 0)
    {
        return 0;
    }

    if (frame_table == 0)
    {
        return 0;
    }

    LibResourceChunkHeader* chunk = reinterpret_cast<LibResourceChunkHeader*>(align_128(frame_table));

    for (s32 position = 0; ; position++)
    {
        if (position == index)
        {
            return chunk;
        }

        chunk = chunk->next_offset == 0 ? 0 : reinterpret_cast<LibResourceChunkHeader*>(reinterpret_cast<u8*>(chunk) + chunk->next_offset);

        if (chunk == 0)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Take over a loaded frame table; its size is stored even when it is rejected.
 * @param allocation Allocation holding the table.
 * @param size Size in bytes.
 * @return One when taken, or zero when the size is invalid or a table is already loaded.
 */
u8 FieldMenuResources::attach_frame_table(void* allocation, s32 size)
{
    frame_table_size = size;

    if (frame_table_size <= 0)
    {
        return 0;
    }

    if (frame_table != 0)
    {
        return 0;
    }

    frame_table = allocation;
    return 1;
}

/**
 * @brief Get a loaded image.
 * @param raw_slot Image slot; only the low byte counts.
 * @return The image data, or null when the slot is out of range.
 */
void* FieldMenuResources::get_image(u32 raw_slot) const
{
    u8 slot = static_cast<u8>(raw_slot);

    if (slot >= FIELD_MENU_IMAGE_COUNT)
    {
        return 0;
    }

    return align_128(images[slot]);
}

/**
 * @brief Queue an image for release and clear its slot.
 * @param slot Image slot.
 * @return One when released, or zero when the slot is empty or out of range.
 */
u8 FieldMenuResources::release_image(u8 slot)
{
    // TODO: a u8 is never negative, but the game tests it anyway.
    if (slot < 0)
    {
        return 0;
    }

    if (slot >= FIELD_MENU_IMAGE_COUNT)
    {
        return 0;
    }

    void* image = images[slot];

    if (image == 0)
    {
        return 0;
    }

    resident_queue_allocation_release(g_resident_release_queues, image);
    images[slot] = 0;
    return 1;
}

/**
 * @brief Take over a loaded image.
 * @param allocation Allocation holding the image.
 * @param slot Image slot.
 * @return One when taken, or zero when the allocation is null or the slot is full or out of range.
 */
u8 FieldMenuResources::attach_image(void* allocation, u8 slot)
{
    if (allocation == 0)
    {
        return 0;
    }

    // TODO: a u8 is never negative, but the game tests it anyway.
    if (slot < 0)
    {
        return 0;
    }

    if (slot >= FIELD_MENU_IMAGE_COUNT)
    {
        return 0;
    }

    if (images[slot] != 0)
    {
        return 0;
    }

    images[slot] = allocation;
    return 1;
}

/**
 * @brief Get the built-in frame list of a character portrait, one 72x80 frame.
 * @param slot Portrait's image slot; unused.
 * @return The portrait's DTT chunk.
 */
LibResourceChunkHeader* FieldMenuResources::get_portrait_frames(u32 slot) const
{
    return reinterpret_cast<LibResourceChunkHeader*>(g_builtin_dtt_data);
}

/** @brief Delete everything that is loaded. */
FieldMenuResources::~FieldMenuResources()
{
    // TODO: the game tests every pointer twice; I only get both tests with a check around a helper that checks again.
    if (frame_table != 0)
    {
        free_allocation(frame_table);
    }

    for (s32 i = 0; i < FIELD_MENU_IMAGE_COUNT; i++)
    {
        if (images[i] != 0)
        {
            free_allocation(images[i]);
        }
    }

    for (s32 i = 0; i < FIELD_MENU_SAVE_ICON_COUNT; i++)
    {
        if (save_icon_allocations[i] != 0)
        {
            free_allocation(save_icon_allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_MENU_UNUSED_ALLOCATION_COUNT; i++)
    {
        if (unused_allocations[i] != 0)
        {
            free_allocation(unused_allocations[i]);
        }
    }
}

/** @brief Start with nothing loaded. */
FieldMenuResources::FieldMenuResources()
{
    for (s32 i = 0; i < FIELD_MENU_IMAGE_COUNT; i++)
    {
        images[i] = 0;
    }

    frame_table = 0;
    frame_table_size = 0;

    for (s32 i = 0; i < FIELD_MENU_SAVE_ICON_COUNT; i++)
    {
        save_icon_allocations[i] = 0;
        save_icons[i] = 0;
        save_icon_sizes[i] = 0;
    }

    save_icons_attached = 0;

    for (s32 i = 0; i < FIELD_MENU_UNUSED_ALLOCATION_COUNT; i++)
    {
        unused_allocations[i] = 0;
    }
}
