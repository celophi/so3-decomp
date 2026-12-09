#include "include_asm.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002BE0A0.h"
#include "overlays/1067-00/text_002BEB60.h"
#include "overlays/1067-00/text_00200710.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/text_00272360.h"


/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
extern "C" void func_002BE0A0(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
}

FieldClass159B60::~FieldClass159B60()
{
}

s32 func_002BE180(const FieldObject159B60* object)
{
    return 3;
}

void func_002BE190(FieldObject159B60* object)
{
    object->current = 0;
}

float func_002BE1A0(const FieldObject159B60* object)
{
    return 2500.0f;
}

u8 func_002BE1C0(const FieldObject159B60* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE1D0);

void func_002BE410(FieldObject159B60* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE420);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE600);

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldClass159DD0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/**
 * @brief Update the controller: on the first update, create its grid object and add it to the field's list;
 * if the allocation fails, try again next update.
 */
void FieldClass159E10::update()
{
    if (unk1C_0)
    {
        return;
    }

    if (unk20 == 0)
    {
        unk20 = new FieldClass159DD0;

        if (unk20 == 0)
        {
            return;
        }

        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(unk20, -1);
    }

    unk1C_0 = 1;
}
