#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"

/** Partial record with a relative next offset and a trailing word discriminator. */
typedef struct FieldRelativeRecord18
{
    u32 unk00;
    u8 unk04[8];
    u32 unk0c;
    u8 unk10[8];
    u32 unk18;
} FieldRelativeRecord18;

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for the hidden layout.
 */
static inline u32 map_colour(const FieldMapWindow* map, s32 highlighted)
{
    u32 colour;

    switch (map->drawn_layout)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    case FIELD_MAP_LAYOUT_FULL:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return colour;
}

s32 func_00262000(const void* source)
{
    const FieldRelativeRecord18* record = (const FieldRelativeRecord18*)source;

    for (;;)
    {
        if (record->unk00 == 0x53414648)
        {
            break;
        }

        record = record->unk0c == 0 ? 0 : (const FieldRelativeRecord18*)((const u8*)record + record->unk0c);

        if (record == 0)
        {
            return 0;
        }
    }

    return record->unk18 == 8;
}

void func_00262060(FieldPointerReset66* object)
{
    object->unk14 = 0;
    object->unk18 = 0;
    object->unk66_1 = 0;
    object->unk10 = 0;
}

/** @brief Move the animation to its last frame and clear the target's pose deltas. */
void FieldMotionNode::jump_to_last_frame()
{
    if (animation)
    {
        frame = animation->length - 1.0f;
        lib_animation_apply_frame(animation, frame, 0);
        LibAnimationTarget* state = animation_target;
        state->has_translation = 0;
        state->has_orientation = 0;
        state->has_scale = 0;
        clear_vector(&state->translation_delta);
        state->translation_delta.w = 1.0f;
        clear_vector(&state->orientation_delta);
        state->orientation_delta.w = 1.0f;
        clear_vector(&state->scale_delta);
        state->scale_delta.w = 1.0f;
        LibVector4 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        origin.w = 1.0f;
        copy_vector(&animation_target->channel_translation, &origin);
        LibVector4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        copy_vector(&animation_target->channel_rotation, &zero);
        copy_vector(&animation_target->channel_scale, &origin);
    }
    else
    {
        frame = 0.0f;
    }
}

/**
 * @brief Evaluate the attached channel at the current frame.
 * @return Evaluated value, or zero when no channel is attached.
 */
float FieldMotionNode::evaluate_channel()
{
    if (channel)
    {
        float value;
        channel->evaluate(frame, &value);
        return value;
    }

    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_002621B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_002623D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_00262AA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_00262CF0);

FieldMotionNode::FieldMotionNode()
{
    animation = 0;
    animation_target = 0;
    callback = 0;
    root_bone = 0;
    largest_mesh = 0;
    channel = 0;
    key = -1;
    frame = 0.0f;
    play_state = 2;
    root_motion.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    unk64 = 0;
    speed = 1.0f;
    end_frame = -1.0f;
    start_frame = 0.0f;
    loop_count = -1;
    flags.repeat = 0;
    flags.owns_animation = 0;
    flags.reverse = 0;
    flags.channels_bound = 0;
    flags.bit4 = 0;
    flags.completed = 0;
    flags.frame_applied = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_00262FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_002630E0);

FieldKeyedListElement54* func_00263230(FieldKeyedFloatState98* object, u32 key)
{
    FieldResourceListNode* node = &object->link;

    for (;;)
    {
        node = node->next;

        if (&object->link == node)
        {
            break;
        }

        if (key == ((FieldKeyedListElement54*)node)->unk54)
        {
            return (FieldKeyedListElement54*)node;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/keyed_animation", func_00263280);

void func_00263B20(FieldKeyedFloatState98* object, u32 key, u16 flags, float first, float second, float third, float fourth, float fifth)
{
    object->unkac = 300.0f;
    object->unk98 = key;
    object->unk9c = first;
    object->unka0 = second;
    object->unka8 = third;
    object->unkb0 = fourth;
    object->unkb8 = 2;
    object->unkb4 = (object->unkb4 & ~0xFF) | flags;
    object->unka4 = fifth;
}
