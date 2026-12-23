#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"

/**
 * @brief Give the node back the parent of the actor's transform while the current object has a scene, then destroy the
 *        actor's transform.
 * @param object Actor holding the transform.
 */
static inline void field_release_bound(FieldProxyActor* object)
{
    LibTransform* bound = object->transform;

    if (bound)
    {
        FieldLoader* loader = g_field_context_ref->context->loader;

        if (loader)
        {
            FieldObject* current = loader->current_object;

            if (object->bound_node && current && current->scene)
            {
                object->bound_node->parent_transform = bound->parent_transform;
            }
        }

        if (object->transform)
        {
            object->transform->destroy();
            object->transform = 0;
        }
    }
}

void func_001FCE00(void);

void func_002074B0(void* receiver, void* child);

void func_0020E850(void* receiver, void* child);

s32 func_0020AA00(void* object, s32 value, s32 flags, s32 parameter);

extern void* D_001B64E4;

void func_00265A70(void* owner, void* value, s32 enabled);

extern void* D_001B6620;
extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_00206880(void* object);

void func_002B3010(void* context, u32 value);

void func_002C84A0(void* object);

void func_4F0EF0(void);

/** Partial receiver with an optional child pointer at offset 0x300. */
struct FieldOptionalChild300
{
    u8 unk00[0x88];
    s32 unk88;
    u8 unk8c[0x274];
    void* unk300;
};

/** Partial receiver with a child pointer at 0x80 and word at 0x88. */
struct FieldOptionalChild80
{
    u8 unk00[0x80];
    void* unk80;
    u32 unk84;
    s32 unk88;
};

/** Partial list element with a word key at offset 0x54. */
typedef struct FieldKeyListElement54
{
    FieldFlagListElement base;
    u8 unk50[4];
    u32 unk54;
} FieldKeyListElement54;

/** Partial list element with a word key at offset 0x270. */
typedef struct FieldKeyListElement270
{
    FieldFlagListElement base;
    u8 unk50[0x220];
    u32 unk270;
} FieldKeyListElement270;

/** Partial receiver with three independently observed scalar float fields. */
typedef struct FieldFloatPredicate180
{
    u8 unk00[0x180];
    float unk180;
    float unk184;
    float unk188;
} FieldFloatPredicate180;

static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key);

/**
 * @brief Find the first element whose signed key matches the supplied key.
 * @param object Receiver containing the circular list.
 * @param key Signed key to find.
 * @return The matching element, or null at the sentinel.
 */
static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldStateListElement3C*)node)->unk3c)
        {
            return (FieldStateListElement3C*)node;
        }
    }

    return 0;
}

/** Bits of FieldTreasureChest::unk5ac; the top byte is the message's sound type. */
enum
{
    CHEST_FLAG_NO_MESSAGE = 0x2,
    CHEST_FLAG_RUN_SCRIPT = 0x8,
    CHEST_FLAG_OPENED = 0x10,
    CHEST_FLAG_FOL = 0x20
};

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
#pragma auto_inline on
/**
 * @brief Test whether the chest has been opened.
 * @return True when the chest is flagged as opened or its opened event flag is set.
 */
bool FieldTreasureChest::is_opened()
{
    if (chest_flags & CHEST_FLAG_OPENED)
    {
        return true;
    }

    FieldRuntimeValues* section =
        (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
    s32 index = opened_flag;
    s32 result;

    if (index >= 0x800)
    {
        result = 0;
    }
    else
    {
        result = (section->event_flags[index / 8] & (1 << (index % 8))) != 0;
    }

    return result != 0;
}
#pragma pop

/**
 * @brief Run the grandparent handler, then reload the actor resource.
 * @return Zero when the grandparent handler fails, otherwise one.
 */
s32 FieldTreasureChest::reload()
{
    if (!FieldRigidBody::reload())
    {
        return 0;
    }

    load_resource(resource_key);
    return 1;
}

/**
 * @brief Run the base handler, then drop the lid and forget that it was shown open.
 * @param value Release mode; the release ring passes zero.
 */
void FieldTreasureChest::unload(s32 value)
{
    FieldNamedActor::unload(value);
    lid = 0;
    lid_shown_open = 0;
}

/** @brief Restore the base visibility, bind the shape channel's source again and keep the shape root's draw bytes. */
void FieldTreasureChest::restore_visibility()
{
    FieldShapedObject::restore_visibility();
    u8* group = *reinterpret_cast<u8**>(shape_channel);
    bind_source(transform, group + 0x30, group, 0.9f);
    saved_shape_mask_0 = shape_root->shape_masks[0];
    saved_shape_mask_1 = shape_root->shape_masks[1];
}

/**
 * @brief Scale every component of a vector.
 * @param v Vector to scale.
 * @param s Scale factor.
 * @return The scaled copy.
 */
static inline FieldVec4B scale_vector(const FieldVec4B& v, float s)
{
    FieldVec4B result;
    result.x = v.x * s;
    result.y = v.y * s;
    result.z = v.z * s;
    result.w = v.w * s;
    return result;
}

#define CHEST_LID_OPEN_ANGLE 1.6493361f

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
/** @brief Once the chest has been opened, show its lid open. */
void FieldTreasureChest::show_lid_open()
{
    if (is_opened() && !lid_shown_open)
    {
        FieldVec4B turn;
        FieldVec4B orientation;
        LibVector4 axis;

        axis.x = -1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        axis.w = CHEST_LID_OPEN_ANGLE;
        lib_quaternion_from_axis_angle(&turn, &axis);
        turn = scale_vector(multiply_rotations(turn, lid_closed_orientation), 0.5f);

        lib_quaternion_slerp_async(&orientation, &lid_closed_orientation, &turn, 1.0f);
        lid->set_orientation(reinterpret_cast<const LibVector4*>(&orientation));
        lid_shown_open = 1;
    }
}
#pragma pop

extern const char g_chest_lid_name[];

/**
 * @brief Run the base handler, then rebind the scene and find the lid.
 * @param other Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldTreasureChest::copy_from(void* other)
{
    if (!FieldShapedObject::copy_from(other))
    {
        return 0;
    }

    if (shape_channel)
    {
        bind_shape_transforms(shape_channel, scene);
    }

    lid = static_cast<LibOrientedTransform*>(lib_find_named_entry(scene, g_chest_lid_name));

    if (!lid)
    {
        return 0;
    }

    lid_closed_orientation = reinterpret_cast<const FieldVec4B&>(lid->orientation);
    show_lid_open();
    return 1;
}

/**
 * @brief Run the base handler, then find the lid and take its closed orientation.
 * @param key Passed to the base handler.
 * @return One when the base handler and the lookup succeed, otherwise zero.
 */
s32 FieldTreasureChest::load_resource(s32 key)
{
    if (!FieldActor::load_resource(key))
    {
        return 0;
    }

    lid = static_cast<LibOrientedTransform*>(lib_find_named_entry(scene, g_chest_lid_name));

    if (!lid)
    {
        return 0;
    }

    lid_closed_orientation = reinterpret_cast<const FieldVec4B&>(lid->orientation);
    show_lid_open();
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002034D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__18FieldTreasureChestFv);

void func_00203690(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Test whether a chest has a model and shape root and is not hidden.
 * @param actor Actor to test.
 * @return True when it does.
 */
static inline bool actor_has_model(const FieldTreasureChest* actor)
{
    if (!actor->transform || !actor->shape_root || actor->is_hidden)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether the actor can be used.
 * @return True when the base test passes, the chest has a model and shape root, and the lid exists.
 */
bool FieldTreasureChest::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    if (!actor_has_model(this))
    {
        return false;
    }

    return lid != 0;
}

void func_00203750(void)
{
    func_001FCE00();
}

/** @brief Run the base handler, then clear the break, blink and fade state. */
void FieldNamedActor::stop_motion()
{
    FieldRigidBody::stop_motion();
    breaking = 0;
    broken = 0;
    fading = 0;
    blinking = 0;
    lifetime_running = 0;
    break_stage = NAMED_ACTOR_INTACT;
    blink_time = 0;
}

/** @brief Run the base handler unless the actor is breaking or broken. */
void FieldNamedActor::resolve_collisions()
{
    u8 flags = breaking | broken;

    if (flags == 0)
    {
        FieldRigidBody::resolve_collisions();
    }
}

/**
 * @brief Run the shared update when either receiver flag is set.
 * @param object Receiver with the two flags at offset 0x590.
 */
void func_00203850(FieldBytePairOwner* object)
{
    u8 flags = object->unk590_0 | object->unk590_1;

    if (flags == 0) {
        func_002C84A0(object);
    }
}

/**
 * @brief Set or clear the asleep flag, running the wake script when the actor wakes.
 * @param value New flag value.
 */
void FieldNamedActor::set_asleep(u8 value)
{
    if (asleep && !value)
    {
        run_wake_script();
    }

    asleep = value;
}

s32 func_00203900(void* object)
{
    return 0;
}

s32 func_00203910(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5, void* arg6, s32* output)
{
    *output = 0;
    return 0;
}

/**
 * @brief Clear bit six of the receiver's flag word at offset 0x204.
 * @param object Receiver whose flag is cleared.
 */
void func_00203920(FieldWordFlags204* object)
{
    object->unk204 &= ~0x40;
}

void func_00203940(void* object)
{
}

bool func_00203950(const void* object)
{
    const FieldFloatPredicate180* state = (const FieldFloatPredicate180*)object;
    return state->unk180 != 0.0f || state->unk184 != 0.0f || state->unk188 != 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002039F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203A00);

/** @brief Start the interpolation from the current position and mark it running. */
void FieldTransformMotion::start_interpolation()
{
    track->rebuild(&current_position.x, 0);
    interpolating = 1;
}

bool func_00203BE0(const FieldByteFlags81* object)
{
    return object->unk81_0 != 0;
}

/**
 * @brief Move a value a frame-scaled fraction of the way toward a target.
 * @param target Value to reach.
 * @param value Value to move.
 * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
 * @param speed Step scale.
 * @return True when the value moved and has not reached the target yet.
 */
bool FieldTransformMotion::approach_value(float target, float* value, float threshold, float speed)
{
    float divisor;

    if (g_field_context_ref->context->script->event_active)
    {
        divisor = 10.0f;
    }
    else
    {
        divisor = 5.0f;
    }

    float delta = target - *value;

    if (delta == 0.0f)
    {
        return false;
    }

    float step = speed * (delta / divisor) * field_frame_ticks();
    float size = ee_abs(step);

    if (size < speed * (threshold / divisor) * field_frame_ticks())
    {
        *value = target;
        return false;
    }

    *value = *value + step;
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00203DD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204120);

FieldTransformMotion::~FieldTransformMotion()
{
    delete track;
    track = 0;
    delete commands;
    commands = 0;
}

FieldMotionCommandList::~FieldMotionCommandList()
{
}

/** @brief Release interpolation storage, then destroy the inherited list. */
FieldCameraMotionTrack::~FieldCameraMotionTrack()
{
    release_timing();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__22FieldSingleBlockLoaderFv);

s32 func_00204470(void* object)
{
    return 2;
}

void func_00204480(FieldRecordQueue* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord1C* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_00204550(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00204AD0);

/**
 * @brief Initialize the receiver and update its shared context value.
 * @param object Receiver containing the value at offset 0x3C.
 */
void func_00205090(void* object)
{
    func_00206880(object);
    func_002B3010(D_001B64B0->context->unk2c, *(u32*)((u8*)object + 0x3C));
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002050D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205480);

FieldRecord1C* func_00205620(FieldRecord1C* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

/**
 * @brief Release the requests of every loader in the manager's list.
 */
void FieldLoaderManager::release_all_requests()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldRangeLoader*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldLoaderManager::update()
{
    update_nodes();

    if (finished_callback != 0)
    {
        bool finished = true;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

        for (;;)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldRangeLoader*>(node)->request_state < 5)
            {
                finished = false;
            }
        }

        if (finished)
        {
            finished_callback->on_notify(0);
            finished_callback = 0;
        }
    }
}

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 */
void FieldLoaderManager::retire_loaders()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        loader->release_requests();
        loader->request_state = FIELD_REQUEST_IDLE;
        lib_object_detach_owner(loader);
        g_field_context_ref->context->loader_list->append_node(loader, -1);
    }
}

/**
 * @brief Ask the loader with a key to remove itself.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 */
void remove_loader_by_key(void* manager, u32 key, u32 unused)
{
    FieldRangeLoader* loader = static_cast<FieldLoaderManager*>(manager)->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

u8 func_002058A0(FieldContext34* object, s32 key)
{
    FieldStateListElement3C* found = find_state_element(object, key);

    if (found == 0)
    {
        return 0xFE;
    }

    return found->unk15;
}

FieldStateListElement3C* func_002058F0(FieldContext34* object, s32 key, s32 unused)
{
    return find_state_element(object, key);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__28FieldHeapSceneResourceLoaderFv);

s32 func_002059A0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002059B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__16FieldRangeLoaderFv);

/** @brief Destroy the loader manager. */
FieldLoaderManager::~FieldLoaderManager()
{
}

s32 func_00205BD0(void* object)
{
    return 3;
}

void func_00205BE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205C10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00205F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206030);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002064D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206880);

void FieldClass16C970::func_slot0c(void* arg)
{
    unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__16FieldClass16C940Fv);

/**
 * @brief Allocate a buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::allocate_loader_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            lib_settle_c_heap();
            result = lib_allocate_highest(size, 0x40);
        }
        else
        {
            result = lib_memalign(0x80, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206A90);

void* func_00206AA0(void* object)
{
    return (u8*)object + 0x120;
}

/** @brief Remove every object from the list. */
FieldTransformList::~FieldTransformList()
{
    LibListNode* current;
    LibListNode* node = reinterpret_cast<LibListNode*>(LibUpdateList::sentinel.next);

    for (;;)
    {
        current = node;

        if (node == 0 || reinterpret_cast<LibListNode*>(&(LibUpdateList::sentinel)) == node)
        {
            break;
        }

        node = node->next;
        remove_node(current);
    }
}

/**
 * @brief Copy the shared vector, set the receiver's float limit, and update it.
 * @param object Receiver whose vector and limit fields are updated.
 */
void func_00206B70(void* object)
{
    unsigned __int128* vector = (unsigned __int128*)((u8*)D_001B64B0->context->unk14 + 0x250);
    *(unsigned __int128*)((u8*)object + 0x120) = *vector;
    *(float*)((u8*)object + 0x12C) = 100000.0f;
    func_4F0EF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206BC0);

void func_00206BD0(void* object)
{
}

void func_00206BE0(void* object)
{
}

/**
 * @brief Run the base handler.
 * @param other Other object.
 * @return Status result.
 */
s32 FieldActor::copy_from(void* other)
{
    return FieldShapedObject::copy_from(other);
}

/** @brief Give the node back its parent transform, destroy the actor's transform, then run the base. */
void FieldProxyActor::release()
{
    field_release_bound(this);
    FieldActor::release();
}

void set_entry_draw_layers(void* object, u32 flags, s32 index, void* scene);

/**
 * @brief Put the node and its descendants in a draw layer.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 */
void FieldProxyActor::set_draw_layers(u32 flags)
{
    if (!bound_node || !node_scene)
    {
        return;
    }

    void* entries = node_scene;
    set_entry_draw_layers(this, flags, lib_find_entry_index(static_cast<const LibEntryManager*>(entries), bound_node), entries);
}


/**
 * @brief Run the base handler, then give the node back its parent, destroy the actor's transform and unbind the node.
 * @param value Release mode; the release ring passes zero.
 */
void FieldProxyActor::unload(s32 value)
{
    LibTransform* bound = transform;
    FieldActor::unload(value);
    transform = bound;
    field_release_bound(this);
    bound_node = 0;
    node_scene = 0;
    node_animation = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00206FC0);

/**
 * @brief Preserve the prior state, select state three, and update the adjacent flags.
 * @param object Receiver whose state and flags are updated.
 * @param value Value whose low byte is stored at offset 0x323.
 */
void func_00207020(FieldStateBytes321* object, u32 value)
{
    object->unk322 = object->unk321;
    object->unk321 = 3;
    object->unk324_0 = 0;
    object->unk323 = value;
}

/** @brief Apply the motion step, then move the bound transform to the actor's position, rotation and scale. */
void FieldProxyActor::apply_motion()
{
    reinterpret_cast<FieldVec4B&>(position) += displacement;
    reinterpret_cast<FieldVec4B&>(position) += correction;
    reinterpret_cast<FieldVec4B&>(displacement) =
        reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(previous_position);

    if (transform && bound_node)
    {
        FieldVec4B translation;
        translation = reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(node_origin);
        transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));

        LibTransform* offset_transform = bound_node;
        reinterpret_cast<FieldVec4A&>(offset_transform->offset_rotation) = rotation;
        lib_rebuild_offset_transform(offset_transform);
        offset_transform->transform_dirty = 1;

        offset_transform = bound_node;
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

    LibScene* scene = current->scene;

    if (!scene)
    {
        return 0;
    }

    node_scene = scene;
    FieldMapAnimationList* shapes = static_cast<FieldMapObject*>(current)->animations;

    if (!shapes)
    {
        return 0;
    }

    node_animation = shapes->animation;
    bind_transform(static_cast<LibTransform*>(lib_find_named_entry(node_scene, node_name)));
    pose_node_tree(bound_node);
    apply_blend_mode((void*)blend_mode);
    set_visible(!is_hidden, 0);
    is_unloaded = 0;
    unload_pending = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002074B0);

/** Store a supplied word unless it is the sentinel, then update the child. */
void func_002075F0(void* object, s32 value)
{
    FieldOptionalChild300* state = (FieldOptionalChild300*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk300 != 0)
    {
        func_002074B0(object, state->unk300);
    }
}

#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param node Node to pose.
 */
void FieldProxyActor::pose_node_tree(LibTransform* node)
{
    node_animation->set_target_skipped(node, 0);
    lib_animation_apply_target(node_animation, reinterpret_cast<LibAnimationTarget*>(node), animation_time, 0);
    node_animation->set_target_skipped(node, 1);
    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        pose_node_tree(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)));
    }
}
#pragma pop

#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
#pragma optimization_level 4
/**
 * @brief Skip a scene node and all its children in the actor's animation, or stop skipping them.
 * @param node Node to change.
 * @param stop Nonzero to skip the nodes.
 */
void FieldProxyActor::set_node_tree_skipped(LibTransform* node, bool stop)
{
    bool enabled = !stop;
    s32 skipped = !enabled;
    node_animation->set_target_skipped(node, skipped & 1);
    s32 index = lib_find_entry_index(node_scene, node);
    s32 count = lib_get_entry_child_count(node_scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_node_tree_skipped(static_cast<LibTransform*>(lib_get_entry_child(node_scene, index, i)), stop);
    }
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207A60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207AE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00207D10);

/** @brief Destroy the object. */
FieldProxyActor::~FieldProxyActor()
{
}

/** @brief Start flying, with no node bound and the motion and animation stopped. */
FieldProxyActor::FieldProxyActor()
{
    set_type_bits(FIELD_TYPE_PROXY);
    actor_flags |= ACTOR_FLAG_FLYING;
    node_scene = 0;
    node_animation = 0;
    memset(node_name, 0, sizeof(node_name));
    state = 0;
    previous_state = 0;
    track_finished = 0;
    animation_time = 0.0f;
    animation_running = 0;
    shown_on_map = 0;
    node_origin = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__16FieldSoundObjectFv);

void func_00207FE0(FieldFlagElement6D* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk6d_1 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208200);

void func_002082E0(FieldFlagElement69* object)
{
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
    object->unk69_1 = 0;
}

/**
 * @brief Set up a scene-entry sound: its id, sound and play values, and the emitter or the name of the scene entry
 * to play it from.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param emitter Emitter to play from, or zero to look up the named entry.
 * @param name Name of the scene entry, 16 characters, or null for none.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param low Value passed as the low half of the play request.
 * @param value Value passed with the play request.
 */
void setup_scene_entry_sound(FieldSceneEntrySound* object, u32 id, u32 emitter, const void* name, u32 sound, u32 volume, u32 low,
                   u32 value)
{
    object->id = id;
    object->sound = sound;
    object->volume = volume;
    object->play_low = low;
    object->play_value = value;

    if (name != 0)
    {
        memcpy(object->entry_name, name, sizeof(object->entry_name));
    }
    else
    {
        memset(object->entry_name, 0, sizeof(object->entry_name));
    }

    object->entry_name_end = 0;
    object->emitter = reinterpret_cast<void*>(emitter);
    object->unk69_0 = 1;
}

/** @brief Move to the point of the segment nearest the camera's focus, at most 300 units from the camera. */
void FieldSegmentSound::update()
{
    const FieldVec4A* point;
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion& eye = camera->motion;
    FieldTransformMotion& focus = camera->focus;
    point = &eye.current_position;
    const FieldVec4A* target = &focus.current_position;
    FieldVec4A offset;
    FieldVec4A closest;
    FieldVec4A axis;
    FieldVec4A from_start;
    FieldVec4A from_end;
    offset.x = target->x - point->x;
    offset.y = target->y - point->y;
    offset.z = target->z - point->z;
    offset.w = target->w;
    FieldVec4A length;
    FieldVec4A dot;
    FieldVec4A end_dot;
    vu0_length_xyz(&length, &offset);
    float distance = length.x;

    if (distance < 300.0f)
    {
        point = target;
    }
    else
    {
        vu0_add_scaled_xyz(&offset, &offset, point, 300.0f / distance);
    }

    vu0_project_on_segment(&segment[0], &segment[1], point);
    vu0_store_segment_projection(&closest, &axis, &from_start, &from_end);
    vu0_dot_xyz(&dot, &axis, &from_start);

    if (dot.x < 0.0f)
    {
        closest = reinterpret_cast<const FieldVec4A&>(segment[0]);
    }
    else
    {
        vu0_dot_xyz(&end_dot, &axis, &from_end);

        if (end_dot.x > 0.0f)
        {
            closest = reinterpret_cast<const FieldVec4A&>(segment[1]);
        }
    }

    closest.w = 1.0f;
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(&closest));
    transform.update_transform_matrix();
    FieldSound::update();
}

void func_002085D0(FieldFlagVectorElement* object, u32 value14,
    const unsigned __int128* value280, const unsigned __int128* value290,
    u32 value18, s32 value28, s32 value2c, s32 value30)
{
    object->base.unk28 = value28;
    object->base.unk2c = value2c;
    object->base.unk30 = value30;
    object->base.unk14 = value14;
    object->base.unk18 = value18;
    object->unk280 = *value280;
    object->unk290 = *value290;
}

/**
 * @brief Place the sound object's transform and store its operand words.
 * @param value14 Word stored at offset 0x14.
 * @param position Position passed to the embedded transform.
 * @param value18 Word stored at offset 0x18.
 * @param value28 Word stored at offset 0x28.
 * @param value2c Word stored at offset 0x2C.
 * @param value30 Word stored at offset 0x30.
 */
void FieldPlacedSound::place_sound(u32 value14, const FieldVec4A* position, u32 value18, u32 value28, u32 value2c, u32 value30)
{
    transform.set_translation_vector(reinterpret_cast<const LibVector4*>(position));
    volume = value28;
    play_low = value2c;
    play_value = value30;
    id = value14;
    sound = value18;
}

enum
{
    SOUND_BANK_UPLOADED = 1,
    SOUND_UPLOAD_SELECTOR = 7,
    VOICE_TIMEOUT_FRAMES = 1800
};

/** Bank kind in the top byte of a sound number, and the number in the bank below it. */
enum FieldSoundNumberBits
{
    SOUND_BANK_SHIFT = 24,
    SOUND_BANK_MASK = 0xFF000000,
    SOUND_NUMBER_MASK = 0xFFFFFF
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", start_playback__17FieldEmitterSoundFv);

/** @brief Detach the sound from its emitter, then stop and release it or suspend it. */
void FieldEmitterSound::stop_or_suspend()
{
    if (emitter != 0)
    {
        resident_sound_iclear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(emitter));
        emitter = 0;
    }

    if (keep_on_stop == 0)
    {
        stopping = 1;
    }
    else
    {
        suspended = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", update__10FieldSoundFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208B70);

/**
 * @brief Start the sound at its volume scaled by the sound volume setting.
 * @return False when the sound can't be played yet, otherwise true.
 */
bool FieldSound::start_playback()
{
    s32 level = this->volume;
    s32 volume = level * field_name_section()->sound_volume / 100;

    if (sound & SOUND_BANK_MASK)
    {
        s32 kind;
        s32 number;
        u8* data;

        if (!find_sound_data(&kind, &number, &data))
        {
            return 0;
        }

        if (kind == SOUND_BANK_UPLOADED)
        {
            if (g_field_context_ref->context->sounds->is_uploading())
            {
                return 0;
            }

            handle = resident_sound_play(g_sound, number, SOUND_UPLOAD_SELECTOR, play_value, volume, pan, play_low);
        }
        else
        {
            handle = resident_sound_play_data(g_sound, data, play_value, volume, pan, play_low, 0);
        }
    }
    else
    {
        handle = resident_sound_play(g_sound, sound, 0, play_value, volume, pan, play_low);
    }

    return 1;
}

void func_00208E70(FieldFlagListElement* object, u32 value14, u32 value18,
    s32 value28, s32 value34, s32 value2c, s32 value30)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk28 = value28;
    object->unk34 = value34;
    object->unk2c = value2c;
    object->unk30 = value30;
}

/** @brief Resume every suspended sound. */
void FieldSoundList::resume_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldSound*>(node)->resume();
    }
}

void func_00208EF0(FieldFlagListElement* object)
{
    object->unk4c_2 = 0;
    object->unk24 = -3;
}

void func_00208F20(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_2 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00208F60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", request_music__14FieldSoundListFii);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", apply_text_music_cues__14FieldSoundListFiUi);

s32 func_002091E0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        s32 nonnegative = ((FieldFlagListElement*)node)->unk24 > -1;

        if (nonnegative)
        {
            return 1;
        }
    }

    return 0;
}

void func_00209230(FieldContext58* object, u32 key)
{
    enum
    {
        FIELD_LIST_FLAG_1 = 0x2,
        FIELD_LIST_FLAG_3 = 0x8
    };
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (element->unk1c & FIELD_LIST_FLAG_1)
        {
            if (key == ((FieldKeyListElement54*)element)->unk54)
            {
                element->unk4c_0 = 1;
            }
        }
        else if (element->unk1c & FIELD_LIST_FLAG_3)
        {
            if (key == ((FieldKeyListElement270*)element)->unk270)
            {
                element->unk4c_0 = 1;
            }
        }
    }
}

void func_002092C0(FieldContext58* object)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        ((FieldFlagListElement*)node)->unk4c_0 = 1;
    }
}

/**
 * @brief Test the state byte of the receiver's attached object.
 * @param object Field-context object to inspect.
 * @return One when the attachment exists and its byte at +0x15 is 5.
 */
s32 func_00209300(ResidentContextSounds* object)
{
    ResidentContextAttachment* attachment = object->music_loader;

    if (attachment == 0)
    {
        return 0;
    }

    if (attachment->unk15 == 5)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Stop the music if it's playing, then ask the music loader to remove itself and forget it.
 */
void FieldSoundList::stop_music()
{
    release_music_loader();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_002093C0);

FieldRecord18* func_002096A0(FieldRecord18* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
}

void func_00209720(FieldRecordQueue18* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord18* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_002097F0(FieldContext58* object, void* value, s32 unused)
{
    object->unk1d0 = object->unk1cc;
    object->unk1cc = value;
    object->unk1ec = 1;
}

s32 func_00209810(const FieldContext58* object, s8 index)
{
    const FieldContext58Entry* entry = &object->unkb0[index];

    if (entry->unk16_2 != 0)
    {
        return 1;
    }

    if (entry->unk16_0 != 0)
    {
        return 2;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209B60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_00209CA0);

FieldFlagListElement* func_00209E40(FieldContext58* object, u32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (node == 0 || &object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldFlagListElement*)node)->unk14)
        {
            return (FieldFlagListElement*)node;
        }
    }

    return 0;
}

/** @brief Resume every sound, reading each link before the call. */
void FieldSoundList::restart_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->resume();
    }
}

/** @brief Stop every sound, or suspend the ones that ask to be kept, reading each link before the call. */
void FieldSoundList::stop_or_suspend_sounds()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (current == 0)
        {
            break;
        }

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldSound*>(current)->stop_or_suspend();
    }
}

void func_00209F50(FieldFlagListElement* object)
{
    if (object->unk4c_4 == 0)
    {
        object->unk4c_0 = 1;
    }
    else
    {
        object->unk4c_2 = 1;
    }
}

void func_00209FA0(FieldContext58* object, u32 key, u32 value38, u32 value44, u32 value3c, u32 value40)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        FieldFlagListElement* element = (FieldFlagListElement*)node;

        if (key == element->unk14)
        {
            element->unk38 = value38;
            element->unk44 = value44;
            element->unk3c = value3c;
            element->unk40 = value40;
            element->unk4c_1 = 1;
            element->unk48 = 5;
            break;
        }
    }
}

/**
 * @brief Stop the sound with an id.
 * @param list Field sound list.
 * @param id Sound id.
 * @param mode Stop mode.
 */
void stop_sound_by_id(FieldSoundList* list, s32 id, u32 mode)
{
    FieldListLinks* node = list->list_head();

    for (;;)
    {
        node = node->next;

        if (list->list_head() == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (id == sound->id)
        {
            resident_sound_stop(g_sound, sound->handle, mode);
            break;
        }
    }
}

/**
 * @brief Start moving the music level toward a target.
 * @param object Field sound list.
 * @param target Level to reach.
 * @param duration Requested duration; raised to at least one, and lengthened when the rate would pass 2000.
 */
void move_level(FieldSoundList* object, float target, float duration)
{
    float rate = target - object->music_level;

    rate = ee_abs(rate);

    if (duration < 1.0f)
    {
        duration = 1.0f;
    }

    rate /= duration;

    if (rate > 2000.0f)
    {
        duration *= rate / 2000.0f;
    }

    object->music_level_duration = duration;
    object->music_level_target = target;
    object->music_level_rate = (target - object->music_level) / duration;
}

/**
 * @brief Give the object the next order after the last listed object with the same key, then append it.
 * @param object Object to append.
 * @param kind List kind, or DEFAULT_NODE_KIND to use the node's virtual kind.
 */
void FieldSoundList::append_node(void* object, s32 kind)
{
    FieldSound* added = static_cast<FieldSound*>(object);
    float last = -1.0f;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        FieldSound* sound = static_cast<FieldSound*>(node);

        if (sound->sound == added->sound && sound->handle <= -1 && !(sound->delay <= last))
        {
            last = sound->delay;
        }
    }

    if (last != -1.0f)
    {
        added->delay = last + 1.0f;
    }

    LibUpdateList::append_node(object, kind);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020A170);

s32 func_0020A9D0(const FieldSource1BC* object, s32 value)
{
    return func_0020AA00((void*)object, object->unk1bc, 0, value);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AA00);

/** @brief Delete the listed sounds, release the music loader and free the upload buffer. */
FieldSoundList::~FieldSoundList()
{
    release_nodes();
    release_music_loader();

    if (upload_data)
    {
        delete[] upload_data;
        upload_data = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020AD50);

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the object through its base chain. */
FieldSceneEntrySound::~FieldSceneEntrySound()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__17FieldSegmentSoundFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B120);

void func_0020B1A0(FieldInitializedListElement* object)
{
    object->unk50 = &object->unk60;
    object->base.unk4c_2 = 0;
    object->base.unk24 = -3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B1D0);

#pragma push
#pragma inline_depth(7)
/** @brief Destroy the object through its base chain. */
inline FieldScriptPlacedSound::~FieldScriptPlacedSound()
{
}
#pragma pop

s32 func_0020B400(void* object)
{
    return 2;
}

void func_0020B410(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B440);

void func_0020B680(FieldRecordQueue18* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020B860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020BD00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020BF90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C0B0);

void func_0020C120(FieldRecordQueue18* object)
{
    object->unk34.bits.bit0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C2E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", __dt__25FieldDelayedDisplaySwitchFv);

s32 func_0020C480(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020C930);

void* func_0020CBC0(const FieldContext08Target* object)
{
    return object->unk7c;
}

FieldContext08Target* func_0020CBD0(const FieldContext08* object)
{
    return object->unkdc;
}

FieldContext08* func_0020CBE0(const FieldContextRef* ref)
{
    return ref->context->unk08;
}

void func_0020CBF0(FieldVectorProduct560* object, const unsigned __int128* source)
{
    object->unk560 = *source;
    vu0_multiply_xyzw(&object->unk580, &object->unk560, &object->unk570);
}

u16 func_0020CC20(const FieldObjectFlags* object)
{
    return object->unk6e;
}

void func_0020CC30(FieldVector* out, const FieldVector* left, const FieldVector* right)
{
    vu0_multiply_xyzw(out, left, right);
}

void func_0020CC50(unsigned __int128* out, const unsigned __int128* source)
{
    *out = *source;
}

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param object Actor.
 * @param color_factor Colour factor to set.
 */
static inline void apply_color_factor(FieldNamedActor* object, const void* color_factor)
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (object->transform != 0 && current != 0 && current->scene != 0)
    {
        object->set_base_color_factor(object->transform, color_factor);
    }
}

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActor::set_models_color_factor(const void* color_factor)
{
    apply_color_factor(this, color_factor);
}

void wake_body(void* object);

/** @brief When it wakes neighbours, wake the linked actors instead, or run the base handler when it has none. */
void FieldNamedActor::wake_nearby_bodies()
{
    if (wakes_neighbours)
    {
        bool found = false;

        for (s32 i = 0; i < NAMED_ACTOR_LINK_COUNT; i++)
        {
            if (linked_actors[i] != 0)
            {
                found = true;
                wake_body(linked_actors[i]);
            }
        }

        if (!found)
        {
            FieldRigidBody::wake_nearby_bodies();
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", finish_breaking__15FieldNamedActorFv);

/**
 * @brief Give the actor a break flag: break it at once when the flag is already set, otherwise put it back intact.
 * @param object Named actor.
 * @param break_flag Runtime flag recording the break, -1 for none, or -2 to keep the current one.
 */
void set_break_flag(void* object, s32 break_flag)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (break_flag != -2)
    {
        actor->break_flag = break_flag;
    }

    if (actor->break_flag != -1)
    {
        if (test_script_flag(g_field_context_ref->context->script, actor->break_flag))
        {
            break_named_actor(actor, 1);
        }
        else
        {
            actor->break_stage = NAMED_ACTOR_INTACT;
            actor->break_timer = 0.0f;
            actor->start_color_fade(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
        }

        actor->settings |= NAMED_ACTOR_HAS_BREAK_FLAG;
    }
    else
    {
        actor->settings &= ~NAMED_ACTOR_HAS_BREAK_FLAG;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020CF70);

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
/** @brief Start a fresh lighting task that turns the lighting off. */
void FieldNamedActor::turn_lighting_off()
{
    if (lighting_task != 0)
    {
        lighting_task->cancelled = 1;
    }

    lighting_task = new FieldLightingTask;
    lighting_task->attach(this, 0, transform, &saved_mesh_flag);
    g_update_list->append_node(lighting_task, -1);
    lighting_on = 0;

    if (g_shared_camera_image != 0)
    {
        g_shared_camera_image->release_reference();
    }
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
/** @brief Unless the actor fades when it breaks, start a fresh lighting task that turns the lighting on. */
void FieldNamedActor::turn_lighting_on()
{
    if (settings & NAMED_ACTOR_FADE_ON_BREAK)
    {
        return;
    }

    if (lighting_task != 0)
    {
        lighting_task->cancelled = 1;
    }

    lighting_task = new FieldLightingTask;
    lighting_task->attach(this, 1, transform, &saved_mesh_flag);
    g_update_list->append_node(lighting_task, -1);
    lighting_on = 1;

    if (g_shared_camera_image != 0)
    {
        g_shared_camera_image->acquire_image_reference();
    }
}
#pragma pop

/** @brief Run the actor's wake script, when it has one. */
void FieldNamedActor::run_wake_script()
{
    if (wake_script != 0)
    {
        g_field_context_ref->context->script
            ->select_packet(wake_script, (object_id << 16) | 0x203);
    }
}

void func_0020D3E0(void* unused, void* value)
{
    if (D_001B64E4 != 0)
    {
        func_00265A70(D_001B64E4, value, 1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D410);

/**
 * @brief Out of the water, shake the camera for a hard enough impact, then run the base handler.
 * @param position Impact point, passed to the base handler.
 * @param impulse Impact impulse.
 */
void FieldNamedActor::on_impact(const FieldVec4A* position, const FieldVec4A* impulse)
{
    if (!in_water)
    {
        FieldVec4A length;

        vu0_length_xyz(&length, impulse);

        if (!(length.x < 300000.0f))
        {
            float strength = 3.3333333e-6f * length.x;

            if (!(strength <= 5.0f))
            {
                strength = 5.0f;
            }

            start_camera_shake(g_field_context_ref->context->script, strength, 12.0f, 5.0f, 1.5f);
        }

        FieldNamedActorBase::on_impact(position, impulse);
    }
}

/**
 * @brief Fade the actor's colour from its current one.
 * @param duration Fade time.
 * @param target_color Colour the fade ends at.
 * @param end_blend_mode Blend mode set when the fade ends, or -1 to keep the current one.
 */
void FieldNamedActor::start_color_fade_copy(float duration, const FieldVec4A& target_color, s32 end_blend_mode)
{
    start_color_fade(duration, target_color, end_blend_mode);
}

/**
 * @brief Run the base unload, then clear the breaking bit and unk58c and detach the lighting task.
 * @param value Release mode; the release ring passes zero.
 */
void FieldNamedActor::unload(s32 value)
{
    FieldRigidBody::unload(value);
    breaking = 0;
    unk58c = 0;

    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020D810);

static const float BROKEN_ACTOR_LIFT = 100000.0f;

/**
 * @brief Break the actor: at once, lifting it away, or by starting the 40-frame break fade unless it is already
 *        breaking.
 * @param object Named actor.
 * @param flags Bit 0 breaks the actor at once.
 */
void break_named_actor(FieldRigidBody* object, u32 flags)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (flags & 1)
    {
        actor->break_stage = NAMED_ACTOR_BROKEN;
        actor->break_timer = 0.0f;
        actor->lifetime = 0.0f;
        actor->start_color_fade(0.0f, FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f), -1);
        actor->position.y += BROKEN_ACTOR_LIFT;
    }
    else
    {
        if (actor->breaking || actor->broken)
        {
            return;
        }

        actor->break_stage = NAMED_ACTOR_EXPIRING;
        actor->break_timer = 40.0f;
        actor->start_break_fade(40.0f);
        actor->turn_lighting_on();
    }

    actor->lifetime = 0.0f;
    actor->breaking = 1;
    actor->broken = 1;
    actor->apply_blend_mode((void*)1);

    FieldShapeDescriptor* pair = actor->shape_root;

    if (pair != 0)
    {
        pair->shape_masks[0] = 0;
        pair->shape_masks[1] = 0;
    }
}

void func_0020DC30(void* object, FieldBytePair* pair, s8 first, s8 second)
{
    if (pair != 0)
    {
        pair->unk08 = first;
        pair->unk09 = second;
    }
}

void func_0020DC50(FieldBytePairOwner* object)
{
    object->unk590_0 = 1;
    object->unk590_1 = 1;
    object->unk58d = 4;
    object->unk570 = 40.0f;
    FieldBytePair* pair = object->unk448;

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }

    func_0020D240(object);
    func_0020D810(object, 70.0f);
}

/** @brief When active, run the base motion update, or while breaking, cancel the displacement. */
void FieldNamedActor::step_motion()
{
    if (is_active())
    {
        u8 flags = breaking | broken;

        if (flags == 0)
        {
            FieldRigidBody::step_motion();
        }
        else
        {
            reinterpret_cast<FieldVec4B&>(correction) =
                FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f) - reinterpret_cast<const FieldVec4B&>(displacement);
        }
    }
}

/**
 * @brief Test two nonzero words and the cleared bit-five flag at offset 0x8C.
 * @param object Receiver to inspect.
 * @return One when both words are nonzero and the flag is clear, otherwise zero.
 */
s32 func_0020DDA0(const FieldWordFlags8C* object)
{
    if (object->unk80 == 0 || object->unk448 == 0 || object->unk8c_5 != 0)
    {
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020DDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", find_first_model_node__FPvPv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020E850);

/** Store a non-sentinel word and update the receiver's optional child. */
void func_0020EA40(void* object, s32 value)
{
    FieldOptionalChild80* state = (FieldOptionalChild80*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk80 != 0)
    {
        func_0020E850(object, state->unk80);
    }
}

/**
 * @brief Run reset_to_initial_pose, keeping the actor broken only when asked and its break flag is set.
 * @param keep_broken Bit 0 keeps a recorded break.
 */
void FieldNamedActor::reset_keeping_break(u8 keep_broken)
{
    u32 flags = settings;

    settings = flags & ~NAMED_ACTOR_HAS_BREAK_FLAG;

    if ((keep_broken & 1) && break_flag != -1 && test_script_flag(g_field_context_ref->context->script, break_flag))
    {
        settings = flags;
    }

    reset_to_initial_pose(1);
    settings = flags;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EB10);

/**
 * @brief Take the transform owner's position and rotation until the initial pose is saved; run the base handler,
 * add the shapes to the current object's shape channel, then save the initial pose once.
 * @param transform_owner Transform owner.
 * @param root Root shape owner.
 * @param shape_data Shape data.
 * @param body_friction Friction other bodies meet against this one.
 */
void FieldNamedActor::bind_source(void* transform_owner, void* root, void* shape_data, float body_friction)
{
    if (!initial_pose_saved)
    {
        position = static_cast<FieldObject*>(transform_owner)->position;
        rotation = static_cast<FieldObject*>(transform_owner)->rotation;
    }

    FieldRigidBody::bind_source(transform_owner, root, shape_data, body_friction);
    reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel)
        ->add_transform_attachment(shape_root);

    if (!initial_pose_saved)
    {
        initial_position = position;
        initial_rotation = rotation;
        initial_pose_saved = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020EF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F180);

/**
 * @brief Get the actor's bounding sphere in world space.
 * @return Sphere centre, with the radius in w.
 */
FieldVec4B FieldNamedActor::world_bounding_sphere()
{
    if (!this->transform->matrix_ready)
    {
        this->transform->update_transform_matrix();
    }

    LibTransform* transform = this->transform;
    FieldVec4B sphere;
    sphere.x = transform->base_transform.m[0][3];
    sphere.y = transform->base_transform.m[1][3];
    sphere.z = transform->base_transform.m[2][3];
    sphere.w = 1.0f;
    sphere += shape_root->bounding_sphere;
    sphere.w = shape_root->bounding_sphere.w;
    return sphere;
}

/** @brief Start intact with no settings, scripts, break flag, lighting task or linked actors, and no lifetime limit. */
FieldNamedActor::FieldNamedActor()
{
    stop_motion();
    lifetime = -1.0f;
    settings = 0;
    break_script = 0;
    wake_script = 0;
    unk58c = 0;
    saved_mesh_flag = 0;
    lighting_on = 0;
    saved_model_flag = 0;
    model_flag_cleared = 0;
    held_by_linked_actors = 0;
    awake_draw_flag = 0;
    initial_pose_saved = 0;
    break_flag = -1;
    lighting_task = 0;
    memset(linked_actors, 0, sizeof(linked_actors));
    type_flags |= FIELD_TYPE_NAMED_ACTOR;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F600);

/**
 * @brief Conditionally set flag bit five according to whether the supplied value is zero.
 * @param object Receiver whose flag byte is updated.
 * @param value Zero to set the flag, or a nonzero value to clear it.
 * @param update Nonzero to update the flag, or zero to preserve it.
 */
void func_0020F6D0(FieldByteFlags8C* object, u32 value, u32 update)
{
    if (update != 0)
    {
        object->unk8c_5 = !value;
    }
}

/**
 * @brief Copy an aligned 16-byte value when the source is present.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy, or null to preserve the destination.
 */
void func_0020F710(FieldAlignedValue20* object, const unsigned __int128* source)
{
    if (source != 0)
    {
        object->unk20 = *source;
    }
}

/**
 * @brief Set bit one of the pointed-to receiver's flag byte at offset 0x2C.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020F730(FieldFlags2COwner* object)
{
    object->unk04->unk2c_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020F840);

/**
 * @brief Set bit zero of the pointed-to receiver's flag byte at offset 0x7AF.
 * @param object Owner of the receiver whose flag is set.
 */
void func_0020FAC0(FieldFlags7AFOwner* object)
{
    object->unk04->unk7af_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FCF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FE70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FF40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00202FB0", func_0020FFE0);
