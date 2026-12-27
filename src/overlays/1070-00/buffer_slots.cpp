#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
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
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern u8 g_builtin_dtt_data[];

extern const char g_metal00_text[];
extern const char g_metal01_text[];
extern const char g_dummy_pitching_text[];
extern const char g_fld_occluder_manager_cpp_name[];

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldBufferSlots::get_default_list_kind()
{
    return 14;
}

/** @brief Detach the object and queue it for disposal. */
void FieldBufferSlots::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Do nothing. */
void FieldBufferSlots::update()
{
}

/**
 * @brief Read the size of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored buffer size.
 */
s32 FieldBufferSlots::get_buffer_slot_size(s32 index) const
{
    return buffer_sizes[index];
}

/**
 * @brief Read the aligned pointer of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored aligned buffer pointer.
 */
void* FieldBufferSlots::get_aligned_buffer_slot(s32 index) const
{
    return aligned_buffers[index];
}

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 FieldBufferSlots::attach_buffer_slot(void* allocation, s32 size, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > 2)
    {
        return 0;
    }

    if (size <= 0)
    {
        return 0;
    }

    if (buffer_allocations[index] != 0)
    {
        return 0;
    }

    void*& buffer = buffer_allocations[index];
    buffer_sizes[index] = size;
    buffer = allocation;
    aligned_buffers[index] = (void*)(((u32)buffer + 127) & ~0x7F);
    return 1;
}

/**
 * @brief Find an indexed record by following relative offsets in the aligned resource allocation.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The record header, or null if the allocation or indexed record is absent.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (object->block_chain_allocation == 0)
    {
        return 0;
    }

    FieldResourceRecord* record = (FieldResourceRecord*)(((u32)object->block_chain_allocation + 127) & ~0x7F);

    for (s32 position = 0; ; position++)
    {
        if (position == index)
        {
            return record;
        }

        record = record->next_offset == 0 ? 0 : (FieldResourceRecord*)((u8*)record + record->next_offset);

        if (record == 0)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Store a size and install the allocation if the size is positive and the slot is empty.
 * @param allocation Allocation to install.
 * @param size Allocation size to store.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_resource_chain(void* allocation, s32 size)
{
    block_chain_size = size;

    if (block_chain_size <= 0)
    {
        return 0;
    }

    if (block_chain_allocation != 0)
    {
        return 0;
    }

    block_chain_allocation = allocation;
    return 1;
}

void* field_get_aligned_allocation(const FieldBufferSlots* object, u8 index)
{
    if (index >= 64)
    {
        return 0;
    }

    return (void*)(((u32)object->allocations[index] + 127) & ~0x7F);
}

/**
 * @brief Queue an attached allocation and clear its slot.
 * @param object Receiver containing the allocation table.
 * @param index Allocation slot index.
 * @return One when the slot was cleared, or zero when it was empty or invalid.
 */
u8 field_queue_allocation_release(FieldBufferSlots* object, u8 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index >= FIELD_BUFFER_ALLOCATION_COUNT)
    {
        return 0;
    }

    void* allocation = object->allocations[index];

    if (allocation == 0)
    {
        return 0;
    }

    resident_queue_allocation_release(g_resident_release_queues, allocation);
    object->allocations[index] = 0;
    return 1;
}

/**
 * @brief Install an allocation into an empty table entry.
 * @param allocation Non-null allocation to install.
 * @param index Table index, from 0 through 63.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_allocation(void* allocation, u8 index)
{
    if (allocation == 0)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (index >= 64)
    {
        return 0;
    }

    if (allocations[index] != 0)
    {
        return 0;
    }

    allocations[index] = allocation;
    return 1;
}

/**
 * @brief Return the built-in DTT resource data.
 * @param object Callback receiver; unused.
 * @param raw_index Resource slot index; unused.
 * @return Address of the embedded DTT data.
 */
void* field_get_builtin_resource_data(void* object, u32 raw_index)
{
    return g_builtin_dtt_data;
}

/**
 * @brief Delete an allocation and clear its slot.
 * @param allocation Slot holding the allocation; left unchanged when null.
 */
static inline void free_allocation(void*& allocation)
{
    if (allocation != 0)
    {
        ::operator delete(allocation);
        allocation = 0;
    }
}

/** @brief Delete every attached allocation. */
FieldBufferSlots::~FieldBufferSlots()
{
    // TODO: each pointer is tested twice in the target; a guarded call to a null-checking helper is the shape that
    // gives both tests.
    if (block_chain_allocation != 0)
    {
        free_allocation(block_chain_allocation);
    }

    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        if (allocations[i] != 0)
        {
            free_allocation(allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        if (buffer_allocations[i] != 0)
        {
            free_allocation(buffer_allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        if (extra_allocations[i] != 0)
        {
            free_allocation(extra_allocations[i]);
        }
    }
}

/** @brief Start with every slot empty. */
FieldBufferSlots::FieldBufferSlots()
{
    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        allocations[i] = 0;
    }

    block_chain_allocation = 0;
    block_chain_size = 0;

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        buffer_allocations[i] = 0;
        aligned_buffers[i] = 0;
        buffer_sizes[i] = 0;
    }

    buffers_attached = 0;

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        extra_allocations[i] = 0;
    }
}

/** @brief Destroy the object. */
FieldSavePoint::~FieldSavePoint()
{
}

/**
 * @brief Run the base handler, then forget the three models looked up in the scene.
 * @param value Release mode; the release ring passes zero.
 */
void FieldSavePoint::unload(s32 value)
{
    FieldAnimatedActor::unload(value);
    pitching_model = 0;
    metal01_model = 0;
    metal00_model = 0;
}

/**
 * @brief Test the actor's flags.
 * @param actor Actor to test.
 * @param mask Flags to test.
 * @return One when any flag in the mask is set, otherwise zero.
 */
static inline u8 actor_test_flags(FieldAnimatedActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

/**
 * @brief Store a model's color modulation and recompute its combined color factor.
 * @param model Model to tint.
 * @param modulation Color modulation to store.
 */
static inline void set_model_color_modulation(LibColorModel* model, const LibVector4* modulation)
{
    copy_vector(&model->color_modulation, modulation);
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Animate the actor near the player: fade its two named models in while the player is close and out
 *        otherwise, spread them apart, bob the third model, play the approach sound once and record whether the
 *        player is near a save point.
 */
void FieldSavePoint::update()
{
    if (g_field_context_ref->context->state_flags.menu_open || field_event_skip_prompt_open(g_field_context_ref))
    {
        return;
    }

    if (!is_active())
    {
        if (motions_pending)
        {
            if (!FieldAnimatedActor::load_next_animations() && !actor_test_flags(this, ACTOR_FLAG_FLYING))
            {
                position.y = query_ground_height();
            }
            else
            {
                FieldMotionList* list = motion_list;
                list->loop_count = -1;
                list->callback = 0;
            }
        }

        FieldObject::update();
        return;
    }

    FieldAnimatedActor::update();

    if (!scene)
    {
        return;
    }

    FieldMotionNode* node = motion_list->current;

    if (node && node->animation)
    {
        lib_animation_apply_frame(node->animation, animation_frame, 0);
        animation_frame = animation_frame + field_frame_ticks();
    }

    bool near = false;
    FieldObject* player = g_field_context_ref->context->player;

    FieldDelta delta = field_delta(player->position, position);

    if (field_length(delta) < 90.0f)
    {
        near = true;
    }

    if (!metal00_model && scene)
    {
        metal00_model = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(scene), g_metal00_text));
    }

    if (!metal01_model && scene)
    {
        metal01_model = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(scene), g_metal01_text));
    }

    if (near)
    {
        if (metal_alpha < 1.0f)
        {
            metal_alpha += 0.075f * field_frame_ticks();
        }

        if (metal_spread < 30.0f)
        {
            metal_spread += 1.5f * field_frame_ticks();
        }
    }
    else
    {
        if (metal_alpha > 0.5f)
        {
            metal_alpha -= 0.075f * field_frame_ticks();
        }

        if (metal_spread > 0.0f)
        {
            metal_spread -= 1.5f * field_frame_ticks();
        }
    }

    if (metal00_model && metal01_model)
    {
        FieldVec4A vector(1.0f, 1.0f, 1.0f, metal_alpha);
        set_model_color_modulation(metal00_model, reinterpret_cast<const LibVector4*>(&vector));
        set_model_color_modulation(metal01_model, reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&metal00_model->translation);
        vector.y = -metal_spread - 5.0f;
        metal00_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&metal01_model->translation);
        vector.y = 5.0f + metal_spread;
        metal01_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
    }

    if (!pitching_model)
    {
        if (scene)
        {
            pitching_model = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(scene), g_dummy_pitching_text));
        }
    }
    else
    {
        if (near)
        {
            if (pitching_offset > -130.0f)
            {
                pitching_offset -= 8.0f * field_frame_ticks();

                if (pitching_offset < -130.0f)
                {
                    pitching_offset = -130.0f;
                }
            }
        }
        else if (pitching_offset < 0.0f)
        {
            pitching_offset += 8.0f * field_frame_ticks();

            if (pitching_offset > 0.0f)
            {
                pitching_offset = 0.0f;
            }
        }

        bob_phase += 0.0628318548f * field_frame_ticks();

        if (bob_phase > 6.2831855f)
        {
            bob_phase = 0.0f;
        }

        FieldVec4A pitching_position = *reinterpret_cast<const FieldVec4A*>(&pitching_model->translation);
        pitching_position.y = pitching_offset + (-10.0f + 10.0f * lib_sine_degree9(bob_phase));
        pitching_model->set_translation_vector(reinterpret_cast<const LibVector4*>(&pitching_position));
    }

    if (near && !approach_sound_played)
    {
        approach_sound_played = 1;
        resident_sound_play(g_sound, 0xB, 0, 0, 0x7F, 0x40, 0);
    }

    if (approach_sound_played && pitching_offset >= 0.0f)
    {
        approach_sound_played = false;
    }

    g_field_context_ref->context->near_save_point = near;
}

/** @brief Detach and destroy the renderer occluder, if there is one. */
void FieldOccluder::release_renderer_occluder()
{
    if (occluder != 0)
    {
        lib_object_detach_owner(occluder);
        occluder->destroy();
        occluder = 0;
    }
}

/**
 * @brief Create the node's occluder, place it and add it to the renderer's occluder list.
 * @param node Node receiving the occluder.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param one_sided Whether the occluder hides only what is behind its front face.
 */
static inline void create_occluder(FieldOccluder* node, const LibVector4* translation,
                                   const LibVector4* orientation, float half_width, float half_depth, u8 one_sided)
{
    node->occluder = new (89, g_fld_occluder_manager_cpp_name) LibOccluder;

    if (node->occluder != 0)
    {
        node->occluder->set_translation_vector(translation);
        node->occluder->set_orientation(orientation);
        node->occluder->half_width = half_width;
        node->occluder->half_depth = half_depth;
        node->occluder->one_sided = one_sided;
        lib_occluder_update_corners(node->occluder);
        static_cast<LibRenderer*>(g_renderer)->unk40d8.append_node(node->occluder, -1);
    }
}

/**
 * @brief Create the node's occluder and remember its placement.
 * @param id Id that release_by_id matches.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param one_sided Whether the occluder hides only what is behind its front face.
 */
void FieldOccluder::build_occluder(s32 id, const LibVector4* translation, const LibVector4* orientation, float half_width, float half_depth, u8 one_sided)
{
    create_occluder(this, translation, orientation, half_width, half_depth, one_sided);
    this->id = id;
    copy_vector(&this->translation, translation);
    copy_vector(&this->orientation, orientation);
    this->half_width = half_width;
    this->half_depth = half_depth;
    this->one_sided = one_sided;
}

/** @brief Rebuild every listed occluder's renderer occluder from its remembered placement. */
void FieldOccluderList::rebuild_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);
        create_occluder(current, &current->translation, &current->orientation, current->half_width,
                        current->half_depth, current->one_sided);
    }
}

/** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
void FieldOccluderList::release_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);

        if (current->occluder == 0)
        {
            continue;
        }

        lib_object_detach_owner(current->occluder);
        current->occluder->destroy();
        current->occluder = 0;
    }
}

/**
 * @brief Detach and release every listed occluder with the given id.
 * @param id Id to remove.
 */
void FieldOccluderList::release_by_id(s32 id)
{
    FieldOccluder* node;
    FieldOccluder* current = static_cast<FieldOccluder*>(list_head()->next);

    for (;;)
    {
        node = current;

        if (current == 0 || list_head() == current)
        {
            break;
        }

        current = current->get_next();

        if (id == node->id)
        {
            lib_object_detach_owner(node);
            node->release();
        }
    }
}

extern s16 g_auxiliary_base_keys[];

/**
 * @brief Pick the auxiliary file key of a field resource: the key after the resource's file is matched against an
 *        ascending list of base keys ended by -1, and the resource's auxiliary file offset is added.
 * @param resource_index Field resource descriptor index.
 * @param flag Nonzero to round down to the listed key below; zero to take the nearer of the two around it.
 * @return File key.
 */
s32 field_auxiliary_file_key(s32 resource_index, s32 flag)
{
    s16 key = g_field_resources[resource_index].file_key + 1;
    s16 result;
    s32 i;
    const s16* entry;

    i = 0;

    if (g_auxiliary_base_keys[0] != -1)
    {
        entry = g_auxiliary_base_keys;

        do
        {
            s32 value = key;

            if (value < *entry)
            {
                if (flag)
                {
                    if (i == 0)
                    {
                        result = g_auxiliary_base_keys[0];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                }
                else if (i == 0)
                {
                    result = g_auxiliary_base_keys[i];
                }
                else
                {
                    s16 above = g_auxiliary_base_keys[i] - value;
                    s16 below = value - g_auxiliary_base_keys[i - 1];

                    if (below < above)
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i];
                    }
                }

                break;
            }

            i++;
            entry++;
        } while (*entry != -1);
    }

    if (g_auxiliary_base_keys[i] == -1)
    {
        result = g_auxiliary_base_keys[i - 1];
    }

    return result + g_field_resources[resource_index].auxiliary_file_offset;
}
