#include "include_asm.h"
#include "overlays/lib/model_entries.h"
#include "main/resident_data.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/model.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_random.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"

/** Dropped item that hops, spins and fades out, with vtable D_15B090 in main data. */
class FieldItemDrop : public FieldObject
{
public:
    FieldItemDrop();

    /** @brief Destroy the object. */
    virtual ~FieldItemDrop();

    /** @brief Fade, spin and drop the object, releasing it once it has faded out. */
    virtual void update();

    /**
     * @brief Run the base release handler, detach the object, then release it.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /** @brief Push the object's transform. */
    virtual void apply_motion();

    float life;
    float spin_angle;
    float fall_speed;
    float bounce_speed;
    float ground_y;
    u8 spins_forward : 1;
    u8 ground_recorded : 1;
    u8 unkb4_2_7 : 6;
    u8 unkb5[0xB];
};

FieldItemDrop::~FieldItemDrop()
{
}

/**
 * @brief Run the base handler, then detach and release the object.
 * @param value Release mode; the release ring passes zero.
 */
void FieldItemDrop::unload(s32 value)
{
    FieldObject::unload(value);
    lib_object_detach_owner(this);
    release();
}

void FieldItemDrop::apply_motion()
{
    push_transform();
}

void FieldItemDrop::update()
{
    if (!ground_recorded)
    {
        ground_y = position.y;
        ground_recorded = 1;
    }

    life -= g_frame_ticks;

    if (life <= 0.0f)
    {
        float width = (life + 16.0f) / 16.0f;
        scale.z = width;
        scale.x = width;

        if (width <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        scale_changed = 1;
    }

    float dt = g_frame_ticks;
    float speed = spins_forward ? 0.05f : -0.05f;
    spin_angle += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 target_rotation;
    direction.x = -lib_sine_degree9(spin_angle);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(spin_angle);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&target_rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&rotation),
                               reinterpret_cast<FieldVec4B*>(&target_rotation), 1.0f);
    position.y += fall_speed * g_frame_ticks;
    fall_speed += 0.5f * g_frame_ticks;

    if (!(position.y <= ground_y))
    {
        position.y = ground_y;
        bounce_speed = fall_speed = 0.5f * bounce_speed;
    }

    FieldObject::update();
}

/** Partial renderable entry with its kind and flags. */
struct FieldRenderableEntry
{
    u8 unk00[0x6A];
    u16 flags;
    u16 kind;
};

FieldItemDrop::FieldItemDrop()
{
    type_flags |= FIELD_TYPE_ITEM_DROP;
    object_id = 0x7FFFFFFF;
    life = 285.0f;
    spin_angle = 0.0f;
    fall_speed = -10.0f;
    bounce_speed = -10.0f;
    spins_forward = field_random() & 1;
    ground_recorded = 0;
    resource_key = 0xF900;
    load_resource(0xF900);

    for (FieldRenderableEntry* entry = static_cast<FieldRenderableEntry*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(scene), 0)); entry != 0;
         entry = static_cast<FieldRenderableEntry*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(scene), entry)))
    {
        if (entry->kind == 0x100)
        {
            entry->flags |= 0x1000;
        }
    }
}

static const s32 FIELD_FLAG_DROP_PANEL = 0x48;
static const float CHAIN_TICKS = 540.0f;
static const float PANEL_HIDDEN_X = -140.0f;
static const float PANEL_RESUME_DELAY = 10.0f;

enum FieldDropChainFlag
{
    DROP_CHAIN_ACTIVE = 0x1
};

/** Partial resident state entry 4: the drop chain's timer, count and recently visited maps. */
struct FieldResidentEntry4
{
    u8 unk00[0xD];
    u8 flags;
    u8 unk0e[0x1B6];
    s32 drop_count;
    float chain_timer;
    u8 unk1cc[8];
    s16 recent_maps[6];
};

/**
 * @brief Return resident state entry 4.
 * @return Entry 4.
 */
static inline FieldResidentEntry4* resident_entry4()
{
    return reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

/**
 * @brief Pick a random reward from a 0xFFFF-terminated list of flag and message pairs.
 * @param pairs First pair; left at the terminator.
 * @param flag Receives the reward's game flag.
 * @param message Receives the reward's text key.
 * @return Always one.
 */
static inline s32 pick_pair(u16*& pairs, u32* flag, s32* message)
{
    u16* start = pairs;
    s32 count = 0;

    while (*pairs != 0xFFFF)
    {
        pairs += 2;
        count++;
    }

    u16* pair = start + (field_random() % count) * 2;
    *flag = pair[0];
    *message = pair[1];
    return 1;
}

/**
 * @brief Destroy the panel's container with its number widget.
 * @param object Panel.
 */
static inline void release_container(FieldItemPanel* object)
{
    object->number = 0;

    if (object->container != 0)
    {
        object->container->destroy();
        object->container = 0;
    }

    object->widgets_created = 0;
}

/**
 * @brief Destroy the panel's model and draw buffer and delay its next update.
 * @param object Panel.
 */
static inline void release_retained(FieldItemPanel* object)
{
    if (object->model != 0)
    {
        object->model->destroy();
        object->model = 0;
    }

    if (!object->buffer_attached)
    {
        delete object->draw_buffer;
        object->draw_buffer = 0;
    }

    object->draw_buffer = 0;
    object->buffer_attached = 0;
    object->resume_delay = PANEL_RESUME_DELAY;
}

/**
 * @brief End the drop chain, forget the recent maps and hide the panel.
 * @param object Panel.
 */
static inline void reset_entry_timer(FieldItemPanel* object)
{
    FieldResidentEntry4* entry = resident_entry4();
    entry->chain_timer = 0.0f;
    entry->drop_count = 0;
    s32 flags = entry->flags;
    flags &= ~DROP_CHAIN_ACTIVE;
    entry->flags = flags;
    object->slide_x = PANEL_HIDDEN_X;
    memset_guess(entry->recent_maps, 0, sizeof(entry->recent_maps));
}

void FieldItemPanel::release_lib_container()
{
    release_container(this);
}

void FieldItemPanel::on_notify(void* arg)
{
    reward_window = 0;
}

s32 FieldItemPanel::pick_reward(u32* flag, s32* message, s32 level)
{
    u16* entry = table;

    if (entry == 0)
    {
        return 0;
    }

    if (*entry != 0xFFFF)
    {
        do
        {
            if (level < *entry)
            {
                entry++;
                return pick_pair(entry, flag, message);
            }

            u16* group = entry;

            while (*entry != 0xFFFF)
            {
                entry++;
            }

            entry++;

            if (*entry == 0xFFFF)
            {
                group++;
                return pick_pair(group, flag, message);
            }
        } while (*entry != 0xFFFF);
    }

    return 0;
}

void FieldItemPanel::load_level_table()
{
    table = static_cast<u16*>(g_field_context_ref->context->archives->find_entry_data('ITEM', 0, 0));
}

void FieldItemPanel::skip_prompt_effect()
{
    if (action_prompt != 0)
    {
        action_prompt->skip_effect = 1;
    }
}

void FieldItemPanel::release()
{
    release_retained(this);
    resident_enqueue_object(g_resident_release_queues, this);

    if (action_prompt != 0)
    {
        action_prompt->release();
        action_prompt = 0;
    }

    release_container(this);
}

void FieldItemPanel::release_retained_objects()
{
    release_retained(this);
}

void FieldItemPanel::on_map_load(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->chain_timer = 0.0f;
    }

    unk55_0 = flag;
    previous_map_index = map_index;
    map_index = g_field_context_ref->context->loader->map_index;
    resume_delay = PANEL_RESUME_DELAY;
}

s32 FieldItemPanel::spawn_item_drop(const FieldVec4A* position)
{
    if (table == 0)
    {
        return 0;
    }

    FieldItemDrop* child = new (0) FieldItemDrop;

    if (child == 0)
    {
        return 0;
    }

    child->set_position(position);
    static_cast<LibUpdateList*>(g_field_context_ref->context->object_manager)->append_node(child, LibUpdateList::DEFAULT_NODE_KIND);
    FieldResidentEntry4* entry = resident_entry4();
    entry->flags = (entry->flags & ~DROP_CHAIN_ACTIVE) | DROP_CHAIN_ACTIVE;
    entry->drop_count++;
    entry->chain_timer = CHAIN_TICKS;
    return 1;
}

void FieldItemPanel::step_timer()
{
    float* timer = &resident_entry4()->chain_timer;

    if (*timer > 1.0f)
    {
        *timer -= 3.0f;

        if (*timer < 1.0f)
        {
            *timer = 1.0f;
        }
    }
}

/** Cell of the panel's texture: its packed corner texture coordinates and its size on screen. */
struct FieldItemPanelCell
{
    u32 uv_start;
    u32 uv_end;
    u16 width;
    u16 height;
    u8 unk0c;
    u8 unk0d[3];
};

/** One piece of the panel: its texture cell, position and colour. */
struct FieldItemPanelPiece
{
    s8 cell;
    float x;
    float y;
    u32 color;
};

extern const FieldItemPanelCell g_item_panel_cells[];
extern FieldItemPanelPiece g_item_panel_pieces[];
extern FieldVec4A D_0050CAD0;

/**
 * @brief Fill draw settings with the defaults for a triangle strip.
 * @param settings Settings to fill.
 */
static inline void init_panel_settings(LibDrawSettings* settings)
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

/**
 * @brief Append one vertex to a draw buffer.
 * @param buffer Draw buffer.
 * @param position Vertex position.
 * @param normal Vertex normal.
 * @param texcoord Packed texture coordinates.
 * @param color Vertex color.
 */
static inline void add_panel_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord, u32 color)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
    *buffer->colors++ = color;
    buffer->vertex_count++;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldScript* script)
{
    if ((s32)script->resource_slot > 0)
    {
        return;
    }

    u32* data = static_cast<u32*>(script->script_data);

    if (data[1])
    {
        script->resource_slot = lib_load_resource_slot(g_field_runtime, reinterpret_cast<u8*>(data) + data[1]);
    }
    else if (script->use_fallback_resources && script->fallback_resources)
    {
        script->resource_slot = lib_load_resource_slot(g_field_runtime, script->fallback_resources);
    }
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);

    if ((s32)script->resource_slot <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->resource_slot;
}

/**
 * @brief Check whether the action prompt is still stepping.
 * @param window Action prompt.
 * @return Whether its step is above zero.
 */
static inline s32 is_counting(const FieldActionPrompt* window)
{
    return window->step > 0;
}

/**
 * @brief Move a number sideways and mark it for redraw.
 * @param widget Number to move.
 * @param x New left edge.
 */
static inline void set_number_x(LibObject174F20* widget, float x)
{
    widget->unk18.unk00 = x;
    widget->needs_redraw = 1;
}

/**
 * @brief Show a value in a number and mark it for redraw.
 * @param widget Number to change.
 * @param value New value.
 */
static inline void set_number_value(LibObject174F20* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

/**
 * @brief Clear flag 0 of resident entry 4.
 * @param entry Entry to change.
 */
static inline void clear_timer_flag(FieldResidentEntry4* entry)
{
    s32 flags = entry->flags;
    flags &= ~DROP_CHAIN_ACTIVE;
    entry->flags = flags;
}

/**
 * @brief Return the field's current scene loader.
 * @return Scene loader, or null.
 */
static inline FieldLoader* current_scene()
{
    return reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
}

/**
 * @brief Run the drop chain: count its timer down and hand out a reward when it ends, then slide the panel in or out
 * and rebuild its quads.
 */
void FieldItemPanel::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->state_flags.exit_pending)
    {
        return;
    }

    if (context->is_suspended || context->state_flags.battle_starting || context->state_flags.credits_active || field_movie_active(g_field_context_ref))
    {
        release_retained(this);
        release_container(this);
        return;
    }

    if (g_field_context_ref->context->state_flags.menu_open)
    {
        release_retained(this);
        release_container(this);
    }

    if (resume_delay > 0.0f)
    {
        resume_delay -= g_frame_ticks;
        return;
    }

    FieldLoader* scene = current_scene();

    if (!scene)
    {
        return;
    }

    if (!widgets_created)
    {
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            return;
        }

        widgets_created = 1;

        if (!container)
        {
            container = new (0) LibContainer(0.0f, 0.0f, 0.0f);
            lib_queue_display_object(g_field_runtime, container);
        }

        if (number)
        {
            number = new (0) LibObject174F20;
            lib_numeric_widget_init_rectangle(number, 0, 0, 1, -160.0f, 62.0f, 128.0f, 48.0f);
            lib_container_attach_widget(container, number);
        }
    }

    const FieldResourceDescriptor* resource = &g_field_resources[scene->map_index];

    if (map_area < 0)
    {
        map_area = resource->map_area;
    }

    FieldResidentEntry4* entry = reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
    float* timer = &entry->chain_timer;
    s32* count = &entry->drop_count;
    s16* history = entry->recent_maps;
    s16 map = scene->map_index;
    bool active = true;

    if (resource->map_area == 0)
    {
        active = false;
    }

    if (map_area != resource->map_area)
    {
        active = false;
    }

    if (!scene->current_object)
    {
        return;
    }

    if (!(static_cast<FieldMapObject*>(scene->current_object)->map_flags & 0x1000))
    {
        if (!scene->map_window)
        {
            return;
        }

        if (!field_map_shows_explored_cells(reinterpret_cast<FieldMapWindowTexts*>(scene->map_window)))
        {
            active = false;
        }
    }

    if (g_field_context_ref->context->action_prompt_disabled)
    {
        active = false;
    }

    if (!table)
    {
        active = false;
    }

    if (!active)
    {
        memset_guess(history, 0, sizeof(entry->recent_maps));
        shown_count = 0;
        map_area = -1;
        reset_entry_timer(this);
        return;
    }

    ResidentContextScript* script = g_field_context_ref->context->script;
    u8 visible = false;

    if (!g_field_context_ref->context->transition_active && !script->event_active && !g_field_context_ref->context->state_flags.menu_active)
    {
        if (*timer > 0.0f)
        {
            *timer -= g_frame_ticks;
        }

        if (test_script_flag(script, FIELD_FLAG_DROP_PANEL) && *timer <= 0.0f)
        {
            clear_timer_flag(entry);
            memset_guess(history, 0, sizeof(entry->recent_maps));
            u32 reward_flag;
            s32 reward_message;

            if (pick_reward(&reward_flag, &reward_message, *count))
            {
                reinterpret_cast<FieldScriptCommandState*>(g_field_context_ref->context->script)->game_flag_command(reward_flag, 1);
                reward_window = new (0) FieldRisingMessageWindow;
                reward_window->init(this, field_script_text_source(), reward_message, 1, 0, 1);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(reward_window), -1);
            }

            *count = 0;
            shown_count = 0;
        }

        visible = test_script_flag(script, FIELD_FLAG_DROP_PANEL);
        linger_time = 10.0f;
    }
    else if (action_prompt && is_counting(action_prompt))
    {
        visible = test_script_flag(script, FIELD_FLAG_DROP_PANEL);
    }
    else if (linger_time > 0.0f)
    {
        linger_time -= g_frame_ticks;
        visible = test_script_flag(script, FIELD_FLAG_DROP_PANEL);
    }

    bool seen = false;

    if (test_script_flag(script, FIELD_FLAG_DROP_PANEL) && history[0] != map)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (map == history[i])
            {
                seen = true;
                break;
            }
        }

        if (!seen)
        {
            history[5] = history[4];
            history[4] = history[3];
            history[3] = history[2];
            history[2] = history[1];
            history[1] = history[0];
            history[0] = map;
        }
    }

    if (g_field_context_ref->context->transition_active || seen)
    {
        *timer = 0.0f;
    }

    if (g_field_context_ref->context->script->event_active || g_field_context_ref->context->state_flags.menu_active)
    {
        if (model && !model_hidden)
        {
            model->draw_flags |= 1;
            model_hidden = 1;
        }

        if (!number)
        {
            return;
        }

        set_number_x(number, -160.0f);
        return;
    }

    if (!visible)
    {
        slide_x -= 10.0f * g_frame_ticks;

        if (slide_x < PANEL_HIDDEN_X)
        {
            slide_x = PANEL_HIDDEN_X;
        }
    }
    else
    {
        slide_x += 10.0f * g_frame_ticks;

        if (slide_x > 0.0f)
        {
            slide_x = 0.0f;
        }
    }

    if (slide_x <= PANEL_HIDDEN_X)
    {
        release_retained(this);

        if (number)
        {
            set_number_x(number, -160.0f);
        }
    }
    else
    {
        if (shown_count < *count)
        {
            shown_count++;
        }

        if (number)
        {
            set_number_value(number, shown_count);
            set_number_x(number, slide_x - 48.0f);
        }

        if (!model && !g_field_context_ref->context->script->event_active)
        {
            void* data = g_field_context_ref->context->archives->find_entry_data(0x50534946, 7, 0);

            if (!data)
            {
                return;
            }

            draw_buffer = new (0) LibDrawBuffer;
            model = new (0) LibModel;
            LibDrawBuffer* buffer = draw_buffer;

            if (!buffer || !model)
            {
                return;
            }

            if (!buffer->allocate_storage(2, 0x1000, 8, 8))
            {
                return;
            }

            texture_index = lib_draw_buffer_add_texture(buffer, reinterpret_cast<LibImageResource*>(((u32)data + 0x7F) & ~0x7F));
            LibModel* object = model;
            object->draw_flags |= LIB_DRAW_FLAG_0400;
            object->light_mask = 0;
            object->attach_draw_buffer(buffer);
            reinterpret_cast<FieldVec4A&>(object->bounding_sphere) = FieldVec4A(0.0f, 0.0f, 0.0f, 100000.0f);
            object->set_translation_vector(reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
            set_vector(&object->offset_translation, 0.0f, 0.0f, 0.0f, 1.0f);
            lib_rebuild_offset_transform(object);
            object->transform_dirty = 1;
            object->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f)));
            object->display_manager = g_scene_display_manager;
        }
    }

    if (!model)
    {
        return;
    }

    if (model_hidden)
    {
        model->draw_flags &= ~DROP_CHAIN_ACTIVE;
        model_hidden = 0;
    }

    LibDrawBuffer* buffer = draw_buffer;
    lib_draw_buffer_begin(buffer, 6, 1);
    LibDrawSettings settings;
    init_panel_settings(&settings);
    settings.prim |= 0x50;
    settings.blend_mode = 2;
    settings.unk06 = 0;
    settings.unk05 = 1;
    FieldVec4A position(0.0f, 0.0f, 0.0f, 1.0f);

    const FieldItemPanelCell* cells = g_item_panel_cells;

    for (s32 i = 0; g_item_panel_pieces[i].cell != -1; i++)
    {
        FieldItemPanelPiece* piece = &g_item_panel_pieces[i];
        u32 color;
        const FieldItemPanelCell* cell;

        if (piece->cell == 0 && g_field_context_ref->context->language != 0)
        {
            cell = &cells[g_field_context_ref->context->language] + 3;
        }
        else
        {
            cell = &cells[piece->cell];
        }

        settings.unk04 = cell->unk0c;
        lib_draw_buffer_apply_settings(buffer, &settings);
        color = piece->color;
        u32 uv_start = cell->uv_start;
        u32 uv_end = cell->uv_end;
        lib_draw_buffer_begin_primitive(buffer, 4);
        position.x = piece->x + slide_x;
        position.y = piece->y;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), uv_start, color);
        position.x = piece->x + cell->width + slide_x;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (uv_end & 0xFFFF) | (uv_start & 0xFFFF0000), color);
        position.x = piece->x + slide_x;
        position.y = piece->y + cell->height;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (uv_start & 0xFFFF) | (uv_end & 0xFFFF0000), color);
        position.x = piece->x + cell->width + slide_x;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), uv_end, color);
    }

    settings.prim &= ~0x10;
    lib_draw_buffer_apply_settings(buffer, &settings);
    float length = 85.0f * *timer / CHAIN_TICKS;
    s32 frame = (s32)*timer % 30;
    u32 color;

    if (length < 21.25f && frame < 15)
    {
        color = 0x506464F9;
    }
    else
    {
        color = 0x507DDC59;
    }

    lib_draw_buffer_begin_primitive(buffer, 4);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + slide_x, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + slide_x, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + slide_x, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + slide_x, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    LibModel* object = model;
    lib_draw_buffer_end(buffer, 1, 50000.0f, 1);

    if (!buffer_attached)
    {
        static_cast<LibRenderer*>(g_renderer)->append_node(object, -1);
        object->attach_draw_buffer(buffer);
        buffer_attached = 1;
    }

    if (object->unk793 < 4)
    {
        object->unk793++;
    }

    object->unk795 = 1;

    for (s32 i = 0; i < 0x20; i++)
    {
        object->unk728[i] = 0;
    }

    object->unk797_1 = 1;
}

void FieldItemPanel::reset_timer()
{
    reset_entry_timer(this);
}

FieldItemPanel::~FieldItemPanel()
{
    if (reward_window != 0)
    {
        reward_window->destroy();
        reward_window = 0;
    }
}

FieldItemPanel::FieldItemPanel()
{
    unk55_0 = 0;
    buffer_attached = 0;
    model_hidden = 0;
    widgets_created = 0;
    resume_delay = 0.0f;
    slide_x = PANEL_HIDDEN_X;
    linger_time = 0.0f;
    shown_count = 0;
    draw_buffer = 0;
    model = 0;
    action_prompt = 0;
    table = 0;
    reward_window = 0;
    map_area = -1;
    container = 0;
    number = 0;
    reset_entry_timer(this);
}

s32 FieldItemPanel::get_default_list_kind()
{
    return 4;
}
