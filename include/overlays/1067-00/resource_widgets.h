#ifndef SO3_OVERLAYS_1067_00_RESOURCE_WIDGETS_H
#define SO3_OVERLAYS_1067_00_RESOURCE_WIDGETS_H

#include "types.h"
#include "overlays/1067-00/buffer_slots.h"

#ifdef __cplusplus
class FieldClass15B200;
struct ItemCreationOptionResourceDisplay;
class LibContainer;
#else
typedef struct FieldClass15B200 FieldClass15B200;
typedef struct ItemCreationOptionResourceDisplay ItemCreationOptionResourceDisplay;
typedef struct LibContainer LibContainer;
#endif

#ifdef __cplusplus

/**
 * @brief Store two floats and mark the attached state updated when present.
 * @param object Owner of the optional state.
 * @param first First float to store.
 * @param second Second float to store.
 */
extern "C" void func_002D5260(FieldClass15B200* object, float first, float second);

/**
 * @brief Store the owner's bounds and flags, then create its colored child panel.
 * @param object Resource owner; nothing is created when it has no parent.
 * @param first Byte stored at offset 0x14.
 * @param second Byte stored at offset 0x15.
 * @param colors Four packed panel colors.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One once the panel is set up, or zero without a parent.
 */
extern "C" s32 func_002D5290(FieldClass15B200* object, u8 first, u8 second, const LibWidgetColors4C5590* colors,
                             float x, float y, float width, float height);
#endif

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Replace non-null resource pointers and a nonzero index, then mark the display for refresh.
 * @param object Resource display to update.
 * @param allocation Allocation pointer, or null to retain the current pointer.
 * @param record Resource record, or null to retain the current record.
 * @param index Nonzero value whose low byte replaces the current resource index.
 */
void func_002D5CF0(ItemCreationOptionResourceDisplay* object, void* allocation, FieldResourceRecord* record, u32 index);

/**
 * @brief Clear the known fields in this receiver's state.
 * @param object Receiver to reset.
 */
void func_002D6410(ItemCreationOptionResourceDisplay* object);

/**
 * @brief Set the resource record and its displayed position.
 * @param object Resource display to update.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero when allocation fails.
 */
s32 func_002D6440(ItemCreationOptionResourceDisplay* object, float x, float y, FieldResourceRecord* record);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Resource owner with MAIN vtable at 0x15B200. */
class FieldClass15B200
{
public:
    LibContainer* unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16[2];
    LibWidgetColors4C5590 edge_colors;
    u8 unk28;
    u8 unk29[3];
    float unk2c;
    LibWidget* unk30;

    /**
     * @brief Initialize the resource owner.
     * @param parent Associated owner.
     * @param flag Initial resource flag.
     */
    FieldClass15B200(LibContainer* parent, u8 flag);

    virtual ~FieldClass15B200();
};

/** Field resource widget using resident table 0x15B240. */
struct ItemCreationOptionResourceDisplay : public ItemCreationClass175110
{
    /** @brief Initialize the resource widget and clear its trailing state. */
    ItemCreationOptionResourceDisplay()
    {
        unk124 = 0;
        unk120 = 0;
        unk11c = 0;
        unk118 = 0;
        func_002D6410();
    }

    /**
     * @brief Replace non-null resource pointers and a nonzero resource index, then request an update.
     * @param allocation Allocation pointer, or null to keep the current pointer.
     * @param record Resource record, or null to keep the current record.
     * @param index Nonzero full word whose low byte replaces the resource index.
     */
    void func_002D5CF0(void* allocation, FieldResourceRecord* record, u32 index);

    /** @brief Clear the resource pointers, indices and trailing update flags. */
    void func_002D6410();

    /**
     * @brief Allocate the resource drawing storage and set its record and position.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param record Resource record to display.
     * @return One on success, or zero if drawing-storage allocation fails.
     */
    s32 func_002D6440(float x, float y, FieldResourceRecord* record);

    virtual ~ItemCreationOptionResourceDisplay();

    /** @brief Refresh the resource widget. */
    virtual void func_00413D20();

    /** @brief Draw the resource widget. */
    virtual void draw();

    void* unkcc;
    u8 unkd0;
    u8 unkd1[0x37];
    FieldResourceRecord* unk108;
    u16 unk10c;
    u16 unk10e;
    u8 unk110;
    u8 unk111;
    u8 unk112;
    u8 unk113;
    u8 unk114;
    u8 unk115[3];
    u32 unk118;
    u32 unk11c;
    u32 unk120;
    u32 unk124;
};
#endif

#endif
