#include "include_asm.h"
#include "overlays/1067-00/text_0024DE80.h"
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

    u8 unk1070[4];
    u8 cut_requested : 1;
    u8 unk1074_1 : 7;
    u8 unk1075[7];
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
    if (g_field_context_ref->context->unkde_2 || cut_requested)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024EDD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_0024FBB0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", func_00250920);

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
    unk11d0 = reinterpret_cast<u32>(unk190) | 0x20000000;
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0024DE80", update__16FieldClass153730Fv);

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

