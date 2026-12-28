#ifndef SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/height_grid.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"

class FieldMapAnimationList;
class FieldMapObject;
struct FieldHeightEntry;
struct FieldDoorSetting;
struct FieldVec4A;
struct LibAnimation;

/** Map flag bits a map object takes from its map data. */
enum
{
    MAP_FLAG_SHAPE_HEIGHTS = 0x2,

    /** The map's named actors drop an item when they break. */
    MAP_FLAG_NAMED_ACTORS_DROP_ITEMS = 0x80
};

/**
 * @brief Give a map object its shape resource (its ATRM block) through FieldShapedObject's handler.
 * @param object Map object.
 * @param resource Shape resource.
 * @param first Unused.
 * @param second Unused.
 */
void set_map_shape_resource(void* object, void* resource, s32 first, s32 second);

/**
 * @brief Give a map object its map data (its MAP block), which it then releases itself, and its map flags.
 * @param object Map object.
 * @param map_data Map data buffer.
 * @param flags Map flags, MAP_FLAG_ bits.
 */
void set_map_data(FieldMapObject* object, u32 map_data, u32 flags);

/**
 * @brief Have an actor open a door: walk it to the door's stand point on its side, or start an automatic door at once.
 * @param object Door to open.
 * @param position Actor's position relative to the door.
 * @param actor Actor opening the door.
 * @param key ID of the actor, kept as the door's key.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 */
void open_door_for_actor(FieldDoor* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 sound);

/**
 * @brief Set up a door's geometry once: its centre, its world-to-door matrix, and the stand and face points of each
 * side.
 * @param object Door to set up.
 */
void setup_door_geometry(FieldDoor* object);

/**
 * @brief Bind the door to its scene node, read the door kind from the node's name and find its knobs.
 * @param object Door to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 bind_door_node(FieldDoor* object, void* node, LibEntryManager* entries, LibAnimation* animation);

class LibHeightGridTransform;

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
    void bind_grid(LibHeightGridTransform* grid);

    LibHeightGridTransform* grid;
    s16 top;
    s16 bottom;
#ifdef SO3_FIELD_1070
    char name[0x11];
#endif
};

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

/**
 * @brief One of a field's map objects: its scene, height grids, doors, light flickers, animations and script data,
 *        with vtable D_154C10 in main data.
 */
class FieldMapObject : public FieldShapedObject
{
public:
    /** @brief Start with no data, white colour modulation and every flag clear, and mark the type as a map object. */
    FieldMapObject();

    /** @brief Destroy the object. */
    virtual ~FieldMapObject();

    /** @brief Release the animation list and the base object, then put the camera's motion states back. */
    virtual void release();

    /** @brief Show the scene once it is loaded and the object is active, then update the object, doors and light flickers. */
    virtual void update();

    /**
     * @brief Under the field heap, re-add the animation list, replay the map animation and recreate the doors, bind the
     *        shapes and character reflections, and add the light flickers.
     */
    virtual void restore_visibility();

    /**
     * @brief Add a keyed animation entry to the map's animation list, when it has one.
     * @param data Animation resource.
     * @param key Key the entry is looked up by.
     */
    void add_animation(void* data, u32 key);

    /**
     * @brief Test whether the animation with a key is playing.
     * @param key Animation key.
     * @return One while it plays, or zero when it doesn't or no animation has the key.
     */
    s32 is_animation_playing(u32 key);

    /**
     * @brief Find the animation with a key.
     * @param key Animation key.
     * @return The animation, or null when no entry has the key.
     */
    LibAnimation* find_animation(u32 key);

    /**
     * @brief Start the animation with a key from the beginning.
     * @param key Animation key.
     * @param value Integer the entry stores as a float.
     */
    void start_animation(u32 key, s32 value);

    /**
     * @brief Bind the shape channel to the shape data and scene, then create its shape nodes with the map's animation
     *        when it has one.
     */
    virtual void bind_shape_channel();

    /**
     * @brief Create the map shape channel unless the object has one.
     * @return Always 1.
     */
    virtual s32 allocate_shape_channel();

    /**
     * @brief Set the colour modulation of every renderable entry, then remember it.
     * @param color Colour modulation.
     */
    void set_colour_modulation(const LibVector4* color);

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
     * @brief Unload the object and release its animation list, doors, light flickers, height entries and cell grid.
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

#ifdef SO3_FIELD_1070
    /**
     * @brief Collect the names of the ground under a point: the scene names of the height grids the point is on, then
     *        'ATR' when a ray down through the shape channel hits a shape close under it.
     * @param point Point to test; its w is set to one when there are height entries.
     * @param names Receives the names.
     * @param max_count Stop once this many grid names were stored.
     * @return How many names were stored.
     */
    s32 collect_ground_names(FieldVec4A* point, char (*names)[17], s32 max_count);
#endif

    FieldVec4A color_modulation;
    FieldHeightEntry* height_entries;
    s32 height_entry_count;
    FieldMapAnimationList* animations;
    FieldUpdateList doors;
    FieldUpdateList light_flickers;
    FieldDoorSetting* door_settings;
    u32 map_data;
    void* animation_data;
    u32 script_data;
    // The older Field build (1070-00) keeps no script messages here or in the loader.
#ifndef SO3_FIELD_1070
    u32 script_messages;
#endif
    u32 map_flags;
    FieldHeightBounds cell_bounds;
    u32* cell_masks;
    s8 cell_columns;
    s8 cell_rows;
    u8 keeps_map_data : 1;
    u8 shape_heights : 1;
    u8 show_scene_pending : 1;
    u8 script_buffers_taken : 1;
    u8 unk1fa_4_7 : 4;
#ifdef SO3_FIELD_1070
    class FieldGroundGrid* ground_grid;
    float ground_grid_spacing;
#endif
};

#endif
