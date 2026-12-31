#include "include_asm.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/input.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "overlays/1067-00/field_runtime.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/player_actor.h"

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

/** One script operand: the raw word, a signed or floating-point value, or the address of one. */
union FieldScriptOperand
{
    u32 word;
    s32 value;
    float number;
    float* address;
};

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

// TODO: The definition takes area as a full word (it's compared without a mask), but this caller only matches if it
// sees u16, so I think the two units saw different declarations.
void preload_battle_resources(FieldLoader* loader, u32 id, u16 area, u8 formation, s8 tutorial_id);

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
 * @brief Read the operand count of the script's current command.
 * @param script Script to read.
 * @return Operand count byte of the current command word.
 */
static inline u32 command_operand_count(const FieldScript* script)
{
    return reinterpret_cast<const u8*>(script->script_data)[0x20 + script->instruction_index * 4];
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
 * @brief Start an encounter: read the battle id, area, formation and flags, roll the ambush flags from which way the
 *        script's owner and the player face each other, then queue the battle and record the owner's group.
 * @param count Number of operand words; a second word supplies the flags and the formation.
 * @return Always zero.
 */
s32 FieldDisplayScript::start_encounter(u32 count)
{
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

    if (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_2)
    {
        flags |= BATTLE_FLAG_GUARD_ENEMIES_2;
    }

    if (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_1)
    {
        flags |= BATTLE_FLAG_GUARD_ENEMIES_1;
    }

    if (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_3)
    {
        flags |= BATTLE_FLAG_GUARD_ENEMIES_3;
    }

    if (g_field_context_ref->context->battle_options & BATTLE_OPTION_GUARD_ENEMIES_0)
    {
        flags |= BATTLE_FLAG_GUARD_ENEMIES_0;
    }

    LibVector4 origin;
    FieldBattleStart* battle = new (0) FieldBattleStart(script_origin(&origin), id, formation, (u16)area, flags);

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
