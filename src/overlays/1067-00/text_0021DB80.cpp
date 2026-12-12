#include "include_asm.h"
#include "main/archive.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0028E530.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_002CABC0.h"

/** File offset and size of one range in a field resource file. */
struct FieldResourceRange
{
    u32 offset;
    u32 byte_count;
};

extern "C" FieldResourceRange D_30A1A0[];

/**
 * @brief Measure the largest free heap block.
 * @return Free bytes.
 */
extern "C" s32 func_004339F0();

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

extern "C" void* memset_guess(void* destination, s32 value, u32 size);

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

// TODO: FieldClass15ACF0's constructor is still asm under its address name in text_002CABC0.
extern "C" FieldClass15ACF0* func_002CCED0(void* object, const LibVector4* position, u32 id, u8 formation, u16 level,
                                           u32 flags);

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

    FieldClass15ACF0* battle = static_cast<FieldClass15ACF0*>(operator new(sizeof(FieldClass15ACF0), 0));

    if (battle)
    {
        LibVector4 origin;
        set_vector(&origin, 0.0f, 0.0f, 0.0f, 0.0f);
        // TODO: The game sets the vector up before the object, the way a constructor call would; this pointer gets
        // that order while the constructor is still asm.
        const LibVector4* start = &origin;
        battle = func_002CCED0(battle, start, id, formation, level, flags);
    }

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

// TODO: Both loader destructors are out of line in text_001ED7E0 but inlined here, so they are only inline in this
// unit.
/** @brief Destroy the inherited resource-loader state. */
inline FieldHeapSceneResourceLoader::~FieldHeapSceneResourceLoader()
{
}

/** @brief Release the scene-resource records and destroy the inherited loader. */
inline FieldClass152270::~FieldClass152270()
{
    release_requests();
}

/** @brief Release the loader. */
FieldClass1521C0::~FieldClass1521C0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass152270::get_default_list_kind()
{
    return 2;
}

/** One 16-byte block record in a loaded character bundle. */
struct FieldCharacterBlock
{
    u32 offset;
    u32 size_flags;
    u32 byte_count;
    u32 data_offset;
};

/** Stream loader with vtable D_150DF0 in main data, decoded a part per update. */
class FieldClass150DF0 : public FieldListObject
{
public:
    /** @brief Clear the buffers and flags and tag the loader as a 'CHAR' block. */
    FieldClass150DF0()
    {
        allocation = 0;
        buffer = 0;
        kind = 0x43484152;
        unk49_0 = false;
        started = false;
        ready = false;
        decoded = false;
        handed_over = false;
        unk40 = 0;
        key = -1;
        unk48 = 0;
    }

    virtual ~FieldClass150DF0();

    /** @brief Detach the loader and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
    virtual void update();

    void* allocation;
    void* buffer;
    u32 kind;
    u32 size;
    u8 unk24[0x1C];
    s32 unk40;
    s32 key;
    u8 unk48;
    u8 unk49_0 : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 handed_over : 1;
    u8 unk49_5_7 : 3;
};

/** Character bundle header; its block records start at 0x10. */
struct FieldCharacterBundle
{
    u8 unk00[0x10];
    FieldCharacterBlock first;
};

/**
 * @brief Once the bundle is read, copy its first block to a fresh buffer and add a 'CHAR' block loader for it to
 *        the field's resource list, then finish; run the base update.
 * @param cancel_request Nonzero cancels; forwarded to the base update.
 */
void FieldClass1521C0::update_requests(s32 cancel_request)
{
    if (!unk3c)
    {
        return;
    }

    switch (request_state)
    {
    case 2:
    {
        FieldCharacterBundle* bundle = reinterpret_cast<FieldCharacterBundle*>(requests->buffer_address());
        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* copy = new (0) u8[bundle->first.byte_count + 0x80];
        resident_exchange_allocation_heap(previous_heap);
        memcpy_guess(reinterpret_cast<void*>((reinterpret_cast<u32>(copy) + 0x7F) & ~0x7F),
                     reinterpret_cast<u8*>(bundle) + bundle->first.data_offset,
                     bundle->first.byte_count);
        requests->release_buffer();
        FieldClass150DF0* block = new (0) FieldClass150DF0;

        if (!block)
        {
            return;
        }

        FieldCharacterBlock* record = &bundle->first;
        s32 key = unk38;
        u32 size = record->size_flags;
        u32 offset = record->offset;
        block->allocation = copy;
        block->kind = offset;
        block->size = size & 0x0FFFFFFF;
        block->unk49_0 = false;
        block->started = false;
        block->key = key;
        reinterpret_cast<FieldClass150E10*>(g_field_context_ref->context->unk2c)->append_node(block, -1);
        request_state = 5;

        if (completion_callback)
        {
            completion_callback->func_001DDB30(0);
        }

        break;
    }
    }

    FieldClass152270::update_requests(cancel_request);
}

/**
 * @brief Add a 'CHAR' block loader for the loader's current bundle block to the field's resource list.
 * @param loader Loader whose current block is added.
 * @param data Block data: the part buffer when streamed, else the finished allocation.
 * @param streamed Nonzero marks the block as a stream to decode.
 */
extern "C" void func_0021EB00(FieldClass152220* loader, void* data, s32 streamed)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(loader->requests->buffer_address());
    FieldClass150DF0* block = new (0) FieldClass150DF0;
    FieldCharacterBlock* record = reinterpret_cast<FieldCharacterBlock*>(bundle + 0x10) + loader->unk44;
    u32 size = record->size_flags & 0x7FFFFFFF;
    s32 key = loader->unk38;
    u32 offset = record->offset;

    if (streamed)
    {
        block->buffer = data;
    }
    else
    {
        block->allocation = data;
    }

    block->kind = offset;
    block->size = size & 0x0FFFFFFF;
    block->unk49_0 = false;
    block->started = streamed;
    block->key = key;
    reinterpret_cast<FieldClass150E10*>(g_field_context_ref->context->unk2c)->append_node(block, -1);
}

/**
 * @brief Step the loader to its bundle's next block: finish (release the bundle unless kept, tell the
 *        completion callback) after the last one, else go back to state 3.
 * @param loader Loader to advance.
 */
static inline void advance_block(FieldClass152220* loader)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(loader->requests->buffer_address());
    loader->unk44++;

    if (reinterpret_cast<s32*>(bundle)[1] <= loader->unk44)
    {
        if (!loader->unk2f)
        {
            loader->requests->release_buffer();
        }

        loader->request_state = 5;

        if (loader->completion_callback)
        {
            loader->completion_callback->func_001DDB30(0);
        }
    }
    else
    {
        loader->request_state = 3;
    }
}

/**
 * @brief Load the bundle's blocks one at a time: flagged blocks are copied and handed to a block loader to
 *        decode, the rest are stream-decoded here over several updates; run the base update.
 * @param cancel_request One cancels a pending start; zero starts loading.
 */
void FieldClass152220::update_requests(s32 cancel_request)
{
    if (!unk3c)
    {
        return;
    }

    switch (request_state)
    {
    case 6:
        if (cancel_request == 1)
        {
            break;
        }
    case 2:
        unk44 = 0;

        if (!cancel_request)
        {
            request_state = 3;
        }
        else
        {
            request_state = 6;
            break;
        }
    case 3:
    {
        u8* bundle = reinterpret_cast<u8*>(requests->buffer_address());
        u8* copy;
        void* heap;
        u8* source = bundle + (reinterpret_cast<FieldCharacterBlock*>(bundle + 0x10) + unk44)->data_offset;

        if ((reinterpret_cast<FieldCharacterBlock*>(bundle + 0x10) + unk44)->size_flags & 0x80000000)
        {
            heap = resident_exchange_allocation_heap(0);
            copy = new (0) u8[(reinterpret_cast<FieldCharacterBlock*>(bundle + 0x10) + unk44)->byte_count];
            resident_exchange_allocation_heap(heap);

            if (!copy)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            memcpy_guess(copy, source, (reinterpret_cast<FieldCharacterBlock*>(bundle + 0x10) + unk44)->byte_count);
            func_0021EB00(this, copy, 1);
            advance_block(this);
            break;
        }

        FlushCache(0);
        u8 reclaimed = 0;

        if (func_004339F0() < 0x100000)
        {
            reclaimed = field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
        }

        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), 0, 1);
        resident_exchange_allocation_heap(previous_heap);

        if (!buffer && reclaimed)
        {
            buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), 0, 1);
        }

        unk40 = buffer;

        if (!unk40)
        {
            return;
        }

        resident_start_stream_decode(g_resident_resource_decoder, &unk48, reinterpret_cast<ResidentResourceHeader*>(source),
                                     reinterpret_cast<u8*>((reinterpret_cast<u32>(unk40) + 0x7F) & ~0x7F), 0);
        request_state = 4;
    }
    case 4:
        if (resident_continue_stream_decode(g_resident_resource_decoder, &unk48, func_002910D0(g_field_context_ref)))
        {
            func_0021EB00(this, unk40, 0);
            advance_block(this);
            unk40 = 0;
        }

        break;
    }

    FieldClass152270::update_requests(cancel_request);
}

extern "C" void func_00201CF0(FieldResourceList14* list, s32 key);

/** @brief Release every request slot, then drop the scene's resource entry for this loader's key. */
void FieldClass152270::release_requests()
{
    field_release_scene_resource_requests(reinterpret_cast<FieldLateNodes*>(this));
    func_00201CF0(g_field_context_ref->context->unk2c, unk38);
}

/** @brief Queue the first request as a ranged read when the loader has a file offset, else start a whole-file read. */
void FieldClass152270::start_current_read()
{
    u32 offset = *static_cast<u32*>(unk3c);

    if (offset)
    {
        FieldSceneResourceRequest* record = requests;
        u32 submitted_byte_count = record->byte_capacity;
        FieldClass1DD400* owner = this;
        resident_queue_resource_range_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), offset >> 11, submitted_byte_count, 0x80000000, -1, owner);
        u32 byte_count = requests->byte_capacity;
        u32 buffer_address = requests->buffer_address();
        requests->request_address = resident_find_resource_request(g_resource_queue, requests->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
    }
    else
    {
        FieldSceneResourceLoader::start_current_read();
    }
}

/**
 * @brief Allocate the scene-resource buffer or advance an existing read.
 * @param cancel_request Nonzero prevents a new read and is forwarded for an active read.
 */
void FieldClass152270::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
    {
        ResidentContext* context = g_field_context_ref->context;

        if (!context->unkdd.unk4 && !context->unkde_1 && !cancel_request)
        {
            FieldResourceRange* range = static_cast<FieldResourceRange*>(unk3c);

            if (range->offset)
            {
                requests->set_capacity(range->byte_count);
            }
            else
            {
                requests->set_capacity(resident_get_resource_size(g_resource_archive, requests->file_key));
            }

            FlushCache(0);
            void* buffer = func_00433880((requests->byte_capacity + 0x7FF) & ~0x7FF, 0x80);

            if (!buffer)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            FieldSceneResourceRequest* record = requests;
            record->buffer_base = reinterpret_cast<u32>(buffer);
            record->unk08_0 = 0;
            start_current_read();
        }

        break;
    }
    default:
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    }

    if (request_state == 5)
    {
        lib_object_detach_owner(this);
        static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34)->append_node(this, -1);
    }
}

/** @brief Consume the ready flag and enter state two after resident requests finish. */
void FieldClass152270::advance_requests()
{
    if (request_ready())
    {
        callback_ready = 0;

        if (request_state == 1 && !field_records_blocked())
        {
            request_state = 2;
        }
    }
}

/**
 * @brief Point a scene-resource loader at one file range of the current field's resource.
 * @param loader Loader to set up.
 * @param key Range index, also kept as the loader's key.
 * @return Always 1.
 */
s32 func_0021F530(FieldClass152270* loader, s32 key)
{
    loader->load_kind = 0;
    s32 index = g_field_context_ref->context->unk08->unkb8;

    FieldResourceRange* range;

    if (D_303CB0[index].range_count <= key)
    {
        range = 0;
    }
    else
    {
        range = &D_30A1A0[key + D_303CB0[index].first_range];
    }

    loader->unk3c = range;

    if (loader->unk30_0)
    {
        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[1];
    }
    else
    {
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[1];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = 1;
    loader->requests->file_key = D_303CB0[index].file_key + 1;
    loader->unk38 = key;
    return 1;
}

/** @brief Initialize the inherited record state. */
FieldSceneResourceRequest::FieldSceneResourceRequest()
{
}

/**
 * @brief Release the requests of every loader in the manager's list.
 * @param manager Loader manager.
 */
extern "C" void func_0021F760(FieldClass1522C0* manager)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel);

    for (;;)
    {
        node = node->unk08;

        if (!node || reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
        {
            break;
        }

        static_cast<FieldClass152270*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldClass1522C0::update()
{
    update_nodes();

    if (unk90 != 0)
    {
        bool finished = true;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

        for (;;)
        {
            node = node->unk08;

            if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldClass152270*>(node)->request_state < 5)
            {
                finished = false;
            }
        }

        if (finished)
        {
            unk90->func_001DDB30(0);
            unk90 = 0;
        }
    }
}

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 * @param manager Loader manager.
 */
extern "C" void func_0021F860(FieldClass1522C0* manager)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel)->unk08;

    for (;;)
    {
        FieldClass152270* loader = static_cast<FieldClass152270*>(node);

        if (!node || reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        loader->release_requests();
        loader->request_state = 0;
        lib_object_detach_owner(loader);
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->append_node(loader, -1);
    }
}

/**
 * @brief Find a node by key and invoke its release handler.
 * @param manager Node-list manager.
 * @param key Key to search.
 * @param unused Unused third argument.
 */
void func_0021F900(void* manager, u32 key, u32 unused)
{
    FieldClass152270* loader = static_cast<FieldClass1522C0*>(manager)->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

/**
 * @brief Report the state byte of the callback registered for a key.
 * @param manager Callback manager.
 * @param key Callback key.
 * @param unused Unused.
 * @return The callback's state byte at offset 0x15, or 0xFE when no callback has the key.
 */
u8 func_0021F960(void* manager, u32 key, u32 unused)
{
    FieldClass152270* loader = static_cast<FieldClass1522C0*>(manager)->find_loader(key);

    if (loader == 0)
    {
        return 0xFE;
    }

    return loader->request_state;
}

/** @brief Release the byte-buffer loader. */
FieldClass152220::~FieldClass152220()
{
}

/** @brief Destroy the field node and its secondary list. */
FieldClass1522C0::~FieldClass1522C0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass1522C0::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldClass1522C0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
