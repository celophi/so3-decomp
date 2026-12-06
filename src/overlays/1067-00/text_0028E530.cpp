#include "include_asm.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/field_runtime.h"

/** Partial nested state containing three adjacent words. */
typedef struct FieldState5CC
{
    u8 unk00[0x5CC];
    u32 unk5CC;
    u32 unk5D0;
    u32 unk5D4;
} FieldState5CC;

/** Partial field context with a nested state pointer at offset 0x38. */
typedef struct FieldContext38
{
    u8 unk00[0x38];
    FieldState5CC* state;
} FieldContext38;

/** Partial resident state containing a signed word at offset 0x14. */
typedef struct FieldState6648
{
    u8 unk00[0x14];
    s32 unk14;
} FieldState6648;

extern FieldState6648* D_001B6648;


INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028E530);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028E770);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028E840);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028E890);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028F5B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028F690);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028F710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028F8F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028F970);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_0028FFD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002900A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002903D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002904A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_00290580);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_00290620);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002906A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_00290DC0);

s32 func_00291080(const ResidentContextRef* object)
{
    FieldState5CC* state = ((FieldContext38*)object->context)->state;

    if (state != 0)
    {
        if (state->unk5CC != 0)
        {
            return 1;
        }

        if (state->unk5D0 != 0)
        {
            return 1;
        }
    }

    return 0;
}

s32 func_002910D0(void)
{
    s32 result = (0xF2 - D_001B6648->unk14 % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

s32 func_00291110(void* object)
{
    return ((FieldContext38*)g_field_context_ref->context)->state->unk5D4 != 0;
}

/** Partial state object with a flag halfword. */
struct FieldFlags291130
{
    u8 unk00[0x14];
    u16 flags;
};

/** Partial field target with its state object at offset 0x11C. */
struct FieldTarget291130
{
    u8 unk00[0x11C];
    FieldFlags291130* state;
};

/** Partial holder of a field target at offset 0xE0. */
struct FieldHolder291130
{
    u8 unk00[0xE0];
    FieldTarget291130* target;
};

/** Partial owner of a target holder at offset 8. */
struct FieldOwner291130
{
    u8 unk00[8];
    FieldHolder291130* holder;
};

/**
 * @brief Test the first flag of the owner's held target.
 * @param object Receiver whose first word is the owner.
 * @return One when the target exists and its state's first flag is set.
 */
extern "C" s32 func_00291130(FieldOwner291130** object)
{
    FieldTarget291130* target = (*object)->holder->target;

    if (target == 0)
    {
        return 0;
    }

    if (target->state->flags & 1)
    {
        return 1;
    }

    return 0;
}

FieldClass1570D0::~FieldClass1570D0()
{
}

void func_002911D0(FieldState2F0* object)
{
    object->unk2F0 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002911E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_002912C0);

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass157160::get_default_list_kind()
{
    return 3;
}

/** @brief Detach the object and queue it on the resident release queue. */
void FieldClass157160::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_00291450);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0028E530", func_00291690);

/** @brief Run the list window and release this object once it has closed. */
void FieldClass157160::update()
{
    FieldClass157180* list = window;

    if (!list)
    {
        return;
    }

    switch (static_cast<s8>(unk1c))
    {
    case 0:
    {
        ResidentContextObject38* state = g_field_context_ref->context->unk38;

        switch (list->unk13f4)
        {
        case -1:
            state->unk14 = 10.0f;
            return;
        case 0:
        case 2:
            state->unk424 = 0;
            break;
        default:
            state->unk424 = 1;
            break;
        }

        state->unk14 = 0.0f;
        unk1c = 2;
        break;
    }
    case 2:
    {
        u8 closed = list->unk13f8 == 0;

        if (closed)
        {
            if (list)
            {
                list->destroy();
                window = 0;
            }

            func_001DD7B0();
        }

        break;
    }
    }
}

/** @brief Release the window's resource slot and clear the context's reference. */
FieldClass157160::~FieldClass157160()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    g_field_context_ref->context->unk38->unk5d4 = 0;
}

/** @brief Start with no window or resource slot, then open the window. */
FieldClass157160::FieldClass157160()
{
    window = 0;
    resource_slot = 0;
    unk1c = 0;
    func_00291450(this);
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the list window. */
inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldClass157180::~FieldClass157180()
{
}

/**
 * @brief Ignore the chosen item.
 * @param result Chosen item number; unused.
 */
void FieldClass157180::func_004662A0(s32 result)
{
}
