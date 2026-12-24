#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_3351A0[];
extern const char D_3351B8[];

/**
 * @brief Combine the actor's motion set with the halfword and word key fragments.
 * @return The combined packed key.
 */
u32 FieldMotionKeyCallback::animation_key()
{
    return (move_state << 19) | (((u32)*next_table << 16) | actor->motion_set);
}

/**
 * @brief Start the actor's keyed animation from an optional start time, then store the key's parts on the actor.
 * @param arg Start time, or null for zero.
 */
void FieldMotionKeyCallback::on_notify(void* arg)
{
    const float* start = static_cast<const float*>(arg);
    float time = 0.0f;

    if (start)
    {
        time = *start;
    }

    actor->motion_list->set_parameters((move_state << 19) | (((u32)*next_table << 16) | actor->motion_set), 4,
                                         0.0f, time, blend_time, 1.0f, -1.0f);
    actor->key_table = next_table;
    actor->set_move_state(move_state);
}

/**
 * @brief Restart the animation node kept by unload once its 'ANIM' resource is loaded.
 * @param actor Actor to update.
 * @param key Key of the kept animation.
 */
static inline void resume_saved_motion(FieldAnimatedActor* actor, s32 key)
{
    void* resource = g_field_context_ref->context->archives->find_entry_data('ANIM', key, 0);
    u16 flags = actor->saved_motion_flags & ~0xC;
    flags |= (u16)((actor->saved_motion.flags.repeat ? 4 : 0) | (actor->saved_motion.flags.bit4 ? 8 : 0));

    if (resource)
    {
        actor->saved_motion.key = -1;
        actor->motion_list->set_parameters(key, flags, actor->saved_motion.start_frame, actor->saved_motion.frame, 0.0f,
                                           actor->saved_motion.speed, actor->saved_motion.end_frame);

        if (!actor->saved_motion.callback)
        {
            FieldMotionList* list = actor->motion_list;
            list->loop_count = actor->saved_motion.loop_count;
            list->callback = 0;
        }
    }
}

/**
 * @brief Load the actor's next batch of up to four animations from the -2-terminated key table, then, once the table
 *        is done, start the kept animation node or the idle animation.
 * @return One once every animation is loaded, zero while some remain or when the actor has no motion list.
 */
s32 FieldAnimatedActor::load_next_animations()
{
    if (!motion_list)
    {
        return 0;
    }

    s32 index = next_load_index;
    s32 count = 0;
    const s16* entry = &g_motion_families[index];

    for (; *entry != -2 && count < 4; entry++, index++)
    {
        if (motion_list->load_animation(motion_set | ((s16)*entry << 16)))
        {
            count++;
        }
    }

    next_load_index = index;

    if (g_motion_families[index] == -2)
    {
        if (motion_list->find_by_key(motion_set | (MOTION_ALTERNATE_IDLE << 16)))
        {
            uses_alternate_idle = 1;
            key_table = g_alternate_key_table;
        }

        motions_pending = 0;
        base_motions_loaded = 1;
        s32 key = saved_motion.key;

        if (key == -1)
        {
            motion_list->set_parameters(motion_set | ((uses_alternate_idle ? MOTION_ALTERNATE_IDLE : 0) << 16), 4, 0.0f, 0.0f, 0.0f,
                                         1.0f, -1.0f);
        }
        else if (key != -1)
        {
            resume_saved_motion(this, key);
        }

        return 1;
    }

    return 0;
}

void func_0026FB50(FieldKeyedFloatOwner3A0* object)
{
    object->unk3a4 = 0.0f;

    if (object->unk3a0 != 0)
    {
        u32 flags = object->unk3bb_2 ? 0x20 : 0;
        func_00263B20(object->unk3a0, object->unk3ac | (flags << 16), 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        FieldKeyedFloatState98* state = object->unk3a0;
        state->unk94 = -1;
        state->unk88 = 0;
        object->unk3a0->unkb4 |= 0x100;
    }
}

/**
 * @brief Make sure the actor has its motion list, and bind the motion to the 'POS' entry.
 * @param actor Actor to set up.
 * @return False when the list can't be allocated.
 */
static inline bool attach_motion_list(FieldAnimatedActor* actor)
{
    if (!actor->motion_list)
    {
        actor->motion_list = new (308, D_3351A0) FieldMotionList;
    }

    if (!actor->motion_list)
    {
        func_115C20(311, D_3351A0, 0xA077, 0, 0, 0, 0);
        return false;
    }

    actor->motion_list->actor = actor;
    actor->root_entry = reinterpret_cast<u32>(lib_find_named_entry(actor->scene, D_3351B8));
    bind_motion_target(actor->motion_list, actor->root_entry);
    actor->motion_list->flags = actor->saved_motion_flags;
    return true;
}

/**
 * @brief Make sure the actor has its idle command list.
 * @param actor Actor to set up.
 * @return False when the list can't be allocated.
 */
static inline bool attach_idle_commands(FieldAnimatedActor* actor)
{
    if (!actor->idle_commands)
    {
        actor->idle_commands = new (329, D_3351A0) FieldIdleCommandList;

        if (!actor->idle_commands)
        {
            func_115C20(332, D_3351A0, 0xA086, 0, 0, 0, 0);
            return false;
        }

        actor->idle_commands->actor = actor;
    }

    return true;
}

/**
 * @brief Run the list handler, then make sure the motion and command lists exist and bind the motion to 'POS'.
 * @param other Other object.
 * @return One on success, zero when the list handler fails.
 */
s32 FieldAnimatedActor::copy_from(void* other)
{
    if (!FieldShapedObject::copy_from(other))
    {
        return 0;
    }

    if (!attach_motion_list(this))
    {
        return 0;
    }

    if (!attach_idle_commands(this))
    {
        return 0;
    }

    return 1;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists.
 * @param value Release mode; the release ring passes zero.
 */
void FieldAnimatedActor::unload(s32 value)
{
    FieldActor::unload(value);

    if (motion_list)
    {
        saved_motion_flags = motion_list->flags;
        FieldMotionNode* node = motion_list->current;

        if (node)
        {
            saved_motion = *node;
            saved_motion.clear_animation();
        }
        else
        {
            saved_motion.key = -1;
        }
    }

    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
    root_entry = 0;
}
#pragma pop

FieldCopyValue14* func_00270000(FieldCopyValue14* destination, const FieldCopyValue14* source)
{
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk0e = source->unk0e;
    destination->unk0f = source->unk0f;
    destination->unk10 = source->unk10;
    return destination;
}

/**
 * @brief Load the actor resource through the base, then make sure the motion and command lists exist and bind the
 *        motion to 'POS'.
 * @param key Resource key, or -1.
 * @return One on success, zero when the base load fails.
 */
s32 FieldAnimatedActor::load_resource(s32 key)
{
    if (!FieldActor::load_resource(key))
    {
        return 0;
    }

    if (!attach_motion_list(this))
    {
        return 0;
    }

    if (!attach_idle_commands(this))
    {
        return 0;
    }

    return 1;
}

/** @brief Stop the actor through FieldActor, then reset the facing and velocity and zero both speeds. */
void FieldAnimatedActor::stop_motion()
{
    FieldActor::stop_motion();
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    coast_speed = 0;
    speed = 0;
}

/** Entry of an actor's key table: a key, its value and the table it leads to. */
struct FieldKeyTableEntry
{
    u16 key;
    u16 value;
    void* next;
};

/**
 * @brief Look a key up in the actor's current key table.
 * @param key Key to find.
 * @param value Receives the entry's value.
 * @param unused Unused.
 * @param fallback Nonzero to use the table's first entry when the key is missing.
 * @return The table the entry leads to, or null when it is missing or leads back to the current table.
 */
void* FieldAnimatedActor::find_key(s32 key, u16* value, s32 unused, s32 fallback)
{
    FieldKeyTableEntry* table = static_cast<FieldKeyTableEntry*>(key_table);
    s32 i;

    for (i = 1; table[i].key != 0xFFFF; i++)
    {
        if (key == table[i].key)
        {
            break;
        }
    }

    if (table[i].key == 0xFFFF)
    {
        if (fallback)
        {
            i = 0;
        }
        else
        {
            return 0;
        }
    }

    void* next = table[i].next;
    *value = table[i].value;

    if (key_table == next)
    {
        return 0;
    }

    return next;
}

// TODO: Guessed. The compares put the component before a zero held in a register, which only a zero that comes in as
// a parameter gives; the component has to stay a plain load.
/**
 * @brief Test a float in memory against zero passed as a value.
 * @param value Value to test.
 * @param zero Zero.
 * @return True when the value is nonzero.
 */
static inline bool component_differs(const float& value, float zero)
{
    return value != zero;
}

/**
 * @brief Point an actor's animation key at a key table.
 * @param key Key to set up.
 * @param actor Actor that owns the key.
 * @param table Key table to use.
 * @param flags Movement flags.
 * @param turn Turn amount.
 * @param state Movement state word.
 */
static inline void set_key(FieldMotionKeyCallback& key, FieldAnimatedActor* actor, u16* table, u32 flags, float turn, s32 state)
{
    key.actor = actor;
    key.next_table = table;
    key.move_flags = flags;
    key.blend_time = turn;
    key.move_state = state;
}

/**
 * @brief Length of a vector's x, y and z.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Pass a debug message two float values as integers.
 * @param message Message number.
 * @param first First value.
 * @param second Second value.
 */
static inline void report_values(u32 message, const float& first, const float& second)
{
    FieldDebugState* debug = g_field_context_ref->context->debug_state;

    func_002BB300(debug, message, (u32)first, (void*)(u32)second);
}

/**
 * @brief Move the actor by a velocity for this frame.
 * @param velocity Requested velocity.
 * @param mode Movement mode; the player's input passes one.
 * @return The velocity actually applied.
 */
FieldVec4B FieldAnimatedActor::move_by_velocity(const FieldVec4B& velocity, s32 mode)
{
    u16 value;
    s32 state;
    float turn;

    if (!motion_list)
    {
        return FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }

    if (component_differs(velocity.x, 0.0f) || component_differs(velocity.y, 0.0f) || component_differs(velocity.z, 0.0f))
    {
        rotation_facing_direction(this, &velocity, reinterpret_cast<float*>(&root_rotation), 0.0f);
    }

    if (move_state == MOVE_STATE_SCRIPTED)
    {
        FieldVec4B step = motion_list->advance_selected(0, 1.0f);
        FieldVec4B moved(0.0f, 0.0f, 0.0f, 0.0f);

        if (motion_options & MOTION_OPTION_ROOT_MOTION)
        {
            LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));
            lib_transform_vector(&rotation_matrix, &step, &moved);
        }

        return moved;
    }

    float target_speed = vector_length(velocity);
    u16 flags = 0;
    state = move_state;
    void* home_next = static_cast<FieldKeyTableEntry*>(key_table)->next;
    bool turned = false;
    u8* home = uses_alternate_idle ? g_alternate_key_table : g_default_key_table;

    if (move_state != MOVE_STATE_REACTION)
    {
        if (target_speed == 0.0f)
        {
            if (!actor_flags_set(this, ACTOR_FLAG_NO_TURN_IN_PLACE) && turn_duration != 0.0f && !g_field_context_ref->context->transition_active)
            {
                LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));
                LibMatrix44Value target_rotation = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(turn_target));
                FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
                FieldVec4B target_forward(0.0f, 0.0f, 1.0f, 1.0f);
                lib_transform_vector(&rotation_matrix, &forward, &forward);
                lib_transform_vector(&target_rotation, &target_forward, &target_forward);
                float heading = atan2f(forward.z, forward.x);
                float difference = heading - atan2f(target_forward.z, target_forward.x);
                difference = __s_abs(difference);

                if (difference < 0.7853982f)
                {
                    flags |= 1;
                }
                else
                {
                    state = 0;

                    if (home_next == home)
                    {
                        flags |= 2;
                    }

                    turned = true;
                }
            }
            else
            {
                flags |= 1;
            }
        }
        else
        {
            if (target_speed > 1.25f)
            {
                state = 1;
            }
            else
            {
                state = 0;
            }

            if (component_differs(target_speed, 0.0f) && home_next == home)
            {
                flags |= 2;
            }

            update_movement_state(&state);
        }
    }
    else
    {
        state = MOVE_STATE_REACTION;

        if (resident_random_range(0, 0xFFF6) & 1)
        {
            flags |= 4;
        }
        else
        {
            flags |= 8;
        }
    }

    if (!flags)
    {
        flags |= 0x4000;
    }

    FieldIdleCallback* animation = motion_list->current ? static_cast<FieldIdleCallback*>(motion_list->current->callback) : 0;
    u32 current = 0xFFFF;
    u16 animation_flags;

    if (animation)
    {
        current = animation->animation_key();
        animation_flags = animation->move_flags;
    }

    if (transform && (!home_next || !animation || (animation_flags & 0x4001)))
    {
        u16* next = static_cast<u16*>(find_key(flags, &value, state, 1));

        if (next)
        {
            u32 key = (state << 19) | (motion_set | (*next << 16));

            if (key != current)
            {
                if (motion_list->current)
                {
                    motion_list->current->flags.repeat = 0;
                }

                turn = 0.0f;

                if ((value & 2) || turned ||
                    (*static_cast<u16*>(home_next) && move_state != state &&
                     !(type_flags & FIELD_TYPE_PLAYER) && !(actor_flags & ACTOR_FLAG_INSTANT_STATE_CHANGE)) ||
                    ((static_cast<FieldKeyTableEntry*>(key_table)->value & 4) && !(next[1] & 4)))
                {
                    turn = 8.0f;
                }

                if (*next == *reinterpret_cast<u16*>(home))
                {
                    state = 0;
                }

                set_key(key_callback, this, next, flags, turn, state);

                if (value & 1)
                {
                    // TODO: Guessed. The call sets up the turn's address before its this pointer, which a pointer local
                    // gives.
                    float* amount = &turn;
                    turn = -turn;
                    key_callback.on_notify(amount);

                    FieldMotionNode* node = motion_list->current;

                    if (node)
                    {
                        node->loop_count = 1;
                        node->callback = 0;
                    }
                }
                else
                {
                    s32 delay = 1;

                    if (value & 8)
                    {
                        delay = resident_random_range(4, 10);
                    }

                    FieldMotionNode* node = motion_list->current;

                    if (node)
                    {
                        node->loop_count = delay;
                        node->callback = &key_callback;
                    }
                }
            }
        }
    }
    else if (flags & 2)
    {
        target_speed = 0.0f;
    }

    speed = target_speed;
    FieldVec4B moved = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f));

    if (target_speed == 0.0f)
    {
        target_speed = 1.0f;
    }
    else
    {
        s32 motion_key = motion_list->current ? motion_list->current->key : -1;
        u8 kind = (u32)motion_key >> 16;

        if (kind != 0xFF && (kind & 8))
        {
            target_speed -= 1.0f;

            if (target_speed < 0.5f)
            {
                target_speed = 0.5f;
            }
        }
    }

    FieldVec4B step = motion_list->advance_selected(0, target_speed);

    if (!(__s_abs(step.z) < 0.001f))
    {
        if (speed == 0.0f)
        {
            float ticks = g_frame_ticks;
            step.z = coast_speed = coast_speed - coast_speed / 8.0f * ticks;

            if (coast_speed < 0.001f)
            {
                coast_speed = 0.0f;
            }
        }

        LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(root_rotation));
        step.w = 1.0f;
        step.y = 0.0f;
        step.x = 0.0f;
        lib_transform_vector(&rotation_matrix, &step, &moved);
        moved.y = step.z * (velocity.y / speed);

        if (vector_length(moved) > 100.0f)
        {
            report_values(0x5C, moved.z, step.z);
            report_values(0x5D, moved.x, moved.y);
        }

        if (!(speed <= 0.0f))
        {
            facing = reinterpret_cast<const FieldVec4A&>(velocity);
        }
        else if (!(step.z < 0.001f))
        {
            facing = reinterpret_cast<FieldVec4A&>(moved);
        }
    }
    else if (!(speed <= 0.0f))
    {
        facing = reinterpret_cast<const FieldVec4A&>(velocity);
    }

    return moved;
}


/** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
void FieldAnimatedActor::update()
{
    FieldActor::update();

    if (idle_commands)
    {
        idle_commands->update_nodes();
    }

    if (motion_list)
    {
        motion_list->select_animation();
    }

    s32 key = saved_motion.key;

    if (key != -1)
    {
        resume_saved_motion(this, key);
    }
}

FieldAnimatedActor::~FieldAnimatedActor()
{
    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
}

/** @brief Start with no motion list and set FIELD_TYPE_ANIMATED. */
FieldAnimatedActor::FieldAnimatedActor()
{
    motion_list = 0;
    idle_commands = 0;
    speed = 0.0f;
    coast_speed = 0;
    root_rotation = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    key_table = g_default_key_table;
    move_state = 0;
    root_entry = 0;
    uses_alternate_idle = 0;
    motions_pending = 1;
    base_motions_loaded = 0;
    motion_options = 0;
    next_load_index = 0;
    saved_motion_flags = 0x100;

    if (!idle_commands)
    {
        idle_commands = new (329, D_3351A0) FieldIdleCommandList;

        if (!idle_commands)
        {
            func_115C20(332, D_3351A0, 0xA086, 0, 0, 0, 0);
        }
        else
        {
            idle_commands->actor = this;
        }
    }

    set_type_bits(FIELD_TYPE_ANIMATED);
}

/**
 * @brief Run the base reload, then mark the actor started with its reload state cleared.
 * @return Zero when the base reload fails, otherwise one.
 */
s32 FieldAnimatedActor::reload()
{
    if (!FieldActor::reload())
    {
        return 0;
    }

    motions_pending = 1;
    next_load_index = 0;
    return 1;
}
