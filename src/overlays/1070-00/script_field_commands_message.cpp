#include "include_asm.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "overlays/1070-00/debug_build.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "types.h"

/** @brief Release the update-list helper and the held pair, then destroy the actor. */
inline FieldNamedActor::~FieldNamedActor()
{
    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
        lighting_task->release();
        lighting_task = 0;
    }

    if (shape_root != 0)
    {
        restore_shape_masks(this, shape_root, saved_shape_mask_0, saved_shape_mask_1);
    }
}

extern const char g_sce_fld_message_cpp_name[];

/**
 * @brief Script command: open the item creation menu.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::open_item_creation_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_ITEM_CREATION, 0, 8.0f);
    return 1;
}

/**
 * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::open_shop_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_SHOP, *current, 8.0f);
    delay = 1.0f;
    return 1;
}

/**
 * @brief Destroy the script's label, if it has one.
 * @param owner Field script.
 */
void release_script_label(FieldDisplayScript* owner)
{
    if (owner->label != 0)
    {
        owner->label->destroy();
        owner->label = 0;
    }
}

/**
 * @brief Replace the script's fade label with a new one showing a text of the script's text slot.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::show_script_label(u32 count)
{
    u32 style = *current++;
    u32 key = *current;

    if (resource_slot == 0)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_LABEL_HAS_NO_MESSAGES, key, 0);
        return 1;
    }

    if (label != 0)
    {
        label->destroy();
        label = 0;
    }

    label = new (36, g_sce_fld_message_cpp_name) FieldScriptLabel;
    static_cast<LibFadeLabel*>(label)->init(style & 0xFF, (style >> 8) & 0xFF, resource_slot, key);
    lib_queue_display_object(g_field_runtime, label);
    return 1;
}

inline LibGrowQuadWidget::~LibGrowQuadWidget()
{
}

/**
 * @brief Record the message for the movie manager, if there is one, and run the base message-window command.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
s32 FieldDisplayScript::show_message(u32 count)
{
    FieldMovieManager* movie_manager = g_field_context_ref->context->movie_manager;

    if (movie_manager)
    {
        movie_manager->record_message(current[4]);
    }

    return FieldScript::show_message(count);
}

// TODO: Lib keeps this destructor out of line; this unit inlines it into the field label's destructor.
/** @brief Destroy the text, the frame and the container. */
inline LibFadeLabel::~LibFadeLabel()
{
}

/** @brief Clear the field script's pointer to this label. */
FieldScriptLabel::~FieldScriptLabel()
{
    FieldDisplayScript* script = g_field_context_ref->context->script;

    if (script != 0)
    {
        script->label = 0;
    }
}
