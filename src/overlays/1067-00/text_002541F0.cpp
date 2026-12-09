#include "include_asm.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002541F0.h"

/** Partial resident context with a flag byte at offset 0xDF. */
typedef struct FieldContextDF
{
    u8 unk00[0xDF];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 rest : 6;
} FieldContextDF;

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass1537C0::get_default_list_kind()
{
    return 3;
}

/** @brief Detach from the owning list and queue the object for release. */
void FieldClass1537C0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002541F0", func_00254230);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002541F0", func_001DDB30__16FieldClass1537C0FPv);

/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 func_00254BD0(void* camera)
{
    return ((FieldContextDF*)g_field_context_ref->context)->bit1 ? 0 : 8;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002541F0", update__16FieldClass1537C0Fv);

/** @brief Release both owned list objects, then destroy the controller. */
FieldClass1537C0::~FieldClass1537C0()
{
    if (unk18)
    {
        unk18->func_001DD7B0();
        unk18 = 0;
    }

    if (unk1c)
    {
        unk1c->func_001DD7B0();
        unk1c = 0;
    }
}

/** @brief Clear the owned objects, the counters and the state bits, and set the distance to ten. */
FieldClass1537C0::FieldClass1537C0()
{
    unk34 = 0;
    unk3c = 0;
    menu = 0;
    unk2c = 1;
    unk51_1 = false;
    unk51_2 = false;
    unk51_3 = false;
    unk51_4 = false;
    unk51_5 = false;
    unk51_6 = false;
    unk51_7 = false;
    unk52_0 = false;
    unk18 = 0;
    unk1c = 0;
    unk20 = 10.0f;
}
