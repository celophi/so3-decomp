#ifndef SO3_OVERLAYS_1067_00_TEXT_002BE0A0_H
#define SO3_OVERLAYS_1067_00_TEXT_002BE0A0_H

#include "types.h"

#ifdef __cplusplus
#include "overlays/1067-00/field_class_154EF0.h"

/** Partial FieldClass154E20 object with vtable D_159DD0 in main data. */
class FieldClass159DD0 : public FieldClass154E20
{
public:
    /** @brief Start with key 10. */
    FieldClass159DD0()
    {
        key = 10;
    }

    virtual ~FieldClass159DD0();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();
};

/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
extern "C" void func_002BE0A0(struct LibDrawSettings* settings);
#endif

/** Partial D_159B60 field object with its current entry index. */
typedef struct FieldObject159B60
{
    u8 unk00[0x28];
    u32 current;
} FieldObject159B60;

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Return the signed category for the D_159B60 callback table. */
s32 func_002BE180(const FieldObject159B60* object);

/** @brief Reset the current entry index. */
void func_002BE190(FieldObject159B60* object);

/** @brief Return the fixed distance limit for the field object. */
float func_002BE1A0(const FieldObject159B60* object);

/** @brief Report that the field object is active. */
u8 func_002BE1C0(const FieldObject159B60* object);

/** @brief Default callback for the field object. */
void func_002BE410(FieldObject159B60* object);

#ifdef __cplusplus
}
#endif

#endif
