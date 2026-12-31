#ifndef SO3_OVERLAYS_1067_00_MENU_RESOURCES_H
#define SO3_OVERLAYS_1067_00_MENU_RESOURCES_H

#include "types.h"
#include "overlays/1067-00/CharacterManager.h"

struct LibResourceChunkHeader;

#define FIELD_MENU_IMAGE_COUNT 64
#define FIELD_MENU_SAVE_ICON_COUNT 3
#define FIELD_MENU_UNUSED_ALLOCATION_COUNT 4

/**
 * What the menus have loaded: their images, the table that says which part of an image each picture shows, and the
 * three memory card icons of a save.
 */
class FieldMenuResources : public FieldListObject
{
public:
    /** @brief Start with nothing loaded. */
    FieldMenuResources();

    /** @brief Delete everything that is loaded. */
    virtual ~FieldMenuResources();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for disposal. */
    virtual void release();

    /** @brief Do nothing. */
    virtual void update();

    /**
     * @brief Get the size of a save icon.
     * @param index Icon index, below FIELD_MENU_SAVE_ICON_COUNT.
     * @return Size in bytes.
     */
    s32 get_save_icon_size(s32 index) const;

    /**
     * @brief Get a save icon's data.
     * @param index Icon index, below FIELD_MENU_SAVE_ICON_COUNT.
     * @return The icon file, or null when it isn't loaded.
     */
    void* get_save_icon(s32 index) const;

    /**
     * @brief Take over a loaded save icon.
     * @param allocation Allocation holding the icon.
     * @param size Size in bytes.
     * @param index Icon index.
     * @return One when taken, or zero when the index or size is invalid or the icon is already loaded.
     */
    u8 attach_save_icon(void* allocation, s32 size, s32 index);

    /**
     * @brief Find a picture's frame list in the frame table.
     * @param index Picture number.
     * @return The picture's DTT chunk, or null when there is no such picture.
     */
    LibResourceChunkHeader* find_frames(s32 index) const;

    /**
     * @brief Take over a loaded frame table; its size is stored even when it is rejected.
     * @param allocation Allocation holding the table.
     * @param size Size in bytes.
     * @return One when taken, or zero when the size is invalid or a table is already loaded.
     */
    u8 attach_frame_table(void* allocation, s32 size);

    /**
     * @brief Get a loaded image.
     * @param raw_slot Image slot; only the low byte counts.
     * @return The image data, or null when the slot is out of range.
     */
    void* get_image(u32 raw_slot) const;

    /**
     * @brief Queue an image for release and clear its slot.
     * @param slot Image slot.
     * @return One when released, or zero when the slot is empty or out of range.
     */
    u8 release_image(u8 slot);

    /**
     * @brief Take over a loaded image.
     * @param allocation Allocation holding the image.
     * @param slot Image slot.
     * @return One when taken, or zero when the allocation is null or the slot is full or out of range.
     */
    u8 attach_image(void* allocation, u8 slot);

    /**
     * @brief Get the built-in frame list of a character portrait, one 72x80 frame.
     * @param slot Portrait's image slot; unused.
     * @return The portrait's DTT chunk.
     */
    LibResourceChunkHeader* get_portrait_frames(u32 slot) const;

    void* images[FIELD_MENU_IMAGE_COUNT];
    void* frame_table;
    s32 frame_table_size;
    void* save_icon_allocations[FIELD_MENU_SAVE_ICON_COUNT];
    void* save_icons[FIELD_MENU_SAVE_ICON_COUNT];
    s32 save_icon_sizes[FIELD_MENU_SAVE_ICON_COUNT];
    u8 save_icons_attached;
    void* unused_allocations[FIELD_MENU_UNUSED_ALLOCATION_COUNT];
};

#endif
