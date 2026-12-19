#include "include_asm.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transitions.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/lib/heap_probe.h"

/** Partial resident context with a flag byte at offset 0xDF. */
typedef struct FieldContextDF
{
    u8 unk00[0xDF];
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 rest : 6;
} FieldContextDF;

    extern FieldLinkGround* D_001B61B4;

    /**
     * @brief Run slot 0x28 on every listed object.
     * @param object Owner of the list.
     */
    void field_controllers_clear_attached_flag(void* object);

    /**
     * @brief Run slot 0x24 on every listed object.
     * @param object Owner of the list.
     */
    void field_controllers_set_attached_flag(void* object);

static inline s32 menu_flags()
{
    return ((FieldContextDF*)g_field_context_ref->context)->bit1 ? 0 : 8;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldMenuCamera::get_default_list_kind()
{
    return 3;
}

/** @brief Detach from the owning list and queue the object for release. */
void FieldMenuCamera::release()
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

/** Partial resident entry 4: the progress record the menus read. */
struct FieldMenuRecord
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
 * @brief Open a field menu: fade out (or not), stop field time, save the party and the field state, and start the menu
 * once the fade is done.
 * @param object Menu camera.
 * @param requested_menu FieldMenuId to open.
 * @param argument Menu argument (menu flags).
 * @param fade_duration Fade time; zero or less opens the menu without a fade.
 */
void open_field_menu(void* object, s32 requested_menu, s32 argument, float fade_duration)
{
    FieldMenuCamera* camera = static_cast<FieldMenuCamera*>(object);

    if (fade_duration <= 0.0f)
    {
        camera->fade_timer = 0.0f;
        camera->fading = false;
    }
    else
    {
        camera->fade_timer = 5.0f + fade_duration;
        FieldColorTransition* fade = start_screen_transition(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0,
                                               0x80000000, 1, 0, 0, fade_duration, 0.0f, 0.0f);

        if (fade)
        {
            reinterpret_cast<ResidentContextLoader*>(fade)->unkf5_0 = 1;
        }

        camera->fading = 1;
        g_field_context_ref->context->time_scale = 0;
        field_update_time_step(g_field_context_ref->context, 0.0f);
    }

    g_field_context_ref->context->state_flags.menu_open = 1;
    camera->requested_menu = requested_menu;
    camera->menu_argument = argument;
    void* directory = resident_get_entry_table(resident_get_system());
    FieldPartyRecord* party = reinterpret_cast<FieldPartyRecord*>(resident_find_entry(directory, 2));

    for (s32 i = 0; i < 3; i++)
    {
        camera->party_ids[i] = party[i].id;
    }

    camera->unk51_3 = 1;
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
    storage->state = 0;
    memset_guess(storage->commands, 0, sizeof(storage->commands));
    memset_guess(storage->positions, 0, sizeof(storage->positions));
    storage->position_count = 0;
    storage->command_count = 0;
    storage->battle_result = 0;
    storage->battle_setup.func_003F5AC0();

    FieldListLinks* list = reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
    FieldListLinks* link = list;

    for (;;)
    {
        link = link->next;

        if (object_list_end(list, link))
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(link);

        if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldVec4A position = actor->position;
            *reinterpret_cast<s32*>(&position.w) = actor->object_id;

            if (!add_position(storage, position))
            {
                break;
            }
        }
    }

    FieldMenuRecord* saved = reinterpret_cast<FieldMenuRecord*>(resident_find_entry(directory, 4));
    FieldActor* focus = static_cast<FieldActor*>(g_field_context_ref->context->player);
    LibMatrix44Value matrix;
    FieldVec4A placement;
    vu0_start_microprogram_720_vf5(&focus->rotation);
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
    placement = focus->position;
    placement.w = heading;
    saved->unkC7B0 = placement;
    saved->unkC7C0 = focus->color;

    if (g_field_context_ref->context->loader->current_object)
    {
        saved->unkC7A4 = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->map_flags & 0x3FFF;
    }
    else
    {
        saved->unkC7A4 = 0;
    }

    release_script_label(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));

    if (!camera->invention_info_open)
    {
        FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

        for (;;)
        {
            task = static_cast<FieldResourceLoadTask*>(task->next);

            if (object_list_end(reinterpret_cast<FieldListLinks*>(&owner->sentinel), task))
            {
                break;
            }

            if ((task->get_load_kind() == 1 || task->get_load_kind() == 2) && task->request_state == 1)
            {
                task->poll_request_release();
            }
        }
    }

    saved->unkC7A8 = static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion.rotation.y -
                     static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion.heading;

    if (g_field_context_ref->context->loader->map_window)
    {
        field_map_release_texts(reinterpret_cast<FieldMapWindowTexts*>(g_field_context_ref->context->loader->map_window));
    }

    camera->menu = new (0) FieldMenuOwner(camera->requested_menu, camera->menu_argument);
    field_set_menu_callback(reinterpret_cast<FieldMenuCallbackView*>(camera->menu), static_cast<FieldCallback*>(camera), 0);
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
void FieldMenuCamera::on_notify(void* arg)
{
    u32 flags = reinterpret_cast<u32>(arg);
    unk51_5 = 1;
    create_screen_text_drawer(g_field_context_ref->context->loader);
    D_001B61B4 = &reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->ground;
    g_texture_cache->reset();
    menu = 0;

    if (close_packet_offset)
    {
        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->select_packet(close_packet_offset, close_packet);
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
            g_update_list->append_node(new (0) FieldProgramExit, -1);
            return;
        }
    }

    if (flags & 2)
    {
        if (g_field_context_ref->context->item_panel)
        {
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->reset_timer();
        }

        switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), -1, 0x3C, 0);
        g_field_context_ref->context->action_prompt_active = false;

        if (D_001B6428)
        {
            D_001B6428->reset_target();
        }
    }

    if (flags & 8)
    {
        start_screen_transition(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0x80000000, 0x80000000, 0, 0, 0,
                      0.0f, 0.0f, 0.0f);

        if (flags & 4)
        {
            FieldMenuRecord* saved = reinterpret_cast<FieldMenuRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
            saved->unk10b = (saved->unk10b & ~0x40) | 0x40;
        }
    }

    if (!invention_info_open)
    {
        reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->set_scene_visible(1);
        reinterpret_cast<FieldEffectList*>(g_field_context_ref->context->effects)->set_objects_hidden(0);
        reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_set_actors_visible(2, 0);

        if (!(flags & 0xA))
        {
            start_screen_transition(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0x80000000, 0, 0, 0, 0, 8.0f,
                          0.0f, 0.0f);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->resume_sounds();
        }
    }

    g_field_context_ref->context->state_flags.restore_active = false;
    field_controllers_clear_attached_flag(g_field_context_ref->context->controllers);
    static_cast<FieldCamera*>(g_field_context_ref->context->camera)->set_pixel_aspect(0);
    static_cast<FieldCamera*>(g_field_context_ref->context->camera)->fit_screen_bounds();

    if (unk51_3)
    {
        FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->battle_preloader);

        if (preloader)
        {
            forget_unbuffered_reads(reinterpret_cast<FieldEntryOwner293F0*>(preloader));
            preloader->rebuild_requests();
        }
    }

    restore_fog(reinterpret_cast<LibRendererPass*>(unk18), static_cast<LibRenderer*>(g_renderer)->unk4464);
    restore_fog(reinterpret_cast<LibRendererPass*>(unk1c), static_cast<LibRenderer*>(g_renderer)->unk4468);

    if (map_mode_saved)
    {
        ResidentCheckedRecord* record =
            reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        record->map_mode = saved_map_mode;
        map_mode_saved = false;
    }
}

/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 get_menu_flags(void* camera)
{
    return menu_flags();
}

/** Draw depth as the menu fade holds it. */
enum FieldDrawDepth
{
    FIELD_DRAW_DEPTH_NONE
};

/** @brief Run the menu fade in and out, and open the menu when its button is pressed. */
void FieldMenuCamera::update()
{
    if (unk51_5 && !keep_menu_active)
    {
        g_field_context_ref->context->state_flags.menu_active = false;
        g_field_context_ref->context->state_flags.menu_open = false;
        unk51_5 = false;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->state_flags.battle_starting)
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

    if (context->is_suspended || context->state_flags.exit_pending || reinterpret_cast<FieldDiscNoticeContext*>(context)->field_is_disc_notice_shown() ||
        field_list_window_open(g_field_context_ref) || g_field_context_ref->context->transition_active || g_field_context_ref->context->state_flags.menu_active)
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

    if (context->state_flags.menu_open)
    {
        bool done = false;

        if (fading)
        {
            void* transition = reinterpret_cast<FieldDisplayScript*>(context->script)->effects.transition;

            if (transition)
            {
                if (!is_transition_running(transition))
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
            fade_timer -= 1.0f;

            if (fade_timer <= 0.0f)
            {
                done = true;
            }
        }

        if (done)
        {
            g_field_context_ref->context->state_flags.menu_active = 1;
            menu->field_hidden = 1;
            reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_set_actors_visible(0, 0);
            reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->set_scene_visible(0);
            D_001B61B4 = 0;
            reinterpret_cast<FieldEffectList*>(g_field_context_ref->context->effects)->set_objects_hidden(1);
            // TODO: My guess is that the depth has its own type; a plain s32 swaps two registers.
            FieldDrawDepth depth;
            FieldScreenTransition* transition = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->effects.transition;

            if (transition)
            {
                depth = static_cast<FieldDrawDepth>(D_001B6694);
                transition->depth = depth;
                transition->unkf0 = 10;
            }

            g_field_context_ref->context->time_scale = 1.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            field_controllers_set_attached_flag(g_field_context_ref->context->controllers);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->suspend_sounds();

            if (map_mode_saved)
            {
                ResidentCheckedRecord* record =
                    reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
                saved_map_mode = record->map_mode;
                record->map_mode = 1;
            }

            if (!fog_cleared)
            {
                save_fog(reinterpret_cast<LibRendererPass*>(unk18), static_cast<LibRenderer*>(g_renderer)->unk4464);
                save_fog(reinterpret_cast<LibRendererPass*>(unk1c), static_cast<LibRenderer*>(g_renderer)->unk4468);
                static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
                static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
            }

            fog_cleared = false;
            static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->hidden = 1;
        }

        return;
    }

    if (reinterpret_cast<FieldDisplayScript*>(context->script)->event_mode || menu_locked)
    {
        open_requested = false;
        return;
    }

    if (!(button_delay <= 0.0f))
    {
        open_requested = false;
        button_delay -= 1.0f;
    }
    else
    {
        FieldActor* focus = static_cast<FieldActor*>(context->player);
        u32 pressed = reinterpret_cast<FieldInputWord*>(context->input)->held & (g_field_context_ref->settings_record->menu_button & 0xFFFF);

        if (pressed && focus->is_active() && !focus->has_actor_flags(ACTOR_FLAG_ON_EDGE))
        {
            if (open_packet_offset)
            {
                reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->select_packet(open_packet_offset, *reinterpret_cast<u32*>(open_packet));
            }

            open_requested = 1;
        }
    }

    if (open_requested)
    {
        s32 flags = menu_flags();
        open_requested = false;
        resident_sound_play(g_sound, 5, 0, 0, 0x7F, 0x40, 0);
        open_field_menu(this, 1, flags, 8.0f);
        return;
    }
}

/** @brief Release both owned list objects, then destroy the controller. */
FieldMenuCamera::~FieldMenuCamera()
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
FieldMenuCamera::FieldMenuCamera()
{
    open_packet_offset = 0;
    close_packet_offset = 0;
    menu = 0;
    requested_menu = 1;
    invention_info_open = false;
    open_requested = false;
    unk51_3 = false;
    fading = false;
    unk51_5 = false;
    keep_menu_active = false;
    fog_cleared = false;
    map_mode_saved = false;
    unk18 = 0;
    unk1c = 0;
    button_delay = 10.0f;
}
