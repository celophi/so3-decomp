#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

/** @brief Destroy the field node and its secondary list. */
FieldControllerList::~FieldControllerList()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldControllerList::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldControllerList::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** View of FieldControllerList as the controller ring its update pass walks. */
struct FieldControllerRing
{
    u8 unk00[0x14];
    FieldListLinks head;
};

/**
 * @brief Call set_attached_flag on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_set_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->set_attached_flag();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::set_attached_flag()
{
}

/**
 * @brief Call clear_attached_flag on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_attached_flag();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::clear_attached_flag()
{
}

/**
 * @brief Call release_resources on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_release_resources(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->release_resources();
    }
}

/** @brief Default reset handler. */
void FieldController::release_resources()
{
}

/**
 * @brief Call clear_state_bit on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_state_bit(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_state_bit();
    }
}

/** @brief Clear the controller's state bit. */
void FieldController::clear_state_bit()
{
    started = 0;
}

/** @brief Update the controllers unless the field is suspended, in a menu, being restored, exiting or without an object. */
void FieldControllerList::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->is_suspended || ctx->map_reloading || ctx->state_flags.menu_active || ctx->state_flags.restore_active || !ctx->loader->current_object)
    {
        return;
    }

    update_nodes();
}
