#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/actor_commands.h"

/** Bits of FieldSetActorFeaturesCommand::features; those in ACTOR_FEATURE_ACTOR_FLAGS are actor_flags bits. */
enum FieldActorFeatures
{
    ACTOR_FEATURE_VISIBLE = 0x1,
    ACTOR_FEATURE_PROXY_ANIMATION = 0x40,
    ACTOR_FEATURE_MOTION_FLAG_200 = 0x80,
    ACTOR_FEATURE_MODELS_VISIBLE = 0x400,
    ACTOR_FEATURE_IGNORE_PLAYER = 0x4000,
    ACTOR_FEATURE_LOAD_RANGE_SCALE = 0x8000,
    ACTOR_FEATURE_TRANSFORM_LOCKED = 0x10000,
    ACTOR_FEATURE_ACTOR_FLAGS = 0xFF9E003E
};

/** One key of FieldAppendTrackKeysCommand's records: the key, then the three vectors the track node holds. */
typedef struct FieldTrackKeyRecord
{
    float key;
    float first[3];
    float second[3];
    float third[3];
} FieldTrackKeyRecord;

/** FieldSetRightFootCommand as its execute sees it. */
typedef struct FieldSetRightFootCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 foot;
} FieldSetRightFootCommandView;

/** FieldSetLeftFootCommand as its execute sees it. */
typedef struct FieldSetLeftFootCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 foot;
} FieldSetLeftFootCommandView;

/** FieldSelectMotionSetCommand as its execute sees it. */
typedef struct FieldSelectMotionSetCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    s32 motion_set;
} FieldSelectMotionSetCommandView;

/** FieldSetFaceCellCommand as its execute sees it. */
typedef struct FieldSetFaceCellCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 cell;
} FieldSetFaceCellCommandView;

/** FieldFadeLightIntensityCommand as its execute sees it. */
typedef struct FieldFadeLightIntensityCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    float target_intensity;
    float duration;
} FieldFadeLightIntensityCommandView;

/** FieldWaitColorFadeCommand and FieldWaitLandingCommand as their executes see them. */
typedef struct FieldWaitFlagCommandView
{
    s32 wait_color_fade();

    s32 wait_landing();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
} FieldWaitFlagCommandView;

/** FieldJumpCommand as its execute sees it. */
typedef struct FieldJumpCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    float heading;
    float fall_speed;
    float forward_speed;
} FieldJumpCommandView;

/** FieldSelectModelNodeCommand and FieldQueueIdleAnimationCommand as their executes see them. */
typedef struct FieldActorKeyCommandView
{
    s32 select_node();

    s32 queue_idle();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 key;
} FieldActorKeyCommandView;

/** FieldSetBreakFlagCommand as its execute sees it. */
typedef struct FieldSetBreakFlagCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    s32 break_flag;
} FieldSetBreakFlagCommandView;

/** FieldSetTrackRepeatModeCommand as its execute sees it. */
typedef struct FieldSetTrackRepeatModeCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u8 repeat_mode;
} FieldSetTrackRepeatModeCommandView;

/** FieldMoveFaceCoordinatesCommand as its execute sees it. */
typedef struct FieldMoveFaceCoordinatesCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    float second_x;
    float second_y;
    float first_x;
    float first_y;
    float frames;
} FieldMoveFaceCoordinatesCommandView;

/** FieldLookAtCommand as its execute sees it. */
typedef struct FieldLookAtCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 packed;
    float reach;
    float turn_rate;
    float gesture_rate;
} FieldLookAtCommandView;

/** FieldChangeSoundCommand and FieldStopSoundCommand as their executes see them. */
typedef struct FieldSoundIdCommandView
{
    s32 change_sound();

    s32 stop_sound();

    u8 unk00[0x1C];
    s32 id;
    u32 first;
    u32 second;
    u32 third;
} FieldSoundIdCommandView;

/** FieldFollowObjectCommand as its execute sees it. */
typedef struct FieldFollowObjectCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    s32 key;
    u8 offset[16];
} FieldFollowObjectCommandView;

/** FieldCloseNearbyDoorCommand, FieldWaitDoorCommand and FieldDriveNearestDoorCommand as their executes
 * see them. */
typedef struct FieldDoorCommandView
{
    s32 close_door();

    s32 wait_door();

    s32 drive_door();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 value;
} FieldDoorCommandView;

/** Partial scene entry with a flag word at offset 0x6A. */
struct FieldNamedEntry22B850
{
    u8 unk00[0x6A];
    u16 flags;
};

FieldEnableSceneEntryCommand::~FieldEnableSceneEntryCommand()
{
}

/**
 * @brief Set or clear bit 0 of the named scene entry's flags.
 * @return One once the actor's scene is usable, zero while it is not.
 */
s32 FieldEnableSceneEntryCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    LibEntryManager* scene = static_cast<LibEntryManager*>(actor->scene);

    if (scene != 0 && (actor->is_hidden ? false : true))
    {
        FieldNamedEntry22B850* entry = static_cast<FieldNamedEntry22B850*>(lib_find_named_entry(scene, (const char*)entry_name));

        if (entry != 0)
        {
            if (enable)
            {
                entry->flags &= ~1;
            }
            else
            {
                entry->flags |= 1;
            }
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Pass the command's stored word to its owning actor.
 * @return Always one.
 */
s32 FieldSetLightMaskCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    list->actor->set_light_mask(mask);
    return 1;
}

/**
 * @brief Pass the command's stored float to its owning actor.
 * @return Always one.
 */
s32 FieldStoreFloatCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    func_002040E0(list->actor, value);
    return 1;
}

/** FieldSetDrawLayersCommand as its execute sees it. */
struct FieldSetDrawLayersCommandView
{
    /**
     * @brief Set the actor's draw layers.
     * @return Always one.
     */
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    u32 layers;
};

/**
 * @brief Set the actor's draw layers.
 * @return Always one.
 */
s32 FieldSetDrawLayersCommandView::execute()
{
    owner->actor->set_draw_layers(layers);
    return 1;
}

/**
 * @brief Make the actor's model node with the key current.
 * @return Always one.
 */
s32 FieldActorKeyCommandView::select_node()
{
    select_model_node(static_cast<FieldCharacterActor*>(owner->actor), key);
    return 1;
}

/** @brief Delete the object unless the list took it. */
FieldHandToUpdateListCommand::~FieldHandToUpdateListCommand()
{
    if (!appended)
    {
        delete object;
        object = 0;
    }
}

/**
 * @brief Append the object to the actor's update list.
 * @return One once appended, zero while the actor has no list.
 */
s32 FieldHandToUpdateListCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldUpdateList* nodes = static_cast<FieldAnimatedActor*>(list->actor)->idle_commands;

    if (nodes != 0)
    {
        nodes->append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
        appended = 1;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply each byte whose mask bit is set and whose target exists.
 * @return Always one.
 */
s32 FieldPackedBytesCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;
    FieldFaceCells* part = actor->face;

    if ((mask & 1) && blend != 0)
    {
        blend->eye_row = values;
    }

    if ((mask & 2) && part != 0)
    {
        part->row = values >> 8;
    }

    if ((mask & 4) && blend != 0)
    {
        blend->set_mode_and_rates(0.0f, (u8)(values >> 16), EYE_MODE_MANUAL);
    }

    if ((mask & 8) && part != 0)
    {
        part->expression = values >> 24;
    }

    return 1;
}

/**
 * @brief Pass the word to the named actor's set_break_flag.
 * @return Always one.
 */
s32 FieldSetBreakFlagCommandView::execute()
{
    set_break_flag(owner->actor, break_flag);
    return 1;
}

/**
 * @brief Restore the selected transform parts.
 * @return Always one.
 */
s32 FieldRestoreTransformCommand::execute()
{
    (static_cast<FieldActorCommandList*>(owner)->actor)->restore_saved_transform(mask);
    return 1;
}

/**
 * @brief Store the cell on the actor's eye blend and show it on the blend's child sheet when the sheet has that many
 * cells.
 * @return Always one.
 */
s32 FieldSetFaceCellCommandView::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(owner->actor)->eye_blend;
    FieldCellTarget* child;

    if (blend != 0)
    {
        blend->value = cell;
        child = blend->child;

        if (child != 0 && blend->value < *child->limit)
        {
            child->cell = blend->value;
        }
    }

    return 1;
}

/**
 * @brief Move the actor's eye blend coordinates toward the command's goals.
 * @return Always one.
 */
s32 FieldMoveFaceCoordinatesCommandView::execute()
{
    FieldFaceBlendState* blend = static_cast<FieldCharacterActor*>(owner->actor)->eye_blend;

    if (blend != 0)
    {
        blend->move_coordinates(second_x, second_y, first_x, first_y, frames);
    }

    return 1;
}

/**
 * @brief Look up the keyed object and attach the actor to it.
 * @return Always one.
 */
s32 FieldAttachActorCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldObject* parent;

    if (key == 0xFFFFFFFF)
    {
        parent = 0;
    }
    else
    {
        parent = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key & 0x7FFFFFFF, 0xFFFFFFFF);
    }

    s32 keep_offset = (key & 0x80000000) != 0;
    actor->attach_to_parent(parent, name[0] ? name : 0, 0, keep_offset);
    return 1;
}

/**
 * @brief Store the word in the actor at offset 0x580.
 * @return Always one.
 */
s32 FieldSetRightFootCommandView::execute()
{
    static_cast<FieldCharacterActor*>(owner->actor)->right_foot = reinterpret_cast<void*>(foot);
    return 1;
}

/**
 * @brief Store the word in the actor at offset 0x57C.
 * @return Always one.
 */
s32 FieldSetLeftFootCommandView::execute()
{
    static_cast<FieldCharacterActor*>(owner->actor)->left_foot = reinterpret_cast<void*>(foot);
    return 1;
}

/**
 * @brief Queue the actor's idle animation.
 * @return Always one.
 */
s32 FieldActorKeyCommandView::queue_idle()
{
    queue_idle_animation(static_cast<FieldAnimatedActor*>(owner->actor));
    return 1;
}

/**
 * @brief Wait until the actor stops turning, then start its reaction.
 * @return Zero while waiting or when the reaction does not start, otherwise one.
 */
s32 FieldWaitThenReactCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (actor->is_turning())
    {
        list->delay = 1.0f;
        return 0;
    }

    if (!start_selected_reaction(actor))
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Update the sound entry with the command's id from its three words.
 * @return Always one.
 */
s32 FieldSoundIdCommandView::change_sound()
{
    change_sound_by_id(g_field_context_ref->context->sounds, id, first, 0x40,
                  second, third);
    return 1;
}

/**
 * @brief Update the sound entry with the command's id from its first word.
 * @return Always one.
 */
s32 FieldSoundIdCommandView::stop_sound()
{
    stop_sound_by_id(g_field_context_ref->context->sounds, id, first);
    return 1;
}

#pragma push
#pragma inline_bottom_up on
#pragma inline_depth(8)
/**
 * @brief Start the command's sound on the owning actor: a positioned sound for map actors, otherwise a sound that
 * follows the actor, named by the command unless the actor is a plain one.
 * @return Always one.
 */
s32 FieldPlaySoundCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (actor->type_flags & FIELD_TYPE_TRACK)
    {
        FieldTrackActorSound* placed = new (0) FieldTrackActorSound;

        if (!placed)
        {
            return 1;
        }

        placed->place_sound(this->id, &actor->position, sound, volume, play_low, play_value);
        placed->object_id = actor->object_id;
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(placed, -1);
    }
    else if (actor->type_flags & FIELD_TYPE_PROXY)
    {
        FieldSoundObject* object_sound = new (0) FieldSoundObject;

        if (!object_sound)
        {
            return 1;
        }

        setup_object_sound(reinterpret_cast<FieldEntrySoundView*>(object_sound), this->id, reinterpret_cast<const FieldSoundSourceView*>(actor), 0,
                      sound, volume, play_low, play_value);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(object_sound, -1);
    }
    else
    {
        FieldActorCommandSound* named = new FieldActorCommandSound;

        if (!named)
        {
            return 1;
        }

        setup_object_sound(reinterpret_cast<FieldEntrySoundView*>(named), this->id, reinterpret_cast<const FieldSoundSourceView*>(actor), name,
                      sound, volume, play_low, play_value);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(named, -1);
    }

    return 1;
}
#pragma pop

/**
 * @brief Set the owning actor's blend mode and rates when it has a blend state.
 * @return Always one.
 */
s32 FieldSetEyeBlendModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldFaceBlendState* blend = actor->eye_blend;

    if (blend != 0)
    {
        blend->set_mode_and_rates(rate, target, mode);
    }

    return 1;
}

/** Object the actor keeps in a numbered slot, with its vtable pointer after 0x14 bytes of data. */
class FieldSlotObject22C730
{
public:
    u8 unk00[0x14];

    /**
     * @brief Apply the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    virtual void func_slot08(float first, float second);
};

/**
 * @brief Pass the two scalars to the actor's object in the numbered slot, or check the actor when the slot is empty.
 * @return One when the slot had an object, otherwise the actor's check.
 */
s32 FieldSetFaceMorphCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);
    FieldSlotObject22C730* slot;

    u32 index = this->slot;

    if (index < 5)
    {
        index -= 1;
        slot = static_cast<FieldSlotObject22C730*>(actor->mouth_morphs[index]);
    }
    else
    {
        index -= 5;
        slot = static_cast<FieldSlotObject22C730*>(actor->expression_morphs[index]);
    }

    if (!slot)
    {
        return !!actor->is_active();
    }

    slot->func_slot08(goal_weight, frames);
    return 1;
}

/**
 * @brief Follow the object with the key, offset by the command's data, or release the follow for a negative key.
 * @return Zero while the actor has nothing to follow with, otherwise one.
 */
s32 FieldFollowObjectCommandView::execute()
{
    FieldActorCommandList* list = owner;
    FieldLightActor* actor = static_cast<FieldLightActor*>(list->actor);
    FieldObject* node;

    if (key < 0)
    {
        node = 0;
    }
    else
    {
        node = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, (u32)-1);
    }

    if (!light_look_at_object(actor, node, offset))
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Set the attached actor's float at once or over the duration.
 * @return Always one.
 */
s32 FieldFadeLightIntensityCommandView::execute()
{
    set_light_intensity(reinterpret_cast<FieldFloatState28F00*>(owner->actor), target_intensity, duration);
    return 1;
}

/**
 * @brief Apply the flag and the push.
 * @return Always one.
 */
s32 FieldHoldBodyCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->set_asleep(hold);
    actor->held = hold;

    if (!hold)
    {
        add_scaled_direction(actor, &direction, amount);
    }

    return 1;
}

void run_wake_script(void* object);

/** Partial object with its active bit in the byte at offset 0x4B5. */
struct FieldObject22C920
{
    /**
     * @brief Set the active bit, calling run_wake_script first when it is being cleared.
     * @param value New active bit in bit 0.
     */
    void set_asleep_and_run_wake_script(u32 value);

    u8 unk00[0x4B5];
    u8 asleep : 1;
    u8 unk4b5_1_7 : 7;
};

/**
 * @brief Set the active bit, calling run_wake_script first when it is being cleared.
 * @param value New active bit in bit 0.
 */
void FieldObject22C920::set_asleep_and_run_wake_script(u32 value)
{
    if (asleep && value == 0)
    {
        run_wake_script(this);
    }

    asleep = value;
}

/**
 * @brief Reset the motion through slot 37 when bit 1 is set, otherwise through func_0024A750.
 * @return Always one.
 */
s32 FieldBreakNamedActorCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (flags & 2)
    {
        actor->reset_to_initial_pose(0);
    }
    else
    {
        break_named_actor(actor, flags);
    }

    return 1;
}

/**
 * @brief Select the actor's motion set, or its shared one for -1.
 * @return Always one.
 */
s32 FieldSelectMotionSetCommandView::execute()
{
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(owner->actor);
    s32 value = motion_set;

    if (value == -1)
    {
        value = actor->shared_motion_set;
    }

    actor->motion_set = value;
    return 1;
}

/**
 * @brief Apply the packed index, mode and flags and the three floats to the actor's look-at helper.
 * @return Always one.
 */
s32 FieldLookAtCommandView::execute()
{
    FieldLookAtState* look_at = static_cast<FieldLookAtState*>(static_cast<FieldCharacterActor*>(owner->actor)->look_at);
    u32 packed;
    s32 index;

    if (look_at == 0)
    {
        return 1;
    }

    packed = this->packed;
    index = packed & 0xFFFF;

    if (index == 0xFFFF)
    {
        index = -1;
    }

    look_at->apply_look_at_settings(index, (packed >> 16) & 0xFF, packed >> 24, reach, turn_rate, gesture_rate);
    return 1;
}

/** Partial object a renderable link points at. */
struct FieldLinkTarget22CA90
{
    u8 unk00[0x8D];
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
};

/** Partial circular link in a renderable entry's list at offset 0x5A4. */
struct FieldLink22CA90
{
    u8 unk00[8];
    FieldLink22CA90* next;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e;
    u8 unk0f;
    FieldLinkTarget22CA90* target;
};

/** Partial renderable entry of kinds 0x100 and 0x120. */
struct FieldRenderable22CA90
{
    u8 unk00[0x6C];
    u16 kind;
    u8 unk6e[0x52F];
    u8 unk59d_0 : 1;
    u8 unk59d_1 : 1;
    u8 unk59d_2_7 : 6;
    u8 unk59e[6];
    FieldLink22CA90 unk5a4;
    u8 unk5b8[0x80];
    u32 unk638;
    u8 unk63c[0x208];
    float unk844;
};

/**
 * @brief Set or clear the selected actor features.
 *
 * Each bit of the mask picks a feature: actor flag bits, visibility, motion and renderable entry settings.
 * @return One on completion, zero while the actor is not ready.
 */
s32 FieldSetActorFeaturesCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = list->actor;
    u32 mask = features & ACTOR_FEATURE_ACTOR_FLAGS;

    if (mask)
    {
        if (this->enable)
        {
            actor->actor_flags |= mask;
        }
        else
        {
            actor->actor_flags &= ~mask;
        }
    }

    if ((features & ACTOR_FLAG_NO_COLLISION) && enable)
    {
        actor->actor_flags &= ~(ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_PUSHED_OUT);
    }

    if (features & ACTOR_FEATURE_VISIBLE)
    {
        if (!actor->is_active())
        {
            list->delay = 1.0f;
            return 0;
        }

        actor->set_visible(enable, 1);
    }

    if ((features & 0x10000000) && (actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        set_shadow_target_flags(reinterpret_cast<FieldCharacterReflectionView*>(actor), !enable);
    }

    if ((features & ACTOR_FEATURE_PROXY_ANIMATION) && (actor->type_flags & FIELD_TYPE_PROXY))
    {
        set_animation_running(reinterpret_cast<FieldProxyActor*>(actor), enable, scalar);
    }

    if ((features & ACTOR_FEATURE_MOTION_FLAG_200) && (actor->type_flags & FIELD_TYPE_ANIMATED))
    {
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(actor)->motion_list;

        if (motion == 0)
        {
            list->delay = 1.0f;
            return 0;
        }

        if (enable)
        {
            motion->flags |= MOTION_FLAG_200;
        }
        else
        {
            motion->flags &= ~MOTION_FLAG_200;
        }
    }

    if (features & 0x100)
    {
        func_00203E20(reinterpret_cast<FieldItemOwner*>(actor), enable != 0);
    }

    if (features & ACTOR_FEATURE_MODELS_VISIBLE)
    {
        actor->set_models_visible(enable);
    }

    if (features & 0x800)
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(actor->scene);

        if (table != 0)
        {
            for (FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));
                 entry != 0;
                 entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry)))
            {
                if (entry->kind == 0x100)
                {
                    bool enabled = enable != 0;

                    if (!D_001B6550)
                    {
                        entry->unk59d_1 = enabled;
                        entry->unk59d_0 = 1;
                    }
                }
            }
        }
    }

    if (features & 0x1000)
    {
        actor->func_00203F30(enable != 0);
    }

    if ((features & 0x2000) && (actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(actor->scene);

        if (table != 0)
        {
            FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));

            while (entry != 0)
            {
                if (entry->kind == 0x100)
                {
                    FieldLink22CA90* link;
                    FieldLink22CA90* links = &entry->unk5a4;

                    if (links == 0)
                    {
                        continue;
                    }

                    entry->unk638 = 0;
                    entry->unk59d_0 = 1;

                    link = links;

                    for (;;)
                    {
                        link = link->next;

                        if (links == link)
                        {
                            break;
                        }

                        if (link->unk0f == 1)
                        {
                            link->unk0d = 1;
                            link->target->unk8d_1 = 1;
                        }
                    }
                }

                entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry));
            }
        }
    }

    if ((features & ACTOR_FEATURE_IGNORE_PLAYER) && (actor->type_flags & FIELD_TYPE_ENEMY))
    {
        set_enemy_ignores_player(static_cast<FieldEnemyActor*>(actor), enable != 0);
    }

    if ((features & ACTOR_FEATURE_LOAD_RANGE_SCALE) && (actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        static_cast<FieldCharacterActor*>(actor)->load_range_scale = scalar;
    }

    if (features & ACTOR_FEATURE_TRANSFORM_LOCKED)
    {
        actor->transform_locked = enable != 0;
    }

    if (features & 0x200000)
    {
        actor->func_00203EB0(enable ? 2 : 4);
    }

    if (features & 0x400000)
    {
        LibEntryManager* table = static_cast<LibEntryManager*>(static_cast<FieldObject*>(g_field_context_ref->context->player)->scene);

        if (table != 0)
        {
            for (FieldRenderable22CA90* entry = static_cast<FieldRenderable22CA90*>(lib_find_renderable_entry(table, 0));
                 entry != 0;
                 entry = static_cast<FieldRenderable22CA90*>(lib_find_next_renderable_entry(table, entry)))
            {
                if (entry->kind == 0x120)
                {
                    if (enable)
                    {
                        entry->unk844 = scalar;
                    }
                    else
                    {
                        entry->unk844 = 10.0f;
                    }
                }
            }
        }
    }

    return 1;
}

/**
 * @brief Wait for the actor's colour fade to finish, retrying every frame.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitFlagCommandView::wait_color_fade()
{
    FieldActorCommandList* list = owner;

    if (list->actor->has_actor_flags(ACTOR_FLAG_COLOR_FADING))
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Store the actor's colour.
 * @param actor Actor to tint.
 * @param color New colour.
 */
static inline void set_color(FieldActor* actor, const FieldVec4B& color)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = color;
}

/**
 * @brief Fade the actor's colour from the start to the end colour over the duration, keeping its alpha.
 * @return One once the end colour is reached, zero while fading.
 */
s32 FieldColorFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        end.w = actor->color.w;
        set_color(actor, end);
        actor->actor_flags &= ~ACTOR_FLAG_COLOR_FADING;
        return 1;
    }

    FieldVec4B color;
    color = delta * (elapsed / duration);
    color += start;
    color.w = actor->color.w;
    set_color(actor, color);
    actor->apply_blend_mode((void*)-1);
    actor->actor_flags |= ACTOR_FLAG_COLOR_FADING;
    return 0;
}

/**
 * @brief Wait for the actor to land, retrying every frame.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitFlagCommandView::wait_landing()
{
    FieldActorCommandList* list = owner;

    if (list->actor->has_actor_flags(ACTOR_FLAG_AIRBORNE))
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Launch the actor with the heading, fall speed and forward speed unless it is already airborne.
 * @return Always one.
 */
s32 FieldJumpCommandView::execute()
{
    launch_actor(reinterpret_cast<FieldActorLaunchView*>(owner->actor), heading, fall_speed, forward_speed);
    return 1;
}

/**
 * @brief Apply the loader's context entry for the actor's object id with the word.
 * @return Always one.
 */
s32 FieldDoorCommandView::close_door()
{
    close_door_near_actor(g_field_context_ref->context->loader->current_object, owner->actor->object_id, value);
    return 1;
}

/**
 * @brief Wait while the loader's context entry for the actor's object id is active.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDoorCommandView::wait_door()
{
    if (is_actor_using_door(g_field_context_ref->context->loader->current_object, owner->actor->object_id))
    {
        owner->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Start the nearest unkeyed element of the actor's context entry with the word.
 * @return Always one.
 */
s32 FieldDoorCommandView::drive_door()
{
    drive_nearest_door(g_field_context_ref->context->loader->current_object, owner->actor->object_id, value);
    return 1;
}

/**
 * @brief Set the actor's touch script offset and, once per enemy, read its battle record (kind 0x38) there.
 *
 * Records with three or more words choose one of up to four listed battle groups at random and write the choice back.
 * @return Always one.
 */
s32 FieldSetTouchScriptCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    actor->touch_script = script_offset;

    if (actor->type_flags & FIELD_TYPE_ENEMY)
    {
        FieldEnemyActor* target = static_cast<FieldEnemyActor*>(actor);

        if (!target->battle_set)
        {
            u32* record = const_cast<u32*>(reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->find_next_record(script_offset, 0x38));

            if (record != 0)
            {
                u32 count = *(u8*)record;
                s32 key = record[1] >> 16;

                if (key == 0xFFFF)
                {
                    key = -1;
                }

                u32 id = record[1] & 0xFFFF;
                u8 extra = 0;

                if (count > 1)
                {
                    extra = record[2] >> 24;
                }

                if (count > 2)
                {
                    u8 extras[4];
                    u32 ids[4];
                    u32 n = 0;
                    u32 choice;

                    u32 low = record[3];

                    if ((low & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low & 0xFFFF;
                        extras[n++] = record[5];
                    }

                    if ((low >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = low >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 8;
                    }

                    u32 high = record[4];

                    if ((high & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high & 0xFFFF;
                        extras[n++] = record[5] >> 16;
                    }

                    if ((high >> 16 & 0xFFFF) != 0xFFFF)
                    {
                        ids[n] = high >> 16 & 0xFFFF;
                        extras[n++] = record[5] >> 24;
                    }

                    u32 pick = (g_random_seed = 1664525L * g_random_seed + 1013904223L) % n;
                    id = ids[pick];
                    extra = extras[pick];
                    record[1] = (record[1] & 0xFFFF0000) | (id & 0xFFFF);
                    record[2] = (record[2] & 0xFFFFFF) | (extra << 24);
                }

                target->battle_group = id;
                target->battle_area = key;
                target->battle_kind = extra;
                target->battle_set = 1;
            }
        }
    }

    return 1;
}

/**
 * @brief Set the actor's talk script offset.
 * @return Always one.
 */
s32 FieldSetTalkScriptCommand::execute()
{
    static_cast<FieldActorCommandList*>(owner)->actor->talk_script = script_offset;
    return 1;
}

/**
 * @brief Once the actor can be used, mark its node list, clear and restart it, and refresh a flagged actor.
 * @return One once applied, zero while waiting.
 */
s32 FieldRestartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = static_cast<FieldIdleCommandList*>(actor->idle_commands);

    if (!actor->is_active() || !nodes)
    {
        list->delay = 1.0f;
        return 0;
    }

    nodes->restart_idle = 1;
    nodes->release_nodes();
    refresh_command_list_state(nodes);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        reset_key_table(reinterpret_cast<FieldCharacterMotionView*>(actor), 0);
    }

    return 1;
}

/**
 * @brief Wait until the actor can be used and its node list isn't held.
 * @return One once ready, zero while waiting.
 */
s32 FieldWaitIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = static_cast<FieldIdleCommandList*>(actor->idle_commands);

    if (!actor->is_active() || !nodes || nodes->running)
    {
        list->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Once the actor can be used, pass the operand to its node list and keep its low byte.
 * @return One once applied, zero while waiting.
 */
s32 FieldStartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (!actor->is_active())
    {
        list->delay = 1.0f;
        return 0;
    }

    start_queued_commands(static_cast<FieldIdleCommandList*>(actor->idle_commands), options);
    actor->motion_options = options;
    return 1;
}

/**
 * @brief Store the byte in the actor's child at offset 0x144, retrying every frame until it exists.
 * @return One once stored, zero while the child is missing.
 */
s32 FieldSetTrackRepeatModeCommandView::execute()
{
    FieldActorCommandList* list = owner;
    FieldMotionTrack* track = list->actor->motion_track;

    if (track != 0)
    {
        track->repeat_mode = repeat_mode;
        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Append each retained record to the actor's keyed vector list.
 * @return One on completion, zero while the actor has no list.
 */
s32 FieldAppendTrackKeysCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldMotionTrack* track = static_cast<FieldActor*>(list->actor)->motion_track;

    if (track != 0)
    {
        FieldTrackKeyRecord* record = static_cast<FieldTrackKeyRecord*>(records);
        FieldVec4A first;
        FieldVec4A second;
        FieldVec4A third;

        first.w = 1.0f;
        second.w = 1.0f;
        third.w = 1.0f;

        for (s32 i = 0; i < record_count; i++)
        {
            float key = record->key;

            first.x = record->first[0];
            first.y = record->first[1];
            first.z = record->first[2];
            second.x = record->second[0];
            second.y = record->second[1];
            second.z = record->second[2];
            third.x = record->third[0];
            third.y = record->third[1];
            third.z = record->third[2];
            record++;
            track->field_motion_track_append(&first, &second, &third, key);
        }

        return 1;
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Reset the actor's track and apply the setting once the actor allows it.
 * @return One on completion, zero while waiting.
 */
s32 FieldStartTrackCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = static_cast<FieldActor*>(list->actor);
    FieldMotionTrack* track = actor->motion_track;

    if (track != 0)
    {
        bool busy = actor->has_actor_flags(ACTOR_FLAG_IN_EVENT);

        if (!busy || (busy && during_event))
        {
            track->rebuild(&actor->position.x, (setting & 4) != 0);
            actor->set_motion_state(setting, value);
            return 1;
        }
    }

    list->delay = 1.0f;
    return 0;
}

/**
 * @brief Initialize the actor setting command.
 * @param setting Byte setting to apply.
 * @param value Scalar passed to the actor.
 */
FieldStartTrackCommand::FieldStartTrackCommand(u8 setting, float value)
{
    code = 0x10018;
    this->setting = setting;
    this->value = value;
    during_event = g_field_context_ref->context->script->event_active != 0;
}

/**
 * @brief Store the mode on a FieldEnemyActor actor and apply its scalars and optional points.
 * @return Always one.
 */
s32 FieldSetEnemyBehaviorCommand::execute()
{
    FieldActor* actor = static_cast<FieldActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (actor != 0)
    {
        if (!(actor->type_flags & FIELD_TYPE_ENEMY))
        {
            return 1;
        }

        FieldEnemyActor* target = static_cast<FieldEnemyActor*>(actor);
        target->behavior = behavior;

        switch (behavior)
        {
        case ENEMY_BEHAVIOR_CHASE:
            set_chase_home(target, sight_range, chase_interval, chase_speed);
            break;
        case ENEMY_BEHAVIOR_FLEE:
            set_flee_points(target, sight_range, chase_interval, chase_speed, point_count, points);
            break;
        }
    }

    return 1;
}

/**
 * @brief Scale the actor from its scale on the first frame to the target scale over the duration.
 * @return One once the target scale is reached, zero while scaling.
 */
s32 FieldScaleCommand::execute()
{
    FieldActor* actor = static_cast<FieldActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    if (elapsed == 0.0f)
    {
        start_scale = actor->scale;
        start_scale.w = 1.0f;
    }

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        actor->set_scale(target_scale);
        return 1;
    }

    FieldVec4A scale;
    scale.x = start_scale.x + elapsed * (target_scale.x - start_scale.x) / duration;
    scale.y = start_scale.y + elapsed * (target_scale.y - start_scale.y) / duration;
    scale.z = start_scale.z + elapsed * (target_scale.z - start_scale.z) / duration;
    scale.w = 1.0f;
    actor->set_scale(scale);
    return 0;
}

/**
 * @brief Turn the actor towards the keyed object, offset by the stored vector.
 * @return Always 1.
 */
s32 FieldFaceObjectCommand::execute()
{
    FieldObject* target = reinterpret_cast<FieldObject*>(
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, (u32)-1));
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (target != 0)
    {
        const FieldVec4B& position = reinterpret_cast<const FieldVec4B&>(actor->position);
        FieldVec4B direction(target->position);
        direction = direction - position + reinterpret_cast<const FieldVec4B&>(offset);

        if (!actor->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            direction.y = 0.0f;
        }

        direction.w = 0.0f;
        actor->face_direction(&direction, duration);
    }

    return 1;
}

/** FieldSetMoveSpeedCommand as its execute sees it. */
struct FieldSetMoveSpeedCommandView
{
    s32 execute();

    u8 unk00[0x10];
    FieldActorCommandList* owner;
    u8 unk14[8];
    float speed;
};

/**
 * @brief Start the turn, towards the direction or the heading, and clear the actor's facing vector.
 * @return Always one.
 */
s32 FieldTurnCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    if (use_direction)
    {
        if (!actor->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            direction.y = 0.0f;
        }

        actor->face_direction(&direction, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        update_heading(actor, heading, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

/**
 * @brief Pass the float to set_move_speed for the actor.
 * @return Always one.
 */
s32 FieldSetMoveSpeedCommandView::execute()
{
    set_move_speed(reinterpret_cast<FieldCharacterSpeedView*>(owner->actor), speed);
    return 1;
}

/**
 * @brief Move the actor to the position; character actors also restart their landing timer at 10.
 * @return Always one.
 */
s32 FieldSetPositionCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    actor->set_position(&position);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        func_002040E0(actor, 10.0f);
        static_cast<FieldCharacterActor*>(actor)->landing_timer = 10.0f;
    }

    return 1;
}

/**
 * @brief Pass the script offset and the actor's event word to the field script.
 * @return Always one.
 */
s32 FieldSelectEventCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;

    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->select_packet(offset, (actor->object_id << 16) | 0x201);
    return 1;
}

/**
 * @brief Store the wander centre, drop and ground offset that movement mode 1 uses.
 * @param actor Actor to update.
 * @param center Wander centre.
 * @param drop Wander drop.
 * @param ground_offset Wander ground offset.
 */
static inline void set_wander_parameters(FieldCharacterActor* actor, const FieldVec4A& center, float drop, float ground_offset)
{
    actor->wander_center = center;
    actor->wander_drop = drop;
    actor->wander_ground_offset = ground_offset;
}

/**
 * @brief Store the mode and copy the parameters that mode uses.
 * @return Always one.
 */
s32 FieldMovementModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(static_cast<FieldActorCommandList*>(owner)->actor);

    actor->move_mode = mode;

    if (actor->move_mode == MOVE_MODE_WANDER)
    {
        actor->wander_target.w = 0.0f;
    }

    switch (mode)
    {
    case MOVE_MODE_WANDER:
        set_wander_parameters(actor, wander_center, wander_drop, wander_ground_offset);
        set_move_speed(reinterpret_cast<FieldCharacterSpeedView*>(actor), move_speed);
        break;
    case MOVE_MODE_FOLLOW:
        actor->follow_target_id = follow_target_id;
        actor->follow_min_distance = follow_min_distance;
        actor->follow_max_distance = follow_max_distance;
        set_move_speed(reinterpret_cast<FieldCharacterSpeedView*>(actor), move_speed);
        actor->formation_rotation = formation_rotation;
        break;
    }

    return 1;
}

/**
 * @brief Test the states selected by the flags.
 * @return Zero while the actor is still busy, otherwise one.
 */
s32 FieldWaitMovementCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = list->actor;

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        FieldCharacterActor* mover = static_cast<FieldCharacterActor*>(actor);
        u32 busy;
        u32 wanted;

        if (!unk20_0)
        {
            if (mover->has_actor_flags(ACTOR_FLAG_IN_EVENT))
            {
                started_in_event = 1;
            }
            else
            {
                started_in_event = 0;
            }
        }

        if (!started_in_event && mover->has_actor_flags(ACTOR_FLAG_IN_EVENT))
        {
            list->delay = 10.0f;
            return 0;
        }

        wanted = 0;
        busy = 0;

        if (flags & 1)
        {
            wanted |= 1;

            if (mover->move_mode != MOVE_MODE_NONE)
            {
                busy |= 1;
            }
        }

        if (flags & 2)
        {
            wanted |= 2;

            if (mover->move_mode == MOVE_MODE_FOLLOW && mover->has_actor_flags(ACTOR_FLAG_STEERING))
            {
                busy |= 2;
            }
        }

        if (flags & 4)
        {
            wanted |= 4;

            if (!mover->has_actor_flags((ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_PUSHED_OUT)))
            {
                busy |= 4;
            }
        }

        if (flags & 8)
        {
            wanted |= 8;

            if (!mover->has_actor_flags(ACTOR_FLAG_DEFLECTED))
            {
                busy |= 8;
            }
        }

        if (flags & 0x10)
        {
            wanted |= 0x10;

            const FieldVec4A* motion = &mover->displacement;

            if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
            {
                busy |= 0x10;
            }
        }

        if (flags & 0x80000000)
        {
            if (busy != 0)
            {
                list->delay = 1.0f;
                return 0;
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            list->delay = 1.0f;
            return 0;
        }
    }
    else if (actor->type_flags & FIELD_TYPE_TRACK)
    {
        if (actor->is_moving())
        {
            list->delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

bool FieldTrackActor::is_moving() const
{
    return moving_on_track;
}

/**
 * @brief Wait for the actor's alpha fade to finish, retrying every frame.
 * @return Zero while the fade runs, otherwise one.
 */
s32 FieldWaitAlphaFadeCommand::execute()
{
    FieldActorCommandList* owner = static_cast<FieldActorCommandList*>(this->owner);
    s32 enabled = (owner->actor->actor_flags & ACTOR_FLAG_ALPHA_FADING) ? 1 : 0;

    if (enabled)
    {
        owner->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Fade the actor's alpha towards the target over the duration, holding ACTOR_FLAG_ALPHA_FADING meanwhile.
 * @return One when complete, otherwise zero.
 */
s32 FieldAlphaFadeCommand::execute()
{
    FieldActor* actor = static_cast<FieldActorCommandList*>(owner)->actor;
    FieldVec4B value(actor->color);
    float w;

    if (elapsed == 0.0f)
    {
        start_alpha = value.w;
    }

    actor->actor_flags |= ACTOR_FLAG_ALPHA_FADING;
    elapsed += g_frame_ticks;

    if (duration != 0.0f && !(duration <= elapsed))
    {
        w = start_alpha + (elapsed * (target_alpha - start_alpha)) / duration;
    }
    else
    {
        w = target_alpha;
    }

    value.w = w;
    // TODO: the copy's dead stack store says the vector at 0x50 is a FieldVec4B here, but FieldObject declares it
    // FieldVec4A (its constructor's chained assignment needs that).
    reinterpret_cast<FieldVec4B&>(actor->color) = value;
    actor->apply_blend_mode((void*)blend_arg);

    if (duration <= elapsed)
    {
        actor->actor_flags &= ~ACTOR_FLAG_ALPHA_FADING;
        return 1;
    }

    return 0;
}

/**
 * @brief Initialize the scalar command.
 * @param value Target value.
 * @param word Word passed to the actor callback.
 * @param duration Duration.
 */
FieldAlphaFadeCommand::FieldAlphaFadeCommand(float value, u32 word, float duration)
{
    code = 0x10013;
    this->duration = duration;
    elapsed = 0.0f;
    blend_arg = word;
    target_alpha = value;
}

/**
 * @brief Detach the command list's actor and invoke its removal handler.
 * @return Always one.
 */
s32 FieldRemoveActorCommand::execute()
{
    field_detach_and_release(g_field_context_ref->context->object_manager, static_cast<FieldActorCommandList*>(owner)->actor);
    return 1;
}

/**
 * @brief Delay the owning command list by the command's frame count.
 * @return Always one.
 */
s32 FieldSetTimerCommand::execute()
{
    static_cast<FieldActorCommandList*>(owner)->delay = delay;
    return 1;
}

/**
 * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
 * @return One when the timer is active or a node other than a lone 0x100AB command remains.
 */
s32 FieldActorCommandList::is_finished()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldCommandList::is_finished();
    }

    if (delay > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldCommandNode*>(reinterpret_cast<FieldListLinks*>(sentinel.next))->code != 0x100AB;
}

inline FieldSoundObject::~FieldSoundObject()
{
}

FieldActorCommandSound::~FieldActorCommandSound()
{
}

FieldTrackActorSound::~FieldTrackActorSound()
{
}

/** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
void FieldPlacedSound::resume()
{
    emitter = &transform;
    suspended = 0;
    handle = -3;
}

FieldSetLightMaskCommand::~FieldSetLightMaskCommand()
{
}

FieldStoreFloatCommand::~FieldStoreFloatCommand()
{
}

FieldSetDrawLayersCommand::~FieldSetDrawLayersCommand()
{
}

FieldSelectModelNodeCommand::~FieldSelectModelNodeCommand()
{
}

FieldPackedBytesCommand::~FieldPackedBytesCommand()
{
}

FieldSetBreakFlagCommand::~FieldSetBreakFlagCommand()
{
}

FieldRestoreTransformCommand::~FieldRestoreTransformCommand()
{
}

FieldSetFaceCellCommand::~FieldSetFaceCellCommand()
{
}

FieldMoveFaceCoordinatesCommand::~FieldMoveFaceCoordinatesCommand()
{
}

FieldAttachActorCommand::~FieldAttachActorCommand()
{
}

FieldSetRightFootCommand::~FieldSetRightFootCommand()
{
}

FieldSetLeftFootCommand::~FieldSetLeftFootCommand()
{
}

FieldQueueIdleAnimationCommand::~FieldQueueIdleAnimationCommand()
{
}

FieldWaitThenReactCommand::~FieldWaitThenReactCommand()
{
}

FieldChangeSoundCommand::~FieldChangeSoundCommand()
{
}

FieldStopSoundCommand::~FieldStopSoundCommand()
{
}

FieldPlaySoundCommand::~FieldPlaySoundCommand()
{
}

FieldSetEyeBlendModeCommand::~FieldSetEyeBlendModeCommand()
{
}

FieldSetFaceMorphCommand::~FieldSetFaceMorphCommand()
{
}

FieldFollowObjectCommand::~FieldFollowObjectCommand()
{
}

FieldFadeLightIntensityCommand::~FieldFadeLightIntensityCommand()
{
}

FieldHoldBodyCommand::~FieldHoldBodyCommand()
{
}

FieldBreakNamedActorCommand::~FieldBreakNamedActorCommand()
{
}

FieldSelectMotionSetCommand::~FieldSelectMotionSetCommand()
{
}

FieldLookAtCommand::~FieldLookAtCommand()
{
}

FieldSetActorFeaturesCommand::~FieldSetActorFeaturesCommand()
{
}

FieldWaitColorFadeCommand::~FieldWaitColorFadeCommand()
{
}

FieldColorFadeCommand::~FieldColorFadeCommand()
{
}

FieldWaitLandingCommand::~FieldWaitLandingCommand()
{
}

FieldJumpCommand::~FieldJumpCommand()
{
}

FieldCloseNearbyDoorCommand::~FieldCloseNearbyDoorCommand()
{
}

FieldWaitDoorCommand::~FieldWaitDoorCommand()
{
}

FieldDriveNearestDoorCommand::~FieldDriveNearestDoorCommand()
{
}

FieldSetTouchScriptCommand::~FieldSetTouchScriptCommand()
{
}

FieldSetTalkScriptCommand::~FieldSetTalkScriptCommand()
{
}

FieldRestartIdleCommandsCommand::~FieldRestartIdleCommandsCommand()
{
}

FieldWaitIdleCommandsCommand::~FieldWaitIdleCommandsCommand()
{
}

FieldStartIdleCommandsCommand::~FieldStartIdleCommandsCommand()
{
}

FieldSetTrackRepeatModeCommand::~FieldSetTrackRepeatModeCommand()
{
}

FieldStartTrackCommand::~FieldStartTrackCommand()
{
}

FieldSetEnemyBehaviorCommand::~FieldSetEnemyBehaviorCommand()
{
}

FieldScaleCommand::~FieldScaleCommand()
{
}

FieldFaceObjectCommand::~FieldFaceObjectCommand()
{
}

FieldTurnCommand::~FieldTurnCommand()
{
}

FieldSetMoveSpeedCommand::~FieldSetMoveSpeedCommand()
{
}

FieldSetPositionCommand::~FieldSetPositionCommand()
{
}

FieldSelectEventCommand::~FieldSelectEventCommand()
{
}

FieldMovementModeCommand::~FieldMovementModeCommand()
{
}

FieldWaitMovementCommand::~FieldWaitMovementCommand()
{
}

FieldWaitAlphaFadeCommand::~FieldWaitAlphaFadeCommand()
{
}

FieldAlphaFadeCommand::~FieldAlphaFadeCommand()
{
}

FieldRemoveActorCommand::~FieldRemoveActorCommand()
{
}

FieldSetTimerCommand::~FieldSetTimerCommand()
{
}
