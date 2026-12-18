#ifndef SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H
#define SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H

#include "types.h"
#include "overlays/1067-00/arc_effect.h"

struct FieldCollection;
struct FieldVec4A;

/**
 * @brief Return the fixed value 3.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2000(void* object);

/**
 * @brief Return the fixed float value 2500.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2020(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2040(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2240(void* object);

/**
 * @brief Store an input pointer and word, then update the byte mode from its first byte.
 * @param state Receiver to update.
 * @param input Input byte sequence; at least one byte is required.
 * @param unk30 Word to store at offset 0x30.
 */
void func_002C29D0(struct FieldInputMode2C29D0* state, u8* input, u32 unk30);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2A10(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A20(void* object);

/**
 * @brief Return the fixed float value 100.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2A30(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A40(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A50(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A60(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A70(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A80(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A90(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2AA0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AB0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AC0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AD0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2AE0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AF0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B00(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B10(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B20(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B30(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2B40(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2B60(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B70(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2B80(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B90(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BA0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2BB0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2BD0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BE0(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2BF0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2C00(void* object);

/**
 * @brief Find a 160-byte indexed entry.
 * @param object Collection owner.
 * @param index Entry index.
 * @return The entry address.
 */
char* func_002C2C70(FieldCollection* object, s32 index);

/**
 * @brief Find a 64-byte grid cell.
 * @param object Collection owner.
 * @param row Row index.
 * @param column Column index.
 * @return The cell address.
 */
char* func_002C2C90(FieldCollection* object, s32 row, s32 column);

/**
 * @brief Read the word at offset 0x1C.
 * @param object Collection owner.
 * @return The stored word.
 */
s32 func_002C2CB0(FieldCollection* object);

/**
 * @brief Read the word at offset 0xC.
 * @param object Collection owner.
 * @return The stored word.
 */
s32 func_002C2CC0(FieldCollection* object);

/**
 * @brief Read the word at offset 0x10.
 * @param object Collection owner.
 * @return The stored word.
 */
s32 func_002C2CD0(FieldCollection* object);

/**
 * @brief Return the fixed value 32.
 * @param object Receiver of the call.
 * @return 32.
 */
int func_002C2CE0(void* object);

/**
 * @brief Test whether the pointer at offset 0x14 is present.
 * @param object Collection owner.
 * @return True when the pointer is nonnull.
 */
bool func_002C2CF0(FieldCollection* object);

/**
 * @brief Return the fixed float value 1.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C3AC0(void* object);

/** 160-byte grid element with vtable D_15A5B0 in main data; its frame motion state is at 0x30. */
class FieldClass15A5B0 : public FieldGridElement, public FieldCellVectors1550E8, public FieldGridFrameMotion
{
public:
    FieldClass15A5B0();

    virtual ~FieldClass15A5B0();

    u8 unk60[0x40];
};

/** Partial grid of FieldClass15A5B0 cells with vtable D_15A5C0 in main data. */
class FieldClass15A5C0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass15A5C0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass15A5C0();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass15A5C0* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    u8* unk14;
    FieldClass15A5B0* unk18;
    FieldGridBitset* unk1C;
    u8* unk20;
    FieldGridSubElement* unk24;
};

/** Partial FieldClass15A5C0 with vtable D_15A3D0 in main data. */
class FieldClass15A3D0 : public FieldClass15A5C0
{
public:
    /** @brief Clear the word at 0x28. */
    FieldClass15A3D0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass15A3D0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass15A3D0 with vtable D_15A4A0 in main data. */
class FieldClass15A4A0 : public FieldClass15A3D0
{
public:
    /** @brief Clear the pointers and the flag byte. */
    FieldClass15A4A0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass15A4A0();

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

inline FieldClass15A4A0::~FieldClass15A4A0()
{
}

/** Partial FieldClass15A4A0 with vtable D_15A300 in main data. */
class FieldClass15A300 : public FieldClass15A4A0
{
public:
    virtual ~FieldClass15A300();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

/** Settings block a script command copies into FieldClass15A570. */
struct FieldEffectSettings15A570
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
};

/** Partial FieldParticleEffect object with vtable D_15A570 in main data; its rotation matrix starts at 0x30. */
class FieldClass15A570 : public FieldParticleEffect
{
public:
    /** @brief Use key 14 with the word at 0xC0 clear. */
    FieldClass15A570()
    {
        key = 14;
        unkc0 = 0;
    }

    virtual ~FieldClass15A570();

    /** @brief Update the base, then move the effect's cells and claim grid cells for them. */
    virtual void update();

    /**
     * @brief Set up the linked image model's primitive and image.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u8 unk28[8];
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldEffectSettings15A570 settings;
    float unkc0;
    u8 unkc4[0xC];
};

#endif
