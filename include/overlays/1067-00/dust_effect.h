#ifndef SO3_OVERLAYS_1067_00_DUST_EFFECT_H
#define SO3_OVERLAYS_1067_00_DUST_EFFECT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"

#ifdef __cplusplus
struct FieldCell40;
struct FieldCollection90;
struct FieldEntry90;
struct FieldGrid40;
struct FieldInputBlock;
struct FieldPointer14;
struct FieldSignedWord0C;
struct FieldSignedWord10;
struct FieldSignedWord1C;
#else
typedef struct FieldCell40 FieldCell40;
typedef struct FieldCollection90 FieldCollection90;
typedef struct FieldEntry90 FieldEntry90;
typedef struct FieldGrid40 FieldGrid40;
typedef struct FieldInputBlock FieldInputBlock;
typedef struct FieldPointer14 FieldPointer14;
typedef struct FieldSignedWord0C FieldSignedWord0C;
typedef struct FieldSignedWord10 FieldSignedWord10;
typedef struct FieldSignedWord1C FieldSignedWord1C;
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

/**
 * @brief Store input range and whether its first byte is 1.
 * @param self Receiver to update.
 * @param data Input byte stream.
 * @param count Input count.
 */
void func_002BF3F0(FieldInputBlock* self, const u8* data, s32 count);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF430(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF440(void* object);

/**
 * @brief Return the fixed float value 100.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BF450(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF460(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF470(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF480(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF490(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF4C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF500(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF510(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF520(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF530(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF540(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF550(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF560(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF570(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF580(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF590(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BF5A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF5D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF5F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF600(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BF610(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF620(void* object);

/**
 * @brief Address an indexed 0x90-byte record.
 * @param self Record collection.
 * @param index Record index.
 * @return Indexed record.
 */
FieldEntry90* func_002BF690(FieldCollection90* self, s32 index);

/**
 * @brief Address an indexed 0x40-byte grid cell.
 * @param self Cell grid.
 * @param row Row index.
 * @param column Column index.
 * @return Indexed cell.
 */
FieldCell40* func_002BF6B0(FieldGrid40* self, s32 row, s32 column);

/**
 * @brief Read the signed word at offset 0x1C.
 * @param self Receiver.
 * @return Stored word.
 */
s32 func_002BF6D0(const FieldSignedWord1C* self);

/**
 * @brief Read the signed word at offset 0x0C.
 * @param self Receiver.
 * @return Stored word.
 */
s32 func_002BF6E0(const FieldSignedWord0C* self);

/**
 * @brief Read the signed word at offset 0x10.
 * @param self Receiver.
 * @return Stored word.
 */
s32 func_002BF6F0(const FieldSignedWord10* self);

/**
 * @brief Return the fixed value 0x20.
 * @param self Receiver of the call.
 * @return Fixed value.
 */
s32 func_002BF700(void* self);

/**
 * @brief Test whether the pointer at offset 0x14 is present.
 * @param self Receiver.
 * @return Whether the pointer is non-null.
 */
bool func_002BF710(const FieldPointer14* self);

/**
 * @brief Return the fixed float value 1.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BFE60(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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

/** 144-byte grid element with vtable D_159E40 in main data; its frame motion state is at 0x30. */
class FieldClass159E40 : public FieldClass154E70, public FieldCellVectors1550E8, public FieldGridFrameMotion
{
public:
    FieldClass159E40();

    virtual ~FieldClass159E40();

    u8 unk60[0x30];
};

/** Partial grid of FieldClass159E40 cells with vtable D_159E50 in main data. */
class FieldClass159E50 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass159E50();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass159E50();

    u8* unk14;
    FieldClass159E40* unk18;
    FieldBitset154E80* unk1C;
    u8* unk20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass159E50 with vtable D_159C30 in main data. */
class FieldClass159C30 : public FieldClass159E50
{
public:
    /** @brief Clear the iteration count. */
    FieldClass159C30()
    {
        unk28 = 0;
    }

    virtual ~FieldClass159C30()
    {
    }

    s32 unk28;
};

/** Partial FieldClass159C30 with vtable D_159D00 in main data. */
class FieldClass159D00 : public FieldClass159C30
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass159D00()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass159D00();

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

inline FieldClass159D00::~FieldClass159D00()
{
}

/** Partial FieldClass159D00 with vtable D_159B60 in main data. */
class FieldClass159B60 : public FieldClass159D00
{
public:
    virtual ~FieldClass159B60();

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

/** Partial FieldClass1553B0 object with vtable D_159E10 in main data. */
class FieldClass159E10 : public FieldClass1553B0
{
public:
    /** @brief Start with no object attached. */
    FieldClass159E10()
    {
        unk20 = 0;
    }

    virtual ~FieldClass159E10();

    /**
     * @brief Update the controller: on the first update, create its grid object and add it to the field's list;
     * if the allocation fails, try again next update.
     */
    virtual void update();

    /** @brief Clear the controller's state bit. */
    virtual void func_00272290();

    FieldClass154EF0* unk20;
};
#endif

struct FieldCell40
{
    u8 data[0x40];
};

struct FieldGrid40
{
    u8 pad[0x10];
    s32 width;
    u8 pad14[0xC];
    FieldCell40* cells;
};

#endif
