#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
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
#include "overlays/1070-00/text_002F5880.h"
#include "overlays/1067-00/item_use.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_3365C0[];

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

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

/**
 * @brief Replace the track, keeping the keys still ahead of the track time when asked to.
 * @param first Start position.
 * @param reuse Nonzero to carry the keys after the current time over to the new track.
 */
void FieldActorMotionTrack::rebuild(const float* first, s32 reuse)
{
    bool rebuilt = false;

    if (reuse && track)
    {
        s16 count = track->get_key_count();

        if (count > 1)
        {
            if (time < end_time - 1.0f)
            {
                float key;
                FieldVec4B value;
                FieldVec4B tangent_in;
                FieldVec4B tangent_out;
                s16 start;

                for (start = 0; start < count; start++)
                {
                    track->read_key(start, &key, &value, 0, 0);

                    if (!(key < time))
                    {
                        break;
                    }
                }

                s32 i;
                s32 remaining = (s16)(count - start);

                if (remaining > 0)
                {
                    rebuilt = true;
                    FieldMotionKeyNode* nodes = new (134, D_3365C0) FieldMotionKeyNode[remaining];

                    if (!nodes)
                    {
                        return;
                    }

                    FieldMotionKeyNode* node = nodes;

                    for (i = start; i < count; i++, node++)
                    {
                        track->read_key(i, &key, &value, &tangent_in, &tangent_out);
                        key -= time;
                        node->value = reinterpret_cast<FieldVec4A&>(value);
                        node->in_tangent = reinterpret_cast<FieldVec4A&>(tangent_in);
                        node->out_tangent = reinterpret_cast<FieldVec4A&>(tangent_out);
                        node->key = key;
                    }

                    end_time = key;

                    if (track)
                    {
                        track->release_track();
                        track = 0;
                    }

                    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

                    if (!track)
                    {
                        delete[] nodes;
                        return;
                    }

                    track->reset_cursor();
                    track->allocate_keys(remaining + (node_count + 1));
                    track->append_key(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);

                    for (s32 j = 0; j < remaining; j++)
                    {
                        FieldMotionKeyNode* entry = &nodes[j];

                        if (!(entry->key < 100.0f))
                        {
                            track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, entry->key);
                        }
                    }

                    delete[] nodes;
                }
            }
        }
    }

    if (!rebuilt)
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
    }

    build_track(&end_time);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
}

FieldPooledHermiteTrack* field_take_hermite_track(LibTrackPool<FieldPooledHermiteTrack>* pool);

extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;

/**
 * @brief Build the scalar track and append the listed vectors.
 * @param key Running sort value, advanced by 100 for each node.
 */
void FieldActorMotionTrack::build_track(float* key)
{
    if (speed_track)
    {
        speed_track->release_track();
    }

    speed_track = field_take_hermite_track(g_float_curve_track_pool);

    if (!speed_track)
    {
        return;
    }

    speed_track->reset_cursor();
    speed_track->allocate_keys(node_count + 1);
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    if (!node || list == node)
    {
        return;
    }

    speed_track->append_float_curve_key(0.0f, static_cast<FieldMotionKeyNode*>(node)->key, 1.0f, 1.0f);

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += 100.0f;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        speed_track->append_float_curve_key(*key, entry->key, 1.0f, 1.0f);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/path_motion_character", func_002F5470);

void func_002F5880(FieldResetState18* object)
{
    object->unk20 = 0;
    object->unk24 = -1;
    object->unk18 = 0;
    object->unk26 = -1;
    object->unk28 = -1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/path_motion_character", func_002F58A0);
