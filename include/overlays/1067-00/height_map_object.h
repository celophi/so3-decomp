#ifndef SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_HEIGHT_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/height_grid.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"

#ifdef __cplusplus
class FieldClass154C10;
struct FieldHeightEntry;
struct FieldShapeListOwner20;
struct FieldState270EE0;
struct FieldState2C;
struct FieldVec4A;
struct LibAnimation;
#else
typedef struct FieldClass154C10 FieldClass154C10;
typedef struct FieldHeightEntry FieldHeightEntry;
typedef struct FieldShapeListOwner20 FieldShapeListOwner20;
typedef struct FieldState270EE0 FieldState270EE0;
typedef struct FieldState2C FieldState2C;
typedef struct FieldVec4A FieldVec4A;
typedef struct LibAnimation LibAnimation;
#endif

#ifdef __cplusplus

extern "C" {

/**
 * @brief Query a height entry's grid at a point inside its band.
 * @param entry Entry to query.
 * @param point Point to query.
 * @param height Receives the grid height.
 * @param range Margin added to the band; zero skips the band test.
 * @return One with the height written, or zero outside the band or the grid.
 */
bool func_0026EEE0(FieldHeightEntry* entry, const FieldVec4A* point, float* height, s16 range);

/**
 * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
 *        holes skipped, in world space.
 * @param entry Entry to fill.
 * @param grid Grid transform.
 */
void func_0026EFA0(FieldHeightEntry* entry, LibClass175530* grid);

/**
 * @brief Reset the actor and release its child, both node lists, its height entries and the buffer at 0x1F4.
 * @param object Actor to release.
 */
void func_0026F3A0(FieldClass154C10* object);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Reset two words, store a float value and set a bit.
 * @param object Receiver to update.
 * @param value Integer converted to the float value.
 */
void func_002077B0(FieldState2C* object, int value);

/**
 * @brief Test the shape entries with a temporary borrowed attribute resource.
 * @param object Shape list owner.
 * @param query Input passed to the shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 func_0020D060(FieldShapeListOwner20* object, void* query);

/**
 * @brief Create shape nodes and optional animation attachments.
 * @param object Shape data and destination lists.
 * @param context Optional animation context.
 */
void func_0020DDD0(struct FieldClass151640* object, struct FieldContext26FF70* context);

/**
 * @brief Detach and delete an optional shape node.
 * @param object Shape list owner.
 * @param node Node to remove, or null.
 */
void func_0020E090(struct FieldClass151640* object, struct FieldListObject* node);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Return the type value for the D_154BB0 callback table. */
s32 func_0026EED0(const void* object);

/**
 * @brief Detach and queue the receiver.
 * @param object Receiver to detach and queue.
 */
void func_0026EEA0(void* object);

/**
 * @brief Forward to the FieldClass151510 handler at 0x20BF50.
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
 * @brief Apply the receiver's field values and update its active context.
 * @param root Receiver holding the values and context.
 */
void func_0026FF70(FieldRoot26FF70* root);

/**
 * @brief Start the state driving an actor from a position.
 * @param object State to start.
 * @param position Position to test, in the space of the state's matrix.
 * @param actor Actor to drive.
 * @param key Key stored with the state.
 * @param value Word stored at offset 0xD4.
 */
void func_0028A260(FieldFadeState289EF0* object, const FieldVec4A* position, FieldClass152430* actor, s32 key, s32 value);

/**
 * @brief Set up the state's geometry from its linked objects the first time it is called.
 * @param object State to update.
 */
void func_0028B0E0(FieldFadeState289EF0* object);

/**
 * @brief Bind the state to a door node, read the door kind from its name and find its knobs.
 * @param object State to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 func_0028BA70(FieldFadeState289EF0* object, void* node, LibEntryManager* entries, LibAnimation* animation);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/** Height grid with the vertical band it covers. */
struct FieldHeightEntry
{
    /**
     * @brief Copy the grid and its band.
     * @param other Entry to copy.
     * @return This entry.
     */
    FieldHeightEntry& operator=(const FieldHeightEntry& other);

    LibClass175530* grid;
    s16 top;
    s16 bottom;
};

/** Partial FieldClass151510 with vtable D_154C10 in main data, an owned child at offset 0xD8 and two node lists. */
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

class FieldClass154C10 : public FieldClass151510
{
public:
    FieldClass154C10();

    /** @brief Destroy the object. */
    virtual ~FieldClass154C10();

    /** @brief Detach and delete the child, release the base object and notify the field context. */
    virtual void func_001DD7B0();

    /** @brief Apply a pending scene show request once the gate allows it, then update the actor and both lists. */
    virtual void update();

    /** @brief Under the field heap, re-add the child, rebuild its scene data, reset the actor and its shapes, and refresh. */
    virtual void func_00204210();

    /**
     * @brief Hand the scene over to a fader that releases it in two frames, restore the camera, then run the base reset.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Test the inherited gate while the field context permits it.
     * @return False when context flag bit 5 at offset 0xF5 is clear, context
     *         bit 7 at offset 0xDD is set, or context bit 1 at offset 0xDE is set;
     *         otherwise the inherited gate result.
     */
    virtual bool func_00204420();

    FieldVec4A unkc0;
    FieldHeightEntry* height_entries;
    s32 height_entry_count;
    FieldListObject* unkd8;
    FieldClass1502A0 unkdc;
    FieldClass1502A0 unk154;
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
    u8 unk00[0x10];
    u8 unk10[8];
    FieldClass151620* next;
    u32 count;
};
#endif

#endif
