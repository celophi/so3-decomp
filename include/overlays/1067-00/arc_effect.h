#ifndef SO3_OVERLAYS_1067_00_ARC_EFFECT_H
#define SO3_OVERLAYS_1067_00_ARC_EFFECT_H

#include "types.h"
#include "overlays/1067-00/dust_effect.h"

#ifdef __cplusplus
class FieldClass15A1E0;
struct FieldCollection50;
struct FieldEntry50;
struct FieldFloat2C;
struct FieldVec4A;
struct FieldWord0C;
struct FieldWord10;
struct FieldWord14;
struct FieldWord1C;
struct FieldWord28;
#else
typedef struct FieldClass15A1E0 FieldClass15A1E0;
typedef struct FieldCollection50 FieldCollection50;
typedef struct FieldEntry50 FieldEntry50;
typedef struct FieldFloat2C FieldFloat2C;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldWord0C FieldWord0C;
typedef struct FieldWord10 FieldWord10;
typedef struct FieldWord14 FieldWord14;
typedef struct FieldWord1C FieldWord1C;
typedef struct FieldWord28 FieldWord28;
#endif

#ifdef __cplusplus

/**
 * @brief Set up the object's placement, count, angle and colour.
 * @param object Object to set up.
 * @param x Value stored at 0x80.
 * @param y Value stored at 0x84.
 * @param count Count stored as a float at 0x90.
 * @param z Value stored at 0x88.
 * @param position Position copied to 0x30.
 * @param angle Angle in radians; its negated cosine and sine are stored too.
 * @param color Packed colour, one byte per channel.
 */
extern "C" void func_002C1190(FieldClass15A1E0* object, float x, float y, u32 count, float z, const FieldVec4A* position,
                              float angle, u32 color);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Return the fixed value 3.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C0550(void* object);

/**
 * @brief Clear the word at offset 0x28.
 * @param self Receiver to update.
 */
void func_002C0560(FieldWord28* self);

/**
 * @brief Read the float at offset 0x2C.
 * @param self Receiver.
 * @return Stored float.
 */
float func_002C0570(const FieldFloat2C* self);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C0580(void* object);

/**
 * @brief Address an indexed 0x40-byte grid cell.
 * @param self Cell grid.
 * @param row Row index.
 * @param column Column index.
 * @return Indexed cell.
 */
FieldCell40* func_002C0590(FieldGrid40* self, s32 row, s32 column);

/**
 * @brief Address an indexed 0x50-byte record.
 * @param self Record collection.
 * @param index Record index.
 * @return Indexed record.
 */
FieldEntry50* func_002C05B0(FieldCollection50* self, s32 index);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1370(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1580(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1590(void* object);

/**
 * @brief Return the fixed float value 100.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C15A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1600(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1610(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1620(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1630(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1640(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1650(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1660(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1670(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1680(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1690(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16A0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C16B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C16D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16E0(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C16F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1700(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1710(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1720(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1730(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1740(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1750(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C1760(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1770(void* object);

/**
 * @brief Read the word at offset 0x1C.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002C17E0(const FieldWord1C* object);

/**
 * @brief Read the word at offset 0x0C.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002C17F0(const FieldWord0C* object);

/**
 * @brief Read the word at offset 0x10.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002C1800(const FieldWord10* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1810(void* object);

/**
 * @brief Test the word at offset 0x14.
 * @param object Receiver to test.
 * @return True when the word is nonzero.
 */
bool func_002C1820(const FieldWord14* object);

/**
 * @brief Return the fixed float value 1.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C1F70(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial FieldClass154E70 with vtable D_15A220 in main data; its only virtual is the destructor. */
class FieldClass15A220 : public FieldClass154E70
{
public:
    FieldClass15A220();

    virtual ~FieldClass15A220();

    u8 unk04[0x4C];
};

/** Partial grid of FieldClass15A220 cells with vtable D_15A230 in main data. */
class FieldClass15A230 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass15A230();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass15A230();

    u8* unk14;
    FieldClass15A220* unk18;
    FieldBitset154E80* unk1C;
    u8* unk20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass15A230 with vtable D_15A110 in main data. */
class FieldClass15A110 : public FieldClass15A230
{
public:
    /** @brief Clear the word at 0x28. */
    FieldClass15A110()
    {
        unk28 = 0;
    }

    virtual ~FieldClass15A110()
    {
    }

    s32 unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[4];
    u8 unk50_0 : 1;
    u8 unk51[0xF];
};

/** Partial FieldClass15A110 with vtable D_15A040 in main data. */
class FieldClass15A040 : public FieldClass15A110
{
public:
    /** @brief Clear bit 0 at 0x50 and start the scale at one. */
    FieldClass15A040()
    {
        unk50_0 = 0;
        unk38 = 1.0f;
    }

    virtual ~FieldClass15A040();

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

/** Partial FieldClass154E20 object with vtable D_15A1E0 in main data. */
class FieldClass15A1E0 : public FieldClass154E20
{
public:
    /** @brief Start as kind 11 with the count and flag clear. */
    FieldClass15A1E0()
    {
        key = 11;
        unka4 = 0;
        unk94 = 0;
    }

    virtual ~FieldClass15A1E0();

    /** @brief Update the base; spawn the first particles once, then on a timer, and fade the grid in or out. */
    virtual void update();

    /**
     * @brief Set the linked model to primitive kind 2 without blending, and turn its fog off.
     * @param target Linked model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u8 unk28[8];
    FieldVec4A unk30;
    u8 unk40[0x40];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    u32 unka0;
    u8 unka4;
};
#endif

struct FieldWord1C
{
    u8 pad[0x1C];
    u32 value;
};

struct FieldWord0C
{
    u8 pad[0xC];
    u32 value;
};

struct FieldWord10
{
    u8 pad[0x10];
    u32 value;
};

struct FieldWord14
{
    u8 pad[0x14];
    u32 value;
};

struct FieldWord28
{
    u8 pad[0x28];
    u32 value;
};

#endif
