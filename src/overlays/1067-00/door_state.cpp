#include "include_asm.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"

enum DoorSounds
{
    DOOR_SOUND_NORMAL_OPEN = 0x1000000,
    DOOR_SOUND_SLIDE = 0x1000001,
    DOOR_SOUND_AUTO = 0x1000002,
    DOOR_SOUND_NORMAL_CLOSE = 0x1000003,
    DOOR_SOUND_VOLUME = 0x7F
};

enum DoorMotions
{
    DOOR_MOTION_SLIDE_FRONT = 0x3C,
    DOOR_MOTION_SLIDE_BACK = 0x3D,
    DOOR_MOTION_NORMAL_BACK = 0x3E,
    DOOR_MOTION_NORMAL_FRONT = 0x3F,
    DOOR_MOTION_FIRST = DOOR_MOTION_SLIDE_FRONT
};

static const float DOOR_OPEN_FRAME = 30.0f;
static const float DOOR_SHUT_FRAME = 60.0f;

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).

/**
 * @brief Let go of the door's actor and swing the door shut, or shut it at once when the speed is zero. A door opened
 * moments ago stays open.
 * @param object Door to close.
 * @param sound Close sound: a sound number, zero for the door kind's default, or -1 for none.
 * @param speed Swing speed; zero closes the door at once.
 */
void close_door(FieldDoorState* object, s32 sound, float speed)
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
void open_door(FieldDoorState* object, s32 sound, float speed)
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

#include "overlays/lib/vector_inlines.h"

extern const char g_right_hand_bone_name[];

// TODO: The game inlines this recursion three times into itself before it calls itself, which only auto-inlining to
// depth three reproduces.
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
void pose_scene_node(FieldDoorState* object, u32 node, float time, s32 flag)
{
    func_004B46E0(object->animation, reinterpret_cast<LibAnimationTarget*>(node), time, flag);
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
void open_door_for_actor(FieldDoorState* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 sound)
{
    object->actor = actor;
    object->key = key;
    object->open_sound = sound;
    object->open_timer = 0.0f;
    object->frame = 4.0f;

    if (object->kind != DOOR_KIND_AUTO)
    {
        FieldVec4A point = func_004CF6C0(object->door_matrix, *position);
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
        track->field_motion_track_append(&point, &one, &one, 2.0f);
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

// TODO: The game inlines the whole FieldSceneEntrySound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Play the door's close sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_close_sound(FieldDoorState* object)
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
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_NORMAL_CLOSE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_SLIDE:
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_SLIDE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_AUTO:
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_AUTO, DOOR_SOUND_VOLUME, 0, 0);
            break;
        }
    }
    else
    {
        setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, object->close_sound, DOOR_SOUND_VOLUME, 0, 0);
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
}

/**
 * @brief Play the door's open sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_open_sound(FieldDoorState* object)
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
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_NORMAL_OPEN, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_SLIDE:
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_SLIDE, DOOR_SOUND_VOLUME, 0, 0);
            break;
        case DOOR_KIND_AUTO:
            setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, DOOR_SOUND_AUTO, DOOR_SOUND_VOLUME, 0, 0);
            break;
        }
    }
    else
    {
        setup_scene_entry_sound(reinterpret_cast<FieldEntrySoundView*>(sound), -1, object->door_node, 0, object->open_sound, DOOR_SOUND_VOLUME, 0, 0);
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
}

/**
 * @brief Step a door: when an actor opens it, face the actor to the knob, play its open motion, wait for the grab,
 * turn the door while the hand follows the knob, then hand the actor back to its idle motion; a script's swing moves
 * the door at its swing speed.
 * @param object Door to step.
 */
void step_door_state(FieldDoorState* object)
{
    void pose_scene_node(FieldDoorState* object, u32 node, float time, s32 flag);

    switch (object->state)
    {
    case DOOR_STATE_CLOSED:
    case DOOR_STATE_IDLE:
        break;
    case DOOR_STATE_APPROACH:
    {
        if (static_cast<FieldCharacterActor*>(object->actor)->move_mode == MOVE_MODE_TRACK)
        {
            break;
        }

        FieldVec4B face_point;
        object->knob = 0;

        if (object->front_knob || object->back_knob)
        {
            if (!object->front_knob)
            {
                object->knob = object->back_knob;
                face_point.set(object->back_face_point);
            }
            else if (!object->back_knob)
            {
                object->knob = object->front_knob;
                face_point.set(object->front_face_point);
            }
            else if (!object->on_back_side)
            {
                object->knob = object->front_knob;
                face_point.set(object->front_face_point);
            }
            else
            {
                object->knob = object->back_knob;
                face_point.set(object->back_face_point);
            }
        }
        else
        {
            LibTransform* transform = reinterpret_cast<LibTransform*>(object->door_node);
            face_point.x = transform->base_transform.m[0][3];
            face_point.y = transform->base_transform.m[1][3];
            face_point.z = transform->base_transform.m[2][3];
            face_point.w = 1.0f;
        }

        face_point -= reinterpret_cast<const FieldVec4B&>(object->actor->position);
        face_point.y = 0.0f;
        object->actor->velocity = reinterpret_cast<const FieldVec4A&>(face_point);
        object->state = DOOR_STATE_FACE_KNOB;
        break;
    }
    case DOOR_STATE_FACE_KNOB:
    {
        if (object->frame > 0.0f)
        {
            object->frame -= g_frame_ticks;
            break;
        }

        object->frame = 0.0f;

        if (object->kind == DOOR_KIND_AUTO)
        {
            break;
        }

        object->state = DOOR_STATE_REACH;
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;
        bind_motion_target(motion, static_cast<FieldCharacterActor*>(object->actor)->head_entry);

        FieldMotionNode* node = motion->current;

        if (node)
        {
            node->root_motion.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        }

        s32 motion_key;

        if (object->kind == DOOR_KIND_NORMAL)
        {
            if (object->on_back_side)
            {
                motion_key = DOOR_MOTION_NORMAL_BACK;
            }
            else
            {
                motion_key = DOOR_MOTION_NORMAL_FRONT;
            }
        }
        else
        {
            if (object->on_back_side)
            {
                motion_key = DOOR_MOTION_SLIDE_BACK;
            }
            else
            {
                motion_key = DOOR_MOTION_SLIDE_FRONT;
            }
        }

        FieldStartAnimationCommand* command =
            new FieldStartAnimationCommand(motion_key, static_cast<FieldAnimatedActor*>(object->actor)->motion_set, 1, 1.0f, 0.0f, -1.0f, 10.0f, 0);
        static_cast<FieldAnimatedActor*>(object->actor)->idle_commands->append_node(command, -1);
        start_queued_commands(static_cast<FieldIdleCommandList*>(static_cast<FieldAnimatedActor*>(object->actor)->idle_commands), IDLE_START_MOTION_FLAG_100);
        static_cast<FieldAnimatedActor*>(object->actor)->motion_options = 2;
        break;
    }
    case DOOR_STATE_REACH:
    {
        if (!object->channel)
        {
            object->state = DOOR_STATE_OPENING;
            break;
        }

        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;
        float value = motion->current ? motion->current->evaluate_channel() : 0.0f;

        if (value == 0.0f)
        {
            break;
        }

        float frame;

        if (motion->current)
        {
            float length = motion->current->animation->unk64;
            frame = field_wrap(motion->current->frame, length);
        }
        else
        {
            frame = 0.0f;
        }

        if (frame < 0.0f)
        {
            break;
        }

        object->hand = object->actor->scene ? reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibScene*>(object->actor->scene), g_right_hand_bone_name)) : 0;
        object->state = DOOR_STATE_OPENING;
        play_open_sound(object);
    }
    case DOOR_STATE_OPENING:
    {
        object->frame += g_frame_ticks;
        float weight;

        if (object->channel)
        {
            object->channel->evaluate(object->frame, &weight);
        }
        else
        {
            weight = 1.0f;
        }

        pose_scene_node(object, object->door_node, object->frame, 1);

        if (weight < 1.0f)
        {
            if (object->hand && object->kind != DOOR_KIND_AUTO)
            {
                LibTransform* knob = static_cast<LibTransform*>(object->knob);

                if (!knob->matrix_ready)
                {
                    knob->update_transform_matrix();
                }

                knob = static_cast<LibTransform*>(object->knob);
                FieldVec4A point;
                point.x = knob->base_transform.m[0][3];
                point.y = knob->base_transform.m[1][3];
                point.z = knob->base_transform.m[2][3];
                point.w = 1.0f;
                lib_solve_ik_chain(reinterpret_cast<LibTransform*>(object->hand), reinterpret_cast<const LibVector4*>(&point), 3, 4, 0, 0.34f);
            }
        }
        else
        {
            object->state = DOOR_STATE_RELEASE;
        }

        break;
    }
    case DOOR_STATE_RELEASE:
    {
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;

        if (motion->current && static_cast<u32>(motion->current->key) >> 16 < DOOR_MOTION_FIRST)
        {
            bind_motion_target(motion, static_cast<FieldAnimatedActor*>(object->actor)->root_entry);
            object->actor->actor_flags &= ~0x10000;
            object->state = DOOR_STATE_OPEN;
        }
    }
    case DOOR_STATE_OPEN:
        pose_scene_node(object, object->door_node, object->frame, 0);

        if (object->open_timer > 0.0f)
        {
            object->open_timer -= g_frame_ticks;
        }

        break;
    case DOOR_STATE_SWING_OPEN:
        object->frame += object->swing_speed * g_frame_ticks;

        if (!(object->frame < DOOR_OPEN_FRAME))
        {
            object->frame = DOOR_OPEN_FRAME;
            object->state = DOOR_STATE_OPEN;
        }

        pose_scene_node(object, object->door_node, object->frame, 1);

        if (object->open_timer > 0.0f)
        {
            object->open_timer -= g_frame_ticks;
        }

        break;
    case DOOR_STATE_SWING_SHUT:
        object->frame += object->swing_speed * g_frame_ticks;

        if (!(object->frame < DOOR_SHUT_FRAME))
        {
            object->frame = 0.0f;
            object->state = DOOR_STATE_CLOSED;

            if (object->kind != DOOR_KIND_AUTO)
            {
                play_close_sound(object);
            }
        }

        pose_scene_node(object, object->door_node, object->frame, 1);
        break;
    }

    if (object->state != DOOR_STATE_OPEN && object->state != DOOR_STATE_SWING_OPEN)
    {
        object->open_timer = 0.0f;
    }
}
#pragma pop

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
 * @brief Point at one row of a transform's matrix.
 * @param transform Transform to read.
 * @param row Row index.
 * @return The row's four components.
 */
static inline const float* matrix_row(LibTransform* transform, s32 row)
{
    return transform->base_transform.m[row];
}

// TODO: The last two reads of func_0028B0E0 address each matrix row from the transform before reading its last
// component, which only going through a row accessor gives; the other reads use the plain form.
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

// TODO: func_0028B0E0 reads its (0, 0, 0, 1) temporaries back through their addresses, which only a copy through
// pointers gives.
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
 * @brief Set up a door's geometry once: its centre, its world-to-door matrix, and the stand and face points of each
 * side; swaps the two knobs when the front one lies on the door's positive x side.
 * @param object Door to set up.
 */
void setup_door_geometry(FieldDoorState* object)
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
    LibMatrix44Value matrix = func_004CE930(rotation);
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&object->door_matrix);

    read_row_translation(reinterpret_cast<LibTransform*>(object->door_node), &center);
    read_row_translation(static_cast<LibTransform*>(object->front_knob), &point);
    point -= center;
    point.y = 0.0f;
    point.w = 1.0f;
    FieldVec4B offset;
    func_00433730(&object->door_matrix, &point, &offset);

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
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_stand_point = center + point;
        object->front_face_point.x += 90.0f;
        func_00433730(&matrix, &object->front_face_point, &object->front_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_face_point += point;

        center.set(offset);
        center.x += 90.0f;
        object->back_face_point.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_stand_point = center + point;
        object->back_face_point.x -= 90.0f;
        func_00433730(&matrix, &object->back_face_point, &object->back_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_face_point += point;
    }
    else
    {
        center.set(offset);
        center.x -= 30.0f;
        center.z -= 40.0f;
        object->front_face_point.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_stand_point = center + point;
        object->front_face_point.x += 70.0f;
        func_00433730(&matrix, &object->front_face_point, &object->front_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->front_face_point += point;

        center.set(offset);
        center.x += 30.0f;
        center.z -= 50.0f;
        object->back_face_point.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_stand_point = center + point;
        object->back_face_point.x -= 70.0f;
        func_00433730(&matrix, &object->back_face_point, &object->back_face_point);
        read_translation(reinterpret_cast<LibTransform*>(object->door_node), &point);
        object->back_face_point += point;
    }
}

extern const char g_door_normal_name[];
extern const char g_door_slide_name[];
extern const char g_door_auto_name[];
extern const char g_door_knob_name[];

/**
 * @brief Bind the door to its scene node, read the door kind from the node's name and find its knobs.
 * @param object Door to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 bind_door_node(FieldDoorState* object, void* node, LibEntryManager* entries, LibAnimation* animation)
{
    char name[32];

    if (animation == 0 || entries == 0 || node == 0)
    {
        return 0;
    }

    object->door_node = reinterpret_cast<u32>(node);
    object->animation = animation;
    object->entries = entries;
    object->channel = lib_animation_find_channel(animation, reinterpret_cast<void*>(object->door_node), 10, 0);
    lib_copy_handle_entry_name(entries, node, name);
    memcpy_guess(object->name, name, 16);
    object->name[16] = 0;

    if (lib_compare_bounded_strings(name, g_door_normal_name, 10) == 0)
    {
        object->kind = DOOR_KIND_NORMAL;
    }
    else if (lib_compare_bounded_strings(name, g_door_slide_name, 9) == 0)
    {
        object->kind = DOOR_KIND_SLIDE;
    }
    else if (lib_compare_bounded_strings(name, g_door_auto_name, 8) == 0)
    {
        object->kind = DOOR_KIND_AUTO;
    }

    s32 index = lib_find_entry_index(entries, node);
    s32 count = lib_get_entry_child_count(entries, index);

    for (s32 i = 0; i < count; i++)
    {
        void* child = lib_get_entry_child(entries, index, i);

        if (entries->entries[lib_find_entry_index(entries, child)].unk00 == 0)
        {
            lib_copy_handle_entry_name(entries, child, name);

            if (lib_compare_bounded_strings(name, g_door_knob_name, 8) == 0)
            {
                if (object->front_knob == 0)
                {
                    object->front_knob = child;
                }
                else if (object->back_knob == 0)
                {
                    object->back_knob = child;
                }
            }
        }
    }

    if (object->kind != DOOR_KIND_AUTO && object->front_knob == 0 && object->back_knob == 0)
    {
        return 0;
    }

    return 1;
}
