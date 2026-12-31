#include "include_asm.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"

extern const char g_encount_format[];

extern const char g_sce_battle_cpp_name[];

/**
 * @brief Clear every temporary flag (script keys 0x5000 and up).
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::clear_temporary_flags(u32 count)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
    memset(values->temporary_flags, 0, sizeof(values->temporary_flags));
    return 1;
}

/**
 * @brief Set temporary flag 0x5000 plus the next word to the following word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_temporary_flag(u32 count)
{
    const u32* operand = current++;
    write_script_variable(*operand + SCRIPT_KEY_TEMPORARY_FLAGS, *current);
    return 1;
}

/**
 * @brief Combine a temporary flag's truth value into the script result, like combine_variable_truth for key 0x5000
 *        plus the low halfword.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::combine_temporary_flag_truth(u32 count)
{
    u32 command = *current;
    u32 value = read_script_variable(this, (command & 0xFFFF) + SCRIPT_KEY_TEMPORARY_FLAGS);

    if (command & 0x40000)
    {
        value = (u8)!value;
    }

    switch (command & 0x30000)
    {
    case 0:
        result = value;
        break;
    case 0x10000:
        result &= value;
        break;
    case 0x20000:
        result |= value;
        break;
    }

    return 1;
}

/**
 * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
 * @param count Number of operand words; with fewer than six the second angle copies the first.
 * @return Always one.
 */
s32 FieldDisplayScript::read_camera_setup(u32 count)
{
    ResidentScriptedBattle* setup = &g_field_context_ref->context->scripted_battle;
    setup->resource_index = *current++;
    setup->player_x = (s32)*current++;
    setup->player_y = (s32)*current++;
    setup->player_z = (s32)*current++;
    setup->camera_degrees = *current++;

    if (count > 5)
    {
        setup->player_degrees = *current;
    }
    else
    {
        setup->player_degrees = setup->camera_degrees;
    }

    return 1;
}

/**
 * @brief Set or clear the battle option bits in the next word, as the following word's bit 0 says.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_battle_options(u32 count)
{
    const u32* operand = current++;
    u32 mask = *operand;
    u32 enabled = (*current & 1) != 0;

    if (enabled)
    {
        g_field_context_ref->context->battle_options |= mask;
    }
    else
    {
        g_field_context_ref->context->battle_options &= ~mask;
    }

    return 1;
}

/**
 * @brief Set the music that plays after the scripted battle from the next word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_after_battle_music(u32 count)
{
    g_field_context_ref->context->scripted_battle.music = *current;
    return 1;
}

/**
 * @brief Set the field's battle music from the next word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_battle_music(u32 count)
{
    g_field_context_ref->context->battle_music = *current;
    return 1;
}

// TODO: The definition takes area as a full word (it's compared without a mask), but this caller only matches if it
// sees u16, so I think the two units saw different declarations.
void preload_battle_resources(FieldLoader* loader, u32 id, u16 area, u8 formation, s8 tutorial_id);

/**
 * @brief Preload a battle's files; the operands name the battle, its area, its formation and its tutorial.
 * @param count Number of operand words; the second one is optional.
 * @return Always one.
 */
s32 FieldDisplayScript::preload_battle(u32 count)
{
    u32 id = *current & 0xFFFF;

    if (id == 0xFFFF)
    {
        s32 slot = g_field_context_ref->context->script->variables[SCRIPT_VAR_SELECTED_SLOT];
        FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
        id = values->variables[slot];
    }

    u32 area = (u16)(*current++ >> 16);

    if ((u16)area == 0xFFFF || (u16)area == 1)
    {
        area = (u16)g_field_context_ref->context->battle_area;
    }

    u8 formation = 0;
    s8 tutorial_id = -1;

    if (count > 1)
    {
        u32 word = *current;
        formation = word;

        if (word & 0x10000)
        {
            tutorial_id = (u8)(word >> 8);
        }
    }

    preload_battle_resources(g_field_context_ref->context->loader, id, area, formation, tutorial_id);
    return 1;
}

/**
 * @brief Set the battle area that encounters use when the script passes no area.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldDisplayScript::set_battle_area(u32 count)
{
    g_field_context_ref->context->battle_area = *current;
    return 1;
}

/**
 * @brief Clear a vector.
 * @param vector Vector to clear.
 * @return The vector.
 */
static inline const LibVector4* script_origin(LibVector4* vector)
{
    set_vector(vector, 0.0f, 0.0f, 0.0f, 0.0f);
    return vector;
}

/**
 * @brief Read the operand count of the script's current command.
 * @param script Script to read.
 * @return Operand count byte of the current command word.
 */
static inline u32 command_operand_count(const FieldScript* script)
{
    return reinterpret_cast<const u8*>(script->script_data)[0x20 + script->instruction_index * 4];
}

/**
 * @brief Start an encounter: read the battle id, area, formation and flags, roll the ambush flags from which way the
 *        script's owner and the player face each other, then queue the battle and record the owner's group.
 * @param count Number of operand words; a second word supplies the flags and the formation.
 * @return Always zero.
 */
s32 FieldDisplayScript::start_encounter(u32 count)
{
    if (g_field_context_ref->context->debug_state->is_fast_forwarding())
    {
        return 1;
    }

    FieldScript* script = this;
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, RESIDENT_ENTRY_RUNTIME_VALUES);
    u32 word = *current;
    u32 id = word & 0xFFFF;
    u32 area = (u16)(word >> 16);

    if (id == 0xFFFF)
    {
        id = values->variables[g_field_context_ref->context->script->variables[SCRIPT_VAR_SELECTED_SLOT]];
    }

    if ((u16)area == 0xFFFF || (u16)area == 1)
    {
        area = (u16)g_field_context_ref->context->battle_area;
    }

    u8 formation = 0;
    u32 flags = 0;

    if (count > 1)
    {
        current++;
        u32 operand = *current;
        flags = operand & 0xFFFFFF;
        formation = operand >> 24;
    }

    printf(g_encount_format, (u16)area, id, formation);
    script->instruction_index += command_operand_count(script) + 1;

    if ((flags & 0xFF) == 0xFF)
    {
        FieldObject* owner =
            reinterpret_cast<FieldObject*>(reinterpret_cast<FieldScriptContext*>(this)->find_owner());
        flags &= ~0xFF;

        if (owner)
        {
            FieldObject* player = g_field_context_ref->context->player;
            LibMatrix44Value inverse;
            LibVector4 local;
            vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(player->transform)->base_transform);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&inverse);
            const FieldVec4A* owner_position = &owner->position;
            lib_transform_vector(&inverse, owner_position, &local);
            s32 roll = resident_random_range(0, 100);

            if (local.z < 0.0f)
            {
                switch (roll)
                {
                case 0 ... 50:
                    flags |= BATTLE_ENCOUNTER_REAR_ATTACK;
                    break;
                case 51 ... 75:
                    flags |= BATTLE_ENCOUNTER_AMBUSH;
                    break;
                default:
                    flags |= BATTLE_ENCOUNTER_SURROUNDED;
                    break;
                }
            }
            else if (g_field_context_ref->context->battle_options & BATTLE_OPTION_IN_THE_DARK)
            {
                if (!test_script_flag(g_field_context_ref->context->script, 0x4C2))
                {
                    flags |= BATTLE_ENCOUNTER_SURROUNDED;
                }
            }
            else
            {
                vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(owner->transform)->base_transform);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(&inverse);
                lib_transform_vector(&inverse, &player->position, &local);

                if (!(local.z < 0.0f))
                {
                    switch (roll)
                    {
                    case 0 ... 7:
                        flags |= BATTLE_ENCOUNTER_AMBUSH;
                        break;
                    case 8 ... 15:
                        flags |= BATTLE_ENCOUNTER_SURROUNDED;
                        break;
                    }
                }
            }
        }
    }

    LibVector4 origin;
    FieldBattleStart* battle = new (115, g_sce_battle_cpp_name) FieldBattleStart(script_origin(&origin), id, formation, (u16)area, flags);

    if (!battle)
    {
        debug_report_error(118, g_sce_battle_cpp_name, 0xA0F0, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_update_list->append_node(battle, -1);
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(table, RESIDENT_ENTRY_SAVED_FIELD));
    FieldObject* found = reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (found && (found->type_flags & FIELD_TYPE_ENEMY) && reinterpret_cast<FieldEnemyActor*>(found)->battle_flag != -1)
    {
        saved->enemy_battle_flag = reinterpret_cast<FieldEnemyActor*>(found)->battle_flag;
    }
    else
    {
        saved->enemy_battle_flag = -1;
    }

    delay = 1.0f;
    return 0;
}
