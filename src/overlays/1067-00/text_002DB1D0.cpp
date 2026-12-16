#include "include_asm.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_loader_state.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002DB1D0.h"

extern "C" FieldContextResourceLoader* func_00258980(FieldClass153CD0* loader, s32 resource_index, u8 policy);
extern "C" void func_0025D400(FieldClass153CD0* loader, FieldContextResourceLoader* request, const FieldVec4A* position, const char* name, float heading);
extern "C" void func_0027B6D0(FieldClass1557B0* object);
extern "C" FieldClass150DB0* D_001B6460;
extern "C" FieldClass1514D0* D_001B6464;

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

/**
 * @brief Find the retained loader state.
 * @param entries Resident entry table.
 * @return The loader state, entry 6 of the table.
 */
static inline FieldLoaderState* loader_state(void* entries)
{
    return reinterpret_cast<FieldLoaderState*>(resident_find_entry(entries, 6));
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
/** @brief Step the sequence: restore the saved script, wait for the loader, restore the camera motion, then finish. */
void FieldClass15B860::update()
{
    void* entries = resident_get_entry_table(resident_get_system());

    switch (state)
    {
    case 0:
    {
        FieldNameSection* section;
        FieldClass152350* player = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);
        section = (FieldNameSection*)resident_find_entry(entries, 4);
        FieldVec4A position = section->unkC7B0;
        func_00227610(player, position.w, 0.0f);
        position.w = 1.0f;
        player->func_00205710(&position);
        player->unk6d3_2 = false;
        s32 flags = section->unkbb;
        flags &= ~0x80;
        section->unkbb = flags;
        g_field_context_ref->context->unk4c->func_001DD730();
        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, 0);
        loader_state(entries)->state = 6;
        FieldClass150DB0* saved = D_001B6460;
        resident_store_entry(entries, saved, 5);
        D_001B6460 = 0;
        FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);
        script->func_00217AD0(0, 0, 0);
        lib_object_detach_owner(script);
        const FieldClass150DC0* saved_script = &saved->script;
        static_cast<FieldClass150DC0&>(*script) = *saved_script;
        script->owner = 0;
        g_update_list->append_node(script, -1);
        g_field_runtime->character_names = script;
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        memcpy_guess(camera->camera_name, saved->camera_name, 0x10);
        camera->camera_name[0x10] = 0;
        camera->unk36e = 0;
        loader = func_00258980(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), resource_index, 2);
        loader->completion_callback = this;

        if (loader->request_state == 5)
        {
            state = 2;
            break;
        }

        state++;
    }
    case 1:
        if (!stop_requested)
        {
            break;
        }

        state++;
    case 2:
        if (reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->node_count)
        {
            func_0027B6D0(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58));
            break;
        }

        loader_state(entries)->state = 6;
        func_0025D400(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), loader, 0, 0, 0.0f);
        g_field_context_ref->context->unkdd.unk1 = 1;
        state++;
        break;
    case 3:
        if (g_field_context_ref->context->unk08->unk60 & 1)
        {
            break;
        }

        if (g_field_context_ref->context->unk08->current_object)
        {
            FieldClass150060* head = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
            FieldClass150060* object = head;

            for (;;)
            {
                object = object->unk08;

                if (!object || head == object)
                {
                    break;
                }

                static_cast<FieldClass150F90*>(object)->unk70 &= 0x7FFFFFFF;

                if (static_cast<FieldClass150F90*>(object)->unk78 & 4)
                {
                    static_cast<FieldClass150EB0*>(object)->unk310.unk50 = 0;
                }
            }

            FieldClass1514D0* saved = D_001B6464;
            FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
            FieldClass1514D0* motion = &camera->unk30;
            LibPositionTransform* source = motion->unk00;
            copy_motion(motion, saved);
            motion->unk00 = source;
            saved->unk90 = 0;
            saved->unk00 = 0;
            saved->unk04 = 0;
            saved->unk08 = 0;
            unk40 = saved->unk10;
            delete saved;
            motion->unk04->func_001DD730();
            motion->unk04->unk78 = 0.0f;
            FieldClass150D00* view = &camera->unk250;
            view->unk04->func_001DD730();
            view->unk04->unk78 = 0.0f;
            loader->request_removal();
            state++;
            break;
        }

        {
            s32 i;
            FieldClass150EB0* player = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);
            player->func_00204E40(0);
            player->func_00228DD0();
            FieldClass1502E0* motion = player->unk3a0;

            if (motion)
            {
                motion->unk7c = 0;

                for (i = 0; i < 2; i++)
                {
                    if (motion->unk80[i])
                    {
                        motion->unk80[i]->func_001DD7B0();
                        motion->unk80[i] = 0;
                    }
                }
            }

            func_00201FF0(g_field_context_ref->context->unk2c, 0);
            loader = func_00258980(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), resource_index, 1);
            loader->completion_callback = this;
            state = 1;
            stop_requested = false;
            loader_state(entries)->state = 6;
        }

        break;
    case 4:
    {
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

        if (camera->unk36e == 1)
        {
            if (camera->is_switching())
            {
                break;
            }

            camera->unk30.unk10 = unk40;
            camera->unk30.unk30 = unk40;
        }

        g_field_context_ref->context->unkde_1 = false;
        func_001DD7B0();
        resident_sound_stop_all(g_sound, 0);

        if (unk54)
        {
            unk54->func_001DDB30(0);
        }

        break;
    }
    }
}
#pragma pop

void FieldClass15B860::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

FieldClass15B860::FieldClass15B860(s32 resource_index)
{
    this->resource_index = resource_index;
    state = 0;
    stop_requested = 0;
    unk54 = 0;
    g_field_context_ref->context->unkde_1 = 1;
    g_field_context_ref->context->unk44->unk51_1 = 0;
}
