#include "include_asm.h"
#include "align.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/sound.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_alert_manager_cpp_name[];

extern u8 D_30EC50[];

static const float NOTICE_PANEL_WIDTH = 200.0f;
static const float NOTICE_TICKS = 480.0f;

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldStatusPanel::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Point a resource widget at an image and frame and request a refresh.
 * @param widget Resource widget.
 * @param source Image source.
 * @param format Drawing format to copy.
 * @param frame Animation frame.
 */
static inline void set_widget_image(LibImageWidget* widget, void* source, const LibImageFormat* format,
                                    u32 frame)
{
    widget->source = source;
    widget->format.texture_base = format->texture_base;
    widget->format.clut_base = format->clut_base;
    widget->format.buffer_width = format->buffer_width;
    widget->format.pixel_format = format->pixel_format;
    widget->format.width_log2 = format->width_log2;
    widget->format.height_log2 = format->height_log2;
    widget->start_frame = frame;
    widget->reload_pending = 1;
    widget->needs_redraw = 1;
}

/**
 * @brief Point every widget that wants it at the table entry's image.
 * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
 */
void FieldStatusPanel::on_notify(void* arg)
{
    LibImageFormat format;

    if (!active)
    {
        return;
    }

    if (!static_cast<FieldImageUploadBatch*>(arg)->unpack_entry(entry_index, &format))
    {
        return;
    }

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        if (widgets[i]->enabled)
        {
            set_widget_image(widgets[i], D_30EC50, &format, i);
        }
    }
}

/**
 * @brief Release the texture of the entry's image and empty the entry.
 * @param index Entry index; negative values are ignored.
 */
inline void FieldImageUploadBatch::release_entry(s32 index)
{
    if (index < 0)
    {
        return;
    }

    FieldImageBatchEntry* table = entries;
    void*& buffer = table[index].image_buffer;

    if (buffer == 0)
    {
        return;
    }

    if (buffer != 0)
    {
        FieldImageFile* file =
            reinterpret_cast<FieldImageFile*>(align_128(buffer));
        const u32* key = reinterpret_cast<const u32*>(file->header.name);
        g_texture_cache->release_texture(key[0], key[1]);
    }

    buffer = 0;
    entries[index].hook = 0;
}

/** @brief Deactivate the object and release its batch entry. */
inline void FieldStatusPanel::release_batch_entry()
{
    needs_image_entry = 1;
    active = 0;

    FieldImageUploadBatch* batch = upload_batch;

    if (batch != 0 && entry_index != -1)
    {
        batch->release_entry(entry_index);
        entry_index = -1;
    }
}

/**
 * @brief Deactivate the object and release its batch entry.
 * @param object Object to deactivate.
 */
void deactivate_and_release(FieldStatusPanel* object)
{
    object->release_batch_entry();
}

/** Image rectangle of one of the notices, as listed at g_notice_images. */
struct FieldNoticeImage
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 width;
    u16 height;
    u8 unk0c[4];
};

extern const FieldNoticeImage g_notice_images[STATUS_NOTICE_COUNT];
extern const s16 g_inventor_notice_flags[LIB_FIRST_PARTY_INVENTOR - 1];
extern LibGameState* g_game_state;

// TODO: game_state.h returns this as a byte, but here the result is never masked, so I declare it as a word.
s32 game_state_advance_time(LibGameState* state);

/**
 * @brief Test whether the actor is moving.
 * @param actor Actor to test.
 * @return True when any component of its velocity is nonzero.
 */
static inline bool has_velocity(FieldActor* actor)
{
    return actor->velocity.x != 0.0f || actor->velocity.y != 0.0f || actor->velocity.z != 0.0f;
}

/**
 * @brief Take half a percent of a character's HP, at least one point, leaving at least one.
 * @param record Character record.
 */
static inline void wear_down_hp(LibCharacterRecord* record)
{
    s32 change = -0.5f * character_max_hp(record) / 100.0f;

    if (change == 0)
    {
        change = -1;
    }

    s32 hp = change + character_hp(record);

    if (hp <= 0)
    {
        hp = 1;
    }

    lower_hp(record, hp);
}

/**
 * @brief Test whether the game state's countdowns may run.
 * @return False while the field or its current object isn't ready.
 */
static inline bool game_state_running()
{
    bool running = true;

    if (g_frame_ticks > 0.0f)
    {
        FieldLoader* loader = g_field_context_ref->context->loader;

        if (!loader)
        {
            running = false;
        }
        else if (loader->map_index)
        {
            if (!loader->current_object)
            {
                running = false;
            }
            else if (!(static_cast<FieldMapObject*>(loader->current_object)->map_flags & 0x1000))
            {
                if (!loader->map_window)
                {
                    running = false;
                }
                else if (!loader->map_window->shows_explored_cells())
                {
                    running = false;
                }
            }

            if (static_cast<s32>(loader->map_index) >= 0x3FC && static_cast<s32>(loader->map_index) < 0x426)
            {
                running = false;
            }
        }
    }

    return running;
}

/**
 * @brief Shorten the invention, payout and delivery times while a button is held, and restore them afterwards.
 * @param panel Panel remembering whether the times are shortened.
 */
static inline void update_creation_times(FieldStatusPanel* panel)
{
    s32 shortest;
    s32 longest;
    s32 payout;
    bool changed = false;

    if (g_field_context_ref->context->input->held[0] & 0x100)
    {
        if (!panel->creation_fast_forward)
        {
            panel->creation_fast_forward = true;
            changed = true;
            shortest = 60;
            payout = 60;
            longest = 120;
        }
    }
    else if (panel->creation_fast_forward)
    {
        panel->creation_fast_forward = false;
        changed = true;
        shortest = 18000;
        longest = 36000;
        payout = 108000;
    }

    if (changed)
    {
        LibGameState* state = g_game_state;
        state->invention_interval = shortest;
        state->invention_interval_range = longest - shortest;
        state->invention_countdown = shortest + resident_random_below(longest - shortest);
        state = g_game_state;
        state->payout_countdown = payout;
        state->payout_interval = payout;
        g_game_state->delivery_time = shortest;
    }
}

/**
 * @brief Read the Fol amount from a checked record.
 * @param record Checked record.
 * @return The amount, or zero when the checksum is wrong.
 */
static inline u32 checked_fol(LibSystemSettings* record)
{
    u16 checksum = record->checksum;

    if (checksum != lib_compute_checksum(record->key, &record->checksum_start, (u8*)&record->checksum - &record->checksum_start))
    {
        return 0;
    }

    return record->encoded_fol ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Find an inventor's record.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @return The record, or null for an invalid ID.
 */
static inline LibInventorRecord* inventor_record(LibGameState* state, u8 inventor_id)
{
    bool valid = false;

    if (inventor_id > 0 && inventor_id < LIB_INVENTOR_COUNT + 1)
    {
        valid = true;
    }

    return valid ? &state->inventors[inventor_id - 1] : 0;
}

/**
 * @brief Set an inventor's contract status and re-rank the inventors.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @param status LibInventorContract value.
 */
static inline void set_inventor_contract(LibGameState* state, u8 inventor_id, u8 status)
{
    u8 valid = inventor_id >= 1 && inventor_id < LIB_INVENTOR_COUNT + 1;

    if (valid)
    {
        LibInventorRecord* record = &state->inventors[inventor_id - 1];
        record->contract_status = status;
        lib_rank_inventors(state);
    }
}

/**
 * @brief Decode a character's flags.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Move a widget horizontally and mark it for redraw.
 * @param widget Widget to move.
 * @param x New left edge.
 */
static inline void set_widget_x(LibImageWidget* widget, float x)
{
    widget->rect.x = x;
    widget->needs_redraw = 1;
}

/**
 * @brief Move a widget vertically and mark it for redraw.
 * @param widget Widget to move.
 * @param y New top edge.
 */
static inline void set_widget_y(LibImageWidget* widget, float y)
{
    widget->rect.y = y;
    widget->needs_redraw = 1;
}

/**
 * @brief Reach a container's transform base.
 * @param container Container.
 * @return The container's transform base.
 */
static inline LibCallbackTransform& container_transform(LibContainer* container)
{
    return *container;
}

/**
 * @brief Advance the game state by one frame when it may run.
 * @param panel Panel remembering whether the creation times are shortened.
 * @param running Whether it may run.
 * @return Whether an update or a finished timer changed the state.
 */
static inline bool advance_game_state(FieldStatusPanel* panel, bool running)
{
    bool changed = false;

    if (running)
    {
        update_creation_times(panel);
        changed = game_state_advance_time(g_game_state) != 0;
    }

    return changed;
}

/** @brief Run the timed party effects, then show, sort and slide the notices. */
void FieldStatusPanel::update()
{
    if (g_field_context_ref->context->script->event_active || g_field_context_ref->context->state_flags.menu_open ||
        g_field_context_ref->context->state_flags.battle_starting || field_movie_active(g_field_context_ref) ||
        g_field_context_ref->context->is_suspended)
    {
        release_status_widgets();
        rebuild_widgets = true;

        if (g_field_context_ref->context->script->event_active)
        {
            resume_delay = 60.0f;
        }

        return;
    }

    FieldRuntimeValues* section = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));

    if (g_frame_ticks > 0.0f)
    {
        if (section->variables[11] > 0)
        {
            section->variables[11]--;
        }

        if (section->variables[12] > 0)
        {
            section->variables[12]--;
        }

        if (section->variables[13] > 0)
        {
            section->variables[13]--;
        }

        if (section->variables[14] > 0)
        {
            section->variables[14]--;
        }

        LibCharacterRecord* records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_CHARACTER_RECORDS));
        FieldActor* player = g_field_context_ref->context->player;
        bool hurt = false;

        if (has_velocity(player))
        {
            poison_timer -= g_frame_ticks;

            if (poison_timer <= 0.0f)
            {
                poison_timer = 120.0f;

                for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
                {
                    if (!records[i].stat_limit_type && records[i].character_id && (character_flags(&records[i]) & CHARACTER_STATUS_POISON) &&
                        !(character_flags(&records[i]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PARALYSIS | CHARACTER_STATUS_PETRIFICATION)))
                    {
                        hurt = true;
                        LibCharacterRecord* record = &records[i];
                        wear_down_hp(record);
                    }
                }

                if (hurt)
                {
                    start_screen_transition(g_field_context_ref->context->script, 7, 0x2000FF00, 0, 0, 0, 0, 5.0f, 0.0f, 0.0f);
                }
            }
        }

        LibFactorCounts* factors =
            &reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS))->factor_counts;

        if (lib_factor_counted(factors, 0x133) && has_velocity(player))
        {
            factor_133_timer -= g_frame_ticks;

            if (factor_133_timer <= 0.0f)
            {
                factor_133_timer = 120.0f;
                recover_party(g_field_context_ref->context->script, 0x400, -1.0f);
            }
        }

        if (lib_factor_counted(factors, 0x142) && has_velocity(player))
        {
            factor_142_timer -= g_frame_ticks;

            if (factor_142_timer <= 0.0f)
            {
                factor_142_timer = 600.0f;
                g_field_context_ref->context->script->game_flag_command(0x1E2, 1);
            }
        }
    }

    if (rebuild_widgets)
    {
        create_widgets();
        return;
    }

    if (!upload_batch || !container)
    {
        return;
    }

    if (resume_delay > 0.0f)
    {
        resume_delay -= g_frame_ticks;
        return;
    }

    if (container && !container_transform(container).visible && g_field_runtime)
    {
        container_transform(container).visible = 1;
        lib_queue_display_object(g_field_runtime, container);
    }

    FieldDisplayScript* script = g_field_context_ref->context->script;

    if (!test_script_flag(script, 0x66A))
    {
        return;
    }

    bool running = game_state_running();
    bool sound = false;
    bool changed = advance_game_state(this, running);

    if (!test_script_flag(script, 0x3C) && changed && g_game_state->unsigned_inventions && !widgets[STATUS_NOTICE_INVENTION]->enabled)
    {
        set_widget_x(widgets[STATUS_NOTICE_INVENTION], NOTICE_PANEL_WIDTH);
        widgets[STATUS_NOTICE_INVENTION]->enabled = 1;
        sound = true;
        notice_timers[STATUS_NOTICE_INVENTION] = NOTICE_TICKS;
    }

    if (!test_script_flag(script, 0x3D) && changed && g_game_state->delivered_items && !widgets[STATUS_NOTICE_SHOP_DELIVERY]->enabled)
    {
        set_widget_x(widgets[STATUS_NOTICE_SHOP_DELIVERY], NOTICE_PANEL_WIDTH);
        widgets[STATUS_NOTICE_SHOP_DELIVERY]->enabled = 1;
        sound = true;
        notice_timers[STATUS_NOTICE_SHOP_DELIVERY] = NOTICE_TICKS;
    }

    if (!test_script_flag(script, 0x3E) && changed && g_game_state->signed_inventions && !widgets[STATUS_NOTICE_SIGNED_INVENTION]->enabled)
    {
        set_widget_x(widgets[STATUS_NOTICE_SIGNED_INVENTION], NOTICE_PANEL_WIDTH);
        widgets[STATUS_NOTICE_SIGNED_INVENTION]->enabled = 1;
        texts[0]->enabled = 1;
        texts[1]->enabled = 1;
        number->enabled = 1;
        show_number(number, checked_fol(g_field_context_ref->settings_record));
        sound = true;
        notice_timers[STATUS_NOTICE_SIGNED_INVENTION] = NOTICE_TICKS;
    }

    bool unlocked = false;

    for (s32 i = 0; i < LIB_FIRST_PARTY_INVENTOR - 1; i++)
    {
        if (!((1 << i) & section->variables[124]) && test_script_flag(script, g_inventor_notice_flags[i]))
        {
            unlocked = true;
            section->variables[124] |= 1 << i;
            LibGameState* state = g_game_state;

            if (!inventor_record(state, i + 1)->contract_status)
            {
                set_inventor_contract(state, i + 1, LIB_INVENTOR_UNSIGNED);
            }
        }
    }

    if (!test_script_flag(script, 0x3F) && unlocked && !widgets[STATUS_NOTICE_INVENTOR_MET]->enabled)
    {
        set_widget_x(widgets[STATUS_NOTICE_INVENTOR_MET], NOTICE_PANEL_WIDTH);
        widgets[STATUS_NOTICE_INVENTOR_MET]->enabled = 1;
        sound = true;
        notice_timers[STATUS_NOTICE_INVENTOR_MET] = NOTICE_TICKS;
    }

    if (sound)
    {
        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
    }

    bool shown = false;

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        if (widgets[i]->enabled)
        {
            shown = true;
        }
    }

    if (!shown)
    {
        if (active)
        {
            release_batch_entry();
        }

        return;
    }

    if (needs_image_entry && upload_batch && shown)
    {
        void* data = g_field_context_ref->context->archives->find_entry_data(0x50534946, 13, 0);

        if (data)
        {
            entry_index = upload_batch->store_in_empty_slot(data, static_cast<FieldCallback*>(this));
            needs_image_entry = false;
            active = true;
        }

        return;
    }

    s8 order[4];
    s8 used = 0;

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        float longest = -1.0f;
        s8 best = -1;

        for (s32 j = 0; j < STATUS_NOTICE_COUNT; j++)
        {
            if (notice_timers[j] > longest && !(used & (1 << j)) && widgets[j]->enabled)
            {
                longest = notice_timers[j];
                best = j;
            }
        }

        if (best != -1)
        {
            order[i] = best;
            used |= 1 << best;
        }
        else
        {
            order[i] = -1;
        }
    }

    const FieldNoticeImage* images = g_notice_images;
    float y = 0.0f;

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        s32 index = order[i];

        if (index != -1)
        {
            LibImageWidget* widget = widgets[index];

            if (widget->enabled)
            {
                set_widget_y(widget, y);
                const LibUiRect* rect = &widget->rect;
                notice_timers[index] -= g_frame_ticks;

                if (notice_timers[index] <= 0.0f)
                {
                    notice_timers[index] = 0.0f;
                    set_widget_x(widget, rect->x + 12.0f * g_frame_ticks);

                    if (rect->x >= NOTICE_PANEL_WIDTH)
                    {
                        widget->enabled = 0;
                    }
                }
                else if (rect->x > NOTICE_PANEL_WIDTH - images[index].width)
                {
                    set_widget_x(widget, rect->x - 12.0f * g_frame_ticks);

                    float edge = 200.0f - images[index].width;

                    if (rect->x < edge)
                    {
                        set_widget_x(widget, edge);
                    }
                }

                if (index == STATUS_NOTICE_SIGNED_INVENTION)
                {
                    y += 57.0f;
                }
                else
                {
                    y += 37.0f;
                }
            }
        }
    }

    if (widgets[STATUS_NOTICE_SIGNED_INVENTION]->enabled)
    {
        const LibUiRect* rect = &widgets[STATUS_NOTICE_SIGNED_INVENTION]->rect;
        LibTextExtent* first = lib_text_measure_bounds(texts[0]);
        LibTextExtent* second = lib_text_measure_bounds(texts[1]);
        LibTextExtent* amount = lib_measure_number_widget(number);
        float x = rect->x;
        float width = 4.0f + first->width + amount->width + second->width;
        float limit = images[STATUS_NOTICE_SIGNED_INVENTION].width - 16.0f;

        if (width > limit)
        {
            x -= width - limit;
        }

        float text_y = rect->y + 28.0f;
        texts[0]->set_position(x, text_y);
        x += first->width + 4.0f * g_frame_ticks;
        number->set_position(x, text_y - 1.0f);
        texts[1]->set_position(x + amount->width, text_y);
    }
    else
    {
        LibNumberWidget* widget = number;

        if (widget->enabled)
        {
            widget->enabled = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (texts[i]->enabled)
            {
                texts[i]->enabled = 0;
            }
        }
    }
}

/** @brief Clear the panel's active state and release its batch, container, widgets and system slot. */
void FieldStatusPanel::release_status_widgets()
{
    if (upload_batch != 0)
    {
        upload_batch->destroy();
        upload_batch = 0;
    }

    if (container != 0)
    {
        container->destroy();
        container = 0;
    }

    entry_index = -1;
    release_batch_entry();

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        widgets[i] = 0;
    }

    clips[0] = 0;
    clips[1] = 0;
    texts[0] = 0;
    texts[1] = 0;
    number = 0;

    if (system_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, system_slot);
        system_slot = 0;
    }
}

/** @brief Clear the attached resources, detach the object and delete it. */
void FieldStatusPanel::release()
{
    release_status_widgets();
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldStatusPanel::~FieldStatusPanel()
{
}

/** @brief Start with an empty table at the screen depth, stamping the textures it loads. */
inline FieldImageUploadBatch::FieldImageUploadBatch()
{
    type_id = 0x4027;
    LibVector4 origin;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    origin.w = g_screen_overlay_depth;
    set_translation_vector(&origin);
    build_pass = 1;
    draw_flags = 0x400;
    packet_count = 0;
    packet_cursor = 0;
    drawn = false;
    stamp_textures_1 = 1;
    stamp_textures_2 = false;
}

/**
 * @brief Load the system resource, then create whichever of the batch, container and widgets don't exist yet.
 */
void FieldStatusPanel::create_widgets()
{
    u32 resource = g_field_context_ref->context->archives->find_entry_size(0x535953, 0);

    if (!resource)
    {
        return;
    }

    if (!system_slot)
    {
        system_slot = lib_load_resource_slot(g_field_runtime, reinterpret_cast<void*>(align_128(resource)));

        if (!system_slot)
        {
            return;
        }
    }

    if (!upload_batch)
    {
        upload_batch = new (76, g_alert_manager_cpp_name) FieldImageUploadBatch;

        if (upload_batch)
        {
            upload_batch->stamp_textures_1 = false;
            static_cast<LibRenderer*>(g_renderer)->append_node(upload_batch, -1);
        }
    }

    if (!container)
    {
        container = new (84, g_alert_manager_cpp_name) LibContainer;

        if (!container)
        {
            return;
        }

        lib_container_init(container, 440.0f, 32.0f, 200, 0x100, system_slot, 20);
        container->set_codes_and_z(0, 9, g_screen_overlay_depth, g_screen_overlay_depth, 0);
        container->visible = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        if (!clips[i])
        {
            clips[i] = new (92, g_alert_manager_cpp_name) LibScissorWidget;
        }
    }

    if (clips[0])
    {
        lib_scissor_init_rectangle(clips[0], 0.0f, 0.0f, NOTICE_PANEL_WIDTH, 256.0f);
        lib_container_attach_widget(container, clips[0]);
    }

    for (s32 i = 0; i < 2; i++)
    {
        if (!texts[i])
        {
            texts[i] = new (101, g_alert_manager_cpp_name) LibTextWidget;
            texts[i]->init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, system_slot, i + 0x1E, 1);
            texts[i]->set_scale(0.7f);
            texts[i]->set_scale_y(0.9f);
            texts[i]->enabled = 0;
            lib_container_attach_widget(container, texts[i]);
        }
    }

    if (!number)
    {
        number = new (111, g_alert_manager_cpp_name) LibNumberWidget;
        lib_numeric_widget_init_rectangle(number, 0, system_slot, 1, 0.0f, 0.0f, NOTICE_PANEL_WIDTH, 128.0f);
        number->set_scale(0.9f);
        number->set_scale_y(1.0f);
        number->horizontal_align = 0;
        number->set_tint(0x208080);
        number->enabled = 0;
        lib_container_attach_widget(container, number);
    }

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        if (!widgets[i])
        {
            widgets[i] = new (123, g_alert_manager_cpp_name) LibImageWidget;
            lib_image_widget_init(widgets[i], -1, 0, 0, 0, 0, 0.0f, 0.0f);
            widgets[i]->enabled = 0;
            widgets[i]->depth_offset = 3;
            lib_container_attach_widget(container, widgets[i]);
        }
    }

    if (clips[1])
    {
        lib_scissor_init_reset(clips[1], 1);
        lib_container_attach_widget(container, clips[1]);
    }

    active = false;
    needs_image_entry = 1;
    entry_index = -1;

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        notice_timers[i] = 0.0f;
    }

    rebuild_widgets = false;
    creation_fast_forward = false;
}

/** @brief Ask the panel to rebuild its widgets on the next update. */
void FieldStatusPanel::request_rebuild()
{
    rebuild_widgets = 1;
}

/** @brief Start inactive with no batch entry, container or widgets. */
FieldStatusPanel::FieldStatusPanel()
{
    active = 0;
    needs_image_entry = 0;
    rebuild_widgets = 0;
    creation_fast_forward = 0;
    entry_index = -1;
    system_slot = 0;

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        notice_timers[i] = 0.0f;
        widgets[i] = 0;
    }

    upload_batch = 0;
    container = 0;
    resume_delay = 0.0f;
    poison_timer = 0.0f;
    factor_133_timer = 0.0f;
    factor_142_timer = 0.0f;
    clips[0] = 0;
    clips[1] = 0;
    texts[0] = 0;
    texts[1] = 0;
    number = 0;
    rebuild_widgets = 1;
}
