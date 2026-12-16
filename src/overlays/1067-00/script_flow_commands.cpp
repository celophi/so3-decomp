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

/**
 * @brief Store the input system's elapsed seconds as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEC0(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = resident_input_get_seconds(g_input_system);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEF0(FieldScriptObject151D40* object, u32 count)
{
    s32 low = *object->unk548++;
    object->unk424 = resident_random_range(low, *object->unk548);
    return 1;
}

/**
 * @brief Combine a script variable's truth value into the script result.
 *
 * The low halfword of the next script word selects variable 0x2000 plus it; bit 0x40000 negates the value and bits
 * 0x30000 select store, and or or.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CF40(FieldScriptObject151D40* object, u32 count)
{
    u32 word = *object->unk548;
    u32 value = func_00217920(object, (u16)word + 0x2000);

    if (word & 0x40000)
    {
        value = (u8)!value;
    }

    switch (word & 0x30000)
    {
        case 0:
            object->unk424 = value;
            break;

        case 0x10000:
            object->unk424 &= value;
            break;

        case 0x20000:
            object->unk424 |= value;
            break;
    }

    return 1;
}

/**
 * @brief Set script variable 0x2000 plus the next word to the following word.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021D000(FieldScriptObject151D40* object, u32 count)
{
    s32 key = *object->unk548++;
    func_00217780(object, key + 0x2000, *object->unk548);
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
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
extern "C" s32 func_0021D040(FieldScriptObject151D40* object, u32 count)
{
    FieldClass151D40* state = reinterpret_cast<FieldClass151D40*>(object);
    FieldScriptOperand right_word;
    FieldScriptOperand left_word;
    float left;
    float right;
    u32 operation = *object->unk548;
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
            right_word.word = func_00217920(object, right_word.word);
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
            left_word.word = func_00217920(object, key);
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
        func_00217780(object, key, right_word.word);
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

        func_00217780(object, key, right_word.word);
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

        func_00217780(object, key, right_word.word);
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
extern "C" void func_00258AC0(ResidentContext08* manager, u32 id, u16 level, u8 mode, s8 offset);

typedef struct FieldScriptWord18
{
    u8 unk00[0x14];
    float unk14;
    u32 unk18;
    s32 depth;
    FieldScriptStackWord stack[256];
    u32 unk420;
    u32 unk424;
    u8 unk428[0x120];
    const u32* current;
    u8 unk54c[0x51];
    u8 unk59d_0 : 1;
    u8 unk59d_rest : 7;
} FieldScriptWord18;

/**
 * @brief Push the current script word, then the next one tagged with bit 30, onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DB80(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    state->depth++;
    const u32* operand = state->current++;
    state->stack[256 - state->depth].word = *operand;
    state->depth++;
    state->stack[256 - state->depth].word = *state->current | 0x40000000;
    return 1;
}

/**
 * @brief Push the current script word and the next one onto the script stack.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher; unused.
 * @return Always 1.
 */
s32 func_0021DBF0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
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
void FieldClass151D40::func_0021DC60(u32 offset, u32 packet)
{
    FieldScriptStackWord* top = &stack[256];

    stack_depth++;
    stack[256 - stack_depth].word = instruction_index;
    stack_depth++;
    stack[256 - stack_depth].word = unk420;
    stack_depth++;
    (top - stack_depth)->number = number;
    previous_instruction_index = instruction_index;
    instruction_index = (offset - 0x20) >> 2;

    if (((packet >> 16) & 0xFFFF) == 0xFFFF)
    {
        unk420 = (unk420 & 0xFFFF0000) | (packet & 0xFFFF);
    }
    else
    {
        unk420 = packet;
    }

    number = 0.0f;
}

/**
 * @brief Jump to one of two script targets, chosen by the guard at 0x424, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DD20(FieldScriptObject151D40* object, u32 count)
{
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(object);
    u32 set_packet = *object->unk548++ << 8;
    u32 set_offset = *object->unk548++;
    u32 clear_packet = *object->unk548++ << 8;
    u32 clear_offset = *object->unk548;

    script->instruction_index += count + 1;

    if (object->unk424)
    {
        if (set_offset)
        {
            script->func_0021DC60(set_offset, set_packet);
        }
    }
    else if (clear_offset)
    {
        script->func_0021DC60(clear_offset, clear_packet);
    }

    return 0;
}

/**
 * @brief Jump to a script target, skipping the command's operands.
 * @param object Script callback receiver.
 * @param count Operand count supplied by the dispatcher.
 * @return Always 0.
 */
s32 func_0021DDD0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(object);
    u32 packet = *object->unk548++;
    u32 offset = *object->unk548;

    script->instruction_index += count + 1;
    script->func_0021DC60(offset, packet << 8);
    return 0;
}

s32 func_0021DE20(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    state->unk18 = *state->current;
    return 0;
}

s32 func_0021DE40(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;

    if (state->unk424 != 0) {
        state->unk18 = *state->current;
        return 0;
    }

    return 1;
}

s32 func_0021DE70(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    FieldScriptStackWord* top = &state->stack[256];
    state->unk14 = (top - state->depth)->number;
    state->depth--;
    state->unk420 = state->stack[256 - state->depth].word;
    state->depth--;
    state->unk18 = state->stack[256 - state->depth].word;
    state->depth--;
    return 0;
}

s32 func_0021DEF0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    state->unk14 = (float)*state->current;
    return 1;
}

s32 func_0021DF30(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    state->unk59d_0 = 1;
    state->unk14 = 1.0f;
    return 0;
}

s32 func_0021DF60(FieldScriptObject151D40* object, u32 count)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    memset_guess(values->flags_5000, 0, sizeof(values->flags_5000));
    return 1;
}

s32 func_0021DFB0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    const u32* operand = state->current++;
    func_00217780(object, *operand + 0x5000, *state->current);
    return 1;
}

s32 func_0021DFF0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    u32 command = *state->current;
    u32 value = func_00217920(object, (command & 0xFFFF) + 0x5000);

    if (command & 0x40000)
    {
        value = (u8)!value;
    }

    switch (command & 0x30000)
    {
    case 0:
        state->unk424 = value;
        break;
    case 0x10000:
        state->unk424 &= value;
        break;
    case 0x20000:
        state->unk424 |= value;
        break;
    }

    return 1;
}

/**
 * @brief Read the camera setup operands: a mode, a three-component vector and one or two angles.
 * @param object Script object holding the operand cursor.
 * @param count Number of operand words; with fewer than six the second angle copies the first.
 * @return Always one.
 */
s32 func_0021E0B0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    ResidentContextB0* setup = &g_field_context_ref->context->unkb0;
    setup->unk02 = *state->current++;
    setup->unk10 = (s32)*state->current++;
    setup->unk14 = (s32)*state->current++;
    setup->unk18 = (s32)*state->current++;
    setup->unk04 = *state->current++;

    if (count > 5)
    {
        setup->unk06 = *state->current;
    }
    else
    {
        setup->unk06 = setup->unk04;
    }

    return 1;
}

s32 func_0021E160(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    const u32* operand = state->current++;
    u32 mask = *operand;
    u32 enabled = (*state->current & 1) != 0;

    if (enabled) {
        g_field_context_ref->context->unkd0 |= mask;
    } else {
        g_field_context_ref->context->unkd0 &= ~mask;
    }

    return 1;
}

s32 func_0021E1C0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    g_field_context_ref->context->unkb0.unk00 = *state->current;
    return 1;
}

s32 func_0021E1E0(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    g_field_context_ref->context->unka8 = *state->current;
    return 1;
}

/**
 * @brief Read a resource id, a level and an optional mode word, then pass them to the field's resource handler.
 * @param object Script object holding the operand cursor.
 * @param count Number of operand words; a second word supplies the mode and, with bit 16 set, a signed offset.
 * @return Always one.
 */
extern "C" s32 func_0021E200(FieldScriptObject151D40* object, u32 count)
{
    u32 id = *object->unk548 & 0xFFFF;

    if (id == 0xFFFF)
    {
        s32 slot = g_field_context_ref->context->unk38->unk428;
        FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        id = values->unk188[slot];
    }

    u32 level = (u16)(*object->unk548++ >> 16);

    if ((u16)level == 0xFFFF || (u16)level == 1)
    {
        level = (u16)g_field_context_ref->context->unkaa;
    }

    u8 mode = 0;
    s8 offset = -1;

    if (count > 1)
    {
        u32 word = *object->unk548;
        mode = word;

        if (word & 0x10000)
        {
            offset = (u8)(word >> 8);
        }
    }

    func_00258AC0(g_field_context_ref->context->unk08, id, level, mode, offset);
    return 1;
}

s32 func_0021E310(FieldScriptObject151D40* object, u32 count)
{
    FieldScriptWord18* state = (FieldScriptWord18*)object;
    g_field_context_ref->context->unkaa = *state->current;
    return 1;
}

/**
 * @brief Read the operand count of the script's current command.
 * @param script Script to read.
 * @return Operand count byte of the current command word.
 */
static inline u32 command_operand_count(const FieldClass151D40* script)
{
    return reinterpret_cast<const u8*>(script->script_data)[0x20 + script->instruction_index * 4];
}

extern "C" void* func_0020F520(void*);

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
 * @param object Script object holding the operand cursor.
 * @param count Number of operand words; a second word supplies the flags and the formation.
 * @return Always zero.
 */
extern "C" s32 func_0021E330(FieldScriptObject151D40* object, u32 count)
{
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(object);
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, 4);
    u32 word = *object->unk548;
    u32 id = word & 0xFFFF;
    u32 level = (u16)(word >> 16);

    if (id == 0xFFFF)
    {
        id = values->unk188[g_field_context_ref->context->unk38->unk428];
    }

    if ((u16)level == 0xFFFF || (u16)level == 1)
    {
        level = (u16)g_field_context_ref->context->unkaa;
    }

    u8 formation = 0;
    u32 flags = 0;

    if (count > 1)
    {
        object->unk548++;
        u32 operand = *object->unk548;
        flags = operand & 0xFFFFFF;
        formation = operand >> 24;
    }

    script->instruction_index += command_operand_count(script) + 1;

    if ((flags & 0xFF) == 0xFF)
    {
        FieldClass150F90* owner =
            static_cast<FieldClass150F90*>(func_0020F520(object));
        flags &= ~0xFF;

        if (owner)
        {
            FieldClass150F90* player = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18);
            LibMatrix44Value inverse;
            LibVector4 local;
            vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(player->unk80)->base_transform);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&inverse);
            const FieldVec4A* owner_position = &owner->unk20;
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
            else if (g_field_context_ref->context->unkd0 & 1)
            {
                if (!func_00217600(g_field_context_ref->context->unk38, 0x4C2))
                {
                    flags |= 3;
                }
            }
            else
            {
                vu0_start_microprogram_2d0_vf1_vf4(&static_cast<LibTransform*>(owner->unk80)->base_transform);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(&inverse);
                func_00433730(&inverse, &player->unk20, &local);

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

    if (g_field_context_ref->context->unkd0 & 0x40)
    {
        flags |= 0x40000;
    }

    if (g_field_context_ref->context->unkd0 & 0x80)
    {
        flags |= 0x20000;
    }

    if (g_field_context_ref->context->unkd0 & 0x100)
    {
        flags |= 0x80000;
    }

    if (g_field_context_ref->context->unkd0 & 0x200)
    {
        flags |= 0x10000;
    }

    LibVector4 origin;
    FieldClass15ACF0* battle = new (0) FieldClass15ACF0(script_origin(&origin), id, formation, (u16)level, flags);

    g_update_list->append_node(battle, -1);
    FieldClass150DB0* saved = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(table, 5));
    FieldFlaggedListObject* found = static_cast<FieldFlaggedListObject*>(func_0020F520(object));

    if (found && (found->unk78 & 0x20) && reinterpret_cast<FieldClass152FE0*>(found)->unk698 != -1)
    {
        saved->unk8d0 = reinterpret_cast<FieldClass152FE0*>(found)->unk698;
    }
    else
    {
        saved->unk8d0 = -1;
    }

    object->unk14 = 1.0f;
    return 0;
}
