#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"

static const float UNDERLINE_HEIGHT = 2.2f;

static const float GLYPH_HEIGHT = 24.0f;

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
static inline void follow_target(FieldTextUnderline* marker)
{
    LibTextWidget* text = static_cast<LibTextWidget*>(marker->target);

    if (text != 0)
    {
        marker->set_rect(text->rect.x, text->draw_scale_y + (text->rect.y + GLYPH_HEIGHT * text->draw_scale_y), text->extent.width, UNDERLINE_HEIGHT);
    }
}

extern FieldMenuRuntime* g_menu_runtime;

extern u8 D_51E050[];

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_43AC90(void* object);

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteClear60
{
    u8 unk00[0x60];
    u8 unk60;
};

/** Minimal observed prefix containing the byte fields accessed here. */
struct FieldByteCopyA8
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x47];
    u8 unka8;
};

/** Observed signed input halfwords and the stored result bits. */
struct FieldHalfwordUpdate114
{
    u8 unk00[0xF0];
    u8 unkf0;
    u8 unkf1[0x1F];
    s16 unk110;
    s16 unk112;
    u16 unk114;
};

void func_001EB5E0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", set_selection__20FieldSelectionWidgetFUs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EB690);

u16 func_001EB720(const FieldHalfwordState94* object)
{
    return object->unk94;
}

static const float CURSOR_GLIDE_SECONDS = 0.05f;

/**
 * @brief Move the selector in the requested direction.
 * @param direction Zero or three moves backward; one or two moves forward.
 * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
 */
u8 FieldSelectionWidget::move_selection(u16 direction)
{
    s32 current;
    float px;
    float py;

    if (!arrived)
    {
        return 1;
    }

    switch (direction)
    {
    case SELECTION_UP:
    case SELECTION_LEFT:
        if (selected > 0)
        {
            selected--;
        }
        else if (wrap)
        {
            selected = last_index;
        }
        else
        {
            return 2;
        }

        break;
    case SELECTION_DOWN:
    case SELECTION_RIGHT:
        if (selected < last_index)
        {
            selected++;
        }
        else if (wrap)
        {
            selected = 0;
        }
        else
        {
            return 3;
        }

        break;
    default:
        return 1;
    }

    current = selected;
    px = x_origin + x_step * (float)(current % columns);
    py = y_origin + (float)(u32)current * y_step;
    set_move_target(px, py, CURSOR_GLIDE_SECONDS);
    field_play_menu_sound(g_menu_runtime->manager, MENU_SOUND_CURSOR);
    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", setup_selection_grid__20FieldSelectionWidgetFUcUcUcUsUcffff);

/** @brief Destroy the selector. */
FieldSelectionWidget::~FieldSelectionWidget()
{
}

/** @brief Start the selector with every counter and field cleared. */
FieldSelectionWidget::FieldSelectionWidget()
{
    columns = 0;
    rows = 0;
    x_step = 0;
    y_step = 0;
    x_origin = 0;
    y_origin = 0;
    selected = 0;
    wrap = 0;
    snap = 0;
    last_index = 0;
}

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
void update_text_underline(FieldTextUnderline* marker)
{
    follow_target(marker);
}

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param target Text to follow, or null.
 */
void FieldTextUnderline::set_underline_target(LibTextWidget* target)
{
    this->target = target;

    if (this->target != 0)
    {
        follow_target(this);
    }
}

/**
 * @brief Attach the marker to a target text and place it there.
 * @param target Text to follow, or null to place the marker at the origin with no size.
 * @param color Packed marker color.
 */
void FieldTextUnderline::init_text_underline(LibTextWidget* target, u32 color)
{
    this->target = target;

    if (this->target != 0)
    {
        lib_marker_init_rectangle(this, target->extent.unk00, target->extent.unk04, target->extent.width, UNDERLINE_HEIGHT);
    }
    else
    {
        lib_marker_init_rectangle(this, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    set_bright_color(color);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", __dt__24FieldImageResourceWidgetFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", __ct__18FieldTextUnderlineFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EBE20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EBE90);

/**
 * @brief Place the underline at a position with a width, when it has a grid.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Underline width; zero leaves it alone.
 * @return One when placed, otherwise zero.
 */
s32 FieldGridUnderline::place_underline(float x, float y, float width)
{
    if (grid == 0)
    {
        return 0;
    }

    if (width == 0.0f)
    {
        return 0;
    }

    entry_width = width;
    set_rect(x, y, width, UNDERLINE_HEIGHT);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC1B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", __ct__18FieldGridUnderlineFv);

/**
 * @brief Set the stepped value and its limit, then move the grid to an entry.
 * @param value Starting value; a positive value also selects that entry.
 * @param limit One past the largest value.
 * @param x Horizontal offset from the cursor.
 * @param y Vertical offset from the cursor.
 * @return Always one.
 */
s32 FieldSteppedGridSelector::configure_stepper(s16 value, s8 limit, float x, float y)
{
    s32 width;
    s32 count;
    float second;
    float first;
    this->value = value;
    this->limit = limit - 1;
    offset_x = x;
    offset_y = y;
    origin_x = x + position.x;
    origin_y = 16.0f + (y + position.y);

    if (value > 0)
    {
        index = value;
        selected = index + row_count * this->width;
    }

    width = this->width;
    count = index;
    second = origin_y + y_spacing * (float)(count / width);
    first = origin_x + x_spacing * (float)(count % width);
    position.x = first;
    position.y = second;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

void func_001EC4D0(void* object)
{
    func_43AC90(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", process_direction__24FieldSteppedGridSelectorFs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC820);

/** @brief Run the cursor owner's states. */
void FieldCursorParker::update()
{
    LibSelectionCursor* current;

    switch (state)
    {
    case CURSOR_PARKER_IDLE:
        break;
    case CURSOR_PARKER_PARK:
        current = cursor;

        if (current->arrived)
        {
            current->position.x = CURSOR_PARK_POSITION;
            current->position.y = CURSOR_PARK_POSITION;
            current->arrived = 1;
            current->geometry_dirty = 1;
            cursor->draws_enabled = 0;
            state = CURSOR_PARKER_PARKED;
        }

        break;
    case CURSOR_PARKER_PARKED:
        break;
    case CURSOR_PARKER_READY:
        break;
    case 4:
        break;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EC980);

/** @brief Destroy the cursor owner. */
FieldCursorParker::~FieldCursorParker()
{
}

/** @brief Start without a cursor. */
FieldCursorParker::FieldCursorParker()
    : cursor(0), state(0)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ECB90);

/**
 * @brief Select the first grid entry and move the cursor onto it.
 * @param object Grid to reset.
 */
void reset_grid_selection(FieldGridSelector* object)
{
    s32 index;
    float y;
    float x;
    object->selected = 0;
    object->row_count = 0;
    object->index = 0;

    switch (object->layout)
    {
    case GRID_LAYOUT_LIST:
        index = object->index;
        y = object->origin_y + object->y_spacing * (float)(index / object->height);
        x = object->origin_x + object->x_spacing * (float)(index % object->width);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        break;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ECE10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ECEA0);

void func_001ED200(void* object)
{
    FieldHalfwordUpdate114* state = (FieldHalfwordUpdate114*)object;

    state->unk114 = state->unk110 * state->unkf0 + state->unk112;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ED220);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
/**
 * @brief Move the grid selection once the previous move has arrived.
 * @param direction Direction to move in.
 * @return One while still moving, otherwise the step's result.
 */
s16 FieldGridSelector::process_direction(s16 direction)
{
    if (LibMovementState::arrived == 0)
    {
        return 1;
    }

    move_result = GRID_MOVE_DONE;

    switch (layout)
    {
    case GRID_LAYOUT_LIST:
    case GRID_LAYOUT_GRID:
        move_result = move_selection(direction);
        break;
    case GRID_LAYOUT_TWO_ROWS:
        move_result = move_two_row_selection(direction);
        break;
    }

    if (move_result != 1)
    {
        field_play_menu_sound(g_menu_runtime->manager, MENU_SOUND_CURSOR);
    }

    return move_result;
}
#pragma pop

void func_001ED580(FieldDimensionState* object, float first, float second)
{
    object->unkfc = first;
    object->unk100 = second;
}

void func_001ED590(FieldDimensionState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
}

void func_001ED5A0(FieldDimensionState* object, s32 first, s32 second)
{
    object->unkf0 = first;
    object->unkf1 = second;
    object->unk10c = object->unkf0 * object->unkf1 - 1;
}

void func_001ED5C0(FieldByteStateAD* object, u8 value)
{
    object->unkad = value;
}

s32 func_001ED5D0(FieldDimensionUpdateState* object, float first, float second)
{
    object->unkf4 = first;
    object->unkf8 = second;
    object->unkc0 = object->unkf4;
    object->unkc4 = second;
    object->unke5 = 1;
    object->unkae = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ED600);

/**
 * @brief Place the grid's origin at an offset from the cursor, select a cell when positive, and jump to it.
 * @param index Cell to select; zero or less keeps the current one.
 * @param offset_x Horizontal offset from the cursor.
 * @param offset_y Vertical offset from the cursor.
 * @return Always 1.
 */
s32 FieldGridSelector::position_grid(s16 index, float offset_x, float offset_y)
{
    s32 columns;
    s32 count;
    float second;
    float first;
    this->offset_x = offset_x;
    this->offset_y = offset_y;
    origin_x = offset_x + position.x;
    origin_y = 16.0f + (offset_y + position.y);

    if (index > 0)
    {
        this->index = index;
        selected = this->index + row_count * width;
    }

    columns = width;
    count = this->index;
    second = origin_y + y_spacing * (float)(count / columns);
    first = origin_x + x_spacing * (float)(count % columns);
    position.x = first;
    position.y = second;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

/**
 * @brief Clear the grid layout, start the cursor at a position and queue it for display.
 * @param x Cursor's horizontal position.
 * @param y Cursor's vertical position.
 */
void FieldGridSelector::init_grid_selector(float x, float y)
{
    width = 0;
    height = 0;
    layout = GRID_LAYOUT_LIST;
    move_result = GRID_MOVE_DONE;
    origin_x = CURSOR_PARK_POSITION;
    origin_y = CURSOR_PARK_POSITION;
    x_spacing = 0;
    y_spacing = 0;
    last_index = 0;
    unk10e = 0;
    row_count = 0;
    index = 0;
    selected = 0;
    max_scroll = 0;
    unk118 = 1;
    wrap = 1;
    short_last_row = 0;
    saved_rows = 0;
    saved_columns = 0;
    saved_y_spacing = 0;
    saved_x_spacing = 0;
    init(1, 0, 0, x, y, 0.0f);
    lib_queue_display_object(g_field_runtime, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ED7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ED8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001ED9A0);

void func_001EDA00(void* object)
{
    FieldByteClear60* state = (FieldByteClear60*)object;

    state->unk60 = 0;
}

void func_001EDA10(void* object)
{
}

s32 func_001EDA20(void* object)
{
    return 0;
}

bool func_001EDA30(float value)
{
    return value < 0.0f;
}

void* func_001EDA50(void)
{
    return D_51E050;
}

void func_001EDA60(void* object)
{
}

s32 func_001EDA70(void* object)
{
    return 0;
}

void func_001EDA80(void* object)
{
}

void func_001EDA90(void* object)
{
}

/** @brief Follow the target text while tracking is enabled. */
void FieldTextUnderline::update_widget()
{
    if (tracking)
    {
        follow_target(this);
    }
}

void func_001EDB10(void* object)
{
}

void func_001EDB20(void* object)
{
    FieldByteCopyA8* state = (FieldByteCopyA8*)object;

    state->unk60 = state->unka8;
}

s32 func_001EDB30(void* object)
{
    return 4;
}

/** @brief Destroy the cursor, detach this object and add it to the resident release queue. */
void FieldCursorParker::release()
{
    cursor->destroy();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EDB90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/selection_widgets", func_001EDBB0);
