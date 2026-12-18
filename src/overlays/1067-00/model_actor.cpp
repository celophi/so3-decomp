#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "main/resident_data.h"
#include "main/release_queue.h"
#include "overlays/lib/animation.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/model_actor.h"

void func_00226B90(void* object, u32 flags, s32 index, void* table);

/** @brief Do nothing. */
void FieldProxyActor::restore_visibility()
{
}

/**
 * @brief Hand the bound transform's parent on to the target while the current object has a model, then destroy the
 *        bound transform.
 * @param object Actor holding the bound transform at offset 0x80.
 */
static inline void field_release_bound(FieldProxyActor* object)
{
    LibTransform* bound = static_cast<LibTransform*>(object->transform);

    if (bound)
    {
        ResidentContextLoader* scene = g_field_context_ref->context->loader;

        if (scene)
        {
            FieldObject* current = scene->current_object;

            if (object->unk310 && current && current->scene)
            {
                object->unk310->parent_transform = bound->parent_transform;
            }
        }

        if (object->transform)
        {
            static_cast<LibTransform*>(object->transform)->destroy();
            object->transform = 0;
        }
    }
}

/** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
void FieldProxyActor::release()
{
    field_release_bound(this);
    FieldActor::release();
}

/**
 * @brief Apply flags to the bound target's scene entry.
 * @param flags Flags passed to the shared handler.
 */
void FieldProxyActor::set_draw_layers(u32 flags)
{
    if (!unk310 || !unk314)
    {
        return;
    }

    void* table = unk314;
    func_00226B90(this, flags, lib_find_entry_index(static_cast<const LibEntryManager*>(table), unk310), table);
}

/**
 * @brief Run the base handler, then hand on and destroy the bound object and clear the target.
 * @param value Release mode; the release ring passes zero.
 */
void FieldProxyActor::unload(s32 value)
{
    void* bound = transform;
    FieldActor::unload(value);
    transform = bound;
    field_release_bound(this);
    unk310 = 0;
    unk314 = 0;
    unk318 = 0;
}

/**
 * @brief Bind a named resident object and copy its transform.
 * @param name Object name.
 * @return One when found, zero otherwise.
 */
s32 FieldProxyActor::func_0024D1C0(const char* name)
{
    strncpy_guess(unk320, name, 0x10);
    FieldObject* current = g_field_context_ref->context->loader->current_object;
    unk314 = current->scene;
    unk318 = reinterpret_cast<FieldRoot26FF70*>(current)->unkD8->unk8c;
    LibTransform* target = static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320));

    if (!target)
    {
        return 0;
    }

    bind_transform(target);
    unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
    set_position(&unk2f0);
    rotation = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_rotation());
    scale = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_scale());
    return 1;
}

/**
 * @brief Show or hide one node through its hidden draw flag.
 * @param node Node to update.
 * @param enable Nonzero clears the flag, zero sets it.
 */
static inline void field_show_node(LibTransformOwner* node, u8 enable)
{
    if (enable)
    {
        node->draw_flags &= ~1;
    }
    else
    {
        node->draw_flags |= 1;
    }
}

/**
 * @brief Show or hide a scene node and all its children, skipping nodes whose entry is flagged.
 * @param node Node to update.
 * @param enable Nonzero clears the hidden draw flag, zero sets it.
 */
void FieldProxyActor::func_0024D2A0(LibTransform* node, u8 enable)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(unk314), node);

    if (!static_cast<LibEntryManager*>(unk314)->entries[index].unk00)
    {
        switch (node->type_id)
        {
            case 0x100:
                field_show_node(node, enable);
                break;

            case 0x500:
                field_show_node(static_cast<LibClass173990*>(node)->source, enable);
                break;
        }
    }

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D2A0(static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(unk314), index, i)), enable);
    }
}

/**
 * @brief Save the hidden state if asked, then show or hide the bound target.
 * @param enable Nonzero shows the target.
 * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
 */
void FieldProxyActor::set_visible(u8 enable, s32 update)
{
    if (update)
    {
        is_hidden = !enable;
    }

    if (unk310 && unk314)
    {
        func_0024D2A0(unk310, enable);
    }
}

/**
 * @brief Switch to state 3 with a new value, keeping the old state.
 * @param setting New value.
 * @param value Unused.
 */
void FieldProxyActor::set_motion_state(u8 setting, float value)
{
    previous_state = state;
    state = 3;
    unk334_0 = 0;
    state_value = setting;
}

/** @brief Apply the motion step, then move the bound transform to the actor's position, rotation and scale. */
void FieldProxyActor::apply_motion()
{
    reinterpret_cast<FieldVec4B&>(position) += displacement;
    reinterpret_cast<FieldVec4B&>(position) += correction;
    reinterpret_cast<FieldVec4B&>(displacement) =
        reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(previous_position);

    if (transform && unk310)
    {
        FieldVec4B translation;
        translation = reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(unk2f0);
        static_cast<LibTransform*>(transform)->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));

        LibTransform* offset_transform = unk310;
        reinterpret_cast<FieldVec4A&>(offset_transform->offset_rotation) = rotation;
        lib_rebuild_offset_transform(offset_transform);
        offset_transform->transform_dirty = 1;

        offset_transform = unk310;
        reinterpret_cast<FieldVec4A&>(offset_transform->offset_scale) = scale;
        lib_rebuild_offset_transform(offset_transform);
        offset_transform->transform_dirty = 1;
    }
}

/**
 * @brief Bind the named object of the current object's scene again and re-apply the stored color and visibility.
 * @return One when bound, zero when the current object has no scene.
 */
s32 FieldProxyActor::reload()
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (!current)
    {
        return 0;
    }

    void* scene = current->scene;

    if (!scene)
    {
        return 0;
    }

    unk314 = scene;
    FieldContext26FF70* shapes = reinterpret_cast<FieldRoot26FF70*>(current)->unkD8;

    if (!shapes)
    {
        return 0;
    }

    unk318 = shapes->unk8c;
    bind_transform(static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320)));
    func_0024DA50(unk310);
    apply_blend_mode((void*)blend_mode);
    set_visible(!is_hidden, 0);
    is_unloaded = 0;
    unload_pending = 0;
    return 1;
}

/**
 * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the shape
 *        list if there is none.
 * @param target Transform to follow.
 */
void FieldProxyActor::bind_transform(LibTransform* target)
{
    if (transform)
    {
        lib_object_detach_owner(static_cast<LibListObject*>(transform));
        resident_enqueue_object(g_resident_release_queues, transform);
    }

    unk310 = target;

    if (unk310)
    {
        transform = new (0) LibTransform;
        static_cast<LibTransform*>(transform)->copy_offset_transform_state(unk310);
        unk310->parent_transform = static_cast<LibTransform*>(transform);
        g_update_list->append_node(static_cast<LibTransform*>(transform), -1);
        LibVector4 translation;
        set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&static_cast<LibTransform*>(transform)->translation, &translation);
        LibTransform* bound = static_cast<LibTransform*>(transform);
        clear_vector(&bound->orientation);
        bound->orientation.w = 1.0f;
        LibVector4 scale;
        set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
        copy_vector(&static_cast<LibTransform*>(transform)->scale, &scale);

        if (!motion_track)
        {
            motion_track = new FieldActorMotionTrack;
        }
    }
}

/**
 * @brief Apply the actor's blend mode and color to one model.
 * @param object Actor holding the blend mode at 0x88 and the color at 0x50.
 * @param model Model to update.
 */
static inline void field_apply_color(FieldProxyActor* object, LibColorModel* model)
{
    model->set_blend_mode(object->blend_mode);
    copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&object->color));
    model->update_combined_color_factor();
}

/**
 * @brief Apply the actor's blend mode and color to a scene node and all its children, skipping nodes whose entry is
 *        flagged.
 * @param node Node to update.
 */
void FieldProxyActor::func_0024D8B0(LibTransform* node)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(unk314), node);

    if (!static_cast<LibEntryManager*>(unk314)->entries[index].unk00)
    {
        switch (node->type_id)
        {
            case 0x100:
                field_apply_color(this, static_cast<LibColorModel*>(static_cast<LibTransformOwner*>(node)));
                break;

            case 0x500:
            {
                LibObject1751A0* source = static_cast<LibClass173990*>(node)->source;

                if (source)
                {
                    field_apply_color(this, source);
                }

                break;
            }
        }
    }

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D8B0(static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(unk314), index, i)));
    }
}

/**
 * @brief Store a new value at offset 0x88 unless it is -1, then refresh the bound target.
 * @param arg New value, or -1 to keep the current one.
 */
void FieldProxyActor::apply_blend_mode(void* arg)
{
    if (arg != (void*)-1)
    {
        blend_mode = (u32)arg;
    }

    if (unk314 && unk310)
    {
        func_0024D8B0(unk310);
    }
}

// TODO: The game inlines this recursion twice into itself before it calls itself, which only auto-inlining to depth
// two reproduces.
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param node Node to pose.
 */
void FieldProxyActor::func_0024DA50(LibTransform* node)
{
    static_cast<LibAnimation*>(unk318)->set_target_skipped(node, 0);
    func_004B46E0(static_cast<LibAnimation*>(unk318), reinterpret_cast<LibAnimationTarget*>(node), unk31c, 0);
    static_cast<LibAnimation*>(unk318)->set_target_skipped(node, 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DA50(static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(unk314), index, i)));
    }
}
#pragma pop

// TODO: The game inlines this recursion three times before it calls itself, which only auto-inlining to depth three
// reproduces. It also needs optimization level 4, and I only got the last mask with the odd "& 1".
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
#pragma optimization_level 4
/**
 * @brief Skip a scene node and all its children in the actor's animation, or stop skipping them.
 * @param node Node to change.
 * @param stop Nonzero to skip the nodes.
 */
void FieldProxyActor::func_0024DC50(LibTransform* node, bool stop)
{
    bool enabled = !stop;
    s32 skipped = !enabled;
    static_cast<LibAnimation*>(unk318)->set_target_skipped(node, skipped & 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DC50(static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(unk314), index, i)), stop);
    }
}
#pragma pop

// TODO: The game calls the node walks above here instead of inlining them.
#pragma push
#pragma dont_inline on
/**
 * @brief Start or stop the actor's animation over a duration, then refresh its nodes unless it was started.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation.
 * @param duration Animation duration; a negative one also sets state bit 3.
 */
void set_animation_running(FieldProxyActor* actor, u8 enabled, float duration)
{
    actor->unk334_3 = 0;

    if (!actor->unk318)
    {
        return;
    }

    actor->unk31c = duration;
    actor->unk334_1 = enabled;
    actor->func_0024DC50(actor->unk310, !enabled);

    if (actor->unk334_1)
    {
        return;
    }

    if (duration < 0.0f)
    {
        actor->unk334_3 = 1;
    }

    actor->func_0024DA50(actor->unk310);
}
#pragma pop

/** @brief Test whether the actor follows its track vertically (flag 0x2 at offset 0x204). */
static inline u8 moves_vertically(const FieldProxyActor* actor)
{
    return (actor->actor_flags & 2) ? 1 : 0;
}

/** @brief Keep the current position as the previous one and clear the velocity through a copied constant. */
static inline void start_motion_step(FieldProxyActor* actor)
{
    actor->previous_position = actor->position;
    field_copy_vector(reinterpret_cast<FieldVec4B*>(&actor->correction), FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
}

/** @brief Step the actor's motion toward its target and apply it. */
void FieldProxyActor::step_motion()
{
    start_motion_step(this);
    FieldVec4B step(0.0f, 0.0f, 0.0f, 0.0f);

    switch (state)
    {
    case 3:
        if (unk334_0)
        {
            state = previous_state;
            return;
        }

        step.set(position);
        unk334_0 = motion_track->advance(&step, moves_vertically(this));

        if (unk334_0)
        {
            track_end_point(motion_track, step);

            step.w = 1.0f;
            step -= reinterpret_cast<FieldVec4B&>(position);

            if (!moves_vertically(this))
            {
                step.y = 0.0f;
            }

            float limit = field_vector_length(displacement);
            float length = field_vector_length(reinterpret_cast<FieldVec4A&>(step));

            if (limit < length && length > 1.0f)
            {
                lib_normalize_vector3(&step.x);
                unk334_0 = 0;
            }
            else
            {
                field_copy_vector(&step, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
                motion_track->clear();
            }
        }

        float seconds = g_frame_seconds;
        step *= 138.8889f * seconds;
        step.w = 1.0f;
        reinterpret_cast<FieldVec4B&>(velocity).set(step);

        if (state_value & 2)
        {
            apply_scaled_vector(&step, 0.25f);
        }

        reinterpret_cast<FieldVec4B&>(correction) = step - reinterpret_cast<FieldVec4B&>(displacement);
        break;
    }
}

/**
 * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has its
 *        entries and target.
 * @return True when all four are present.
 */
bool FieldProxyActor::is_active()
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (!current)
    {
        return false;
    }

    if (!current->scene)
    {
        return false;
    }

    if (!unk314)
    {
        return false;
    }

    if (!unk310)
    {
        return false;
    }

    return true;
}

// TODO: The game calls the node walks above here instead of inlining them.
#pragma push
#pragma dont_inline on
/** @brief Update as a plain object until a scene node is set, then as an actor, posing the node unless that is off. */
void FieldProxyActor::update()
{
    if (!unk310)
    {
        FieldObject::update();
        return;
    }

    if (!is_active())
    {
        FieldShapedObject::update();
        return;
    }

    FieldActor::update();

    if (unk334_1)
    {
        unk31c += g_frame_ticks;
    }

    if (!unk334_3)
    {
        func_0024DA50(unk310);
    }
}
#pragma pop

/** @brief Destroy the object. */
FieldProxyActor::~FieldProxyActor()
{
}

/** @brief Mark the actor type, clear the bound object, its name and state, and zero both vectors. */
FieldProxyActor::FieldProxyActor()
{
    set_type_bits(0x100);
    actor_flags |= 0x2;
    unk314 = 0;
    unk318 = 0;
    memset_guess(unk320, 0, sizeof(unk320));
    state = 0;
    previous_state = 0;
    unk334_0 = 0;
    unk31c = 0.0f;
    unk334_1 = 0;
    unk334_2 = 0;
    unk334_3 = 0;
    unk2f0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk300 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk310 = 0;
}
