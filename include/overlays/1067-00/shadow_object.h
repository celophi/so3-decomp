#ifndef SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H
#define SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H

#include "types.h"
#include "overlays/1067-00/field_object.h"

struct FieldReflectionPart;
struct FieldVec4A;
struct FieldVec4B;

/**
 * Mirror image of a field object in the map's reflective floors and walls, with vtable D_1511F0 in main data. It
 * keeps one part per named entry of the source object's scene: a model copy for each renderable entry, a transform
 * copy for the rest.
 */
class FieldReflectionObject : public FieldObject
{
public:
    /** @brief Start with no source and no parts, shown, and mark the object type. */
    FieldReflectionObject()
    {
        source_object = 0;
        items = 0;
        count = 0;
        show_state = 2;
        updated = 0;
        set_type_bits(FIELD_TYPE_REFLECTION);
    }

    virtual ~FieldReflectionObject();

    /** @brief Follow the source object once this frame, then allow the next frame's update. */
    virtual void update();

    /**
     * @brief Store a blend mode and apply it and the object's colour to the model parts.
     * @param mode Blend mode, or BLEND_MODE_KEEP to keep the stored one.
     */
    virtual void apply_blend_mode(s32 mode);

    /**
     * @brief Show or hide the model parts that copy shadow models.
     * @param enable Nonzero to show.
     */
    virtual void set_models_visible(u8 enable);

    /** @brief Release the base object, then release every part's copy and free the parts. */
    virtual void release();

    /**
     * @brief Once per frame, find the mirror shape the source stands on or in and follow it: on a floor stand on the
     *        floor upside down, in a wall copy the wall's mirror matrix and mirror the position in its plane; then copy
     *        the source's transforms to the parts. Without a mirror, hide the model parts again.
     * @return Whether the reflection is shown.
     */
    s32 update_reflection();

    /**
     * @brief Add a scene entry and its children to the parts, depth first, skipping unnamed entries and kinds
     * 0x17-0x1E.
     * @param manager Scene whose entries to walk.
     * @param handle Entry to add, or null.
     * @param count Parts already added.
     * @return Parts added afterwards.
     */
    s32 add_entry_tree(LibEntryManager* manager, void* handle, s32 count);

    /**
     * @brief Build the parts from a source object's scene: one part per named entry, then a model copy of each
     * renderable entry, linked to its parent's copy.
     * @param source Object to reflect.
     */
    void build_items(FieldObject* source);

    FieldObject* source_object;
    FieldReflectionPart* items;
    s32 count;
    s8 show_state;
    u8 updated : 1;
    u8 unkad_1_7 : 7;
    u8 unkae[2];
};

#endif
