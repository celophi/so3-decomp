#include "include_asm.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/event_actor.h"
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
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_map.h"

extern const FieldMapCompletion g_map_completions[];

#define MAP_UNITS_PER_PIXEL 19.53125f
#define MAP_CELL_PIXELS 16

/** Progress of the message the map shows once every cell of an area is explored. */
enum FieldMapCompletionState
{
    MAP_COMPLETION_IDLE = 0,
    MAP_COMPLETION_PENDING = 1,
    MAP_COMPLETION_SHOWING = 2,
    MAP_COMPLETION_CLOSED = 3
};

static const s32 MAP_TEXT_DELAY_FRAMES = 5;

/** PRIM values of the map's blended markers, drawn in the second GS context. */
enum
{
    MAP_PRIM_TRIANGLE = 3,
    MAP_PRIM_CONTEXT2 = 0x200,
    MAP_MARKER_PRIM = MAP_PRIM_TRIANGLE | GS_PRIM_ABE | MAP_PRIM_CONTEXT2,
    MAP_MARKER_FAN_PRIM = GS_PRIM_TRIANGLE_FAN | GS_PRIM_ABE | MAP_PRIM_CONTEXT2
};

/** Texture cache slots of the map image and its palette. */
enum
{
    MAP_PALETTE_SLOT = 0x3A,
    MAP_TEXTURE_SLOT = 0x3B
};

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
    virtual void func_00412C40();

    /** @brief Destroy the window, give the pad back to the field when the window took it and mark the map's completion message closed. */
    virtual void func_004619B0();

    FieldNotifiedFlag receiver;
    s32 unk1078;
    u8 cut : 1;
    u8 clear_context_flag : 1;
};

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
inline void LibMessageWindow::func_00461980(s16 first, s16 second, u32 third)
{
}

/** @brief Hook for the event flagged at 0x105F; the base window does nothing. */
inline void LibMessageWindow::func_00461990()
{
}

/**
 * @brief Hook for a text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::func_004619C0(u32 value)
{
}

/**
 * @brief Hook for a second text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::func_004619D0(u32 value)
{
}

/** @brief Hook for a text control code; the base window does nothing. */
inline void LibMessageWindow::func_004619E0()
{
}

/** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
void FieldMapCompletionWindow::func_00412C40()
{
    if (g_field_context_ref->context->transition_active || receiver.notified)
    {
        if (!cut)
        {
            cut = true;

            if (unkab && state >= 3)
            {
                text.unk3d = 0;
                state = 7;
                mode &= ~0x80000;
                mode |= 0x80000000;
            }
        }
    }

    LibMessageWindow::func_00412C40();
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

/** @brief Destroy the window, give the pad back to the field when the window took it and mark the map's completion message closed. */
void FieldMapCompletionWindow::func_004619B0()
{
    destroy();

    if (clear_context_flag)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    g_field_context_ref->context->loader->map_window->completion_state = MAP_COMPLETION_CLOSED;
}

/** The fields of FieldMapWindow that its text helpers use. */
struct FieldMapWindowTexts
{
    u8 unk00[0x11C];
    FieldMapImage* map_image;
    u8 unk120[0xC];
    LibContainer* container;
    FieldListObject* caption;
    u32 progress_text;
    u8 unk138[0x10D4];
    s32 resource_slot;
    u32 caption_key;
    u8 unk1214[4];
    s32 text_delay;
};

/**
 * @brief Drop the map's caption and progress texts and release their container and the system text slot; they are
 *        built again a few frames after the map is shown again.
 * @param map Map window.
 */
void field_map_release_texts(FieldMapWindowTexts* map)
{
    map->caption = 0;
    map->progress_text = 0;

    if (map->container != 0)
    {
        map->container->destroy();
        map->container = 0;
    }

    if (map->resource_slot >= 0)
    {
        lib_release_resource_slot(g_field_runtime, map->resource_slot);
    }

    map->resource_slot = -1;
    map->text_delay = MAP_TEXT_DELAY_FRAMES;
}

/**
 * @brief Test whether the map only shows the cells the player has explored.
 * @param map Map window.
 * @return One when the map image is loaded and flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 field_map_shows_explored_cells(FieldMapWindowTexts* map)
{
    FieldMapImage* image = map->map_image;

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
 * @brief Drop the map's caption and pick the script text shown in its place.
 * @param map Map window.
 * @param key Text key in the field script's text slot, or -1 for none.
 */
void field_map_set_caption(FieldMapWindowTexts* map, u32 key)
{
    if (map->caption != 0)
    {
        map->caption->release();
        map->caption = 0;
    }

    map->caption_key = key;
}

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
 *        hidden areas, only shapes in explored cells are shown.
 */
void FieldMapWindow::draw_event_markers()
{
    resident_packet_set_alpha_2(this->packet, D_4ED330[0]);
    FieldEventShape* list = static_cast<FieldEventShape*>(g_field_context_ref->context->event_shapes);
    FieldEventShape* shape = list;
    s64 depth = this->depth + 2;

    for (;;)
    {
        shape = static_cast<FieldEventShape*>(shape->next);

        if (list == shape)
        {
            break;
        }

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
        func_00433730(matrix, &shape->centre, &point);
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
            FieldNameSection* section =
                (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
            s32 cell = first_cell + (map_x / MAP_CELL_PIXELS + columns * (map_y / MAP_CELL_PIXELS));

            // TODO: Guessed address arithmetic; the game adds the byte index to the section before the field offset.
            if ((((1 << (cell % 8)) & ((FieldNameSection*)(cell / 8 + (u32)section))->bit_flags[0]) != 0) == false)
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
        marker->rgba = map_marker_colour(this->fade, colour & 0xFF000000);
        marker->vertices[0] = (depth << 32) | (((x + this->screen_left) << 4) | ((u64)((y + 5 + this->screen_top) << 4) << 16));
        marker->vertices[1] = (depth << 32) | (((x - 5 + this->screen_left) << 4) | ((u64)((y - 5 + this->screen_top) << 4) << 16));
        marker->vertices[2] = (depth << 32) | (((x + 5 + this->screen_left) << 4) | ((u64)((y - 5 + this->screen_top) << 4) << 16));
        resident_packet_align_cursor(this->packet, reinterpret_cast<u8*>(marker + 1));
        marker = reinterpret_cast<FieldMapMarkerPacket*>(resident_packet_reserve(this->packet, 4));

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
 * @brief Get the box an event actor covers on the map.
 * @param actor Event actor.
 * @return Offset and size of the box.
 */
static inline const FieldVec4A* shape_box(const FieldProxyActor* actor)
{
    return &actor->unk300;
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
    u64 blend = D_4ED330[0];
    resident_packet_set_alpha_2(packet, blend);
    FieldListLinks* list = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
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
        func_00433730(matrix, position, &point);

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
            FieldNameSection* section =
                (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

            const u8* flags = section->bit_flags;
            s32 cell = first_cell + ((s32)map_x / MAP_CELL_PIXELS + columns * ((s32)map_y / MAP_CELL_PIXELS));

            if (!test_area_bit(flags, cell))
            {
                continue;
            }
        }

        FieldNameSection* values = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        u32 colour;

        if (actor->type_flags & FIELD_TYPE_ENEMY)
        {
            if (has_actor_flag(actor, 4))
            {
                continue;
            }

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
            colour = pulse | 0x40FF40;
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
        else
        {
            s32 left = -2;
            s32 right = 1;
            s32 top = left;
            s32 bottom = right;

            if (actor->type_flags & FIELD_TYPE_PROXIMITY_ACTOR)
            {
                left = -3;
                right = 3;
                top = left;
                bottom = right;
            }

            if (actor->type_flags & FIELD_TYPE_ENEMY)
            {
                if (lib_factor_counted(&settings->factor_counts, 0xEC))
                {
                    float reach = actor->radius;
                    float radius = 0.6f * reach / MAP_UNITS_PER_PIXEL;

                    if (radius < 2.0f)
                    {
                        radius = 2.0f;
                    }

                    bottom = (s32)radius;
                }
                else
                {
                    bottom = 2;
                }

                top = -bottom;
                left = top;
                right = bottom;
            }

            if ((actor->type_flags & FIELD_TYPE_PROXY) && shape_box(static_cast<FieldProxyActor*>(actor))->x != 0.0f)
            {
                const FieldVec4A* box = shape_box(static_cast<FieldProxyActor*>(actor));
                x += 16.0f * (box->x / MAP_UNITS_PER_PIXEL);
                y += 16.0f * (box->z / MAP_UNITS_PER_PIXEL);
                right = (s32)(0.5f * (box->y / MAP_UNITS_PER_PIXEL));
                bottom = (s32)(0.5f * (box->w / MAP_UNITS_PER_PIXEL));
                left = -right;
                top = -bottom;
            }

            put_colour(cursor, this, colour & 0xFF000000);
            *cursor++ = map_vertex(this, x, y, left - 1, top - 1, depth);
            *cursor++ = map_vertex(this, x, y, right + 1, top - 1, depth);
            *cursor++ = map_vertex(this, x, y, right + 1, bottom + 1, depth);
            *cursor++ = map_vertex(this, x, y, left - 1, bottom + 1, depth);
            *cursor++ = quad_marker.tag;
            *cursor++ = quad_marker.registers;
            *cursor++ = MAP_MARKER_FAN_PRIM;
            put_colour(cursor, this, colour);
            *cursor++ = map_vertex(this, x, y, left, top, depth);
            *cursor++ = map_vertex(this, x, y, right, top, depth);
            *cursor++ = map_vertex(this, x, y, right, bottom, depth);
            *cursor++ = map_vertex(this, x, y, left, bottom, depth);
        }

        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    }
}

extern u64 D_4ED328[];

/**
 * @brief Copy a vector through its address.
 * @param destination Vector to write.
 * @param source Vector to copy.
 */
static inline void copy_point(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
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
    resident_packet_set_alpha_2(packet, D_4ED328[0]);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 5));

    if (!cursor)
    {
        return;
    }

    *cursor++ = 0x8400000000008001ULL;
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
    func_00433730(this->matrix, &direction, &direction);
    float length = 48.0f;
    float fov = camera->horizontal_fov;
    float heading;

    if (direction.x > 0.01f || direction.x < -0.01f)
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
    LibTransform* transform = static_cast<LibTransform*>(static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->transform);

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
    func_00433730(&matrix, &tip, &tip);
    copy_point(&left, &FieldVec4A(-5.0f, 0.0f, 6.5f, 1.0f));
    func_004336E0(&left, &left);
    copy_point(&right, &FieldVec4A(5.0f, 0.0f, 6.5f, 1.0f));
    func_004336E0(&right, &right);
    resident_packet_set_alpha_2(packet, D_4ED330[0]);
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
    resident_packet_set_alpha_2(packet, D_4ED328[0]);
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
 * @brief Read an image header's height.
 * @param header Image header.
 * @return Height in pixels.
 */
static inline s16 header_height(const FieldMapImage* header)
{
    return header->height;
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
        func_4DC4F0(g_packet_queue, 3, 0, *extra, 0, 0);
        extra++;
        extra_count--;
    }

    for (s32 i = 0; i < chunk_count; i++)
    {
        if (i < extra_count)
        {
            func_4DC4F0(g_packet_queue, 3, 0, *extra, 0, 0);
            extra++;
        }

        func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, 0);
        chunk++;
    }

    func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, static_cast<FieldCallback*>(this));
}

struct LibRingPacket;

/* Lib.bin call, not owned by this overlay. */
LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

extern LibPacketRing* D_001B6644;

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
 * @brief Build the field map's packet: upload the image blocks in view, draw them, then draw the markers.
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
    s32 u;
    s32 v;
    s32 width;
    s32 height;
    u32 colour = map_colour(this, 0);
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(this->map_image) + 0x20);
    image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    u32 texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), *reinterpret_cast<u32*>(header->name), header->id, MAP_TEXTURE_SLOT,
                                                header->flags, 1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), *reinterpret_cast<u32*>(header->name), header->id, MAP_TEXTURE_SLOT,
                                                header->flags, 1, 0);
    }

    if (texture)
    {
        texture_address = texture;
    }
    else
    {
        g_texture_cache->stamp = 0;
        return;
    }

    if (header->unk02)
    {
        LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        u32 clut = g_texture_cache->func_004A6EA0(header, MAP_PALETTE_SLOT, 0);

        if (clut)
        {
            u32 upload = reinterpret_cast<u32>(func_004DB410(D_001B6644, reinterpret_cast<const LibRingPacket*>(palette),
                                                             (palette->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32)));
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
    u8* chunk = reinterpret_cast<u8*>(header) + image->pixel_offset;
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
    {
        columns = this->map_image->width / MAP_CELL_PIXELS;
        flags = section->bit_flags;
        first_cell = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
    }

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
            u32 upload = reinterpret_cast<u32>(func_004DB410(D_001B6644, reinterpret_cast<const LibRingPacket*>(pixels),
                                                             (pixels->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)texture_address >> 6) << 32)));
            s32 blocks = (s32)(image->data_size + 15) / 16;
            (chain_cursor++)->control = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            (chain_cursor++)->control = DMA_TAG(blocks, DMA_TAG_ID_REF, pixels->colors);
            (chain_cursor++)->control = DMA_TAG(0, DMA_TAG_ID_END, 0);
            extra_packets[extra_count] = reinterpret_cast<u32>(chain_cursor - 3) & 0x0FFFFFFF;
            extra_count++;
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);

        if (!(this->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS))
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

            const FieldMapImage* values = this->map_image;
            s32 end = view_x + view_width;

            if (end < values->tile_width + (x - u))
            {
                width = end - x;
            }
            else
            {
                width = values->tile_width - u;
            }

            if (view_y + view_height < this->map_image->tile_height + (y - v))
            {
                height = view_y + view_height - y;
            }
            else
            {
                height = this->map_image->tile_height - v;
            }

            resident_packet_set_alpha_2(packet, D_4ED330[0]);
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
            resident_packet_set_alpha_2(packet, D_4ED330[0]);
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
                                *cursor++ = map_point(depth, draw_x + width + screen_left, draw_y + MAP_CELL_PIXELS + screen_top);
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
    unk63 = 0;
    dma_pending = 0;

    if (!image_buffer || !packet || g_field_context_ref->context->state_flags.battle_starting || g_field_context_ref->context->is_suspended ||
        g_field_context_ref->context->state_flags.menu_open)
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
    resident_packet_rewind(packet);
    chunks[chunk_count].address = reinterpret_cast<u32>(resident_packet_reserve(packet, 0));
    resident_packet_add_register(packet, 0x3F, 0);
    packet->unk15 = 1;
    resident_packet_add_register(packet, 0x4F, 0x31000000);
    resident_packet_add_register(packet, 0x41,
                                 ((u64)(request_y + request_height) & 0xFFFF) << 48 |
                                     ((u64)(u16)request_y << 32 |
                                      ((u64)(request_x & 0xFFFF) | ((u64)(request_x + request_width) & 0xFFFF) << 16)));
    resident_packet_add_register(packet, 0x48, 0x5000D);

    if (hook)
    {
        hook->build(this);
    }

    build_map_packet(matrix);
    unk63 = 1;
}

extern const s16 g_map_completion_game_flags[];
extern const char g_map_scene_root_name[];

void func_4CEE30(float* vector, const void* target, float z_angle);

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
static inline u8 test_map_flag(FieldNameSection* section, s32 index)
{
    if (index >= 0x60000)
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
static inline bool set_map_flag(FieldNameSection* section, s32 index)
{
    if (index >= 0x60000)
    {
        return false;
    }

    u8 mask = 1 << (index % 8);
    section->bit_flags[index / 8] |= mask;
    return true;
}

/**
 * @brief Pick the message window's width for the language.
 * @return Width in pixels.
 */
static inline float message_width()
{
    switch (g_field_context_ref->context->language)
    {
    case 0:
        return 456.0f;

    default:
        return 512.0f;
    }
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
        script->resource_slot = lib_load_resource_slot(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
    else if (script->use_fallback_resources && script->fallback_resources)
    {
        script->resource_slot = lib_load_resource_slot(g_field_runtime, script->fallback_resources);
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
    return script_text_source(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));
}

/**
 * @brief Get a camera motion's position.
 * @param motion Camera motion.
 * @return Its position.
 */
static inline const FieldVec4B& motion_position(const FieldTransformMotion& motion)
{
    return reinterpret_cast<const FieldVec4B&>(motion.current_position);
}

/**
 * @brief Set the container's value at 0xE0 and mark it for rebuilding.
 * @param container Container to update.
 * @param value New value.
 */
static inline void set_container_fade(LibContainer* container, float value)
{
    container->unkE0 = value;
    container->geometry_dirty = 1;
}

/**
 * @brief Test whether the script already takes the pad input.
 * @param state Field script state.
 * @return Whether bit 0 at offset 0x4C8 is set.
 */
static inline bool takes_input(const ResidentContextScript* state)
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

/** @brief Update the map: its display mode, visited cells, direction arrow scene, texts and completion message. */
void FieldMapWindow::update()
{
    float scale_x;
    float scale_y;
    FieldVec4B angles;
    FieldVec4B quaternion;

    if ((g_field_context_ref->context->script->event_active && !show_during_events) || !image_buffer || !packet || g_field_context_ref->context->state_flags.battle_starting ||
        reinterpret_cast<FieldDiscNoticeContext*>(g_field_context_ref->context)->field_is_disc_notice_shown() || field_list_window_open(g_field_context_ref) ||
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
        FieldNameSection* section = field_name_section();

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

    if (resource_slot < 0 && text_delay <= 0)
    {
        void* data = g_field_context_ref->context->archives->find_entry_data(0x535953, 0, 0);

        if (data)
        {
            resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 0x7F) & ~0x7F));
        }
    }

    timer += field_frame_ticks();
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    func_4CEE30(&angles.x, &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->view_direction, 0.0f);
    lib_quaternion_from_euler(&quaternion, &angles.x);
    quaternion_matrix(reinterpret_cast<LibMatrix44Value*>(matrix), &quaternion);
    invert_matrix(reinterpret_cast<LibMatrix44Value*>(matrix));

    if (!hide_player && static_cast<FieldObject*>(g_field_context_ref->context->player)->transform)
    {
        map_transform_position(static_cast<LibTransform*>(static_cast<FieldObject*>(g_field_context_ref->context->player)->transform),
                               reinterpret_cast<FieldVec4A*>(&angles));
        func_00433730(matrix, &angles, &focus);
    }
    else
    {
        angles.set(static_cast<FieldCamera*>(g_field_context_ref->context->camera)->focus.current_position);
        func_00433730(matrix, &angles, &focus);
    }

    s32 area_index = g_field_context_ref->context->loader->map_index;
    FieldResourceDescriptor* resource = &g_field_resources[area_index];

    if ((map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) && !g_field_context_ref->context->script->event_active && !g_field_context_ref->context->state_flags.menu_open &&
        !g_field_context_ref->context->state_flags.exit_pending && !g_field_context_ref->context->is_suspended && static_cast<s32>(resource->first_map_cell) >= 0)
    {
        s32 columns = map_image->width / MAP_CELL_PIXELS;
        s32 first = g_field_resources[g_field_context_ref->context->loader->map_index].first_map_cell;
        s32 end = first + g_field_resources[g_field_context_ref->context->loader->map_index].map_cell_count;
        FieldNameSection* section = field_name_section();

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

                                (void)set_map_flag(section, index);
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
            if (g_field_context_ref->context->script->event_active || g_field_context_ref->context->state_flags.menu_open ||
                g_field_context_ref->context->state_flags.battle_starting || resource_slot < 0)
            {
                completion_state = MAP_COMPLETION_IDLE;
            }
            else
            {
                FieldRuntimeValues* flags = reinterpret_cast<FieldRuntimeValues*>(field_name_section());
                set_script_flag(flags, completion->flag, true);
                reinterpret_cast<FieldScriptCommandState*>(g_field_context_ref->context->script)->game_flag_command(g_map_completion_game_flags[completion->area], 1);
                FieldMapCompletionWindow* window = new (0) FieldMapCompletionWindow;
                s32 slot = resource_slot;
                window->text.pad_index = 0;

                if (!takes_input(g_field_context_ref->context->script))
                {
                    g_field_context_ref->context->script->event_active = 1;
                    window->clear_context_flag = 1;
                }

                float width = message_width();
                window->setup(slot, 0x24, 0xC0001, 0.5f * (640.0f - width), 96.0f, width, 109.0f, 0);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
                completion_state = MAP_COMPLETION_SHOWING;
                FieldRisingMessageWindow* reward = new (0) FieldRisingMessageWindow;
                FieldCallback* receiver = &window->receiver;
                reward->init(receiver, field_script_text_source(), 1000000, 1, 0x7F, 0);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(reward), -1);
            }

            break;

        case MAP_COMPLETION_CLOSED:
            completion_state = MAP_COMPLETION_IDLE;
            break;
        }
    }

    if (!scene)
    {
        void* model_data = g_field_context_ref->context->archives->find_entry_data('CHAR', 0xF901, 0);
        void* animation_data = g_field_context_ref->context->archives->find_entry_data('ANIM', 0xF901, 0);

        if (model_data && animation_data)
        {
            scene = new (0) LibScene;
            lib_scene_use_data(scene, (u8*)(((u32)model_data + 0x7F) & ~0x7F));

            if (lib_scene_build_objects(scene, g_display, g_update_list, lights, reinterpret_cast<LibDisplayManager*>(draw_list),
                                        static_cast<LibRenderer*>(g_renderer), 1))
            {
                scene->func_00472720(1);
                scene_node = static_cast<LibTransform*>(lib_find_transform_entry(scene, g_map_scene_root_name));

                if (scene_node)
                {
                    scene_node->set_translation_vector(reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f)));
                }

                LibScene* objects = scene;
                s32 count = objects->header->count;

                for (s32 i = 0; i < count; i++)
                {
                    LibManagedEntry* entry = &objects->entries[i];

                    if (!entry->unk00 && entry->metadata->kind == 1)
                    {
                        LibModelBase* model = static_cast<LibModelBase*>(entry->handle);
                        model->display_manager = reinterpret_cast<LibDisplayManager*>(draw_list);
                        LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));
                        mesh->unk04 = 1;
                        mesh->unk3c = 6;
                        model->set_blend_mode(0);
                    }
                }

                animation = new (0) LibAnimation;

                if (animation)
                {
                    animation->set_resource((void*)(((u32)animation_data + 0x7F) & ~0x7F));
                    lib_animation_bind_channels(animation, scene, 0);
                }
            }
        }
    }
    else if (layout == FIELD_MAP_LAYOUT_HIDDEN)
    {
        if (scene_visible)
        {
            func_00472A00(scene, true);
            scene_visible = false;
        }
    }
    else
    {
        if (!scene_visible)
        {
            func_00472A00(scene, false);
            scene_visible = 1;
        }

        if (layout == FIELD_MAP_LAYOUT_CORNER)
        {
            camera->set_centre(2272.0f, 2064.0f);
        }
        else
        {
            camera->set_centre(2272.0f, 2176.0f);
        }

        FieldVec4B direction;
        ResidentContextRef* from_ref = g_field_context_ref;
        ResidentContextRef* to_ref = g_field_context_ref;
        const FieldTransformMotion& from = static_cast<FieldCamera*>(from_ref->context->camera)->motion;
        const FieldTransformMotion& to = static_cast<FieldCamera*>(to_ref->context->camera)->focus;
        direction = motion_position(from) - motion_position(to);
        float flat = ee_sqrt_in_place(direction.x * direction.x + direction.z * direction.z);

        if (ee_abs(direction.y / flat) < 1.0f)
        {
            direction.y = -flat;
        }

        direction.w = 1.0f;
        func_004CF640(&direction.x);
        direction *= 250.0f;
        ResidentContextRef* viewer_ref = g_field_context_ref;
        const FieldCamera* viewer = static_cast<FieldCamera*>(viewer_ref->context->camera);
        FieldVec4B turn;
        turn.x = 0.0f;
        turn.y = 0.0f;
        turn.z = 0.0f;
        turn.w = 1.0f;
        func_4CEE30(&turn.x, &viewer->view_direction, 0.0f);
        FieldVec4B rotation;
        lib_quaternion_from_euler(&rotation, &turn.x);
        LibMatrix44Value view;
        quaternion_matrix(&view, &rotation);
        invert_matrix(&view);
        func_00433730(&view, &direction, &direction);
        camera->set_translation_vector(reinterpret_cast<const LibVector4*>(&direction));

        if (animation)
        {
            animation_frame += field_frame_ticks();

            if (animation_frame > animation->unk64)
            {
                animation_frame = 0.0f;
            }

            lib_animation_apply_frame(animation, animation_frame, 0);
        }
    }

    if (g_field_context_ref->context->state_flags.menu_open || g_field_context_ref->context->state_flags.battle_starting ||
        g_field_context_ref->context->state_flags.exit_pending || g_field_context_ref->context->state_flags.credits_active ||
        field_movie_active(g_field_context_ref) || g_field_context_ref->context->is_suspended)
    {
        caption = 0;
        progress_text = 0;

        if (container)
        {
            container->destroy();
            container = 0;
        }

        if (resource_slot >= 0)
        {
            lib_release_resource_slot(g_field_runtime, resource_slot);
        }

        resource_slot = -1;
        text_delay = MAP_TEXT_DELAY_FRAMES;
        return;
    }

    if (text_delay > 0)
    {
        text_delay--;
        return;
    }

    if (!container)
    {
        container = new (0) LibContainer(12, 0.0f, 0.0f, 0.0f);
        set_container_fade(container, 0.0f);
        lib_queue_display_object(g_field_runtime, container);
    }

    if (!container)
    {
        return;
    }

    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

    if (static_cast<s32>(caption_key) >= 0 && static_cast<s32>(script_text_source(script)) > 0 && !caption)
    {
        caption = new (0) LibTextWidget;
        lib_container_attach_widget(container, caption);

        if (!caption->init_resource_rectangle(160.0f, 440.0f, 320.0f, 48.0f, script_text_source(script), caption_key, 1))
        {
            return;
        }

        caption->set_horizontal_align(2);
        caption->set_scale(0.85f, 0.85f);
    }

    set_container_fade(container, fade <= 0.0f ? 0.0f : fade);
    g_display->get_area_scale(&scale_x, &scale_y);
    float right = (float)(request_x + request_width) / scale_x;
    float bottom = 2.0f * ((float)(request_y + request_height) / scale_y);

    if (caption)
    {
        caption->set_position(right - 432.0f, 16.0f + bottom);
    }

    FieldResourceDescriptor* area = &g_field_resources[g_field_context_ref->context->loader->map_index];

    if ((map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS) && static_cast<s8>(area->map_area) > 0 && completion && resource_slot >= 0)
    {
        if (counts_progress && !script->event_mode)
        {
            float percent = (float)(explored_cells * 100) / (float)completion->cell_count;

            if (percent >= 99.0f)
            {
                percent = 100.0f;
            }

            s32 whole = (s32)percent;
            float rest = 100.0f * (percent - (float)whole);
            s32 tens = (s32)(rest / 10.0f);
            s32 ones = (s32)(rest - (float)(tens * 10));
            s32 key;

            if (percent >= 100.0f)
            {
                key = 0x29;
            }
            else
            {
                script->variables[23] = whole;
                script->variables[24] = tens;
                script->variables[25] = ones;
                key = 0x28;
            }

            if (!progress_text)
            {
                progress_text = new (0) LibTextWidget;
                lib_container_attach_widget(container, progress_text);

                if (!progress_text->init_resource_rectangle(right - 128.0f, 16.0f + bottom, 128.0f, 48.0f, resource_slot, key, 1))
                {
                    return;
                }

                progress_text->set_scale(0.85f, 0.85f);
                progress_text->set_horizontal_align(2);
                progress_key = key;
            }
            else
            {
                progress_text->set_position(right - 128.0f, 16.0f + bottom);
            }

            if (!progress_text->unk3d)
            {
                progress_text->unk3d = 1;
            }

            if (progress_delay > 0.0f)
            {
                progress_delay -= field_frame_ticks();
            }
            else if (percent >= 100.0f && !g_field_context_ref->context->state_flags.menu_open &&
                     !test_script_flag(reinterpret_cast<ResidentContextScript*>(script), completion->flag))
            {
                completion_state = MAP_COMPLETION_PENDING;
            }

            if (progress_key != key && !completion_state)
            {
                lib_text_set_resource(progress_text, resource_slot, key, 0);
                progress_key = key;
            }
        }
        else
        {
            if (progress_text && progress_text->unk3d)
            {
                progress_text->unk3d = 0;
            }

            if (script->event_mode)
            {
                progress_delay = 30.0f;
            }
        }
    }
}

/** @brief Start not notified. */
FieldNotifiedFlag::FieldNotifiedFlag()
{
    notified = 0;
}

#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"

/** @brief Initialize the panel. */
inline LibClass1722E0::LibClass1722E0()
{
    unk38 = 2;
}

/** @brief Initialize the widget. */
inline LibClass175170::LibClass175170()
{
    unk38 = 8;
}

/** @brief Construct the multiline text. */
inline LibMessageWindowText::LibMessageWindowText()
{
}

/** @brief Construct the window's widgets and give it type 0x6FF2. */
LibMessageWindow::LibMessageWindow()
{
    set_type_id(0x6FF2);
}

/**
 * @brief Set the packet size and allocate the packet buffer.
 * @param quadwords Packet size in quadwords.
 */
void FieldMapWindow::allocate_packet(s32 quadwords)
{
    packet_quadwords = quadwords;
    packet = new (0) FieldGsPacket(quadwords);
}

/**
 * @brief Set up the map image, then count the explored cells of the current area and find its completion record.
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
        FieldNameSection* section =
            (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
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

        for (s32 i = 0; g_map_completions[i].flag != -1; i++)
        {
            if (g_map_completions[i].area == static_cast<s8>(resource->map_area))
            {
                completion = &g_map_completions[i];
                return;
            }
        }
    }
    else
    {
        counts_progress = 0;
    }
}

/** @brief Release the scene objects, the container and the resource slot, then queue the batch for release. */
void FieldMapWindow::destroy()
{
    if (camera)
    {
        camera->destroy();
        camera = 0;
    }

    if (camera_target)
    {
        camera_target->destroy();
        camera_target = 0;
    }

    LibListObject& list = *draw_list;
    lib_object_detach_owner(&list);
    resident_enqueue_object(g_resident_release_queues, static_cast<LibListObject*>(draw_list));

    if (lights)
    {
        lights->destroy();
        lights = 0;
    }

    caption = 0;
    progress_text = 0;

    if (container)
    {
        container->destroy();
        container = 0;
    }

    if (resource_slot >= 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    resource_slot = -1;
    text_delay = MAP_TEXT_DELAY_FRAMES;

    if (scene)
    {
        scene->destroy();
        scene = 0;
    }

    if (animation)
    {
        animation->destroy();
        animation = 0;
    }

    scene_node = 0;
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: The target inlines all seven base destructors, more levels than the default depth allows.
#pragma push
#pragma inline_depth(7)

/** @brief Free the buffer and the packet buffer. */
FieldMapWindow::~FieldMapWindow()
{
    delete[] image_buffer;
    image_buffer = 0;
    delete packet;
    packet = 0;
}
#pragma pop

#include "overlays/lib/display_manager_inlines.h"

/**
 * @brief Set the light list's red, green and blue scale.
 * @param lights Light list to update.
 * @param scale Scale for all three channels.
 */
static inline void set_light_scale(LibLightList* lights, float scale)
{
    lights->unk310.x = scale;
    lights->unk310.y = scale;
    lights->unk310.z = scale;
}

/**
 * @brief Set the camera's screen rectangle and far depth.
 * @param camera Camera to update.
 * @param left Left edge.
 * @param top Top edge.
 * @param right Right edge.
 * @param bottom Bottom edge.
 * @param depth Far depth.
 */
static inline void set_camera_screen(LibCamera* camera, s32 left, s32 top, s32 right, s32 bottom, float depth)
{
    // TODO: Declaring the converted edges bottom-up is what gives the game's FPR order.
    float y1 = bottom;
    float x1 = right;
    float y0 = top;
    float x0 = left;
    camera->screen_min.x = x0;
    camera->screen_min.y = y0;
    camera->screen_min.z = 1.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = x1;
    camera->screen_max.y = y1;
    camera->screen_max.z = depth;
    camera->screen_max.w = 1.0f;
}

/**
 * @brief Start with no resources, the default draw depth and the marker GIF tags, then create the image's draw list,
 * lights, camera and camera target, and fit the camera to the screen.
 */
FieldMapWindow::FieldMapWindow()
{
    image_buffer = 0;
    map_image = 0;
    packet = 0;
    hook = 0;
    completion = 0;
    container = 0;
    caption = 0;
    progress_text = 0;
    scene = 0;
    animation = 0;
    scene_node = 0;
    timer = 0;
    unk13d8 = 0;
    layout = FIELD_MAP_LAYOUT_HIDDEN;
    previous_layout = layout;
    depth = 0xFED260;
    fade = 0.0f;
    texture_address = 0;
    progress_delay = 30.0f;
    animation_frame = 0;
    show_during_events = 0;
    hide_player = 0;
    counts_progress = 0;
    scene_visible = 1;
    completion_state = MAP_COMPLETION_IDLE;
    resource_slot = -1;
    caption_key = -1;
    progress_key = -1;
    text_delay = 0;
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
    LibCameraContext* display = g_display;
    screen_left = 0x800 - display->display_area.width / 2;
    screen_top = 0x800 - display->display_area.height / 2;
    screen_right = display->display_area.width / 2 + 0x800;
    screen_bottom = display->display_area.height / 2 + 0x800;
    draw_list = new (0) LibClass178F30;
    g_update_list->append_node(static_cast<LibListObject*>(draw_list), -1);
    lights = new (0) LibLightList;
    set_light_scale(lights, 1.5f);
    lights->manager = reinterpret_cast<LibDisplayManager*>(draw_list);
    camera = new (0) LibCamera(g_display);
    camera_target = new (0) LibTransform;
    camera->look_at_target = camera_target;
    LibVector4 eye;
    set_vector(&eye, 0.0f, -100.0f, 450.0f, 1.0f);
    camera->set_translation_vector(&eye);
    camera->roll_angle = 0.0f;
    LibVector4 target;
    set_vector(&target, 0.0f, 0.0f, 0.0f, 1.0f);
    camera_target->set_translation_vector(&target);
    set_camera_screen(camera, screen_left, screen_top, screen_right, screen_bottom, D_001B6694 - 16);
    camera->set_depth_range(0xFED260, 0xFFFFFA);
    camera->horizontal_fov = 0.767944932f;
    camera->unk3d2 = 1;
    camera->set_centre(2272.0f, 2080.0f);
    camera->width_scale = 1.0f;
    camera->unk270 = 0.5f;
    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }

    draw_list->append_node(camera, -1);
    draw_list->current_display = camera;
    unk65 = 1;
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
