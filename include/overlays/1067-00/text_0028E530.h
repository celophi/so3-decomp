#ifndef SO3_OVERLAYS_1067_00_TEXT_0028E530_H
#define SO3_OVERLAYS_1067_00_TEXT_0028E530_H

#include "types.h"
#include "main/resident_data.h"

/** Partial receiver with a byte field at offset 0x2F0. */
typedef struct FieldState2F0
{
    u8 unk00[0x2F0];
    u8 unk2F0;
} FieldState2F0;

/** Actor state at 0x584 whose mode and rates func_0028F8F0 sets. */
typedef struct FieldState28F8F0
{
    u8 unk00[0x24];
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    u8 mode;
    u8 unk35[2];
    u8 unk37;
} FieldState28F8F0;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the state's mode and rates.
 * @param blend State to update.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void func_0028F8F0(FieldState28F8F0* blend, float rate, float target, s32 mode);

/**
 * @brief Apply a packed mode, flags, and three floats to the receiver.
 * @param object Receiver to update.
 * @param index Selected index, or -1.
 * @param mode Mode byte.
 * @param flags Flag byte.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void func_0028F5B0(void* object, s32 index, u8 mode, u8 flags, float x, float y, float z);

/**
 * @brief Apply five float values to the receiver.
 * @param object Receiver to update.
 * @param first First float.
 * @param second Second float.
 * @param third Third float.
 * @param fourth Fourth float.
 * @param fifth Fifth float.
 */
void func_0028F710(void* object, float first, float second, float third, float fourth, float fifth);

/**
 * @brief Return whether either of two nested state words is nonzero.
 * @param object Holder of the field context.
 * @return One if either word is nonzero, or zero if the nested state is absent or both words are zero.
 */
s32 func_00291080(const ResidentContextRef* object);

/**
 * @brief Compute a scaled value from the resident word, with a minimum of 0x400.
 * @return Scaled value, or 0x400 when the calculation is smaller.
 */
s32 func_002910D0(void);

/**
 * @brief Return whether the current field context's nested word at offset 0x5D4 is nonzero.
 * @param object Receiver or first argument; unused.
 * @return One if the nested word is nonzero, otherwise zero.
 */
s32 func_00291110(void* object);

/**
 * @brief Set the receiver byte at offset 0x2F0 to one.
 * @param object Receiver containing the byte field.
 */
void func_002911D0(FieldState2F0* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/text_001DD3C0.h"

class FieldClass157180;

/** Field list object that opens a FieldClass157180 list window, with vtable D_157160 in main data. */
class FieldClass157160 : public FieldListObject
{
public:
    /** @brief Start with no window or resource slot, then open the window. */
    FieldClass157160();

    /** @brief Release the window's resource slot and clear the context's reference. */
    virtual ~FieldClass157160();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Run the list window and release this object once it has closed. */
    virtual void update();

    FieldClass157180* window;
    s32 resource_slot;
    u8 unk1c;
};

/**
 * @brief Load the window's resource slot and create the list window.
 * @param object Owner of the window.
 * @return The created window, or null.
 */
extern "C" void* func_00291450(FieldClass157160* object);

/** Field list window over LibClass174F70, with vtables D_157180, D_15719C and D_157210 in main data. */
class FieldClass157180 : public LibClass174F70
{
public:
    virtual ~FieldClass157180();

    /**
     * @brief Ignore the chosen item.
     * @param result Chosen item number; unused.
     */
    virtual void func_004662A0(s32 result);
};
#endif

#endif
