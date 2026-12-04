#include "include_asm.h"
#include "overlays/lib/height_grid.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/grid_settings.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/scene_objects.h"
#include "main/object_list.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/particle_grid.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"

typedef struct WordSetterOwnertext_0046AE20
{
    u8 unk00[0x48];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
    u8 unk54[0x5C];
    u32 unkb0;
    u32 unkb4;
    u32 unkb8;
    u32 unkbc;
} WordSetterOwnertext_0046AE20;

typedef struct ByteSourceStateOwnertext_0046AE20 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; const u8* sourceA0; u32 valueA4; } ByteSourceStateOwnertext_0046AE20;

extern "C" {
    void func_0047A130(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair, const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    s32 func_00479C90(const ByteSourceStateOwnertext_0046AE20* object);

    s32 func_00479D30(const ByteSourceStateOwnertext_0046AE20* object);
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    type_id = type;
}

/**
 * @brief Set all four components to one value.
 * @param value Value for every component.
 */
inline LibClass173490Entry::LibClass173490Entry(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Free the grid unless it is borrowed, then destroy the transform. */
LibClass175530::~LibClass175530()
{
    if (!grid_is_borrowed)
    {
        delete grid;
    }
}

/** @brief Destroy the grid. */
LibClass1755C0::~LibClass1755C0()
{
}

s32 func_00479840(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass175690::~LibClass175690()
{
}

/** @brief Destroy the grid. */
LibClass175830::~LibClass175830()
{
}

s32 func_00479950(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass1759D0::~LibClass1759D0()
{
}

s32 func_004799E0(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass175C40::~LibClass175C40()
{
}

/** @brief Destroy the grid. */
LibClass175EB0::~LibClass175EB0()
{
}

s32 func_00479AF0(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass176120::~LibClass176120()
{
}

/** @brief Destroy the grid. */
LibClass176390::~LibClass176390()
{
}

s32 func_00479C00(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass176600::~LibClass176600()
{
}

/**
 * @brief Test whether the source byte at receiver offset 0xA0 isn't 1.
 * @param object Receiver.
 * @return Nonzero unless the source byte is 1.
 */
s32 func_00479C90(const ByteSourceStateOwnertext_0046AE20* object)
{
    return *object->sourceA0 != 1;
}

/** @brief Destroy the grid. */
LibClass1767A0::~LibClass1767A0()
{
}

/**
 * @brief Test whether the source byte at receiver offset 0xA0 isn't 1.
 * @param object Receiver.
 * @return Nonzero unless the source byte is 1.
 */
s32 func_00479D30(const ByteSourceStateOwnertext_0046AE20* object)
{
    return *object->sourceA0 != 1;
}

/** @brief Destroy the grid. */
LibClass176A10::~LibClass176A10()
{
}

s32 func_00479DD0(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass176BB0::~LibClass176BB0()
{
}

s32 func_00479E60(void* object)
{
    return 0;
}

/** @brief Destroy the grid. */
LibClass176D50::~LibClass176D50()
{
}

/**
 * @brief Append a key and an optional value to a fixed-capacity keyed list; full lists ignore it.
 * @param list List to append to.
 * @param key Key byte.
 * @param value Value to copy, or null to leave the slot's value unchanged.
 */
void func_00479EF0(LibKeyedVectorList* list, u8 key, const LibFloat4* value)
{
    if (list->count < list->capacity)
    {
        list->keys[list->count] = key;

        if (value)
        {
            *(unsigned __int128*)&list->values[list->count] = *(const unsigned __int128*)value;
        }

        list->count++;
    }
}

/**
 * @brief Append a key and an optional value to a fixed-capacity keyed list; full lists ignore it.
 * @param list List to append to.
 * @param key Key byte.
 * @param value Value to copy, or null to leave the slot's value unchanged.
 */
void func_00479F50(LibKeyedVectorList* list, u8 key, const LibFloat4* value)
{
    if (list->count < list->capacity)
    {
        list->keys[list->count] = key;

        if (value)
        {
            *(unsigned __int128*)&list->values[list->count] = *(const unsigned __int128*)value;
        }

        list->count++;
    }
}

void func_00479FB0(void* object)
{
}

s32 func_00479FC0(void* object)
{
    return 1;
}

/** Store the word at receiver offset 0xB8. */
void func_00479FD0(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkb8 = value;
}

/** Return the word at receiver offset 0xB8. */
u32 func_00479FE0(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkb8;
}

/** Store the word at receiver offset 0xBC. */
void func_00479FF0(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkbc = value;
}

/** Return the word at receiver offset 0xBC. */
u32 func_0047A000(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkbc;
}

extern "C" void func_0047A010(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair, const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    u8* state = reinterpret_cast<u8*>(cell);
    state[0x130] = 0;
    state[0x132] = 0;
    state[0x131] = 0;
    state[0x133] = 0;
    func_0047A130(object, cell, row, index, position_step, angle_pair, axis_radii, angle_step, radius_step);
}

extern "C" {
void func_0047A540(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

void func_0047A040(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    u8* state = reinterpret_cast<u8*>(cell);
    state[0x130] = 0;
    state[0x132] = 0;
    state[0x131] = 0;
    state[0x133] = 0;
    func_0047A540(object, cell, row, index, source);
}

typedef struct ByteGetterOwnertext_0046AE20
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e[0x8];
    u8 unk56;
} ByteGetterOwnertext_0046AE20;

typedef struct ByteSetterOwnertext_0046AE20
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e;
    u8 unk4f;
    u8 unk50[0x4];
    u8 unk54;
    u8 unk55;
    u8 unk56;
} ByteSetterOwnertext_0046AE20;

typedef struct LibFloatFieldOwner0046AE20
{
    u8 unk00[0x28];
    float unk28;
    u8 unk2c[4];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
} LibFloatFieldOwner0046AE20;

typedef struct TwoWordClearArgStateOwnertext_0046AE20 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; void* unkA0; void* unkA4; } TwoWordClearArgStateOwnertext_0046AE20;

typedef struct FourQuadwordCopyTargetOwnertext_0046AE20
{
    u8 pad00[0x2C];
    u32 unk2C;
    u8 pad30[0x30];
    unsigned __int128 values60[4];
} FourQuadwordCopyTargetOwnertext_0046AE20;

typedef struct FourQuadwordCopySourceOwnertext_0046AE20
{
    u8 pad00[0x150];
    unsigned __int128 values150[4];
} FourQuadwordCopySourceOwnertext_0046AE20;

/** Store the word at receiver offset 0xB0. */
void func_0047A070(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkb0 = value;
}

/** Return the word at receiver offset 0xB0. */
u32 func_0047A080(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkb0;
}

/** Store the word at receiver offset 0xB4. */
void func_0047A090(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkb4 = value;
}

/** Return the word at receiver offset 0xB4. */
u32 func_0047A0A0(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkb4;
}

/** Store the word at receiver offset 0xB0. */
void func_0047A0B0(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkb0 = value;
}

/** Return the word at receiver offset 0xB0. */
u32 func_0047A0C0(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkb0;
}

/** Store the word at receiver offset 0xB4. */
void func_0047A0D0(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unkb4 = value;
}

/** Return the word at receiver offset 0xB4. */
u32 func_0047A0E0(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unkb4;
}

s32 func_0047A0F0(void* object)
{
    return 0;
}

s32 func_0047A100(void* object)
{
    return 0;
}

s32 func_0047A110(void* object)
{
    return 0;
}

s32 func_0047A120(void* object)
{
    return 0;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047A130(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047A540(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A640(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A650(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047A660(void* object)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047A670(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047A680(const void* object)
{
    const ByteGetterOwnertext_0046AE20* receiver = (const ByteGetterOwnertext_0046AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A690(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047A6A0(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047A6B0(const void* object)
{
    const ByteGetterOwnertext_0046AE20* receiver = (const ByteGetterOwnertext_0046AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A6C0(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047A6D0(void* object)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047A6E0(void* object)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047A6F0(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047A700(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047A710(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047A720(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047A730(void* object, u32 value)
{
    WordSetterOwnertext_0046AE20* receiver = (WordSetterOwnertext_0046AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047A740(const void* object)
{
    const WordGetterOwnertext_0046AE20* receiver = (const WordGetterOwnertext_0046AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047A750(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A760(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047A770(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A780(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk40 = value;
}

void func_0047A790(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0046AE20* receiver = (ByteSourceStateOwnertext_0046AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047A7D0(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0046AE20* receiver = (TwoWordClearArgStateOwnertext_0046AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A800(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk38 = value;
}

void func_0047A810(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0046AE20* receiver = (FourQuadwordCopyTargetOwnertext_0046AE20*)object;
    const FourQuadwordCopySourceOwnertext_0046AE20* values = (const FourQuadwordCopySourceOwnertext_0046AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047A840(void* object)
{
}

s32 func_0047A850(void* object)
{
    return 1;
}

typedef struct MappedEntry0047A860
{
    u8 unk00[0x120];
} MappedEntry0047A860;

typedef struct MappedOwner0047A860
{
    u8 unk00[0x14];
    MappedEntry0047A860* entries;
} MappedOwner0047A860;

void* func_0047A860(const void* object, s32 index)
{
    const MappedOwner0047A860* owner = (const MappedOwner0047A860*)object;
    MappedEntry0047A860* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0xF0;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047A890(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047ACA0(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADA0(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADB0(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047ADC0(void* object)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047ADD0(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047ADE0(const void* object)
{
    const ByteGetterOwnertext_0046AE20* receiver = (const ByteGetterOwnertext_0046AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADF0(void* object, float value)
{
    LibFloatFieldOwner0046AE20* receiver = (LibFloatFieldOwner0046AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047AE00(void* object, u8 value)
{
    ByteSetterOwnertext_0046AE20* receiver = (ByteSetterOwnertext_0046AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047AE10(const void* object)
{
    const ByteGetterOwnertext_0046AE20* receiver = (const ByteGetterOwnertext_0046AE20*)object;
    return receiver->unk56;
}
}

typedef struct ByteGetterOwnertext_0047AE20
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e[0x8];
    u8 unk56;
} ByteGetterOwnertext_0047AE20;

typedef struct ByteSetterOwnertext_0047AE20
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e;
    u8 unk4f;
    u8 unk50[0x4];
    u8 unk54;
    u8 unk55;
    u8 unk56;
} ByteSetterOwnertext_0047AE20;

typedef struct WordSetterOwnertext_0047AE20
{
    u8 unk00[0x48];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
} WordSetterOwnertext_0047AE20;

typedef struct LibFloatFieldOwner0047AE20
{
    u8 unk00[0x28];
    float unk28;
    u8 unk2c[4];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
} LibFloatFieldOwner0047AE20;

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AE20(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047AE30(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047AE40(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047AE50(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047AE60(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047AE70(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047AE80(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047AE90(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047AEA0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047AEB0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AEC0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047AED0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AEE0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

typedef struct ByteSourceStateOwnertext_0047AE20 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; const u8* sourceA0; u32 valueA4; } ByteSourceStateOwnertext_0047AE20;
typedef struct TwoWordClearArgStateOwnertext_0047AE20 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; void* unkA0; void* unkA4; } TwoWordClearArgStateOwnertext_0047AE20;
typedef struct FourQuadwordCopyTargetOwnertext_0047AE20
{
    u8 pad00[0x2C];
    u32 unk2C;
    u8 pad30[0x30];
    unsigned __int128 values60[4];
} FourQuadwordCopyTargetOwnertext_0047AE20;
typedef struct FourQuadwordCopySourceOwnertext_0047AE20
{
    u8 pad00[0x150];
    unsigned __int128 values150[4];
} FourQuadwordCopySourceOwnertext_0047AE20;

void func_0047AEF0(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047AF30(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AF60(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047AF70(void* object)
{
}

s32 func_0047AF80(void* object)
{
    return 0;
}

void func_0047AF90(void* object)
{
}

s32 func_0047AFA0(void* object)
{
    return 0;
}

void func_0047AFB0(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047AFE0(void* object)
{
}

s32 func_0047AFF0(void* object)
{
    return 1;
}

typedef struct MappedEntry0047B000
{
    u8 unk00[0xF0];
} MappedEntry0047B000;

typedef struct MappedOwner0047B000
{
    u8 unk00[0x14];
    MappedEntry0047B000* entries;
} MappedOwner0047B000;

/**
 * @brief Return the mapped entry at offset 0xF0 of an indexed 0xF0-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The mapped entry, or null when the record address is null.
 */
extern "C" void* func_0047B000(const void* object, s32 index)
{
    const MappedOwner0047B000* owner = (const MappedOwner0047B000*)object;
    MappedEntry0047B000* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0xF0;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047B030(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047B440(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B540(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B550(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047B560(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047B570(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047B580(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B590(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047B5A0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047B5B0(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B5C0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047B5D0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047B5E0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047B5F0(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047B600(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047B610(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047B620(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047B630(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047B640(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047B650(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B660(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047B670(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B680(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047B690(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047B6D0(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B700(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047B710(void* object)
{
}

s32 func_0047B720(void* object)
{
    return 0;
}

void func_0047B730(void* object)
{
}

s32 func_0047B740(void* object)
{
    return 0;
}

void func_0047B750(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047B780(void* object)
{
}

s32 func_0047B790(void* object)
{
    return 1;
}

typedef struct MappedEntry0047B7A0
{
    u8 unk00[0xB0];
} MappedEntry0047B7A0;

typedef struct MappedOwner0047B7A0
{
    u8 unk00[0x14];
    MappedEntry0047B7A0* entries;
} MappedOwner0047B7A0;

/**
 * @brief Return the mapped entry at offset 0x80 of an indexed 0xB0-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The mapped entry, or null when the record address is null.
 */
extern "C" void* func_0047B7A0(const void* object, s32 index)
{
    const MappedOwner0047B7A0* owner = (const MappedOwner0047B7A0*)object;
    MappedEntry0047B7A0* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x80;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047B7D0(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047BBE0(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BCE0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BCF0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047BD00(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047BD10(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047BD20(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BD30(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047BD40(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047BD50(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BD60(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047BD70(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047BD80(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047BD90(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047BDA0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047BDB0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047BDC0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047BDD0(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047BDE0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047BDF0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BE00(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047BE10(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BE20(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047BE30(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047BE70(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BEA0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047BEB0(void* object)
{
}

s32 func_0047BEC0(void* object)
{
    return 0;
}

void func_0047BED0(void* object)
{
}

s32 func_0047BEE0(void* object)
{
    return 0;
}

void func_0047BEF0(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047BF20(void* object)
{
}

s32 func_0047BF30(void* object)
{
    return 1;
}

typedef struct MappedEntry0047BF40
{
    u8 unk00[0x80];
} MappedEntry0047BF40;

typedef struct MappedOwner0047BF40
{
    u8 unk00[0x14];
    MappedEntry0047BF40* entries;
} MappedOwner0047BF40;

/**
 * @brief Return the mapped entry at offset 0x80 of an indexed 0x80-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The mapped entry, or null when the record address is null.
 */
extern "C" void* func_0047BF40(const void* object, s32 index)
{
    const MappedOwner0047BF40* owner = (const MappedOwner0047BF40*)object;
    MappedEntry0047BF40* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x80;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047BF60(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047C370(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C470(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C480(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047C490(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047C4A0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047C4B0(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C4C0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047C4D0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047C4E0(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C4F0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047C500(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047C510(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047C520(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047C530(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047C540(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047C550(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047C560(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047C570(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047C580(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C590(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047C5A0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C5B0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047C5C0(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047C600(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C630(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047C640(void* object)
{
}

s32 func_0047C650(void* object)
{
    return 0;
}

void func_0047C660(void* object)
{
}

s32 func_0047C670(void* object)
{
    return 0;
}

void func_0047C680(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047C6B0(void* object)
{
}

s32 func_0047C6C0(void* object)
{
    return 1;
}

typedef struct MappedEntry0047C6D0 { u8 unk00[0x90]; } MappedEntry0047C6D0;
typedef struct MappedOwner0047C6D0 { u8 unk00[0x14]; MappedEntry0047C6D0* entries; } MappedOwner0047C6D0;

void* func_0047C6D0(const void* object, s32 index)
{
    const MappedOwner0047C6D0* owner = (const MappedOwner0047C6D0*)object;
    MappedEntry0047C6D0* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x60;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047C700(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047CB10(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC10(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC20(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047CC30(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047CC40(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047CC50(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC60(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047CC70(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047CC80(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC90(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047CCA0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047CCB0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047CCC0(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047CCD0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047CCE0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047CCF0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047CD00(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047CD10(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047CD20(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CD30(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047CD40(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CD50(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047CD60(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047CDA0(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CDD0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047CDE0(void* object)
{
}

s32 func_0047CDF0(void* object)
{
    return 0;
}

void func_0047CE00(void* object)
{
}

s32 func_0047CE10(void* object)
{
    return 0;
}

void func_0047CE20(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047CE50(void* object)
{
}

s32 func_0047CE60(void* object)
{
    return 1;
}

typedef struct MappedEntry0047CE70 { u8 unk00[0x60]; } MappedEntry0047CE70;
typedef struct MappedOwner0047CE70 { u8 unk00[0x14]; MappedEntry0047CE70* entries; } MappedOwner0047CE70;

void* func_0047CE70(const void* object, s32 index)
{
    const MappedOwner0047CE70* owner = (const MappedOwner0047CE70*)object;
    MappedEntry0047CE70* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x60;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047CEA0(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047D2B0(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D3B0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D3C0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047D3D0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047D3E0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047D3F0(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D400(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047D410(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047D420(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D430(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047D440(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047D450(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047D460(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047D470(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047D480(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047D490(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047D4A0(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047D4B0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047D4C0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D4D0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047D4E0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D4F0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047D500(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047D540(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D570(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047D580(void* object)
{
}

s32 func_0047D590(void* object)
{
    return 0;
}

void func_0047D5A0(void* object)
{
}

s32 func_0047D5B0(void* object)
{
    return 0;
}

void func_0047D5C0(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0047AE20* receiver = (FourQuadwordCopyTargetOwnertext_0047AE20*)object;
    const FourQuadwordCopySourceOwnertext_0047AE20* values = (const FourQuadwordCopySourceOwnertext_0047AE20*)source;
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

void func_0047D5F0(void* object)
{
}

s32 func_0047D600(void* object)
{
    return 1;
}

typedef struct MappedEntry0047D610 { u8 unk00[0x60]; } MappedEntry0047D610;
typedef struct MappedOwner0047D610 { u8 unk00[0x14]; MappedEntry0047D610* entries; } MappedOwner0047D610;

void* func_0047D610(const void* object, s32 index)
{
    const MappedOwner0047D610* owner = (const MappedOwner0047D610*)object;
    MappedEntry0047D610* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x30;
    }

    return result;
}

/**
 * @brief Position a row using optional linear and angular steps.
 * @param object Grid settings whose count (minus one) gives the row length.
 * @param cell Cell supplying the initial position and secondary vector.
 * @param row First element of the row.
 * @param index Nonzero to initialize each stepped element's first auxiliary value.
 * @param position_step Displacement subtracted per element, or null to copy the cell position.
 * @param angle_pair Initial two angles in radians, or null for linear stepping only.
 * @param axis_radii Initial per-axis radii used with the two angles.
 * @param angle_step Change subtracted from the two angles per element.
 * @param radius_step Change subtracted from the three radii per element.
 */
extern "C" void func_0047D640(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                         const RowFillVector* axis_radii,
                         const RowFillVector* angle_step, const RowFillVector* radius_step)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool copy_secondary_vector = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        copy_secondary_vector = true;
    }

    if (position_step != 0)
    {
        if (angle_pair != 0)
        {
            const RowFillCell* source_cell = cell;
            RowFillVector position;
            RowFillVector radii;
            RowFillVector angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = object->unk10 - 1;
            angles.packed = angle_pair->packed;
            radii.packed = axis_radii->packed;
            lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
            lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
            float previous_x = first_trig.z * (radii.floats[0] * second_trig.z);
            float previous_y = radii.floats[1] * first_trig.w;
            float previous_z = first_trig.z * (radii.floats[2] * second_trig.w);
            position.packed = source_cell->position().packed;
            position.floats[3] = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                angles.floats[0] -= angle_step->floats[0];
                angles.floats[1] -= angle_step->floats[1];
                radii.floats[0] -= radius_step->floats[0];
                radii.floats[1] -= radius_step->floats[1];
                radii.floats[2] -= radius_step->floats[2];
                lib_compute_sine_cosine_pair(angles.floats[0], &first_trig);
                lib_compute_sine_cosine_pair(angles.floats[1], &second_trig);
                float x = first_trig.z * (radii.floats[0] * second_trig.z);
                position.floats[0] += x - previous_x;
                previous_x = x;
                float y = radii.floats[1] * first_trig.w;
                position.floats[1] += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (radii.floats[2] * second_trig.w);
                position.floats[2] += z - previous_z;
                previous_z = z;
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = source_cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
        else
        {
            s32 count = object->unk10 - 1;
            RowFillVector position;
            position.packed = cell->position().packed;

            for (s32 i = 0; i < count; i++)
            {
                position.floats[0] -= position_step->floats[0];
                position.floats[1] -= position_step->floats[1];
                position.floats[2] -= position_step->floats[2];
                row->unk10.packed = position.packed;

                if (copy_secondary_vector)
                {
                    row->unk20 = cell->unk20;
                }

                row->unk30.packed = 0;

                if (index != 0)
                {
                    row->unk30.floats[0] = object->unk28;
                }

                row++;
            }
        }
    }
    else
    {
        s32 count = object->unk10 - 1;

        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (copy_secondary_vector)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Fill a row of elements from a cell, or from an explicit vector.
 * @param object Owner whose count (minus one) gives the row length.
 * @param cell Cell whose vectors are copied.
 * @param row First element of the row.
 * @param index Unused.
 * @param source Vector copied to each element, or null to use the cell's position.
 */
extern "C" void func_0047DA50(RowFillOwner* object, RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source)
{
    if (object->secondary_emitter != 0)
    {
        cell->unk3c = object->unk3c;
    }

    bool blend = false;

    if (object->unk4d != 1 && object->unk4d != 3)
    {
        blend = true;
    }

    s32 count = object->unk10 - 1;

    if (source == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = cell->position();

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            row->unk10 = *source;

            if (blend)
            {
                row->unk20 = cell->unk20;
            }

            row->unk30.packed = 0;
            row++;
        }
    }
}

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DB50(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk28 = value;
}

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DB60(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk30 = value;
}

/** Return the float member at receiver offset 0x30. */
float func_0047DB70(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk30;
}

/** Store the byte at receiver offset 0x4D. */
void func_0047DB80(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4d = value;
}

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047DB90(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk4d;
}

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DBA0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk34 = value;
}

/** Store the byte at receiver offset 0x56. */
void func_0047DBB0(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk56 = value;
}

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047DBC0(const void* object)
{
    const ByteGetterOwnertext_0047AE20* receiver = (const ByteGetterOwnertext_0047AE20*)object;
    return receiver->unk56;
}

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DBD0(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk44 = value;
}

/** Return the float member at receiver offset 0x44. */
float func_0047DBE0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk44;
}

/** Return the float member at receiver offset 0x28. */
float func_0047DBF0(void* object)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    return receiver->unk28;
}

/** Store the word at receiver offset 0x48. */
void func_0047DC00(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk48 = value;
}

/** Return the word at receiver offset 0x48. */
u32 func_0047DC10(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk48;
}

/** Store the byte at receiver offset 0x4F. */
void func_0047DC20(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4f = value;
}

/** Store the byte at receiver offset 0x4E. */
void func_0047DC30(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk4e = value;
}

/** Store the word at receiver offset 0x50. */
void func_0047DC40(void* object, u32 value)
{
    WordSetterOwnertext_0047AE20* receiver = (WordSetterOwnertext_0047AE20*)object;
    receiver->unk50 = value;
}

/** Return the word at receiver offset 0x50. */
u32 func_0047DC50(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk50;
}

/** Store the byte at receiver offset 0x55. */
void func_0047DC60(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk55 = value;
}

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DC70(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk3c = value;
}

/** Store the byte at receiver offset 0x54. */
void func_0047DC80(void* object, u8 value)
{
    ByteSetterOwnertext_0047AE20* receiver = (ByteSetterOwnertext_0047AE20*)object;
    receiver->unk54 = value;
}

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DC90(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk40 = value;
}

void func_0047DCA0(void* object, const u8* source, u32 value)
{
    ByteSourceStateOwnertext_0047AE20* receiver = (ByteSourceStateOwnertext_0047AE20*)object;
    receiver->sourceA0 = source;
    receiver->valueA4 = value;

    if (*receiver->sourceA0 == 1)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

void func_0047DCE0(void* object, s32 enabled)
{
    TwoWordClearArgStateOwnertext_0047AE20* receiver = (TwoWordClearArgStateOwnertext_0047AE20*)object;
    receiver->unkA0 = 0;
    receiver->unkA4 = 0;

    if (enabled)
    {
        receiver->state57 = 1;
    }
    else
    {
        receiver->state57 = 0;
    }
}

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DD10(void* object, float value)
{
    LibFloatFieldOwner0047AE20* receiver = (LibFloatFieldOwner0047AE20*)object;
    receiver->unk38 = value;
}

void func_0047DD20(void* object)
{
}

s32 func_0047DD30(void* object)
{
    return 0;
}

void func_0047DD40(void* object)
{
}

s32 func_0047DD50(void* object)
{
    return 0;
}

void* func_0047DD60(void* object, s32 index)
{
    SingleIndexTableAddressOwnertext_0047AE20* receiver = (SingleIndexTableAddressOwnertext_0047AE20*)object;
    return receiver->base14 + index * 320;
}

void* func_0047DD80(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047DDA0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047DDB0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047DDC0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047DDD0(void* object)
{
    return 31;
}

s32 func_0047DDE0(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}
