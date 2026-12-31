#ifndef SO3_OVERLAYS_1067_00_FLD_SAVED_STATE_H
#define SO3_OVERLAYS_1067_00_FLD_SAVED_STATE_H

#include "types.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1067-00/ParticleManager.h"

class FieldCamera;
class FieldEventShapeList;
class FieldItemPanel;
class FieldSavedState;
class FieldMapShapeChannel;
struct FieldVec4A;
struct LibUpdateList;
struct ResidentHeap;

/**
 * @brief Move the inherited shape nodes into a destination list.
 * @param object Source shape list owner.
 * @param destination Destination list.
 */
void move_shape_entries(struct FieldMapShapeChannel* object, struct LibUpdateList* destination);

/** Script variables that code outside the script reads by index. */
enum FieldScriptVariable
{
    SCRIPT_VAR_SELECTED_SLOT = 0,
    SCRIPT_VAR_WARP = 9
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

#ifdef SO3_FIELD_1070
/** Two-float script register; the older Field build (1070-00) has it where this one has a second vector. */
struct FieldScriptPair
{
    float values[2];
};
#endif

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
        unk4a8 = other.unk4a8;
        unk4b8 = other.unk4b8;
#ifdef SO3_FIELD_1070
        reinterpret_cast<u8*>(this)[0x4C0] = reinterpret_cast<const u8*>(&other)[0x4C0];
#else
        reinterpret_cast<u8*>(this)[0x4C8] = reinterpret_cast<const u8*>(&other)[0x4C8];
#endif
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
    FieldScriptVector unk4a8;
#ifdef SO3_FIELD_1070
    FieldScriptPair unk4b8;
#else
    FieldScriptVector unk4b8;
#endif
    u8 event_active : 1;
    u8 party_saved : 1;
    u8 unk4c8_2_7 : 6;
};

/** The menu camera's open and close packets, kept across a battle. */
struct FieldSavedMenuPackets
{
    FieldSavedMenuPackets()
    {
        open_packet_offset = 0;
        close_packet_offset = 0;
    }

    u32 open_packet_offset;
    u32 open_packet;
    u32 close_packet_offset;
    u32 close_packet;
};

#define FIELD_SAVED_DOOR_COUNT 16

/** Saved state of one of the map object's doors: its animation frame, name and step (FieldDoorStep). */
struct FieldDoorSetting
{
    float frame;
    char name[0x11];
    s8 state;
    u8 unk16[2];
};

// TODO: The game allocates 0x900 bytes for this, so some member must be 16-byte aligned; I haven't found which yet.
/** Retained field resource containing script state, object lists and context attachments. */
class FieldSavedState
{
public:
    static void* operator new(u32 size);

    /** @brief Construct the script context and object lists and copy the field context's links. */
    FieldSavedState();

    static void operator delete(void* object);

    u32 unk00;
    FieldScriptContext script;
    FieldSavedMenuPackets menu_packets;
    FieldUpdateList list0;
    FieldUpdateList list1;
    FieldUpdateList list2;
    FieldUpdateList list3;
    FieldUpdateList player_shapes;
    FieldUpdateList list5;
    FieldVec4A player_color_modulation;
    FieldVec4A return_position;
    FieldVec4A camera_position;
    FieldVec4A focus_position;
    FieldVec4A player_position;
    FieldVec4A camera_offset;
    FieldVec4A focus_offset;
    FieldVec4A return_rotation;
    u8 player_shape_contacts[0x40];
    float return_camera_heading;
    s32 map_index;
    FieldCamera* camera;
    FieldObjectManager* object_manager;
    ResidentHeap* field_heap;
    FieldLoaderManager* loader_manager;
    FieldEventShapeList* event_shapes;
    FieldControllerList* controllers;
    FieldEffectList* effects;
    FieldSoundList* sounds;
    FieldObjectSlotOwner* object_slots;
    FieldItemPanel* item_panel;
    FieldDoorSetting* door_settings;
    ResidentSoundBankSet* sound_banks;
    FieldOccluderList* occluders;
    FieldStatusPanel* status_panel;
    FieldCallback* transition_callback;
    ResidentHeap* battle_heap;
    void* battle_heap_block;
    s32 screen_step;
#ifdef SO3_FIELD_1070
    u32 debug_options;
#else
    s32 map_caption_key;
#endif
    s32 player_map_flags;
    u32 battle_flags;
    s32 battle_options;
    s32 enemy_battle_flag;
    s16 after_battle_music;
    s16 battle_area;
#ifdef SO3_FIELD_1070
    char map_caption[0x40];
#endif
    char camera_name[0x11];
    s8 camera_mode;
    u8 step_ground_kind;
    u8 step_sound_bank;
#ifndef SO3_FIELD_1070
    u8 unk8ec;
#endif
    u8 fixed_frame_step : 1;
    u8 script_map_flag : 1;
    u8 near_save_point : 1;
    u8 battle_starting : 1;
    u8 menu_open : 1;
    u8 action_prompt_disabled : 1;
    u8 uses_scene_clear_color : 1;
    u8 unk8ed_7 : 1;
    u8 action_prompt_active : 1;
    u8 shape_heights : 1;
    u8 blur_enabled : 1;
    u8 glow_enabled : 1;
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
#ifdef SO3_FIELD_1070
    s32 return_object_lists();
#else
    void return_object_lists();
#endif

    /**
     * @brief Take the field's objects into the retained resource: each node of the context lists is detached and
     * appended to the resource's matching list.
     */
#ifdef SO3_FIELD_1070
    s32 take_object_lists();
#else
    void take_object_lists();
#endif
} __attribute__((aligned(16)));

/**
 * @brief Find the saved field in the resident entry table.
 * @param table Resident entry table.
 * @return The saved field.
 */
static inline FieldSavedState* find_saved_field(void* table)
{
    return reinterpret_cast<FieldSavedState*>(resident_find_entry(table, RESIDENT_ENTRY_SAVED_FIELD));
}

#endif
