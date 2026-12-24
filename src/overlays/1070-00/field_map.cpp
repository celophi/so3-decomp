#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_lines.h"

/** Receiver that only records that it was notified; the map completion window cuts its text short once it is. */
class FieldNotifiedFlag : public FieldCallback
{
public:
    /** @brief Start not notified. */
    FieldNotifiedFlag();

    /**
     * @brief Record the notification.
     * @param argument Unused.
     */
    virtual void on_notify(void* argument);

    u8 notified : 1;
    u8 unk04_1 : 7;
};


/** Message window the map opens when an area is fully explored; closing it tells the map the message is done. */
class FieldMapCompletionWindow : public LibMessageWindow
{
public:
    /** @brief Start with the text uncut and no context flag to clear. */
    FieldMapCompletionWindow()
    {
        cut = false;
        clear_context_flag = false;
        unk1078 = -1;
    }

    /** @brief Destroy the window. */
    virtual ~FieldMapCompletionWindow();

    /**
     * @brief Build the transform's packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
    virtual void update_state();

    /** @brief Destroy the window, give the pad back to the field when the window took it and mark the map's completion message closed. */
    virtual void on_closed();

    FieldNotifiedFlag receiver;
    s32 unk1078;
    u8 cut : 1;
    u8 clear_context_flag : 1;
};


extern const char D_334548[];
extern const char D_335008[];
extern const char D_335018[];
extern const char D_335028[];
extern const char D_335038[];
extern const s16 D_328810[];
extern const FieldMapCompletion D_328850[];

#define MAP_UNITS_PER_PIXEL 19.53125f
#define MAP_CELL_PIXELS 16

void lib_direction_angles_xz(float* vector, const void* target, float z_angle);

void func_004D91E0(LibScreenText* text, u32 color, s32 width, s32 height);

void func_004D9590(LibScreenText* text, const char* string);

void func_004D9980(LibScreenText* text, u16 x, u16 y);

s32 func_004D99F0(LibScreenText* text, const char* string);

inline LibScreenText::LibScreenText(s32 quadwords) : shared_font(0), font_image(0), packet(new (38, D_334548) LibPacketBuffer(quadwords))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/** @brief Destroy the window base; its members are destroyed by out-of-line calls. */
inline LibMessageWindow::~LibMessageWindow()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldMapCompletionWindow::~FieldMapCompletionWindow()
{
}
#pragma pop

/**
 * @brief Hook for a text control code with three values; the base window does nothing.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
inline void LibMessageWindow::on_voice_code(s16 first, s16 second, u32 third)
{
}

/** @brief Hook for the event flagged at 0x105F; the base window does nothing. */
inline void LibMessageWindow::on_text_held()
{
}

/**
 * @brief Hook for a text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::on_event_code(u32 value)
{
}

/**
 * @brief Hook for a second text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::on_event_wait_code(u32 value)
{
}

/** @brief Hook for a text control code; the base window does nothing. */
inline void LibMessageWindow::on_page_wait()
{
}

/** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
void FieldMapCompletionWindow::update_state()
{
    if (g_field_context_ref->context->transition_active || receiver.notified)
    {
        if (!cut)
        {
            cut = true;

            if (visible && state >= 3)
            {
                text.enabled = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::update_state();
}

/**
 * @brief Build the transform's packet.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldMapCompletionWindow::build_packet(const void* matrix, void* context)
{
    LibCallbackTransform::build_packet(matrix, context);
}

/** Progress of the message the map shows once every cell of an area is explored. */
enum FieldMapCompletionState
{
    MAP_COMPLETION_IDLE = 0,
    MAP_COMPLETION_PENDING = 1,
    MAP_COMPLETION_SHOWING = 2,
    MAP_COMPLETION_CLOSED = 3
};

/** @brief Destroy the window, give the pad back to the field when the window took it and mark the map's completion message closed. */
void FieldMapCompletionWindow::on_closed()
{
    destroy();

    if (clear_context_flag)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    g_field_context_ref->context->loader->map_window->completion_state = MAP_COMPLETION_CLOSED;
}

/**
 * @brief Test whether the map only shows the cells the player has explored.
 * @return One when the map image is loaded and flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 FieldMapWindow::shows_explored_cells()
{
    FieldMapImage* image = map_image;

    if (image == 0)
    {
        return 0;
    }

    if (image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Replace the map's caption with a copy of a text.
 * @param text Caption text.
 */
void FieldMapWindow::set_caption(const char* text)
{
    if (caption_text)
    {
        delete[] caption_text;
    }

    s32 length = strlen(text);

    if (length > 0)
    {
        caption_text = new (1301, D_335008) char[length + 1];

        if (!caption_text)
        {
            func_115C20(1304, D_335008, 0xA0DA, 0, 0, 0, 0);
            return;
        }

        if (caption_text)
        {
            strcpy(caption_text, text);
        }
    }
}

/** PRIM values of the map's blended markers, drawn in the second GS context. */
enum
{
    MAP_PRIM_LINE_STRIP = 2,
    MAP_PRIM_TRIANGLE = 3,
    MAP_PRIM_CONTEXT2 = 0x200,
    MAP_MARKER_PRIM = MAP_PRIM_TRIANGLE | GS_PRIM_ABE | MAP_PRIM_CONTEXT2,
    MAP_RING_PRIM = MAP_PRIM_LINE_STRIP | MAP_PRIM_CONTEXT2,
    MAP_MARKER_FAN_PRIM = GS_PRIM_TRIANGLE_FAN | GS_PRIM_ABE | MAP_PRIM_CONTEXT2
};

/** Texture cache slots of the map image and its palette. */
enum
{
    MAP_PALETTE_SLOT = 0,
    MAP_TEXTURE_SLOT = 1
};

/** GS packet for one map marker: a GIF tag, PRIM, RGBAQ and three XYZ2 vertices. */
struct FieldMapMarkerPacket
{
    u64 tag;
    u64 registers;
    u64 prim;
    u32 rgba;
    u32 q;
    u64 vertices[3];
    u64 unk38;
};

/** Map position in pixels. */
struct FieldMapPoint
{
    s32 x;
    s32 y;
};

/** Points of the closed ring drawn around a marker. */
enum
{
    MAP_RING_POINTS = 9
};

/**
 * @brief Fade a marker colour's alpha by the map's fade level.
 * @param fade Fade level.
 * @param colour Colour.
 * @return The faded colour.
 */
static inline u32 map_marker_colour(float fade, u32 colour)
{
    s32 alpha = (s32)(colour >> 24) * fade / 128.0f;
    colour &= 0xFFFFFF;
    alpha <<= 24;
    return colour | alpha;
}

/**
 * @brief Test a shape's visibility bits.
 * @param flags Shape flag byte.
 * @return Whether bit 4 is set.
 */
static inline bool shape_shown(u8 flags)
{
    return flags & 0x10 ? true : false;
}

/**
 * @brief Mark every visible event shape on the map with a triangle, coloured by the shape's kind; on maps with
 *        hidden areas, only shapes in explored cells are shown. A debug option adds a ring around each.
 */
void FieldMapWindow::draw_event_markers()
{
    resident_packet_set_alpha_2(this->packet, g_normal_blend_alpha[0]);
    FieldListLinks* list = g_field_context_ref->context->event_shapes->list_head();
    FieldListLinks* link = list;
    float radius = (map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) ? 25.6f : 128.0f;
    FieldMapPoint ring[MAP_RING_POINTS];

    for (s32 i = 0; i < MAP_RING_POINTS; i++)
    {
        float angle = 0.7853982f * i;
        ring[i].x = (s32)(radius * lib_cosine_degree9(angle));
        ring[i].y = (s32)(radius * lib_sine_degree9(angle));
    }

    s64 depth = this->depth + 2;

    for (;;)
    {
        link = link->next;

        if (list == link)
        {
            break;
        }

        FieldEventShape* shape = static_cast<FieldEventShape*>(link);

        u8 kind;

        if (shape->shape_kind & 1)
        {
            continue;
        }

        if (shape->shape_kind & 2)
        {
            FieldScriptRectShape* box = static_cast<FieldScriptRectShape*>(shape);

            if (!shape_shown(box->triggers) && !(box->triggers & 0x20))
            {
                continue;
            }

            kind = box->script_flags;
        }
        else
        {
            FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(shape);

            if (!shape_shown(cylinder->triggers) && !(cylinder->triggers & 0x20))
            {
                continue;
            }

            kind = cylinder->script_flags;
        }

        FieldVec4A point;
        lib_transform_vector(matrix, &shape->centre, &point);
        s32 map_x = map_image->origin_x + (s32)(point.x / MAP_UNITS_PER_PIXEL);
        s32 scrolled_x = map_x - scroll_x;
        s32 x = scrolled_x + view_x;
        s32 map_y = map_image->origin_y + (s32)(-point.z / MAP_UNITS_PER_PIXEL);
        s32 scrolled_y = map_y - scroll_y;
        s32 y = scrolled_y + view_y;

        if (x < request_x || x >= request_x + request_width || y < request_y ||
            y >= request_y + request_height)
        {
            continue;
        }

        if (map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
        {
            s32 columns = map_image->width / MAP_CELL_PIXELS;
            s32 first_cell = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
            FieldRuntimeValues* section =
                (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
            s32 cell = first_cell + (map_x / MAP_CELL_PIXELS + columns * (map_y / MAP_CELL_PIXELS));

            // TODO: Guessed address arithmetic; the game adds the byte index to the section before the field offset.
            if ((((1 << (cell % 8)) & ((FieldRuntimeValues*)(cell / 8 + (u32)section))->bit_flags[0]) != 0) == false)
            {
                continue;
            }
        }

        u32 colour;

        switch (kind)
        {
        case 3:
            continue;
        case 2:
            colour = 0x80FFA0A0;
            break;
        case 1:
            colour = 0x8080FF80;
            break;
        default:
            colour = 0x8040FFFF;
            break;
        }

        FieldMapMarkerPacket* marker = reinterpret_cast<FieldMapMarkerPacket*>(resident_packet_reserve(this->packet, 4));

        if (!marker)
        {
            return;
        }

        marker->tag = this->marker.tag;
        marker->registers = this->marker.registers;
        marker->prim = MAP_MARKER_PRIM;
        marker->rgba = map_marker_colour(this->fade, colour);
        marker->vertices[0] = (depth << 32) | (((x + this->screen_left) << 4) | ((u64)((y + 4 + this->screen_top) << 4) << 16));
        marker->vertices[1] = (depth << 32) | (((x - 4 + this->screen_left) << 4) | ((u64)((y - 4 + this->screen_top) << 4) << 16));
        marker->vertices[2] = (depth << 32) | (((x + 4 + this->screen_left) << 4) | ((u64)((y - 4 + this->screen_top) << 4) << 16));
        resident_packet_align_cursor(this->packet, reinterpret_cast<u8*>(marker + 1));

        if (shape_line_options() & 0x4000)
        {
            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(this->packet, 4));

            if (!cursor)
            {
                return;
            }

            GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
            *reinterpret_cast<s64*>(cursor) = static_cast<s64>(GIF_TAG_NREG(12) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1);
            tag->fields.register0 = GIF_REGISTER_PRIM;
            tag->fields.register1 = GIF_REGISTER_RGBAQ;
            tag->fields.register2 = GIF_REGISTER_XYZ2;
            tag->fields.register3 = GIF_REGISTER_XYZ2;
            tag->fields.register4 = GIF_REGISTER_XYZ2;
            tag->fields.register5 = GIF_REGISTER_XYZ2;
            tag->fields.register6 = GIF_REGISTER_XYZ2;
            tag->fields.register7 = GIF_REGISTER_XYZ2;
            tag->fields.register8 = GIF_REGISTER_XYZ2;
            tag->fields.register9 = GIF_REGISTER_XYZ2;
            tag->fields.register10 = GIF_REGISTER_XYZ2;
            tag->fields.register11 = GIF_REGISTER_NOP;
            cursor[2] = MAP_RING_PRIM;
            *reinterpret_cast<u32*>(&cursor[3]) = map_marker_colour(this->fade, 0x804040FF);
            cursor += 4;

            for (s32 i = 0; i < MAP_RING_POINTS; i++)
            {
                *cursor++ = (depth << 32) | (((this->screen_left + (x + ring[i].x)) << 4) |
                                             ((u64)((this->screen_top + (y + ring[i].y)) << 4) << 16));
            }

            resident_packet_align_cursor(this->packet, reinterpret_cast<u8*>(cursor + 1));
        }
    }
}

/**
 * @brief Write a colour to the packet, with its alpha faded by the map's fade level.
 * @param cursor Packet cursor; moves past the RGBAQ doubleword.
 * @param map Map window.
 * @param colour Colour.
 */
static inline void put_colour(u64*& cursor, const FieldMapWindow* map, u32 colour)
{
    s32 alpha = colour >> 24;
    alpha = alpha * map->fade / 128.0f;
    colour = (colour & 0xFFFFFF) | (alpha << 24);
    *reinterpret_cast<u32*>(cursor) = colour;
    cursor++;
}

/**
 * @brief Test an actor's state bits.
 * @param actor Actor.
 * @param mask Bits to test.
 * @return Whether any of the bits is set.
 */
static inline u8 has_actor_flag(const FieldActor* actor, u32 mask)
{
    return actor->actor_flags & mask ? 1 : 0;
}

/**
 * @brief Test whether a list walk is back at the list's own node.
 * @param list List.
 * @param node Current node.
 * @return Whether the walk is done.
 */
static inline bool at_list_end(const void* list, const void* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test one bit of a flag array.
 * @param flags Flag bytes.
 * @param index Bit index.
 * @return Whether the bit is set.
 */
static inline bool test_area_bit(const u8* flags, s32 index)
{
    s32 mask = 1 << (index % 8);
    flags += index / 8;

    if (mask & *flags)
    {
        return true;
    }

    return false;
}

/**
 * @brief Fade a marker out over the last 300 units of its range.
 * @param distance Distance from the player.
 * @param range Range.
 * @return Alpha in the top byte.
 */
static inline u32 distance_alpha(float distance, float range)
{
    if (distance > range)
    {
        return 0;
    }

    if (distance > range - 300.0f)
    {
        return (u32)(128.0f * ((range - distance) / 300.0f)) << 24;
    }

    return 0x80000000;
}

/**
 * @brief Build an XYZ2 value for a map marker corner.
 * @param map Map window.
 * @param x Marker x in sixteenths of a pixel.
 * @param y Marker y in sixteenths of a pixel.
 * @param left Corner x offset in pixels.
 * @param top Corner y offset in pixels.
 * @param depth GS depth.
 * @return Packed vertex.
 */
static inline u64 map_vertex(const FieldMapWindow* map, s32 x, s32 y, s32 left, s32 top, s32 depth)
{
    return ((s64)depth << 32) | ((s64)(x + ((left + map->screen_left) << 4)) | ((s64)(y + ((top + map->screen_top) << 4)) << 16));
}

/**
 * @brief Draw a marker for every visible actor on the map: enemies fade with distance, exits and items pulse, and each
 *        marker gets a dark outline. On maps with hidden areas only explored cells are shown.
 */
void FieldMapWindow::draw_actor_markers()
{
    u32 pulse = (s32)timer % 64;

    if (pulse > 32)
    {
        pulse = 64 - pulse;
    }

    pulse = (pulse * 2 + 64) << 24;
    u32 fade = (s32)timer % 32;

    if (fade > 16)
    {
        fade = 32 - fade;
    }

    fade = (fade * 7 + 15) << 24;
    fade = (fade >> 7) + 0xFF + (fade >> 15);
    u64 blend = g_normal_blend_alpha[0];
    resident_packet_set_alpha_2(packet, blend);
    FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* node = list;
    s32 depth = this->depth + 2;
    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    for (;;)
    {
        node = node->next;

        if (at_list_end(list, node))
        {
            break;
        }

        FieldActor* actor = static_cast<FieldActor*>(node);
        FieldVec4A point;
        const FieldVec4A* position = &actor->position;
        lib_transform_vector(matrix, position, &point);

        if (actor->type_flags & FIELD_TYPE_PLAYER)
        {
            continue;
        }

        float map_x = this->map_image->origin_x + point.x / MAP_UNITS_PER_PIXEL;
        float map_y = this->map_image->origin_y + -point.z / MAP_UNITS_PER_PIXEL;
        s32 view_x = this->view_x;
        s32 view_y = this->view_y;
        float scrolled_x = map_x - scroll_x;
        float scrolled_y = map_y - scroll_y;
        float x = scrolled_x + view_x;
        float y = scrolled_y + view_y;

        if (x < view_x || x >= view_x + view_width || y < view_y || y >= view_y + view_height)
        {
            continue;
        }

        if (this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
        {
            s32 columns = this->map_image->width / MAP_CELL_PIXELS;
            s32 first_cell = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
            FieldRuntimeValues* section =
                (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

            const u8* flags = section->bit_flags;
            s32 cell = first_cell + ((s32)map_x / MAP_CELL_PIXELS + columns * ((s32)map_y / MAP_CELL_PIXELS));

            if (!test_area_bit(flags, cell))
            {
                continue;
            }
        }

        FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        u32 colour;

        if (actor->type_flags & FIELD_TYPE_ENEMY)
        {
            float distance = field_length(field_delta(focus, point));
            float range;

            if (values->variables[12] > 0)
            {
                range = 50000.0f;
            }
            else if (!lib_factor_counted(&settings->factor_counts, 0xEB))
            {
                range = 1000.0f;
            }
            else
            {
                range = 4000.0f;
            }

            colour = fade | distance_alpha(distance, range);
        }
        else if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            if (has_actor_flag(actor, 0x80000) || has_actor_flag(actor, 4))
            {
                continue;
            }

            colour = pulse | 0x80FFFF;
        }
        else if (actor->type_flags & FIELD_TYPE_PROXIMITY_ACTOR)
        {
            colour = pulse | 0x80FF80;
        }
        else if (actor->type_flags & FIELD_TYPE_PROXY)
        {
            if (!static_cast<FieldProxyActor*>(actor)->shown_on_map)
            {
                continue;
            }

            colour = pulse | 0xC0C0FF;
        }
        else if (actor->type_flags & FIELD_TYPE_TREASURE_CHEST)
        {
            if (values->variables[11] <= 0)
            {
                continue;
            }

            if (reinterpret_cast<FieldTreasureChest*>(actor)->is_opened())
            {
                colour = 0x80FF6060;
            }
            else
            {
                colour = pulse | 0xFFC0C0;
            }
        }
        else
        {
            continue;
        }

        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            break;
        }

        *cursor++ = quad_marker.tag;
        x *= 16.0f;
        y *= 16.0f;
        *cursor++ = quad_marker.registers;
        *cursor++ = MAP_MARKER_FAN_PRIM;

        if (actor->type_flags & FIELD_TYPE_TREASURE_CHEST)
        {
            put_colour(cursor, this, colour & 0xFF000000);
            *cursor++ = map_vertex(this, x, y, -6, 0, depth);
            *cursor++ = map_vertex(this, x, y, 0, -6, depth);
            *cursor++ = map_vertex(this, x, y, 6, 0, depth);
            *cursor++ = map_vertex(this, x, y, 0, 6, depth);
            *cursor++ = quad_marker.tag;
            *cursor++ = quad_marker.registers;
            *cursor++ = MAP_MARKER_FAN_PRIM;
            put_colour(cursor, this, colour);
            *cursor++ = map_vertex(this, x, y, -5, 0, depth);
            *cursor++ = map_vertex(this, x, y, 0, -5, depth);
            *cursor++ = map_vertex(this, x, y, 5, 0, depth);
            *cursor++ = map_vertex(this, x, y, 0, 5, depth);
        }
        else if (actor->type_flags & FIELD_TYPE_ENEMY)
        {
            s32 size;

            if (lib_factor_counted(&settings->factor_counts, 0xEC))
            {
                float reach = actor->radius;
                float radius = 0.6f * reach / MAP_UNITS_PER_PIXEL;

                if (radius < 2.0f)
                {
                    radius = 2.0f;
                }

                size = (s32)radius;
            }
            else
            {
                size = 2;
            }

            s32 outline = size + 1;
            put_colour(cursor, this, colour & 0xFF000000);
            *cursor++ = map_vertex(this, x, y, -outline, -outline, depth);
            *cursor++ = map_vertex(this, x, y, outline, -outline, depth);
            *cursor++ = map_vertex(this, x, y, outline, outline, depth);
            *cursor++ = map_vertex(this, x, y, -outline, outline, depth);
            *cursor++ = quad_marker.tag;
            *cursor++ = quad_marker.registers;
            *cursor++ = MAP_MARKER_FAN_PRIM;
            put_colour(cursor, this, colour);
            *cursor++ = map_vertex(this, x, y, -size, -size, depth);
            *cursor++ = map_vertex(this, x, y, size, -size, depth);
            *cursor++ = map_vertex(this, x, y, size, size, depth);
            *cursor++ = map_vertex(this, x, y, -size, size, depth);
        }
        else
        {
            put_colour(cursor, this, colour & 0xFF000000);
            *cursor++ = map_vertex(this, x, y, -3, -3, depth);
            *cursor++ = map_vertex(this, x, y, 2, -3, depth);
            *cursor++ = map_vertex(this, x, y, 2, 2, depth);
            *cursor++ = map_vertex(this, x, y, -3, 2, depth);
            *cursor++ = quad_marker.tag;
            *cursor++ = quad_marker.registers;
            *cursor++ = MAP_MARKER_FAN_PRIM;
            put_colour(cursor, this, colour);
            *cursor++ = map_vertex(this, x, y, -2, -2, depth);
            *cursor++ = map_vertex(this, x, y, 1, -2, depth);
            *cursor++ = map_vertex(this, x, y, 1, 1, depth);
            *cursor++ = map_vertex(this, x, y, -2, 1, depth);
        }

        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    }
}

/**
 * @brief Read a transform's position.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void map_transform_position(const LibTransform* transform, FieldVec4A* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Write one direction arrow to the packet: its colour, then its three corners around a point.
 * @param cursor Packet cursor; moves past the arrow.
 * @param map Map window.
 * @param x Arrow centre x.
 * @param y Arrow centre y.
 * @param depth GS depth.
 * @param colour Arrow colour.
 * @param tip Tip offset.
 * @param left Left corner offset.
 * @param right Right corner offset.
 */
static inline void put_arrow(u64*& cursor, const FieldMapWindow* map, s32 x, s32 y, s32 depth, u32 colour, const FieldVec4A& tip,
                             const FieldVec4A& left, const FieldVec4A& right)
{
    put_colour(cursor, map, colour);
    s32 screen_x = (x + map->screen_left) << 4;
    s32 screen_y = (y + map->screen_top) << 4;
    *cursor++ = ((s64)depth << 32) | ((u64)(u32)(screen_x - (s32)(16.0f * tip.x)) | ((u64)(u32)(screen_y + (s32)(16.0f * tip.z)) << 16));
    *cursor++ = ((s64)depth << 32) | ((u64)(u32)(screen_x - (s32)(16.0f * left.x)) | ((u64)(u32)(screen_y + (s32)(16.0f * left.z)) << 16));
    *cursor++ = ((s64)depth << 32) | ((u64)(u32)(screen_x - (s32)(16.0f * right.x)) | ((u64)(u32)(screen_y + (s32)(16.0f * right.z)) << 16));
    cursor++;
}

/**
 * @brief Copy a vector through its address.
 * @param destination Vector to write.
 * @param source Vector to copy.
 */
static inline void copy_point(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

extern u64 g_additive_blend_alpha[];

/**
 * @brief Draw the player on the map: a cone showing the camera's heading and field of view, then a pulsing arrow with
 *        a shadow that points where the player faces.
 * @param camera Camera the cone follows.
 */
void FieldMapWindow::draw_player_marker(const LibCamera* camera)
{
    s32 view_x = this->view_x;
    s32 view_y = this->view_y;
    s32 map_x = map_image->origin_x + (s32)(focus.x / MAP_UNITS_PER_PIXEL) - scroll_x;
    s32 map_y = map_image->origin_y + (s32)(-focus.z / MAP_UNITS_PER_PIXEL) - scroll_y;
    s32 x = map_x + view_x;
    s32 y = map_y + view_y;
    s32 depth = this->depth + 8;
    resident_packet_set_alpha_2(packet, g_additive_blend_alpha[0]);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 5));

    if (!cursor)
    {
        return;
    }

    *reinterpret_cast<s64*>(cursor++) = static_cast<s64>(GIF_TAG_NREG(8) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1);
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->fields.register0 = 0;
    tag->fields.register1 = 1;
    tag->fields.register2 = 5;
    tag->fields.register3 = 1;
    tag->fields.register4 = 5;
    tag->fields.register5 = 1;
    tag->fields.register6 = 5;
    tag->fields.register7 = 15;
    cursor++;
    *cursor++ = 0x24B;
    put_colour(cursor, this, 0x60FFC0C0);
    *cursor++ = ((s64)depth << 32) | (((x + screen_left) << 4) | ((u64)((y + screen_top) << 4) << 16));
    FieldVec4A direction;
    FieldVec4A target;
    map_transform_position(camera, &direction);

    if (camera->look_at_target)
    {
        map_transform_position(camera->look_at_target, &target);
    }

    float dx = target.x - direction.x;
    float dy = target.y - direction.y;
    float dz = target.z - direction.z;
    direction.w = target.w;
    direction.x = dx;
    direction.y = dy;
    direction.z = dz;
    lib_transform_vector(this->matrix, &direction, &direction);
    float length = 48.0f;
    float fov = camera->horizontal_fov;
    float heading;

    if (direction.x)
    {
        heading = atanf(direction.z / direction.x);

        if (direction.x < 0.0f)
        {
            heading += PI;
        }
    }
    else if (direction.z < 0.0f)
    {
        heading = -1.5707964f;
    }
    else
    {
        heading = 1.5707964f;
    }

    if (heading < 0.0f)
    {
        heading += TWO_PI;
    }

    float angle = heading + fov / 2.0f;
    s32 edge_x = x + (s32)(length * lib_cosine_degree9(angle));
    s32 edge_y = y + (s32)(length * -lib_sine_degree9(angle));
    *reinterpret_cast<u32*>(cursor) = 0;
    cursor++;
    *cursor++ = ((s64)depth << 32) | (((edge_x + screen_left) << 4) | ((u64)((edge_y + screen_top) << 4) << 16));
    angle = heading - fov / 2.0f;
    edge_x = x + (s32)(length * lib_cosine_degree9(angle));
    edge_y = y + (s32)(length * -lib_sine_degree9(angle));
    *reinterpret_cast<u32*>(cursor) = 0;
    cursor++;
    *cursor++ = ((s64)depth << 32) | (((edge_x + screen_left) << 4) | ((u64)((edge_y + screen_top) << 4) << 16));
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    LibTransform* transform = static_cast<LibTransform*>(g_field_context_ref->context->player->transform);

    if (!transform)
    {
        return;
    }

    LibMatrix44Value matrix = *transform->get_transform_matrix();
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    vu0_multiply_matrix(&matrix, &matrix, this->matrix);
    FieldVec4A right;
    FieldVec4A left;
    FieldVec4A tip;
    copy_point(&tip, &FieldVec4A(0.0f, 0.0f, -10.5f, 1.0f));
    lib_transform_vector(&matrix, &tip, &tip);
    copy_point(&left, &FieldVec4A(-5.0f, 0.0f, 6.5f, 1.0f));
    lib_transform_vector_loaded(&left, &left);
    copy_point(&right, &FieldVec4A(5.0f, 0.0f, 6.5f, 1.0f));
    lib_transform_vector_loaded(&right, &right);
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

    if (!cursor)
    {
        return;
    }

    *cursor++ = marker.tag;
    *cursor++ = marker.registers;
    *cursor++ = MAP_MARKER_PRIM;
    u32 pulse = (s32)timer % 64;

    if (pulse > 32)
    {
        pulse = 64 - pulse;
    }

    u32 colour = (pulse * 2 + 64) << 24 | 0x202020;
    put_arrow(cursor, this, x + 4, y + 3, depth, colour, tip, left, right);
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    resident_packet_set_alpha_2(packet, g_additive_blend_alpha[0]);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

    if (!cursor)
    {
        return;
    }

    *cursor++ = marker.tag;
    *cursor++ = marker.registers;
    *cursor++ = MAP_MARKER_PRIM;
    colour = (pulse * 2 + 64) << 24 | 0xFFFFFF;
    put_arrow(cursor, this, x, y, depth, colour, tip, left, right);
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

#define MAP_UNITS_PER_PIXEL 19.53125f

/**
 * @brief Read an image header's height.
 * @param header Image header.
 * @return Height in pixels.
 */
static inline s16 header_height(const FieldMapImage* header)
{
    return header->height;
}

/**
 * @brief Read an image header's width.
 * @param header Image header.
 * @return Width in pixels.
 */
static inline s16 header_width(const FieldMapImage* header)
{
    return header->width;
}

/**
 * @brief Fit a requested view rectangle to the image: centre the image when it is smaller than the view, otherwise
 * scroll it to the image's origin plus its offset, clamped to the image.
 * @param x Requested left edge.
 * @param y Requested top edge.
 * @param width Requested width.
 * @param height Requested height.
 */
void FieldMapWindow::fit_view(s32 x, s32 y, s32 width, s32 height)
{
    s32 view_x = x;
    s32 view_y = y;
    s32 view_width = width;
    s32 view_height = height;
    s32 image_width = header_width(map_image);

    if (image_width < width)
    {
        view_x += (width - image_width) / 2;
        view_width = map_image->width;
    }

    s32 image_height = header_height(map_image);

    if (image_height < height)
    {
        view_y += (height - image_height) / 2;
        view_height = map_image->height;
    }

    s32 scroll_x;

    if (image_width < width)
    {
        scroll_x = 0;
    }
    else
    {
        scroll_x = map_image->origin_x + focus.x / MAP_UNITS_PER_PIXEL - width / 2.0f;

        if (scroll_x < 0)
        {
            scroll_x = 0;
        }

        if (scroll_x + width >= image_width)
        {
            scroll_x = image_width - width;
        }
    }

    s32 scroll_y;

    if (image_height < height)
    {
        scroll_y = 0;
    }
    else
    {
        scroll_y = map_image->origin_y + -focus.z / MAP_UNITS_PER_PIXEL - height / 2.0f;

        if (scroll_y < 0)
        {
            scroll_y = 0;
        }

        if (scroll_y + height >= image_height)
        {
            scroll_y = image_height - height;
        }
    }

    this->view_x = view_x;
    this->view_y = view_y;
    this->view_width = view_width;
    this->view_height = view_height;
    this->scroll_x = scroll_x;
    this->scroll_y = scroll_y;
    request_x = x;
    request_y = y;
    request_width = width;
    request_height = height;
}

/**
 * @brief Release the image's texture and finish the packet.
 * @param argument Unused.
 */
void FieldMapWindow::on_notify(void* argument)
{
    g_texture_cache->release_texture(map_image->first, map_image->second);
    lib_finish_packet(this);
}

/** @brief Mark the batch drawn and queue its packet chunks, with the completion callback on the last one. */
void FieldMapWindow::render()
{
    FieldTransitionChunk* chunk = chunks;
    u32* extra = extra_packets;

    dma_pending = 1;

    if (palette_queued)
    {
        g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(*extra), 0, 0);
        extra++;
        extra_count--;
    }

    for (s32 i = 0; i < chunk_count; i++)
    {
        if (i < extra_count)
        {
            g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(*extra), 0, 0);
            extra++;
        }

        g_packet_queue->enqueue(LIB_PACKET_SEND, 0, reinterpret_cast<const void*>(chunk->address & 0x0FFFFFFF), chunk->size, 0);
        chunk++;
    }

    g_packet_queue->enqueue(LIB_PACKET_SEND, 0, reinterpret_cast<const void*>(chunk->address & 0x0FFFFFFF), chunk->size, static_cast<FieldCallback*>(this));
    resident_packet_submit(text->packet, 0);
}

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for the hidden layout.
 */
static inline u32 map_colour(const FieldMapWindow* map, s32 highlighted)
{
    u32 colour;

    switch (map->drawn_layout)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    case FIELD_MAP_LAYOUT_FULL:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return colour;
}

/** Position of one block of a map image, with the offset to the next block. */
struct FieldMapChunk
{
    s16 x;
    s16 y;
    u32 next;
};

/**
 * @brief Build an XYZ2 value for a point of the map window.
 * @param depth Depth value.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @return XYZ2 register value.
 */
static inline u64 map_point(s32 depth, s32 x, s32 y)
{
    return ((s64)depth << 32) | ((s64)(x << 4) | ((s64)(y << 4) << 16));
}

/**
 * @brief Build the field map's packet: upload the image blocks in view, draw them, then draw the markers, the
 * progress and the caption.
 *
 * Maps with flag bit 0 only show the cells whose bit is set in the save data's section, joined into horizontal runs.
 * @param matrix Camera passed on to the marker pass.
 */
void FieldMapWindow::build_map_packet(const void* matrix)
{
    s32 columns;
    s32 first_cell;
    const u8* flags;
    LibImageInfo* image;
    u8* chunk;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
    u32 colour = map_colour(this, 0);
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(this->map_image) + 0x20);
    image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    u32 texture = g_texture_cache->find_texture(image, *reinterpret_cast<u32*>(header->name), header->id, MAP_TEXTURE_SLOT,
                                                header->flags, 1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(image, *reinterpret_cast<u32*>(header->name), header->id, MAP_TEXTURE_SLOT,
                                                header->flags, 1, 0);
    }

    if (texture)
    {
        texture_address = texture;
    }
    else
    {
        g_texture_cache->stamp = 0;
        func_115C20(470, D_335008, 0xA129, 0, 0, 0, 0);
        return;
    }

    if (header->unk02)
    {
        LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        u32 clut = g_texture_cache->acquire_clut(header, MAP_PALETTE_SLOT, 0);

        if (clut)
        {
            u32 upload = reinterpret_cast<u32>(lib_ring_push_packet(g_texture_upload_ring, reinterpret_cast<const LibRingPacket*>(palette),
                                                             ((s64)palette->bitbltbuf & ~(0x3FFFLL << 32)) | ((s64)((u64)clut >> 6) << 32)));
            s32 blocks = (header->palette_size + 15) / 16;
            chain_cursor->control = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            chain_cursor++;
            chain_cursor->control = DMA_TAG(blocks, DMA_TAG_ID_REF, palette->colors);
            chain_cursor++;
            chain_cursor->control = DMA_TAG(0, DMA_TAG_ID_END, 0);
            chain_cursor++;
            extra_packets[extra_count] = reinterpret_cast<u32>(chain_cursor - 3) & 0x0FFFFFFF;
            extra_count++;
            palette_queued = 1;
        }
    }

    u64 tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[MAP_TEXTURE_SLOT]].tex0;
    u64 clut_tex0 = g_texture_cache->get_clut_tex0(MAP_PALETTE_SLOT, 0, 1) | 0x621300000ULL;
    tex0 |= g_texture_cache->get_clut_tex0(MAP_PALETTE_SLOT, 0, 2);
    resident_packet_set_tex0_2(packet, clut_tex0);
    resident_packet_set_tex0_2(packet, tex0);
    chunk = reinterpret_cast<u8*>(header) + image->pixel_offset;
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
    {
        columns = this->map_image->width / MAP_CELL_PIXELS;
        flags = section->bit_flags;
        first_cell = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
    }

    FieldDisplayScript* script = g_field_context_ref->context->script;

    for (;;)
    {
        FieldMapChunk* place = reinterpret_cast<FieldMapChunk*>(chunk + 8);

        if (scroll_x > place->x + this->map_image->tile_width || place->x >= scroll_x + view_width ||
            scroll_y > place->y + this->map_image->tile_height || scroll_y + view_height <= place->y)
        {
            if (!place->next)
            {
                break;
            }

            chunk += place->next;
            continue;
        }

        if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(upload_chain)) >> 4) < 0xFE)
        {
            LibImagePalette* pixels = reinterpret_cast<LibImagePalette*>(chunk);
            u32 upload = reinterpret_cast<u32>(lib_ring_push_packet(g_texture_upload_ring, reinterpret_cast<const LibRingPacket*>(pixels),
                                                             ((s64)pixels->bitbltbuf & ~(0x3FFFLL << 32)) | ((s64)((u64)texture_address >> 6) << 32)));
            s32 blocks = (image->data_size + 15) / 16;
            chain_cursor->control = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            chain_cursor++;
            chain_cursor->control = DMA_TAG(blocks, DMA_TAG_ID_REF, pixels->colors);
            chain_cursor++;
            chain_cursor->control = DMA_TAG(0, DMA_TAG_ID_END, 0);
            chain_cursor++;
            extra_packets[extra_count] = reinterpret_cast<u32>(chain_cursor - 3) & 0x0FFFFFFF;
            extra_count++;
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);

        if (!(this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) || test_script_flag(script, 0x47))
        {
            s32 x = place->x - scroll_x;

            if (x < 0)
            {
                u = scroll_x - place->x;
                x = view_x;
            }
            else
            {
                u = 0;
                x += view_x;
            }

            s32 y = place->y - scroll_y;

            if (y < 0)
            {
                v = scroll_y - place->y;
                y = view_y;
            }
            else
            {
                v = 0;
                y += view_y;
            }

            s32 right = view_x + view_width;

            if (right < this->map_image->tile_width + (x - u))
            {
                width = right - x;
            }
            else
            {
                width = this->map_image->tile_width - u;
            }

            if (view_y + view_height < this->map_image->tile_height + (y - v))
            {
                height = view_y + view_height - y;
            }
            else
            {
                height = this->map_image->tile_height - v;
            }

            resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

            if (!cursor)
            {
                return;
            }

            GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
            tag->tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            tag->fields.register0 = GIF_REGISTER_PRIM;
            tag->fields.register1 = GIF_REGISTER_RGBAQ;
            tag->fields.register2 = GIF_REGISTER_UV;
            tag->fields.register3 = GIF_REGISTER_XYZ2;
            tag->fields.register4 = GIF_REGISTER_UV;
            tag->fields.register5 = GIF_REGISTER_XYZ2;
            cursor += 2;
            *cursor++ = 0x356;
            *reinterpret_cast<u32*>(cursor) = colour;
            cursor++;
            *cursor++ = texel_centre(u, v);
            *cursor++ = map_point(depth, x + screen_left, y + screen_top);
            *cursor++ = texel_centre(u + width, v + height);
            *cursor++ = map_point(depth, x + width + screen_left, y + height + screen_top);
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }
        else
        {
            resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

            if (!cursor)
            {
                return;
            }

            GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
            tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            tag->fields.register0 = GIF_REGISTER_PRIM;
            tag->fields.register1 = GIF_REGISTER_RGBAQ;
            cursor += 2;
            *cursor++ = 0x356;
            *reinterpret_cast<u32*>(cursor) = colour;
            cursor++;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
            cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));

            if (!cursor)
            {
                return;
            }

            tag = reinterpret_cast<GsGifTag*>(cursor);
            s32 count = 0;
            tag->fields.register0 = GIF_REGISTER_UV;
            tag->fields.register1 = GIF_REGISTER_XYZ2;
            tag->fields.register2 = GIF_REGISTER_UV;
            tag->fields.register3 = GIF_REGISTER_XYZ2;
            cursor += 2;

            for (s32 y = place->y; y < place->y + this->map_image->tile_height; y += MAP_CELL_PIXELS)
            {
                s32 row = y / MAP_CELL_PIXELS;

                if (y >= scroll_y + view_height)
                {
                    break;
                }

                if (scroll_y <= y + MAP_CELL_PIXELS)
                {
                    s32 run;

                    for (s32 x = place->x; x < place->x + this->map_image->tile_width; x += run * MAP_CELL_PIXELS)
                    {
                        run = 1;

                        if (x >= scroll_x + view_width)
                        {
                            break;
                        }

                        if (scroll_x <= x + MAP_CELL_PIXELS)
                        {
                            s32 cell;
                            s32 tile;
                            s32 column = x / MAP_CELL_PIXELS;
                            cell = first_cell + (column + columns * row);

                            if ((1 << (cell % 8)) & flags[cell / 8])
                            {
                                s32 u = x - place->x;
                                run = 0;

                                for (tile = u / MAP_CELL_PIXELS; column < columns && tile < this->map_image->tile_width / MAP_CELL_PIXELS; tile++)
                                {
                                    if (!((1 << (cell % 8)) & flags[cell / 8]))
                                    {
                                        break;
                                    }

                                    run++;
                                    column++;
                                    cell++;
                                }

                                s32 width = run * MAP_CELL_PIXELS;
                                s32 scrolled_x = x - scroll_x;
                                s32 draw_x = scrolled_x + view_x;
                                s32 scrolled_y = y - scroll_y;
                                s32 draw_y = scrolled_y + view_y;
                                s32 v = y - place->y;
                                *cursor++ = texel_centre(x - place->x, v);
                                *cursor++ =
                                    ((s64)depth << 32) | ((s64)((draw_x + screen_left) << 4) | ((s64)((draw_y + screen_top) << 4) << 16));
                                *cursor++ = (s64)(s32)((((v + 16) * 16 + 8) << 16) | ((u + width) * 16 + 8));
                                *cursor++ = ((s64)depth << 32) | ((s64)((draw_x + width + screen_left) << 4) | ((s64)((draw_y + MAP_CELL_PIXELS + screen_top) << 4) << 16));
                                count++;
                                run++;
                            }
                        }
                    }
                }
            }

            if (count > 0)
            {
                tag->tag = (s64)count | (GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP);
                resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
            }
        }

        u32 end = reinterpret_cast<u32>(resident_packet_reserve(packet, 0));
        chunks[chunk_count].size = (end - chunks[chunk_count].address) >> 4;
        chunk_count++;
        chunks[chunk_count].address = end;

        if (!place->next)
        {
            break;
        }

        chunk += place->next;
    }

    resident_packet_add_rectangle(packet, request_x, request_y, request_x + request_width, request_y + request_height,
                                  depth - 8, colour & 0xFF000000);
    draw_event_markers();
    draw_actor_markers();

    if (!hide_player)
    {
        draw_player_marker(static_cast<const LibCamera*>(matrix));
    }

    char buffer[64];
    u32 text_colour = ((s32)(128.0f * fade / 128.0f) << 24) | 0xFFFFFF;
    FieldResourceDescriptor* area = &g_field_resources[g_field_context_ref->context->loader->map_index];

    if ((this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) && static_cast<s8>(area->map_area) > 0 && completion)
    {
        if (counts_progress && !g_field_context_ref->context->script->event_active)
        {
            float percent = (float)(explored_cells * 100) / (float)completion->cell_count;

            if (percent >= 99.0f)
            {
                percent = 100.0f;
            }

            s32 whole = (s32)percent;
            float rest = 100.0f * (percent - (float)whole);
            s32 hundredths = (s32)rest;

            if (rest > 0.0f && !hundredths)
            {
                hundredths = 1;
            }

            if (percent >= 100.0f)
            {
                sprintf(buffer, D_335018);
            }
            else
            {
                sprintf(buffer, D_335028, whole, hundredths);
            }

            func_004D91E0(text, text_colour, 0x14, 0x14);
            s32 text_width = func_004D99F0(text, buffer);
            func_004D9980(text, request_x + request_width - text_width - 0x14, request_y + request_height - 0xA);
            func_004D9590(text, buffer);

            if (script->event_active)
            {
                progress_delay = 30.0f;
            }

            if (progress_delay > 0.0f)
            {
                progress_delay -= field_frame_ticks();
            }
            else if (percent >= 100.0f && !script->event_active && !g_field_context_ref->context->state_flags.menu_open &&
                     !test_script_flag(script, completion->flag))
            {
                completion_state = MAP_COMPLETION_PENDING;
            }
        }

        func_004D91E0(text, text_colour, 0x10, 0x10);
        sprintf(buffer, D_335038, explored_cells, area_cells);
        func_004D9980(text, request_x + 0x30, request_y - 0x10);
        func_004D9590(text, buffer);
    }

    func_004D91E0(text, text_colour, 0x12, 0x12);

    if (caption_text)
    {
        s32 text_width = func_004D99F0(text, caption_text);
        func_004D9980(text, request_x + request_width - text_width - 0x70, request_y + request_height - 8);
        func_004D9590(text, caption_text);
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 9));

    if (!cursor)
    {
        return;
    }

    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
    tag->tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    cursor += 2;
    *cursor++ = 1;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = 4;
    *cursor++ = GS_REGISTER_TEXCLUT;
    *cursor++ = 0x61;
    *cursor++ = GS_REGISTER_TEX1_2;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_2;
    *cursor++ = 0x5000D;
    *cursor++ = GS_REGISTER_TEST_2;
    *cursor++ = 0x8000008080ULL;
    *cursor++ = GS_REGISTER_TEXA;
    *cursor++ = 0x03FF000003FF0000ULL;
    *cursor++ = GS_REGISTER_SCISSOR_2;
    *cursor++ = GIF_TAG_EOP;
    *cursor++ = 0;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    chunks[chunk_count].size = (reinterpret_cast<u32>(cursor) - static_cast<u32>(chunks[chunk_count].address)) >> 4;
}

/**
 * @brief Build the image's fade colour from its alpha.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour with the scaled alpha in the top byte; undefined for modes other than 0 and 1.
 */
u32 FieldMapWindow::update_fade_colour(s32 highlighted)
{
    return map_colour(this, highlighted);
}

/**
 * @brief Fade the map in or out, fit the view for its layout, then start the packet with the scissor rectangle and
 * let the hook and build_map_packet add the rest.
 * @param matrix Camera passed on to build_map_packet.
 * @param context Unused.
 */
void FieldMapWindow::build_packet(const void* matrix, void* context)
{
    packet_built = 0;
    dma_pending = 0;

    if (!image_buffer || !packet || g_field_context_ref->context->state_flags.battle_starting ||
        field_debug_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->unkde_2 ||
        g_field_context_ref->context->is_suspended || g_field_context_ref->context->state_flags.menu_open)
    {
        return;
    }

    bool ready = false;
    u8 mode;

    if (layout == FIELD_MAP_LAYOUT_HIDDEN)
    {
        if (previous_layout != FIELD_MAP_LAYOUT_HIDDEN && !(fade <= 0.0f))
        {
            fade -= 8.0f * field_frame_ticks();

            if (fade <= 0.0f)
            {
                fade = 0.0f;
            }

            mode = previous_layout;
            ready = true;
        }
    }
    else
    {
        fade += 8.0f * field_frame_ticks();

        if (!(fade < 0.0f))
        {
            if (!(fade < 128.0f))
            {
                fade = 128.0f;
            }

            mode = layout;
            ready = true;
        }
    }

    if (!ready)
    {
        return;
    }

    switch (mode)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        fit_view(screen_right - screen_left - 0xD4, screen_bottom - screen_top - 0xB4, 0xB4, 0x9C);
        break;
    case FIELD_MAP_LAYOUT_FULL:
        fit_view((screen_right - screen_left - 0x1C0) / 2, (screen_bottom - screen_top - 0x180) / 2, 0x1C0,
                      0x180);
        break;
    }

    drawn_layout = mode;
    chain_cursor = reinterpret_cast<DmaSourceTag*>(reinterpret_cast<u32>(upload_chain) | UNCACHED_SEGMENT);
    chunk_count = 0;
    extra_count = 0;
    palette_queued = 0;
    text->begin(0, 0);
    resident_packet_rewind(packet);
    chunks[chunk_count].address = reinterpret_cast<u32>(resident_packet_reserve(packet, 0));
    resident_packet_add_register(packet, 0x3F, 0);
    packet->unk15 = 1;
    resident_packet_add_register(packet, 0x4F, 0x31000000);
    resident_packet_add_register(packet, 0x41,
                                 ((u64)(request_y + request_height) & 0xFFFF) << 48 |
                                     ((u64)(u16)request_y << 32 |
                                      ((u64)(request_x & 0xFFFF) | ((u64)(request_x + request_width) & 0xFFFF) << 16)));

    if (hook)
    {
        hook->build(this);
    }

    build_map_packet(matrix);
    packet_built = 1;
}

/**
 * @brief Invert a rotation matrix in place.
 * @param matrix Matrix to invert.
 */
static inline void invert_matrix(LibMatrix44Value* matrix)
{
    vu0_start_microprogram_2d0_vf1_vf4(matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(matrix);
}

/**
 * @brief Test one of the section's map flags.
 * @param section Resident save section.
 * @param index Flag index.
 * @return Nonzero when the flag is set; zero past the last flag.
 */
static inline u8 test_map_flag(FieldRuntimeValues* section, s32 index)
{
    if (index >= 0x50000)
    {
        return 0;
    }

    return (section->bit_flags[index / 8] & (1 << (index % 8))) ? true : false;
}

/**
 * @brief Set one of the section's map flags.
 * @param section Resident save section.
 * @param index Flag index.
 * @return Whether the flag exists.
 */
static inline bool set_map_flag(FieldRuntimeValues* section, s32 index)
{
    if (index >= 0x50000)
    {
        return false;
    }

    u8 mask = 1 << (index % 8);
    section->bit_flags[index / 8] |= mask;
    return true;
}

/**
 * @brief Test whether the script already takes the pad input.
 * @param state Field script state.
 * @return Whether bit 0 at offset 0x4C8 is set.
 */
static inline bool takes_input(const FieldDisplayScript* state)
{
    return state->event_active;
}

/**
 * @brief Set or clear one of the script flags in the save section.
 * @param flags Save section values.
 * @param index Flag index.
 * @param value New state.
 */
static inline void set_script_flag(FieldRuntimeValues* flags, s32 index, bool value)
{
    flags->flags[index / 8] = (flags->flags[index / 8] & ~(1 << (index % 8))) | (value << (index % 8));
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldDisplayScript* script)
{
    if ((s32)script->resource_slot > 0)
    {
        return;
    }

    if (static_cast<u32*>(script->script_data)[1])
    {
        u8* data = static_cast<u8*>(script->script_data);
        script->resource_slot = func_00460B50(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
}

/**
 * @brief Return a script's text resource slot, loading it first when it isn't loaded yet.
 * @param script Script that owns the slot.
 * @return Resource slot.
 */
static inline u32 script_text_source(FieldDisplayScript* script)
{
    if ((s32)script->resource_slot <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->resource_slot;
}

/**
 * @brief Return the field script's text resource slot.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    return script_text_source(g_field_context_ref->context->script);
}

/**
 * @brief Test the option lock of a debug state.
 * @param state Debug state.
 * @return One when its options are locked, otherwise zero.
 */
// TODO: The shared inline tests this with one comparison; only this split with a u8 matches here.
static inline u8 options_are_locked(const FieldDebugState* state)
{
    return state->options_locked <= 0 ? 0 : 1;
}

/**
 * @brief Test whether the debug options are locked.
 * @param state Debug state, or null.
 * @return Whether there is a debug state with its options locked.
 */
static inline bool debug_options_locked(const FieldDebugState* state)
{
    return state ? options_are_locked(state) : 0;
}


/** @brief Update the map: its display mode, visited cells and completion message. */
void FieldMapWindow::update()
{
    FieldVec4B angles;
    FieldVec4B quaternion;

    if ((g_field_context_ref->context->script->event_active && !show_during_events) || !image_buffer || !packet || g_field_context_ref->context->state_flags.battle_starting ||
        g_field_context_ref->context->is_disc_notice_shown() || field_event_skip_prompt_open(g_field_context_ref) ||
        debug_options_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->unkde_2 ||
        g_field_context_ref->context->is_suspended || g_field_context_ref->context->state_flags.menu_open)
    {
        if (layout != FIELD_MAP_LAYOUT_HIDDEN)
        {
            previous_layout = layout;
        }

        layout = FIELD_MAP_LAYOUT_HIDDEN;
    }
    else
    {
        FieldRuntimeValues* section =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

        if (pressed_buttons(reinterpret_cast<u16*>(g_field_context_ref->settings_record)[7]))
        {
            previous_layout = layout;
            u8 mode = section->map_layout + 1;

            if (mode >= FIELD_MAP_LAYOUT_COUNT)
            {
                mode = FIELD_MAP_LAYOUT_CORNER;
            }

            section->map_layout = mode;
        }

        layout = section->map_layout;
    }

    timer += field_frame_ticks();
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles.x, &g_field_context_ref->context->camera->view_direction, 0.0f);
    lib_quaternion_from_euler(&quaternion, &angles.x);
    quaternion_matrix(reinterpret_cast<LibMatrix44Value*>(matrix), &quaternion);
    invert_matrix(reinterpret_cast<LibMatrix44Value*>(matrix));

    if (!hide_player && g_field_context_ref->context->player->transform)
    {
        map_transform_position(static_cast<LibTransform*>(g_field_context_ref->context->player->transform),
                               reinterpret_cast<FieldVec4A*>(&angles));
        lib_transform_vector(matrix, &angles, &focus);
    }
    else
    {
        angles.set(g_field_context_ref->context->camera->focus.current_position);
        lib_transform_vector(matrix, &angles, &focus);
    }

    s32 area_index = g_field_context_ref->context->loader->map_index;
    FieldResourceDescriptor* resource = &g_field_resources[area_index];

    if ((map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) && !g_field_context_ref->context->script->event_active && !g_field_context_ref->context->state_flags.menu_open &&
        static_cast<s32>(resource->first_map_cell) >= 0)
    {
        s32 columns = map_image->width / MAP_CELL_PIXELS;
        s32 first = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
        s32 end = first + g_field_resources[g_field_context_ref->context->loader->map_index].map_cell_count;
        FieldRuntimeValues* section =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

        if (timer > 10.0f)
        {
            s32 left = map_image->origin_x + (s32)(focus.x / MAP_UNITS_PER_PIXEL);
            s32 top = map_image->origin_y + (s32)(-focus.z / MAP_UNITS_PER_PIXEL);
            s32 cells = 3;
            left -= MAP_CELL_PIXELS;
            top -= MAP_CELL_PIXELS;

            for (s32 i = 0; i < cells; i++)
            {
                s32 y = top + i * MAP_CELL_PIXELS;

                for (s32 j = 0; j < cells; j++)
                {
                    s32 x = left + j * MAP_CELL_PIXELS;

                    if (x >= 0 && x < map_image->width && y >= 0 && y < map_image->height)
                    {
                        s32 column = x / MAP_CELL_PIXELS;

                        if (column < columns)
                        {
                            s32 index = first + (column + columns * (y / MAP_CELL_PIXELS));

                            if (index < end && static_cast<s8>(resource->map_area) >= -1)
                            {
                                if (!test_map_flag(section, index))
                                {
                                    explored_cells++;
                                }

                                if (!set_map_flag(section, index))
                                {
                                    func_002BB300(g_field_context_ref->context->debug_state, 0x4A, 0, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (completion_state > 0)
    {
        switch (completion_state)
        {
        case MAP_COMPLETION_PENDING:
            if (g_field_context_ref->context->script->event_active || g_field_context_ref->context->state_flags.menu_open)
            {
                completion_state = MAP_COMPLETION_IDLE;
            }
            else
            {
                FieldRuntimeValues* flags = field_name_section();
                set_script_flag(flags, completion->flag, true);
                g_field_context_ref->context->script->game_flag_command(D_328810[completion->area], 1);

                if (resource_slot >= 0)
                {
                    lib_release_resource_slot(g_field_runtime, resource_slot);
                }

                void* data = g_field_context_ref->context->archives->find_entry_data(0x535953, 0, 0);

                if (data)
                {
                    FieldMapCompletionWindow* window = new (327, D_335008) FieldMapCompletionWindow;
                    resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 0x7F) & ~0x7F));
                    s32 slot = resource_slot;
                    window->text.pad_index = 0;

                    if (!takes_input(g_field_context_ref->context->script))
                    {
                        g_field_context_ref->context->script->event_active = 1;
                        window->clear_context_flag = 1;
                    }

                    window->setup(slot, 0x24, 0xC0001, 91.0f, 96.0f, 456.0f, 109.0f, 0);
                    static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
                    completion_state = MAP_COMPLETION_SHOWING;
                    FieldRisingMessageWindow* reward = new (333, D_335008) FieldRisingMessageWindow;
                    FieldCallback* receiver = &window->receiver;
                    reward->init(receiver, field_script_text_source(), 1000000, 1, 0x7F, 0);
                    static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(reward), -1);
                }
                else
                {
                    completion_state = MAP_COMPLETION_IDLE;
                }
            }

            break;

        case MAP_COMPLETION_CLOSED:
            if (resource_slot >= 0)
            {
                lib_release_resource_slot(g_field_runtime, resource_slot);
                resource_slot = -1;
            }

            completion_state = MAP_COMPLETION_IDLE;
            break;
        }
    }
}

/** @brief Start not notified. */
FieldNotifiedFlag::FieldNotifiedFlag()
{
    notified = 0;
}

/**
 * @brief Set the packet size and allocate the packet buffer.
 * @param quadwords Packet size in quadwords.
 */
void FieldMapWindow::allocate_packet(s32 quadwords)
{
    packet_quadwords = quadwords;
    packet = new LibPacketBuffer(quadwords);

    if (!packet)
    {
        func_115C20(207, D_335008, 0xA0D9, 0, 0, 0, 0);
        return;
    }
}

/**
 * @brief Set up the map image, then count the explored cells of the current area and find its completion record, and create the caption's printer.
 *
 * Maps of areas below -1, or without map cells, don't count progress. Otherwise the cells of every distinct map of the
 * area are counted into flag_count and the explored ones into set_flag_count.
 * @param buffer Image buffer; the image starts at its first 128-byte boundary.
 * @param unused Unused.
 */
void FieldMapWindow::setup_image(void* buffer, u32 unused)
{
    image_buffer = static_cast<u8*>(buffer);
    map_image = reinterpret_cast<FieldMapImage*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    fade = -64.0f;
    explored_cells = 0;

    FieldResourceDescriptor* resource = &g_field_resources[g_field_context_ref->context->loader->map_index];

    if (static_cast<s8>(resource->map_area) >= -1 && static_cast<s32>(resource->first_map_cell) >= 0)
    {
        counts_progress = 1;

        FieldResourceDescriptor* found[32];
        s32 count = 0;
        u8 area = resource->map_area;

        for (s32 j = 0; g_field_resources[j].byte_count; j++)
        {
            if (area == static_cast<s8>(g_field_resources[j].map_area))
            {
                bool listed = false;

                for (s32 i = 0; i < count; i++)
                {
                    if (found[i]->first_map_cell == g_field_resources[j].first_map_cell)
                    {
                        listed = true;
                        break;
                    }
                }

                if (!listed)
                {
                    found[count++] = &g_field_resources[j];
                }
            }
        }

        area_cells = 0;
        explored_cells = 0;
        FieldRuntimeValues* section =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        u8* flags = section->bit_flags;

        for (s32 i = 0; i < count; i++)
        {
            area_cells = found[i]->map_cell_count + area_cells;

            s32 bit = found[i]->first_map_cell;
            s32 end = bit + found[i]->map_cell_count;

            for (; bit < end; bit++)
            {
                if ((1 << (bit % 8)) & flags[bit / 8])
                {
                    explored_cells++;
                }
            }
        }

        for (s32 i = 0; D_328850[i].flag != -1; i++)
        {
            if (D_328850[i].area == static_cast<s8>(resource->map_area))
            {
                completion = &D_328850[i];
                break;
            }
        }
    }
    else
    {
        counts_progress = 0;
    }

    text = new (187, D_335008) LibScreenText(0x200);

    if (!text)
    {
        func_115C20(190, D_335008, 0xA0D8, 0, 0, 0, 0);
        return;
    }

    text->depth = depth + 0x10;
    text->unk18 = 1;
    text->begin(0, 0);
}

/** @brief Free the image buffer, the packet buffer, the caption and its printer, and release the resource slot. */
FieldMapWindow::~FieldMapWindow()
{
    delete[] image_buffer;
    image_buffer = 0;
    delete packet;
    packet = 0;
    delete text;
    text = 0;
    delete[] caption_text;
    caption_text = 0;

    if (resource_slot >= 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }
}

/**
 * @brief Start with no resources, the default draw depth and the marker GIF tags, then fit the
 * map to the screen.
 */
FieldMapWindow::FieldMapWindow()
{
    image_buffer = 0;
    map_image = 0;
    packet = 0;
    text = 0;
    caption_text = 0;
    hook = 0;
    completion = 0;
    timer = 0;
    unk13d8 = 0;
    layout = FIELD_MAP_LAYOUT_HIDDEN;
    previous_layout = layout;
    depth = g_screen_overlay_depth - 0x80;
    fade = 0.0f;
    texture_address = 0;
    progress_delay = 30.0f;
    show_during_events = 0;
    hide_player = 0;
    counts_progress = 0;
    completion_state = MAP_COMPLETION_IDLE;
    resource_slot = -1;
    LibVector4 position;
    set_vector(&position, 0.0f, 0.0f, 0.0f, (float)depth);
    set_translation_vector(&position);
    quad_marker.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    quad_marker.fields.register0 = GIF_REGISTER_PRIM;
    quad_marker.fields.register1 = GIF_REGISTER_RGBAQ;
    quad_marker.fields.register2 = GIF_REGISTER_XYZ2;
    quad_marker.fields.register3 = GIF_REGISTER_XYZ2;
    quad_marker.fields.register4 = GIF_REGISTER_XYZ2;
    quad_marker.fields.register5 = GIF_REGISTER_XYZ2;
    marker.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    marker.fields.register0 = GIF_REGISTER_PRIM;
    marker.fields.register1 = GIF_REGISTER_RGBAQ;
    marker.fields.register2 = GIF_REGISTER_XYZ2;
    marker.fields.register3 = GIF_REGISTER_XYZ2;
    marker.fields.register4 = GIF_REGISTER_XYZ2;
    marker.fields.register5 = GIF_REGISTER_NOP;
    LibDisplay* display = g_display;
    screen_left = 0x800 - display->display_area.width / 2;
    screen_top = 0x800 - display->display_area.height / 2;
    screen_right = display->display_area.width / 2 + 0x800;
    screen_bottom = display->display_area.height / 2 + 0x800;
    build_pass = 1;
    draw_flags = 0x400;
    type_id = 0x4001;
    FlushCache(0);
}

/**
 * @brief Record the notification.
 * @param argument Unused.
 */
void FieldNotifiedFlag::on_notify(void* argument)
{
    notified = 1;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldMapWindow::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldMapWindow::set_default_draw_bucket()
{
    draw_bucket = 9;
}
