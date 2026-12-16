#include "include_asm.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/main.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_class_1530A0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_00292D20.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/text_002DA0D0.h"

extern "C" void func_00200970(FieldClass150DB0* resource);
extern "C" void func_0025D400(FieldClass153CD0* loader, FieldContextResourceLoader* request, const FieldVec4A* position, const char* name, float value);
extern "C" void func_002721B0(void* object);
extern "C" FieldHeldObject20* D_001B645C;
extern "C" FieldClass150DB0* D_001B6460;
extern "C" FieldClass1514D0* D_001B6464;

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

/**
 * @brief Copy a camera motion.
 * @param motion Motion to fill.
 * @param source Motion to copy.
 */
static inline void copy_motion(FieldClass1514D0* motion, const FieldClass1514D0* source)
{
    *motion = *source;
}

// TODO: The game calls the vector assignments inside the inlined motion copy, which only an inline depth of two
// gives; find the original setting.
#pragma push
#pragma inline_depth(2)
/** @brief Step the shutdown: save the script and camera motion, release the field's objects, then load the menu scene. */
void FieldClass15B830::update()
{
    resident_get_entry_table(resident_get_system());
    FieldClass153590* rings;
    ResidentContext* context = g_field_context_ref->context;
    rings = static_cast<FieldClass153590*>(context->unk40);

    switch (state)
    {
    case 0:
        if (rings_pending(rings))
        {
            break;
        }

        if (!D_001B6460)
        {
            func_0021F760(static_cast<FieldClass1522C0*>(context->unk34));
            D_001B6460 = new FieldClass150DB0;
            resident_remove_entry(resident_get_entry_table(resident_get_system()), 5);
            func_0027C020(g_field_context_ref->context->unk58);

            {
                FieldClass1502A0* saved = &D_001B6460->list0;
                FieldClass1502A0* source = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
                FieldClass150060* current;
                FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&source->sentinel)->unk08;

                for (;;)
                {
                    current = node;

                    if (reinterpret_cast<FieldClass150060*>(&source->sentinel) == node)
                    {
                        break;
                    }

                    node = node->unk08;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            {
                FieldClass1502A0* saved = &D_001B6460->list5;
                FieldClass1502A0* source = static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34);
                FieldClass150060* current;
                FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&source->sentinel)->unk08;

                for (;;)
                {
                    current = node;

                    if (reinterpret_cast<FieldClass150060*>(&source->sentinel) == node)
                    {
                        break;
                    }

                    node = node->unk08;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
            D_001B6464 = new (0) FieldClass1514D0;
            resident_exchange_allocation_heap(previous_heap);
            copy_motion(D_001B6464, &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30);
            state_saved = true;
        }
        else
        {
            state_saved = false;
        }

        state++;
        break;
    case 1:
        func_002721B0(context->unk4c);
        state++;
        break;
    case 2:
        func_0027C020(context->unk58);
        state++;
        break;
    case 3:
    {
        ResidentContextObject58* music = context->unk58;
        unk28 = music->unk1b4;
        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 60, 0);
        state++;
        break;
    }
    case 4:
        func_00217D20(reinterpret_cast<FieldClass151D40*>(context->unk38));
        state++;
        break;
    case 6:
        reinterpret_cast<FieldClass1516A0*>(context->unk38)->clear_field_requests(-1, 1);
        state++;
        break;
    case 8:
        func_001DEF00(static_cast<FieldFlaggedListObject*>(context->unk04));
        state++;
        break;
    case 0xA:
        static_cast<FieldClass154E90*>(context->unk54)->release_objects();
        state++;
        break;
    case 0xC:
    {
        FieldClass152410* camera = static_cast<FieldClass152410*>(context->unk14);

        if (camera->depth_of_field)
        {
            lib_object_detach_owner(camera->depth_of_field);
            camera->depth_of_field->destroy();
            camera->depth_of_field = 0;
        }

        state++;
        break;
    }
    case 0xE:
    {
        FieldHeldObject20* held = D_001B645C;

        if (held)
        {
            func_0027E7D0(held);
            held->unk250 = 0;
        }

        state++;
        break;
    }
    case 0x10:
    {
        FieldClass1530A0* next = new FieldClass1530A0(0x156, 0x36);
        g_update_list->append_node(next, -1);
        next->unk18 = this;
        state++;
        break;
    }
    case 0x12:
        if (func_0027B5F0(reinterpret_cast<FieldList27B5F0*>(context->unk58)))
        {
            break;
        }

        state++;
        break;
    case 0x14:
        if (resident_sound_bank_set_get_pending(context->unk24))
        {
            break;
        }

        state++;
        break;
    case 0x16:
        if (rings_pending(rings))
        {
            break;
        }

        state++;
        break;
    case 0x18:
        state++;
        break;
    case 0x1A:
        func_002D4A30(reinterpret_cast<FieldClass150A20*>(context->unk68));
        state++;
        break;
    case 0x1C:
        func_00258860(reinterpret_cast<FieldClass153CD0*>(context->unk08), 0, 0);
        state++;
        break;
    case 0x1E:
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
        state++;
        break;
    case 0x20:
        resident_sound_free_read_ahead(g_sound);
        state++;
        break;
    case 0x22:
        func_00428B90(1);
        func_004288C0(1);
        state++;
        break;
    case 0x24:
        state++;
        break;
    case 0x28:
        func_00200970(D_001B6460);
        D_001B6460->unk8cc = g_field_context_ref->context->unkd0;
        state++;
        break;
    case 0x2A:
    {
        if (!stop_requested)
        {
            break;
        }

        func_0021F760(static_cast<FieldClass1522C0*>(context->unk34));
        FieldClass150F90* head = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk04);
        FieldClass150F90* object = head;

        for (;;)
        {
            object = static_cast<FieldClass150F90*>(object->unk08);

            if (!object || head == object)
            {
                break;
            }

            if (object->unk70)
            {
                object->unk70 |= 0x80000000;
            }
        }

        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
        static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk6d3_2 = true;
        ResidentContextObject52* receiver = g_field_context_ref->context->unk44;
        receiver->unk51_6 = false;
        receiver->unk51_7 = true;

        if (receiver->unk28)
        {
            func_002610E0(receiver->unk28);
        }

        state++;
        break;
    }
    case 0x2C:
        if (!reinterpret_cast<FieldClass1516A0*>(context->unk38)->effects.transition
            || func_0022A160(reinterpret_cast<FieldClass1516A0*>(context->unk38)->effects.transition))
        {
            func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }

        if (g_field_context_ref->context->unkdd.unk7)
        {
            break;
        }

        {
            FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);
            func_0025D400(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), loader, &position, 0, 0.0f);
        }

        state++;
        break;
    case 0x2E:
    {
        if (context->unk08->unk60 & 1)
        {
            break;
        }

        loader->request_removal();
        FieldObject1573A0* next = new (0) FieldObject1573A0;
        next->set_source(reinterpret_cast<FieldObject1573A0Source*>(D_001B6460));
        next->unk24 = unk28;
        g_update_list->append_node(next, -1);
        g_field_context_ref->context->unkde_1 = false;
        func_001DD7B0();
        break;
    }
    default:
        state++;
        break;
    }
}

#pragma pop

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
    state = 0;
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
