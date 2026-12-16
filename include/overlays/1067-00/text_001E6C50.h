#ifndef SO3_OVERLAYS_1067_00_TEXT_001E6C50_H
#define SO3_OVERLAYS_1067_00_TEXT_001E6C50_H

#include "types.h"
#include "overlays/1067-00/text_001E1590.h"
#include "overlays/1067-00/text_0023DC90.h"
#include "main/main.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/shape.h"

/** Mask selection and angular interval used by shape evaluators. */
typedef struct FieldCondition16
{
    u32 unk00;
    float unk04;
    float unk08;
    u8 unk0c;
    u8 unk0d[3];
} FieldCondition16;

/** Partial receiver with three aligned 128-bit slots and a ready byte at offset 0x50. */
typedef struct FieldVectorSlots50
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
} FieldVectorSlots50;

/** Partial circular-list node keyed by the word at offset 0x54. */
typedef struct FieldKeyedListNode54
{
    u8 unk00[8];
    struct FieldKeyedListNode54* next;
    u8 unk0c[0x48];
    u32 unk54;
} FieldKeyedListNode54;

/** Partial receiver with a signed halfword at offset 0x3A. */
typedef struct FieldHalfword3A
{
    u8 unk00[0x3A];
    s16 unk3a;
} FieldHalfword3A;

typedef struct FieldShapeOwner18 FieldShapeOwner18;

/** Partial object receiving a byte flag at offset 0x3C and a signed count at offset 0xFC. */
typedef struct FieldCountTarget
{
    u8 unk00[0x3C];
    u8 unk3c;
    u8 unk3d[0xBF];
    s32 unkfc;
} FieldCountTarget;

/** Partial receiver holding an optional FieldCountTarget at offset 0x34. */
typedef struct FieldCountOwner34
{
    u8 unk00[0x34];
    FieldCountTarget* unk34;
} FieldCountOwner34;

/** Partial receiver with pointers at offsets 0x80 and 0x448 and a disabling bit 5 at offset 0x8C. */
typedef struct FieldGatedObject448
{
    u8 unk00[0x80];
    void* unk80;
    u8 unk84[8];
    u8 unk8c_0_4 : 5;
    u8 unk8c_5 : 1;
    u8 unk8c_6_7 : 2;
    u8 unk8d[0x3BB];
    void* unk448;
} FieldGatedObject448;

/** Partial receiver with an entry array pointer at offset 4 and entry state at offsets 0x30-0x43. */
typedef struct FieldEntryArrayObject30
{
    u8 unk00[4];
    FieldArrayEntry10* unk04;
    u8 unk08[0x28];
    u32 unk30;
    u8 unk34[4];
    s16 unk38;
    s16 unk3a;
    s16 unk3c;
    s16 unk3e;
    s16 unk40;
    u8 unk42_0_3 : 4;
    u8 unk42_4_7 : 4;
    u8 unk43_0 : 1;
    u8 unk43_1 : 1;
    u8 unk43_2_7 : 6;
} FieldEntryArrayObject30;

#ifdef __cplusplus
class FieldClass1504C0;
class FieldClass153400;

/** 16-byte aligned 4x4 float matrix stored as four rows; column 3 of the first three rows holds the translation. */
struct FieldMatrix44
{
    float m[4][4];
} __attribute__((aligned(16)));

/** Partial transform receiver with an embedded matrix at offset 0x90. */
struct FieldModelMatrix90
{
    u8 unk00[0x90];
    FieldMatrix44 transform;
};

/**
 * @brief Read the receiver's embedded transformation matrix.
 * @param object Matrix-owning receiver.
 * @return Pointer to the stored matrix; no update is performed.
 */
extern "C" const FieldMatrix44* field_get_transform_matrix(const FieldModelMatrix90* object);

/** Partial source record for FieldClass150220: three floats followed by a vector at offset 0x10. */
struct FieldRecord150220
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[4];
    FieldVec4A unk10;
};

/**
 * Partial class derived from FieldListObject, with vtable D_150220 in main
 * data. Holds a source record pointer at offset 0x18 and a done flag at bit 0
 * of offset 0x20; slot 8 is pure virtual.
 */
class FieldClass150220 : public FieldListObject
{
public:
    /** @brief Start with the done flag clear. */
    FieldClass150220()
    {
        unk20_0 = 0;
    }

    virtual ~FieldClass150220()
    {
    }

    /**
     * @brief Store the source record pointer at offset 0x18.
     * @param source Record to store.
     */
    virtual void func_001E6CF0(FieldRecord150220* source);

    /**
     * @brief Set flag bit 0 at offset 0x20.
     * @param matrix 4x4 matrix used by the overrides; ignored here.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /** @brief Clear flag bit 0 at offset 0x20. */
    virtual void func_001E6D00();

    /**
     * @brief Build the object's state from a source record and an optional matrix.
     * @param source Source record, stored at offset 0x18.
     * @param matrix Optional 4x4 matrix.
     * @param scale Scale factor; ignored by FieldClass150250.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale) = 0;

    u8 unk14[4];
    FieldRecord150220* unk18;
    float unk1c;
    u8 unk20_0 : 1;
    u8 unk20_1 : 1;
    u8 unk20_2_7 : 6;
};

/** Partial class derived from FieldClass150220, with vtable D_1501F0 in main data. */
class FieldClass1501F0 : public FieldClass150220
{
public:
    /** @brief Start as a sphere shape. */
    FieldClass1501F0()
    {
        unk14[0] = 1;
    }

    virtual ~FieldClass1501F0();

    /**
     * @brief Unless flag bit 0 at offset 0x20 is set, pass the matrix and transform the vector at offset 0x1C0 into 0x1D0 with func_00433730, then set the flag.
     * @param matrix 4x4 matrix.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /**
     * @brief Store the scaled source radius at offset 0x1E0 and, with a matrix, build a pole and three rings
     * of eight points at offset 0x30 on a dome of that radius; set the vector at offset 0x1C0 from the
     * matrix translation (or from the source centre without one) plus the source centre.
     * @param source Source record, stored at offset 0x18; its first float is the radius.
     * @param matrix Optional 4x4 matrix.
     * @param scale Scale applied to the radius stored at offset 0x1E0.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4B unk30[25];
    FieldVec4B unk1c0;
    FieldVec4A unk1d0;
    float unk1e0;
};

/**
 * Partial class derived from FieldClass150220, with vtable D_150250 in main
 * data. Holds eight corner vectors at offset 0x30, their transformed copies at
 * 0xB0, six vectors at 0x130 built from them, and a centre vector at 0x190
 * with its transformed copy at 0x1A0.
 */
class FieldClass150250 : public FieldClass150220
{
public:
    /** @brief Start as a box shape with none of its face vectors built. */
    FieldClass150250()
    {
        unk14[0] = 0;

        for (s32 i = 0; i < 6; i++)
        {
            unk130[i].w = 0.0f;
        }
    }

    virtual ~FieldClass150250();

    /**
     * @brief Unless flag bit 0 at offset 0x20 is set, transform the eight vectors at offset 0x30 and the vector at offset 0x190 by the matrix, then set the flag.
     * @param matrix 4x4 matrix.
     */
    virtual void func_001E73D0(const FieldMatrix44* matrix);

    /** @brief Clear flag bit 0 at offset 0x20 and the w component of each vector at offset 0x130. */
    virtual void func_001E6D00();

    /**
     * @brief Return the vector of one face, building it from three transformed corners when its w is zero.
     * @param face Face index, 0 to 5.
     * @return The face's vector at offset 0x130.
     */
    FieldVec4A* func_001E6FC0(s32 face);

    /**
     * @brief Build the eight corner vectors at offset 0x30 from a source record, optionally transformed by a matrix.
     * @param source Source record, stored at offset 0x18.
     * @param matrix Optional 4x4 matrix.
     * @param scale Unused by this class.
     */
    virtual void func_001E6D80(FieldRecord150220* source, const FieldMatrix44* matrix, float scale);

    u8 unk24[0xC];
    FieldVec4A unk30[8];
    FieldVec4A unkb0[8];
    FieldVec4A unk130[6];
    FieldVec4A unk190;
    FieldVec4A unk1a0;
};

/** Saved 12-byte animation entry descriptor used while its channel is replaced. */
struct FieldSavedChannelEntry
{
    s32 index;
    s16 type;
    u8 kind;
    u8 flags;
    LibClass173180* channel;
};

/**
 * Partial class with its vtable pointer at offset 0xC, after its data, with
 * vtable D_150320 in main data. It owns an array of 12-byte entries at offset 4
 * with the count at offset 8.
 */
class FieldClass150320
{
public:
    LibAnimation* unk00;
    FieldSavedChannelEntry* unk04;
    s32 unk08;

    /**
     * @brief Save animation entries and substitute channels from the shared pool.
     * @param animation Animation object.
     * @param owner Owner argument; unused.
     * @param duration Duration argument; unused.
     */
    FieldClass150320(LibAnimation* animation, void* owner, float duration);

    /** @brief Release the entries, then destroy the object. */
    virtual ~FieldClass150320();

    /** @brief Release replacement channels, restore the saved animation entries, then delete the saved entry array. */
    void func_001E9050();
};

class FieldClass150EB0;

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

/** Two vertex indices of one line segment. */
struct FieldIndexPair
{
    FieldIndexPair();

    /**
     * @brief Set both indices.
     * @param from First vertex index.
     * @param to Second vertex index.
     */
    FieldIndexPair(s16 from, s16 to)
    {
        unk00 = from;
        unk02 = to;
    }

    s16 unk00;
    s16 unk02;
};

/** Partial class derived from FieldListObject, with vtable D_150330 in main data. */
class FieldClass150330 : public FieldListObject
{
public:
    /** @brief Clear the words, array pointers and halfwords, and set flag bit 1 at offset 0x3C. */
    FieldClass150330();

    /** @brief Delete the three arrays at offsets 0x24-0x2C, then destroy the object. */
    virtual ~FieldClass150330();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /**
     * @brief Append one line segment between two vertices to a packet.
     * @param packet Packet to append to.
     * @param from First vertex.
     * @param to Second vertex.
     * @param color Packed colour, alpha in the top byte.
     */
    void func_001E9690(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color);

    /** @brief Transform the shape vertices when its shape mode or owner permits it, then mark them ready. */
    void func_001E9A50();

    /**
     * @brief Set up the shape from its owner and record, build its vertices, and move them to the record's centre.
     * @param owner Owner stored at offset 0x18; its object at offset 4 is stored at offset 0x20.
     * @param record Shape record stored at offset 0x1C; its low four flag bits select the shape.
     * @param color Packed colour stored at offset 0x14.
     * @param flag Stored in flag bit 2 at offset 0x3C; enlarges the shape by 5%.
     */
    void func_001EA2E0(FieldShapeOwner18* owner, FieldShapeRecord20* record, u32 color, s32 flag);

    /**
     * @brief Allocate and build the eight vertices and twelve edges of the box between two corners.
     * @param low Lower corner.
     * @param high Upper corner.
     */
    void func_001E9B80(const FieldVec4B* low, const FieldVec4B* high);

    /**
     * @brief Build the vertices and segments of a round shape.
     * @param radius Shape radius.
     */
    void func_001E9EA0(float radius);

    u32 unk14;
    FieldShapeOwner18* unk18;
    FieldShapeRecord20* unk1c;
    LibTransformOwner* unk20;
    FieldVec4B* unk24;
    FieldVec4B* unk28;
    FieldIndexPair* unk2c;
    float unk30;
    FieldShapeState10* unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c_0 : 1;
    u8 unk3c_1 : 1;
    u8 unk3c_2 : 1;
    s8 unk3c_3_5 : 3;
    u8 unk3c_6_7 : 2;
};

/**
 * Partial class derived from FieldListObject, with vtable D_150440 in main
 * data. Its storage is released through the Lib heap.
 */
class FieldClass150440 : public FieldListObject
{
public:
    /** @brief Initialize the command word. */
    FieldClass150440()
    {
        unk18 = 0;
    }

    /**
     * @brief Set the command word.
     * @param code Command word.
     */
    void set_code(u32 code)
    {
        unk18 = code;
    }

    u8 unk14[4];
    u32 unk18;

    /**
     * @brief Allocate storage from the Lib heap.
     * @param size Requested byte count.
     * @return Allocated storage, or null.
     */
    static void* operator new(u32 size);

    virtual ~FieldClass150440()
    {
    }

    /** @brief Detach the command node and add it to the resident queue. */
    virtual void func_001DD7B0()
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }

    /**
     * @brief Run the command for this frame.
     * @return Nonzero once the command has finished and can be removed.
     */
    virtual s32 execute() = 0;

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);
};

/** Partial class derived from FieldClass150440, with vtable D_150420 in main data. */
class FieldClass150420 : public FieldClass150440
{
public:
    /** @brief Set the command word to 0x20000. */
    FieldClass150420()
    {
        unk18 = 0x20000;
    }

    virtual ~FieldClass150420()
    {
    }
};

/** Command node that starts an animation on the list owner's actor, with vtable D_150D30 in main data. */
class FieldClass150D30 : public FieldClass150420
{
public:
    /**
     * @brief Store the animation key and its playback settings.
     * @param key Animation key; a low half of 0xFFFF takes the actor's own key.
     * @param mode Playback mode; -2 plays without flag 4.
     * @param speed Playback speed.
     * @param start Start frame, or the negated end frame to play from zero.
     * @param blend Blend value passed to the player.
     * @param end End frame.
     * @param value Word stored in the list at offset 4.
     */
    FieldClass150D30(u32 key, s32 mode, float speed, float start, float blend, float end, u32 value)
    {
        unk18 = 0x20001;
        unk24 = mode;
        unk1c = key;
        unk28 = speed;
        unk2c = start;
        unk30 = blend;
        unk34 = end;
        unk20 = value;
    }

    // TODO: func_0028A970 shifts the motion number at the key's store, after the mode, which only building the key
    // inside the constructor gives; I guessed this overload's shape.
    /**
     * @brief Store an animation key built from a motion number and its owner's key, and its playback settings.
     * @param motion Motion number, stored in the key's high half.
     * @param owner Owner's key, stored in the key's low half.
     * @param mode Playback mode; -2 plays without flag 4.
     * @param speed Playback speed.
     * @param start Start frame, or the negated end frame to play from zero.
     * @param blend Blend value passed to the player.
     * @param end End frame.
     * @param value Word stored in the list at offset 4.
     */
    FieldClass150D30(s32 motion, u32 owner, s32 mode, float speed, float start, float blend, float end, u32 value)
    {
        unk18 = 0x20001;
        unk24 = mode;
        unk1c = (motion << 16) | owner;
        unk28 = speed;
        unk2c = start;
        unk30 = blend;
        unk34 = end;
        unk20 = value;
    }

    virtual ~FieldClass150D30();

    /**
     * @brief Start the animation once the actor's current one has no callback.
     * @return Zero while the actor is busy, otherwise one.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    s32 unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
};

/**
 * Partial 0x50-byte class derived from FieldListObject, with vtable D_1504F0
 * in main data. At most one exists at a time, in D_001B6428.
 */
class FieldClass1504F0 : public FieldListObject
{
public:
    /** @brief Construct the object with its state cleared. */
    FieldClass1504F0();

    /**
     * @brief Release the Lib slot at offset 0x3C and the object at offset 0x40, reset the target's
     * state flags (resetting its scale first unless flag bit 0 or 1 is set), then destroy the object.
     */
    virtual ~FieldClass1504F0();

    /** @brief Create and attach the interface widgets for the current target. */
    void func_001ED160();

    /** @brief Reset the target's scale and flags, detach the receiver, and mark the resident context. */
    void func_001EB590();

    /** @brief Detach and queue the receiver once, request container detachment, and clear the current instance. */
    virtual void func_001DD7B0();

    /** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
    virtual void update();

    FieldClass153400* unk14;
    LibContainer* unk18;
    LibPanel* unk1c;
    LibTextWidget* unk20;
    LibPanel* unk24[2];
    LibTextWidget* unk2c[2];
    LibObject174F20* unk34[2];
    s32 unk3c;
    FieldClass1504C0* unk40;
    float unk44;
    float unk48;
    s8 unk4c;
    u8 unk4d_0 : 1;
    u8 unk4d_1 : 1;
    u8 unk4d_2 : 1;
    u8 unk4d_3 : 1;
    u8 unk4d_4 : 1;
    u8 unk4d_5 : 1;
    u8 unk4d_6 : 1;
    u8 unk4d_7 : 1;
    u8 unk4e[2];
};

/** The current FieldClass1504F0, or null. */
extern "C" FieldClass1504F0* D_001B6428;

/** Partial class derived from FieldListObject, with vtable D_150460 in main data. */
class FieldClass150460 : public FieldListObject
{
public:
    /** @brief Start at the origin; Lib's position transform constructor does this. */
    FieldClass150460();

    virtual ~FieldClass150460()
    {
    }
};

/** Transform base with MAIN vtable D_150350 and aligned vectors at 0x20-0x40. */
class FieldClass150350 : public FieldClass150460
{
public:
    virtual ~FieldClass150350()
    {
    }

    u8 unk14[0xC];
    LibVector4 unk20;
    LibVector4 unk30;
    LibVector4 unk40;
    u8 unk50;
};

extern "C" u32 D_001B65BC;
extern "C" u8 D_001B65C0;

/** Field-context transform stage observed in the destructor at 0x22B2F0. */
class FieldClass178A90 : public FieldClass150350
{
public:
    /** @brief Remove this object's mask from the resident flags, then detach it. */
    virtual ~FieldClass178A90()
    {
        u32 mask = ~unk8c;
        u32 previous = D_001B65BC;
        unk8c &= mask;
        D_001B65BC &= mask;

        if (previous != D_001B65BC)
        {
            D_001B65C0 = 1;
        }
    }

    u8 unk60[0x2C];
    u32 unk8c;
};

/** Field transform with MAIN vtable D_1503A0 and global storage release. */
class FieldClass1503A0 : public FieldClass178A90
{
public:
    virtual ~FieldClass1503A0();
};

/** Partial 0x40-byte field object with vtable D_1505B0, derived from the node base. */
class FieldClass1505B0 : public FieldListObject
{
public:
    u8 unk14[4];
    void* unk18;
    u8 unk1c;
    u8 unk1d[3];
    FieldVec4B unk20;
    float unk30;
    u32 unk34;
    u32 unk38;
    u8 unk3c[4];

    virtual ~FieldClass1505B0()
    {
    }

    /**
     * @brief Allocate storage through the Lib heap selection routine.
     * @param size Byte count to allocate.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Release storage through the Lib heap selection routine. */
    static void operator delete(void* object);
};

/** Partial rectangular shape base with dimensions and a rotation matrix. */
class FieldClass150510 : public FieldClass1505B0
{
public:
    virtual ~FieldClass150510()
    {
    }

    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[4];
    LibMatrix44Value unk50;
};

/** Partial rectangular shape with an additional mask and angle condition. */
class FieldClass150590 : public FieldClass150510
{
public:
    /**
     * @brief Initialize a rectangular shape and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param angles Angle center and range in the first two components.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34.
     * @param mask Condition mask.
     * @param flags Condition flags.
     */
    FieldClass150590(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 word38, u32 word34, u32 mask, u8 flags);

    virtual ~FieldClass150590();

    FieldCondition16 unk90;
};

/** Rectangular shape with an optional script-derived position and condition. */
class FieldClass150570 : public FieldClass150510
{
public:
    /**
     * @brief Initialize the rectangular shape and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param flags Shape and script condition flags.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34, also used as the script offset.
     */
    FieldClass150570(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34);

    virtual ~FieldClass150570();

    u8 unk90;
    u8 unk91;
    FieldVec4A unka0;
    u32 unkb0;
    u8 unkb4_0 : 1;
    u8 unkb4_1_7 : 7;
};

/** Cylindrical shape base with its radius at offset 0x40. */
class FieldClass1505D0 : public FieldClass1505B0
{
public:
    virtual ~FieldClass1505D0()
    {
    }

    float unk40;
};

/** Cylindrical shape with an optional script-derived position and condition. */
class FieldClass150530 : public FieldClass1505D0
{
public:
    /**
     * @brief Initialize the cylinder and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius and height in the first two components.
     * @param flags Shape options; bit 4 requests coordinates from the script.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34, also used as the script byte offset.
     */
    FieldClass150530(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34);

    virtual ~FieldClass150530();

    u8 unk50;
    u8 unk51;
    FieldVec4A unk60;
    u32 unk70;
    u8 unk74_0 : 1;
    u8 unk74_1_7 : 7;
};

/** Cylindrical shape with a selected mask and angular interval. */
class FieldClass150550 : public FieldClass1505D0
{
public:
    /**
     * @brief Initialize the cylinder and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius, height, angle center and angle width.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34.
     * @param mask Condition mask.
     * @param flags Condition flags.
     */
    FieldClass150550(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 word38, u32 word34, u32 mask, u8 flags);

    virtual ~FieldClass150550();

    FieldCondition16 unk50;
};

/** Partial class derived from FieldClass150460, with vtable D_150490 in main data. */
class FieldClass150490 : public FieldClass150460
{
public:
    virtual ~FieldClass150490();

    /**
     * @brief Add the object's GS register writes to a packet; this class adds none.
     * @param packet Packet to append to.
     */
    virtual void func_001EAC90(ResidentPacket* packet);
};

/**
 * Partial class derived from FieldClass150490, with vtable D_1504C0 in main
 * data. Owns a list of FieldListObject objects at offset 0x38.
 */
class FieldClass1504C0 : public FieldClass150490
{
public:
    /** @brief Start with no shapes, no owner and the state flags clear. */
    FieldClass1504C0()
    {
        reinterpret_cast<FieldVec4B&>(unkb0) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        unk30 = 0;
        unkc4_1 = 0;
        unkc4_3 = 0;
        unkc4_4 = 0;
        unkc4_2 = 0;
        unkc4_5 = 0;
    }

    /** @brief Detach and delete every object in the list at offset 0x38, then destroy the object. */
    virtual ~FieldClass1504C0();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /** @brief Advance the counter at offset 0xC0, then call func_001EA730 when the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set. */
    virtual void update();

    /**
     * @brief Create and attach shapes from successive records until the record's terminal flag is set.
     * @param owner Shape owner.
     * @param record First shape record.
     */
    void func_001EAE60(FieldShapeOwner18* owner, FieldShapeRecord20* record);

    /**
     * @brief Create and attach shapes from the owner's indexed record array.
     * @param owner Shape owner containing the record index.
     * @param data Shape state and record arrays.
     */
    void func_001EAF60(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Create shapes for an owner array and its nested child arrays.
     * @param owner First owner descriptor.
     * @param data Shape records and state entries.
     */
    void func_001EB070(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Bind shape data, create the owner's indexed shapes and process its children.
     * @param owner Owner descriptor.
     * @param data Shape records and state entries.
     */
    void func_001EB2F0(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Allocate a shape, append it to the list and bind its owner's state and record.
     * @param owner Shape owner and state index.
     * @param record Shape record to bind.
     */
    void append_shape(FieldShapeOwner18* owner, FieldShapeRecord20* record)
    {
        FieldClass150330* shape = new(0) FieldClass150330;
        unk38.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->unk34 = &unk34->unk08[owner->unk0c].unk04;
        shape->func_001EA2E0(owner, record, 0x8040FF40, unkc4_5);
    }

    /** @brief Update the object; update calls it after advancing the counter when the gating flags are set. */
    void func_001EA730();

    /**
     * @brief When the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set, set the packet's byte at
     * offset 0x15 and wrap func_001EAA10's output in GS register writes.
     * @param packet Packet to append to.
     */
    virtual void func_001EAC90(ResidentPacket* packet);

    /**
     * @brief Append the object's own GS data to a packet.
     * @param packet Packet to append to.
     */
    void func_001EAA10(ResidentPacket* packet);

    u8 unk14[0x1C];
    FieldShapeOwner18* unk30;
    FieldShapeData10* unk34;
    LibUpdateList unk38;
    FieldVec4A unkb0;
    s32 unkc0;
    u8 unkc4_0 : 1;
    u8 unkc4_1 : 1;
    u8 unkc4_2 : 1;
    u8 unkc4_3 : 1;
    u8 unkc4_4 : 1;
    u8 unkc4_5 : 1;
    u8 unkc4_6_7 : 2;
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Sentinel-terminated animation key families. */
extern const s16 D_301100[];
/** Per-variant animation key family mappings. */
extern const s16* const D_301380[];

/** Animation state name stored in this unit. */
extern const char D_31A7D8[];

/** Shared animation channel pool. */
extern LibTrackPool<LibPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;

/**
 * @brief Acquire and reset the next available channel in the pool.
 * @param pool Channel pool.
 * @return Acquired channel, or null when none is available.
 */
LibPooledSlerpQuaternionTrack* func_001E93E0(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool);

/**
 * @brief Release a vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel.
 */
void func_001E9390(LibClass173180* channel);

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

/**
 * @brief Find a node whose word at offset 0x54 matches the key, stopping on return to the list head.
 * @param list Head of a circular list; its links are assumed nonnull.
 * @param key Value compared with the word at offset 0x54.
 * @return The first matching node, or null if none matches.
 */
FieldKeyedListNode54* func_001E8490(FieldKeyedListNode54* list, u32 key);

/**
 * @brief Read the signed halfword at offset 0x3A.
 * @param object Receiver to inspect.
 * @return The stored halfword.
 */
s16 func_001E9380(const FieldHalfword3A* object);

/**
 * @brief Advance to the next owner descriptor.
 * @param owner Current descriptor.
 * @return Next descriptor in the array.
 */
FieldShapeOwner18* func_001EB2B0(FieldShapeOwner18* owner);

/**
 * @brief Test bit 5 of the flag byte at offset 0xA.
 * @param record Record to inspect.
 * @return 1 when the bit is set, otherwise 0.
 */
s32 func_001EB2C0(const FieldShapeOwner18* record);

/**
 * @brief Read the leading pointer.
 * @param record Record to inspect.
 * @return The stored pointer.
 */
FieldShapeOwner18* func_001EB2D0(const FieldShapeOwner18* record);

/**
 * @brief Read the signed halfword at offset 0xE.
 * @param record Record to inspect.
 * @return The stored halfword.
 */
s16 func_001EB2E0(const FieldShapeOwner18* record);

/**
 * @brief Store a count and set the byte flag in the optional target at offset 0x34.
 * @param object Receiver holding the target.
 * @param count Signed count stored at the target's offset 0xFC.
 */
void func_001EB690(FieldCountOwner34* object, s32 count);

/**
 * @brief Test that both pointers at offsets 0x80 and 0x448 are set and bit 5 at offset 0x8C is clear.
 * @param object Receiver to inspect.
 * @return 1 when all conditions hold, otherwise 0.
 */
s32 func_001ECF10(const FieldGatedObject448* object);

/**
 * @brief Clear the entry array pointer, counters and flags, and set both nibbles and the three halfword indices to their initial values.
 * @param object Receiver to reset.
 */
void func_001E94F0(LibSlerpQuaternionTrackBase* object);

/**
 * @brief Create the FieldClass1504F0 instance and insert it into g_update_list.
 *
 * When flag is set and bit 3 of the field context byte at offset 0xDE is clear,
 * the bit is written clear and nothing is created. Nothing is created while an
 * instance exists.
 * @param flag Stored in flag bit 2 at offset 0x4D of the new object.
 * @return 1 when an object was created and inserted, otherwise 0.
 */
s32 func_001E95B0(s32 flag);

#ifdef __cplusplus
}
#endif

#endif
