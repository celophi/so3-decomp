#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_move_hermite_controller_cpp_name[];

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

/**
 * @brief Advance the track time by one frame and sample the track.
 * @param output Sampled vector.
 * @param unused Unused; callers pass 0.
 * @return One when there is no track or a one-shot track finished, otherwise zero.
 */
bool FieldMotionTrack::advance(FieldVec4B* output, s32 unused)
{
    if (!track)
    {
        return true;
    }

    bool finished = false;

    if (this->finished)
    {
        time -= g_frame_ticks;

        if (time <= 0.0f)
        {
            time += 1.0f;
            this->finished = 0;
            cycles++;
        }
    }
    else
    {
        time += g_frame_ticks;

        if (!(time < end_time))
        {
            switch (repeat_mode)
            {
            case LIB_TRACK_END_EXTEND_SEGMENT:
                finished = true;
                time = end_time - 0.1f;
                cycles++;
                break;
            case LIB_TRACK_END_CYCLE_TO_FIRST:
                time -= end_time;
                cycles++;
                break;
            case LIB_TRACK_END_PING_PONG:
                time -= g_frame_ticks;
                this->finished = 1;
                cycles++;
                break;
            }
        }
    }

    *output = track->evaluate(time);

    if (finished)
    {
        clear();
    }

    return finished;
}

/** Keyed list node holding three vectors, with vtable D_15B8E0 in main data. */
class FieldMotionKeyNode : public FieldListObject
{
public:
    FieldMotionKeyNode()
    {
    }

    /** @brief Destroy the object. */
    virtual ~FieldMotionKeyNode();

    u8 unk14[0x0C];
    FieldVec4A value;
    FieldVec4A in_tangent;
    FieldVec4A out_tangent;
    float key;
};

/**
 * @brief Append the listed vectors to the track and release their nodes.
 * @param key Running sort value updated for each node.
 */
void FieldMotionTrack::build_track(float* key)
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += entry->key;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Replace the track using the supplied initial component.
 * @param first Initial first component.
 * @param reuse Nonzero allows derived handlers to reuse existing track data.
 */
void FieldMotionTrack::rebuild(const float* first, s32 reuse)
{
    if (track)
    {
        track->release_track();
        track = 0;
    }

    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

    if (!track)
    {
        return;
    }

    track->reset_cursor();
    track->allocate_keys(node_count + 1);

    LibListSentinel* node = sentinel.next;

    if (!node || &sentinel == node)
    {
        return;
    }

    track->append_key(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);
    end_time = 0.0f;
    build_track(&end_time);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
}

/**
 * @brief Append a key to the list that build_track builds the track from.
 * @param position Point the track passes through.
 * @param in_tangent Direction the track arrives with.
 * @param out_tangent Direction the track leaves with.
 * @param key Frames from the previous key; for an actor, its move speed.
 */
void FieldMotionTrack::append(const FieldVec4A* position, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    FieldMotionKeyNode* node = new (33, g_move_hermite_controller_cpp_name) FieldMotionKeyNode;

    if (!node)
    {
        debug_report_error(36, g_move_hermite_controller_cpp_name, 0xA0DC, 0, 0, 0, 0);
        return;
    }

    node->value = *position;
    node->in_tangent = *in_tangent;
    node->out_tangent = *out_tangent;
    node->key = key;
    append_node(node, -1);
}

/** @brief Clear the listed nodes and release the owned track. */
void FieldMotionTrack::clear()
{
    release_nodes();

    if (track)
    {
        track->release_track();
        track = 0;
    }
}

/** @brief Release the owned track, then destroy the list. */
FieldMotionTrack::~FieldMotionTrack()
{
    clear();
}
