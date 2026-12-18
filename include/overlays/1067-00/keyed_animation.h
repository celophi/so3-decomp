#ifndef SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H
#define SO3_OVERLAYS_1067_00_KEYED_ANIMATION_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/animation_channels.h"

class FieldMotionList;
class FieldAnimatedActor;
struct FieldVec4A;
struct FieldVec4B;
struct LibAnimation;
class LibClass173180;

/** Partial receiver with three aligned 128-bit slots and a ready byte at offset 0x50. */
typedef struct FieldVectorSlots50
{
    void set_translation_vector(const unsigned __int128* value);

    void set_scale_vector(const unsigned __int128* value);

    void set_orientation(const unsigned __int128* value);

    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
} FieldVectorSlots50;

/** Per-variant animation key family mappings. */
extern const s16* const D_301380[];

/** Animation state name stored in this unit. */
extern const char D_31A7D8[];

/** Flag byte of a FieldMotionNode motion node. */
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
 * vtable D_150280 in main data. FieldMotionList keeps a list of them; the
 * node owns two Lib objects and refers back to its FieldAnimatedActor owner.
 */
class FieldMotionNode : public FieldListObject
{
public:
    /**
     * @brief Evaluate the attached animation channel at the stored frame.
     * @return Evaluated value, or zero when no channel is attached.
     */
    float evaluate_channel();

    /** @brief Clear the animation pointers, flag bit 1 at offset 0x66 and the list owner. */
    void clear_animation();

    /** @brief Move the animation to its last frame and reset the attached vector state. */
    void jump_to_last_frame();

    /**
     * @brief Initialize the animation over the requested frame interval.
     * @param start First frame.
     * @param end Last frame.
     */
    void init_animation(float start, float end);

    /** @brief Construct a node with no key (-1) and mode 2. */
    FieldMotionNode();

    /** @brief Release the Lib objects of a loaded node, then destroy it. */
    virtual ~FieldMotionNode();

    // TODO: The implicit operator inlines FieldVec4B's assignment even at an inline depth of one, but the game calls
    // it out of line, so I wrote this one out.
    /**
     * @brief Copy every field after the list header, with the list header copied by the base.
     * @param other Node to copy.
     * @return This node.
     */
    FieldMotionNode& operator=(const FieldMotionNode& other)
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
     * @param arg Pointer argument passed through by FieldMotionList::func_001E81D0; not used here.
     * @param flag8 Flag bit 8 of the list's halfword at offset 0xB4.
     * @param flag9 Flag bit 9 of the list's halfword at offset 0xB4.
     * @param step Time step.
     * @return The node's vector.
     */
    FieldVec4A advance(void* arg, bool flag8, bool flag9, float step);

    LibAnimation* unk14;
    LibAnimationTarget* unk18;
    FieldAnimatedActor* unk1c;
    LibOrientedTransform* unk20;
    LibTransformOwner* unk24;
    LibClass173180* unk28;
    float unk2c;
    float unk30;
    float unk34;
    FieldVec4B unk40;
    FieldCallback* unk50;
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
 * Partial Lib list class derived from FieldUpdateList, with vtable D_1502E0 in
 * main data. Owns two FieldListObject nodes at offset 0x80 and a
 * FieldClass150320 at offset 0x90.
 */
class FieldMotionList : public FieldUpdateList
{
public:
    /** @brief Construct the list and set the parameter block at offsets 0x7C-0xBC to its defaults. */
    FieldMotionList();

    /** @brief Delete the owned objects and every listed object, then destroy the list. */
    virtual ~FieldMotionList();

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
    void set_parameters(u32 key, u16 flags, float a, float b, float c, float d, float e);

    /**
     * @brief Load the 'ANIM' resource for a key into a new list node, unless a node with that key exists.
     * @param key Resource key, stored in the node at offset 0x54.
     * @return 1 when a node was added, otherwise 0.
     */
    s32 load_animation(s32 key);

    /** @brief Select and prepare the requested animation, applying a transition from the previous node when requested. */
    void select_animation();

    /**
     * @brief Advance the selected node and return its vector, or (0, 0, 0, 1) when none applies.
     * @param arg Pointer argument passed through to FieldMotionNode::func_001E78B0.
     * @param step Time step.
     * @return The selected node's vector.
     */
    FieldVec4B advance_selected(void* arg, float step);

    /**
     * @brief Find the listed node with a key.
     * @param key Key compared with each node's word at offset 0x54.
     * @return The first matching node, or null when none matches.
     */
    FieldMotionNode* find(s32 key)
    {
        FieldListLinks* list = reinterpret_cast<FieldListLinks*>(&sentinel);
        FieldListLinks* node = list;

        for (;;)
        {
            node = node->next;

            if (list == node)
            {
                break;
            }

            if (key == static_cast<FieldMotionNode*>(node)->unk54)
            {
                return static_cast<FieldMotionNode*>(node);
            }
        }

        return 0;
    }

    /**
     * @brief Restart the current node, if any, with a completion callback.
     * @param callback Callback stored in the node, or null.
     */
    void restart_current(FieldCallback* callback)
    {
        FieldMotionNode* node = unk7c;

        if (node)
        {
            node->unk5c = 1;
            node->unk50 = callback;
        }
    }

    FieldAnimatedActor* unk78;
    FieldMotionNode* unk7c;
    FieldMotionNode* unk80[2];
    FieldCallback* unk88;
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
