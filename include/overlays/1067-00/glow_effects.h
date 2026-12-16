#ifndef SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H
#define SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

#ifdef __cplusplus
class FieldClass156E60;
class FieldClass156E90;
struct FieldObject156D50;
struct FieldVec4A;
#else
typedef struct FieldClass156E60 FieldClass156E60;
typedef struct FieldClass156E90 FieldClass156E90;
typedef struct FieldObject156D50 FieldObject156D50;
typedef struct FieldVec4A FieldVec4A;
#endif

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156C80
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156C80;
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00288640(FieldObject156C80* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00288650(FieldObject156C80* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00288660(FieldObject156C80* object);

/**
 * @brief Report the callback's default state.
 * @param object Callback receiver.
 * @return Always one.
 */
s32 func_00288680(FieldObject156C80* object);

/**
 * @brief Perform the default callback without changing the receiver.
 * @param object Callback receiver.
 */
void func_00289450(FieldObject156D50* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00289460(FieldObject156D50* object);

/**
 * @brief Leave the callback receiver unchanged.
 * @param object Callback receiver.
 */
void func_00289470(FieldObject156D50* object);

/**
 * @brief Handle the resource callback without changing the receiver.
 * @param object Callback receiver.
 * @param resource Resource descriptor supplied by the dispatcher.
 * @param records Resource records supplied by the dispatcher.
 */
void func_00289480(FieldObject156D50* object, FieldResourceHeader273720* resource, FieldResourceRecord273720* records);

/**
 * @brief Get the first default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_002894D0(FieldObject156D50* object);

/**
 * @brief Get the second default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_00289510(FieldObject156D50* object);

/**
 * @brief Handle the floating-point callback without changing the receiver.
 * @param object Callback receiver.
 * @param value Floating-point value supplied by the dispatcher.
 */
void func_002895A0(FieldObject156D50* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002895B0(FieldObject156D50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00289620(FieldObject156D50* object);

/**
 * @brief Get the default byte mode.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_002895E0(FieldObject156D50* object);

/**
 * @brief Get the address of an element in the 112-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002896A0(FieldClass156E90* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002896C0(FieldClass156E90* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002896E0(FieldClass156E90* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002896F0(FieldClass156E90* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00289700(FieldClass156E90* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_00289710(FieldClass156E90* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00289720(FieldClass156E90* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00289EB0(FieldClass156E90* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002892C0(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00289430(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289440(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289490(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894E0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289500(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289520(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289530(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289540(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289550(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289560(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289570(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289580(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289590(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289600(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289610(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289630(void* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00289770(FieldClass156E90* object, s32 rows, s32 columns);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00289730(FieldClass156E90* object, const FieldClass156E90* other);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial 112-byte grid element with vtable D_156E80 in main data. */
class FieldClass156E80 : public FieldClass154E70
{
public:
    /** @brief Start with 15.0 extents and both flags clear. */
    FieldClass156E80();

    virtual ~FieldClass156E80();

    u8 unk04[0x5C];
    float unk60;
    float unk64;
    u8 unk68[4];
    u8 unk6C_0 : 1;
    u8 unk6C_1 : 1;
    u8 unk6C_2_7 : 6;
    u8 unk6D[3];
};

/** Partial grid of FieldClass156E80 cells with vtable D_156E90 in main data. */
class FieldClass156E90 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156E90();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156E90();

    u8* base14;
    FieldClass156E80* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass156E90 with vtable D_156D50 in main data. */
class FieldClass156D50 : public FieldClass156E90
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156D50()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156D50()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156D50 with vtable D_156C80 in main data. */
class FieldClass156C80 : public FieldClass156D50
{
public:
    virtual ~FieldClass156C80();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial Field object with vtable D_156E60 in main data and an owned child at offset 0x40. */
class FieldClass156E60 : public FieldListObject
{
public:
    /** @brief Create the child and add it to the context's object list. */
    FieldClass156E60();

    virtual ~FieldClass156E60();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Release the object once the field exits; otherwise start the sound and fade, then follow the grid. */
    virtual void update();

    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldListObject* unk40;
    u8 unk44;
    u8 unk45_0 : 1;
    u8 unk45_1 : 1;
    u8 unk45_2_7 : 6;
    u8 unk46[2];
};
#endif

#endif
