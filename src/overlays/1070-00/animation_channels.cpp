#include "include_asm.h"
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
#include "overlays/1067-00/field_duration.h"
#include "types.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_support_auto_complement_cpp_name[];

extern const char g_controllerpool_h_name[];

/** @brief Delete the owned objects and every listed object, then destroy the list. */
FieldMotionList::~FieldMotionList()
{
    if (blend)
    {
        LibAnimation* animation = 0;

        if (current)
        {
            animation = current->animation;
        }

        blend->restore_saved_entries(animation);

        if (blend)
        {
            delete blend;
            blend = 0;
        }
    }

    current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (cache[i])
        {
            cache[i]->release();
            cache[i] = 0;
        }
    }

    release_nodes();
}

FieldMotionList::FieldMotionList()
{
    current = 0;
    channel_target = 0;
    blend = 0;
    cache_slot = 0;
    request_timeout = 0.0f;
    play_state = 2;
    loop_count = MOTION_LOOPS_FOREVER;
    speed = 1.0f;
    end_frame = -1.0f;
    cache[0] = 0;
    cache[1] = 0;
    callback = 0;
    flags = MOTION_ROOT_MOTION;
}

/**
 * @brief Put the saved entries back into the blend's animation, or release the saved channels when another animation
 * is being released, then delete the saved entry array.
 * @param animation Animation being released.
 */
void FieldMotionBlend::restore_saved_entries(LibAnimation* animation)
{
    FieldSavedChannelEntry* entry = saved_entries;

    if (entry)
    {
        if (animation == this->animation)
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = lib_animation_channel_at(this->animation, entry->index, 0);

                if (channel)
                {
                    free_channel_keys(channel);
                    channel->release();
                }

                lib_animation_set_entry_channel(this->animation, entry->index, entry->channel, entry->kind, entry->type, entry->flags);
            }
        }
        else
        {
            for (s32 i = 0; i < saved_count; i++, entry++)
            {
                LibTrackRoot* channel = entry->channel;
                free_channel_keys(channel);
                channel->release();
            }
        }

        delete[] saved_entries;
        saved_entries = 0;
    }
}

/** @brief Destroy the object; the owner restores the saved entries first. */
FieldMotionBlend::~FieldMotionBlend()
{
}

enum
{
    MAX_SAVED_CHANNELS = 1024
};

/**
 * @brief Save type-6 animation entries and replace their channels with pooled channels.
 * @param animation Animation whose entries are updated.
 * @param duration Duration argument; unused.
 * @param owner Owner argument; unused.
 */
FieldMotionBlend::FieldMotionBlend(LibAnimation* animation, float duration, void* owner)
{
    this->animation = animation;
    saved_entries = 0;
    FieldSavedChannelEntry* temporary = new (12, g_support_auto_complement_cpp_name) FieldSavedChannelEntry[MAX_SAVED_CHANNELS];
    FieldSavedChannelEntry* saved = temporary;
    s32 count = 0;
    s32 total = animation->entry_count;

    for (s32 index = 0; index < total; index++)
    {
        LibTrackRoot* original = lib_animation_channel_at(animation, index, 0);
        LibTrackRoot* replacement;
        LibAnimationEntry14* entry = animation->cached_entry;

        if (entry && entry->type == 6)
        {
            saved->index = index;
            saved->type = entry->type;
            saved->kind = entry->kind;
            saved->flags = entry->flags;
            saved->channel = original;
            replacement = allocate_pooled_channel(g_slerp_quaternion_track_pool);
            replacement->allocate_keys(1);
            LibVector4 value;
            original->evaluate(0.0f, &value);
            replacement->append_key(&value, 0, 0, 0.0f);
            lib_animation_set_entry_channel(animation, index, replacement, LIB_ANIMATION_KIND_ROTATION, 4, entry->flags);
            saved++;
            count++;
        }
    }

    saved_count = count;

    if (count > 0)
    {
        void* heap = resident_exchange_allocation_heap(0);
        u32 size = count * sizeof(FieldSavedChannelEntry);
        saved_entries = new (43, g_support_auto_complement_cpp_name) FieldSavedChannelEntry[count];
        resident_exchange_allocation_heap(heap);

        if (saved_entries)
        {
            memcpy(saved_entries, temporary, size);
        }
    }

    operator delete(temporary);
}

/**
 * @brief Release the vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel whose entry array is released.
 */
void free_channel_keys(LibTrackRoot* channel)
{
    LibSlerpQuaternionTrackBase* vector = static_cast<LibSlerpQuaternionTrackBase*>(channel);

    if (!vector->state.external_keys)
    {
        delete[] vector->key_array;
    }

    vector->key_array = 0;
}

/**
 * @brief Acquire and reset the next available channel in the pool.
 * @param pool Channel pool; may be null.
 * @return Acquired channel, or null when there is no pool or none is available.
 */
LibPooledSlerpQuaternionTrack* allocate_pooled_channel(LibTrackPool<LibPooledSlerpQuaternionTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate(g_controllerpool_h_name);
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldSlerpQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
