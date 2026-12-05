#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", get_character_name__16FieldClass1516A0Fi);

/**
 * @brief Load the text's lines into the field context's object at 0x58.
 * @param slot Resource slot of the text.
 * @param key Key of the text in the slot.
 */
void FieldClass1516A0::func_0020E560(s32 slot, u32 key)
{
    func_0027B4C0(g_field_context_ref->context->unk58, slot, key);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", refresh_field_character_state__16FieldClass1516A0Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020E6A0);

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

    return func_0027BB00(reinterpret_cast<FieldFlagTable2BB00*>(g_field_context_ref->context->unk58), index);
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

    return func_0027BB50(reinterpret_cast<FieldFlagTable2BB00*>(g_field_context_ref->context->unk58), index);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", clear_field_requests__16FieldClass1516A0FScUi);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", queue_field_request__16FieldClass1516A0FiiiiiUi);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", set_field_object_value__16FieldClass1516A0FUcUif);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", resolve_field_object_display_position__16FieldClass1516A0FffPfPfi);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020EF20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020EF90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F050);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F110);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F230);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F490);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F560);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F5D0);

void FieldClass157040::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F6F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", __dt__16FieldClass1516A0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", __ct__16FieldClass1516A0Fv);

/** @brief Initialize the script registers, stack depth and command flags. */
FieldClass150DC0::FieldClass150DC0()
{
    number = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    unk420 = 0;
    unk424 = 0;
    unk4c8_0 = 0;
    unk4c8_1 = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F9D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020E4B0", func_0020F9E0);
