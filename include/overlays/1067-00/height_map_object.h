#ifndef SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/height_grid.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"

class FieldClass151260;
class FieldMapObject;
struct FieldHeightEntry;
struct FieldShapeListOwner20;
struct FieldState270EE0;
struct FieldState2C;
struct FieldVec4A;
struct LibAnimation;

/**
 * @brief Reset two words, store a float value and set a bit.
 * @param object Receiver to update.
 * @param value Integer converted to the float value.
 */
void func_002077B0(FieldState2C* object, int value);

/** @brief Return the type value for the D_154BB0 callback table. */
s32 func_0026EED0(const void* object);

/**
 * @brief Detach and queue the receiver.
 * @param object Receiver to detach and queue.
 */
void func_0026EEA0(void* object);

/**
 * @brief Forward to the FieldShapedObject handler at 0x20BF50.
 * @param object Receiver, passed through unchanged.
 * @param resource Resource, passed through unchanged.
 * @param first Unused.
 * @param second Unused.
 */
void func_0026F670(void* object, void* resource, s32 first, s32 second);

/**
 * @brief Clear flag bit 0, store two words, and update flag bit 1.
 * @param object Receiver to update.
 * @param value Word stored at offset 0x1D0.
 * @param flags Word stored at offset 0x1E0 and tested for bit 1.
 */
void func_00270EE0(FieldState270EE0* object, u32 value, u32 flags);

/**
 * @brief Find a context entry by key and return its value pointer.
 * @param context Context containing entries.
 * @param key Entry key.
 * @return Value of the selected entry, or null when no entry has the key.
 */
void* field_context_get_entry_value(void* context, u32 key);

/**
 * @brief Start the state driving an actor from a position.
 * @param object State to start.
 * @param position Position to test, in the space of the state's matrix.
 * @param actor Actor to drive.
 * @param key Key stored with the state.
 * @param value Word stored at offset 0xD4.
 */
void start_actor_drive(FieldFadeState289EF0* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 value);

/**
 * @brief Set up the state's geometry from its linked objects the first time it is called.
 * @param object State to update.
 */
void setup_geometry(FieldFadeState289EF0* object);

/**
 * @brief Bind the state to a door node, read the door kind from its name and find its knobs.
 * @param object State to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 bind_door_node(FieldFadeState289EF0* object, void* node, LibEntryManager* entries, LibAnimation* animation);

class LibClass175530;

/** Height grid with the vertical band it covers. */
struct FieldHeightEntry
{
    /**
     * @brief Copy the grid and its band.
     * @param other Entry to copy.
     * @return This entry.
     */
    FieldHeightEntry& operator=(const FieldHeightEntry& other);

    /**
     * @brief Query a height entry's grid at a point inside its band.
     * @param point Point to query.
     * @param height Receives the grid height.
     * @param range Margin added to the band; zero skips the band test.
     * @return One with the height written, or zero outside the band or the grid.
     */
    bool query_height(const FieldVec4A* point, float* height, s16 range);

    /**
     * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
     *        holes skipped, in world space.
     * @param grid Grid transform.
     */
    void bind_grid(LibClass175530* grid);

    LibClass175530* grid;
    s16 top;
    s16 bottom;
};

/** Partial FieldShapedObject with vtable D_154C10 in main data, an owned child at offset 0xD8 and two node lists. */
/** Area a height grid covers on the ground plane. */
struct FieldHeightBounds
{
    FieldHeightBounds()
    {
        max_z = 0.0f;
        max_x = 0.0f;
        min_z = 0.0f;
        min_x = 0.0f;
    }

    float min_x;
    float min_z;
    float max_x;
    float max_z;
};

class FieldMapObject : public FieldShapedObject
{
public:
    FieldMapObject();

    /** @brief Destroy the object. */
    virtual ~FieldMapObject();

    /** @brief Detach and delete the child, release the base object and notify the field context. */
    virtual void release();

    /** @brief Apply a pending scene show request once the gate allows it, then update the actor and both lists. */
    virtual void update();

    /** @brief Under the field heap, re-add the child, rebuild its scene data, reset the actor and its shapes, and refresh. */
    virtual void restore_visibility();

    /**
     * @brief Add a keyed animation entry to the map's animation list, when it has one.
     * @param data Animation resource.
     * @param key Key the entry is looked up by.
     */
    void add_animation(void* data, u32 key);

    /**
     * @brief Hand the scene over to a fader that releases it in two frames, restore the camera, then run the base reset.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Test the inherited gate while the field context permits it.
     * @return False when context flag bit 5 at offset 0xF5 is clear, context
     *         bit 7 at offset 0xDD is set, or context bit 1 at offset 0xDE is set;
     *         otherwise the inherited gate result.
     */
    virtual bool is_active();

    /**
     * @brief Reset the actor and release its child, both node lists, its height entries and the buffer at 0x1F4.
     */
    void reset_and_release();

    /**
     * @brief Create a door state for each door node, apply its named settings, then free the settings table.
     */
    void create_door_states();

    /**
     * @brief Load the object's scene, then build its height entries and the cell grid that says which entries cover
     *        each 1000-unit cell.
     */
    void load_scene_and_heights();

    /**
     * @brief Collect the ground heights under a point: from the height entries of the point's grid cell (or every entry
     *        when there is no cell grid), then from the shape lists when asked to.
     * @param point Point to test; without a cell grid its w is set to one.
     * @param heights Receives up to eight heights.
     * @param range Margin added to each entry's band; zero skips the band test.
     * @param use_shapes Nonzero to also cast a ray down through the shape lists.
     * @return How many heights were stored.
     */
    s32 collect_heights(const FieldVec4A* point, float* heights, s16 range, bool use_shapes);

    FieldVec4A unkc0;
    FieldHeightEntry* height_entries;
    s32 height_entry_count;
    FieldClass151260* animations;
    FieldUpdateList unkdc;
    FieldUpdateList unk154;
    u32 unk1cc;
    u32 unk1d0;
    void* unk1d4;
    u32 unk1d8;
    u32 unk1dc;
    u32 unk1e0;
    FieldHeightBounds cell_bounds;
    u32* cell_masks;
    s8 cell_columns;
    s8 cell_rows;
    u8 unk1fa_0 : 1;
    u8 unk1fa_1 : 1;
    u8 unk1fa_2 : 1;
    u8 unk1fa_3 : 1;
    u8 unk1fa_4_7 : 4;
};

/** Partial receiver containing a list sentinel and its count word. */
struct FieldShapeListOwner20
{
    /**
     * @brief Test the shape entries with a temporary borrowed attribute resource.
     * @param query Input passed to the shape predicate.
     * @return One when a shape passes the predicate, otherwise zero.
     */
    s32 test_with_borrowed_attributes(void* query);

    u8 unk00[0x10];
    u8 unk10[8];
    FieldShapeEntry* next;
    u32 count;
};

#endif
