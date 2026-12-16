#ifndef SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H
#define SO3_OVERLAYS_1067_00_SHADOW_OBJECT_H

#include "types.h"
#include "overlays/1067-00/field_object.h"

#ifdef __cplusplus
struct FieldFlagTarget;
struct FieldItem10;
struct FieldPlaneOwner60;
struct FieldVec4A;
struct FieldVec4B;
class LibClass1788B0;
#else
typedef struct FieldFlagTarget FieldFlagTarget;
typedef struct FieldItem10 FieldItem10;
typedef struct FieldPlaneOwner60 FieldPlaneOwner60;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibClass1788B0 LibClass1788B0;
#endif

#ifdef __cplusplus

/**
 * @brief Mirror a point in the owner's plane.
 * @param owner Object holding the plane: normal in x, y and z, distance in w.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
extern "C" FieldVec4B func_0020C360(const FieldPlaneOwner60* owner, const FieldVec4A& point);

/** Partial FieldClass150F90 with vtable D_1511F0 in main data. */
class FieldClass1511F0 : public FieldClass150F90
{
public:
    /** @brief Clear the item table, select mode two and mark the object type. */
    FieldClass1511F0()
    {
        unka0 = 0;
        items = 0;
        count = 0;
        unkac = 2;
        unkad_0 = 0;
        set_type_bits(0x40);
    }

    virtual ~FieldClass1511F0();

    /** @brief Run the item helper and clear the pending bit when an item source is present. */
    virtual void update();

    /**
     * @brief Virtual handler slot 11.
     * @param arg Argument whose meaning is not yet known.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Show or hide the targets of the active items with a mode.
     * @param enable Nonzero clears the targets' hidden bit; zero sets it.
     */
    virtual void func_002042A0(u8 enable);

    /** @brief Release the base object, then release every item target and free the item array. */
    virtual void func_001DD7B0();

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
    u8 unk00[0x60];
    FieldVec4A plane;
};
#endif

#endif
