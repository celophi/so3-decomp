#include "include_asm.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/lib/transitions.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_loader_storage.h"

/** Partial resident context with a flag byte at offset 0xDF. */
typedef struct FieldContextDF
{
    u8 unk00[0xDF];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 rest : 6;
} FieldContextDF;

extern "C"
{
    extern FieldLinkGround* D_001B61B4;

    /**
     * @brief Run slot 0x28 on every listed object.
     * @param object Owner of the list.
     */
    void func_00272140(void* object);

    /**
     * @brief Run slot 0x24 on every listed object.
     * @param object Owner of the list.
     */
    void func_0027B2C0(ResidentContextObject58* object);

    /**
     * @brief Fit the camera's screen bounds to the display.
     * @param owner Camera controller.
     */
    void func_00225040(FieldClass152410* owner);

    /**
     * @brief Set a camera's pixel aspect from the display size.
     * @param owner Camera controller.
     * @param camera Camera to update, or null for the controller's own.
     */
    void func_002252D0(FieldClass152410* owner, LibCamera* camera);

    /**
     * @brief Run slot 0x24 on every listed object.
     * @param object Owner of the list.
     */
    void func_002720C0(void* object);

    /**
     * @brief Run slot 0x28 on every listed object.
     * @param object Owner of the list.
     */
    void func_0027B350(ResidentContextObject58* object);

    /**
     * @brief Test whether a timer is still running.
     * @param object Timer.
     * @return Nonzero while it runs.
     */
    s32 func_0022A160(void* object);
}

/** Partial input state with the held buttons. */
struct FieldInputWord
{
    u8 unk00[0x24];
    u32 held;
};

static inline s32 menu_flags()
{
    return ((FieldContextDF*)g_field_context_ref->context)->bit1 ? 0 : 8;
}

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

/** Partial resident entry 2: the party's 0xC4-byte character records. */
struct FieldPartyRecord
{
    s16 id;
    u8 unk02[0xC2];
};

/** Partial resident entry 4: the saved field state. */
struct FieldSavedState
{
    u8 unk00[0x10B];
    u8 unk10b;
    u8 unk10c[0xC698];
    u32 unkC7A4;
    float unkC7A8;
    u8 unkC7AC[4];
    FieldVec4A unkC7B0;
    FieldVec4B unkC7C0;
};

static inline bool object_list_end(const FieldClass150060* list, const FieldClass150060* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

static inline bool add_position(FieldLoaderStorage* storage, const FieldVec4A& position)
{
    if (storage->position_count >= 0x100)
    {
        return false;
    }

    storage->positions[storage->position_count] = position;
    storage->position_count++;
    return true;
}

/**
 * @brief Open a menu on the camera controller and save the field state for it.
 * @param object Camera controller.
 * @param first Menu mode.
 * @param second Menu flags.
 * @param third Fade time; zero or less opens the menu without a fade.
 */
void func_00254230(void* object, s32 first, s32 second, float third)
{
    FieldClass1537C0* camera = static_cast<FieldClass1537C0*>(object);

    if (third <= 0.0f)
    {
        camera->unk24 = 0.0f;
        camera->unk51_4 = false;
    }
    else
    {
        camera->unk24 = 5.0f + third;
        FieldClass152600* fade = func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0,
                                               0x80000000, 1, 0, 0, third, 0.0f, 0.0f);

        if (fade)
        {
            reinterpret_cast<ResidentContext08*>(fade)->unkf5_0 = 1;
        }

        camera->unk51_4 = 1;
        g_field_context_ref->context->time_scale = 0;
        field_update_time_step(g_field_context_ref->context, 0.0f);
    }

    g_field_context_ref->context->unkdd.unk6 = 1;
    camera->unk2c = first;
    camera->unk30 = second;
    void* directory = resident_get_entry_table(resident_get_system());
    FieldPartyRecord* party = reinterpret_cast<FieldPartyRecord*>(resident_find_entry(directory, 2));

    for (s32 i = 0; i < 3; i++)
    {
        camera->unk44[i] = party[i].id;
    }

    camera->unk51_3 = 1;
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
    storage->state = 0;
    memset_guess(storage->commands, 0, sizeof(storage->commands));
    memset_guess(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->unk17e4 = 0;
    storage->buffer.func_003F5AC0();

    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
    FieldClass150060* link = list;

    for (;;)
    {
        link = link->unk08;

        if (object_list_end(list, link))
        {
            break;
        }

        FieldClass150F90* actor = static_cast<FieldClass150F90*>(link);

        if (actor->unk78 & 8)
        {
            FieldVec4A position = actor->unk20;
            *reinterpret_cast<s32*>(&position.w) = actor->unk70;

            if (!add_position(storage, position))
            {
                break;
            }
        }
    }

    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 4));
    FieldClass152430* focus = static_cast<FieldClass152430*>(g_field_context_ref->context->unk18);
    LibMatrix44Value matrix;
    FieldVec4A placement;
    vu0_start_microprogram_720_vf5(&focus->unk30);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    placement.x = 1.0f;
    placement.y = 0.0f;
    placement.z = 0.0f;
    placement.w = 1.0f;
    func_00433730(&matrix, &placement, &placement);
    float heading = func_00142148(placement.z, placement.x);
    placement = focus->unk20;
    placement.w = heading;
    saved->unkC7B0 = placement;
    saved->unkC7C0 = focus->unk50;

    if (g_field_context_ref->context->unk08->current_object)
    {
        saved->unkC7A4 = static_cast<FieldClass154C10*>(g_field_context_ref->context->unk08->current_object)->unk1e0 & 0x3FFF;
    }
    else
    {
        saved->unkC7A4 = 0;
    }

    func_001FEDF0(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));

    if (!camera->unk51_1)
    {
        FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

        for (;;)
        {
            task = static_cast<FieldResourceLoadTask*>(task->unk08);

            if (object_list_end(reinterpret_cast<FieldClass150060*>(&owner->sentinel), task))
            {
                break;
            }

            if ((task->get_load_kind() == 1 || task->get_load_kind() == 2) && task->request_state == 1)
            {
                task->poll_request_release();
            }
        }
    }

    saved->unkC7A8 = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30.unk140.y -
                     static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk30.unk130;

    if (g_field_context_ref->context->unk08->unke0)
    {
        func_0024E7C0(reinterpret_cast<FieldOwner24E860*>(g_field_context_ref->context->unk08->unke0));
    }

    camera->menu = new (0) FieldClass153E00(camera->unk2c, camera->unk30);
    func_00261810(reinterpret_cast<FieldObject261810*>(camera->menu), static_cast<FieldClass1DD400*>(camera), 0);
    g_update_list->append_node(camera->menu, -1);
}

static inline void save_fog(LibRendererPass* saved, const LibRendererPass* pass)
{
    if (saved && pass)
    {
        saved->unka0 = pass->unka0;
        saved->unka4 = pass->unka4;
        saved->unka8 = pass->unka8;
        saved->unkac = pass->unkac;
        saved->unkad = pass->unkad;
        saved->unkaf = pass->unkaf;
        saved->unkae = pass->unkae;
    }
}

static inline void restore_fog(const LibRendererPass* saved, LibRendererPass* pass)
{
    if (pass && saved)
    {
        pass->unka0 = saved->unka0;
        pass->unka4 = saved->unka4;
        pass->unka8 = saved->unka8;
        pass->unkac = saved->unkac;
        pass->unkad = saved->unkad;
        pass->unkaf = saved->unkaf;
        pass->unkae = saved->unkae;
    }
}

/**
 * @brief Close the menu and restore the field.
 * @param arg Restore flags: bit 0 starts the post-menu object, bit 1 resets the field state, bit 3 fades in, with
 *        bit 2 marking resident entry 4.
 */
void FieldClass1537C0::func_001DDB30(void* arg)
{
    u32 flags = reinterpret_cast<u32>(arg);
    unk51_5 = 1;
    func_00258170(g_field_context_ref->context->unk08);
    D_001B61B4 = &reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)->ground;
    g_texture_cache->reset();
    menu = 0;

    if (unk3c)
    {
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_0021DC60(unk3c, unk40);
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 10)
    {
        context->wait_skip_count = 10;
    }

    if (flags & 1)
    {
        ResidentCheckedRecord* record =
            reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (static_cast<u8>(record->unk25_4_5) == 1)
        {
            g_update_list->append_node(new (0) FieldClass15B1D0, -1);
            return;
        }
    }

    if (flags & 2)
    {
        if (g_field_context_ref->context->unk64)
        {
            reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D3920();
        }

        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, 0x3C, 0);
        g_field_context_ref->context->unkde_3 = false;

        if (D_001B6428)
        {
            D_001B6428->func_001EB590();
        }
    }

    if (flags & 8)
    {
        func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0x80000000, 0x80000000, 0, 0, 0,
                      0.0f, 0.0f, 0.0f);

        if (flags & 4)
        {
            FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
            saved->unk10b = (saved->unk10b & ~0x40) | 0x40;
        }
    }

    if (!unk51_1)
    {
        func_00258750(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 1);
        reinterpret_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->enable_objects(0);
        func_001DD9A0(reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 2, 0);

        if (!(flags & 0xA))
        {
            func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0x80000000, 0, 0, 0, 0, 8.0f,
                          0.0f, 0.0f);
            func_0027B2C0(g_field_context_ref->context->unk58);
        }
    }

    g_field_context_ref->context->unkdd.unk1 = false;
    func_00272140(g_field_context_ref->context->unk4c);
    func_002252D0(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), 0);
    func_00225040(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14));

    if (unk51_3)
    {
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);

        if (preloader)
        {
            func_002793F0(reinterpret_cast<FieldEntryOwner293F0*>(preloader));
            preloader->rebuild_requests();
        }
    }

    restore_fog(reinterpret_cast<LibRendererPass*>(unk18), static_cast<LibRenderer*>(g_renderer)->unk4464);
    restore_fog(reinterpret_cast<LibRendererPass*>(unk1c), static_cast<LibRenderer*>(g_renderer)->unk4468);

    if (unk52_0)
    {
        ResidentCheckedRecord* record =
            reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        record->unk23 = unk50;
        unk52_0 = false;
    }
}

/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 func_00254BD0(void* camera)
{
    return menu_flags();
}

/** Draw depth as the menu fade holds it. */
enum FieldDrawDepth
{
    FIELD_DRAW_DEPTH_NONE
};

/** @brief Run the menu fade in and out, and open the menu when its button is pressed. */
void FieldClass1537C0::update()
{
    if (unk51_5 && !unk51_6)
    {
        g_field_context_ref->context->unkdd.unk7 = false;
        g_field_context_ref->context->unkdd.unk6 = false;
        unk51_5 = false;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->unkdd.unk4)
    {
        if (unk18)
        {
            unk18->destroy();
            unk18 = 0;
        }

        if (unk1c)
        {
            unk1c->destroy();
            unk1c = 0;
        }

        return;
    }

    if (context->unkde_1 || context->unkdd.unk5 || func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(context)) || func_00291110(g_field_context_ref) ||
        g_field_context_ref->context->unkde_2 || g_field_context_ref->context->unkdd.unk7)
    {
        return;
    }

    if (!unk18)
    {
        unk18 = new (0) LibClass1726C0;
    }

    if (!unk1c)
    {
        unk1c = new (0) LibClass172630;
    }

    context = g_field_context_ref->context;

    if (context->unkdd.unk6)
    {
        bool done = false;

        if (unk51_4)
        {
            void* transition = reinterpret_cast<FieldClass1516A0*>(context->unk38)->effects.transition;

            if (transition)
            {
                if (!func_0022A160(transition))
                {
                    done = true;
                }
            }
            else
            {
                done = true;
            }
        }
        else
        {
            unk24 -= 1.0f;

            if (unk24 <= 0.0f)
            {
                done = true;
            }
        }

        if (done)
        {
            g_field_context_ref->context->unkdd.unk7 = 1;
            menu->unk2e = 1;
            func_001DD9A0(reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 0, 0);
            func_00258750(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0);
            D_001B61B4 = 0;
            reinterpret_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->enable_objects(1);
            // TODO: My guess is that the depth has its own type; a plain s32 swaps two registers.
            FieldDrawDepth depth;
            FieldScreenTransition* transition = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->effects.transition;

            if (transition)
            {
                depth = static_cast<FieldDrawDepth>(D_001B6694);
                transition->depth = depth;
                transition->unkf0 = 10;
            }

            g_field_context_ref->context->time_scale = 1.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            func_002720C0(g_field_context_ref->context->unk4c);
            func_0027B350(g_field_context_ref->context->unk58);

            if (unk52_0)
            {
                ResidentCheckedRecord* record =
                    reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
                unk50 = record->unk23;
                record->unk23 = 1;
            }

            if (!unk51_7)
            {
                save_fog(reinterpret_cast<LibRendererPass*>(unk18), static_cast<LibRenderer*>(g_renderer)->unk4464);
                save_fog(reinterpret_cast<LibRendererPass*>(unk1c), static_cast<LibRenderer*>(g_renderer)->unk4468);
                static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
                static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
            }

            unk51_7 = false;
            static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->unk34_4 = 1;
        }

        return;
    }

    if (reinterpret_cast<FieldClass1516A0*>(context->unk38)->unk4c8_0 || unk51_0)
    {
        unk51_2 = false;
        return;
    }

    if (!(unk20 <= 0.0f))
    {
        unk51_2 = false;
        unk20 -= 1.0f;
    }
    else
    {
        FieldClass152430* focus = static_cast<FieldClass152430*>(context->unk18);
        u32 pressed = reinterpret_cast<FieldInputWord*>(context->input)->held & (g_field_context_ref->unk04->unk04 & 0xFFFF);

        if (pressed && focus->func_00204420() && !focus->test_unk204(0x200))
        {
            if (unk34)
            {
                reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_0021DC60(unk34, *reinterpret_cast<u32*>(unk38));
            }

            unk51_2 = 1;
        }
    }

    if (unk51_2)
    {
        s32 flags = menu_flags();
        unk51_2 = false;
        resident_sound_play(g_sound, 5, 0, 0, 0x7F, 0x40, 0);
        func_00254230(this, 1, flags, 8.0f);
        return;
    }
}

/** @brief Release both owned list objects, then destroy the controller. */
FieldClass1537C0::~FieldClass1537C0()
{
    if (unk18)
    {
        unk18->destroy();
        unk18 = 0;
    }

    if (unk1c)
    {
        unk1c->destroy();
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
