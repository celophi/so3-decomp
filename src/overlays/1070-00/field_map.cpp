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


void func_43ACC0(void* object);

void func_4DB530(void* context, u32 first, u32 second);

void func_4EABF0(void* object);

extern void* g_vector_track_pool;

/** Minimal observed prefix containing the byte at offset 0x60. */
struct FieldByte60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix whose flag byte is at offset 0x04. */
typedef struct FieldSetFlag04
{
    u8 unk00[4];
    u8 unk04_0 : 1;
    u8 unk04_1_7 : 7;
} FieldSetFlag04;

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025C3E0);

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

void func_0025C580(void* object)
{
    func_43ACC0((u8*)object + 0x20);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025C650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025C700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025CE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025DDD0);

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

/** Lookup values read from the receiver's referenced state. */
struct FieldLookupState11C
{
    u8 unk00[0x11C];
    struct
    {
        u8 unk00[0x24];
        u32 first;
        u32 second;
    }* values;
};

/**
 * @brief Register the receiver's lookup state and refresh the receiver.
 * @param object Receiver containing the lookup state at offset 0x11C.
 */
void func_0025E9A0(FieldLookupState11C* object)
{
    func_4DB530(g_vector_track_pool, object->values->first, object->values->second);
    func_4EABF0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025E9E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025EB20);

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

/**
 * @brief Build the image's fade colour from its alpha.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour with the scaled alpha in the top byte; undefined for modes other than 0 and 1.
 */
u32 FieldMapWindow::update_fade_colour(s32 highlighted)
{
    return map_colour(this, highlighted);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_0025FDC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_00260140);

/** @brief Start not notified. */
FieldNotifiedFlag::FieldNotifiedFlag()
{
    notified = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_00260CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_00260D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_002610C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_002611C0);

void func_00261470(void* object)
{
    FieldSetFlag04* state = (FieldSetFlag04*)object;

    state->unk04_0 = 1;
}

s32 func_00261490(void* object)
{
    return 3;
}

void func_002614A0(void* object)
{
    FieldByte60* state = (FieldByte60*)object;

    state->unk60 = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_002614B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_002614C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_map", func_002614D0);
