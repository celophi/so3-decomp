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

/** Partial FieldObject with vtable D_15B090 in main data. */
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

    /** @brief Forward the object to func_00204FC0. */
    virtual void apply_motion();

    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    u8 unkb4_0 : 1;
    u8 unkb4_1 : 1;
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
    if (!unkb4_1)
    {
        unkb0 = position.y;
        unkb4_1 = 1;
    }

    unka0 -= g_frame_ticks;

    if (unka0 <= 0.0f)
    {
        float width = (unka0 + 16.0f) / 16.0f;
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
    float speed = unkb4_0 ? 0.05f : -0.05f;
    unka4 += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 target_rotation;
    direction.x = -lib_sine_degree9(unka4);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(unka4);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&target_rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&rotation),
                               reinterpret_cast<FieldVec4B*>(&target_rotation), 1.0f);
    position.y += unka8 * g_frame_ticks;
    unka8 += 0.5f * g_frame_ticks;

    if (!(position.y <= unkb0))
    {
        position.y = unkb0;
        unkac = unka8 = 0.5f * unkac;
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
    type_flags |= 0x20000;
    object_id = 0x7FFFFFFF;
    unka0 = 285.0f;
    unka4 = 0.0f;
    unka8 = -10.0f;
    unkac = -10.0f;
    unkb4_0 = field_random() & 1;
    unkb4_1 = 0;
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

/** Partial resident state entry 4: a timer and its counters. */
struct FieldResidentEntry4
{
    u8 unk00[0xD];
    u8 flags;
    u8 unk0e[0x1B6];
    s32 unk1c4;
    float unk1c8;
    u8 unk1cc[8];
    s16 unk1d4[6];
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
 * @brief Pick a random pair from a 0xFFFF-terminated pair list.
 * @param pairs First pair; left at the terminator.
 * @param first Receives the pair's first value.
 * @param second Receives the pair's second value.
 * @return Always one.
 */
static inline s32 pick_pair(u16*& pairs, u32* first, s32* second)
{
    u16* start = pairs;
    s32 count = 0;

    while (*pairs != 0xFFFF)
    {
        pairs += 2;
        count++;
    }

    u16* pair = start + (field_random() % count) * 2;
    *first = pair[0];
    *second = pair[1];
    return 1;
}

static inline void release_container(FieldItemPanel* object)
{
    object->number = 0;

    if (object->container != 0)
    {
        object->container->destroy();
        object->container = 0;
    }

    object->unk55_3 = 0;
}

static inline void release_retained(FieldItemPanel* object)
{
    if (object->model != 0)
    {
        object->model->destroy();
        object->model = 0;
    }

    if (!object->unk55_1)
    {
        delete object->draw_buffer;
        object->draw_buffer = 0;
    }

    object->draw_buffer = 0;
    object->unk55_1 = 0;
    object->unk24 = 10.0f;
}

static inline void reset_entry_timer(FieldItemPanel* object)
{
    FieldResidentEntry4* entry = resident_entry4();
    entry->unk1c8 = 0.0f;
    entry->unk1c4 = 0;
    s32 flags = entry->flags;
    flags &= ~1;
    entry->flags = flags;
    object->unk28 = -140.0f;
    memset_guess(entry->unk1d4, 0, sizeof(entry->unk1d4));
}

void FieldItemPanel::release_lib_container()
{
    release_container(this);
}

void FieldItemPanel::on_notify(void* arg)
{
    unk20 = 0;
}

s32 FieldItemPanel::func_002D1DE0(u32* first, s32* second, s32 level)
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
                return pick_pair(entry, first, second);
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
                return pick_pair(group, first, second);
            }
        } while (*entry != 0xFFFF);
    }

    return 0;
}

void FieldItemPanel::load_level_table()
{
    table = static_cast<u16*>(g_field_context_ref->context->archives->find_entry_data('ITEM', 0, 0));
}

void FieldItemPanel::func_002D2020()
{
    if (unk48 != 0)
    {
        unk48->unk4d_3 = 1;
    }
}

void FieldItemPanel::release()
{
    release_retained(this);
    resident_enqueue_object(g_resident_release_queues, this);

    if (unk48 != 0)
    {
        unk48->release();
        unk48 = 0;
    }

    release_container(this);
}

void FieldItemPanel::release_retained_objects()
{
    release_retained(this);
}

void FieldItemPanel::func_002D2210(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->unk1c8 = 0.0f;
    }

    unk55_0 = flag;
    unk38 = unk34;
    unk34 = g_field_context_ref->context->loader->map_index;
    unk24 = 10.0f;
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
    entry->flags = (entry->flags & ~1) | 1;
    entry->unk1c4++;
    entry->unk1c8 = 540.0f;
    return 1;
}

void FieldItemPanel::step_timer()
{
    float* timer = &resident_entry4()->unk1c8;

    if (*timer > 1.0f)
    {
        *timer -= 3.0f;

        if (*timer < 1.0f)
        {
            *timer = 1.0f;
        }
    }
}

/** Cell of the panel's texture: two opposite texture corners and the size on screen. */
struct FieldItemPanelCell
{
    u32 first;
    u32 second;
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

extern const FieldItemPanelCell D_30EB64[];
extern FieldItemPanelPiece D_30EBC0[];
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
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    u32* data = static_cast<u32*>(script->script_data);

    if (data[1])
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, reinterpret_cast<u8*>(data) + data[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldScript* script = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);

    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Check whether the retained window is counting.
 * @param window Window.
 * @return Whether its offset 0x4C is above zero.
 */
static inline s32 is_counting(const FieldActionPrompt* window)
{
    return window->unk4c > 0;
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
    flags &= ~1;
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

/** @brief Keep the item panel's timer and counter, then slide the panel in or out and rebuild its quads. */

void FieldItemPanel::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->state_flags.exit_pending)
    {
        return;
    }

    if (context->is_suspended || context->state_flags.battle_starting || context->state_flags.credits_active || func_00291080(g_field_context_ref))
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

    if (unk24 > 0.0f)
    {
        unk24 -= g_frame_ticks;
        return;
    }

    FieldLoader* scene = current_scene();

    if (!scene)
    {
        return;
    }

    if (!unk55_3)
    {
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            return;
        }

        unk55_3 = 1;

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

    const FieldResourceDescriptor* resource = &D_303CB0[scene->map_index];

    if (unk54 < 0)
    {
        unk54 = resource->unk13;
    }

    FieldResidentEntry4* entry = reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
    float* timer = &entry->unk1c8;
    s32* count = &entry->unk1c4;
    s16* history = entry->unk1d4;
    s16 map = scene->map_index;
    bool active = true;

    if (resource->unk13 == 0)
    {
        active = false;
    }

    if (unk54 != resource->unk13)
    {
        active = false;
    }

    if (!scene->current_object)
    {
        return;
    }

    if (!(static_cast<FieldMapObject*>(scene->current_object)->unk1e0 & 0x1000))
    {
        if (!scene->map_window)
        {
            return;
        }

        if (!func_0024E830(reinterpret_cast<FieldOwner24E860*>(scene->map_window)))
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
        memset_guess(history, 0, sizeof(entry->unk1d4));
        shown_count = 0;
        unk54 = -1;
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

        if (func_00217600(script, 0x48) && *timer <= 0.0f)
        {
            clear_timer_flag(entry);
            memset_guess(history, 0, sizeof(entry->unk1d4));
            u32 first;
            s32 second;

            if (func_002D1DE0(&first, &second, *count))
            {
                reinterpret_cast<FieldScriptCommandState*>(g_field_context_ref->context->script)->game_flag_command(first, 1);
                unk20 = new (0) FieldRisingMessageWindow;
                unk20->init(this, field_script_text_source(), second, 1, 0, 1);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(unk20), -1);
            }

            *count = 0;
            shown_count = 0;
        }

        visible = func_00217600(script, 0x48);
        unk2c = 10.0f;
    }
    else if (unk48 && is_counting(unk48))
    {
        visible = func_00217600(script, 0x48);
    }
    else if (unk2c > 0.0f)
    {
        unk2c -= g_frame_ticks;
        visible = func_00217600(script, 0x48);
    }

    bool seen = false;

    if (func_00217600(script, 0x48) && history[0] != map)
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
        if (model && !unk55_2)
        {
            model->draw_flags |= 1;
            unk55_2 = 1;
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
        unk28 -= 10.0f * g_frame_ticks;

        if (unk28 < -140.0f)
        {
            unk28 = -140.0f;
        }
    }
    else
    {
        unk28 += 10.0f * g_frame_ticks;

        if (unk28 > 0.0f)
        {
            unk28 = 0.0f;
        }
    }

    if (unk28 <= -140.0f)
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
            set_number_x(number, unk28 - 48.0f);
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

    if (unk55_2)
    {
        model->draw_flags &= ~1;
        unk55_2 = 0;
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

    const FieldItemPanelCell* cells = D_30EB64;

    for (s32 i = 0; D_30EBC0[i].cell != -1; i++)
    {
        FieldItemPanelPiece* piece = &D_30EBC0[i];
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
        u32 first = cell->first;
        u32 second = cell->second;
        lib_draw_buffer_begin_primitive(buffer, 4);
        position.x = piece->x + unk28;
        position.y = piece->y;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), first, color);
        position.x = piece->x + cell->width + unk28;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (second & 0xFFFF) | (first & 0xFFFF0000), color);
        position.x = piece->x + unk28;
        position.y = piece->y + cell->height;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), (first & 0xFFFF) | (second & 0xFFFF0000), color);
        position.x = piece->x + cell->width + unk28;
        add_panel_vertex(buffer, position, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f), second, color);
    }

    settings.prim &= ~0x10;
    lib_draw_buffer_apply_settings(buffer, &settings);
    float length = 85.0f * *timer / 540.0f;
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
    add_panel_vertex(buffer, FieldVec4A(-290.0f + unk28, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + unk28, -138.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + unk28, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    add_panel_vertex(buffer, FieldVec4A(-290.0f + length + unk28, -133.0f, 0.0f, 1.0f), D_0050CAD0, 0, color);
    LibModel* object = model;
    lib_draw_buffer_end(buffer, 1, 50000.0f, 1);

    if (!unk55_1)
    {
        static_cast<LibRenderer*>(g_renderer)->append_node(object, -1);
        object->attach_draw_buffer(buffer);
        unk55_1 = 1;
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
    if (unk20 != 0)
    {
        unk20->destroy();
        unk20 = 0;
    }
}

FieldItemPanel::FieldItemPanel()
{
    unk55_0 = 0;
    unk55_1 = 0;
    unk55_2 = 0;
    unk55_3 = 0;
    unk24 = 0.0f;
    unk28 = -140.0f;
    unk2c = 0.0f;
    shown_count = 0;
    draw_buffer = 0;
    model = 0;
    unk48 = 0;
    table = 0;
    unk20 = 0;
    unk54 = -1;
    container = 0;
    number = 0;
    reset_entry_timer(this);
}

s32 FieldItemPanel::get_default_list_kind()
{
    return 4;
}
