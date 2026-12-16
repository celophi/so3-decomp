#ifndef SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H
#define SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/animation_channels.h"

#ifdef __cplusplus
class FieldClass1502E0;
class FieldClass150EB0;
struct FieldVec4A;
struct FieldVec4B;
struct LibAnimation;
class LibClass173180;
#else
typedef struct FieldClass1502E0 FieldClass1502E0;
typedef struct FieldClass150EB0 FieldClass150EB0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibAnimation LibAnimation;
typedef struct LibClass173180 LibClass173180;
#endif

/** Partial receiver with three aligned 128-bit slots and a ready byte at offset 0x50. */
typedef struct FieldVectorSlots50
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
} FieldVectorSlots50;

#ifdef __cplusplus
extern "C" {
#endif
/** Per-variant animation key family mappings. */
extern const s16* const D_301380[];

/** Animation state name stored in this unit. */
extern const char D_31A7D8[];

/**
 * @brief Mark the receiver ready and copy a 128-bit value into slot 0.
 * @param object Receiver containing the slots.
 * @param value Value to copy.
 */
void func_001E7E90(FieldVectorSlots50* object, const unsigned __int128* value);

/**
 * @brief Mark the receiver ready and copy a 128-bit value into slot 2.
 * @param object Receiver containing the slots.
 * @param value Value to copy.
 */
void func_001E7EB0(FieldVectorSlots50* object, const unsigned __int128* value);

/**
 * @brief Mark the receiver ready and copy a 128-bit value into slot 1.
 * @param object Receiver containing the slots.
 * @param value Value to copy.
 */
void func_001E7ED0(FieldVectorSlots50* object, const unsigned __int128* value);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Flag byte of a FieldClass150280 motion node. */
struct FieldNodeFlags150280
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

/**
 * Partial 0x70-byte keyed animation node derived from FieldListObject, with
 * vtable D_150280 in main data. FieldClass1502E0 keeps a list of them; the
 * node owns two Lib objects and refers back to its FieldClass150EB0 owner.
 */
class FieldClass150280 : public FieldListObject
{
public:
    /**
     * @brief Evaluate the attached animation channel at the stored frame.
     * @return Evaluated value, or zero when no channel is attached.
     */
    float func_001E7660();

    /** @brief Clear the animation pointers, flag bit 1 at offset 0x66 and the list owner. */
    void func_001E7560();

    /** @brief Move the animation to its last frame and reset the attached vector state. */
    void func_001E7590();

    /**
     * @brief Initialize the animation over the requested frame interval.
     * @param start First frame.
     * @param end Last frame.
     */
    void func_001E76B0(float start, float end);

    /** @brief Construct a node with no key (-1) and mode 2. */
    FieldClass150280();

    /** @brief Release the Lib objects of a loaded node, then destroy it. */
    virtual ~FieldClass150280();

    // TODO: The implicit operator inlines FieldVec4B's assignment even at an inline depth of one, but the game calls
    // it out of line, so I wrote this one out.
    /**
     * @brief Copy every field after the list header, with the list header copied by the base.
     * @param other Node to copy.
     * @return This node.
     */
    FieldClass150280& operator=(const FieldClass150280& other)
    {
        FieldListObject::operator=(other);
        unk14 = other.unk14;
        unk18 = other.unk18;
        unk1c = other.unk1c;
        unk20 = other.unk20;
        unk24 = other.unk24;
        unk28 = other.unk28;
        unk2c = other.unk2c;
        unk30 = other.unk30;
        unk34 = other.unk34;
        unk40 = other.unk40;
        unk50 = other.unk50;
        unk54 = other.unk54;
        unk58 = other.unk58;
        unk5c = other.unk5c;
        unk60 = other.unk60;
        unk64 = other.unk64;
        unk66 = other.unk66;
        return *this;
    }

    /**
     * @brief Advance the node's animation by a time step and return its current vector.
     * @param arg Pointer argument passed through by FieldClass1502E0::func_001E81D0; not used here.
     * @param flag8 Flag bit 8 of the list's halfword at offset 0xB4.
     * @param flag9 Flag bit 9 of the list's halfword at offset 0xB4.
     * @param step Time step.
     * @return The node's vector.
     */
    FieldVec4A func_001E78B0(void* arg, bool flag8, bool flag9, float step);

    LibAnimation* unk14;
    LibAnimationTarget* unk18;
    FieldClass150EB0* unk1c;
    LibOrientedTransform* unk20;
    LibTransformOwner* unk24;
    LibClass173180* unk28;
    float unk2c;
    float unk30;
    float unk34;
    FieldVec4B unk40;
    FieldClass1DD400* unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    s16 unk64;

    union
    {
        u8 unk66;
        FieldNodeFlags150280 flags;
    };
};

/**
 * Partial Lib list class derived from FieldClass1502A0, with vtable D_1502E0 in
 * main data. Owns two FieldListObject nodes at offset 0x80 and a
 * FieldClass150320 at offset 0x90.
 */
class FieldClass1502E0 : public FieldClass1502A0
{
public:
    /** @brief Construct the list and set the parameter block at offsets 0x7C-0xBC to its defaults. */
    FieldClass1502E0();

    /** @brief Delete the owned objects and every listed object, then destroy the list. */
    virtual ~FieldClass1502E0();

    /**
     * @brief Store the key and float parameters, the fixed value 300.0f, the low flag bits at offset 0xB4 and mode 2.
     * @param key Word stored at offset 0x98.
     * @param flags Value merged into the low byte of the halfword at offset 0xB4, preserving its high byte.
     * @param a Float stored at offset 0x9C.
     * @param b Float stored at offset 0xA0.
     * @param c Float stored at offset 0xA8.
     * @param d Float stored at offset 0xB0.
     * @param e Float stored at offset 0xA4.
     */
    void func_001E8E00(u32 key, u16 flags, float a, float b, float c, float d, float e);

    /**
     * @brief Load the 'ANIM' resource for a key into a new list node, unless a node with that key exists.
     * @param key Resource key, stored in the node at offset 0x54.
     * @return 1 when a node was added, otherwise 0.
     */
    s32 func_001E82B0(s32 key);

    /** @brief Select and prepare the requested animation, applying a transition from the previous node when requested. */
    void func_001E84E0();

    /**
     * @brief Advance the selected node and return its vector, or (0, 0, 0, 1) when none applies.
     * @param arg Pointer argument passed through to FieldClass150280::func_001E78B0.
     * @param step Time step.
     * @return The selected node's vector.
     */
    FieldVec4B func_001E81D0(void* arg, float step);

    /**
     * @brief Find the listed node with a key.
     * @param key Key compared with each node's word at offset 0x54.
     * @return The first matching node, or null when none matches.
     */
    FieldClass150280* find(s32 key)
    {
        FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
        FieldClass150060* node = list;

        for (;;)
        {
            node = node->unk08;

            if (list == node)
            {
                break;
            }

            if (key == static_cast<FieldClass150280*>(node)->unk54)
            {
                return static_cast<FieldClass150280*>(node);
            }
        }

        return 0;
    }

    /**
     * @brief Restart the current node, if any, with a completion callback.
     * @param callback Callback stored in the node, or null.
     */
    void restart_current(FieldClass1DD400* callback)
    {
        FieldClass150280* node = unk7c;

        if (node)
        {
            node->unk5c = 1;
            node->unk50 = callback;
        }
    }

    FieldClass150EB0* unk78;
    FieldClass150280* unk7c;
    FieldClass150280* unk80[2];
    FieldClass1DD400* unk88;
    u32 unk8c;
    FieldClass150320* unk90;
    s32 unk94;
    u32 unk98;
    float unk9c;
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    u16 unkb4;
    u8 unkb6;
    u8 unkb7;
    s32 unkb8;
    u8 unkbc_0 : 1;
    u8 unkbc_1_7 : 7;
};
#endif

#endif
