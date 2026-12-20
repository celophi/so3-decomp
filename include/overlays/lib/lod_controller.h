#ifndef SO3_OVERLAYS_LIB_LOD_CONTROLLER_H
#define SO3_OVERLAYS_LIB_LOD_CONTROLLER_H

#include "types.h"
#include "overlays/lib/renderer.h"

class LibLodController;

typedef LibLodController LibEntryHandleCollection;

enum
{
    LIB_LOD_LEVEL_CAPACITY = 8,
    LIB_LOD_OBJECT_CAPACITY = 64
};

/** Partial level-selection controller with primary vtable at 0x177960. */
class LibLodController : public LibTransform
{
public:
    /** @brief Initialize the level-selection controller. */
    LibLodController();

    virtual ~LibLodController();

    /**
     * @brief Report the controller kind.
     * @return Kind nine.
     */
    virtual s32 get_default_list_kind();

    /** @brief Select the active object range from the current transformed depth. */
    virtual void update();

    /**
     * @brief Copy level-selection state and inherited transform state.
     * @param source Source controller.
     */
    virtual void copy_state(const LibLodController* source);

    /**
     * @brief Store and apply an offset to the controller's position.
     * @param offset Position offset.
     */
    void apply_position_offset(const FieldVec4A& offset);

    /**
     * @brief Append a handle when the collection has fewer than sixty-four entries.
     * @param object Handle to append.
     */
    void lib_append_entry_handle(void* object);

    u8 position_offset_applied;
    u8 unk211[3];
    s32 object_count;
    s32 level_boundaries[LIB_LOD_LEVEL_CAPACITY];
    s32 level_count;
    s32 active_level;
    float range_minimums[LIB_LOD_LEVEL_CAPACITY];
    float range_maximums[LIB_LOD_LEVEL_CAPACITY];
    void* display_manager;
    void* objects[LIB_LOD_OBJECT_CAPACITY];
    u8 unk384[0xC];
    FieldVec4B position_offset;
};

/** Lib object whose update pass draws the renderer's frame, with vtable D_177940 in main data. */
class LibFrameDrawer : public LibListObject
{
public:
    virtual ~LibFrameDrawer();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Thirteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Draw the renderer's frame and wait for its packets, between two calls on the resident sound. */
    virtual void update();

    s32 frame_start_line;
    LibRenderer* renderer;
};

extern LibFrameDrawer* g_frame_drawer;

#endif
