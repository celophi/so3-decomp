#include "include_asm.h"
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

/** Partial FieldClass150F90 with vtable D_15B090 in main data. */
class FieldClass15B090 : public FieldClass150F90
{
public:
    FieldClass15B090();

    /** @brief Destroy the object. */
    virtual ~FieldClass15B090();

    /** @brief Fade, spin and drop the object, releasing it once it has faded out. */
    virtual void update();

    /**
     * @brief Run the base release handler, detach the object, then release it.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /** @brief Forward the object to func_00204FC0. */
    virtual void func_001DE3B0();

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

FieldClass15B090::~FieldClass15B090()
{
}

/**
 * @brief Run the base handler, then detach and release the object.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass15B090::func_00204E40(s32 value)
{
    FieldClass150F90::func_00204E40(value);
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass15B090::func_001DE3B0()
{
    func_00204FC0(this);
}

void FieldClass15B090::update()
{
    if (!unkb4_1)
    {
        unkb0 = unk20.y;
        unkb4_1 = 1;
    }

    unka0 -= g_frame_ticks;

    if (unka0 <= 0.0f)
    {
        float scale = (unka0 + 16.0f) / 16.0f;
        unk40.z = scale;
        unk40.x = scale;

        if (scale <= 0.0f)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }

        unk8c_4 = 1;
    }

    float dt = g_frame_ticks;
    float speed = unkb4_0 ? 0.05f : -0.05f;
    unka4 += speed * dt;
    LibVector4 direction;
    LibVector4 angles;
    LibVector4 rotation;
    direction.x = -lib_sine_degree9(unka4);
    direction.y = 0.0f;
    direction.z = lib_cosine_degree9(unka4);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, &direction, 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &angles.x);
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&rotation), 1.0f);
    unk20.y += unka8 * g_frame_ticks;
    unka8 += 0.5f * g_frame_ticks;

    if (!(unk20.y <= unkb0))
    {
        unk20.y = unkb0;
        unkac = unka8 = 0.5f * unkac;
    }

    FieldClass150F90::update();
}

/** Partial renderable entry with its kind and flags. */
struct FieldRenderableEntry
{
    u8 unk00[0x6A];
    u16 flags;
    u16 kind;
};

FieldClass15B090::FieldClass15B090()
{
    unk78 |= 0x20000;
    unk70 = 0x7FFFFFFF;
    unka0 = 285.0f;
    unka4 = 0.0f;
    unka8 = -10.0f;
    unkac = -10.0f;
    unkb4_0 = field_random() & 1;
    unkb4_1 = 0;
    unk74 = 0xF900;
    func_00204A10(0xF900);

    for (FieldRenderableEntry* entry = static_cast<FieldRenderableEntry*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0)); entry != 0;
         entry = static_cast<FieldRenderableEntry*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), entry)))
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

static inline void release_container(FieldClass15B0E0* object)
{
    object->number = 0;

    if (object->container != 0)
    {
        object->container->destroy();
        object->container = 0;
    }

    object->unk55_3 = 0;
}

static inline void release_retained(FieldClass15B0E0* object)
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

static inline void reset_entry_timer(FieldClass15B0E0* object)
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

void FieldClass15B0E0::func_002D1D70()
{
    release_container(this);
}

void FieldClass15B0E0::func_001DDB30(void* arg)
{
    unk20 = 0;
}

s32 FieldClass15B0E0::func_002D1DE0(u32* first, s32* second, s32 level)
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

void FieldClass15B0E0::func_002D1FD0()
{
    table = static_cast<u16*>(func_00201EA0(g_field_context_ref->context->unk2c, 'ITEM', 0, 0));
}

void FieldClass15B0E0::func_002D2020()
{
    if (unk48 != 0)
    {
        unk48->unk4d_3 = 1;
    }
}

void FieldClass15B0E0::func_001DD7B0()
{
    release_retained(this);
    resident_enqueue_object(g_resident_release_queues, this);

    if (unk48 != 0)
    {
        unk48->func_001DD7B0();
        unk48 = 0;
    }

    release_container(this);
}

void FieldClass15B0E0::func_002D2170()
{
    release_retained(this);
}

void FieldClass15B0E0::func_002D2210(s32 flag)
{
    if (flag != 0 && !unk55_0)
    {
        resident_entry4()->unk1c8 = 0.0f;
    }

    unk55_0 = flag;
    unk38 = unk34;
    unk34 = g_field_context_ref->context->unk08->unkb8;
    unk24 = 10.0f;
}

s32 FieldClass15B0E0::func_002D22B0(const FieldVec4A* position)
{
    if (table == 0)
    {
        return 0;
    }

    FieldClass15B090* child = new (0) FieldClass15B090;

    if (child == 0)
    {
        return 0;
    }

    child->func_00205710(position);
    static_cast<LibUpdateList*>(g_field_context_ref->context->unk04)->append_node(child, LibUpdateList::DEFAULT_NODE_KIND);
    FieldResidentEntry4* entry = resident_entry4();
    entry->flags = (entry->flags & ~1) | 1;
    entry->unk1c4++;
    entry->unk1c8 = 540.0f;
    return 1;
}

void FieldClass15B0E0::func_002D23B0()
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

extern "C" void lib_draw_buffer_end(LibDrawBuffer* buffer, u8 mode, float distance, s32 flag);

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

extern "C" const FieldItemPanelCell D_30EB64[];
extern "C" FieldItemPanelPiece D_30EBC0[];
extern "C" FieldVec4A D_0050CAD0;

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
static inline void load_text_slot(FieldClass151D40* script)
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
    FieldClass151D40* script = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);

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
static inline s32 is_counting(const FieldClass1504F0* window)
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
static inline FieldClass153CD0* current_scene()
{
    return reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
}

/** @brief Keep the item panel's timer and counter, then slide the panel in or out and rebuild its quads. */

void FieldClass15B0E0::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->unkdd.unk5)
    {
        return;
    }

    if (context->unkde_1 || context->unkdd.unk4 || context->unkdd.unk0 || func_00291080(g_field_context_ref))
    {
        release_retained(this);
        release_container(this);
        return;
    }

    if (g_field_context_ref->context->unkdd.unk6)
    {
        release_retained(this);
        release_container(this);
    }

    if (unk24 > 0.0f)
    {
        unk24 -= g_frame_ticks;
        return;
    }

    FieldClass153CD0* scene = current_scene();

    if (!scene)
    {
        return;
    }

    if (!unk55_3)
    {
        if (g_field_context_ref->context->unkdd.unk6)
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

    const FieldResourceDescriptor* resource = &D_303CB0[scene->unkb8];

    if (unk54 < 0)
    {
        unk54 = resource->unk13;
    }

    FieldResidentEntry4* entry = reinterpret_cast<FieldResidentEntry4*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
    float* timer = &entry->unk1c8;
    s32* count = &entry->unk1c4;
    s16* history = entry->unk1d4;
    s16 map = scene->unkb8;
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

    if (!(static_cast<FieldClass154C10*>(scene->current_object)->unk1e0 & 0x1000))
    {
        if (!scene->unke0)
        {
            return;
        }

        if (!func_0024E830(reinterpret_cast<FieldOwner24E860*>(scene->unke0)))
        {
            active = false;
        }
    }

    if (g_field_context_ref->context->unkde_4)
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

    ResidentContextObject38* script = g_field_context_ref->context->unk38;
    u8 visible = false;

    if (!g_field_context_ref->context->unkde_2 && !script->unk4c8_0 && !g_field_context_ref->context->unkdd.unk7)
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
                func_00217320(reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38), first, 1);
                unk20 = new (0) FieldClass1538D0;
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

    if (g_field_context_ref->context->unkde_2 || seen)
    {
        *timer = 0.0f;
    }

    if (g_field_context_ref->context->unk38->unk4c8_0 || g_field_context_ref->context->unkdd.unk7)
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

        if (!model && !g_field_context_ref->context->unk38->unk4c8_0)
        {
            void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x50534946, 7, 0);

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

        if (piece->cell == 0 && g_field_context_ref->context->unkdc != 0)
        {
            cell = &cells[g_field_context_ref->context->unkdc] + 3;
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

void FieldClass15B0E0::func_002D3920()
{
    reset_entry_timer(this);
}

FieldClass15B0E0::~FieldClass15B0E0()
{
    if (unk20 != 0)
    {
        unk20->destroy();
        unk20 = 0;
    }
}

FieldClass15B0E0::FieldClass15B0E0()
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

s32 FieldClass15B0E0::get_default_list_kind()
{
    return 4;
}
