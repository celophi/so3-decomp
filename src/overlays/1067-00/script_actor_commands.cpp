#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/retained_field.h"

void func_4D9F40(FieldWordAt210*, const FieldWordAt210*);

extern u32 D_001B65B4;

/** Named-actor base with table 0x15AC40 and native extent 0x4E0. */
class FieldNamedActorBase : public FieldRigidBody
{
public:
    /** @brief Destroy the inherited actor. */
    virtual ~FieldNamedActorBase();

    u32 settings;
    char name[17];
    u8 hit_sound_count;
};

/** Actor created by the native 0x0024C0B0 constructor. */
class FieldNamedActor : public FieldNamedActorBase
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor and its named resource state. */
    FieldNamedActor();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldNamedActor();

    /**
     * @brief Bind a named resident object and its settings.
     * @param name Object name.
     * @param first First scalar setting.
     * @param mask Setting mask.
     * @param duration Duration setting.
     * @return One when found, zero otherwise.
     */
    s32 bind_scene_entry(const char* name, float first, u32 mask, float duration);

    u8 fade_start_color[0xB2];
    u8 saved_mesh_flag;
};

/** Partial owner of two deferred-release queues. */
struct FieldDeferredQueues
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x204];
    s32 unk220;
    s32 unk224;

    /**
     * @brief Test whether either queue contains pending entries.
     * @return Whether an entry remains.
     */
    bool has_pending() const
    {
        s32 next = unk18 + 1;

        if (next >= 128)
        {
            next = 0;
        }

        if (unk14 != next)
        {
            return true;
        }

        next = unk224 + 1;

        if (next >= 128)
        {
            next = 0;
        }

        if (unk220 != next)
        {
            return true;
        }

        return false;
    }
};

/** Partial context containing the resource and callback managers. */
struct FieldContextResourceManagers
{
    u8 unk00[0x2C];
    FieldArchiveListView* resources;
    void* unk30;
    void* callbacks;
};

/** Packed coordinates whose fourth word identifies the actor. */
struct FieldRuntimePosition16
{
    float x;
    float y;
    float z;
    s32 key;

    /**
     * @brief View the four raw slots as vector data.
     * @return Reference to the packed data.
     */
    const FieldVec4A& vector() const
    {
        return *(const FieldVec4A*)this;
    }
} __attribute__((aligned(16)));

/** Partial resource section containing the table of packed actor positions. */
struct FieldRuntimePositions
{
    u8 unk00[0x7E0];
    FieldRuntimePosition16 positions[256];
    u8 count;
    u8 unk17e1[2];
    u8 mode;
};

/** Partial resident receiver tested before the actor is created. */
struct FieldResidentTimer90
{
    u8 unk00[0x90];
    float unk90;
};

struct FieldScriptCursorS8 { u8 pad[0x548]; s8* current; };
struct FieldScriptCursorU32
{
    /**
     * @brief Turn the player's outline on or off in five seconds, as the operand's bit 0 says.
     * @return Always one.
     */
    s32 arm_player_outline();

    /**
     * @brief Queue a draw-layer change on the selected actor.
     * @return Always one.
     */
    s32 queue_set_draw_layers();

    /**
     * @brief Wait until the resource loader with the operand key has finished.
     * @return Zero while waiting, otherwise one.
     */
    s32 wait_for_resource_loader();

    /**
     * @brief Queue a change of the selected actor's current model node.
     * @return Always one.
     */
    s32 queue_select_model_node();

    /**
     * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
     * @return Always one.
     */
    s32 snap_to_object();

    /**
     * @brief Queue a packed byte command on the selected object.
     * @param count Number of operand words; the mask defaults to 3 without a second word.
     * @return Always one.
     */
    s32 queue_packed_bytes(u32 count);

    /**
     * @brief Queue giving the selected named actor the operand break flag.
     * @return Always one.
     */
    s32 queue_set_break_flag();

    /**
     * @brief Queue a transform restore on the selected object's command list.
     * @return Always one.
     */
    s32 queue_restore_transform();

    /**
     * @brief Queue a change of the cell the selected actor's eye blend shows.
     * @return Always one.
     */
    s32 queue_set_face_cell();

    /**
     * @brief Queue an eye blend coordinate move with four goals and a frame count on the selected actor.
     * @return Always one.
     */
    s32 queue_move_face_coordinates();

    /**
     * @brief Queue an attach-to-keyed-object command on the selected object.
     * @param count Number of operand words; without a name the name is cleared.
     * @return Always one.
     */
    s32 queue_attach_actor(u32 count);

    /**
     * @brief Queue storing the operand word as the selected character's right foot.
     * @return Always one.
     */
    s32 queue_set_right_foot();

    /**
     * @brief Queue storing the operand word as the selected character's left foot.
     * @return Always one.
     */
    s32 queue_set_left_foot();

    /**
     * @brief Clear the selected actor's animation key and second command list, then reset its state.
     * @return Always one.
     */
    s32 restart_idle_motion();

    /**
     * @brief Queue the selected actor's idle animation.
     * @return Always one.
     */
    s32 queue_idle_animation_command();

    /**
     * @brief Queue a FieldWaitThenReactCommand reaction command on the selected object.
     * @return Always one.
     */
    s32 queue_wait_then_react();

    /**
     * @brief Queue a volume and voice change of the sound with an id on the selected actor.
     * @return Always one.
     */
    s32 queue_change_sound();

    /**
     * @brief Queue stopping the sound with an id on the selected actor.
     * @return Always one.
     */
    s32 queue_stop_sound();

    /**
     * @brief Queue a sound with five operand words and an optional name on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_play_sound(u32 count);

    /**
     * @brief Queue an eye blend mode and rate change on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_set_eye_blend_mode(u32 count);

    /**
     * @brief Set the selected character's step sound, or clear it and set its ground kind and sound bank.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 set_step_sound(u32 count);

    /**
     * @brief Queue two scalars for one of the selected actor's face morphs.
     * @return Always one.
     */
    s32 queue_set_face_morph();

    /**
     * @brief Queue a follow of the object with a key, at an offset, on the selected actor.
     * @return Always one.
     */
    s32 queue_follow_object();

    /**
     * @brief Queue an intensity fade on the selected light actor, defaulting the target to its initial intensity.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_fade_light_intensity(u32 count);

    /**
     * @brief Queue holding the selected rigid body asleep, or letting it go with an optional push.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_hold_body(u32 count);

    /**
     * @brief Queue breaking the selected named actor, or resetting its pose, as the operand flags say.
     * @return Always one.
     */
    s32 queue_break_named_actor();

    /**
     * @brief Queue a motion set change on the selected actor.
     * @return Always one.
     */
    s32 queue_select_motion_set();

    /**
     * @brief Queue look-at settings on the selected actor; a zero reach becomes effectively endless.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_look_at(u32 count);

    /**
     * @brief Queue a wait for the selected actor's colour fade.
     * @return Always one.
     */
    s32 queue_wait_color_fade();

    /**
     * @brief Queue a colour fade on the selected actor.
     * @param count Number of operand words; fewer than three starts from the object's colour.
     * @return Always one.
     */
    s32 queue_color_fade(u32 count);

    /**
     * @brief Queue closing the first door the selected actor drives near it, with an optional close sound.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_close_nearby_door(u32 count);

    /**
     * @brief Queue a wait while the selected actor is still going through a door.
     * @return Always one.
     */
    s32 queue_wait_door();

    /**
     * @brief Queue having the selected actor drive the nearest free door.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_drive_nearest_door(u32 count);

    /**
     * @brief Queue a touch script change on the selected actor.
     * @return Always one.
     */
    s32 queue_set_touch_script();

    /**
     * @brief Queue a talk script change on the selected actor.
     * @return Always one.
     */
    s32 queue_set_talk_script();

    /**
     * @brief Queue a wait for the selected actor to land.
     * @return Always one.
     */
    s32 queue_wait_landing();

    /**
     * @brief Queue a jump with a heading in degrees, a fall speed and a forward speed on the selected actor.
     * @return Always one.
     */
    s32 queue_jump();

    /**
     * @brief Queue a restart of the selected actor's idle command list.
     * @return Always one.
     */
    s32 queue_restart_idle_commands();

    /**
     * @brief Queue a delay on the selected actor's idle command list.
     * @return Always one.
     */
    s32 queue_idle_delay();

    /**
     * @brief Queue a wait for the selected actor's idle command list.
     * @return Always one.
     */
    s32 queue_wait_idle_commands();

    /**
     * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
     *        animation command to it.
     * @param count Number of operand words.
     * @return Zero while the actor is busy or has no animation list, otherwise one.
     */
    s32 queue_start_animation(u32 count);

    /**
     * @brief Queue setting or clearing actor features with a mask, a flag and an optional scalar on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_set_actor_features(u32 count);

    /**
     * @brief Queue an enemy behavior with optional scalars and point list on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_enemy_behavior(u32 count);

    /**
     * @brief Queue a scale change over a duration on the selected actor.
     * @return Always one.
     */
    s32 queue_scale();

    /**
     * @brief Queue a turn toward the object with a key, with a duration and an optional offset, on the selected actor.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_face_object(u32 count);

    /**
     * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
     * @param count Number of operand words; two selects the heading form.
     * @return Always one.
     */
    s32 queue_turn(u32 count);

    /**
     * @brief Queue a move speed change on the selected actor; the operand is per hour and is converted to per frame.
     * @return Always one.
     */
    s32 queue_set_move_speed();

    /**
     * @brief Queue a move to a position with three integer components on the selected actor.
     * @return Always one.
     */
    s32 queue_set_position();

    /**
     * @brief Queue a FieldSelectEventCommand command with the operand offset on the selected object.
     * @return Always one.
     */
    s32 queue_select_event();

    /**
     * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_movement_mode(u32 count);

    /**
     * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
     * @param count Number of operand words.
     * @return Always one.
     */
    s32 queue_wait_movement(u32 count);

    /**
     * @brief Queue setting the repeat mode of the selected actor's motion track.
     * @return Always one.
     */
    s32 queue_set_track_repeat_mode();

    /**
     * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
     * @param count Number of operands supplied; a ninth operand selects the event flag.
     * @return Zero while the previous actor is waiting, otherwise one.
     */
    s32 create_enemy_actor(u32 count);

    u8 unk00[0x14];
    float delay;
    u8 unk18[0x408];
    u32 active_packet;
    u8 unk424[0x124];
    u32* current;
};

/** Partial actor view containing its command list and status flags. */
struct FieldActorCommandState
{
    u8 unk00[0x60];
    FieldVec4A initial_color;
    u8 unk70[0x1D];
    u8 transform_locked : 1;
    u8 keep_unloaded : 1;
    u8 unk8d_2_7 : 6;
    u8 unk8e[0x36];
    FieldCommandList commands;
    u8 unk140[0x244];
    FieldUpdateList* idle_commands;
    u8 unk388[8];
    float initial_intensity;
    u8 unk394[0x16C];
    FieldObject* unk500[24];
    u8 unk560[0x30];
    u8 unk590_0_6 : 7;
    u8 unk590_7 : 1;
    u8 unk591[0x33];
    u8 move_mode;
    u8 unk5c5[8];
    u8 follows_track : 1;
    u8 steer_blocked : 1;
    u8 is_streamed : 1;
    u8 load_requested : 1;
    u8 unk5cd_4_7 : 4;

    /**
     * @brief Test whether the actor counts as present: it isn't streamed, or its load was requested.
     * @return True when the actor isn't streamed or its load was requested.
     */
    bool is_resident() const
    {
        if (!is_streamed)
        {
            return true;
        }

        if (load_requested)
        {
            return true;
        }

        return false;
    }
};

struct FieldFootValue { u8 pad[0xA4]; float value; };
struct FieldActorFeet { u8 pad[0x57C]; FieldFootValue* left; FieldFootValue* right; };
struct FieldScriptVec { u8 pad[0x428]; float x; float y; float z; u32 flags; };
struct FieldSourceVec { u8 pad[0x20]; float x; float y; float z; u8 rest[0x44]; u32 object_id; };
struct FieldRecord20 {
    u32 unk0;
    u32 value4;
    u8 flag8 : 1;
    u8 other8 : 7;
    u8 pad9[3];
    s32 indexC;
    u32 value10;
    u8 byte14;
    u8 byte15;
    u8 flag160 : 1;
    u8 flag161 : 1;
    u8 flag162 : 1;
    u8 other16 : 5;
    u8 pad17[9];
};

struct FieldRecords {
    u8 pad0[0x1C];
    FieldRecord20* records;
    u32 value20;
    s32 count;
    u8 pad28[5];
    u8 byte2D;
    u8 byte2E;
    u8 byte2F;
};

/**
 * @brief Test whether a resident actor still has pending commands.
 * @return True when a matching actor has pending commands.
 */
static inline bool field_actor_commands_pending()
{
    FieldListLinks* list = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(node);

        if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldActorCommandState* state = (FieldActorCommandState*)actor;

            if (state->is_resident() && state->commands.is_finished())
            {
                return true;
            }
        }
    }

    return false;
}

/**
 * @brief Read the buffer address, aligning it to 128 bytes unless a record flag exempts it.
 * @param record Resource record.
 * @return Buffer address.
 */
static inline u32 field_record_buffer_address(FieldRecord20* record)
{
    if (record->flag8 || record->flag162)
    {
        return record->value4;
    }

    return (record->value4 + 127) & ~0x7F;
}

/** @brief Destroy the callback object. */
FieldDisplayEffectRequest::~FieldDisplayEffectRequest()
{
}

/** @brief Apply the packed callback fields, then unlink and release this object. */
void FieldDisplayEffectRequest::update()
{
    g_display_manager->set_display_effect(g_display, enabled != 0, unk19 != 0, unk1a != 0, level, 0xFFFFFF);
    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 16.
 */
s32 FieldDisplayEffectRequest::get_default_list_kind()
{
    return 16;
}

/** @brief Unlink the callback and add it to the resident queue. */
void FieldDisplayEffectRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the queue object. */
FieldWaitActorCommandsTask::~FieldWaitActorCommandsTask()
{
}

/** @brief Unlink and add this object to the resident queue. */
void FieldWaitActorCommandsTask::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Store the script float in both of the selected actor's foot placements.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_foot_value(FieldScriptCursorF32* cursor)
{
    FieldActorFeet* feet = (FieldActorFeet*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float value = *cursor->current;
    feet->left->value = value;
    feet->right->value = value;
    return 1;
}

/**
 * @brief Show or hide the models of every enemy actor, as the operand's bit 0 says.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_enemy_models_visible(FieldScriptCursorU32* cursor)
{
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_models_visible((*cursor->current & 1) != 0);
        }
    }

    return 1;
}

/**
 * @brief Queue the selected channel with the script value and flags.
 * @param cursor Script operands and channel selection.
 * @return Always one.
 */
s32 queue_entry_fast_forward(FieldScriptCursorU32* cursor)
{
    reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float value = *(float*)cursor->current++;
    u32 flags = *cursor->current;
    FieldEntryFastForwardRequest* object = new(0) FieldEntryFastForwardRequest;

    if (object == 0)
    {
        cursor->delay = 1.0f;
        return 1;
    }

    object->object_id = (cursor->active_packet >> 16) & 0xFFFF;
    object->ticks = value;
    object->flags = flags;
    g_update_list->append_node(object, -1);
    return 1;
}

/**
 * @brief Show or hide every enemy actor, as the operand's bit 0 says.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_enemies_visible(FieldScriptCursorU32* cursor)
{
    FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_visible((*cursor->current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Queue enabling or disabling a named scene entry of the selected actor.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_enable_scene_entry(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldEnableSceneEntryCommand* object = new FieldEnableSceneEntryCommand((*cursor->current & 1) != 0, cursor->current + 1);

    if (object == 0)
    {
        cursor->delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Set the selected actor's turn duration scale.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_turn_duration_scale(FieldScriptCursorF32* cursor)
{
    FieldActor* actor = (FieldActor*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    actor->turn_duration_scale = *cursor->current;
    return 1;
}

/**
 * @brief Turn the player's outline on or off in five seconds, as the operand's bit 0 says.
 * @return Always one.
 */
s32 FieldScriptCursorU32::arm_player_outline()
{
    void* player = g_field_context_ref->context->player;

    if (player != 0)
    {
        arm_outline(player, (*current & 1) != 0);
    }

    return 1;
}

/**
 * @brief Queue a light mask change on the selected actor.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_set_light_mask(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldSetLightMaskCommand* object = new FieldSetLightMaskCommand(*cursor->current);

    if (object == 0)
    {
        cursor->delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Queue the target float on the selected object's command list.
 * @param cursor Script operands and object selection.
 * @return Always one.
 */
s32 queue_script_float(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldStoreFloatCommand* object = new FieldStoreFloatCommand(*(float*)cursor->current);

    if (object == 0)
    {
        cursor->delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Fill the selected actor resource slots.
 * @param cursor Script key operands.
 * @param count Number of operands to consume.
 * @return Always one.
 */
s32 fill_actor_resource_slots(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObjectManager* list;
    FieldActorCommandState* owner;
    owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    s32 enabled = (*cursor->current & 0x80000000) != 0;
    s32 index = 0;
    list = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager);

    while (index < count)
    {
        FieldObject* found = list->find_object_by_id(*(u16*)cursor->current, 0x800);

        if (found && index < 24)
        {
            owner->unk500[index] = found;
            owner->unk590_7 = enabled != 0;
        }

        index++;
        cursor->current++;
    }

    return 1;
}

/**
 * @brief Queue a draw-layer change on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_draw_layers()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetDrawLayersCommand* command = new FieldSetDrawLayersCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Wait for pending releases, then remove the requested resource entries.
 * @param cursor Script resource operands.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 remove_resource_entries(FieldScriptCursorU32* cursor, u32 count)
{
    FieldDeferredQueues* queues = (FieldDeferredQueues*)g_field_context_ref->context->release_rings;

    if (queues->has_pending())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    u32 key = *cursor->current++;
    FieldContextResourceManagers* context = (FieldContextResourceManagers*)g_field_context_ref->context;
    FieldArchiveListView* resources = context->resources;

    if (count > 1)
    {
        s32 remaining = count - 1;

        while (remaining > 0)
        {
            u32 first = *cursor->current++;
            u32 second = *cursor->current++;
            destroy_matching_listed(resources, first, second, key);
            remaining -= 2;
        }
    }
    else if (key != 0xFFFFFFFF)
    {
        remove_loader_by_key(context->callbacks, key, 0);
    }

    return 1;
}

/**
 * @brief Wait until the resource loader with the operand key has finished.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldScriptCursorU32::wait_for_resource_loader()
{
    u32 key = *current;
    FieldContextResourceManagers* context = (FieldContextResourceManagers*)g_field_context_ref->context;
    u8 status = loader_state_for_key(context->callbacks, key, 0);

    switch (status)
    {
    case 0xFE:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }

        return 1;
    }
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create and register the selected resource loader without advancing the operand.
 * @param cursor Script key operand.
 * @return Always one.
 */
s32 create_resource_loader(FieldScriptCursorU32* cursor)
{
    s32 key = *cursor->current;
    FieldScriptResourceLoader* loader = new FieldScriptResourceLoader;
    point_loader_at_file(loader, key);
    FieldResourceLoaderList* manager = (FieldResourceLoaderList*)g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/** @brief Release the scene-resource records and destroy the inherited loader. */
FieldRangeLoader::~FieldRangeLoader()
{
    release_requests();
}

/** @brief Construct the common resource-loader state and clear its scene descriptor. */
FieldRangeLoader::FieldRangeLoader()
{
    range = 0;
    load_kind = 4;
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 * @param state Loader view containing the allocated slots and their capacity.
 */
void field_reset_scene_resource_requests(FieldRecords* state)
{
    if (state->records != 0)
    {
        for (s32 i = 0; i < state->count; ++i)
        {
            FieldRecord20& record = state->records[i];
            record.indexC = -1;
            record.value4 = 0;
            record.value10 = 0;
            record.flag160 = 0;
            record.flag161 = 1;
            record.flag8 = 0;
            record.flag162 = 0;
            record.byte14 = 0;
            record.byte15 = 0;
        }
    }

    state->value20 = 0;
    state->byte2F = 0;
    state->byte2D = 0;
    state->byte2E = 0;
}

s32 func_001F2EB0(FieldScriptCursorU32* cursor, u32 count)
{
    D_001B65B4 = *cursor->current;
    g_field_context_ref->context->unkd4 = *cursor->current;
    return 1;
}

s32 ignore_script_command(void* object) { return 1; }

s32 set_actor_dangling_slots(FieldScriptCursorS8* cursor)
{
    void* state = reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    set_dangling_slot_count((FieldCharacterSlotsView*)state, *cursor->current);
    return 1;
}

/**
 * @brief Queue a change of the selected actor's current model node.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_select_model_node()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSelectModelNodeCommand* command = new FieldSelectModelNodeCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
 * @return Always one.
 */
s32 FieldScriptCursorU32::snap_to_object()
{
    FieldAnimatedActor* actor = (FieldAnimatedActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;
    u32 flags = *current;
    FieldAnimatedActor* other =
        (FieldAnimatedActor*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 2);

    actor->set_position(&other->position);
    set_rotation_and_facing(actor, &other->rotation, 0.0f);

    if ((flags & 1) && (actor->type_flags & FIELD_TYPE_CHARACTER) && (other->type_flags & FIELD_TYPE_CHARACTER))
    {
        FieldMotionNode* source = other->motion_list->current;
        FieldMotionNode* target = actor->motion_list->current;
        float length = source->animation->unk64;
        target->frame = field_wrap(source->frame, length);
    }

    return 1;
}

/**
 * @brief Load an alternative model for each operand on the selected character, or release its attached resources
 * when the first operand is -1.
 * @param cursor Script operands.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 load_alternative_models(FieldScriptCursorS32* cursor, u32 count)
{
    void* actor = reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (*cursor->current == -1)
    {
        release_attached_resources(static_cast<FieldCharacterActor*>(actor));
    }
    else
    {
        for (u32 i = 0; i < count; ++i)
        {
            s32 model = *cursor->current++;
            load_alternative_model(static_cast<FieldCharacterActor*>(actor), model);
        }
    }

    return 1;
}

/**
 * @brief Queue a packed byte command on the selected object.
 * @param count Number of operand words; the mask defaults to 3 without a second word.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_packed_bytes(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = *current++;
    u32 mask = 3;

    if (count > 1)
    {
        mask = *current;
    }

    FieldPackedBytesCommand* command = new FieldPackedBytesCommand(value, mask);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue giving the selected named actor the operand break flag.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_break_flag()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetBreakFlagCommand* command = new FieldSetBreakFlagCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * Light with vtable D_150670 in main data, created by the script command at 0x1F33E0. Its transform slots point at
 * this overlay's copies.
 */
class FieldScriptLight : public LibLight
{
public:
    virtual ~FieldScriptLight();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    u8 unk2a0[0x10];
};

/**
 * @brief Create a light-following actor and its light from the script operands.
 * @return Always one.
 */
s32 FieldScriptCommandState::create_light_actor()
{
    FieldLightActor* actor = new FieldLightActor;

    if (!actor)
    {
        return 1;
    }

    LibLight* light = new FieldScriptLight;

    if (!light)
    {
        return 1;
    }

    actor->object_id = *current++;
    LibVector4 position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    light->set_translation_vector(&position);
    light->kind = *(const u8*)current;
    light->unk28b = *current++ >> 8;
    field_light_update_attenuation(light);
    light->mask = *current++;
    u32 flags = *current++;

    if (flags & 0x1)
    {
        light->unk28d = 1;
    }
    else
    {
        light->unk28d = 0;
    }

    if (flags & 0x4)
    {
        light->unk290 = 1;
    }
    else
    {
        light->unk290 = 0;
    }

    if (flags & 0x10)
    {
        light->unk288 = 1;
    }
    else
    {
        light->unk288 = 0;
    }

    if (flags & 0x20)
    {
        light->unk289 = 1;
    }
    else
    {
        light->unk289 = 0;
    }

    if (flags & 0x40)
    {
        light->unk28e = 1;
    }
    else
    {
        light->unk28e = 0;
    }

    if (flags & 0x80)
    {
        light->unk28a = 1;
    }
    else
    {
        light->unk28a = 0;
    }

    if (flags & 0x100)
    {
        light->unk28c = 1;
    }
    else
    {
        light->unk28c = 0;
    }

    light->color.w = *(const float*)current++;
    u32 color = *current++;
    light->color.x = (float)(color & 0xFF) / 255.0f;
    light->color.y = (float)((color >> 8) & 0xFF) / 255.0f;
    light->color.z = (float)((color >> 16) & 0xFF) / 255.0f;
    float near = *(const float*)current++;
    light->unk268 = *(const float*)current++;
    field_light_update_attenuation(light);
    float range = *(const float*)current++;
    light->unk284 = *(const float*)current++;
    light->cone_angle = *(const float*)current++;
    func_004C9BA0(light);
    light->unk278 = *(const float*)current++;
    func_004C9BA0(light);
    light->unk274 = near;
    light->unk27c = range;
    field_light_update_attenuation(light);
    g_light_list->append_node(light, -1);
    actor->light = light;
    actor->bind_transform(light);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

/**
 * @brief Set all four components to one value.
 * @param value Value for every component.
 */
inline LibClass173490Entry::LibClass173490Entry(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibClass173490Entry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    type_id = type;
}

// TODO: Lib keeps this constructor out of line, but the light constructor copy here inlines it, so it is only inline
// in this unit.
/** @brief Initialize the transform without a look-at target or roll. */
inline LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

// TODO: The game calls this constructor from func_001F33E0 and keeps this copy after it, so its body only follows
// that caller here.
/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    unk268 = 480.0f;
    unk274 = 0.0f;
    unk278 = 44.0f;
    unk27c = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    unk28b = 0;
    unk28c = 0;
    unk28d = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

/** @brief Destroy the look-at transform and its transform base. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/**
 * @brief Queue a transform restore on the selected object's command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_restore_transform()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldRestoreTransformCommand* command = new FieldRestoreTransformCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the cell the selected actor's eye blend shows.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_face_cell()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetFaceCellCommand* command = new FieldSetFaceCellCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an eye blend coordinate move with four goals and a frame count on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_move_face_coordinates()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float second_x = *(float*)current++;
    float second_y = *(float*)current++;
    float first_x = *(float*)current++;
    float first_y = *(float*)current++;
    float frames = *current;
    FieldMoveFaceCoordinatesCommand* command =
        new FieldMoveFaceCoordinatesCommand(second_x, second_y, first_x, first_y, frames);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an attach-to-keyed-object command on the selected object.
 * @param count Number of operand words; without a name the name is cleared.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_attach_actor(u32 count)
{
    FieldObject* owner = (FieldObject*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;

    if (owner->type_flags & FIELD_TYPE_TRACK)
    {
        key |= 0x80000000;
    }

    FieldAttachActorCommand* command = new FieldAttachActorCommand(key, count > 1 ? (const char*)current : 0);
    ((FieldActorCommandState*)owner)->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue storing the operand word as the selected character's right foot.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_right_foot()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetRightFootCommand* command = new FieldSetRightFootCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue storing the operand word as the selected character's left foot.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_left_foot()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetLeftFootCommand* command = new FieldSetLeftFootCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's animation key and second command list, then reset its state.
 * @return Always one.
 */
s32 FieldScriptCursorU32::restart_idle_motion()
{
    FieldCharacterActor* actor = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    actor->saved_motion.key = -1;

    if (actor->idle_commands != 0)
    {
        actor->idle_commands->release_nodes();
    }

    actor->play_idle_motion();
    return 1;
}

/**
 * @brief Queue the selected actor's idle animation.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_idle_animation_command()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldQueueIdleAnimationCommand* command = new FieldQueueIdleAnimationCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitThenReactCommand reaction command on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_then_react()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitThenReactCommand* command = new FieldWaitThenReactCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a volume and voice change of the sound with an id on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_change_sound()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 id = *current++;
    u32 volume = *current++;
    u32 command5 = *current++;
    u32 argument = *current++;
    FieldChangeSoundCommand* command = new FieldChangeSoundCommand(id, volume, command5, argument);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue stopping the sound with an id on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_stop_sound()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 id = *current++;
    u32 mode = *current++;
    FieldStopSoundCommand* command = new FieldStopSoundCommand(id, mode);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a sound with five operand words and an optional name on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_play_sound(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 id = *current++;
    u32 sound = *current++;
    u32 volume = *current++;
    u32 low = *current++;
    u32 value = *current++;
    const char* name = 0;

    if (count > 5)
    {
        name = (const char*)current;
    }

    FieldPlaySoundCommand* command = new FieldPlaySoundCommand(id, sound, volume, low, value, name);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an eye blend mode and rate change on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_eye_blend_mode(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float rate = *(float*)current++;
    s32 mode = *current++;
    float target = count > 2 ? *(float*)current : 0.0f;
    FieldSetEyeBlendModeCommand* command = new FieldSetEyeBlendModeCommand(rate, mode, target);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set the selected character's step sound, or clear it and set its ground kind and sound bank.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::set_step_sound(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (actor == 0 || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        return 1;
    }

    s32 ground_kind = *current++;
    s32 sound_bank = *current++;
    s32 sound = -1;

    if (count > 2)
    {
        sound = *current;
    }

    if (sound != -1)
    {
        actor->step_sound = sound;
    }
    else
    {
        actor->step_sound = -1;

        if (ground_kind >= 0)
        {
            actor->step_ground_kind = ground_kind;
        }

        if (sound_bank >= 0)
        {
            actor->step_sound_bank = sound_bank;
        }
    }

    return 1;
}

/**
 * @brief Set the selected character's step sound kind.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_step_sound_kind(FieldScriptCursorS32* cursor)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    actor->step_sound_kind = *cursor->current;
    return 1;
}

/**
 * @brief Queue two scalars for one of the selected actor's face morphs.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_face_morph()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 slot = *current++;
    float goal_weight = *(float*)current++;
    float frames = *current;
    FieldSetFaceMorphCommand* command = new FieldSetFaceMorphCommand(slot, goal_weight, frames);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set or clear the mask in the selected actor's tint flags, as the second operand's bit 0 says.
 * @param cursor Script operands.
 * @return Always one.
 */
s32 set_tint_flags(FieldScriptCursorU32* cursor)
{
    FieldActor* actor = (FieldActor*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (actor == 0)
    {
        return 1;
    }

    u32* operand = cursor->current++;
    u32 mask = *operand;

    if (*cursor->current & 1)
    {
        actor->tint_flags |= mask;
    }
    else
    {
        actor->tint_flags &= ~mask;
    }

    return 1;
}

/**
 * @brief Queue a follow of the object with a key, at an offset, on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_follow_object()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;
    FieldVec4A offset;
    offset.x = *(float*)current++;
    offset.y = *(float*)current++;
    offset.z = *(float*)current;
    FieldFollowObjectCommand* command = new FieldFollowObjectCommand(key, offset);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an intensity fade on the selected light actor, defaulting the target to its initial intensity.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_fade_light_intensity(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float duration = *current++;
    float target;

    if (count > 1)
    {
        target = *(float*)current++;
    }
    else
    {
        target = owner->initial_intensity;
    }

    FieldFadeLightIntensityCommand* command = new FieldFadeLightIntensityCommand(target, duration);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Store the selected object's position and object id in the script's vector result.
 * @param cursor Script state receiving the vector.
 * @return Always one.
 */
s32 store_selected_position(FieldScriptVec* cursor)
{
    FieldSourceVec* object = (FieldSourceVec*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    cursor->x = object->x;
    cursor->y = object->y;
    cursor->z = object->z;
    cursor->flags = object->object_id;
    return 1;
}

/**
 * @brief Store the flag and the push, normalising the direction with a fourth component of one.
 * @param flag Flag.
 * @param amount Push amount.
 * @param direction Push direction.
 */
inline FieldHoldBodyCommand::FieldHoldBodyCommand(bool flag, float amount, const FieldVec4A& direction)
{
    code = 0x100A6;
    this->hold = flag;
    this->amount = amount;
    this->direction = direction;
    this->direction.w = 1.0f;
    func_004CF640(&this->direction.x);
}

/**
 * @brief Queue holding the selected rigid body asleep, or letting it go with an optional push.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_hold_body(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    bool flag = *current++ != 0;
    float amount = 0.0f;
    FieldVec4A direction(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 1)
    {
        float* operands = (float*)current;
        amount = operands[0];
        direction.x = operands[1];
        direction.y = operands[2];
        direction.z = operands[3];
    }

    FieldHoldBodyCommand* command = new FieldHoldBodyCommand(flag, amount, direction);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue breaking the selected named actor, or resetting its pose, as the operand flags say.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_break_named_actor()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldBreakNamedActorCommand* command = new FieldBreakNamedActorCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a motion set change on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_select_motion_set()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSelectMotionSetCommand* command = new FieldSelectMotionSetCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue look-at settings on the selected actor; a zero reach becomes effectively endless.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_look_at(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 packed = *current++;
    float reach = 500.0f;
    float turn_rate = 1.0f;
    float gesture_rate = turn_rate;

    if (count > 1)
    {
        reach = *current++;

        if (reach == 0.0f)
        {
            reach = 9999999.0f;
        }

        if (count > 2)
        {
            turn_rate = *(float*)current++;

            if (count > 3)
            {
                gesture_rate = *(float*)current;
            }
        }
    }

    FieldLookAtCommand* command = new FieldLookAtCommand(packed, reach, turn_rate, gesture_rate);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's colour fade.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_color_fade()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitColorFadeCommand* command = new FieldWaitColorFadeCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read three packed colour bytes as a vector of fractions of 256.
 * @param cursor Cursor whose next word supplies the bytes.
 * @param vector Receives the three components.
 */
static inline void read_packed_color(FieldScriptCursorU32* cursor, FieldVec4A& vector)
{
    u32 packed = *cursor->current++;
    vector.x = (packed & 0xFF) / 256.0f;
    vector.y = ((packed >> 8) & 0xFF) / 256.0f;
    vector.z = ((packed >> 16) & 0xFF) / 256.0f;
}

// TODO: The game calls FieldVec4B's and the command base's inline helpers here instead of inlining them, which only
// an inline depth of one reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Queue a colour fade on the selected actor.
 * @param count Number of operand words; fewer than three starts from the object's colour.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_color_fade(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldVec4A from;
    FieldVec4A to;

    if (count > 2)
    {
        read_packed_color(this, from);
    }
    else
    {
        from = owner->initial_color;
    }

    read_packed_color(this, to);
    float duration = *current;
    FieldColorFadeCommand* command = new FieldColorFadeCommand(from, to, duration);
    owner->commands.append_node(command, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue closing the first door the selected actor drives near it, with an optional close sound.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_close_nearby_door(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 close_sound = 0;

    if (count)
    {
        close_sound = *current;
    }

    FieldCloseNearbyDoorCommand* command = new FieldCloseNearbyDoorCommand(close_sound);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait while the selected actor is still going through a door.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_door()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitDoorCommand* command = new FieldWaitDoorCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue having the selected actor drive the nearest free door.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_drive_nearest_door(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldDriveNearestDoorCommand* command = new FieldDriveNearestDoorCommand(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a touch script change on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_touch_script()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetTouchScriptCommand* command = new FieldSetTouchScriptCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a talk script change on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_talk_script()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetTalkScriptCommand* command = new FieldSetTalkScriptCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor to land.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_landing()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitLandingCommand* command = new FieldWaitLandingCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a jump with a heading in degrees, a fall speed and a forward speed on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_jump()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float angle = *current++ * 6.2831855f / 360.0f;
    float first = *(float*)current++;
    float second = *(float*)current;
    FieldJumpCommand* command = new FieldJumpCommand(angle, first, second);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a restart of the selected actor's idle command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_restart_idle_commands()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldRestartIdleCommandsCommand* command = new FieldRestartIdleCommandsCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a delay on the selected actor's idle command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_idle_delay()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetTimerCommand* command = new FieldSetTimerCommand(*current);
    owner->idle_commands->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's idle command list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_idle_commands()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldWaitIdleCommandsCommand* command = new FieldWaitIdleCommandsCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue starting the selected actor's queued idle commands with the optional options word.
 * @param cursor Operands and object selection.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 queue_start_idle_commands(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    u32 value = 0;

    if (count)
    {
        value = *cursor->current;
    }

    FieldStartIdleCommandsCommand* command = new FieldStartIdleCommandsCommand(value);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
 *        animation command to it.
 * @param count Number of operand words.
 * @return Zero while the actor is busy or has no animation list, otherwise one.
 */
s32 FieldScriptCursorU32::queue_start_animation(u32 count)
{
    FieldCharacterActor* owner = (FieldCharacterActor*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (!owner->is_active() && !owner->is_streamed)
    {
        delay = 1.0f;
        return 0;
    }

    if (!owner->idle_commands)
    {
        delay = 1.0f;
        return 0;
    }

    owner->idle_commands->release_nodes();
    count /= 5;

    for (u32 i = 0; i < count; i++)
    {
        s32 mode = *current++;
        u32 key = *current++;
        float speed = *(float*)current++;
        float start = *(float*)current++;
        float blend = *(float*)current++;
        FieldStartAnimationCommand* animation = new FieldStartAnimationCommand(key, mode, speed, start, blend, 0.0f, 0);
        FieldHandToUpdateListCommand* command = new FieldHandToUpdateListCommand(animation);

        if (!command)
        {
            return 1;
        }

        owner->commands.append_node(command, -1);
    }

    return 1;
}

/**
 * @brief Queue setting or clearing actor features with a mask, a flag and an optional scalar on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_actor_features(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 features = *current++;
    bool enable = *current++ != 0;
    float scalar = 0.0f;

    if (count > 2)
    {
        scalar = *(float*)current++;
    }

    FieldSetActorFeaturesCommand* command = new FieldSetActorFeaturesCommand(features, scalar, enable);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an enemy behavior with optional scalars and point list on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_enemy_behavior(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 behavior = *current++;
    float sight_range = 0.0f;
    float chase_speed = sight_range;
    float chase_interval = sight_range;
    u32 point_count = 0;
    u32* points = 0;

    if (count > 1)
    {
        sight_range = *current++;
        chase_speed = *(float*)current++;
        chase_interval = *current++;

        if (count > 4)
        {
            points = current;
            point_count = (count - 4) / 3;
        }
    }

    FieldSetEnemyBehaviorCommand* command = new FieldSetEnemyBehaviorCommand(behavior, sight_range, chase_speed, chase_interval, point_count, points);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a scale change over a duration on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_scale()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    float* operands = (float*)current;
    float duration = ((u32*)operands)[3];
    FieldScaleCommand* command = new FieldScaleCommand(operands[0], operands[1], operands[2], duration);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a turn toward the object with a key, with a duration and an optional offset, on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_face_object(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 key = *current++;
    float duration = *current++ / 60.0f;
    FieldVec4A offset(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 2)
    {
        offset.x = *(float*)current++;
        offset.y = *(float*)current++;
        offset.z = *(float*)current;
    }

    FieldFaceObjectCommand* command = new FieldFaceObjectCommand(key, duration, offset);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
 * @param count Number of operand words; two selects the heading form.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_turn(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldTurnCommand* command;

    if (count == 2)
    {
        float heading = (3.1415927f * (2.0f * (float)*(s32*)current++)) / 360.0f;
        float duration = *current;
        command = new FieldTurnCommand(heading, duration);
    }
    else
    {
        FieldVec4A direction;
        direction.x = *(float*)current++;
        direction.y = *(float*)current++;
        direction.z = *(float*)current++;
        direction.w = 0.0f;
        float duration = *current++;

        if (count > 4)
        {
            direction.w = *(float*)current++;
        }

        command = new FieldTurnCommand(direction, duration);
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read a frame step through a pointer.
 * @param step Frame step to read.
 * @return The step.
 */
static inline float frame_seconds_at(const float* step)
{
    return *step;
}

/**
 * @brief Queue a move speed change on the selected actor; the operand is per hour and is converted to per frame.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_move_speed()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetMoveSpeedCommand* command = new FieldSetMoveSpeedCommand((*current * 100) / 3600.0f * frame_seconds_at(&g_frame_seconds));
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a move to a position with three integer components on the selected actor.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_position()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetPositionCommand* command = new FieldSetPositionCommand(((s32*)current)[0], ((s32*)current)[1], ((s32*)current)[2]);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldSelectEventCommand command with the operand offset on the selected object.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_select_event()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSelectEventCommand* command = new FieldSelectEventCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_movement_mode(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldMovementModeCommand* command;
    s32 mode = *current++;

    switch (mode)
    {
    case MOVE_MODE_NONE:
        command = new FieldMovementModeCommand(mode);
        break;
    case MOVE_MODE_WANDER:
    {
        float speed = *(float*)current++;
        float x = *(s32*)current++;
        float y = *(s32*)current++;
        float z = *(s32*)current++;
        float w = *current++;
        float drop = 0.0f;
        float ground_offset = -30.0f;

        if (count > 6)
        {
            drop = *current++;

            if (count > 7)
            {
                ground_offset = *(s32*)current;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, x, y, z, w, drop, ground_offset);
        break;
    }
    case MOVE_MODE_FOLLOW:
    {
        float speed = *(float*)current++;
        u32 target_id = *current++;
        float min_distance = *current++;
        FieldVec4A rotation(0.0f, 0.0f, 0.0f, 0.0f);
        float max_distance = 3.4028235e+38f;

        if (count > 4)
        {
            max_distance = *current++;

            if (count > 5)
            {
                rotation.x = *(float*)current++;
                rotation.y = *(float*)current++;
                rotation.z = *(float*)current++;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, target_id, min_distance, max_distance, rotation);
        break;
    }
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_wait_movement(u32 count)
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    u32 flags;

    if (count)
    {
        flags = *current;
    }
    else
    {
        flags = 1;
    }

    FieldWaitMovementCommand* command = new FieldWaitMovementCommand(flags);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue setting the repeat mode of the selected actor's motion track.
 * @return Always one.
 */
s32 FieldScriptCursorU32::queue_set_track_repeat_mode()
{
    FieldActorCommandState* owner = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(this)->find_owner();
    FieldSetTrackRepeatModeCommand* command = new FieldSetTrackRepeatModeCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue appending the operand track keys (ten words each) to the selected actor's motion track.
 * @param cursor Script cursor and actor-selection state.
 * @param word_count Number of record words to copy.
 * @return Always one.
 */
s32 queue_append_track_keys(FieldScriptCursorU32* cursor, s32 word_count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldAppendTrackKeysCommand* command = new FieldAppendTrackKeysCommand;
    u32* source = cursor->current;
    s32 byte_count = word_count * 4;
    command->records = resident_heap_allocate(g_field_context_ref->context->field_heap, byte_count);

    if (command->records != 0)
    {
        memcpy_guess(command->records, source, byte_count);
        command->record_count = word_count / 10;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a restart of the selected actor's motion track with an optional setting byte and scalar.
 * @param cursor Script cursor supplying the optional settings.
 * @param count Number of supplied operands.
 * @return Always one.
 */
s32 queue_start_track(FieldScriptCursorU32* cursor, u32 count)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    u8 setting = 0;
    float value = 0.0f;

    if (count)
    {
        setting = (u8)*cursor->current++;
    }

    if (count > 1)
    {
        value = *(float*)cursor->current++;
    }

    FieldStartTrackCommand* command = new FieldStartTrackCommand(setting, value);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the actor's commands and attached scalar track.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 reset_actor_command_queue(FieldScriptCursorU32* cursor)
{
    FieldActor* actor = (FieldActor*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    actor->clear_commands();

    if (actor->motion_track)
    {
        actor->motion_track->clear();
    }

    return 1;
}

/**
 * @brief Clear the actor command queue and mark its state flag when required.
 * @param actor Actor command state.
 */
void clear_actor_command_queue(FieldActorCommandState* actor)
{
    actor->commands.release_nodes();
    actor->commands.delay = 0;

    if (actor->move_mode == MOVE_MODE_TRACK)
    {
        actor->follows_track = 1;
    }
}

/** @brief Keep the resident script waiting until actor commands finish, then unlink and queue this object. */
void FieldWaitActorCommandsTask::update()
{
    if (field_actor_commands_pending())
    {
        ((FieldScriptCursorU32*)g_field_context_ref->context->script)->delay = 1.0f;
    }
    else
    {
        lib_object_detach_owner(this);
        release();
    }
}

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param cursor Script cursor supplying the callback scalar and receiving the wait value.
 * @return Always one.
 */
s32 wait_for_actor_commands(FieldScriptCursorU32* cursor)
{
    FieldWaitActorCommandsTask* command = new FieldWaitActorCommandsTask;
    command->unk1c = (float)*cursor->current;

    if (field_actor_commands_pending())
    {
        ((FieldScript*)cursor)->append_node(command, -1);
        cursor->delay = 1.0f;
    }
    else
    {
        command->release();
    }

    return 1;
}

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param cursor Script cursor selecting the actor.
 * @return Zero while waiting, otherwise one.
 */
s32 wait_for_actor(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();

    if (!actor)
    {
        return 1;
    }

    if (actor->is_resident() && actor->commands.is_finished())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Detach the selected object from the object manager and release it.
 * @param cursor Script cursor selecting the object.
 * @return Always one.
 */
s32 remove_selected_object(void* cursor)
{
    void* object = static_cast<FieldScriptContext*>(cursor)->find_owner();
    field_detach_and_release(g_field_context_ref->context->object_manager, object);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's alpha fade.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 queue_wait_alpha_fade(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldWaitAlphaFadeCommand* command = new FieldWaitAlphaFadeCommand;
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an alpha fade for the selected actor.
 * @param cursor Script cursor selecting the actor and supplying the command words.
 * @return Always one.
 */
s32 queue_alpha_fade(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    float alpha = *(float*)cursor->current++;
    u32 blend_arg = *cursor->current++;
    float duration = *cursor->current;
    FieldAlphaFadeCommand* command = new FieldAlphaFadeCommand(alpha, blend_arg, duration);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue removal of the selected actor and keep it unloaded meanwhile.
 * @param cursor Script cursor selecting the actor.
 * @return Always one.
 */
s32 queue_remove_actor(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldRemoveActorCommand* command = new FieldRemoveActorCommand;
    actor->commands.append_node(command, -1);
    actor->keep_unloaded = 1;
    return 1;
}

/**
 * @brief Queue a delay on the selected actor's command list.
 * @param cursor Script cursor selecting the actor and supplying the timer word.
 * @return Always one.
 */
s32 queue_delay(FieldScriptCursorU32* cursor)
{
    FieldActorCommandState* actor = (FieldActorCommandState*)reinterpret_cast<FieldScriptContext*>(cursor)->find_owner();
    FieldSetTimerCommand* command = new FieldSetTimerCommand((float)*cursor->current);
    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Create an actor at the script coordinates or a matching resident position.
 * @param cursor Script cursor supplying the actor key and coordinates.
 * @return Always one.
 */
s32 create_actor_at(FieldScriptCursorU32* cursor)
{
    s32 count;
    FieldTrackActor* actor = new FieldTrackActor;

    if (!actor)
    {
        return 1;
    }

    actor->object_id = *cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current;
    FieldRuntimePositions* section = (FieldRuntimePositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (section->mode == 1)
    {
        count = section->count;

        for (s32 index = 0; index < count; ++index)
        {
            const FieldRuntimePosition16& entry = section->positions[index];

            if (entry.key == actor->object_id)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

/**
 * @brief Create a named actor once the resident timer allows the operation.
 * @param cursor Script cursor supplying the key and name.
 * @return One when the actor was queued, zero while waiting.
 */
s32 create_named_actor_when_timer_allows(FieldScriptCursorU32* cursor)
{
    FieldResidentTimer90* state = (FieldResidentTimer90*)g_field_context_ref->context->loader->current_object;

    if (state && state->unk90 <= 0.0f)
    {
        u32 key = *cursor->current++;
        char name[17];
        strncpy_guess(name, (const char*)cursor->current, 16);
        name[16] = 0;
        FieldLightActor* actor = new FieldLightActor;
        actor->object_id = key;
        actor->bind_named_node(name);
        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
        return 1;
    }

    cursor->delay = 1.0f;
    return 0;
}

/**
 * @brief Create a named actor once the resident focus is ready.
 * @param cursor Script cursor supplying the key, scalar settings, mask and name.
 * @return Zero while waiting for the focus, otherwise one.
 */
s32 create_actor_when_focused(FieldScriptCursorU32* cursor)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (!focus || !focus->is_active())
    {
        cursor->delay = 1.0f;
        return 0;
    }

    u32 key = *cursor->current++;
    float first = *(float*)cursor->current++;
    float duration = (float)(s32)*cursor->current++;
    u32 mask = *cursor->current++;
    const char* name = (const char*)cursor->current;
    FieldNamedActor* actor = new FieldNamedActor;
    actor->object_id = key;

    if (actor->bind_scene_entry(name, first, mask, duration))
    {
        if (!create_singleton_effects())
        {
            cursor->delay = 1.0f;
            return 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    }
    else
    {
        actor->release();
    }

    return 1;
}

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param cursor Script cursor supplying the actor key, name and optional flags.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
s32 create_actor_when_timer_allows(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (focus && focus->activation_delay <= 0.0f)
    {
        u32 key = *cursor->current++;
        char name[17];
        u32 flags = 0;
        strncpy_guess(name, (const char*)cursor->current, 16);
        name[16] = 0;

        if (count > 5)
        {
            cursor->current += 4;
            flags = *cursor->current;
        }

        FieldProxyActor* actor = new FieldProxyActor;
        actor->bind_named_node(name);
        actor->object_id = key;

        if (flags & 0x1)
        {
            actor->shown_on_map = 1;
        }

        ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
        return 1;
    }

    cursor->delay = 1.0f;
    return 0;
}

/**
 * @brief Initialize an actor from script operands and queue it after loading its resources.
 * @param cursor Script cursor supplying actor keys, coordinates, heading and flags.
 * @param actor Actor to initialize.
 * @param count Number of supplied operands.
 * @param previous Previously selected actor; unused.
 * @return One when queued, zero when actor resource loading fails.
 */
s32 init_actor_from_script(FieldScriptCursorU32* cursor, FieldCharacterActor* actor, u32 count, FieldObject* previous)
{
    actor->object_id = *cursor->current++;
    s32 key = *cursor->current++;
    actor->resource_key = key;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    float heading = (3.1415927f * (2.0f * (float)*cursor->current++)) / 360.0f;
    s32 selected = count > 6 ? *cursor->current++ : key;
    actor->motion_set = selected;
    actor->shared_motion_set = selected;
    u32 flags = count > 7 ? *cursor->current++ : 0;

    if (flags & 0x1)
    {
        actor->is_streamed = 1;
    }
    else
    {
        load_character_resources(g_field_context_ref->context->archives, key, key, 1);

        if (flags & 0x20)
        {
            D_001B6510 = 1;
        }

        if (!actor->load_resource(key))
        {
            D_001B6510 = 0;
            return 0;
        }

        D_001B6510 = 0;
        actor->play_idle_motion();
    }

    if (flags & 0x4)
    {
        actor->actor_flags |= 0x4;
    }

    if (flags & 0x8)
    {
        actor->actor_flags |= 0x80000;
    }

    if (flags & 0x10)
    {
        actor->transform_locked = 1;
    }

    FieldRuntimePositions* section = (FieldRuntimePositions*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (section->mode == 1)
    {
        s32 size = section->count;

        for (s32 index = 0; index < size; ++index)
        {
            const FieldRuntimePosition16& entry = section->positions[index];

            if (entry.key == actor->object_id)
            {
                position = entry.vector();
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    update_heading(actor, heading, 0.0f);
    ((LibUpdateList*)g_field_context_ref->context->object_manager)->append_node(actor, -1);
    return 1;
}

// TODO: The game calls the constructor's inline helpers here instead of inlining them, which only an inline depth of
// one reproduces.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
 * @param count Number of operands supplied; a ninth operand selects the event flag.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 FieldScriptCursorU32::create_enemy_actor(u32 count)
{
    s32 flag = -1;

    if (count > 8)
    {
        flag = current[8];
    }

    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (values && flag != -1)
    {
        s32 result = (values->flags_5000[flag / 8] & (1 << (flag % 8))) != 0;

        if (result != 0)
        {
            return 1;
        }
    }

    FieldObject* previous =
        (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        delay = 1.0f;
        return 0;
    }

    FieldEnemyActor* actor = new FieldEnemyActor;

    if (!init_actor_from_script(this, actor, count, previous))
    {
        actor->release();
    }

    actor->actor_flags |= ACTOR_FLAG_SNAP_TO_GROUND;
    actor->battle_flag = flag;
    actor->spawn_position.set(actor->position);
    return 1;
}
#pragma pop

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param cursor Script cursor supplying the actor setup operands.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 create_actor_after_previous(FieldScriptCursorU32* cursor, u32 count)
{
    FieldObject* previous =
        (FieldObject*)static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_loaded_object_by_resource(cursor->current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        cursor->delay = 1.0f;
        return 0;
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (!init_actor_from_script(cursor, actor, count, previous))
    {
        actor->release();
    }

    return 1;
}

/** @brief Destroy the light and its look-at base. */
inline LibLight::~LibLight()
{
}

/** @brief Destroy the light. */
FieldScriptLight::~FieldScriptLight()
{
}

void copy_look_at_transform_state(FieldWordAt210* destination, const FieldWordAt210* source)
{
    destination->value = source->value;
    func_4D9F40(destination, source);
}

void* transform_offset_translation(void* object)
{
    return (u8*)object + 0x1D0;
}

void* transform_offset_rotation(void* object)
{
    return (u8*)object + 0x1E0;
}

void* transform_offset_scale(void* object)
{
    return (char*)object + 0x1F0;
}

/** @brief Add this object to the resident queue. */
void FieldScriptAttachment::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Start the request for the current record when its buffer address is nonzero. */
void FieldSceneResourceLoader::start_current_read()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, unk28, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

/** @brief Release the retained record array and destroy the common loader. */
FieldSceneResourceLoader::~FieldSceneResourceLoader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

/**
 * @brief Cancel pending reads or detach the loader, according to its state.
 * @return One after detaching, otherwise zero.
 */
s32 FieldSceneResourceLoader::request_removal()
{
    switch (request_state)
    {
    case 1:
    {
        FieldRecord20* record = (FieldRecord20*)requests;

        for (s32 i = 0; i < request_count; ++i, ++record)
        {
            if (!record->flag8)
            {
                u32 byte_count = record->unk0;
                u32 buffer_address = field_record_buffer_address(record);
                resident_cancel_resource_requests(g_resource_queue, record->indexC, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }

    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 */
void FieldLateNodes::field_release_scene_resource_requests()
{
    for (int i = 0; i < count; i++)
    {
        FieldLateNode20* node = &nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 */
void FieldLateFlag30::field_mark_scene_resource_ready()
{
    if (!unk30_1)
    {
        FlushCache(0);
        unk30_1 = 1;
    }
}

/**
 * @brief Finish or cancel pending records.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
s32 FieldSceneResourceLoader::poll_request_release()
{
    s32 result = 0;
    FieldSceneResourceRequest* records = requests;

    switch (request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 10;
        break;
    }

    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldSceneResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
        if (!cancel_request && requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &requests[current_request];
            void* buffer = field_allocate_scene_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldSceneResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

/** @brief Advance the current request and skip marked records after it finishes. */
void FieldSceneResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero to use the Lib allocation path, zero to use the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::field_allocate_scene_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
