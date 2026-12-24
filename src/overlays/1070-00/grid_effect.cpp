#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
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

extern const char D_334CE0[];

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
        {
            return false;
        }

        break;
    }

    return true;
}

s32 func_00237BE0(void* object)
{
    return 4;
}

/** @brief Release the listed objects, detach this node and queue it for release. */
void FieldEffectList::release()
{
    release_nodes();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the field node and its secondary list. */
FieldEffectList::~FieldEffectList()
{
}

/** @brief Make every listed effect create its model again on its next update. */
void FieldEffectList::reset_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->restart();
    }
}

/** @brief Retire every listed effect's grid cells. */
void FieldEffectList::clear_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->clear_cells();
    }
}

/**
 * @brief Release every listed effect: those kept on release only drop their model and grid, the rest are released.
 */
void FieldEffectList::release_objects()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        if (list_head() == node)
        {
            break;
        }

        FieldEffect* object = static_cast<FieldEffect*>(node);
        node = node->next;

        if (object->keep_on_release)
        {
            object->release_model_and_grid();
        }
        else
        {
            object->release();
        }
    }
}

/**
 * @brief Hide or show every listed effect's image model.
 * @param hidden Nonzero to hide the models.
 */
void FieldEffectList::set_objects_hidden(s32 hidden)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->set_hidden(hidden);
    }
}

/**
 * @brief Find the next listed object with a key.
 * @param key Key to look for.
 * @param after Object to continue after, or null to search from the start.
 * @return The object found, or null.
 */
FieldEffect* FieldEffectList::find_object(u32 key, FieldEffect* after)
{
    FieldListLinks* node;

    if (after == 0)
    {
        node = list_head();
    }
    else
    {
        node = after;
    }

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        if (key == static_cast<FieldEffect*>(node)->key)
        {
            return static_cast<FieldEffect*>(node);
        }
    }

    return 0;
}

/** @brief Update the listed objects while a field object is current and the context isn't paused. */
void FieldEffectList::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->loader->current_object == 0 || context->state_flags.menu_open || context->state_flags.battle_starting)
    {
        return;
    }

    update_nodes();
}

/**
 * @brief Report whether any grid cell is live.
 * @return One when a cell is live, otherwise zero.
 */
s32 FieldEffect::has_set_bits()
{
    if (particle_grid != 0)
    {
        FieldGridBitset* live_cells = particle_grid->get_live_cells();
        s32 words = live_cells->words;
        u64* word = live_cells->bits;

        for (s32 i = 0; i < words; i++, word++)
        {
            if (!*word)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/** @brief Create the model once a field object is current, then run the prewarm steps if they are pending. */
void FieldEffect::update()
{
    if (!model_created)
    {
        if (!g_field_context_ref->context->loader->current_object)
        {
            return;
        }

        create_model();
        model_created = 1;
    }

    if (prewarm_pending)
    {
        for (s32 i = 0; i < prewarm_step_count(); i++)
        {
            emit_step();

            if (image_model != 0)
            {
                image_model->update();
            }
        }

        prewarm_pending = 0;
    }
}

/**
 * @brief Create the grid and an image model drawing it, add the model to the renderer and set it up.
 * @return The image model, or null when there is no room for it.
 */
LibImageModel* FieldEffect::create_model()
{
    create_grid();
    image_model = new (34, D_334CE0) LibImageModel;

    if (image_model == 0)
    {
        func_115C20(37, D_334CE0, 0xA0A0, 0, 0, 0, 0);
        return 0;
    }

    lib_image_model_hold(image_model, reinterpret_cast<LibGridBase*>(particle_grid));
    static_cast<LibRenderer*>(g_renderer)->append_node(image_model, -1);
    setup_model(image_model);
    return image_model;
}

FieldEffect::~FieldEffect()
{
    release_model_and_grid();
}

/** @brief Start with no model or grid and every state bit clear. */
FieldEffect::FieldEffect()
{
    image_model = 0;
    particle_grid = 0;
    prewarm_pending = 0;
    prewarm = 0;
    model_created = 0;
    released = 0;
    keep_on_release = 0;
}
