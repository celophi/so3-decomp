#include "include_asm.h"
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
#include "overlays/1067-00/light_actor.h"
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
#include "overlays/1067-00/menu_resources.h"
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
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/animated_actor.h"

extern const char g_sce_system_cpp_name[];

/** One script operand: the raw word, a signed or floating-point value, or the address of one. */
union FieldScriptOperand
{
    u32 word;
    s32 value;
    float number;
    float* address;
};

/**
 * @brief Sign a contract with the inventor in the next script word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::sign_inventor(u32 count)
{
    script_set_inventor_contract(*current, LIB_INVENTOR_SIGNED);
    return 1;
}

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 script_settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record, (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Store the settings' sealed flag, plus two when widescreen is on, masked by the next word if any, as the script
 * result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_sealed_flag(u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    result = script_settings_sealed_flag(settings);
    result |= settings->widescreen ? 2 : 0;

    if (count)
    {
        result &= *current;
    }

    return 1;
}

/**
 * @brief Put a key at the front of the recent key list unless it's already listed, dropping the oldest.
 * @param section Resident entry 4.
 * @param key Key to add.
 */
static inline void script_add_recent_key(FieldRuntimeValues* section, s16 key)
{
    for (s32 i = 0; i < 20; i++)
    {
        if (section->new_terms[i] == key)
        {
            return;
        }
    }

    for (s32 i = 19; i > 0; i--)
    {
        section->new_terms[i] = section->new_terms[i - 1];
    }

    section->new_terms[0] = key;
}

/**
 * @brief Add each script key that isn't set yet to the recent key list.
 * @param count Number of command operand words, one key each.
 * @return Always 1.
 */
s32 FieldScript::add_recent_keys(u32 count)
{
    for (u32 i = 0; i < count; i++, current++)
    {
        if (!test_script_flag(this, *current))
        {
            FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
            script_add_recent_key(section, *current);
        }
    }

    return 1;
}

/**
 * @brief Store the input system's elapsed seconds as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_elapsed_seconds(u32 count)
{
    result = resident_input_get_seconds(g_input_system);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_random_value(u32 count)
{
    s32 low = *current++;
    result = resident_random_range(low, *current);
    return 1;
}

/**
 * @brief Combine a script variable's truth value into the script result.
 *
 * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
 * 0x30000 select store, and or or.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::combine_variable_truth(u32 count)
{
    u32 word = *current;
    u32 value = read_script_variable(this, (u16)word + 0x2000);

    if (word & 0x40000)
    {
        value = (u8)!value;
    }

    switch (word & 0x30000)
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
 * @brief Set script variable 0x2000 plus the next word to the following word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::set_variable(u32 count)
{
    s32 key = *current++;
    write_script_variable(key + 0x2000, *current);
    return 1;
}

/**
 * @brief Pop the operands of the next script word's operator and push its result.
 *
 * Each operand is a value under a flag word: bit 0 marks a float, bit 31 an unsigned integer and bit 30 a value
 * rather than a variable key. Assignment, increment and decrement store to the left operand's variable instead.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::evaluate_operator(u32 count)
{
    FieldScript* state = this;
    FieldScriptOperand right_word;
    FieldScriptOperand left_word;
    float left;
    float right;
    u32 operation = *current;
    u32 left_flags;
    u32 key;

    if (operation != 15 && operation != 16 && operation != 19 && operation != 20)
    {
        key = state->stack[256 - state->stack_depth].word;
        state->stack_depth--;
        right_word.word = state->stack[256 - state->stack_depth].word;
        state->stack_depth--;

        if (!(key & 0x40000000))
        {
            right_word.word = read_script_variable(this, right_word.word);
        }

        if (key & 1)
        {
            right = right_word.number;
        }
        else if (key & 0x80000000)
        {
            right = (float)right_word.word;
        }
        else
        {
            right = (float)right_word.value;
        }
    }

    left_flags = state->stack[256 - state->stack_depth].word;
    state->stack_depth--;
    key = state->stack[256 - state->stack_depth].word;
    state->stack_depth--;

    if (operation != 17)
    {
        if (!(left_flags & 0x40000000))
        {
            left_word.word = read_script_variable(this, key);
        }
        else
        {
            left_word.word = key;
        }

        if (left_flags & 1)
        {
            left = left_word.number;
        }
        else if (left_flags & 0x80000000)
        {
            left = (float)left_word.word;
        }
        else
        {
            left = (float)left_word.value;
        }
    }

    switch (operation)
    {
    case 0:
        left += right;
        break;
    case 1:
        left -= right;
        break;
    case 2:
        left *= right;
        break;
    case 3:
        left /= right;
        break;
    case 4:
        left = (float)(u32)(left > right);
        break;
    case 5:
        left = (float)(u32)(left < right);
        break;
    case 6:
        left = (float)(u32)(left >= right);
        break;
    case 7:
        left = (float)(u32)(left <= right);
        break;
    case 8:
        left = (float)(u32)(left == right);
        break;
    case 9:
        left = (float)(u32)(left != right);
        break;
    case 10:
        left = (float)((u32)left & (u32)right);
        break;
    case 11:
        left = (float)((u32)left | (u32)right);
        break;
    case 12:
        left = (float)((u32)left ^ (u32)right);
        break;
    case 13:
        left = (float)(u32)((u32)left && (u32)right);
        break;
    case 14:
        left = (float)(u32)((u32)left || (u32)right);
        break;
    case 15:
        left = (float)(u32) !(u32)left;
        break;
    case 16:
        left = (float)~(u32)left;
        break;
    case 18:
        left = ee_sqrt_in_place(left);
        break;
    case 17:
        write_script_variable(key, right_word.word);
        return 1;
    case 19:
        left += 1.0f;

        if (left_flags & 1)
        {
            *right_word.address = left;
        }
        else
        {
            right_word.word = (u32)left;
        }

        write_script_variable(key, right_word.word);
        return 1;
    case 20:
        left -= 1.0f;

        if (left_flags & 1)
        {
            *right_word.address = left;
        }
        else
        {
            right_word.word = (u32)left;
        }

        write_script_variable(key, right_word.word);
        return 1;
    }

    state->stack_depth++;

    if (left_flags & 1)
    {
        FieldScriptStackWord& entry = state->stack[256 - state->stack_depth];
        entry.number = left;
    }
    else
    {
        state->stack[256 - state->stack_depth].word = (u32)left;
    }

    state->stack_depth++;
    state->stack[256 - state->stack_depth].word = left_flags | 0x40000000;
    return 1;
}

/**
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 FieldScript::push_tagged_pair(u32 count)
{
    stack_depth++;
    const u32* operand = current++;
    stack[256 - stack_depth].word = *operand;
    stack_depth++;
    stack[256 - stack_depth].word = *current | 0x40000000;
    return 1;
}

/**
 * @brief Push the current script word and the next one onto the script stack.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 FieldScript::push_pair(u32 count)
{
    stack_depth++;
    const u32* operand = current++;
    stack[256 - stack_depth].word = *operand;
    stack_depth++;
    stack[256 - stack_depth].word = *current;
    return 1;
}

/**
 * @brief Push the instruction index, event word and number, then jump to a script offset with a new event packet.
 * @param offset Script byte offset.
 * @param packet Packed event value; a high half of 0xFFFF keeps the current event's high half.
 */
void FieldScript::select_packet(u32 offset, u32 packet)
{
    FieldScriptStackWord* top = &stack[256];

    stack_depth++;
    stack[256 - stack_depth].word = instruction_index;
    stack_depth++;
    stack[256 - stack_depth].word = active_packet;
    stack_depth++;
    (top - stack_depth)->number = delay;
    previous_instruction_index = instruction_index;
    instruction_index = (offset - 0x20) >> 2;

    if (((packet >> 16) & 0xFFFF) == 0xFFFF)
    {
        active_packet = (active_packet & 0xFFFF0000) | (packet & 0xFFFF);
    }
    else
    {
        active_packet = packet;
    }

    delay = 0.0f;
}

/**
 * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 FieldScript::jump_on_guard(u32 count)
{
    FieldScript* script = this;
    u32 set_packet = *current++ << 8;
    u32 set_offset = *current++;
    u32 clear_packet = *current++ << 8;
    u32 clear_offset = *current;

    script->instruction_index += count + 1;

    if (result)
    {
        if (set_offset)
        {
            script->select_packet(set_offset, set_packet);
        }
    }
    else if (clear_offset)
    {
        script->select_packet(clear_offset, clear_packet);
    }

    return 0;
}

/**
 * @brief Jump to a script target, skipping the command's operands.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 FieldScript::jump(u32 count)
{
    FieldScript* script = this;
    u32 packet = *current++;
    u32 offset = *current;

    script->instruction_index += count + 1;
    script->select_packet(offset, packet << 8);
    return 0;
}

/**
 * @brief Continue the script at the instruction index in the next word.
 * @param count Number of command operand words.
 * @return Always 0.
 */
s32 FieldScript::jump_to_instruction(u32 count)
{
    instruction_index = *current;
    return 0;
}

/**
 * @brief Continue the script at the instruction index in the next word when the script result is set.
 * @param count Number of command operand words.
 * @return Zero after jumping, otherwise one.
 */
s32 FieldScript::jump_to_instruction_if_result(u32 count)
{
    if (result != 0)
    {
        instruction_index = *current;
        return 0;
    }

    return 1;
}

/**
 * @brief Return from a script call: pop the delay, the active packet and the instruction index that select_packet
 *        pushed.
 * @param count Number of command operand words.
 * @return Always 0.
 */
s32 FieldScript::pop_call_frame(u32 count)
{
    if (!stack_depth)
    {
        debug_report_error(32, g_sce_system_cpp_name, 0xA02E, 0, 0, 0, 0);
        delay = 1.0f;
        return 0;
    }

    FieldScriptStackWord* top = &stack[256];
    delay = (top - stack_depth)->number;
    stack_depth--;
    active_packet = stack[256 - stack_depth].word;
    stack_depth--;
    instruction_index = stack[256 - stack_depth].word;
    stack_depth--;
    return 0;
}

/**
 * @brief Wait the number of frames in the next word before the next command.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::wait_frames(u32 count)
{
    delay = (float)*current;
    return 1;
}

/**
 * @brief Stop the script on this command; it runs again every frame without advancing.
 * @param count Number of command operand words.
 * @return Always 0.
 */
s32 FieldScript::halt(u32 count)
{
    halted = 1;
    delay = 1.0f;
    return 0;
}
