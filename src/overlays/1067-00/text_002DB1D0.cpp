#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002DB1D0.h"


FieldClass15B860::~FieldClass15B860()
{
}

s32 FieldClass15B860::get_default_list_kind()
{
    return 5;
}

void FieldClass15B860::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DB1D0", update__16FieldClass15B860Fv);

void FieldClass15B860::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

FieldClass15B860::FieldClass15B860(void* source)
{
    this->source = source;
    state = 0;
    stop_requested = 0;
    unk54 = 0;
    g_field_context_ref->context->unkde_1 = 1;
    g_field_context_ref->context->unk44->unk51_1 = 0;
}
