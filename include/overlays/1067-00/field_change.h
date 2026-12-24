#ifndef SO3_OVERLAYS_1067_00_FIELD_CHANGE_H
#define SO3_OVERLAYS_1067_00_FIELD_CHANGE_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/resource_loader_list.h"

class FieldChangeRequest;


/**
 * @brief Return whether either of two nested state words is nonzero.
 * @param object Holder of the field context.
 * @return One if either word is nonzero, or zero if the nested state is absent or both words are zero.
 */
s32 field_movie_active(const ResidentContextRef* object);

/**
 * @brief Test whether the current map's image only shows the cells the player has explored.
 * @param object Holder of the field context.
 * @return One when there is a map window and its image is flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 field_map_keeps_explored_cells(const ResidentContextRef* object);

/** FieldChangeRequest flags, one per bit. */
enum FieldChangeFlags
{
    FIELD_CHANGE_KEEP_BATTLE_PRELOADER = 0x1,
    FIELD_CHANGE_RELEASE_LOADER_NODES = 0x2,
    FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES = 0x4,
    FIELD_CHANGE_KEEP_RESOURCES = 0x8,
    FIELD_CHANGE_KEEP_MENU = 0x10,
    FIELD_CHANGE_SKIP_AUXILIARY = 0x20
};

/**
 * Request that clears the field for a scene change, with vtable D_1530A0 in main data: it waits for the field to
 * settle, keeps or starts the context loader of the next scene and drops the other loaders. The 0x30-byte object
 * comes from the Lib heap.
 */
class FieldChangeRequest : public FieldListObject
{
public:
    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Byte count.
     * @return Object storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Start the context loader for the next scene (unless asked to keep the resources), then ask the loader
     * list to drop the loaders it no longer needs.
     * @param resource_index Scene resource to load, or negative for none.
     * @param flags FieldChangeFlags.
     */
    FieldChangeRequest(s32 resource_index, s32 flags);

    virtual ~FieldChangeRequest();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the
     * loader of the resource (or wait until no scene loader is running), clear the other loaders, wait for the
     * screen transition when asked, notify the owner and delete this object.
     */
    virtual void update();

    u8 unk14[4];
    FieldCallback* done_callback;
    FieldContextResourceLoader* loader;
    void* battle_preloader;
    s32 resource_index;
    s32 start_delay;
#ifndef SO3_FIELD_1070
    u8 policy;
#endif
    u8 keep_battle_preloader : 1;
    u8 release_loader_nodes : 1;
    u8 keep_flagged_archives : 1;
    u8 keep_resources : 1;
    u8 keep_menu : 1;
    u8 skip_auxiliary : 1;
    u8 unk2d_6_7 : 2;
};

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_have_entries(const FieldReleaseRings* rings)
{
    s32 next = rings->delete_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->delete_write != next)
    {
        return true;
    }

    next = rings->release_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->release_write != next)
    {
        return true;
    }

    return false;
}

#endif
