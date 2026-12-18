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

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).

/**
 * @brief Clear the state's key and start fading it out, or stop it at once when the time is zero.
 * @param object State to update.
 * @param value Word stored at offset 0xD8.
 * @param time Fade time; zero stops the state at once.
 */
void fade_out(FieldFadeState289EF0* object, s32 value, float time)
{
    object->actor = 0;
    object->key = -1;
    object->unkd8 = value;

    if (time == 0.0f)
    {
        pose_scene_node(object, object->unkbc, 0.0f, 1);
        object->state = 0;
    }
    else if (object->unke0 > 0.0f)
    {
        object->unke0 = 1.0f;
    }
    else
    {
        if (object->state == 9 || object->state == 0)
        {
            return;
        }

        object->state = 9;
        object->unkdc = time;
        object->unke8 = 30.0f;

        if (object->unke6 == 2)
        {
            restart_fade(object);
        }
    }
}

/**
 * @brief Clear the state's key and stop it, or start fading it in over the given time.
 * @param object State to update.
 * @param value Word stored at offset 0xD4.
 * @param time Fade time; zero stops the state.
 */
void fade_in(FieldFadeState289EF0* object, s32 value, float time)
{
    object->actor = 0;
    object->key = -1;
    object->unkd4 = value;

    if (time == 0.0f)
    {
        object->unke8 = 30.0f;
        object->state = 6;
        return;
    }

    object->unke0 = 2.0f;

    if (object->state == 8 || object->state == 6)
    {
        return;
    }

    object->state = 8;
    object->unkdc = time;
    object->unke8 = 0.0f;
    start_fade_in(object);
}

#include "overlays/lib/vector_inlines.h"

extern const char D_31AD50[];

// TODO: The game inlines this recursion three times into itself before it calls itself, which only auto-inlining to
// depth three reproduces.
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object State holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void pose_scene_node(FieldFadeState289EF0* object, u32 node, float time, s32 flag)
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
 * @brief Attach the state to an actor and start it: unless the state is of kind 2, ease the actor's list to the
 * point on the side of the state the position lies on (or the other one, as the side's flag says) and keep the
 * side in bit 1 at offset 0xE7.
 * @param object State to start.
 * @param position Position to test, in the space of the state's matrix.
 * @param actor Actor to drive.
 * @param key Key stored with the state.
 * @param value Word stored at offset 0xD4.
 */
void start_actor_drive(FieldFadeState289EF0* object, const FieldVec4A* position, FieldActor* actor, s32 key, s32 value)
{
    object->actor = actor;
    object->key = key;
    object->unkd4 = value;
    object->unke0 = 0.0f;
    object->unke8 = 4.0f;

    if (object->unke6 != 2)
    {
        FieldVec4A local = func_004CF6C0(object->unk70, *position);
        object->unke7_1 = !(local.x < 0.0f);
        const FieldVec4B* target;

        if (!object->unke7_1)
        {
            if (object->unkc0)
            {
                target = &object->unk30;
            }
            else
            {
                target = &object->unk40;
            }
        }
        else
        {
            if (object->unkc4)
            {
                target = &object->unk40;
            }
            else
            {
                target = &object->unk30;
            }
        }

        local = reinterpret_cast<const FieldVec4A&>(*target);
        actor->actor_flags |= 8;
        actor->actor_flags &= ~0x6000;
        FieldMotionTrack* list = actor->motion_track;
        FieldVec4A one(1.0f);
        list->field_motion_track_append(&local, &one, &one, 2.0f);
        list->rebuild(&actor->position.x, 0);
        actor->set_motion_state(0, 0.0f);
        object->state = 1;
    }
    else
    {
        object->state = 4;
        start_fade_in(object);
    }

    actor->actor_flags |= 0x10000;
}

// TODO: The game inlines the whole FieldClass1556C0 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the state's fade-out sound, unless its sound word is -1, and add it to the field's sound list.
 * @param object State whose sound to start.
 */
void restart_fade(FieldFadeState289EF0* object)
{
    if (object->unkd8 == -1)
    {
        return;
    }

    FieldClass1556C0* sound = new FieldClass1556C0;

    if (!sound)
    {
        return;
    }

    if (object->unkd8 == 0)
    {
        switch (object->unke6)
        {
        case 0:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000003, 0x7F, 0, 0);
            break;
        case 1:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000001, 0x7F, 0, 0);
            break;
        case 2:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000002, 0x7F, 0, 0);
            break;
        }
    }
    else
    {
        func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, object->unkd8, 0x7F, 0, 0);
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
}

/**
 * @brief Start the state's fade-in sound, unless its sound word is -1, and add it to the field's sound list.
 * @param object State whose sound to start.
 */
void start_fade_in(FieldFadeState289EF0* object)
{
    if (object->unkd4 == -1)
    {
        return;
    }

    FieldClass1556C0* sound = new FieldClass1556C0;

    if (!sound)
    {
        return;
    }

    if (object->unkd4 == 0)
    {
        switch (object->unke6)
        {
        case 0:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000000, 0x7F, 0, 0);
            break;
        case 1:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000001, 0x7F, 0, 0);
            break;
        case 2:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000002, 0x7F, 0, 0);
            break;
        }
    }
    else
    {
        func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, object->unkd4, 0x7F, 0, 0);
    }

    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
}

/**
 * @brief Step a door's open state: face the actor to the door, play its open motion, wait for the grab frame, turn
 * the door while the hand follows the knob, then hand the actor back to its idle motion; states 8 and 9 swing the
 * door at the stored speed.
 * @param object Door state to step.
 */
void func_0028A970(FieldFadeState289EF0* object)
{
    void pose_scene_node(FieldFadeState289EF0* object, u32 node, float time, s32 flag);

    switch (object->state)
    {
    case 0:
    case 7:
        break;
    case 1:
    {
        if (static_cast<FieldCharacterActor*>(object->actor)->move_mode == 3)
        {
            break;
        }

        FieldVec4B local;
        object->unkc8 = 0;

        if (object->unkc0 || object->unkc4)
        {
            if (!object->unkc0)
            {
                object->unkc8 = object->unkc4;
                local.set(object->unk60);
            }
            else if (!object->unkc4)
            {
                object->unkc8 = object->unkc0;
                local.set(object->unk50);
            }
            else if (!object->unke7_1)
            {
                object->unkc8 = object->unkc0;
                local.set(object->unk50);
            }
            else
            {
                object->unkc8 = object->unkc4;
                local.set(object->unk60);
            }
        }
        else
        {
            LibTransform* transform = reinterpret_cast<LibTransform*>(object->unkbc);
            local.x = transform->base_transform.m[0][3];
            local.y = transform->base_transform.m[1][3];
            local.z = transform->base_transform.m[2][3];
            local.w = 1.0f;
        }

        local -= reinterpret_cast<const FieldVec4B&>(object->actor->position);
        local.y = 0.0f;
        object->actor->velocity = reinterpret_cast<const FieldVec4A&>(local);
        object->state = 2;
        break;
    }
    case 2:
    {
        if (object->unke8 > 0.0f)
        {
            object->unke8 -= g_frame_ticks;
            break;
        }

        object->unke8 = 0.0f;

        if (object->unke6 == 2)
        {
            break;
        }

        object->state = 3;
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;
        bind_motion_target(motion, static_cast<FieldCharacterActor*>(object->actor)->head_entry);

        FieldMotionNode* node = motion->unk7c;

        if (node)
        {
            node->unk40.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        }

        s32 key;

        if (object->unke6 == 0)
        {
            if (object->unke7_1)
            {
                key = 0x3E;
            }
            else
            {
                key = 0x3F;
            }
        }
        else
        {
            if (object->unke7_1)
            {
                key = 0x3D;
            }
            else
            {
                key = 0x3C;
            }
        }

        FieldStartAnimationCommand* command =
            new FieldStartAnimationCommand(key, static_cast<FieldAnimatedActor*>(object->actor)->motion_set, 1, 1.0f, 0.0f, -1.0f, 10.0f, 0);
        static_cast<FieldAnimatedActor*>(object->actor)->idle_commands->append_node(command, -1);
        start_queued_commands(static_cast<FieldIdleCommandList*>(static_cast<FieldAnimatedActor*>(object->actor)->idle_commands), 2);
        static_cast<FieldAnimatedActor*>(object->actor)->motion_options = 2;
        break;
    }
    case 3:
    {
        if (!object->channel)
        {
            object->state = 4;
            break;
        }

        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;
        float value = motion->unk7c ? motion->unk7c->evaluate_channel() : 0.0f;

        if (value == 0.0f)
        {
            break;
        }

        float frame;

        if (motion->unk7c)
        {
            float length = motion->unk7c->unk14->unk64;
            frame = field_wrap(motion->unk7c->unk2c, length);
        }
        else
        {
            frame = 0.0f;
        }

        if (frame < 0.0f)
        {
            break;
        }

        object->unkcc = object->actor->scene ? reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibScene*>(object->actor->scene), D_31AD50)) : 0;
        object->state = 4;
        start_fade_in(object);
    }
    case 4:
    {
        object->unke8 += g_frame_ticks;
        float weight;

        if (object->channel)
        {
            object->channel->evaluate(object->unke8, &weight);
        }
        else
        {
            weight = 1.0f;
        }

        pose_scene_node(object, object->unkbc, object->unke8, 1);

        if (weight < 1.0f)
        {
            if (object->unkcc && object->unke6 != 2)
            {
                LibTransform* knob = static_cast<LibTransform*>(object->unkc8);

                if (!knob->matrix_ready)
                {
                    knob->update_transform_matrix();
                }

                knob = static_cast<LibTransform*>(object->unkc8);
                FieldVec4A point;
                point.x = knob->base_transform.m[0][3];
                point.y = knob->base_transform.m[1][3];
                point.z = knob->base_transform.m[2][3];
                point.w = 1.0f;
                lib_solve_ik_chain(reinterpret_cast<LibTransform*>(object->unkcc), reinterpret_cast<const LibVector4*>(&point), 3, 4, 0, 0.34f);
            }
        }
        else
        {
            object->state = 5;
        }

        break;
    }
    case 5:
    {
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(object->actor)->motion_list;

        if (motion->unk7c && static_cast<u32>(motion->unk7c->unk54) >> 16 < 0x3C)
        {
            bind_motion_target(motion, static_cast<FieldAnimatedActor*>(object->actor)->root_entry);
            object->actor->actor_flags &= ~0x10000;
            object->state = 6;
        }
    }
    case 6:
        pose_scene_node(object, object->unkbc, object->unke8, 0);

        if (object->unke0 > 0.0f)
        {
            object->unke0 -= g_frame_ticks;
        }

        break;
    case 8:
        object->unke8 += object->unkdc * g_frame_ticks;

        if (!(object->unke8 < 30.0f))
        {
            object->unke8 = 30.0f;
            object->state = 6;
        }

        pose_scene_node(object, object->unkbc, object->unke8, 1);

        if (object->unke0 > 0.0f)
        {
            object->unke0 -= g_frame_ticks;
        }

        break;
    case 9:
        object->unke8 += object->unkdc * g_frame_ticks;

        if (!(object->unke8 < 60.0f))
        {
            object->unke8 = 0.0f;
            object->state = 0;

            if (object->unke6 != 2)
            {
                restart_fade(object);
            }
        }

        pose_scene_node(object, object->unkbc, object->unke8, 1);
        break;
    }

    if (object->state != 6 && object->state != 8)
    {
        object->unke0 = 0.0f;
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
 * @brief Set up a door once: its centre, the inverse of its facing matrix, and the two pairs of points an actor
 * stands at on either side of it (offsets 0x50/0x30 and 0x60/0x40); swaps the two knobs when the first one lies on
 * the door's positive x side.
 * @param object Door state to set up.
 */
void setup_geometry(FieldFadeState289EF0* object)
{
    if (object->unke7_0)
    {
        return;
    }

    object->unke7_0 = 1;
    LibTransform* door = reinterpret_cast<LibTransform*>(object->unkbc);

    if (!door->matrix_ready)
    {
        door->update_transform_matrix();
    }

    FieldVec4B point;
    door = reinterpret_cast<LibTransform*>(object->unkbc);
    FieldVec4B center;
    read_translation(door, &center);

    if (object->unkc0)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc0);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc0), &point);
        center = (center + point) * 0.5f;
    }

    object->unk20.set(center);

    if (!object->unkc0 && !object->unkc4)
    {
        return;
    }

    copy_vector(&center, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));

    if (object->unkc0)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc0);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc0), &center);
    }

    if (object->unkc4)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc4);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc4), &point);
        center += point;

        if (object->unkc0)
        {
            center *= 0.5f;
        }
    }

    read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
    center -= point;
    copy_vector(&point, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
    center.y = 0.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibVector4*>(&center), 0.0f);
    FieldVec4B rotation;
    lib_quaternion_from_euler(&rotation, &point.x);
    LibMatrix44Value matrix = func_004CE930(rotation);
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&object->unk70);

    read_row_translation(reinterpret_cast<LibTransform*>(object->unkbc), &center);
    read_row_translation(static_cast<LibTransform*>(object->unkc0), &point);
    point -= center;
    point.y = 0.0f;
    point.w = 1.0f;
    FieldVec4B offset;
    func_00433730(&object->unk70, &point, &offset);

    if (object->unkc0 && object->unkc4 && !(point.x <= 0.0f))
    {
        void* knob = object->unkc4;
        object->unkc4 = object->unkc0;
        object->unkc0 = knob;
    }

    if (object->unke6 == 0)
    {
        center.set(offset);
        center.x -= 90.0f;
        object->unk50.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk30 = center + point;
        object->unk50.x += 90.0f;
        func_00433730(&matrix, &object->unk50, &object->unk50);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk50 += point;

        center.set(offset);
        center.x += 90.0f;
        object->unk60.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk40 = center + point;
        object->unk60.x -= 90.0f;
        func_00433730(&matrix, &object->unk60, &object->unk60);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk60 += point;
    }
    else
    {
        center.set(offset);
        center.x -= 30.0f;
        center.z -= 40.0f;
        object->unk50.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk30 = center + point;
        object->unk50.x += 70.0f;
        func_00433730(&matrix, &object->unk50, &object->unk50);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk50 += point;

        center.set(offset);
        center.x += 30.0f;
        center.z -= 50.0f;
        object->unk60.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk40 = center + point;
        object->unk60.x -= 70.0f;
        func_00433730(&matrix, &object->unk60, &object->unk60);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk60 += point;
    }
}

extern const char D_31AD88[];
extern const char D_31AD98[];
extern const char D_31ADA8[];
extern const char D_31ADB8[];

/**
 * @brief Bind the state to a door node, read the door kind from its name and find its knobs.
 * @param object State to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 bind_door_node(FieldFadeState289EF0* object, void* node, LibEntryManager* entries, LibAnimation* animation)
{
    char name[32];

    if (animation == 0 || entries == 0 || node == 0)
    {
        return 0;
    }

    object->unkbc = reinterpret_cast<u32>(node);
    object->animation = animation;
    object->entries = entries;
    object->channel = lib_animation_find_channel(animation, reinterpret_cast<void*>(object->unkbc), 10, 0);
    lib_copy_handle_entry_name(entries, node, name);
    memcpy_guess(object->name, name, 16);
    object->name[16] = 0;

    if (lib_compare_bounded_strings(name, D_31AD88, 10) == 0)
    {
        object->unke6 = 0;
    }
    else if (lib_compare_bounded_strings(name, D_31AD98, 9) == 0)
    {
        object->unke6 = 1;
    }
    else if (lib_compare_bounded_strings(name, D_31ADA8, 8) == 0)
    {
        object->unke6 = 2;
    }

    s32 index = lib_find_entry_index(entries, node);
    s32 count = lib_get_entry_child_count(entries, index);

    for (s32 i = 0; i < count; i++)
    {
        void* child = lib_get_entry_child(entries, index, i);

        if (entries->entries[lib_find_entry_index(entries, child)].unk00 == 0)
        {
            lib_copy_handle_entry_name(entries, child, name);

            if (lib_compare_bounded_strings(name, D_31ADB8, 8) == 0)
            {
                if (object->unkc0 == 0)
                {
                    object->unkc0 = child;
                }
                else if (object->unkc4 == 0)
                {
                    object->unkc4 = child;
                }
            }
        }
    }

    if (object->unke6 != 2 && object->unkc0 == 0 && object->unkc4 == 0)
    {
        return 0;
    }

    return 1;
}
