#ifndef SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H
#define SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H

#include "types.h"
#include "overlays/1067-00/field_object.h"

struct FieldFlagTarget;
struct FieldItem10;
struct FieldPlaneOwner60;
struct FieldVec4A;
struct FieldVec4B;
class LibClass1788B0;

/** Partial FieldObject with vtable D_1511F0 in main data. */
class FieldShadowObject : public FieldObject
{
public:
    /** @brief Clear the item table, select mode two and mark the object type. */
    FieldShadowObject()
    {
        unka0 = 0;
        items = 0;
        count = 0;
        unkac = 2;
        unkad_0 = 0;
        set_type_bits(0x40);
    }

    virtual ~FieldShadowObject();

    /** @brief Run the item helper and clear the pending bit when an item source is present. */
    virtual void update();

    /**
     * @brief Virtual handler slot 11.
     * @param arg Argument whose meaning is not yet known.
     */
    virtual void apply_blend_mode(void* arg);

    /**
     * @brief Show or hide the targets of the active items with a mode.
     * @param enable Nonzero clears the targets' hidden bit; zero sets it.
     */
    virtual void set_models_visible(u8 enable);

    /** @brief Release the base object, then release every item target and free the item array. */
    virtual void release();

    /**
     * @brief Once per frame, find the shape the source stands on or in and follow it: on a floor take the source's height
     *        from the floor and flip the scale, on a body copy the body's matrix to the bound transform and mirror the
     *        position in its plane; then copy the source's transforms to the item targets. Without a shape, hide the item
     *        targets again.
     * @return Whether the owner is showing its items.
     */
    s32 follow_ground();

    /**
     * @brief Add a scene entry and its children to the item table, depth first, skipping unnamed entries and kinds
     * 0x17-0x1E.
     * @param manager Scene whose entries to walk.
     * @param handle Entry to add, or null.
     * @param count Items already in the table.
     * @return Items in the table afterwards.
     */
    s32 add_entry_tree(LibEntryManager* manager, void* handle, s32 count);

    /**
     * @brief Build the item table from a source object's scene: one item per named entry, then a drawable copy of each
     * renderable entry, linked to its parent's copy.
     * @param source Object whose scene (0x7C) and root entry (0x80) are copied.
     */
    void build_items(FieldObject* source);

    void* unka0;
    FieldItem10* items;
    s32 count;
    s8 unkac;
    u8 unkad_0 : 1;
    u8 unkad_1_7 : 7;
    u8 unkae[2];
};

/** Partial object with a plane at offset 0x60: normal in x, y and z, distance in w. */
struct FieldPlaneOwner60
{
    /**
     * @brief Mirror a point in the owner's plane.
     * @param point Point to mirror.
     * @return The mirrored point, with w = 1.
     */
    FieldVec4B mirror_point(const FieldVec4A& point) const;

    u8 unk00[0x60];
    FieldVec4A plane;
};

#endif
