#ifndef SO3_OVERLAYS_1067_00_TEXT_00200710_H
#define SO3_OVERLAYS_1067_00_TEXT_00200710_H

#include "types.h"
#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "main/heap.h"

/** A word on the script stack, accessed as an integer or a float. */
union FieldScriptStackWord
{
    u32 word;
    float number;
};

/** Whole script stack, copied as one block. */
struct FieldScriptStack
{
    FieldScriptStackWord words[256];
};

/** Whole script variable bank, copied as one block. */
struct FieldScriptVariables
{
    u32 words[32];
};

/** Whole script vector register, copied as one block. */
struct FieldScriptVector
{
    float values[4];
};

/** Script context base containing the stack, variable registers and command flags. */
class FieldClass150DC0 : public FieldListObject
{
public:
    /** @brief Initialize the script base state. */
    FieldClass150DC0();

    /**
     * @brief Copy the list links, the registers, the stack and the command flags.
     * @param other Script context to copy.
     * @return This script context.
     */
    FieldClass150DC0& operator=(const FieldClass150DC0& other)
    {
        unk04 = other.unk04;
        unk08 = other.unk08;
        list_kind = other.list_kind;
        is_listed = other.is_listed;
        unk0f = other.unk0f;
        owner = other.owner;
        number = other.number;
        instruction_index = other.instruction_index;
        stack_depth = other.stack_depth;
        *reinterpret_cast<FieldScriptStack*>(stack) = *reinterpret_cast<const FieldScriptStack*>(other.stack);
        unk420 = other.unk420;
        unk424 = other.unk424;
        *reinterpret_cast<FieldScriptVariables*>(variables) = *reinterpret_cast<const FieldScriptVariables*>(other.variables);
        *reinterpret_cast<FieldScriptVector*>(unk4a8) = *reinterpret_cast<const FieldScriptVector*>(other.unk4a8);
        *reinterpret_cast<FieldScriptVector*>(unk4b8) = *reinterpret_cast<const FieldScriptVector*>(other.unk4b8);
        reinterpret_cast<u8*>(this)[0x4C8] = reinterpret_cast<const u8*>(&other)[0x4C8];
        return *this;
    }

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the script object for release. */
    virtual void func_001DD7B0();

    virtual ~FieldClass150DC0()
    {
    }

    /**
     * @brief Return the context's fixed state value.
     * @return Always one.
     */
    virtual s32 func_00201520();

    /**
     * @brief Return the current context scale.
     * @return Context scale.
     */
    virtual float func_00201530();

    float number;
    u32 instruction_index;
    s32 stack_depth;
    FieldScriptStackWord stack[256];
    u32 unk420;
    u32 unk424;
    u32 variables[32];
    float unk4a8[4];
    float unk4b8[4];
    u8 unk4c8_0 : 1;
    u8 unk4c8_1 : 1;
    u8 unk4c8_2_7 : 6;
};

struct FieldClass159010;
struct ResidentContextObject64;
struct FieldObjectSlotOwner;
struct FieldClass154E90;
struct FieldClass154CC0;
struct FieldClass1505F0;
struct FieldClass1522C0;
struct ResidentHeap;

/** Four words of the field's receiver (field context offset 0x44) kept across a battle. */
struct FieldSavedReceiverState
{
    FieldSavedReceiverState()
    {
        unk00 = 0;
        unk08 = 0;
    }

    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
};

/** Saved copy of one of the player's markers. */
struct FieldSavedMarker
{
    float unk00;
    char name[0x10];
    u8 unk14;
    s8 unk15;
    u8 unk16[2];
};

// TODO: The game allocates 0x900 bytes for this, so some member must be 16-byte aligned; I haven't found which yet.
/** Retained field resource containing script state, object lists and context attachments. */
class FieldClass150DB0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Object size in bytes.
     * @return The storage.
     */
    static void* operator new(u32 size);

    /** @brief Construct the script context and object lists and copy the field context's links. */
    FieldClass150DB0();

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    u32 unk00;
    FieldClass150DC0 script;
    FieldSavedReceiverState receiver;
    FieldClass1502A0 list0;
    FieldClass1502A0 list1;
    FieldClass1502A0 list2;
    FieldClass1502A0 list3;
    FieldClass1502A0 list4;
    FieldClass1502A0 list5;
    FieldVec4A unk7b0;
    FieldVec4A unk7c0;
    FieldVec4A unk7d0;
    FieldVec4A unk7e0;
    FieldVec4A unk7f0;
    FieldVec4A unk800;
    FieldVec4A unk810;
    FieldVec4A unk820;
    u8 unk830[0x40];
    float unk870;
    s32 resource_index;
    void* context14;
    FieldClass14FE30* context04;
    ResidentHeap* context6c;
    FieldClass1522C0* context34;
    FieldClass1505F0* context3c;
    FieldClass154CC0* context4c;
    FieldClass154E90* context54;
    void* context58;
    FieldObjectSlotOwner* object_slots;
    ResidentContextObject64* context64;
    FieldSavedMarker* unk8a0;
    void* context24;
    FieldClass159010* context68;
    void* context28;
    void* unk8b0;
    ResidentHeap* context74;
    u32 unk8b8;
    s32 unk8bc;
    s32 unk8c0;
    s32 unk8c4;
    u32 unk8c8;
    s32 unk8cc;
    s32 unk8d0;
    s16 unk8d4;
    s16 unk8d6;
    char camera_name[0x11];
    s8 unk8e9;
    u8 unk8ea;
    u8 unk8eb;
    u8 unk8ec;
    u8 unk8ed_0 : 1;
    u8 unk8ed_1 : 1;
    u8 unk8ed_2 : 1;
    u8 unk8ed_3 : 1;
    u8 unk8ed_4 : 1;
    u8 unk8ed_5 : 1;
    u8 unk8ed_6 : 1;
    u8 unk8ed_7 : 1;
    u8 unk8ee_0 : 1;
    u8 unk8ee_1 : 1;
    u8 unk8ee_2 : 1;
    u8 unk8ee_3 : 1;
    u8 unk8ee_4_7 : 4;
    u8 unk8ef;

    /** @brief Clear the first two object lists, then destroy the lists and the script context. */
    virtual ~FieldClass150DB0();
} __attribute__((aligned(16)));

#endif

#include "overlays/1067-00/text_001FF260.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Load the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 func_002019C0(FieldResourceList14* object, s32 character_key, s32 animation_key, u8 mode);

/**
 * @brief Destroy every listed object whose key matches.
 * @param list Resource list to walk.
 * @param key Key of the objects to destroy.
 */
void func_00201CF0(FieldResourceList14* list, s32 key);

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param list Resource list to walk.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void func_00201FF0(FieldResourceList14* list, s32 keep_flagged);

/**
 * @brief Release the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 */
void func_00201870(FieldResourceList14* object, s32 character_key, u32 animation_key);

/**
 * @brief Decrement counters for matching resource entries that pass their flag checks.
 * @param object Resource list to update.
 * @param first Low-halfword key for kinds 0x43484152 and 0x41545243.
 * @param second Low-halfword key for kind 0x414E494D.
 */
void func_002016F0(FieldResourceList14* object, s32 first, u32 second);

/**
 * @brief Increment counters for matching resource entries that pass their flag checks.
 * @param object Resource list to update.
 * @param first Low-halfword key for kinds 0x43484152 and 0x41545243.
 * @param second Low-halfword key for kind 0x414E494D.
 */
void func_002017B0(FieldResourceList14* object, s32 first, s32 second);

/**
 * @brief Destroy every listed object whose two words and key all match.
 * @param object Resource list to walk.
 * @param first Word to match at 0x1C.
 * @param second Word to match at 0x20.
 * @param key Key to match.
 */
void func_00201D70(FieldResourceList14* object, u32 first, u32 second, u32 key);

/**
 * @brief Find the size selected by a resource entry's flag.
 * @param object Resource list to search.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @return The selected size, or zero when no matching entry exists.
 */
u32 func_00201E20(FieldResourceList14* object, u32 kind, u32 key);

/**
 * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
 * @param object Resource list to search.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
 * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
 */
void* func_00201EA0(FieldResourceList14* object, u32 kind, u32 key, s8* result);



#ifdef __cplusplus
}
#endif

#endif
