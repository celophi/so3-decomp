#include "include_asm.h"
#include "overlays/1070-00/text_001F2BB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_windows.h"
#include "types.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/item_panel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"

void func_43ACC0(void* object);

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** FieldTreasureChest::state values while the chest opens. */
enum FieldChestState
{
    CHEST_STATE_START = 0,
    CHEST_STATE_LIFT_LID = 1,
    CHEST_STATE_MESSAGE = 2,
    CHEST_STATE_PLAYER_MOTION = 3,
    CHEST_STATE_WAIT_PLAYER = 4,
    CHEST_STATE_PLAYER_DONE = 5,
    CHEST_STATE_RELEASE_DELAY = 6,
    CHEST_STATE_FINISHED = 7,
    CHEST_STATE_CHECK_REWARD = 8,
    CHEST_STATE_CLOSE_LID = 9
};

/** Partial target whose state byte is set before deletion. */
struct FieldDeleteTarget5F4
{
    u8 unk00[0x5F4];
    u8 state;
};

/** Partial owner containing the target pointer at offset four. */
struct FieldDeleteOwner04
{
    u32 unk00;
    FieldDeleteTarget5F4* target;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00200FE0);

void func_002010C0(void* object)
{
}

/** @brief Cut the text short the first time the field asks for it, then run the window's states. */
void FieldNotifyingMessageWindow::update_state()
{
    if (g_field_context_ref->context->transition_active)
    {
        if (!cut)
        {
            cut = true;

            if (visible && state >= 3)
            {
                text.enabled = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::update_state();
}

void func_00201180(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

/** @brief Destroy the window, then tell the receiver it closed. */
void FieldNotifyingMessageWindow::on_closed()
{
    destroy();

    if (receiver)
    {
        receiver->on_notify((void*)2);
    }
}

/** @brief Rise into place, cut the text short the first time the field asks for it, then run the window's states. */
void FieldRisingMessageWindow::update_state()
{
    if (!(rise <= 0.0f))
    {
        y -= rise;
        rise -= 1.5f;

        if (rise < 0.0f)
        {
            rise = 0.0f;
        }

        LibVector4 position;
        copy_vector(&position, &translation);
        set_position(position.x, y);
    }

    if (g_field_context_ref->context->transition_active)
    {
        cut_requested = true;

        if (!cut)
        {
            cut = true;

            if (visible && state >= 3)
            {
                text.enabled = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::update_state();
}

void func_00201320(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

/**
 * @brief Test the field's message hold flag.
 * @param object Field context object holding the flag.
 * @return True when a window holds it.
 */
static inline bool message_hold_taken(const FieldDisplayScript* object)
{
    return object->event_active;
}

/**
 * @brief Set the window up below its resting place, play its opening sound and load its text.
 * @param receiver Receiver told when the window closes.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param play_sound Nonzero to play an opening sound.
 * @param sound_type Opening sound: 0 and 1 are plain chimes, 2 and 0x7F are kept until the window closes.
 * @param hold Nonzero to take the field's message hold flag while the window is open.
 */
void FieldRisingMessageWindow::init(FieldCallback* receiver, u32 source, s32 key, u32 play_sound, s8 sound_type, u32 hold)
{
    holds_event = hold;

    if (holds_event)
    {
        FieldDisplayScript* object = g_field_context_ref->context->script;

        if (!message_hold_taken(object))
        {
            object->event_active = 1;
        }
        else
        {
            holds_event = 0;
        }
    }

    if (play_sound)
    {
        this->sound_type = sound_type;

        switch (sound_type)
        {
        case 0:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        case 1:
            resident_sound_play(g_sound, 7, 0, 0, 0x7F, 0x40, 0);
            break;
        case 2:
            sound = resident_sound_play(g_sound, 0x232, 0, 0, 0x7F, 0x40, 0);
            pauses_music = 1;
            break;
        case 0x7F:
            sound = resident_sound_play(g_sound, 0x22F, 0, 0, 0x7F, 0x40, 0);
            pauses_music = 1;
            break;
        default:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        }
    }

    this->receiver = receiver;

    if (pauses_music)
    {
        FieldSoundList* music = g_field_context_ref->context->sounds;

        if (music->music >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->pending_music = music->music;
        switch_music_track(g_field_context_ref->context->sounds, -1, 0, 0);
    }

    y = 296.0f;
    rise = 16.0f;
    text.base_char_delay = text.char_delay = 0.001f;
    text.pad_index = 0;
    setup(source, key, 0, 48.0f, 296.0f, 544.0f, 60.0f, false);
}

/** @brief Destroy the window, tell the receiver how it closed and stop its sounds. */
void FieldRisingMessageWindow::on_closed()
{
    if (holds_event)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    destroy();

    if (receiver)
    {
        receiver->on_notify((void*)cut_requested);
    }

    if (sound >= 0)
    {
        resident_sound_stop(g_sound, sound, 0);
    }

    if (pauses_music)
    {
        FieldSoundList* music = g_field_context_ref->context->sounds;

        if (music->pending_music >= 0)
        {
            music->music_stopped = 0;
            music->fade_queued = 1;
            music->music_start_value = 60;
        }
        else
        {
            switch_music_track(music, -1, 60, 0);
        }
    }
}

/**
 * @brief Move the chest on: check the reward after its message, finish when the message was cut short, or close the
 *        lid after the notice.
 * @param arg 0 for a message that closed normally, 1 for one cut short, 2 for the notice window.
 */
void FieldChestMessageCallback::on_notify(void* arg)
{
    switch ((s32)arg)
    {
    case 0:
        owner->state = CHEST_STATE_CHECK_REWARD;
        break;
    case 1:
        owner->state = CHEST_STATE_FINISHED;
        break;
    case 2:
        owner->state = CHEST_STATE_CLOSE_LID;
        break;
    }
}

void func_00201760(void* object)
{
    FieldDeleteTarget5F4* target = ((FieldDeleteOwner04*)object)->target;
    target->state = 5;
    operator delete(object);
}

/**
 * @brief Take an optional position, then reset the saved position and the two motion vectors.
 * @param value New position, or null to keep the current one.
 */
void FieldTreasureChest::set_position(const FieldVec4A* value)
{
    if (value)
    {
        position = *value;
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Run the grandparent handler, then save the position and direction once.
 * @param arg0 Passed to the base handler.
 * @param arg1 Passed to the base handler.
 * @param arg2 Passed to the base handler.
 * @param value Passed to the base handler.
 */
void FieldTreasureChest::bind_source(void* arg0, void* arg1, void* arg2, float value)
{
    FieldRigidBody::bind_source(arg0, arg1, arg2, value);

    if (!initial_pose_saved)
    {
        initial_pose_saved = 1;
        initial_position = position;
        initial_rotation = rotation;
    }
}

/**
 * @brief Measure the length of a vector's first three components.
 * @param vector Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Unless in water, start a grid effect for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldTreasureChest::on_impact(const FieldVec4A* position, const FieldVec4A* vector)
{
    if (!in_water)
    {
        float strength = vector_length(vector);
        play_hit_sound(position, strength);

        if (g_smoke_effect)
        {
            s32 count = (s32)(strength / 200000.0f);

            if (count == 0 && !(strength <= 75000.0f))
            {
                count = 1;
            }

            if (count > 0)
            {
                FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
                direction.w = 1.0f;
                lib_normalize4(&direction.x);

                FieldVec4B offset = *reinterpret_cast<const FieldVec4B*>(position) - world_centre;
                offset.w = 1.0f;
                lib_normalize4(&offset.x);

                direction += offset;
                direction.y = 0.0f;

                offset.set(*reinterpret_cast<const FieldVec4B*>(position));
                offset.y -= 12.0f;

                if (count > 6)
                {
                    count = 6;
                }

                static_cast<FieldParticleEffect*>(g_smoke_effect)->launch_cells(&offset, &direction, count);
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00201A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00201A90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00201B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002027C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002028B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00202980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_00202B70);

void func_001FCE00(void);

void func_121E80(void* owner, void* object);

void func_002C84A0(void* object);

/** Partial receiver with three independently observed scalar float fields. */
typedef struct FieldFloatPredicate180
{
    u8 unk00[0x180];
    float unk180;
    float unk184;
    float unk188;
} FieldFloatPredicate180;

/** Bits of FieldTreasureChest::unk5ac; the top byte is the message's sound type. */
enum
{
    CHEST_FLAG_NO_MESSAGE = 0x2,
    CHEST_FLAG_RUN_SCRIPT = 0x8,
    CHEST_FLAG_OPENED = 0x10,
    CHEST_FLAG_FOL = 0x20
};

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
#pragma auto_inline on
/**
 * @brief Test whether the chest has been opened.
 * @return True when the chest is flagged as opened or its opened event flag is set.
 */
bool FieldTreasureChest::is_opened()
{
    if (chest_flags & CHEST_FLAG_OPENED)
    {
        return true;
    }

    FieldRuntimeValues* section =
        (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    s32 index = opened_flag;
    s32 result;

    if (index >= 0x800)
    {
        result = 0;
    }
    else
    {
        result = (section->event_flags[index / 8] & (1 << (index % 8))) != 0;
    }

    return result != 0;
}
#pragma pop

/**
 * @brief Run the grandparent handler, then reload the actor resource.
 * @return Zero when the grandparent handler fails, otherwise one.
 */
s32 FieldTreasureChest::reload()
{
    if (!FieldRigidBody::reload())
    {
        return 0;
    }

    load_resource(resource_key);
    return 1;
}

/**
 * @brief Run the base handler, then drop the lid and forget that it was shown open.
 * @param value Release mode; the release ring passes zero.
 */
void FieldTreasureChest::unload(s32 value)
{
    FieldNamedActor::unload(value);
    lid = 0;
    lid_shown_open = 0;
}

/** @brief Restore the base visibility, bind the shape channel's source again and keep the shape root's draw bytes. */
void FieldTreasureChest::restore_visibility()
{
    FieldShapedObject::restore_visibility();
    u8* group = *reinterpret_cast<u8**>(shape_channel);
    bind_source(transform, group + 0x30, group, 0.9f);
    saved_shape_mask_0 = shape_root->shape_masks[0];
    saved_shape_mask_1 = shape_root->shape_masks[1];
}

/**
 * @brief Scale every component of a vector.
 * @param v Vector to scale.
 * @param s Scale factor.
 * @return The scaled copy.
 */
static inline FieldVec4B scale_vector(const FieldVec4B& v, float s)
{
    FieldVec4B result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    result.w = v.w * s;
    return result;
}

#define CHEST_LID_OPEN_ANGLE 1.6493361f

/** @brief Once the chest has been opened, show its lid open. */
void FieldTreasureChest::show_lid_open()
{
    if (is_opened() && !lid_shown_open)
    {
        FieldVec4B turn;
        FieldVec4B orientation;
        LibVector4 axis;

        axis.x = -1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        axis.w = CHEST_LID_OPEN_ANGLE;
        lib_quaternion_from_axis_angle(&turn, &axis);
        turn = scale_vector(multiply_rotations(turn, lid_closed_orientation), 0.5f);

        lib_quaternion_slerp_async(&orientation, &lid_closed_orientation, &turn, 1.0f);
        lid->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        lid_shown_open = 1;
    }
}

extern const char g_chest_lid_name[];

/**
 * @brief Run the base handler, then rebind the scene and find the lid.
 * @param other Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldTreasureChest::copy_from(void* other)
{
    if (!FieldShapedObject::copy_from(other))
    {
        return 0;
    }

    if (shape_channel)
    {
        bind_shape_transforms(shape_channel, scene);
    }

    lid = static_cast<LibOrientedTransform*>(lib_find_named_entry(scene, g_chest_lid_name));

    if (!lid)
    {
        return 0;
    }

    lid_closed_orientation = reinterpret_cast<const FieldVec4B&>(lid->orientation);
    show_lid_open();
    return 1;
}

/**
 * @brief Run the base handler, then find the lid and take its closed orientation.
 * @param key Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldTreasureChest::load_resource(s32 key)
{
    if (!FieldActor::load_resource(key))
    {
        return 0;
    }

    lid = static_cast<LibOrientedTransform*>(lib_find_named_entry(scene, g_chest_lid_name));

    if (!lid)
    {
        return 0;
    }

    lid_closed_orientation = reinterpret_cast<const FieldVec4B&>(lid->orientation);
    show_lid_open();
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002034D0);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
/** @brief Release the update-list helper and the held pair, then destroy the actor. */
inline FieldNamedActor::~FieldNamedActor()
{
    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
        lighting_task->release();
        lighting_task = 0;
    }

    if (shape_root != 0)
    {
        restore_shape_masks(this, shape_root, saved_shape_mask_0, saved_shape_mask_1);
    }
}

/** @brief Destroy the named actor. */
FieldTreasureChest::~FieldTreasureChest()
{
}
#pragma pop

void func_00203690(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Test whether a chest has a model and shape root and is not hidden.
 * @param actor Actor to test.
 * @return True when it does.
 */
static inline bool actor_has_model(const FieldTreasureChest* actor)
{
    if (!actor->transform || !actor->shape_root || actor->is_hidden)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether the actor can be used.
 * @return True when the base test passes, the chest has a model and shape root, and the lid exists.
 */
bool FieldTreasureChest::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    if (!actor_has_model(this))
    {
        return false;
    }

    return lid != 0;
}

void func_00203750(void)
{
    func_001FCE00();
}

/** @brief Run the base handler, then clear the break, blink and fade state. */
void FieldNamedActor::stop_motion()
{
    FieldRigidBody::stop_motion();
    breaking = 0;
    broken = 0;
    fading = 0;
    blinking = 0;
    lifetime_running = 0;
    break_stage = NAMED_ACTOR_INTACT;
    blink_time = 0;
}

/** @brief Run the base handler unless the actor is breaking or broken. */
void FieldNamedActor::resolve_collisions()
{
    u8 flags = breaking | broken;

    if (flags == 0)
    {
        FieldRigidBody::resolve_collisions();
    }
}

/**
 * @brief Run the shared update when either receiver flag is set.
 * @param object Receiver with the two flags at offset 0x590.
 */
void func_00203850(FieldBytePairOwner* object)
{
    u8 flags = object->unk590_0 | object->unk590_1;

    if (flags == 0) {
        func_002C84A0(object);
    }
}

/**
 * @brief Set or clear the asleep flag, running the wake script when the actor wakes.
 * @param value New flag value.
 */
void FieldNamedActor::set_asleep(u8 value)
{
    if (asleep && !value)
    {
        run_wake_script();
    }

    asleep = value;
}

s32 func_00203900(void* object)
{
    return 0;
}

s32 func_00203910(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6, s32* output)
{
    *output = 0;
    return 0;
}

/**
 * @brief Clear bit six of the receiver's flag word at offset 0x204.
 * @param object Receiver whose flag is cleared.
 */
void func_00203920(FieldWordFlags204* object)
{
    object->unk204 &= ~0x40;
}

void func_00203940(void* object)
{
}

bool func_00203950(const void* object)
{
    const FieldFloatPredicate180* state = (const FieldFloatPredicate180*)object;
    return state->unk180 != 0.0f || state->unk184 != 0.0f || state->unk188 != 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002039C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002039D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002039E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_actor", func_002039F0);
