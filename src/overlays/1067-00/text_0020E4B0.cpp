#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0020F9F0.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/field_class_152E90.h"
#include "overlays/1067-00/field_class_152600.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "main/utility.h"

/** Partial field context with a word at offset 0x50. */
typedef struct FieldContextE4C0
{
    u8 unk00[0x50];
    u32 value;
} FieldContextE4C0;

float func_0020E4B0(void* object)
{
    return g_frame_ticks;
}

s32 func_0020E4C0(void* object)
{
    return ((FieldContextE4C0*)g_field_context_ref->context)->value != 0;
}

s32 func_0020E4E0(void* object)
{
    return 1;
}

s32 func_0020E4F0(void* object)
{
    return 1;
}

/**
 * @brief Get a stored character name from the resident save section.
 * @param index One-based character slot.
 * @return The slot's fixed-width name.
 */
char* FieldClass1516A0::get_character_name(s32 index)
{
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    return section->names[index - 1];
}

/**
 * @brief Load the text's lines into the field context's object at 0x58.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void FieldClass1516A0::func_0020E560(s32 slot, u32 key)
{
    func_0027B4C0(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), slot, key);
}

/** @brief Reassign the sound banks to the party's characters and rebuild the battle resource requests. */
void FieldClass1516A0::refresh_field_character_state()
{
    ResidentSoundBankSet* set = (ResidentSoundBankSet*)g_field_context_ref->context->unk24;

    if (set)
    {
        if (resident_sound_bank_set_get_pending(set))
        {
            resident_sound_bank_set_apply_pending(set);
            resident_sound_bank_set_cancel(set);
        }

        LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

        for (s32 i = 0; i < 3; i++)
        {
            resident_sound_bank_set_assign(set, i, records[i].character_id);
        }

        s32 cost = resident_sound_bank_set_get_pick_cost(set);

        if (cost > 0)
        {
            resident_sound_bank_set_pick_variants(set, cost + 300);
        }

        FieldBattleResourcePreloader* preloader = (FieldBattleResourcePreloader*)g_field_context_ref->context->unk1c;

        if (preloader)
        {
            preloader->rebuild_requests();
        }
    }
}

/**
 * @brief Test whether the field context's state target has work pending.
 * @return Nonzero while work is pending.
 */
static inline u8 field_work_pending()
{
    return func_002B0BC0((FieldFlagOwner2B0BC0*)g_field_context_ref->context);
}

/**
 * @brief Report whether the field context has no state target work left.
 * @return True when nothing is pending.
 */
bool FieldClass1516A0::has_no_pending_field_work()
{
    return !field_work_pending();
}

/**
 * @brief Report whether the field may run its scripts.
 * @return One when the context has a map and no flag or pending work blocks it.
 */
s32 FieldClass1516A0::func_00201520()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (!ctx->unk08)
    {
        return 0;
    }

    if (ctx->unkdd.unk4 || ctx->unkde_1 || func_00291110(g_field_context_ref) || g_field_context_ref->context->unkdd.unk5
        || g_field_context_ref->context->unkdd.unk6)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Get a field request's state.
 * @param index Request slot, or a negative value for none.
 * @return The slot's state, or -1 for a negative slot.
 */
s32 FieldClass1516A0::get_field_request_state(s8 index)
{
    if (index < 0)
    {
        return -1;
    }

    return func_0027BB00(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), index);
}

/**
 * @brief Get a field request's progress.
 * @param index Request slot, or a negative value for none.
 * @return The slot's progress, or -1 for a negative slot.
 */
s32 FieldClass1516A0::get_field_request_progress(s8 index)
{
    if (index < 0)
    {
        return -1;
    }

    return func_0027BB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), index);
}

/**
 * @brief Clear one or all field requests and optionally destroy the message windows.
 * @param index Request slot, or -1 for all slots.
 * @param release Whether to stop the read-ahead voice and destroy the windows.
 */
void FieldClass1516A0::clear_field_requests(s8 index, u32 release)
{
    func_0027BC80(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), index);

    if (release)
    {
        resident_sound_free_read_ahead(g_sound);

        FieldClass151C60** windows = (FieldClass151C60**)attachments;

        for (s32 i = 0; i < 16; i++)
        {
            if (windows[i])
            {
                windows[i]->destroy();
                windows[i] = 0;
            }
        }
    }
}

/**
 * @brief Queue a field request with an optional keyed attachment.
 * @param first First request value.
 * @param second Second request value.
 * @param third Third request value.
 * @param fourth Fourth request value.
 * @param identifier Key of the object to attach, or -1.
 * @param flag Whether to resolve and attach the keyed object.
 * @return Request slot.
 */
s32 FieldClass1516A0::queue_field_request(s32 first, s32 second, s32 third, s32 fourth, s32 identifier, u32 flag)
{
    void* attachment = 0;

    if (flag && identifier != -1)
    {
        FieldClass150F90* object =
            (FieldClass150F90*)func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, identifier, 2);

        if (object)
        {
            if (object->unk78 & 8)
            {
                attachment = func_00232710((FieldObject32710*)object);
            }
            else
            {
                attachment = object->unk80;
            }
        }
    }

    return func_0027BDD0(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), first, second, third, fourth, attachment, flag);
}

/**
 * @brief Forward an event value to the keyed field object.
 * @param event Event value.
 * @param identifier Field object key.
 * @param value Scalar value.
 */
void FieldClass1516A0::set_field_object_value(u8 event, u32 identifier, float value)
{
    FieldClass150F90* object = (FieldClass150F90*)func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, identifier, 8);

    if (object && (object->unk78 & 8))
    {
        func_00233710(reinterpret_cast<FieldClass152F00*>(object), event, value);
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", resolve_field_object_display_position__16FieldClass1516A0FffPfPfi);

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param script Script context to search.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
static inline const u32* find_script_record(FieldClass151D40* script, u32 offset, u32 kind)
{
    const u32* record = (const u32*)((u8*)script->script_data + (offset & ~3));

    for (;;)
    {
        u32 code = *record >> 8;

        if (code == 0 || code == 6)
        {
            break;
        }

        if (code == kind)
        {
            return record;
        }

        record += (*record & 0xFF) + 1;
    }

    return 0;
}

/**
 * @brief Find the next script record of a kind, starting at a byte offset.
 * @param script Script context to search.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param kind Record kind to find.
 * @return The record, or null when an end or kind-6 record comes first.
 */
extern "C" const u32* func_0020EF20(FieldClass151D40* script, u32 offset, u32 kind)
{
    return find_script_record(script, offset, kind);
}

s32 func_0020EF90(ResidentContextObject38* state, u32 offset, float* position, u32* word, u32* packed)
{
    const u32* record = find_script_record((FieldClass151D40*)state, offset, 0x3A);

    if (record)
    {
        *word = record[1];
        *packed = record[2];
        position[0] = (s32)record[3];
        position[1] = (s32)record[4];
        position[2] = (s32)record[5];
        return 1;
    }

    return 0;
}

extern "C" void func_00230EB0(FieldClass152E90* object, float first, float second, float third, float fourth);

/**
 * @brief Pass four values to the script's FieldClass152E90 object, attaching one first if it has none.
 * @param state Field script context.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 * @param fourth Fourth value.
 */
extern "C" void func_0020F050(ResidentContextObject38* state, float first, float second, float third, float fourth)
{
    FieldClass152E90* object =
        static_cast<FieldClass152E90*>(func_00217A90(reinterpret_cast<FieldClass1516A0*>(state), 5));

    if (!object)
    {
        object = new FieldClass152E90;
        reinterpret_cast<FieldClass1516A0*>(state)->append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
    }

    func_00230EB0(object, first, second, third, fourth);
}

// TODO: The game inlines the whole FieldClass1526A0 constructor chain here, one level more than the unit's
// default depth, so this function gets inline_depth(5).
#pragma push
#pragma inline_depth(5)
/**
 * @brief Start the script's pad vibration, attaching a vibration object first if it has none.
 * @param state Field script context.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the vibration ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void func_0020F110(ResidentContextObject38* state, u8 small_motor, u8 large_motor, float duration, float ramp_duration)
{
    FieldClass1526A0* vibration =
        static_cast<FieldClass1526A0*>(func_00217A90(reinterpret_cast<FieldClass1516A0*>(state), 4));

    if (!vibration)
    {
        vibration = new FieldClass1526A0;
        reinterpret_cast<FieldClass1516A0*>(state)->append_node(vibration, LibUpdateList::DEFAULT_NODE_KIND);
    }

    vibration->start(small_motor, large_motor, duration, ramp_duration);
}
#pragma pop

/**
 * @brief Return the address of one of the eight transition slots.
 * @param effects Display effects owning the slots.
 * @param index Slot index.
 * @return Address of the slot.
 */
static inline FieldClass152600** transition_slot(FieldDisplayEffects* effects, u8 index)
{
    return &effects->transitions[index];
}

/**
 * @brief Start a screen transition: mode 3 replaces the full-screen transition, other modes start (creating if
 *        needed) the transition in one of the eight effect slots.
 * @param object Field script context.
 * @param index Effect slot.
 * @param first Start colour.
 * @param second End colour.
 * @param mode Transition mode.
 * @param flag Flag passed to the transition.
 * @param options Bit 0 selects draw bucket 9, bit 1 draw bucket 10.
 * @param duration Transition time.
 * @param angle Transition angle.
 * @param third Third transition value.
 * @return The transition, or null when the full-screen transition failed to start.
 */
extern "C" FieldClass152600* func_0020F230(FieldClass1516A0* object, u32 index, u32 first, u32 second, s8 mode, u32 flag,
                                           u32 options, float duration, float angle, float third)
{
    if (mode == 3)
    {
        if (object->unk5c4)
        {
            lib_object_detach_owner(object->unk5c4);
            object->unk5c4->func_001DD7B0();
            object->unk5c4 = 0;
        }

        object->unk5c4 = reinterpret_cast<FieldListObject*>(new FieldClass1524C0);

        if (reinterpret_cast<FieldClass1524C0*>(object->unk5c4)->start(first, second, duration, mode, flag, angle, third))
        {
            u8 bits = options;

            if (bits & 1)
            {
                reinterpret_cast<FieldClass1524C0*>(object->unk5c4)->draw_bucket_default = 9;
            }

            if (bits & 2)
            {
                reinterpret_cast<FieldClass1524C0*>(object->unk5c4)->draw_bucket_default = 10;
            }

            static_cast<LibRenderer*>(g_renderer)->append_node(object->unk5c4, -1);
            return reinterpret_cast<FieldClass1524C0*>(object->unk5c4);
        }

        if (object->unk5c4)
        {
            object->unk5c4->func_001DD7B0();
            object->unk5c4 = 0;
        }

        return 0;
    }

    FieldClass152600** slot = transition_slot(&object->effects, index);

    if (!*slot)
    {
        *slot = new FieldClass152600;
        (*slot)->index = index;
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, *slot, -1);
    }

    (*slot)->start(first, second, duration, mode, flag, angle, third);
    u8 bits = options;

    if (bits & 1)
    {
        (*slot)->draw_bucket_default = 9;
    }

    if (bits & 2)
    {
        (*slot)->draw_bucket_default = 10;
    }

    return *slot;
}

/** @brief Unlink the transition, destroy it and release the attached objects. */
void FieldClass1524C0::destroy()
{
    unlink();
    LibTransformOwner::destroy();

    for (s32 i = 0; i < 16; i++)
    {
        if (captures[i])
        {
            lib_object_detach_owner(captures[i]);
            captures[i]->destroy();
            captures[i] = 0;
        }
    }
}

/** Partial script receiver holding its owner's key in the upper half of the word at offset 0x420. */
struct FieldScriptOwnerKey
{
    u8 unk00[0x420];
    u32 unk420;
};

/**
 * @brief Find the field object that owns the script.
 * @param script Script receiver.
 * @return The owning field object, or null if none matches.
 */
extern "C" FieldFlaggedListObject* func_0020F520(FieldScriptOwnerKey* script)
{
    return func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), (script->unk420 >> 16) & 0xFFFF, -1);
}

/** @brief Advance the script context unless the field is paused or has no object list. */
void FieldClass1516A0::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->unk08->unk60 & 1)
    {
        return;
    }

    if (ctx->unk04)
    {
        func_001DD6E0((FieldFlaggedListObject*)ctx->unk04);
    }
    else
    {
        return;
    }

    FieldClass151D40::update();
}

/** @brief Release the display effects and attachments, then queue the object for release. */
void FieldClass1516A0::func_001DD7B0()
{
    for (s32 i = 0; i < 8; i++)
    {
        if (effects.objects[i])
        {
            lib_object_detach_owner(effects.objects[i]);
            effects.objects[i]->func_001DD7B0();
            effects.objects[i] = 0;
        }
    }

    if (unk5c4)
    {
        lib_object_detach_owner(unk5c4);
        unk5c4->func_001DD7B0();
        unk5c4 = 0;
    }

    if (unk5cc)
    {
        unk5cc->destroy();
        unk5cc = 0;
    }

    func_001FEDF0(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void FieldClass157040::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Unlink the transition, then destroy it. */
void FieldClass152600::destroy()
{
    unlink();
    LibTransformOwner::destroy();
}

/** @brief Destroy the script context. */
FieldClass1516A0::~FieldClass1516A0()
{
}

// TODO: The game calls the FieldClass150DC0 and FieldClass1502A0 constructors here but inlines FieldClass151D40's,
// which only inline_depth(1) gives. MWCC takes the depth when it reads the token after the closing brace, so the pop
// sits after the next function's declarator.
#pragma push
#pragma inline_depth(1)
/** @brief Clear the display effects and attachments, then fill the field command handler tables. */
FieldClass1516A0::FieldClass1516A0()
{
    for (s32 i = 0; i < 8; i++)
    {
        effects.objects[i] = 0;
    }

    unk5c4 = 0;
    unk5c8 = 0;
    unk5cc = 0;
    unk5d0 = 0;
    unk5d4 = 0;
    unk5d8 = 0;
    unk604_0 = false;
    func_002764D0(this);
}

/** @brief Initialize the script registers, stack depth and command flags. */
FieldClass150DC0::FieldClass150DC0()
#pragma pop
{
    number = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    unk420 = 0;
    unk424 = 0;
    unk4c8_0 = 0;
    unk4c8_1 = 0;
}
