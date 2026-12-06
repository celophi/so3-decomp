#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_00200710.h"

/** Partial listed object with a signed use count at offset 0x4D5. */
struct FieldCountedObject4D5
{
    u8 unk00[0x4D5];
    s8 unk4d5;
};


// TODO: Out of line in other units but inlined here, so it is only inline in this unit.
inline FieldClass152740::~FieldClass152740()
{
}

/** @brief Destroy the object through its base chain. */
FieldClass155810::~FieldClass155810()
{
}

void FieldClass155810::func_slot20()
{
    FieldClass152740::func_slot20();
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass155810::func_001DD7B0()
{
    if (unk14 != 0)
    {
        FieldCountedObject4D5* found = reinterpret_cast<FieldCountedObject4D5*>(
            func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, unk270, 0x10000));

        if (found != 0 && found->unk4d5 > 0)
        {
            found->unk4d5--;
        }
    }

    delete this;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027D570);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027D760);

/** @brief Update the base, then place the target at this object's position. */
void FieldClass155B40::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        FieldVec4A position = unk30;
        position.w = 10000.0f;
        *reinterpret_cast<FieldVec4B*>(&unk18->bounding_sphere) = position;
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
 * @param target Linked image model.
 */
void FieldClass155B40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 7);
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027DBD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027DFF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027E190);

/**
 * @brief Set up the linked image model: primitive 2, fog on, flags.
 * @param target Linked image model.
 */
void FieldClass155D20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027E350);
