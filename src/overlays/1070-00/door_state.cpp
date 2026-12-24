#include "include_asm.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/**
 * @brief Point at one row of a transform's matrix.
 * @param transform Transform to read.
 * @param row Row index.
 * @return The row's four components.
 */
static inline const float* matrix_row(LibTransform* transform, s32 row)
{
    return transform->base_transform.m[row];
}

/**
 * @brief Read a transform's translation as a point, one matrix row at a time.
 * @param transform Transform to read.
 * @param point Receives the translation with w = 1.
 */
static inline void read_row_translation(LibTransform* transform, FieldVec4B* point)
{
    point->x = matrix_row(transform, 0)[3];
    point->y = matrix_row(transform, 1)[3];
    point->z = matrix_row(transform, 2)[3];
    point->w = 1.0f;
}

/**
 * @brief Copy a vector through pointers.
 * @param output Destination.
 * @param value Vector to copy.
 */
static inline void copy_vector(FieldVec4B* output, const FieldVec4B* value)
{
    output->set(*value);
}

/**
 * @brief Read a transform's translation as a point.
 * @param transform Transform to read.
 * @param point Receives the translation with w = 1.
 */
static inline void read_translation(LibTransform* transform, FieldVec4B* point)
{
    point->x = transform->base_transform.m[0][3];
    point->y = transform->base_transform.m[1][3];
    point->z = transform->base_transform.m[2][3];
    point->w = 1.0f;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00286230(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

static const float DOOR_OPEN_FRAME = 30.0f;

/**
 * @brief Let go of the door's actor and swing the door shut, or shut it at once when the speed is zero. A door opened
 * moments ago stays open.
 * @param object Door to close.
 * @param sound Close sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero closes the door at once.
 */
void close_door(FieldDoor* object, s32 sound, float speed)
{
    object->actor = 0;
    object->key = -1;
    object->close_sound = sound;

    if (speed == 0.0f)
    {
        pose_scene_node(object, object->door_node, 0.0f, 1);
        object->state = DOOR_STATE_CLOSED;
    }
    else if (object->open_timer > 0.0f)
    {
        object->open_timer = 1.0f;
    }
    else
    {
        if (object->state == DOOR_STATE_SWING_SHUT || object->state == DOOR_STATE_CLOSED)
        {
            return;
        }

        object->state = DOOR_STATE_SWING_SHUT;
        object->swing_speed = speed;
        object->frame = DOOR_OPEN_FRAME;

        if (object->kind == DOOR_KIND_AUTO)
        {
            play_close_sound(object);
        }
    }
}

/**
 * @brief Let go of the door's actor and swing the door open, or open it at once when the speed is zero.
 * @param object Door to open.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero opens the door at once.
 */
void open_door(FieldDoor* object, s32 sound, float speed)
{
    object->actor = 0;
    object->key = -1;
    object->open_sound = sound;

    if (speed == 0.0f)
    {
        object->frame = DOOR_OPEN_FRAME;
        object->state = DOOR_STATE_OPEN;
        return;
    }

    object->open_timer = 2.0f;

    if (object->state == DOOR_STATE_SWING_OPEN || object->state == DOOR_STATE_OPEN)
    {
        return;
    }

    object->state = DOOR_STATE_SWING_OPEN;
    object->swing_speed = speed;
    object->frame = 0.0f;
    play_open_sound(object);
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object Door holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void pose_scene_node(FieldDoor* object, u32 node, float time, s32 flag)
{
    lib_animation_apply_target(object->animation, reinterpret_cast<LibAnimationTarget*>(node), time, flag);
    s32 index = lib_find_entry_index(object->entries, (void*)node);
    s32 count = lib_get_entry_child_count(object->entries, index);

    for (s32 i = 0; i < count; i++)
    {
        pose_scene_node(object, (u32)lib_get_entry_child(object->entries, index, i), time, flag);
    }
}
#pragma pop

/**
 * @brief Have an actor open a door: unless the door is automatic, walk the actor to the stand point on its side of
 * the door (or the other side's, when only that side has a knob) and remember the side; an automatic door starts
 * opening at once.
 * @param object Door to open.
 * @param position Actor's position relative to the door.
 * @param actor Actor opening the door.
 * @param key ID of the actor, kept as the door's key.
 * @param sound Open sound: a sound number, zero for the door kind's default, or -1 for none.
 */
void open_door_for_actor(FieldDoor* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 sound)
{
    object->actor = actor;
    object->key = key;
    object->open_sound = sound;
    object->open_timer = 0.0f;
    object->frame = 4.0f;

    if (object->kind != DOOR_KIND_AUTO)
    {
        FieldVec4A point = lib_multiply_matrix_vector(object->door_matrix, *position);
        object->on_back_side = !(point.x < 0.0f);
        const FieldVec4B* target;

        if (!object->on_back_side)
        {
            if (object->front_knob)
            {
                target = &object->front_stand_point;
            }
            else
            {
                target = &object->back_stand_point;
            }
        }
        else
        {
            if (object->back_knob)
            {
                target = &object->back_stand_point;
            }
            else
            {
                target = &object->front_stand_point;
            }
        }

        point = reinterpret_cast<const FieldVec4A&>(*target);
        actor->actor_flags |= ACTOR_FLAG_NO_COLLISION;
        actor->actor_flags &= ~(ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_DEFLECTED);
        FieldMotionTrack* track = actor->motion_track;
        FieldVec4A one(1.0f);
        track->append(&point, &one, &one, 2.0f);
        track->rebuild(&actor->position.x, 0);
        actor->set_motion_state(0, 0.0f);
        object->state = DOOR_STATE_APPROACH;
    }
    else
    {
        object->state = DOOR_STATE_OPENING;
        play_open_sound(object);
    }

    actor->actor_flags |= 0x10000;
}

enum DoorSounds
{
    DOOR_SOUND_NORMAL_OPEN = 0x1000000,
    DOOR_SOUND_SLIDE = 0x1000001,
    DOOR_SOUND_AUTO = 0x1000002,
    DOOR_SOUND_NORMAL_CLOSE = 0x1000003,
    DOOR_SOUND_VOLUME = 0x7F
};

#pragma push
#pragma inline_depth(6)
/**
 * @brief Play the door's close sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_close_sound(FieldDoor* object)
{
    if (object->close_sound == -1)
    {
        return;
    }

    FieldSceneEntrySound* sound = new FieldSceneEntrySound;

    if (!sound)
    {
        return;
    }

    if (object->close_sound == 0)
    {
        switch (object->kind)
        {
        case DOOR_KIND_NORMAL:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_NORMAL_CLOSE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_SLIDE:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_SLIDE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_AUTO:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_AUTO, DOOR_SOUND_VOLUME, 0, 0);
            break;
        }
    }
    else
    {
        setup_scene_entry_sound(sound, -1, object->door_node, 0, object->close_sound, DOOR_SOUND_VOLUME, 0, 0);
    }

    g_field_context_ref->context->sounds->append_node(sound, -1);
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/**
 * @brief Play the door's open sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_open_sound(FieldDoor* object)
{
    if (object->open_sound == -1)
    {
        return;
    }

    FieldSceneEntrySound* sound = new FieldSceneEntrySound;

    if (!sound)
    {
        return;
    }

    if (object->open_sound == 0)
    {
        switch (object->kind)
        {
        case DOOR_KIND_NORMAL:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_NORMAL_OPEN, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_SLIDE:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_SLIDE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_AUTO:
            setup_scene_entry_sound(sound, -1, object->door_node, 0, DOOR_SOUND_AUTO, DOOR_SOUND_VOLUME, 0, 0);
            break;
        }
    }
    else
    {
        setup_scene_entry_sound(sound, -1, object->door_node, 0, object->open_sound, DOOR_SOUND_VOLUME, 0, 0);
    }

    g_field_context_ref->context->sounds->append_node(sound, -1);
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/door_state", func_00286CA0);

/**
 * @brief Set up a door's geometry once: its centre, its world-to-door matrix, and the stand and face points of each
 * side; swaps the two knobs when the front one lies on the door's positive x side.
 * @param object Door to set up.
 */
void setup_door_geometry(FieldDoor* object)
{
    if (object->geometry_ready)
    {
        return;
    }

    object->geometry_ready = 1;
    LibTransform* door = reinterpret_cast<LibTransform*>(object->door_node);

    if (!door->matrix_ready)
    {
        door->update_transform_matrix();
    }

    FieldVec4B point;
    door = reinterpret_cast<LibTransform*>(object->door_node);
    FieldVec4B center;
    read_translation(door, &center);

    if (object->front_knob)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->front_knob);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->front_knob), &point);
        center = (center + point) * 0.5f;
    }

    object->center.set(center);

    if (!object->front_knob && !object->back_knob)
    {
        return;
    }

    copy_vector(&center, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));

    if (object->front_knob)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->front_knob);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->front_knob), &center);
    }

    if (object->back_knob)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->back_knob);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->back_knob), &point);
        center += point;

        if (object->front_knob)
        {
            center *= 0.5f;
        }
    }

    read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
    center -= point;
    copy_vector(&point, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
    center.y = 0.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibVector4*>(&center), 0.0f);
    FieldVec4B rotation;
    lib_quaternion_from_euler(&rotation, &point.x);
    LibMatrix44Value matrix = lib_quaternion_to_matrix(rotation);
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&object->door_matrix);

    read_row_translation(reinterpret_cast<LibTransform*>(object->door_node), &center);
    read_row_translation(static_cast<LibTransform*>(object->front_knob), &point);
    point -= center;
    point.y = 0.0f;
    point.w = 1.0f;
    FieldVec4B offset;
    lib_transform_vector(&object->door_matrix, &point, &offset);

    if (object->front_knob && object->back_knob && !(point.x <= 0.0f))
    {
        void* knob = object->back_knob;
        object->back_knob = object->front_knob;
        object->front_knob = knob;
    }

    if (object->kind == DOOR_KIND_NORMAL)
    {
        center.set(offset);
        center.x -= 90.0f;
        object->front_face_point.set(center);
        lib_transform_vector(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_stand_point = center + point;
        object->front_face_point.x += 90.0f;
        lib_transform_vector(&matrix, &object->front_face_point, &object->front_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_face_point += point;

        center.set(offset);
        center.x += 90.0f;
        object->back_face_point.set(center);
        lib_transform_vector(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_stand_point = center + point;
        object->back_face_point.x -= 90.0f;
        lib_transform_vector(&matrix, &object->back_face_point, &object->back_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_face_point += point;
    }
    else
    {
        center.set(offset);
        center.x -= 30.0f;
        center.z -= 40.0f;
        object->front_face_point.set(center);
        lib_transform_vector(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_stand_point = center + point;
        object->front_face_point.x += 70.0f;
        lib_transform_vector(&matrix, &object->front_face_point, &object->front_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_face_point += point;

        center.set(offset);
        center.x += 30.0f;
        center.z -= 50.0f;
        object->back_face_point.set(center);
        lib_transform_vector(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_stand_point = center + point;
        object->back_face_point.x -= 70.0f;
        lib_transform_vector(&matrix, &object->back_face_point, &object->back_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_face_point += point;
    }
}

void setup_door_geometry(FieldDoor* object);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/door_state", func_00287DD0);
