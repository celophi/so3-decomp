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

/**
 * @brief Store the input system's elapsed seconds as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::store_elapsed_seconds(u32 count)
{
    result = resident_input_get_seconds(g_input_system);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::store_random_value(u32 count)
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
s32 FieldScriptCommandState::combine_variable_truth(u32 count)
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
s32 FieldScriptCommandState::set_variable(u32 count)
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
s32 FieldScriptCommandState::evaluate_operator(u32 count)
{
    FieldScript* state = reinterpret_cast<FieldScript*>(this);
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

// TODO: The definition takes level as a full word (it's compared without a mask), but this caller only matches if it
// sees u16, so I think the two units saw different declarations.
void preload_battle_resources(ResidentContextLoader* loader, u32 id, u16 level, u8 mode, s8 offset);

typedef struct FieldScriptWord18
{
    u8 unk00[0x14];
    float delay;
    u32 instruction_index;
    s32 depth;
    FieldScriptStackWord stack[256];
    u32 active_packet;
    u32 result;
    u8 unk428[0x120];
    const u32* current;
    u8 unk54c[0x51];
    u8 halted : 1;
    u8 unk59d_rest : 7;
} FieldScriptWord18;

/**
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 FieldScriptCommandState::push_tagged_pair(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    state->depth++;
    const u32* operand = state->current++;
    state->stack[256 - state->depth].word = *operand;
    state->depth++;
    state->stack[256 - state->depth].word = *state->current | 0x40000000;
    return 1;
}

/**
 * @brief Push the current script word and the next one onto the script stack.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 FieldScriptCommandState::push_pair(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    state->depth++;
    const u32* operand = state->current++;
    state->stack[256 - state->depth].word = *operand;
    state->depth++;
    state->stack[256 - state->depth].word = *state->current;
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
s32 FieldScriptCommandState::jump_on_guard(u32 count)
{
    FieldScript* script = reinterpret_cast<FieldScript*>(this);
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
s32 FieldScriptCommandState::jump(u32 count)
{
    FieldScript* script = reinterpret_cast<FieldScript*>(this);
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
s32 FieldScriptCommandState::jump_to_instruction(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    state->instruction_index = *state->current;
    return 0;
}

/**
 * @brief Continue the script at the instruction index in the next word when the script result is set.
 * @param count Number of command operand words.
 * @return Zero after jumping, otherwise one.
 */
s32 FieldScriptCommandState::jump_to_instruction_if_result(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;

    if (state->result != 0)
    {
        state->instruction_index = *state->current;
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
s32 FieldScriptCommandState::pop_call_frame(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    FieldScriptStackWord* top = &state->stack[256];
    state->delay = (top - state->depth)->number;
    state->depth--;
    state->active_packet = state->stack[256 - state->depth].word;
    state->depth--;
    state->instruction_index = state->stack[256 - state->depth].word;
    state->depth--;
    return 0;
}

/**
 * @brief Wait the number of frames in the next word before the next command.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::wait_frames(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    state->delay = (float)*state->current;
    return 1;
}

/**
 * @brief Stop the script on this command; it runs again every frame without advancing.
 * @param count Number of command operand words.
 * @return Always 0.
 */
s32 FieldScriptCommandState::halt(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    state->halted = 1;
    state->delay = 1.0f;
    return 0;
}

/**
 * @brief Clear all of the second flag set (script keys 0x5000 and up).
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::clear_second_flags(u32 count)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    memset_guess(values->flags_5000, 0, sizeof(values->flags_5000));
    return 1;
}

/**
 * @brief Set second flag 0x5000 plus the next word to the following word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::set_second_flag(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    const u32* operand = state->current++;
    write_script_variable(*operand + 0x5000, *state->current);
    return 1;
}

/**
 * @brief Combine a second flag's truth value into the script result, like combine_variable_truth for key 0x5000
 *        plus the low halfword.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::combine_second_flag_truth(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    u32 command = *state->current;
    u32 value = read_script_variable(this, (command & 0xFFFF) + 0x5000);

    if (command & 0x40000)
    {
        value = (u8)!value;
    }

    switch (command & 0x30000)
    {
    case 0:
        state->result = value;
        break;
    case 0x10000:
        state->result &= value;
        break;
    case 0x20000:
        state->result |= value;
        break;
    }

    return 1;
}

/**
 * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
 * @param count Number of operand words; with fewer than six the second angle copies the first.
 * @return Always one.
 */
s32 FieldScriptCommandState::read_camera_setup(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    ResidentScriptedBattle* setup = &g_field_context_ref->context->scripted_battle;
    setup->resource_index = *state->current++;
    setup->player_x = (s32)*state->current++;
    setup->player_y = (s32)*state->current++;
    setup->player_z = (s32)*state->current++;
    setup->camera_degrees = *state->current++;

    if (count > 5)
    {
        setup->player_degrees = *state->current;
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
s32 FieldScriptCommandState::set_battle_options(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    const u32* operand = state->current++;
    u32 mask = *operand;
    u32 enabled = (*state->current & 1) != 0;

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
 * @brief Set the scripted battle's music from the next word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::set_scripted_battle_music(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    g_field_context_ref->context->scripted_battle.music = *state->current;
    return 1;
}

/**
 * @brief Set the field's battle music from the next word.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::set_battle_music(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    g_field_context_ref->context->battle_music = *state->current;
    return 1;
}

/**
 * @brief Read a resource id, a level and an optional mode word, then pass them to the field's resource handler.
 * @param count Number of operand words; a second word supplies the mode and, with bit 16 set, a signed offset.
 * @return Always one.
 */
s32 FieldScriptCommandState::request_resource(u32 count)
{
    u32 id = *current & 0xFFFF;

    if (id == 0xFFFF)
    {
        s32 slot = g_field_context_ref->context->script->selected_slot;
        FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        id = values->global_variables[slot];
    }

    u32 level = (u16)(*current++ >> 16);

    if ((u16)level == 0xFFFF || (u16)level == 1)
    {
        level = (u16)g_field_context_ref->context->battle_area;
    }

    u8 mode = 0;
    s8 offset = -1;

    if (count > 1)
    {
        u32 word = *current;
        mode = word;

        if (word & 0x10000)
        {
            offset = (u8)(word >> 8);
        }
    }

    preload_battle_resources(g_field_context_ref->context->loader, id, level, mode, offset);
    return 1;
}

/**
 * @brief Set the battle area that encounters use when the script passes no level.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScriptCommandState::set_battle_area(u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)this;
    g_field_context_ref->context->battle_area = *state->current;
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
 * @brief Start an encounter: read the battle id, level, formation and flags, roll the ambush flags from which way the
 *        script's owner and the player face each other, then queue the battle and record the owner's group.
 * @param count Number of operand words; a second word supplies the flags and the formation.
 * @return Always zero.
 */
s32 FieldScriptCommandState::start_encounter(u32 count)
{
    FieldScript* script = reinterpret_cast<FieldScript*>(this);
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, 4);
    u32 word = *current;
    u32 id = word & 0xFFFF;
    u32 level = (u16)(word >> 16);

    if (id == 0xFFFF)
    {
        id = values->global_variables[g_field_context_ref->context->script->selected_slot];
    }

    if ((u16)level == 0xFFFF || (u16)level == 1)
    {
        level = (u16)g_field_context_ref->context->battle_area;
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
            FieldObject* player = static_cast<FieldObject*>(g_field_context_ref->context->player);
            LibMatrix44Value inverse;
            LibVector4 local;
            vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(player->transform)->base_transform);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&inverse);
            const FieldVec4A* owner_position = &owner->position;
            func_00433730(&inverse, owner_position, &local);
            s32 roll = resident_random_range(0, 100);

            if (local.z < 0.0f)
            {
                switch (roll)
                {
                case 0 ... 50:
                    flags |= 1;
                    break;
                case 51 ... 75:
                    flags |= 2;
                    break;
                default:
                    flags |= 3;
                    break;
                }
            }
            else if (g_field_context_ref->context->battle_options & 1)
            {
                if (!test_script_flag(g_field_context_ref->context->script, 0x4C2))
                {
                    flags |= 3;
                }
            }
            else
            {
                vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(owner->transform)->base_transform);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(&inverse);
                func_00433730(&inverse, &player->position, &local);

                if (!(local.z < 0.0f))
                {
                    switch (roll)
                    {
                    case 0 ... 7:
                        flags |= 2;
                        break;
                    case 8 ... 15:
                        flags |= 3;
                        break;
                    }
                }
            }
        }
    }

    if (g_field_context_ref->context->battle_options & 0x40)
    {
        flags |= 0x40000;
    }

    if (g_field_context_ref->context->battle_options & 0x80)
    {
        flags |= 0x20000;
    }

    if (g_field_context_ref->context->battle_options & 0x100)
    {
        flags |= 0x80000;
    }

    if (g_field_context_ref->context->battle_options & 0x200)
    {
        flags |= 0x10000;
    }

    LibVector4 origin;
    FieldBattleStart* battle = new (0) FieldBattleStart(script_origin(&origin), id, formation, (u16)level, flags);

    g_update_list->append_node(battle, -1);
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(table, 5));
    FieldObject* found = reinterpret_cast<FieldScriptContext*>(this)->find_owner();

    if (found && (found->type_flags & FIELD_TYPE_ENEMY) && reinterpret_cast<FieldEnemyActor*>(found)->battle_flag != -1)
    {
        saved->unk8d0 = reinterpret_cast<FieldEnemyActor*>(found)->battle_flag;
    }
    else
    {
        saved->unk8d0 = -1;
    }

    delay = 1.0f;
    return 0;
}
