#include "include_asm.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/lib/image_header.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_class_1539D0.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"

extern "C" const FieldRecord302610 D_302610[];

/* Lib.bin data, not owned by this overlay: GS register values passed to resident_packet_set_alpha_2. */
extern "C" u64 D_4ED330[];

/** Completion receiver with vtable D_153720 in main data and a request flag. */
class FieldClass153720 : public FieldClass1DD400
{
public:
    /** @brief Start with the request flag clear. */
    FieldClass153720();

    /**
     * @brief Flag the request.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 requested : 1;
    u8 unk04_1 : 7;
};

/** Message window that sets the loader's batch state when it closes, with vtables D_153640, D_15365C and D_1536D0 in main data. */
class FieldClass153640 : public LibMessageWindow
{
public:
    /** @brief Start with the text uncut and no context flag to clear. */
    FieldClass153640()
    {
        cut = false;
        clear_context_flag = false;
        unk1078 = -1;
    }

    /** @brief Destroy the window. */
    virtual ~FieldClass153640();

    /**
     * @brief Build the transform's packet.
     * @param matrix Packet matrix.
     * @param context Packet context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Cut the text short the first time the field or the window asks for it, then run the window's states. */
    virtual void func_00412C40();

    /** @brief Destroy the window, clear the context flag when asked to and set the loader's batch state to 3. */
    virtual void func_004619B0();

    FieldClass153720 receiver;
    s32 unk1078;
    u8 cut : 1;
    u8 clear_context_flag : 1;
};




/**
 * @brief Start or stop the actor's animation over a duration, then refresh its nodes unless it was started.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation.
 * @param duration Animation duration; a negative one also sets state bit 3.
 */
void func_0024DE80(FieldClass1535B0* actor, u8 enabled, float duration)
{
    actor->unk334_3 = 0;

    if (!actor->unk318)
    {
        return;
    }

    actor->unk31c = duration;
    actor->unk334_1 = enabled;
    func_0024DC50(actor, actor->unk310, !enabled);

    if (actor->unk334_1)
    {
        return;
    }

    if (duration < 0.0f)
    {
        actor->unk334_3 = 1;
    }

    func_0024DA50(actor, actor->unk310);
}

/** @brief Test whether the actor follows its track vertically (flag 0x2 at offset 0x204). */
static inline u8 moves_vertically(const FieldClass1535B0* actor)
{
    return (actor->unk204 & 2) ? 1 : 0;
}

/** @brief Replace a point with the track curve's point just before its end, when the track has a curve. */
static inline void track_end_point(FieldClass15B950* track, FieldVec4B& point)
{
    if (track->unk78)
    {
        point = track->unk78->func_slot80(track->unk80 - 0.01f);
    }
}

/** @brief Keep the current position as the previous one and clear the velocity through a copied constant. */
static inline void start_motion_step(FieldClass1535B0* actor)
{
    actor->unk170 = actor->unk20;
    field_copy_vector(reinterpret_cast<FieldVec4B*>(&actor->unk190), FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
}

/** @brief Step the actor's motion toward its target and apply it. */
void FieldClass1535B0::func_001DE3D0()
{
    start_motion_step(this);
    FieldVec4B step(0.0f, 0.0f, 0.0f, 0.0f);

    switch (state)
    {
    case 3:
        if (unk334_0)
        {
            state = previous_state;
            return;
        }

        step.set(unk20);
        unk334_0 = unk144->func_002DD5F0(&step, moves_vertically(this));

        if (unk334_0)
        {
            track_end_point(unk144, step);

            step.w = 1.0f;
            step -= reinterpret_cast<FieldVec4B&>(unk20);

            if (!moves_vertically(this))
            {
                step.y = 0.0f;
            }

            float limit = field_vector_length(unk180);
            float length = field_vector_length(reinterpret_cast<FieldVec4A&>(step));

            if (limit < length && length > 1.0f)
            {
                lib_normalize_vector3(&step.x);
                unk334_0 = 0;
            }
            else
            {
                field_copy_vector(&step, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
                unk144->func_002DDA70();
            }
        }

        float seconds = g_frame_seconds;
        step *= 138.8889f * seconds;
        step.w = 1.0f;
        reinterpret_cast<FieldVec4B&>(unk1c0).set(step);

        if (state_value & 2)
        {
            func_00227740(this, &step, 0.25f);
        }

        reinterpret_cast<FieldVec4B&>(unk190) = step - reinterpret_cast<FieldVec4B&>(unk180);
        break;
    }
}

/**
 * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has its
 *        entries and target.
 * @return True when all four are present.
 */
bool FieldClass1535B0::func_00204420()
{
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

    if (!current)
    {
        return false;
    }

    if (!current->unk7c)
    {
        return false;
    }

    if (!unk314)
    {
        return false;
    }

    if (!unk310)
    {
        return false;
    }

    return true;
}

/** @brief Update as a plain object until a scene node is set, then as an actor, posing the node unless that is off. */
void FieldClass1535B0::update()
{
    if (!unk310)
    {
        FieldClass150F90::update();
        return;
    }

    if (!func_00204420())
    {
        FieldClass151510::update();
        return;
    }

    FieldClass152430::update();

    if (unk334_1)
    {
        unk31c += g_frame_ticks;
    }

    if (!unk334_3)
    {
        func_0024DA50(this, unk310);
    }
}

/** @brief Destroy the object. */
FieldClass1535B0::~FieldClass1535B0()
{
}

/** @brief Mark the actor type, clear the bound object, its name and state, and zero both vectors. */
FieldClass1535B0::FieldClass1535B0()
{
    set_type_bits(0x100);
    unk204 |= 0x2;
    unk314 = 0;
    unk318 = 0;
    memset_guess(unk320, 0, sizeof(unk320));
    state = 0;
    previous_state = 0;
    unk334_0 = 0;
    unk31c = 0.0f;
    unk334_1 = 0;
    unk334_2 = 0;
    unk334_3 = 0;
    unk2f0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk300 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk310 = 0;
}

/** @brief Destroy the window base; its members are destroyed by out-of-line calls. */
inline LibMessageWindow::~LibMessageWindow()
{
}

/** @brief Destroy the list item. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldClass153640::~FieldClass153640()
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
void FieldClass153640::func_00412C40()
{
    if (g_field_context_ref->context->unkde_2 || receiver.requested)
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
void FieldClass153640::build_packet(const void* matrix, void* context)
{
    LibCallbackTransform::build_packet(matrix, context);
}

/** @brief Destroy the window, clear the context flag when asked to and set the loader's batch state to 3. */
void FieldClass153640::func_004619B0()
{
    destroy();

    if (clear_context_flag)
    {
        g_field_context_ref->context->unk38->unk4c8_0 = 0;
    }

    g_field_context_ref->context->unk08->unke0->unk13c4 = 3;
}

/** Partial state object with a flag halfword. */
struct FieldFlags24E830
{
    u8 unk00[0x14];
    u16 flags;
};

/** Partial field target with its owned container, child and effect handle. */
struct FieldOwner24E860
{
    u8 unk00[0x11C];
    FieldFlags24E830* unk11c;
    u8 unk120[0xC];
    LibContainer* unk12c;
    FieldListObject* child;
    u32 unk134;
    u8 unk138[0x10D4];
    s32 unk120c;
    u32 unk1210;
    u8 unk1214[4];
    s32 unk1218;
};

/**
 * @brief Release the target's container and effect handle and set its state to five.
 * @param owner Target receiver.
 */
extern "C" void func_0024E7C0(FieldOwner24E860* owner)
{
    owner->child = 0;
    owner->unk134 = 0;

    if (owner->unk12c != 0)
    {
        owner->unk12c->destroy();
        owner->unk12c = 0;
    }

    if (owner->unk120c >= 0)
    {
        lib_release_resource_slot(g_field_runtime, owner->unk120c);
    }

    owner->unk120c = -1;
    owner->unk1218 = 5;
}

/**
 * @brief Test the first flag of the target's state object.
 * @param owner Target receiver.
 * @return One when the state object exists and its first flag is set.
 */
extern "C" s32 func_0024E830(FieldOwner24E860* owner)
{
    FieldFlags24E830* state = owner->unk11c;

    if (state == 0)
    {
        return 0;
    }

    if (state->flags & 1)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Release the owner's child, then store a value.
 * @param owner Owner to update.
 * @param value Value to store at offset 0x1210.
 */
void func_0024E860(FieldOwner24E860* owner, u32 value)
{
    if (owner->child != 0)
    {
        owner->child->func_001DD7B0();
        owner->child = 0;
    }

    owner->unk1210 = value;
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
 * @param map Map window.
 */
extern "C" void func_0024E8B0(FieldClass153730* map)
{
    resident_packet_set_alpha_2(map->packet, D_4ED330[0]);
    FieldClass1505B0* list = static_cast<FieldClass1505B0*>(g_field_context_ref->context->unk3c);
    FieldClass1505B0* shape = list;
    s64 depth = map->depth + 2;

    for (;;)
    {
        shape = static_cast<FieldClass1505B0*>(shape->unk08);

        if (list == shape)
        {
            break;
        }

        u8 kind;

        if (shape->unk1c & 1)
        {
            continue;
        }

        if (shape->unk1c & 2)
        {
            FieldClass150570* box = static_cast<FieldClass150570*>(shape);

            if (!shape_shown(box->unk90) && !(box->unk90 & 0x20))
            {
                continue;
            }

            kind = box->unk91;
        }
        else
        {
            FieldClass150530* cylinder = static_cast<FieldClass150530*>(shape);

            if (!shape_shown(cylinder->unk50) && !(cylinder->unk50 & 0x20))
            {
                continue;
            }

            kind = cylinder->unk51;
        }

        FieldVec4A point;
        func_00433730(map->matrix, &shape->unk20, &point);
        s32 map_x = map->values->origin_x + (s32)(point.x / 19.53125f);
        s32 scrolled_x = map_x - map->scroll_x;
        s32 x = scrolled_x + map->view_x;
        s32 map_y = map->values->origin_y + (s32)(-point.z / 19.53125f);
        s32 scrolled_y = map_y - map->scroll_y;
        s32 y = scrolled_y + map->view_y;

        if (x < map->request_x || x >= map->request_x + map->request_width || y < map->request_y ||
            y >= map->request_y + map->request_height)
        {
            continue;
        }

        if (map->values->flags & 1)
        {
            s32 columns = map->values->width / 16;
            s32 base = D_303CB0[g_field_context_ref->context->unk08->unkb8].unk04;
            FieldNameSection* section =
                (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
            s32 cell = base + (map_x / 16 + columns * (map_y / 16));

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

        FieldMapMarkerPacket* marker = reinterpret_cast<FieldMapMarkerPacket*>(resident_packet_reserve(map->packet, 4));

        if (!marker)
        {
            return;
        }

        marker->tag = map->marker.tag;
        marker->registers = map->marker.registers;
        marker->prim = 0x243;
        marker->rgba = map_marker_colour(map->unk13d0, colour & 0xFF000000);
        marker->vertices[0] = (depth << 32) | (((x + map->screen_left) << 4) | ((u64)((y + 5 + map->screen_top) << 4) << 16));
        marker->vertices[1] = (depth << 32) | (((x - 5 + map->screen_left) << 4) | ((u64)((y - 5 + map->screen_top) << 4) << 16));
        marker->vertices[2] = (depth << 32) | (((x + 5 + map->screen_left) << 4) | ((u64)((y - 5 + map->screen_top) << 4) << 16));
        resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(marker + 1));
        marker = reinterpret_cast<FieldMapMarkerPacket*>(resident_packet_reserve(map->packet, 4));

        if (!marker)
        {
            return;
        }

        marker->tag = map->marker.tag;
        marker->registers = map->marker.registers;
        marker->prim = 0x243;
        marker->rgba = map_marker_colour(map->unk13d0, colour);
        marker->vertices[0] = (depth << 32) | (((x + map->screen_left) << 4) | ((u64)((y + 4 + map->screen_top) << 4) << 16));
        marker->vertices[1] = (depth << 32) | (((x - 4 + map->screen_left) << 4) | ((u64)((y - 4 + map->screen_top) << 4) << 16));
        marker->vertices[2] = (depth << 32) | (((x + 4 + map->screen_left) << 4) | ((u64)((y - 4 + map->screen_top) << 4) << 16));
        resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(marker + 1));
    }
}

/**
 * @brief Write a colour to the packet, with its alpha faded by the map's fade level.
 * @param cursor Packet cursor; moves past the RGBAQ doubleword.
 * @param map Map window.
 * @param colour Colour.
 */
static inline void put_colour(u64*& cursor, const FieldClass153730* map, u32 colour)
{
    s32 alpha = colour >> 24;
    alpha = alpha * map->unk13d0 / 128.0f;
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
static inline u8 has_actor_flag(const FieldClass152430* actor, u32 mask)
{
    return actor->unk204 & mask ? 1 : 0;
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
static inline const FieldVec4A* shape_box(const FieldClass1535B0* actor)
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
static inline u64 map_vertex(const FieldClass153730* map, s32 x, s32 y, s32 left, s32 top, s32 depth)
{
    return ((s64)depth << 32) | ((s64)(x + ((left + map->screen_left) << 4)) | ((s64)(y + ((top + map->screen_top) << 4)) << 16));
}

/**
 * @brief Draw a marker for every visible actor on the map: enemies fade with distance, exits and items pulse, and each
 *        marker gets a dark outline. On maps with hidden areas only explored cells are shown.
 * @param map Map window.
 */
extern "C" void func_0024EDD0(FieldClass153730* map)
{
    u32 pulse = (s32)map->unk13c % 64;

    if (pulse > 32)
    {
        pulse = 64 - pulse;
    }

    pulse = (pulse * 2 + 64) << 24;
    u32 fade = (s32)map->unk13c % 32;

    if (fade > 16)
    {
        fade = 32 - fade;
    }

    fade = (fade * 7 + 15) << 24;
    fade = (fade >> 7) + 0xFF + (fade >> 15);
    u64 blend = D_4ED330[0];
    resident_packet_set_alpha_2(map->packet, blend);
    FieldClass150060* list = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
    FieldClass150060* node = list;
    s32 depth = map->depth + 2;
    LibSystemSettings* settings =
        reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    for (;;)
    {
        node = node->unk08;

        if (at_list_end(list, node))
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(node);
        FieldVec4A point;
        const FieldVec4A* position = &actor->unk20;
        func_00433730(map->matrix, position, &point);

        if (actor->unk78 & 0x10)
        {
            continue;
        }

        float map_x = map->values->origin_x + point.x / 19.53125f;
        float map_y = map->values->origin_y + -point.z / 19.53125f;
        s32 view_x = map->view_x;
        s32 view_y = map->view_y;
        float scrolled_x = map_x - map->scroll_x;
        float scrolled_y = map_y - map->scroll_y;
        float x = scrolled_x + view_x;
        float y = scrolled_y + view_y;

        if (x < view_x || x >= view_x + map->view_width || y < view_y || y >= view_y + map->view_height)
        {
            continue;
        }

        if (map->values->flags & 1)
        {
            s32 columns = map->values->width / 16;
            s32 base = D_303CB0[g_field_context_ref->context->unk08->unkb8].unk04;
            FieldNameSection* section =
                (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

            const u8* flags = section->bit_flags;
            s32 cell = base + ((s32)map_x / 16 + columns * ((s32)map_y / 16));

            if (!test_area_bit(flags, cell))
            {
                continue;
            }
        }

        FieldNameSection* values = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        u32 colour;

        if (actor->unk78 & 0x20)
        {
            if (has_actor_flag(actor, 4))
            {
                continue;
            }

            float distance = field_length(field_delta(*reinterpret_cast<FieldVec4A*>(&map->unke0), point));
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
        else if (actor->unk78 & 8)
        {
            if (has_actor_flag(actor, 0x80000) || has_actor_flag(actor, 4))
            {
                continue;
            }

            colour = pulse | 0x80FFFF;
        }
        else if (actor->unk78 & 0x40000)
        {
            colour = pulse | 0x40FF40;
        }
        else if (actor->unk78 & 0x100)
        {
            if (!static_cast<FieldClass1535B0*>(actor)->unk334_2)
            {
                continue;
            }

            colour = pulse | 0xC0C0FF;
        }
        else if (actor->unk78 & 0x200)
        {
            if (values->variables[11] <= 0)
            {
                continue;
            }

            if (reinterpret_cast<FieldClass1539D0*>(actor)->func_00257060())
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

        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 4));

        if (!cursor)
        {
            break;
        }

        *cursor++ = map->unk11d8.tag;
        x *= 16.0f;
        y *= 16.0f;
        *cursor++ = map->unk11d8.registers;
        *cursor++ = 0x245;

        if (actor->unk78 & 0x200)
        {
            put_colour(cursor, map, colour & 0xFF000000);
            *cursor++ = map_vertex(map, x, y, -6, 0, depth);
            *cursor++ = map_vertex(map, x, y, 0, -6, depth);
            *cursor++ = map_vertex(map, x, y, 6, 0, depth);
            *cursor++ = map_vertex(map, x, y, 0, 6, depth);
            *cursor++ = map->unk11d8.tag;
            *cursor++ = map->unk11d8.registers;
            *cursor++ = 0x245;
            put_colour(cursor, map, colour);
            *cursor++ = map_vertex(map, x, y, -5, 0, depth);
            *cursor++ = map_vertex(map, x, y, 0, -5, depth);
            *cursor++ = map_vertex(map, x, y, 5, 0, depth);
            *cursor++ = map_vertex(map, x, y, 0, 5, depth);
        }
        else
        {
            s32 left = -2;
            s32 right = 1;
            s32 top = left;
            s32 bottom = right;

            if (actor->unk78 & 0x40000)
            {
                left = -3;
                right = 3;
                top = left;
                bottom = right;
            }

            if (actor->unk78 & 0x20)
            {
                if (lib_factor_counted(&settings->factor_counts, 0xEC))
                {
                    float reach = actor->unkA0;
                    float radius = 0.6f * reach / 19.53125f;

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

            if ((actor->unk78 & 0x100) && shape_box(static_cast<FieldClass1535B0*>(actor))->x != 0.0f)
            {
                const FieldVec4A* box = shape_box(static_cast<FieldClass1535B0*>(actor));
                x += 16.0f * (box->x / 19.53125f);
                y += 16.0f * (box->z / 19.53125f);
                right = (s32)(0.5f * (box->y / 19.53125f));
                bottom = (s32)(0.5f * (box->w / 19.53125f));
                left = -right;
                top = -bottom;
            }

            put_colour(cursor, map, colour & 0xFF000000);
            *cursor++ = map_vertex(map, x, y, left - 1, top - 1, depth);
            *cursor++ = map_vertex(map, x, y, right + 1, top - 1, depth);
            *cursor++ = map_vertex(map, x, y, right + 1, bottom + 1, depth);
            *cursor++ = map_vertex(map, x, y, left - 1, bottom + 1, depth);
            *cursor++ = map->unk11d8.tag;
            *cursor++ = map->unk11d8.registers;
            *cursor++ = 0x245;
            put_colour(cursor, map, colour);
            *cursor++ = map_vertex(map, x, y, left, top, depth);
            *cursor++ = map_vertex(map, x, y, right, top, depth);
            *cursor++ = map_vertex(map, x, y, right, bottom, depth);
            *cursor++ = map_vertex(map, x, y, left, bottom, depth);
        }

        resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
    }
}

extern "C" u64 D_4ED328[];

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
static inline void put_arrow(u64*& cursor, const FieldClass153730* map, s32 x, s32 y, s32 depth, u32 colour, const FieldVec4A& tip,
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
 * @param map Map window.
 * @param camera Camera the cone follows.
 */
extern "C" void func_0024FBB0(FieldClass153730* map, const LibCamera* camera)
{
    s32 view_x = map->view_x;
    s32 view_y = map->view_y;
    s32 map_x = map->values->origin_x + (s32)(map->unke0 / 19.53125f) - map->scroll_x;
    s32 map_y = map->values->origin_y + (s32)(-map->unke8 / 19.53125f) - map->scroll_y;
    s32 x = map_x + view_x;
    s32 y = map_y + view_y;
    s32 depth = map->depth + 8;
    resident_packet_set_alpha_2(map->packet, D_4ED328[0]);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 5));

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
    put_colour(cursor, map, 0x60FFC0C0);
    *cursor++ = ((s64)depth << 32) | (((x + map->screen_left) << 4) | ((u64)((y + map->screen_top) << 4) << 16));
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
    func_00433730(map->matrix, &direction, &direction);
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
    *cursor++ = ((s64)depth << 32) | (((edge_x + map->screen_left) << 4) | ((u64)((edge_y + map->screen_top) << 4) << 16));
    angle = heading - fov / 2.0f;
    edge_x = x + (s32)(length * lib_cosine_degree9(angle));
    edge_y = y + (s32)(length * -lib_sine_degree9(angle));
    *reinterpret_cast<u32*>(cursor) = 0;
    cursor++;
    *cursor++ = ((s64)depth << 32) | (((edge_x + map->screen_left) << 4) | ((u64)((edge_y + map->screen_top) << 4) << 16));
    cursor++;
    resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
    LibTransform* transform = static_cast<LibTransform*>(static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk80);

    if (!transform)
    {
        return;
    }

    LibMatrix44Value matrix = *transform->get_transform_matrix();
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    vu0_multiply_matrix(&matrix, &matrix, map->matrix);
    FieldVec4A right;
    FieldVec4A left;
    FieldVec4A tip;
    copy_point(&tip, &FieldVec4A(0.0f, 0.0f, -10.5f, 1.0f));
    func_00433730(&matrix, &tip, &tip);
    copy_point(&left, &FieldVec4A(-5.0f, 0.0f, 6.5f, 1.0f));
    func_004336E0(&left, &left);
    copy_point(&right, &FieldVec4A(5.0f, 0.0f, 6.5f, 1.0f));
    func_004336E0(&right, &right);
    resident_packet_set_alpha_2(map->packet, D_4ED330[0]);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 4));

    if (!cursor)
    {
        return;
    }

    *cursor++ = map->marker.tag;
    *cursor++ = map->marker.registers;
    *cursor++ = 0x243;
    u32 pulse = (s32)map->unk13c % 64;

    if (pulse > 32)
    {
        pulse = 64 - pulse;
    }

    u32 colour = (pulse * 2 + 64) << 24 | 0x202020;
    put_arrow(cursor, map, x + 4, y + 3, depth, colour, tip, left, right);
    resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
    resident_packet_set_alpha_2(map->packet, D_4ED328[0]);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 4));

    if (!cursor)
    {
        return;
    }

    *cursor++ = map->marker.tag;
    *cursor++ = map->marker.registers;
    *cursor++ = 0x243;
    colour = (pulse * 2 + 64) << 24 | 0xFFFFFF;
    put_arrow(cursor, map, x, y, depth, colour, tip, left, right);
    resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
}

/**
 * @brief Read an image header's width.
 * @param header Image header.
 * @return Width in pixels.
 */
static inline s16 header_width(const FieldValues24* header)
{
    return header->width;
}

/**
 * @brief Read an image header's height.
 * @param header Image header.
 * @return Height in pixels.
 */
static inline s16 header_height(const FieldValues24* header)
{
    return header->height;
}

/**
 * @brief Fit a requested view rectangle to the image: centre the image when it is smaller than the view, otherwise
 * scroll it to the image's origin plus its offset, clamped to the image.
 * @param image Image to update.
 * @param x Requested left edge.
 * @param y Requested top edge.
 * @param width Requested width.
 * @param height Requested height.
 */
extern "C" void func_00250600(FieldClass153730* image, s32 x, s32 y, s32 width, s32 height)
{
    s32 view_x = x;
    s32 view_y = y;
    s32 view_width = width;
    s32 view_height = height;
    s32 image_width = header_width(image->values);

    if (image_width < width)
    {
        view_x += (width - image_width) / 2;
        view_width = image->values->width;
    }

    s32 image_height = header_height(image->values);

    if (image_height < height)
    {
        view_y += (height - image_height) / 2;
        view_height = image->values->height;
    }

    s32 scroll_x;

    if (image_width < width)
    {
        scroll_x = 0;
    }
    else
    {
        scroll_x = image->values->origin_x + image->unke0 / 19.53125f - width / 2.0f;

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
        scroll_y = image->values->origin_y + -image->unke8 / 19.53125f - height / 2.0f;

        if (scroll_y < 0)
        {
            scroll_y = 0;
        }

        if (scroll_y + height >= image_height)
        {
            scroll_y = image_height - height;
        }
    }

    image->view_x = view_x;
    image->view_y = view_y;
    image->view_width = view_width;
    image->view_height = view_height;
    image->scroll_x = scroll_x;
    image->scroll_y = scroll_y;
    image->request_x = x;
    image->request_y = y;
    image->request_width = width;
    image->request_height = height;
}

/**
 * @brief Release the image's texture and finish the packet.
 * @param argument Unused.
 */
void FieldClass153730::func_001DDB30(void* argument)
{
    g_texture_cache->release_texture(values->first, values->second);
    lib_finish_packet(this);
}

/** @brief Mark the batch drawn and queue its packet chunks, with the completion callback on the last one. */
void FieldClass153730::render()
{
    FieldTransitionChunk* chunk = chunks;
    u32* extra = extra_packets;

    dma_pending = 1;

    if (unk13c5_0)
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

    func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, static_cast<FieldClass1DD400*>(this));
}

struct LibRingPacket;

/* Lib.bin call, not owned by this overlay. */
extern "C" LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

extern LibPacketRing* D_001B6644;

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for modes other than 0 and 1.
 */
static inline u32 map_colour(const FieldClass153730* map, s32 highlighted)
{
    u32 colour;

    switch (map->unk13db)
    {
    case 0:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->unk13d0 / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->unk13d0 / 128.0f) << 24 | 0x808030;
        }

        break;
    case 1:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->unk13d0 / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->unk13d0 / 128.0f) << 24 | 0x808030;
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
 * @brief Build a UV value that points at a texel's centre.
 * @param u Texel column.
 * @param v Texel row.
 * @return UV register value.
 */
static inline u64 texel_centre(s32 u, s32 v)
{
    return (s64)(s32)((u * 16 + 8) | ((v * 16 + 8) << 16));
}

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
 * @param map Map to draw.
 * @param matrix Camera passed on to the marker pass.
 */
extern "C" void func_00250920(FieldClass153730* map, const void* matrix)
{
    s32 columns;
    s32 base;
    const u8* flags;
    LibImageInfo* image;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
    u32 colour = map_colour(map, 0);
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(map->values) + 0x20);
    image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    u32 texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), *reinterpret_cast<u32*>(header->name), header->id, 0x3B,
                                                header->flags, 1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), *reinterpret_cast<u32*>(header->name), header->id, 0x3B,
                                                header->flags, 1, 0);
    }

    if (texture)
    {
        map->unk13d4 = texture;
    }
    else
    {
        g_texture_cache->stamp = 0;
        return;
    }

    if (header->unk02)
    {
        LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        u32 clut = g_texture_cache->func_004A6EA0(header, 0x3A, 0);

        if (clut)
        {
            u32 upload = reinterpret_cast<u32>(func_004DB410(D_001B6644, reinterpret_cast<const LibRingPacket*>(palette),
                                                             (palette->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32)));
            s32 blocks = (header->palette_size + 15) / 16;
            map->chain_cursor->control = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            map->chain_cursor++;
            map->chain_cursor->control = DMA_TAG(blocks, DMA_TAG_ID_REF, palette->colors);
            map->chain_cursor++;
            map->chain_cursor->control = DMA_TAG(0, DMA_TAG_ID_END, 0);
            map->chain_cursor++;
            map->extra_packets[map->extra_count] = reinterpret_cast<u32>(map->chain_cursor - 3) & 0x0FFFFFFF;
            map->extra_count++;
            map->unk13c5_0 = 1;
        }
    }

    u64 tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[0x3B]].tex0;
    u64 clut_tex0 = g_texture_cache->get_clut_tex0(0x3A, 0, 1) | 0x621300000ULL;
    tex0 |= g_texture_cache->get_clut_tex0(0x3A, 0, 2);
    resident_packet_set_tex0_2(map->packet, clut_tex0);
    resident_packet_set_tex0_2(map->packet, tex0);
    u8* chunk = reinterpret_cast<u8*>(header) + image->pixel_offset;
    FieldNameSection* section = (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (map->values->flags & 1)
    {
        columns = map->values->width / 16;
        flags = section->bit_flags;
        base = D_303CB0[g_field_context_ref->context->unk08->unkb8].unk04;
    }

    for (;;)
    {
        FieldMapChunk* place = reinterpret_cast<FieldMapChunk*>(chunk + 8);

        if (map->scroll_x > place->x + map->values->tile_width || place->x >= map->scroll_x + map->view_width ||
            map->scroll_y > place->y + map->values->tile_height || map->scroll_y + map->view_height <= place->y)
        {
            if (!place->next)
            {
                break;
            }

            chunk += place->next;
            continue;
        }

        if ((((reinterpret_cast<u32>(map->chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(map->unk190)) >> 4) < 0xFE)
        {
            LibImagePalette* pixels = reinterpret_cast<LibImagePalette*>(chunk);
            u32 upload = reinterpret_cast<u32>(func_004DB410(D_001B6644, reinterpret_cast<const LibRingPacket*>(pixels),
                                                             (pixels->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)map->unk13d4 >> 6) << 32)));
            s32 blocks = (s32)(image->data_size + 15) / 16;
            (map->chain_cursor++)->control = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            (map->chain_cursor++)->control = DMA_TAG(blocks, DMA_TAG_ID_REF, pixels->colors);
            (map->chain_cursor++)->control = DMA_TAG(0, DMA_TAG_ID_END, 0);
            map->extra_packets[map->extra_count] = reinterpret_cast<u32>(map->chain_cursor - 3) & 0x0FFFFFFF;
            map->extra_count++;
        }

        resident_packet_add_register(map->packet, GS_REGISTER_TEXFLUSH, 0);

        if (!(map->values->flags & 1))
        {
            s32 x = place->x - map->scroll_x;

            if (x < 0)
            {
                u = map->scroll_x - place->x;
                x = map->view_x;
            }
            else
            {
                u = 0;
                x += map->view_x;
            }

            s32 y = place->y - map->scroll_y;

            if (y < 0)
            {
                v = map->scroll_y - place->y;
                y = map->view_y;
            }
            else
            {
                v = 0;
                y += map->view_y;
            }

            const FieldValues24* values = map->values;
            s32 end = map->view_x + map->view_width;

            if (end < values->tile_width + (x - u))
            {
                width = end - x;
            }
            else
            {
                width = values->tile_width - u;
            }

            if (map->view_y + map->view_height < map->values->tile_height + (y - v))
            {
                height = map->view_y + map->view_height - y;
            }
            else
            {
                height = map->values->tile_height - v;
            }

            resident_packet_set_alpha_2(map->packet, D_4ED330[0]);
            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 4));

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
            *cursor++ = map_point(map->depth, x + map->screen_left, y + map->screen_top);
            *cursor++ = texel_centre(u + width, v + height);
            *cursor++ = map_point(map->depth, x + width + map->screen_left, y + height + map->screen_top);
            resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
        }
        else
        {
            resident_packet_set_alpha_2(map->packet, D_4ED330[0]);
            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 3));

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
            resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
            cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 0));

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

            for (s32 y = place->y; y < place->y + map->values->tile_height; y += 16)
            {
                s32 row = y / 16;

                if (y >= map->scroll_y + map->view_height)
                {
                    break;
                }

                if (map->scroll_y <= y + 16)
                {
                    s32 run;

                    for (s32 x = place->x; x < place->x + map->values->tile_width; x += run * 16)
                    {
                        run = 1;

                        if (x >= map->scroll_x + map->view_width)
                        {
                            break;
                        }

                        if (map->scroll_x <= x + 16)
                        {
                            s32 cell;
                            s32 tile;
                            s32 column = x / 16;
                            cell = base + (column + columns * row);

                            if ((1 << (cell % 8)) & flags[cell / 8])
                            {
                                s32 u = x - place->x;
                                run = 0;

                                for (tile = u / 16; column < columns && tile < map->values->tile_width / 16; tile++)
                                {
                                    if (!((1 << (cell % 8)) & flags[cell / 8]))
                                    {
                                        break;
                                    }

                                    run++;
                                    column++;
                                    cell++;
                                }

                                s32 width = run * 16;
                                s32 scrolled_x = x - map->scroll_x;
                                s32 draw_x = scrolled_x + map->view_x;
                                s32 scrolled_y = y - map->scroll_y;
                                s32 draw_y = scrolled_y + map->view_y;
                                s32 v = y - place->y;
                                *cursor++ = texel_centre(x - place->x, v);
                                *cursor++ =
                                    ((s64)map->depth << 32) | ((s64)((draw_x + map->screen_left) << 4) | ((s64)((draw_y + map->screen_top) << 4) << 16));
                                *cursor++ = (s64)(s32)((((v + 16) * 16 + 8) << 16) | ((u + width) * 16 + 8));
                                *cursor++ = map_point(map->depth, draw_x + width + map->screen_left, draw_y + 16 + map->screen_top);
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
                resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
            }
        }

        u32 end = reinterpret_cast<u32>(resident_packet_reserve(map->packet, 0));
        map->chunks[map->chunk_count].size = (end - map->chunks[map->chunk_count].address) >> 4;
        map->chunk_count++;
        map->chunks[map->chunk_count].address = end;

        if (!place->next)
        {
            break;
        }

        chunk += place->next;
    }

    resident_packet_add_rectangle(map->packet, map->request_x, map->request_y, map->request_x + map->request_width, map->request_y + map->request_height,
                                  map->depth - 8, colour & 0xFF000000);
    func_0024E8B0(map);
    func_0024EDD0(map);

    if (!map->unk13c5_2)
    {
        func_0024FBB0(map, static_cast<const LibCamera*>(matrix));
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(map->packet, 9));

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
    resident_packet_align_cursor(map->packet, reinterpret_cast<u8*>(cursor));
    map->chunks[map->chunk_count].size = (reinterpret_cast<u32>(cursor) - static_cast<u32>(map->chunks[map->chunk_count].address)) >> 4;
}

/**
 * @brief Build the image's fade colour from its alpha.
 * @param image Image with the alpha and the fade mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour with the scaled alpha in the top byte; undefined for modes other than 0 and 1.
 */
extern "C" u32 func_002516D0(FieldClass153730* image, s32 highlighted)
{
    u32 color;

    switch (image->unk13db)
    {
    case 0:
        if (highlighted)
        {
            color = (s32)(64.0f * image->unk13d0 / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            color = (s32)(64.0f * image->unk13d0 / 128.0f) << 24 | 0x808030;
        }

        break;
    case 1:
        if (highlighted)
        {
            color = (s32)(40.0f * image->unk13d0 / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            color = (s32)(40.0f * image->unk13d0 / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return color;
}

/**
 * @brief Add the image's draw chunks to its packet.
 * @param image Image being drawn.
 * @param matrix Matrix from build_packet.
 */
extern "C" void func_00250920(FieldClass153730* image, const void* matrix);

/**
 * @brief Fade the image in or out, fit the view for its layout, then start the packet with the scissor rectangle and
 * let the hook and func_00250920 add the rest.
 * @param matrix Passed on to func_00250920.
 * @param context Unused.
 */
void FieldClass153730::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;

    if (!unk118 || !packet || g_field_context_ref->context->unkdd.unk4 || g_field_context_ref->context->unkde_1 ||
        g_field_context_ref->context->unkdd.unk6)
    {
        return;
    }

    bool ready = false;
    u8 mode;

    if (unk13d9 == 2)
    {
        if (unk13da != 2 && !(unk13d0 <= 0.0f))
        {
            unk13d0 -= 8.0f * field_frame_ticks();

            if (unk13d0 <= 0.0f)
            {
                unk13d0 = 0.0f;
            }

            mode = unk13da;
            ready = true;
        }
    }
    else
    {
        unk13d0 += 8.0f * field_frame_ticks();

        if (!(unk13d0 < 0.0f))
        {
            if (!(unk13d0 < 128.0f))
            {
                unk13d0 = 128.0f;
            }

            mode = unk13d9;
            ready = true;
        }
    }

    if (!ready)
    {
        return;
    }

    switch (mode)
    {
    case 0:
        func_00250600(this, screen_right - screen_left - 0xD4, screen_bottom - screen_top - 0xB4, 0xB4, 0x9C);
        break;
    case 1:
        func_00250600(this, (screen_right - screen_left - 0x1C0) / 2, (screen_bottom - screen_top - 0x180) / 2, 0x1C0,
                      0x180);
        break;
    }

    unk13db = mode;
    chain_cursor = reinterpret_cast<DmaSourceTag*>(reinterpret_cast<u32>(unk190) | UNCACHED_SEGMENT);
    chunk_count = 0;
    extra_count = 0;
    unk13c5_0 = 0;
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

    func_00250920(this, matrix);
    unk63 = 1;
}

/** Partial resource metadata of a scene entry. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

extern "C" const s16 D_3025D0[];
extern "C" const char D_31AA78[];

extern "C" void func_4CEE30(float* vector, const void* target, float z_angle);

extern "C" void func_472720(LibEntryManager* manager, s32 enable);

extern "C" s32 func_461FA0(LibMessageWindow* window, u32 source, s32 key, u32 mode, float x, float y, float width, float height, u32 flag);

/**
 * @brief Read which of some buttons were just pressed.
 * @param mask Buttons to read.
 * @return The pressed buttons in the mask.
 */
static inline u32 pressed_buttons(u32 mask)
{
    return reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & mask;
}

/**
 * @brief Build the rotation matrix of a quaternion.
 * @param matrix Receives the matrix.
 * @param quaternion 16-byte aligned quaternion.
 */
static inline void quaternion_matrix(LibMatrix44Value* matrix, const void* quaternion)
{
    vu0_start_microprogram_720_vf5(quaternion);
    matrix_row_vector(*matrix, 3).x = 0.0f;
    matrix_row_vector(*matrix, 3).y = 0.0f;
    matrix_row_vector(*matrix, 3).z = 0.0f;
    matrix_row_vector(*matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(matrix);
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
    switch (g_field_context_ref->context->unkdc)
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
static inline void load_text_slot(FieldClass1516A0* script)
{
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    if (static_cast<u32*>(script->script_data)[1])
    {
        u8* data = static_cast<u8*>(script->script_data);
        script->unk550 = lib_load_resource_slot(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

/**
 * @brief Return a script's text resource slot, loading it first when it isn't loaded yet.
 * @param script Script that owns the slot.
 * @return Resource slot.
 */
static inline u32 script_text_source(FieldClass1516A0* script)
{
    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Return the field script's text resource slot.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    return script_text_source(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
}

/**
 * @brief Get a camera motion's position.
 * @param motion Camera motion.
 * @return Its position.
 */
static inline const FieldVec4B& motion_position(const FieldClass151460& motion)
{
    return reinterpret_cast<const FieldVec4B&>(motion.unk10);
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
 * @brief Find the resident save section.
 * @return The section.
 */
static inline FieldNameSection* field_name_section()
{
    return (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/**
 * @brief Test whether the script already takes the pad input.
 * @param state Field script state.
 * @return Whether bit 0 at offset 0x4C8 is set.
 */
static inline bool takes_input(const ResidentContextObject38* state)
{
    return state->unk4c8_0;
}

/**
 * @brief Set or clear one of the script flags in the save section.
 * @param flags Save section values.
 * @param index Flag index.
 * @param value New state.
 */
static inline void set_script_flag(FieldRuntimeValues* flags, s32 index, bool value)
{
    flags->unk04[index / 8] = (flags->unk04[index / 8] & ~(1 << (index % 8))) | (value << (index % 8));
}

/** @brief Update the map: its display mode, visited cells, direction arrow scene, texts and completion message. */
void FieldClass153730::update()
{
    float scale_x;
    float scale_y;
    FieldVec4B angles;
    FieldVec4B quaternion;

    if ((g_field_context_ref->context->unk38->unk4c8_0 && !unk13c5_1) || !unk118 || !packet || g_field_context_ref->context->unkdd.unk4 ||
        func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)) || func_00291110(g_field_context_ref) ||
        g_field_context_ref->context->unkde_1 || g_field_context_ref->context->unkdd.unk6)
    {
        if (unk13d9 != 2)
        {
            unk13da = unk13d9;
        }

        unk13d9 = 2;
    }
    else
    {
        FieldNameSection* section = field_name_section();

        if (pressed_buttons(reinterpret_cast<u16*>(g_field_context_ref->unk04)[7]))
        {
            unk13da = unk13d9;
            u8 mode = section->unkC7E6 + 1;

            if (mode >= 3)
            {
                mode = 0;
            }

            section->unkC7E6 = mode;
        }

        unk13d9 = section->unkC7E6;
    }

    if (resource_slot < 0 && state <= 0)
    {
        void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 0, 0);

        if (data)
        {
            resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 0x7F) & ~0x7F));
        }
    }

    unk13c += field_frame_ticks();
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    func_4CEE30(&angles.x, &static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk20, 0.0f);
    lib_quaternion_from_euler(&quaternion, &angles.x);
    quaternion_matrix(reinterpret_cast<LibMatrix44Value*>(matrix), &quaternion);
    invert_matrix(reinterpret_cast<LibMatrix44Value*>(matrix));

    if (!unk13c5_2 && static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18)->unk80)
    {
        map_transform_position(static_cast<LibTransform*>(static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18)->unk80),
                               reinterpret_cast<FieldVec4A*>(&angles));
        func_00433730(matrix, &angles, &unke0);
    }
    else
    {
        angles.set(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk10);
        func_00433730(matrix, &angles, &unke0);
    }

    s32 area_index = g_field_context_ref->context->unk08->unkb8;
    FieldResourceDescriptor* resource = &D_303CB0[area_index];

    if ((values->flags & 1) && !g_field_context_ref->context->unk38->unk4c8_0 && !g_field_context_ref->context->unkdd.unk6 &&
        !g_field_context_ref->context->unkdd.unk5 && !g_field_context_ref->context->unkde_1 && static_cast<s32>(resource->unk04) >= 0)
    {
        s32 columns = values->width / 16;
        s32 first = D_303CB0[g_field_context_ref->context->unk08->unkb8].unk04;
        s32 end = first + D_303CB0[g_field_context_ref->context->unk08->unkb8].unk08;
        FieldNameSection* section = field_name_section();

        if (unk13c > 10.0f)
        {
            s32 left = values->origin_x + (s32)(unke0 / 19.53125f);
            s32 top = values->origin_y + (s32)(-unke8 / 19.53125f);
            s32 cells = 3;
            left -= 16;
            top -= 16;

            for (s32 i = 0; i < cells; i++)
            {
                s32 y = top + i * 16;

                for (s32 j = 0; j < cells; j++)
                {
                    s32 x = left + j * 16;

                    if (x >= 0 && x < values->width && y >= 0 && y < values->height)
                    {
                        s32 column = x / 16;

                        if (column < columns)
                        {
                            s32 index = first + (column + columns * (y / 16));

                            if (index < end && static_cast<s8>(resource->unk13) >= -1)
                            {
                                if (!test_map_flag(section, index))
                                {
                                    set_flag_count++;
                                }

                                (void)set_map_flag(section, index);
                            }
                        }
                    }
                }
            }
        }
    }

    if (unk13c4 > 0)
    {
        switch (unk13c4)
        {
        case 1:
            if (g_field_context_ref->context->unk38->unk4c8_0 || g_field_context_ref->context->unkdd.unk6 || g_field_context_ref->context->unkdd.unk4 ||
                resource_slot < 0)
            {
                unk13c4 = 0;
            }
            else
            {
                FieldRuntimeValues* flags = reinterpret_cast<FieldRuntimeValues*>(field_name_section());
                set_script_flag(flags, unk128->unk0, true);
                func_00217320(reinterpret_cast<FieldScriptObject151D40*>(g_field_context_ref->context->unk38), D_3025D0[unk128->unk4], 1);
                FieldClass153640* window = new (0) FieldClass153640;
                s32 slot = resource_slot;
                window->text.pad_index = 0;

                if (!takes_input(g_field_context_ref->context->unk38))
                {
                    g_field_context_ref->context->unk38->unk4c8_0 = 1;
                    window->clear_context_flag = 1;
                }

                float width = message_width();
                func_461FA0(window, slot, 0x24, 0xC0001, 0.5f * (640.0f - width), 96.0f, width, 109.0f, 0);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
                unk13c4 = 2;
                FieldClass1538D0* reward = new (0) FieldClass1538D0;
                FieldClass1DD400* receiver = &window->receiver;
                reward->init(receiver, field_script_text_source(), 1000000, 1, 0x7F, 0);
                static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(reward), -1);
            }

            break;

        case 3:
            unk13c4 = 0;
            break;
        }
    }

    if (!scene)
    {
        void* model_data = func_00201EA0(g_field_context_ref->context->unk2c, 'CHAR', 0xF901, 0);
        void* animation_data = func_00201EA0(g_field_context_ref->context->unk2c, 'ANIM', 0xF901, 0);

        if (model_data && animation_data)
        {
            scene = new (0) LibScene;
            lib_scene_use_data(scene, (u8*)(((u32)model_data + 0x7F) & ~0x7F));

            if (lib_scene_build_objects(scene, g_display, g_update_list, lights, reinterpret_cast<LibDisplayManager*>(draw_list),
                                        static_cast<LibRenderer*>(g_renderer), 1))
            {
                func_472720(scene, 1);
                scene_node = static_cast<LibTransform*>(lib_find_transform_entry(scene, D_31AA78));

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
    else if (unk13d9 == 2)
    {
        if (unk13c5_4)
        {
            func_00472A00(scene, true);
            unk13c5_4 = false;
        }
    }
    else
    {
        if (!unk13c5_4)
        {
            func_00472A00(scene, false);
            unk13c5_4 = 1;
        }

        if (unk13d9 == 0)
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
        const FieldClass151460& from = static_cast<FieldClass152410*>(from_ref->context->unk14)->unk30;
        const FieldClass151460& to = static_cast<FieldClass152410*>(to_ref->context->unk14)->unk250;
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
        const FieldClass152410* viewer = static_cast<FieldClass152410*>(viewer_ref->context->unk14);
        FieldVec4B turn;
        turn.x = 0.0f;
        turn.y = 0.0f;
        turn.z = 0.0f;
        turn.w = 1.0f;
        func_4CEE30(&turn.x, &viewer->unk20, 0.0f);
        FieldVec4B rotation;
        lib_quaternion_from_euler(&rotation, &turn.x);
        LibMatrix44Value view;
        quaternion_matrix(&view, &rotation);
        invert_matrix(&view);
        func_00433730(&view, &direction, &direction);
        camera->set_translation_vector(reinterpret_cast<const LibVector4*>(&direction));

        if (animation)
        {
            unk1238 += field_frame_ticks();

            if (unk1238 > animation->unk64)
            {
                unk1238 = 0.0f;
            }

            lib_animation_apply_frame(animation, unk1238, 0);
        }
    }

    if (g_field_context_ref->context->unkdd.unk6 || g_field_context_ref->context->unkdd.unk4 || g_field_context_ref->context->unkdd.unk5 ||
        g_field_context_ref->context->unkdd.unk0 || func_00291080(g_field_context_ref) || g_field_context_ref->context->unkde_1)
    {
        child = 0;
        unk134 = 0;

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
        state = 5;
        return;
    }

    if (state > 0)
    {
        state--;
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

    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    if (static_cast<s32>(unk1210) >= 0 && static_cast<s32>(script_text_source(script)) > 0 && !child)
    {
        child = new (0) LibTextWidget;
        lib_container_attach_widget(container, child);

        if (!child->init_resource_rectangle(160.0f, 440.0f, 320.0f, 48.0f, script_text_source(script), unk1210, 1))
        {
            return;
        }

        child->set_horizontal_align(2);
        child->set_scale(0.85f, 0.85f);
    }

    set_container_fade(container, unk13d0 <= 0.0f ? 0.0f : unk13d0);
    g_display->get_area_scale(&scale_x, &scale_y);
    float right = (float)(request_x + request_width) / scale_x;
    float bottom = 2.0f * ((float)(request_y + request_height) / scale_y);

    if (child)
    {
        child->set_position(right - 432.0f, 16.0f + bottom);
    }

    FieldResourceDescriptor* area = &D_303CB0[g_field_context_ref->context->unk08->unkb8];

    if ((values->flags & 1) && static_cast<s8>(area->unk13) > 0 && unk128 && resource_slot >= 0)
    {
        if (unk13c5_3 && !script->unk4c8_0)
        {
            float percent = (float)(set_flag_count * 100) / (float)unk128->unk2;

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

            if (!unk134)
            {
                unk134 = new (0) LibTextWidget;
                lib_container_attach_widget(container, unk134);

                if (!unk134->init_resource_rectangle(right - 128.0f, 16.0f + bottom, 128.0f, 48.0f, resource_slot, key, 1))
                {
                    return;
                }

                unk134->set_scale(0.85f, 0.85f);
                unk134->set_horizontal_align(2);
                unk1214 = key;
            }
            else
            {
                unk134->set_position(right - 128.0f, 16.0f + bottom);
            }

            if (!unk134->unk3d)
            {
                unk134->unk3d = 1;
            }

            if (unk140 > 0.0f)
            {
                unk140 -= field_frame_ticks();
            }
            else if (percent >= 100.0f && !g_field_context_ref->context->unkdd.unk6 &&
                     !func_00217600(reinterpret_cast<ResidentContextObject38*>(script), unk128->unk0))
            {
                unk13c4 = 1;
            }

            if (unk1214 != key && !unk13c4)
            {
                lib_text_set_resource(unk134, resource_slot, key, 0);
                unk1214 = key;
            }
        }
        else
        {
            if (unk134 && unk134->unk3d)
            {
                unk134->unk3d = 0;
            }

            if (script->unk4c8_0)
            {
                unk140 = 30.0f;
            }
        }
    }
}

/** @brief Start with the request flag clear. */
FieldClass153720::FieldClass153720()
{
    requested = 0;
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
void FieldClass153730::func_00253580(s32 quadwords)
{
    unk138 = quadwords;
    packet = new (0) FieldClass1525F0(quadwords);
}

/**
 * @brief Set up the image buffer, then count the current area's scene flags and find its D_302610 record.
 *
 * Areas below -1, or resources without a flag range, clear state bit 3. Otherwise every distinct flag range of the
 * area's resources is counted into flag_count and set_flag_count.
 * @param buffer Image buffer; values points at its first 128-byte boundary.
 * @param unused Unused.
 */
void FieldClass153730::func_00253600(void* buffer, u32 unused)
{
    unk118 = static_cast<u8*>(buffer);
    values = reinterpret_cast<FieldValues24*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
    unk13d0 = -64.0f;
    set_flag_count = 0;

    FieldResourceDescriptor* resource = &D_303CB0[g_field_context_ref->context->unk08->unkb8];

    if (static_cast<s8>(resource->unk13) >= -1 && static_cast<s32>(resource->unk04) >= 0)
    {
        unk13c5_3 = 1;

        FieldResourceDescriptor* found[32];
        s32 count = 0;
        u8 area = resource->unk13;

        for (s32 j = 0; D_303CB0[j].byte_count; j++)
        {
            if (area == static_cast<s8>(D_303CB0[j].unk13))
            {
                bool listed = false;

                for (s32 i = 0; i < count; i++)
                {
                    if (found[i]->unk04 == D_303CB0[j].unk04)
                    {
                        listed = true;
                        break;
                    }
                }

                if (!listed)
                {
                    found[count++] = &D_303CB0[j];
                }
            }
        }

        flag_count = 0;
        set_flag_count = 0;
        FieldNameSection* section =
            (FieldNameSection*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        u8* flags = section->bit_flags;

        for (s32 i = 0; i < count; i++)
        {
            flag_count = found[i]->unk08 + flag_count;

            s32 bit = found[i]->unk04;
            s32 end = bit + found[i]->unk08;

            for (; bit < end; bit++)
            {
                if ((1 << (bit % 8)) & flags[bit / 8])
                {
                    set_flag_count++;
                }
            }
        }

        for (s32 i = 0; D_302610[i].unk0 != -1; i++)
        {
            if (D_302610[i].unk4 == static_cast<s8>(resource->unk13))
            {
                unk128 = &D_302610[i];
                return;
            }
        }
    }
    else
    {
        unk13c5_3 = 0;
    }
}

/** @brief Release the scene objects, the container and the resource slot, then queue the batch for release. */
void FieldClass153730::destroy()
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

    child = 0;
    unk134 = 0;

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
    state = 5;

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
FieldClass153730::~FieldClass153730()
{
    delete[] unk118;
    unk118 = 0;
    delete packet;
    packet = 0;
}

#pragma pop

#include "overlays/lib/display_manager_inlines.h"

extern "C" s32 D_001B6694;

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
FieldClass153730::FieldClass153730()
{
    unk118 = 0;
    values = 0;
    packet = 0;
    hook = 0;
    unk128 = 0;
    container = 0;
    child = 0;
    unk134 = 0;
    scene = 0;
    animation = 0;
    scene_node = 0;
    unk13c = 0;
    unk13d8 = 0;
    unk13d9 = 2;
    unk13da = unk13d9;
    depth = 0xFED260;
    unk13d0 = 0.0f;
    unk13d4 = 0;
    unk140 = 30.0f;
    unk1238 = 0;
    unk13c5_1 = 0;
    unk13c5_2 = 0;
    unk13c5_3 = 0;
    unk13c5_4 = 1;
    unk13c4 = 0;
    resource_slot = -1;
    unk1210 = -1;
    unk1214 = -1;
    state = 0;
    LibVector4 position;
    set_vector(&position, 0.0f, 0.0f, 0.0f, (float)depth);
    set_translation_vector(&position);
    unk11d8.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    unk11d8.fields.register0 = GIF_REGISTER_PRIM;
    unk11d8.fields.register1 = GIF_REGISTER_RGBAQ;
    unk11d8.fields.register2 = GIF_REGISTER_XYZ2;
    unk11d8.fields.register3 = GIF_REGISTER_XYZ2;
    unk11d8.fields.register4 = GIF_REGISTER_XYZ2;
    unk11d8.fields.register5 = GIF_REGISTER_XYZ2;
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
 * @brief Flag the request.
 * @param argument Unused.
 */
void FieldClass153720::func_001DDB30(void* argument)
{
    requested = 1;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass153730::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldClass153730::set_default_draw_bucket()
{
    draw_bucket = 9;
}

