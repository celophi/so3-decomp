#ifndef SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H
#define SO3_OVERLAYS_1067_00_PAIRED_ACTORS_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/arc_effect.h"

#ifdef __cplusplus
class FieldClass15A6B0;
class FieldClass15AAB0;
struct FieldFloat48;
struct FieldGrid20;
struct FieldList;
struct FieldMotion;
struct FieldPair;
struct FieldSelector;
struct FieldState28;
struct FieldTable14;
struct FieldThing;
struct FieldVec4A;
#else
typedef struct FieldClass15A6B0 FieldClass15A6B0;
typedef struct FieldClass15AAB0 FieldClass15AAB0;
typedef struct FieldFloat48 FieldFloat48;
typedef struct FieldGrid20 FieldGrid20;
typedef struct FieldList FieldList;
typedef struct FieldMotion FieldMotion;
typedef struct FieldPair FieldPair;
typedef struct FieldSelector FieldSelector;
typedef struct FieldState28 FieldState28;
typedef struct FieldTable14 FieldTable14;
typedef struct FieldThing FieldThing;
typedef struct FieldVec4A FieldVec4A;
#endif

/** A 16-byte script-resource record with a signed key and opaque payload. */
typedef struct FieldScriptRecord217590
{
    s32 unk00;
    u32 offset;
    u32 packet;
    u8 unk0c[4];
} FieldScriptRecord217590;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a record in the script resource's sentinel-terminated table.
 * @param object Script receiver containing the resource header.
 * @param key Record key to find, or -1 to return the first record.
 * @return Matching record, or null when the table is absent or the key is missing.
 */
FieldScriptRecord217590* func_00217590(FieldScriptObject151D40* object, s32 key);

/**
 * @brief Decrease a positive float by the current field time step.
 * @param object Receiver containing the float at offset 0x48.
 */
void func_002C95B0(FieldFloat48* object);

/**
 * @brief Set the motion selector, rate and flag.
 * @param object Motion state to update.
 * @param value Byte value to store.
 * @param index Selector, or -1 to reuse the current selector.
 * @param rate New rate.
 */
void func_002C5640(FieldMotion* object, u8 value, s16 index, float rate);

/**
 * @brief Start a motion when its flags permit it.
 * @param object Motion state to update.
 * @param value New word value.
 * @param mode New mode bit.
 * @param rate New rate.
 */
void func_002C5A10(FieldMotion* object, s32 value, s32 mode, float rate);

/**
 * @brief Mark matching linked-list nodes and clear the owner state.
 * @param object List owner to update.
 */
void func_002C7780(FieldList* object);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C9660(void* object);

/**
 * @brief Clear the word at offset 0x28.
 * @param object State to update.
 */
void func_002C9670(FieldState28* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C9680(void* object);

/**
 * @brief Return the fixed float value 2500.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C9690(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C96B0(void* object);

/**
 * @brief Store selection pointers and update the mode byte.
 * @param object Selector to update.
 * @param value Byte stream to select.
 * @param context Associated context.
 */
void func_002CA150(FieldSelector* object, const u8* value, void* context);

/**
 * @brief Return a null pointer.
 * @param object Receiver of the call.
 * @return Null.
 */
void* func_002CA190(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1A0(void* object);

/**
 * @brief Return the fixed float value 100.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002CA1B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA1F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA200(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA210(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA220(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA230(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA240(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA250(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA260(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA270(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA280(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA290(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2B0(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA2C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2D0(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA2E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA2F0(void* object);

/**
 * @brief Return zero as a float.
 * @param object Receiver of the call.
 * @return Zero.
 */
float func_002CA300(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA310(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA320(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA330(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA340(void* object);

/**
 * @brief Return the fixed value zero.
 * @param object Receiver of the call.
 * @return Zero.
 */
int func_002CA350(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA360(void* object);

/**
 * @brief Return zero as a float.
 * @param object Receiver of the call.
 * @return Zero.
 */
float func_002CA370(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002CA380(void* object);

/**
 * @brief Find the indexed 64-byte entry.
 * @param object Table owner.
 * @param index Entry index.
 * @return The entry address.
 */
void* func_002CA3F0(FieldTable14* object, u32 index);

/**
 * @brief Find a 64-byte grid entry.
 * @param object Grid owner.
 * @param column Column index.
 * @param row Row index.
 * @return The entry address.
 */
void* func_002CA400(FieldGrid20* object, u32 column, u32 row);

/**
 * @brief Read the word at offset 0x1C.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002CA420(const FieldWord1C* object);

/**
 * @brief Read the word at offset 0xC.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002CA430(const FieldWord0C* object);

/**
 * @brief Read the word at offset 0x10.
 * @param object Receiver to read.
 * @return The stored word.
 */
u32 func_002CA440(const FieldWord10* object);

/**
 * @brief Return the fixed value one.
 * @param object Receiver of the call.
 * @return One.
 */
int func_002CA450(void* object);

/**
 * @brief Test the word at offset 0x14.
 * @param object Receiver to test.
 * @return True when the word is nonzero.
 */
bool func_002CA460(const FieldWord14* object);

/**
 * @brief Return the float value one.
 * @param object Receiver of the call.
 * @return One as a float.
 */
float func_002CABA0(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial 0x40-byte grid element with vtable D_15AB58 in main data. */
class FieldClass15AB58 : public FieldClass154E70
{
public:
    /** @brief Start with a 60.0 extent. */
    FieldClass15AB58();

    virtual ~FieldClass15AB58();

    u8 unk04[0x2C];
    float unk30;
    u8 unk34[0xC];
};

/** Partial grid of FieldClass15AB58 cells with vtable D_15AB70 in main data. */
class FieldClass15AB70 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass15AB70();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass15AB70();

    u8* unk14;
    FieldClass15AB58* unk18;
    FieldBitset154E80* unk1C;
    u8* unk20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass15AB70 with vtable D_15A8D0 in main data. */
class FieldClass15A8D0 : public FieldClass15AB70
{
public:
    /** @brief Clear the iteration count. */
    FieldClass15A8D0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass15A8D0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass15A8D0 with vtable D_15A9A0 in main data. */
class FieldClass15A9A0 : public FieldClass15A8D0
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass15A9A0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass15A9A0();

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

inline FieldClass15A9A0::~FieldClass15A9A0()
{
}

/** Partial FieldClass15A9A0 with vtable D_15A800 in main data. */
class FieldClass15A800 : public FieldClass15A9A0
{
public:
    virtual ~FieldClass15A800();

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

/** Partial FieldListObject subclass with vtable D_15A760 in main data. */
class FieldClass15A760 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Start with no actor, kind or key. */
    FieldClass15A760()
    {
        unk18 = 0;
        unk1c = 0;
        unk20 = 0;
        unk21 = 0;
    }

    virtual ~FieldClass15A760()
    {
    }

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    u8 unk14[4];
    void* unk18;
    u32 unk1c;
    s8 unk20;
    u8 unk21;
    u8 unk22[2];
};

/** Partial FieldClass15A760 object with vtable D_15A690 in main data. */
class FieldClass15A690 : public FieldClass15A760
{
public:
    /** @brief Start with no anchor, key or timer and the flag clear. */
    FieldClass15A690()
    {
        parts[0] = 0;
        parts[1] = 0;
        parts[2] = 0;
        parts[3] = 0;
        parts[4] = 0;
        unk5e_0 = false;
        unk58 = 0;
    }

    virtual ~FieldClass15A690();

    /**
     * @brief Once the timer runs out, bind up to five named parts of the actor's model, then on later timeouts send
     *        them flying, queue the actor's fade and removal commands, and release the effect and its parts.
     */
    virtual void update();

    u8 unk24[0xC];
    FieldVec4A unk30;
    FieldClass15A6B0* parts[5];
    FieldClass150F90* unk54;
    float unk58;
    s8 unk5c;
    u8 unk5d;
    u8 unk5e_0 : 1;
    u8 unk5e_1_7 : 7;
    u8 unk5f;
};

/** Partial FieldClass15A760 object with vtable D_15A7E0 in main data. */
class FieldClass15A7E0 : public FieldClass15A760
{
public:
    /** @brief Start with no state. */
    FieldClass15A7E0()
    {
        unk4c = 0;
        unk48 = 0;
    }

    virtual ~FieldClass15A7E0()
    {
    }

    /**
     * @brief Attach the effect to a node and its partner.
     * @param node Node the effect starts from.
     * @param partner The node's partner.
     */
    virtual void link(FieldClass15AAB0* node, FieldClass15AAB0* partner);

    u8 unk24[0x1C];
    FieldClass15AAB0* unk40;
    FieldClass15AAB0* unk44;
    u32 unk48;
    u8 unk4c;
    u8 unk4d_0 : 1;
    u8 unk4d_1_7 : 7;
    u8 unk4e[2];
};

/** Partial FieldClass15A7E0 object with vtable D_15A780 in main data. */
class FieldClass15A780 : public FieldClass15A7E0
{
public:
    /** @brief Set the effect kind. */
    FieldClass15A780()
    {
        unk1c = 0x40014;
    }

    virtual ~FieldClass15A780();
};

/** Partial FieldClass15A7E0 object with vtable D_15A7A0 in main data. */
class FieldClass15A7A0 : public FieldClass15A7E0
{
public:
    /** @brief Set the effect kind. */
    FieldClass15A7A0()
    {
        unk1c = 0x40012;
    }

    virtual ~FieldClass15A7A0();
};

/** Partial FieldClass15A7E0 object with vtable D_15A7C0 in main data. */
class FieldClass15A7C0 : public FieldClass15A7E0
{
public:
    /** @brief Set the effect kind. */
    FieldClass15A7C0()
    {
        unk1c = 0x40011;
    }

    virtual ~FieldClass15A7C0();
};

/** Partial FieldClass15A760 object with vtable D_15AAD0 in main data. */
class FieldClass15AAD0 : public FieldClass15A760
{
public:
    /** @brief Start with the flags clear, no values and a negative timer. */
    FieldClass15AAD0()
    {
        set_flags(0);
        unk64 = 0;
        unk50 = 0;
        unk54 = 0;
        unk58 = 0;
        unk5c = 0;
        unk60 = -1.0f;
    }

    /**
     * @brief Set the four single-bit flags at offset 0x65 to one value.
     * @param value Value for each flag.
     */
    void set_flags(s32 value)
    {
        unk65_0 = value;
        unk65_3 = value;
        unk65_1 = value;
        unk65_2 = value;
    }

    virtual ~FieldClass15AAD0();

    u8 unk24[0xC];
    FieldVec4A unk30;
    u8 unk40[0x10];
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    float unk60;
    u8 unk64;
    u8 unk65_0 : 1;
    u8 unk65_1 : 1;
    u8 unk65_2 : 1;
    u8 unk65_3 : 1;
    u8 unk65_4_7 : 4;
    u8 unk66[0xA];
};

/** Partial Field object with vtable D_15AAB0 in main data and an owned child at offset 0x2C. */
class FieldClass15AAB0 : public FieldClass15A760
{
public:
    /** @brief Start with no target or child and the flags clear. */
    FieldClass15AAB0()
    {
        unk24 = 0;
        unk28 = 0;
        unk2C = 0;
        set_flags(0);
        unk38 = 0;
    }

    /**
     * @brief Set the six single-bit flags at offset 0x47 to one value.
     * @param value Value for each flag.
     */
    void set_flags(s32 value)
    {
        unk47_0 = value;
        unk47_2 = value;
        unk47_4 = value;
        unk47_5 = value;
        unk47_6 = value;
        unk47_7 = value;
    }

    virtual ~FieldClass15AAB0();

    /** @brief Delete the child, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Run the node's turn, swap, lift, drop and return steps, then count its timer down. */
    virtual void update();

    FieldClass15AAD0* unk24;
    FieldClass15AAB0* unk28;
    FieldListObject* unk2C;
    float unk30;
    float unk34;
    float unk38;
    s16 unk3c;
    s16 unk3e;
    s8 unk40;
    s8 unk41;
    s8 unk42;
    s8 unk43;
    s8 unk44;
    s8 unk45;
    s8 unk46;
    u8 unk47_0 : 1;
    u8 unk47_1 : 1;
    u8 unk47_2 : 1;
    u8 unk47_3 : 1;
    u8 unk47_4 : 1;
    u8 unk47_5 : 1;
    u8 unk47_6 : 1;
    u8 unk47_7 : 1;
};
#endif

#endif
