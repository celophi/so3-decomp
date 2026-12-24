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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_look_at", func_0028BB60);

/**
 * @brief Apply a packed mode, flags, and three floats to the look-at helper.
 * @param index Selected index, or -1.
 * @param mode Mode byte; a low nibble of 0xF only replaces the high nibble.
 * @param flags Flag byte; a change in bit 0 clears the vector at offset 0x20.
 * @param x First float.
 * @param y Second float.
 * @param z Third float.
 */
void FieldLookAtState::apply_look_at_settings(s32 index, u8 mode, u8 flags, float x, float y, float z)
{
    if ((this->flags & 1) != (flags & 1))
    {
        look_angles.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    }

    if ((mode & 0xF) != 0xF)
    {
        this->mode = mode;

        if (index >= 0)
        {
            this->index = index;
        }
    }
    else
    {
        this->mode = (this->mode & 0xF) | (mode & 0xF0);
    }

    this->flags = flags;
    max_distance = x;
    gesture_time = 0;
    gesture_angle = 0;
    turn_speed = y;
    gesture_speed = z;
    tracking = 0;
    nod_rising = 0;
    nod_falling = 0;
}

extern const char g_look_neck_bone_name[];

extern const char g_look_spine_bone_name[];

extern const char g_look_head_bone_name[];

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void FieldLookAtState::bind_to_actor(FieldAnimatedActor* actor)
{
    target_object = 0;
    this->actor = actor;
    LibEntryManager* entries = static_cast<LibEntryManager*>(this->actor->scene);
    head = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_head_bone_name));
    spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_spine_bone_name));

    if (!spine)
    {
        spine = static_cast<FieldExtraMatrixTransform*>(lib_find_named_entry(entries, g_look_neck_bone_name));
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/actor_look_at", func_0028C990);

/**
 * @brief Set the state's mode and rates.
 * @param rate Rate, or zero for one.
 * @param target Target value.
 * @param mode New mode byte.
 */
void FieldFaceBlendState::set_mode_and_rates(float rate, float target, s32 mode)
{
    blink_rate = rate == 0.0f ? 1.0f : rate;
    eyelid_goal = target;

    if (this->mode == 9)
    {
        blink_timer = -eyelid_weight;
    }

    if (this->mode != 9 || mode != 8)
    {
        if (mode == 0 || mode >= 8)
        {
            blink_timer = 0.0f;
        }
    }

    this->mode = mode;
}

enum
{
    EYE_CELLS_PER_ROW = 3
};

/**
 * @brief Store a sub-target's whole-number offset.
 * @param target Sub-target to update.
 * @param x Horizontal offset.
 * @param y Vertical offset.
 */
static inline void field_set_offset(LibTextureScrollChannel* target, s32 x, s32 y)
{
    target->x_offset = x;
    target->y_offset = y;
}

/**
 * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
 * child, run the blink weight and pick the eye cell.
 */
void FieldFaceBlendState::advance_frame()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (coordinates[i].w > 0.0f)
        {
            coordinates[i].w -= g_frame_ticks;

            if (coordinates[i].w <= 0.0f)
            {
                coordinates[i].w = 0.0f;
                coordinates[i].x = coordinate_rates[i].z;
                coordinates[i].y = coordinate_rates[i].w;
            }
            else
            {
                coordinates[i].x += coordinate_rates[i].x * g_frame_ticks;
                coordinates[i].y += coordinate_rates[i].y * g_frame_ticks;
            }
        }

        if (coordinates[i].x == 0.0f && coordinates[i].y == 0.0f)
        {
            continue;
        }

        if (this->model)
        {
            float x = coordinates[i].x;
            LibModel* model = this->model;

            if (i)
            {
                model->uv_offsets[4] = x;
            }
            else
            {
                model->uv_offsets[2] = x;
            }

            float y = coordinates[i].y;
            model = this->model;

            if (i)
            {
                model->uv_offsets[5] = y;
            }
            else
            {
                model->uv_offsets[3] = y;
            }
        }
        else if (offset_node)
        {
            if (i == 0)
            {
                FieldFaceOffsetNode* target = offset_node;
                target->offset = coordinates[i];

                if (target->offset.x != 0.0f || target->offset.y != 0.0f)
                {
                    if (target->hide_state == 0)
                    {
                        if (target->shown != 1 && target->object)
                        {
                            target->object->keep_unloaded = 1;
                        }

                        target->shown = 1;
                        target->hide_state = 0;
                    }
                }
                else if (target->shown)
                {
                    target->hide_state = 2;
                }
            }
        }
        else
        {
            if (second_pair_target && i == 0)
            {
                field_set_offset(second_pair_target, coordinates[i].x, coordinates[i].y);
            }

            if (first_pair_target && i == 1)
            {
                field_set_offset(first_pair_target, coordinates[i].x, coordinates[i].y);
            }
        }
    }

    LibImageSequenceChannel* child = this->child;

    if (child && value && value < child->sequence->entry_count)
    {
        child->frame = value;
    }

    if (morph && mode != 10)
    {
        if (blink_timer < 0.0f)
        {
            float weight;
            blink_timer -= blink_rate * (20.0f * g_frame_ticks);

            if (blink_timer <= -200.0f)
            {
                lib_morph_target_set_weight(morph, 0.0f);
                blink_timer = resident_random_range((8 - mode) * 10 + 5, (mode - 8) * 200 + 60);
            }
            else
            {
                if (mode == EYE_MODE_MANUAL)
                {
                    blink_timer = -100.0f;
                    weight = eyelid_weight;

                    if (weight < eyelid_goal)
                    {
                        weight += blink_rate * (20.0f * g_frame_ticks);

                        if (weight > eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                    else if (weight > eyelid_goal)
                    {
                        weight -= blink_rate * (20.0f * g_frame_ticks);

                        if (weight < eyelid_goal)
                        {
                            weight = eyelid_goal;
                        }
                    }
                }
                else if (blink_timer > -100.0f)
                {
                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 100.0f - -1.0f * blink_timer;
                    }
                    else
                    {
                        weight = -1.0f * blink_timer;
                    }
                }
                else
                {
                    if (mode == EYE_MODE_CLOSED || mode == EYE_MODE_OPEN)
                    {
                        blink_timer = -100.0f;
                    }

                    if (mode == EYE_MODE_OPEN)
                    {
                        weight = 0.0f;
                    }
                    else
                    {
                        weight = 200.0f + blink_timer;
                    }
                }

                lib_morph_target_set_weight(morph, weight);
                eyelid_weight = weight;
            }
        }
        else
        {
            blink_timer -= g_frame_ticks;
        }
    }

    if (cells)
    {
        const LibImageSequenceHeader* sequence = cells->sequence;
        u8 cell;

        switch (mode)
        {
        case EYE_MODE_OPEN:
            cell = eye_row * EYE_CELLS_PER_ROW;
            break;

        case EYE_MODE_CLOSED:
            cell = eye_row * EYE_CELLS_PER_ROW + 2;
            break;

        case EYE_MODE_MANUAL:
            cell = eyelid_goal;

            if (cell >= 3)
            {
                cell = 2;
            }

            break;

        default:
            if (blink_timer > 0.0f)
            {
                blink_timer -= g_frame_ticks;

                if (blink_timer <= 0.0f)
                {
                    blink_timer = 0.0f;
                }

                blink_frame = 0;
            }
            else if (blink_timer > -100.0f)
            {
                blink_frame++;

                if (blink_frame >= 3)
                {
                    blink_frame--;
                    blink_timer = -100.0f;
                }
            }
            else
            {
                blink_frame--;

                if (blink_frame == 0)
                {
                    blink_timer = resident_random_range((8 - mode) * 10 + 5, (8 - mode) * 200 + 60);
                }
            }

            cell = eye_row * EYE_CELLS_PER_ROW + blink_frame;

            if (cell >= sequence->entry_count)
            {
                cell = 0;
            }

            break;
        }

        cells->frame = cell;
    }
}

/**
 * @brief Construct the blend state for an actor.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldFaceBlendState* FieldFaceBlendState::init_for_actor(FieldAnimatedActor* actor)
{
    this->actor = actor;
    morph = 0;
    cells = 0;
    offset_node = 0;
    model = 0;
    second_pair_target = 0;
    first_pair_target = 0;
    child = 0;
    blink_rate = 1.0f;
    blink_timer = -200.0f;
    eyelid_goal = 0.0f;
    mode = 4;
    blink_frame = 0;
    eye_channel_kind = 0;
    eye_row = 0;

    for (s32 i = 0; i < 2; i++)
    {
        coordinates[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        coordinate_rates[i] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return this;
}
