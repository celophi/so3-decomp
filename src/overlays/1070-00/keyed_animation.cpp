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
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_animation_manager_fld_cpp_name[];

#define ANIMATION_VERSION 8

/** Start of an animation resource's 'SAFH' chunk. */
struct FieldAnimationChunkHeader
{
    LibResourceChunkHeader chunk;
    u8 unk10[8];
    u32 version;
};

#pragma push
#pragma auto_inline on
/**
 * @brief Test whether an animation resource has the version this build reads.
 * @param source Animation resource.
 * @return False for another version, or without an 'SAFH' chunk.
 */
bool is_supported_animation_file(const void* source)
{
    const FieldAnimationChunkHeader* record = (const FieldAnimationChunkHeader*)source;

    for (;;)
    {
        if (record->chunk.magic == 'SAFH')
        {
            break;
        }

        record = record->chunk.next_offset == 0 ? 0 : (const FieldAnimationChunkHeader*)((const u8*)record + record->chunk.next_offset);

        if (record == 0)
        {
            return false;
        }
    }

    if (record->version != ANIMATION_VERSION)
    {
        return false;
    }

    return true;
}
#pragma pop

/** @brief Forget the animation and its target without releasing them, and leave the list. */
void FieldMotionNode::clear_animation()
{
    animation = 0;
    animation_target = 0;
    flags.owns_animation = 0;
    owner = 0;
}

/** @brief Move the animation to its last frame and clear the target's pose deltas. */
void FieldMotionNode::jump_to_last_frame()
{
    if (animation)
    {
        frame = animation->length - 1.0f;
        lib_animation_apply_frame(animation, frame, 0);
        LibAnimationTarget* state = animation_target;
        state->has_translation = 0;
        state->has_orientation = 0;
        state->has_scale = 0;
        clear_vector(&state->translation_delta);
        state->translation_delta.w = 1.0f;
        clear_vector(&state->orientation_delta);
        state->orientation_delta.w = 1.0f;
        clear_vector(&state->scale_delta);
        state->scale_delta.w = 1.0f;
        LibVector4 origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        origin.z = 0.0f;
        origin.w = 1.0f;
        copy_vector(&animation_target->channel_translation, &origin);
        LibVector4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        zero.w = 0.0f;
        copy_vector(&animation_target->channel_rotation, &zero);
        copy_vector(&animation_target->channel_scale, &origin);
    }
    else
    {
        frame = 0.0f;
    }
}

/**
 * @brief Evaluate the attached channel at the current frame.
 * @return Evaluated value, or zero when no channel is attached.
 */
float FieldMotionNode::evaluate_channel()
{
    if (channel)
    {
        float value;
        channel->evaluate(frame, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Bind the animation's channels if needed and restart it over a frame range.
 * @param start First frame.
 * @param end Last frame, or -1 to play to the end of the animation.
 */
void FieldMotionNode::init_animation(float start, float end)
{
    if (!flags.channels_bound)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);

        if (!lib_animation_bind_channels(animation, actor->scene, 0))
        {
            resident_exchange_allocation_heap(heap);
            debug_report_error(617, g_animation_manager_fld_cpp_name, 0xA037, key, 0, 0, 0);
            return;
        }

        resident_exchange_allocation_heap(heap);
        flags.channels_bound = 1;
    }

    animation->started = 0;
    LibVector4 initial;
    initial.x = 0.0f;
    initial.y = 0.0f;
    initial.z = 0.0f;
    initial.w = 0.0f;
    animation_target->set_translation_vector(&initial);
    LibAnimationTarget* state = animation_target;
    state->has_translation = 0;
    state->has_orientation = 0;
    state->has_scale = 0;
    clear_vector(&state->translation_delta);
    state->translation_delta.w = 1.0f;
    clear_vector(&state->orientation_delta);
    state->orientation_delta.w = 1.0f;
    clear_vector(&state->scale_delta);
    state->scale_delta.w = 1.0f;
    lib_animation_bind_state(animation, animation_target, g_root_bone_name);
    lib_animation_read_channel_pose(animation, animation_target);
    frame = start;
    callback = 0;
    play_state = 2;
    loop_count = MOTION_LOOPS_FOREVER;
    unk64 = 0;
    speed = 1.0f;
    start_frame = start;
    end_frame = end;
    channel = 0;
    root_bone = 0;
    largest_mesh = 0;
    root_motion.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    flags.repeat = 0;
    flags.reverse = 0;
    flags.keeps_root_offset = 0;
    flags.completed = 0;
    flags.frame_applied = 0;
}

/**
 * @brief Evaluate a node's attached channel at its current frame.
 * @param node Node to evaluate.
 * @return Evaluated value, or zero when no channel is attached.
 */
static inline float node_value(FieldMotionNode* node)
{
    if (node->channel)
    {
        float value;
        node->channel->evaluate(node->frame, &value);
        return value;
    }

    return 0.0f;
}

/**
 * @brief Measure a vector.
 * @param vector Vector to measure.
 * @return Length of its xyz part.
 */
static inline float vector_length(const FieldVec4A& vector)
{
    FieldVec4A length;
    vu0_length_xyz(&length, &vector);
    return length.x;
}

/**
 * @brief Advance the animation by a time step, handle its completion and pose the root bone.
 * @param arg Passed through by the list; not used here.
 * @param moves_actor Whether the root bone's movement moves the actor.
 * @param animate_hidden Whether to pose the skeleton while the actor isn't drawn.
 * @param step Time step.
 * @return The root motion to apply this step, or zero.
 */
FieldVec4A FieldMotionNode::advance(void* arg, bool moves_actor, bool animate_hidden, float step)
{
    s32 mode = 0;
    u8 suppressed = 0;
    u8 completed = 0;
    s32 loops = 0;
    s32 status = 0;
    float old_key = this->frame;
    float increment = speed * (step * g_frame_ticks);

    if ((!this->callback || loop_count < 0) && flags.completed && (!flags.repeat || loop_count != MOTION_LOOPS_FOREVER))
    {
        increment = 0.0f;
    }

    if (flags.reverse)
    {
        this->frame -= increment;
        lib_animation_apply(animation, this->frame, mode);
        completed = this->frame <= 0.0f;
    }
    else
    {
        if (0.0f != increment)
        {
            this->frame += increment;
            loops = (s32)(this->frame / animation->length);
            float frame = loop_count > 1 ? this->frame - (float)loops * animation->length : this->frame;

            if (largest_mesh && !animate_hidden && (largest_mesh->draw_flags & 0x59) && flags.frame_applied)
            {
                status = lib_animation_apply_target(animation, animation_target, frame, mode);
            }
            else if (this->frame < 0.0f)
            {
                status = lib_animation_apply_frame(animation, frame, mode);
            }
            else
            {
                flags.frame_applied = 1;
                status = lib_animation_apply(animation, frame, mode);
            }
        }
        else
        {
            lib_animation_apply_target(animation, animation_target, this->frame, mode);
        }

        if (end_frame != -1.0f)
        {
            if (!(this->frame < end_frame))
            {
                completed = true;
            }
        }
        else if (!(this->frame < 0.0f) && (status > 0 || loops > 0))
        {
            if (loop_count < 0)
            {
                completed = loops >= 1 && this->play_state != 0;
            }
            else
            {
                completed = loops >= loop_count && this->play_state != 0;
            }
        }
    }

    if (completed)
    {
        flags.completed = 1;
        float length = animation->length;
        float residual = this->frame - (float)loops * length;

        if (this->callback && loop_count >= 0)
        {
            FieldCallback* callback = this->callback;
            this->callback = 0;
            callback->on_notify(&residual);
            this->play_state = 1;
        }
        else if (flags.repeat)
        {
            switch (loop_count)
            {
            case MOTION_LOOPS_FOREVER:
                this->frame = start_frame;
                residual = start_frame;
                lib_animation_apply(animation, residual, 2);
                lib_target_add_channel_pose(animation_target);
                break;
            case MOTION_LOOPS_HOLD_END:
                if (end_frame != -1.0f)
                {
                    this->frame = end_frame;
                }
                else
                {
                    this->frame = old_key;
                }

                residual = this->frame;
                break;
            }
        }
        else
        {
            this->frame = old_key;

            if (loop_count != MOTION_LOOPS_HOLD_END)
            {
                suppressed = true;
            }
        }
    }

    if (root_bone && !suppressed)
    {
        root_bone->set_orientation(&animation_target->orientation);
        root_bone->set_scale_vector(&animation_target->scale);
        LibVector4 position;
        FieldVec4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&position, &animation_target->translation);
        u32 kind = (u32)key >> 16;

        if ((moves_actor && node_value(this) != 0.0f) || (this->frame < 0.0f && !flags.keeps_root_offset))
        {
            if (kind < 42 || kind > 46)
            {
                if (!(old_key < 0.0f) && !(this->frame < 0.0f) && play_state == 2)
                {
                    root_motion.set(reinterpret_cast<const FieldVec4A&>(animation_target->translation_delta));
                }
                else
                {
                    const FieldVec4A& still = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
                    animation_target->translation_delta.set(still);

                    if (this->frame < 0.0f)
                    {
                        const FieldVec4A& none = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
                        root_motion.set(none);
                    }
                }

                position.z = 0.0f;
                vector = reinterpret_cast<const FieldVec4A&>(root_motion);

                if (vector_length(vector) > 100.0f)
                {
                    FieldDebugState* debug = g_field_context_ref->context->debug_state;
                    debug_warn(debug, FIELD_WARNING_ROOT_MOTION_TOO_FAR, (u32)vector_length(vector), 0);
                }
            }
        }

        root_bone->set_translation_vector(&position);
        return vector;
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Give the node an animation of its own, loaded from a resource and bound to an actor's scene.
 * @param data Animation resource.
 * @param owner Actor to animate.
 * @param key Animation key.
 * @return Whether the animation could be bound.
 */
bool FieldMotionNode::load_animation(void* data, FieldAnimatedActor* owner, u32 key)
{
    animation = new (441, g_animation_manager_fld_cpp_name) LibAnimation;

    if (!animation)
    {
        debug_report_error(444, g_animation_manager_fld_cpp_name, 0xA079, 0, 0, 0, 0);
        return false;
    }

    animation_target = new (448, g_animation_manager_fld_cpp_name) LibAnimationTarget;

    if (!animation_target)
    {
        debug_report_error(451, g_animation_manager_fld_cpp_name, 0xA07A, 0, 0, 0, 0);
        return false;
    }

    if (!is_supported_animation_file(data))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_UNSUPPORTED_ANIMATION, key, 0);
    }

    flags.owns_animation = 1;
    this->key = key;
    actor = owner;
    animation->set_resource(data);

    if (!lib_animation_bind_targets(animation, actor->scene))
    {
        debug_report_error(467, g_animation_manager_fld_cpp_name, 0xA049, key, 0, 0, 0);
        return false;
    }

    return true;
}

FieldMotionNode::~FieldMotionNode()
{
    if (flags.owns_animation)
    {
        FieldMotionList* list = actor->motion_list;

        if (list && list->blend)
        {
            list->blend->restore_saved_entries(animation);
        }

        if (flags.channels_bound && animation)
        {
            lib_animation_release_channels(animation);
        }

        flags.channels_bound = 0;

        if (animation)
        {
            animation->destroy();
            animation = 0;
        }

        if (animation_target)
        {
            animation_target->destroy();
            animation_target = 0;
        }
    }
}

FieldMotionNode::FieldMotionNode()
{
    animation = 0;
    animation_target = 0;
    callback = 0;
    root_bone = 0;
    largest_mesh = 0;
    channel = 0;
    key = -1;
    frame = 0.0f;
    play_state = 2;
    root_motion.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
    unk64 = 0;
    speed = 1.0f;
    end_frame = -1.0f;
    start_frame = 0.0f;
    loop_count = MOTION_LOOPS_FOREVER;
    flags.repeat = 0;
    flags.owns_animation = 0;
    flags.reverse = 0;
    flags.channels_bound = 0;
    flags.keeps_root_offset = 0;
    flags.completed = 0;
    flags.frame_applied = 0;
}

/**
 * @brief Advance the current animation once its request is served, and drop the blend when it is over.
 * @param arg Passed through to the animation.
 * @param step Time step.
 * @return The root motion to apply this step, or zero.
 */
FieldVec4B FieldMotionList::advance_selected(void* arg, float step)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 1.0f);

    if (current && request_timeout <= 0.0f && !(g_field_context_ref->context->debug_state->paused) && g_frame_ticks != 0.0f)
    {
        result = current->advance(arg, flags & MOTION_ROOT_MOTION ? true : false, flags & MOTION_ANIMATE_HIDDEN ? true : false,
                                step);
        play_state = current->play_state;

        if (blend && !(current->frame < 0.0f))
        {
            blend->restore_saved_entries(current->animation);

            if (blend)
            {
                delete blend;
                blend = 0;
            }
        }
    }

    return result;
}

/**
 * @brief Load an animation into the list unless one with its key is already listed.
 * @param key Animation key.
 * @return 1 when the animation was loaded, otherwise 0.
 */
s32 FieldMotionList::load_animation(s32 key)
{
    if (find((u32)key))
    {
        return 0;
    }

    void* data = g_field_context_ref->context->archives->find_entry_data('ANIM', key, 0);

    if (!data)
    {
        return 0;
    }

    FieldMotionNode* item = new (342, g_animation_manager_fld_cpp_name) FieldMotionNode;

    if (!item)
    {
        debug_report_error(344, g_animation_manager_fld_cpp_name, 0xA07C, 0, 0, 0, 0);
        return 0;
    }

    item->load_animation((void*)RESIDENT_ALIGN_RESOURCE(data), actor, key);
    append_node(item, -1);
    return 1;
}

/**
 * @brief Find the listed motion with a key; the out-of-line copy of find.
 * @param key Key to find.
 * @return The first matching motion, or null if none matches.
 */
FieldMotionNode* FieldMotionList::find_by_key(u32 key)
{
    FieldListLinks* list = reinterpret_cast<FieldListLinks*>(&sentinel);
    FieldListLinks* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        if (key == static_cast<FieldMotionNode*>(node)->key)
        {
            return static_cast<FieldMotionNode*>(node);
        }
    }

    return 0;
}

/**
 * @brief Read a cached animation node's key.
 * @param item Cached node.
 * @return The node's key.
 */
static inline s32 cached_key(const FieldMotionNode* item)
{
    return item->key;
}

/**
 * @brief Read an animation node's animation.
 * @param item Animation node.
 * @return The node's animation.
 */
static inline LibAnimation* item_animation(const FieldMotionNode* item)
{
    return item->animation;
}

/**
 * @brief Read the actor's scene.
 * @param owner Animated actor.
 * @return The actor's scene.
 */
static inline void* owner_key(const FieldAnimatedActor* owner)
{
    return owner->scene;
}

/**
 * @brief Test whether a list walk is back at its head.
 * @param head List head.
 * @param current Node the walk reached.
 * @return Whether current is the head.
 */
static inline bool field_list_ended(const void* head, const void* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

/**
 * @brief Find the listed animation node with a key.
 * @param list Animation list.
 * @param key Animation key.
 * @return The node, or null.
 */
static inline FieldMotionNode* field_find_animation(FieldMotionList* list, u32 key)
{
    FieldListLinks* head = list->list_head();
    FieldListLinks* node = head;

    for (;;)
    {
        node = node->next;

        if (field_list_ended(head, node))
        {
            break;
        }

        if (key == static_cast<FieldMotionNode*>(node)->key)
        {
            return static_cast<FieldMotionNode*>(node);
        }
    }

    return 0;
}

/**
 * @brief Set a node's completion callback and loop count.
 * @param item Animation node.
 * @param callback Callback to notify on completion.
 * @param loop_count Loops to play before completing, or a negative mode.
 */
static inline void field_set_callback(FieldMotionNode* item, FieldCallback* callback, s32 loop_count)
{
    item->loop_count = loop_count;
    item->callback = callback;
}

/**
 * @brief Start the requested animation: find it among the listed nodes or load it into a cached node, then set it up
 * and blend from the previous animation when requested.
 */
void FieldMotionList::select_animation()
{
    if (!(request_timeout <= 0.0f) && actor->scene)
    {
        FieldMotionNode* previous;

        if (blend)
        {
            LibAnimation* playing = 0;

            if (current)
            {
                playing = current->animation;
            }

            blend->restore_saved_entries(playing);

            if (blend)
            {
                delete blend;
                blend = 0;
            }
        }

        previous = current;

        if (!(flags & MOTION_SKIP_LISTED))
        {
            current = field_find_animation(this, this->key);

            if (!current)
            {
                for (s32 family = 0; g_base_motions[family] != -2; family++)
                {
                    if ((this->key >> 16) == g_base_motions[family])
                    {
                        for (s32 variant = 1; variant < 8; variant++)
                        {
                            const s16* mapping = g_base_motion_variants[variant];

                            if (mapping[family] != -1)
                            {
                                current = field_find_animation(this, (mapping[family] << 16) | (u16)this->key);

                                if (current)
                                {
                                    break;
                                }
                            }
                        }

                        break;
                    }
                }
            }
        }
        else
        {
            current = 0;
        }

        if (!current)
        {
            s32 slot = 2;

            if (blend_time == 0.0f)
            {
                for (slot = 0; slot < 2; slot++)
                {
                    if (cache[slot] && cached_key(cache[slot]) == this->key)
                    {
                        cache_slot = slot;
                        break;
                    }
                }
            }

            if (slot >= 2)
            {
                FieldArchiveList* context = g_field_context_ref->context->archives;
                void* data = context->find_entry_data('ANIM', this->key, 0);

                if (!data)
                {
                    for (s32 family = 0; g_base_motions[family] != -2; family++)
                    {
                        if ((this->key >> 16) == g_base_motions[family])
                        {
                            for (s32 variant = 1; variant < 8; variant++)
                            {
                                const s16* mapping = g_base_motion_variants[variant];

                                if (mapping[family] != -1)
                                {
                                    data = context->find_entry_data('ANIM', (mapping[family] << 16) | (u16)this->key, 0);

                                    if (data)
                                    {
                                        break;
                                    }
                                }
                            }

                            break;
                        }
                    }

                    if (!data)
                    {
                        float step = g_frame_ticks;
                        request_timeout -= step;

                        if (request_timeout <= 0.0f)
                        {
                            play_state = 1;
                        }

                        return;
                    }
                }

                cache_slot ^= 1;

                if (cache[cache_slot])
                {
                    cache[cache_slot]->release();
                    cache[cache_slot] = 0;
                }

                cache[cache_slot] = new (242, g_animation_manager_fld_cpp_name) FieldMotionNode;
                FieldMotionNode* item = cache[cache_slot];

                if (!item)
                {
                    debug_report_error(244, g_animation_manager_fld_cpp_name, 0xA078, 0, 0, 0, 0);
                    return;
                }

                if (!item->load_animation(data, actor, this->key))
                {
                    return;
                }
            }

            current = cache[cache_slot];
        }

        current->init_animation(start_frame, end_frame);
        current->frame = this->frame;
        field_set_callback(current, callback, loop_count);

        if (flags & MOTION_JUMP_TO_END)
        {
            current->jump_to_last_frame();
        }

        if (flags & MOTION_REVERSE)
        {
            current->flags.reverse = 1;
        }

        current->speed = speed;
        current->flags.repeat = flags & MOTION_REPEAT ? true : false;
        current->flags.keeps_root_offset = flags & MOTION_KEEP_ROOT_OFFSET ? true : false;
        LibEntryManager* target = reinterpret_cast<LibEntryManager*>(actor->scene);

        if (!target)
        {
            current->root_bone = 0;
        }
        else
        {
            current->root_bone = static_cast<LibOrientedTransform*>(lib_find_named_entry(target, g_root_bone_name));

            if (actor->move_state != MOVE_STATE_SCRIPTED && actor->move_state != MOVE_STATE_TALKING)
            {
                LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(target, 0));
                float greatest = -3.4028235e38f;
                LibTransformOwner* best = 0;

                while (entry)
                {
                    if (entry->type_id == LIB_MODEL_TYPE)
                    {
                        float value = entry->get_bounding_sphere()->w;

                        if (!(value <= greatest))
                        {
                            greatest = value;
                            best = entry;
                        }
                    }

                    entry = static_cast<LibTransformOwner*>(lib_find_next_renderable_entry(target, entry));
                }

                current->largest_mesh = best;
            }
            else
            {
                current->largest_mesh = 0;
            }
        }

        callback = 0;

        if (channel_target)
        {
            FieldMotionNode* item = current;
            LibAnimation* animation = item->animation;
            void* bone = channel_target;

            if (animation && bone)
            {
                item->channel = lib_animation_find_channel(animation, bone, LIB_ANIMATION_KIND_SWITCH, 0);
            }
            else
            {
                item->channel = 0;
            }
        }

        if (blend_time != 0.0f && current != previous && previous)
        {
            blend = new (300, g_animation_manager_fld_cpp_name) FieldMotionBlend(current->animation, blend_time, target);
            float frame = lib_animation_prepare_transition(item_animation(current), owner_key(actor), item_animation(previous), blend_time);
            FieldVec4A length;
            const FieldVec4B& value = previous->root_motion;
            vu0_length_xyz(&length, &value);

            if (length.x < 30.0f)
            {
                current->root_motion.set(value);
            }

            current->frame = frame;
        }

        FieldMotionNode* item = current;
        LibAnimation* animation = item->animation;
        float total = animation->length;
        float frame = item->frame;
        float cycles = (float)(s32)(frame / total);
        cycles *= total;
        lib_animation_apply_frame(animation, frame - cycles, 0);
        request_timeout = -1.0f;

        if (previous && previous != current)
        {
            if (previous->flags.channels_bound && previous->animation)
            {
                lib_animation_release_channels(previous->animation);
            }

            previous->flags.channels_bound = 0;
        }
    }
}

void FieldMotionList::set_parameters(u32 key, u16 flags, float start_frame, float frame, float blend_time, float speed,
                                     float end_frame)
{
    request_timeout = 300.0f;
    this->key = key;
    this->start_frame = start_frame;
    this->frame = frame;
    this->blend_time = blend_time;
    this->speed = speed;
    play_state = 2;
    this->flags = (this->flags & ~0xFF) | flags;
    this->end_frame = end_frame;
}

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
