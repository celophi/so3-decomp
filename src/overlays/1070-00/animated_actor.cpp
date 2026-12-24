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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_0026F7A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_0026F8E0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_0026FBF0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_00270040);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_00270400);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/animated_actor", func_00270F50);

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
