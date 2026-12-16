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

extern "C" {

void func_00226B90(void* object, u32 flags, s32 index, void* table);

/** @brief Do nothing. */
void FieldClass1535B0::func_00204210()
{
}

/**
 * @brief Hand the bound transform's parent on to the target while the current object has a model, then destroy the
 *        bound transform.
 * @param object Actor holding the bound transform at offset 0x80.
 */
static inline void field_release_bound(FieldClass1535B0* object)
{
    LibTransform* bound = static_cast<LibTransform*>(object->unk80);

    if (bound)
    {
        ResidentContext08* scene = g_field_context_ref->context->unk08;

        if (scene)
        {
            FieldClass150F90* current = scene->current_object;

            if (object->unk310 && current && current->unk7c)
            {
                object->unk310->parent_transform = bound->parent_transform;
            }
        }

        if (object->unk80)
        {
            static_cast<LibTransform*>(object->unk80)->destroy();
            object->unk80 = 0;
        }
    }
}

/** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
void FieldClass1535B0::func_001DD7B0()
{
    field_release_bound(this);
    FieldClass152430::func_001DD7B0();
}

/**
 * @brief Apply flags to the bound target's scene entry.
 * @param flags Flags passed to the shared handler.
 */
void FieldClass1535B0::func_00226C10(u32 flags)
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
void FieldClass1535B0::func_00204E40(s32 value)
{
    void* bound = unk80;
    FieldClass152430::func_00204E40(value);
    unk80 = bound;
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
s32 FieldClass1535B0::func_0024D1C0(const char* name)
{
    strncpy_guess(unk320, name, 0x10);
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;
    unk314 = current->unk7c;
    unk318 = reinterpret_cast<FieldRoot26FF70*>(current)->unkD8->unk8c;
    LibTransform* target = static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320));

    if (!target)
    {
        return 0;
    }

    func_0024D730(target);
    unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
    func_00205710(&unk2f0);
    unk30 = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_rotation());
    unk40 = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_scale());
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
 * @param object Actor owning the scene.
 * @param node Node to update.
 * @param enable Nonzero clears the hidden draw flag, zero sets it.
 */
void func_0024D2A0(FieldClass1535B0* object, LibTransform* node, u8 enable)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);

    if (!static_cast<LibEntryManager*>(object->unk314)->entries[index].unk00)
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

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D2A0(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)), enable);
    }
}

/**
 * @brief Save the hidden state if asked, then show or hide the bound target.
 * @param enable Nonzero shows the target.
 * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
 */
void FieldClass1535B0::func_00204370(u8 enable, s32 update)
{
    if (update)
    {
        unk8c_5 = !enable;
    }

    if (unk310 && unk314)
    {
        func_0024D2A0(this, unk310, enable);
    }
}

/**
 * @brief Switch to state 3 with a new value, keeping the old state.
 * @param setting New value.
 * @param value Unused.
 */
void FieldClass1535B0::func_002039B0(u8 setting, float value)
{
    previous_state = state;
    state = 3;
    unk334_0 = 0;
    state_value = setting;
}

/** @brief Apply the motion step, then move the bound transform to the actor's position, rotation and scale. */
void FieldClass1535B0::func_001DE3B0()
{
    reinterpret_cast<FieldVec4B&>(unk20) += unk180;
    reinterpret_cast<FieldVec4B&>(unk20) += unk190;
    reinterpret_cast<FieldVec4B&>(unk180) =
        reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk170);

    if (unk80 && unk310)
    {
        FieldVec4B translation;
        translation = reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk2f0);
        static_cast<LibTransform*>(unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));

        LibTransform* transform = unk310;
        reinterpret_cast<FieldVec4A&>(transform->offset_rotation) = unk30;
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;

        transform = unk310;
        reinterpret_cast<FieldVec4A&>(transform->offset_scale) = unk40;
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
    }
}

/**
 * @brief Bind the named object of the current object's scene again and re-apply the stored color and visibility.
 * @return One when bound, zero when the current object has no scene.
 */
s32 FieldClass1535B0::func_00205140()
{
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

    if (!current)
    {
        return 0;
    }

    void* scene = current->unk7c;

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
    func_0024D730(static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320)));
    func_0024DA50(this, unk310);
    func_00204EC0((void*)unk88);
    func_00204370(!unk8c_5, 0);
    unk8c_0 = 0;
    unk8c_1 = 0;
    return 1;
}

/**
 * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the shape
 *        list if there is none.
 * @param target Transform to follow.
 */
void FieldClass1535B0::func_0024D730(LibTransform* target)
{
    if (unk80)
    {
        lib_object_detach_owner(static_cast<LibListObject*>(unk80));
        resident_enqueue_object(g_resident_release_queues, unk80);
    }

    unk310 = target;

    if (unk310)
    {
        unk80 = new (0) LibTransform;
        static_cast<LibTransform*>(unk80)->copy_offset_transform_state(unk310);
        unk310->parent_transform = static_cast<LibTransform*>(unk80);
        g_update_list->append_node(static_cast<LibTransform*>(unk80), -1);
        LibVector4 translation;
        set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&static_cast<LibTransform*>(unk80)->translation, &translation);
        LibTransform* bound = static_cast<LibTransform*>(unk80);
        clear_vector(&bound->orientation);
        bound->orientation.w = 1.0f;
        LibVector4 scale;
        set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
        copy_vector(&static_cast<LibTransform*>(unk80)->scale, &scale);

        if (!unk144)
        {
            unk144 = new FieldClass15B890;
        }
    }
}

/**
 * @brief Apply the actor's blend mode and color to one model.
 * @param object Actor holding the blend mode at 0x88 and the color at 0x50.
 * @param model Model to update.
 */
static inline void field_apply_color(FieldClass1535B0* object, LibColorModel* model)
{
    model->set_blend_mode(object->unk88);
    copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&object->unk50));
    model->update_combined_color_factor();
}

/**
 * @brief Apply the actor's blend mode and color to a scene node and all its children, skipping nodes whose entry is
 *        flagged.
 * @param object Actor owning the scene.
 * @param node Node to update.
 */
void func_0024D8B0(FieldClass1535B0* object, LibTransform* node)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);

    if (!static_cast<LibEntryManager*>(object->unk314)->entries[index].unk00)
    {
        switch (node->type_id)
        {
            case 0x100:
                field_apply_color(object, static_cast<LibColorModel*>(static_cast<LibTransformOwner*>(node)));
                break;

            case 0x500:
            {
                LibObject1751A0* source = static_cast<LibClass173990*>(node)->source;

                if (source)
                {
                    field_apply_color(object, source);
                }

                break;
            }
        }
    }

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D8B0(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)));
    }
}

/**
 * @brief Store a new value at offset 0x88 unless it is -1, then refresh the bound target.
 * @param arg New value, or -1 to keep the current one.
 */
void FieldClass1535B0::func_00204EC0(void* arg)
{
    if (arg != (void*)-1)
    {
        unk88 = (u32)arg;
    }

    if (unk314 && unk310)
    {
        func_0024D8B0(this, unk310);
    }
}
}

// TODO: The game inlines this recursion twice into itself before it calls itself, which only auto-inlining to depth
// two reproduces.
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param object Actor holding the animation at 0x318 and the frame at 0x31C.
 * @param node Node to pose.
 */
void func_0024DA50(FieldClass1535B0* object, LibTransform* node)
{
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, 0);
    func_004B46E0(static_cast<LibAnimation*>(object->unk318), reinterpret_cast<LibAnimationTarget*>(node), object->unk31c, 0);
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DA50(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)));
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
 * @param object Actor holding the animation at 0x318.
 * @param node Node to change.
 * @param stop Nonzero to skip the nodes.
 */
void func_0024DC50(FieldClass1535B0* object, LibTransform* node, bool stop)
{
    bool enabled = !stop;
    s32 skipped = !enabled;
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, skipped & 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DC50(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)), stop);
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
void func_0024DE80(FieldClass1535B0* actor, u8 enabled, float duration)
{
    actor->unk334_3 = 0;

    if (!actor->unk318)
    {
        return;
    }

    actor->unk31c = duration;
    actor->unk334_1 = enabled;
    func_0024DC50(actor, actor->unk310, !enabled);

    if (actor->unk334_1)
    {
        return;
    }

    if (duration < 0.0f)
    {
        actor->unk334_3 = 1;
    }

    func_0024DA50(actor, actor->unk310);
}
#pragma pop

/** @brief Test whether the actor follows its track vertically (flag 0x2 at offset 0x204). */
static inline u8 moves_vertically(const FieldClass1535B0* actor)
{
    return (actor->unk204 & 2) ? 1 : 0;
}

/** @brief Keep the current position as the previous one and clear the velocity through a copied constant. */
static inline void start_motion_step(FieldClass1535B0* actor)
{
    actor->unk170 = actor->unk20;
    field_copy_vector(reinterpret_cast<FieldVec4B*>(&actor->unk190), FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
}

/** @brief Step the actor's motion toward its target and apply it. */
void FieldClass1535B0::func_001DE3D0()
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

        step.set(unk20);
        unk334_0 = unk144->func_002DD5F0(&step, moves_vertically(this));

        if (unk334_0)
        {
            track_end_point(unk144, step);

            step.w = 1.0f;
            step -= reinterpret_cast<FieldVec4B&>(unk20);

            if (!moves_vertically(this))
            {
                step.y = 0.0f;
            }

            float limit = field_vector_length(unk180);
            float length = field_vector_length(reinterpret_cast<FieldVec4A&>(step));

            if (limit < length && length > 1.0f)
            {
                lib_normalize_vector3(&step.x);
                unk334_0 = 0;
            }
            else
            {
                field_copy_vector(&step, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
                unk144->func_002DDA70();
            }
        }

        float seconds = g_frame_seconds;
        step *= 138.8889f * seconds;
        step.w = 1.0f;
        reinterpret_cast<FieldVec4B&>(unk1c0).set(step);

        if (state_value & 2)
        {
            func_00227740(this, &step, 0.25f);
        }

        reinterpret_cast<FieldVec4B&>(unk190) = step - reinterpret_cast<FieldVec4B&>(unk180);
        break;
    }
}

/**
 * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has its
 *        entries and target.
 * @return True when all four are present.
 */
bool FieldClass1535B0::func_00204420()
{
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

    if (!current)
    {
        return false;
    }

    if (!current->unk7c)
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
void FieldClass1535B0::update()
{
    if (!unk310)
    {
        FieldClass150F90::update();
        return;
    }

    if (!func_00204420())
    {
        FieldClass151510::update();
        return;
    }

    FieldClass152430::update();

    if (unk334_1)
    {
        unk31c += g_frame_ticks;
    }

    if (!unk334_3)
    {
        func_0024DA50(this, unk310);
    }
}
#pragma pop

/** @brief Destroy the object. */
FieldClass1535B0::~FieldClass1535B0()
{
}

/** @brief Mark the actor type, clear the bound object, its name and state, and zero both vectors. */
FieldClass1535B0::FieldClass1535B0()
{
    set_type_bits(0x100);
    unk204 |= 0x2;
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
