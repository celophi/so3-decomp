#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002DA0D0.h"


FieldClass15B830::~FieldClass15B830()
{
}

s32 FieldClass15B830::get_default_list_kind()
{
    return 9;
}

void FieldClass15B830::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002DA0D0", update__16FieldClass15B830Fv);

FieldQuad4DA0D0 func_002DACE0(FieldQuad4DA0D0* destination, const FieldQuad4DA0D0* source)
{
    *destination = *source;
    return *destination;
}

FieldCopyRecordDestDA0D0* func_002DAD30(FieldCopyRecordDestDA0D0* destination, const FieldCopyRecordSourceDA0D0* source)
{
    destination->unk00 = source->unk00;
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk10 = source->unk10;
    destination->unk20 = source->unk20;
    destination->unk30 = source->unk30;
    destination->unk40 = source->unk40;
    destination->unk50 = source->unk50;
    destination->unk60 = source->unk60;
    destination->unk70 = source->unk70;
    destination->unk74 = source->unk74;
    destination->unk78 = source->unk78;
    destination->unk7c = source->unk7c;
    destination->unk80 = source->unk80;
    destination->unk81 = source->unk81;
    return destination;
}

void FieldClass15B830::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

/** @brief Initialize the inherited resource loader. */
inline FieldHeapSceneResourceLoader::FieldHeapSceneResourceLoader()
{
}

/** @brief Pause the field, drop pending loaders and queue a load of resource 0x156. */
FieldClass15B830::FieldClass15B830()
{
    void* previous_heap;
    FieldContextResourceLoader* created;

    stop_requested = false;
    unk20 = 0;
    unk24 = g_field_context_ref->context->unk08->unkb8;
    func_001DE470(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), 1);
    g_field_context_ref->context->unkde_1 = 1;
    field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), -1);
    loader = new FieldClass157240;
    created = loader;

    if (created->unk30_0)
    {
        if (created->requests != 0)
        {
            delete[] created->requests;
        }

        created->requests = new (0) FieldSceneResourceRequest[3];
    }
    else
    {
        previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (created->requests != 0)
        {
            delete[] created->requests;
        }

        created->requests = new (0) FieldSceneResourceRequest[3];
        resident_exchange_allocation_heap(previous_heap);
    }

    created->request_capacity = 3;
    func_00271C60(loader, 0x156, 2);
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(loader);
    ResidentContextObject52* state = g_field_context_ref->context->unk44;
    state->unk51_6 = 1;
    state->unk51_1 = 1;
}


// TODO: Defined after FieldClass15B830's constructor because the game calls this copy
// there instead of inlining it. Inlining it whole needs the unit's level 6.
/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    unk40 = 0;

    load_kind = 1;

    reset_requests();
}
