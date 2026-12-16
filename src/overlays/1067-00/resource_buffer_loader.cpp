#include "include_asm.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/utility.h"

/** @brief Destroy the object. */
FieldClass15B1D0::~FieldClass15B1D0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass15B1D0::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass15B1D0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** Partial field context member at offset 0x14 with an attached object at 0x300. */
struct FieldContextOwner2D4D80
{
    u8 unk00[0x300];
    FieldListObject* unk300;
};

/** @brief Run the field shutdown once the load has finished and a stop was requested. */
void FieldClass15B1D0::update()
{
    resident_get_entry_table(resident_get_system());
    ResidentContext* context = g_field_context_ref->context;
    FieldClass1522C0* manager = static_cast<FieldClass1522C0*>(context->unk34);

    switch (stage)
    {
    case 0:
        func_001DEF70(reinterpret_cast<FieldClass150060*>(context->unk04), 0);
        func_0027C020(g_field_context_ref->context->unk58);
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        stage++;
        break;

    case 2:
    {
        if (func_0027B5F0(reinterpret_cast<FieldList27B5F0*>(context->unk58)))
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->unk24))
        {
            return;
        }

        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->func_001DD730();
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        g_field_context_ref->context->unk4c->func_001DD730();
        g_field_context_ref->context->unk68->func_001DD730();
        field_clear_object_slots(g_field_context_ref->context->object_slots);
        func_0021F760(manager);
        func_002D4A30(reinterpret_cast<FieldClass150A20*>(g_field_context_ref->context->unk68));

        FieldContextOwner2D4D80* owner = static_cast<FieldContextOwner2D4D80*>(g_field_context_ref->context->unk14);

        if (owner->unk300 != 0)
        {
            lib_object_detach_owner(owner->unk300);
            owner->unk300->func_001DD7B0();
            owner->unk300 = 0;
        }

        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, 0);
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
        LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
        extra->enabled = 0;
        extra->display = 0;
        D_001B6550 = 0;
        stage++;
        break;
    }

    default:
        stage++;
        break;
    }

    if (stage > 2 && stop_requested && receiver.done)
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
        g_field_context_ref->context->unk80 = buffer;
        g_update_list->append_node(new (0) FieldShutdownSequence, -1);
    }
}

/**
 * @brief Request a stop.
 * @param arg Unused.
 */
void FieldClass15B1D0::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

/** @brief Queue resource 2 into a new buffer, add a FieldClass1530A0 reporting here and start the level fade. */
FieldClass15B1D0::FieldClass15B1D0()
{
    receiver.done = 0;
    u32 size = (resident_get_resource_size(g_resource_archive, 2) + 0x7FF) & ~0x7FF;
    void* previous_heap = resident_exchange_allocation_heap(0);
    buffer = new (0) u8[size];
    resident_exchange_allocation_heap(previous_heap);
    resident_queue_resource_request(g_resource_queue, 2, buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);

    FieldClass1530A0* fade = new FieldClass1530A0(-1, 2);
    fade->unk18 = this;
    g_update_list->append_node(fade, -1);

    func_0027C180(g_field_context_ref->context->unk58, 100.0f, 0.0f);
    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, 0, 0);
    g_field_context_ref->context->unkdd.unk5 = 1;
    stop_requested = 0;
    stage = 0;
}
