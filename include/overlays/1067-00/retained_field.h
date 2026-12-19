#ifndef SO3_OVERLAYS_1067_00_RETAINED_FIELD_H
#define SO3_OVERLAYS_1067_00_RETAINED_FIELD_H

#include "types.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1067-00/grid_effect.h"

class FieldEventShapeList;
class FieldSavedState;
class FieldMapShapeChannel;
struct FieldVec4A;
struct LibUpdateList;
struct ResidentContextItemPanel;
struct ResidentHeap;

/**
 * @brief Move the inherited shape nodes into a destination list.
 * @param object Source shape list owner.
 * @param destination Destination list.
 */
void move_shape_entries(struct FieldMapShapeChannel* object, struct LibUpdateList* destination);

/** Registered field object list. */
class FieldArchiveList : public FieldListObject, public LibUpdateList
{
public:
    FieldArchiveList()
    {
    }

    virtual ~FieldArchiveList();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    virtual void release();

    /** @brief Update inherited nodes when the field context permits it. */
    virtual void update();
};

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
class FieldScriptContext : public FieldListObject
{
public:
    /** @brief Initialize the script base state. */
    FieldScriptContext();

    /**
     * @brief Copy the list links, the registers, the stack and the command flags.
     * @param other Script context to copy.
     * @return This script context.
     */
    FieldScriptContext& operator=(const FieldScriptContext& other)
    {
        previous = other.previous;
        next = other.next;
        list_kind = other.list_kind;
        is_listed = other.is_listed;
        list_flags = other.list_flags;
        owner = other.owner;
        delay = other.delay;
        instruction_index = other.instruction_index;
        stack_depth = other.stack_depth;
        *reinterpret_cast<FieldScriptStack*>(stack) = *reinterpret_cast<const FieldScriptStack*>(other.stack);
        active_packet = other.active_packet;
        result = other.result;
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
    virtual void release();

    virtual ~FieldScriptContext()
    {
    }

    /**
     * @brief Return the context's fixed state value.
     * @return Always one.
     */
    virtual s32 can_run_scripts();

    /**
     * @brief Return the current context scale.
     * @return Context scale.
     */
    virtual float current_scale();

    /**
     * @brief Find the field object that owns the script.
     * @return The owning field object, or null if none matches.
     */
    FieldObject* find_owner();

    float delay;
    u32 instruction_index;
    s32 stack_depth;
    FieldScriptStackWord stack[256];
    u32 active_packet;
    u32 result;
    u32 variables[32];
    float unk4a8[4];
    float unk4b8[4];
    u8 event_mode : 1;
    u8 party_saved : 1;
    u8 unk4c8_2_7 : 6;
};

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
class FieldSavedState
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Object size in bytes.
     * @return The storage.
     */
    static void* operator new(u32 size);

    /** @brief Construct the script context and object lists and copy the field context's links. */
    FieldSavedState();

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    u32 unk00;
    FieldScriptContext script;
    FieldSavedReceiverState receiver;
    FieldUpdateList list0;
    FieldUpdateList list1;
    FieldUpdateList list2;
    FieldUpdateList list3;
    FieldUpdateList list4;
    FieldUpdateList list5;
    FieldVec4A player_color_modulation;
    FieldVec4A return_position;
    FieldVec4A unk7d0;
    FieldVec4A unk7e0;
    FieldVec4A player_position;
    FieldVec4A unk800;
    FieldVec4A unk810;
    FieldVec4A return_rotation;
    u8 player_shape_contacts[0x40];
    float return_camera_heading;
    s32 resource_index;
    void* context14;
    FieldObjectManager* context04;
    ResidentHeap* context6c;
    FieldLoaderManager* context34;
    FieldEventShapeList* context3c;
    FieldControllerList* context4c;
    FieldEffectList* context54;
    void* context58;
    FieldObjectSlotOwner* object_slots;
    ResidentContextItemPanel* context64;
    FieldSavedMarker* saved_markers;
    void* context24;
    FieldOccluderList* context68;
    void* context28;
    void* transition_callback;
    ResidentHeap* context74;
    u32 unk8b8;
    s32 unk8bc;
    s32 map_caption_key;
    s32 player_map_flags;
    u32 unk8c8;
    s32 unk8cc;
    s32 unk8d0;
    s16 battle_music;
    s16 battle_area;
    char camera_name[0x11];
    s8 camera_mode;
    u8 step_ground_kind;
    u8 step_sound_bank;
    u8 unk8ec;
    u8 fixed_frame_step : 1;
    u8 unk8ed_1 : 1;
    u8 unk8ed_2 : 1;
    u8 battle_starting : 1;
    u8 menu_open : 1;
    u8 action_prompt_disabled : 1;
    u8 uses_scene_clear_color : 1;
    u8 unk8ed_7 : 1;
    u8 action_prompt_active : 1;
    u8 shape_heights : 1;
    u8 unk8ee_2 : 1;
    u8 unk8ee_3 : 1;
    u8 unk8ee_4_7 : 4;
    u8 unk8ef;

    /** @brief Clear the first two object lists, then destroy the lists and the script context. */
    virtual ~FieldSavedState();

    /**
     * @brief Release the retained resource's buffers, clear its object lists and detach it from the context.
     */
    void release_retained_resource();

    /**
     * @brief Hand the retained resource's object lists back to the field: each node is detached and appended to the
     * context list it came from.
     */
    void return_object_lists();

    /**
     * @brief Take the field's objects into the retained resource: each node of the context lists is detached and
     * appended to the resource's matching list.
     */
    void take_object_lists();
} __attribute__((aligned(16)));

#endif
