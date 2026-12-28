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
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/actor_look_at.h"

FieldShowSceneEntryCommand::~FieldShowSceneEntryCommand()
{
}

/**
 * @brief Show or hide the named entry of the actor's scene, when the scene has it.
 * @return One once the actor is loaded and shown, zero before.
 */
s32 FieldShowSceneEntryCommand::execute()
{
    FieldActor* actor = command_actor(this);
    LibEntryManager* scene = actor->scene;

    if (scene != 0 && (actor->is_hidden ? false : true))
    {
        LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_named_entry(scene, (const char*)entry_name));

        if (entry != 0)
        {
            if (show)
            {
                entry->draw_flags &= ~LIB_DRAW_HIDDEN;
            }
            else
            {
                entry->draw_flags |= LIB_DRAW_HIDDEN;
            }
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Set the actor's light mask.
 * @return Always one.
 */
s32 FieldSetLightMaskCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    list->actor->set_light_mask(mask);
    return 1;
}

/**
 * @brief Set the start delay of the actor's link physics.
 * @return Always one.
 */
s32 FieldSetPhysicsDelayCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    set_physics_delay(list->actor, delay);
    return 1;
}

/**
 * @brief Set the actor's draw layers.
 * @return Always one.
 */
s32 FieldSetDrawLayersCommand::execute()
{
    command_actor(this)->set_draw_layers(layers);
    return 1;
}

/**
 * @brief Switch the actor to the model.
 * @return Always one.
 */
s32 FieldSelectModelCommand::execute()
{
    select_model(static_cast<FieldCharacterActor*>(command_actor(this)), key);
    return 1;
}

/** @brief Delete the held command unless the list took it. */
FieldAppendIdleCommandCommand::~FieldAppendIdleCommandCommand()
{
    if (!appended)
    {
        delete command;
        command = 0;
    }
}

/**
 * @brief Append the command to the actor's idle commands.
 * @return One once appended, zero while the actor has no list.
 */
s32 FieldAppendIdleCommandCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldUpdateList* idle_commands = static_cast<FieldAnimatedActor*>(list->actor)->idle_commands;

    if (idle_commands != 0)
    {
        idle_commands->append_node(command, LibUpdateList::DEFAULT_NODE_KIND);
        appended = 1;
        return 1;
    }

    return retry_next_frame(list);
}

/**
 * @brief Set the eye row, mouth row, held eyelid cell and mouth shape the mask picks, for the parts the actor has.
 * @return Always one.
 */
s32 FieldSetFacePartsCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(command_actor(this));
    FieldActorEyes* eyes = actor->eyes;
    FieldMouthCells* mouth = actor->mouth_cells;

    if ((mask & FACE_PART_EYE_ROW) && eyes != 0)
    {
        eyes->eye_row = values;
    }

    if ((mask & FACE_PART_MOUTH_ROW) && mouth != 0)
    {
        mouth->row = values >> 8;
    }

    if ((mask & FACE_PART_EYELID) && eyes != 0)
    {
        eyes->set_mode(0.0f, (u8)(values >> 16), EYE_MODE_MANUAL);
    }

    if ((mask & FACE_PART_MOUTH_SHAPE) && mouth != 0)
    {
        mouth->shape = values >> 24;
    }

    return 1;
}

/**
 * @brief Give the named actor the break flag: it breaks at once when the flag is already set.
 * @return Always one.
 */
s32 FieldSetBreakFlagCommand::execute()
{
    set_break_flag(command_actor(this), break_flag);
    return 1;
}

/**
 * @brief Put the selected parts of the light actor back to their first values.
 * @return Always one.
 */
s32 FieldRestoreLightCommand::execute()
{
    static_cast<FieldLightActor*>(command_actor(this))->restore_initial_light(mask);
    return 1;
}

/**
 * @brief Keep the cell for the actor's eyes and show it now when their textures have that many cells.
 * @return Always one.
 */
s32 FieldSetGazeCellCommand::execute()
{
    FieldActorEyes* eyes = static_cast<FieldCharacterActor*>(command_actor(this))->eyes;
    LibImageSequenceChannel* channel;

    if (eyes != 0)
    {
        eyes->gaze_cell = cell;
        channel = eyes->gaze_cells;

        if (channel != 0 && eyes->gaze_cell < channel->sequence->entry_count)
        {
            channel->frame = eyes->gaze_cell;
        }
    }

    return 1;
}

/**
 * @brief Start moving the gaze of both eyes, when the actor has eyes.
 * @return Always one.
 */
s32 FieldMoveGazeCommand::execute()
{
    FieldActorEyes* eyes = static_cast<FieldCharacterActor*>(command_actor(this))->eyes;

    if (eyes != 0)
    {
        eyes->move_gaze(left_x, left_y, right_x, right_y, frames);
    }

    return 1;
}

/**
 * @brief Attach the actor to the object, or to its named scene entry, or detach it for ATTACH_KEY_DETACH.
 * @return Always one.
 */
s32 FieldAttachActorCommand::execute()
{
    FieldActor* actor = command_actor(this);
    FieldObject* parent;

    if (key == ATTACH_KEY_DETACH)
    {
        parent = 0;
    }
    else
    {
        parent = g_field_context_ref->context->object_manager->find_object_by_id(key & ~ATTACH_KEY_FOLLOW_POSITION, 0xFFFFFFFF);
    }

    s32 follow_position = (key & ATTACH_KEY_FOLLOW_POSITION) != 0;
    actor->attach_to_parent(parent, name[0] ? name : 0, 0, follow_position);
    return 1;
}

/**
 * @brief Set the script the named actor runs when it wakes up.
 * @return Always one.
 */
s32 FieldSetWakeScriptCommand::execute()
{
    static_cast<FieldNamedActor*>(command_actor(this))->wake_script = script_offset;
    return 1;
}

/**
 * @brief Set the script the named actor runs when it breaks.
 * @return Always one.
 */
s32 FieldSetBreakScriptCommand::execute()
{
    static_cast<FieldNamedActor*>(command_actor(this))->break_script = script_offset;
    return 1;
}

/**
 * @brief Play the actor's idle animation.
 * @return Always one.
 */
s32 FieldQueueIdleAnimationCommand::execute()
{
    queue_idle_animation(static_cast<FieldAnimatedActor*>(command_actor(this)));
    return 1;
}

/**
 * @brief Wait until the actor stops turning, then play its reaction animation.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitThenReactCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (actor->is_turning())
    {
        return retry_next_frame(list);
    }

    if (!start_selected_reaction(actor))
    {
        return retry_next_frame(list);
    }

    return 1;
}

/**
 * @brief Change the sound; one without an emitter also moves back to the centre.
 * @return Always one.
 */
s32 FieldChangeSoundCommand::execute()
{
    change_sound_by_id(g_field_context_ref->context->sounds, id, volume, RESIDENT_SOUND_PAN_CENTRE, pitch_bend, frames);
    return 1;
}

/**
 * @brief Stop the sound with the command's id, or fade it out.
 * @return Always one.
 */
s32 FieldStopSoundCommand::execute()
{
    stop_sound_by_id(g_field_context_ref->context->sounds, id, fade_out_frames);
    return 1;
}

/**
 * @brief Start the sound on the actor: where it stands for a track actor, from the object for a proxy actor, and for
 * the others from the named scene entry, kept when the field's sounds stop.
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

        placed->place_sound(this->id, &actor->position, sound, volume, pitch_bend, fade_in_frames);
        placed->object_id = actor->object_id;
        g_field_context_ref->context->sounds->append_node(placed, LibUpdateList::DEFAULT_NODE_KIND);
    }
    else if (actor->type_flags & FIELD_TYPE_PROXY)
    {
        FieldSoundObject* object_sound = new (0) FieldSoundObject;

        if (!object_sound)
        {
            return 1;
        }

        setup_object_sound(object_sound, this->id, actor, 0,
                      sound, volume, pitch_bend, fade_in_frames);
        g_field_context_ref->context->sounds->append_node(object_sound, LibUpdateList::DEFAULT_NODE_KIND);
    }
    else
    {
        FieldActorCommandSound* named = new FieldActorCommandSound;

        if (!named)
        {
            return 1;
        }

        setup_object_sound(named, this->id, actor, name,
                      sound, volume, pitch_bend, fade_in_frames);
        g_field_context_ref->context->sounds->append_node(named, LibUpdateList::DEFAULT_NODE_KIND);
    }

    return 1;
}

/**
 * @brief Open, close, hold or blink the actor's eyes, when it has eyes.
 * @return Always one.
 */
s32 FieldSetEyeModeCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(command_actor(this));
    FieldActorEyes* eyes = actor->eyes;

    if (eyes != 0)
    {
        eyes->set_mode(rate, target, mode);
    }

    return 1;
}

/**
 * @brief Start fading the actor's numbered mouth or expression morph, or check the actor when it has none.
 * @return One when the morph exists, otherwise whether the actor is active.
 */
s32 FieldSetFaceMorphCommand::execute()
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(command_actor(this));
    FieldMorphFade* slot;

    u32 index = this->slot;

    if (index < FACE_MORPH_FIRST_EXPRESSION)
    {
        index -= FACE_MORPH_FIRST_MOUTH;
        slot = actor->mouth_morphs[index];
    }
    else
    {
        index -= FACE_MORPH_FIRST_EXPRESSION;
        slot = actor->expression_morphs[index];
    }

    if (!slot)
    {
        return !!actor->is_active();
    }

    slot->start(goal_weight, frames);
    return 1;
}

/**
 * @brief Aim the actor's light at the object, or stop aiming it for a negative key.
 * @return Zero while the actor has no light to aim, otherwise one.
 */
s32 FieldAimLightCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldLightActor* actor = static_cast<FieldLightActor*>(list->actor);
    FieldObject* target;

    if (key < 0)
    {
        target = 0;
    }
    else
    {
        target = g_field_context_ref->context->object_manager->find_object_by_id(key, (u32)-1);
    }

    if (!light_look_at_object(actor, target, &offset))
    {
        return retry_next_frame(list);
    }

    return 1;
}

/**
 * @brief Set the light actor's intensity at once or fade it there over the duration.
 * @return Always one.
 */
s32 FieldFadeLightIntensityCommand::execute()
{
    static_cast<FieldLightActor*>(command_actor(this))->set_intensity(target_intensity, duration);
    return 1;
}

/**
 * @brief Hold the body asleep, or wake it and push it.
 * @return Always one.
 */
s32 FieldHoldBodyCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(command_actor(this));

    actor->set_asleep(hold);
    actor->held = hold;

    if (!hold)
    {
        push_body(actor, &direction, amount);
    }

    return 1;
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

/**
 * @brief Put the actor back in its initial pose for BREAK_RESET_POSE, otherwise break it.
 * @return Always one.
 */
s32 FieldBreakNamedActorCommand::execute()
{
    FieldRigidBody* actor = static_cast<FieldRigidBody*>(command_actor(this));

    if (flags & BREAK_RESET_POSE)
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
s32 FieldSelectMotionSetCommand::execute()
{
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(command_actor(this));
    s32 value = motion_set;

    if (value == -1)
    {
        value = actor->shared_motion_set;
    }

    actor->motion_set = value;
    return 1;
}

/**
 * @brief Give the actor's look-at helper its new target, mode, reach and speeds, when the actor has one.
 * @return Always one.
 */
s32 FieldLookAtCommand::execute()
{
    FieldLookAtState* look_at = static_cast<FieldCharacterActor*>(command_actor(this))->look_at;
    u32 packed;
    s32 index;

    if (look_at == 0)
    {
        return 1;
    }

    packed = this->packed;
    index = packed & 0xFFFF;

    if (index == LOOK_AT_KEEP_TARGET)
    {
        index = -1;
    }

    look_at->apply_look_at_settings(index, (packed >> 16) & 0xFF, packed >> 24, reach, turn_rate, gesture_rate);
    return 1;
}

/**
 * @brief Set or clear the alpha bit the actor's color models draw with, unless the renderer's extra pass is on.
 * @param actor Actor whose models change.
 */
inline void FieldSetActorFeaturesCommand::set_models_alpha_bit(FieldActor* actor)
{
    LibEntryManager* table = actor->scene;

    if (table != 0)
    {
        for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(table, 0));
             entry != 0;
             entry = static_cast<LibModel*>(lib_find_next_renderable_entry(table, entry)))
        {
            if (entry->type_id == LIB_MODEL_TYPE)
            {
                bool enabled = enable != 0;

                if (!g_renderer_extra_enabled)
                {
                    entry->sets_alpha_bit = enabled;
                    entry->header_dirty = 1;
                }
            }
        }
    }
}

/**
 * @brief Make the actor's color models and their entries build their draw data again.
 * @param actor Actor whose models are rebuilt.
 */
static inline void rebuild_models(FieldActor* actor)
{
    LibEntryManager* table = actor->scene;

    if (table != 0)
    {
        LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(table, 0));

        while (entry != 0)
        {
            if (entry->type_id == LIB_MODEL_TYPE)
            {
                LibListSentinel* link;
                LibListSentinel* links = &entry->children.sentinel;

                if (links == 0)
                {
                    continue;
                }

                entry->skin = 0;
                entry->header_dirty = 1;

                link = links;

                for (;;)
                {
                    link = link->next;

                    if (links == link)
                    {
                        break;
                    }

                    LibModelEntry* child = static_cast<LibModelEntry*>(link);

                    if (child->kind == 1)
                    {
                        child->listed = 1;
                        child->list->payloads_dirty = 1;
                    }
                }
            }

            entry = static_cast<LibModel*>(lib_find_next_renderable_entry(table, entry));
        }
    }
}

/** @brief Set how far the player's shadows are drawn above the ground, or go back to the normal distance. */
inline void FieldSetActorFeaturesCommand::set_player_shadow_offset()
{
    LibEntryManager* table = g_field_context_ref->context->player->scene;

    if (table != 0)
    {
        for (LibShadowModel* entry = static_cast<LibShadowModel*>(lib_find_renderable_entry(table, 0));
             entry != 0;
             entry = static_cast<LibShadowModel*>(lib_find_next_renderable_entry(table, entry)))
        {
            if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
            {
                if (enable)
                {
                    entry->ground_offset = scalar;
                }
                else
                {
                    entry->ground_offset = LIB_SHADOW_DEFAULT_GROUND_OFFSET;
                }
            }
        }
    }
}

/**
 * @brief Set or clear the selected actor features.
 *
 * Several features can be picked at once; those an actor of this type doesn't have are ignored.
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
        actor->actor_flags &= ~(ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_MOVED_BY_MAP);
    }

    if (features & ACTOR_FEATURE_VISIBLE)
    {
        if (!actor->is_active())
        {
            return retry_next_frame(list);
        }

        actor->set_visible(enable, 1);
    }

    if ((features & ACTOR_FLAG_NO_REFLECTION) && (actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        set_character_reflection_visible(static_cast<FieldCharacterActor*>(actor), !enable);
    }

    if ((features & ACTOR_FEATURE_PROXY_ANIMATION) && (actor->type_flags & FIELD_TYPE_PROXY))
    {
        set_animation_running(static_cast<FieldProxyActor*>(actor), enable, scalar);
    }

    if ((features & ACTOR_FEATURE_ANIMATE_HIDDEN) && (actor->type_flags & FIELD_TYPE_ANIMATED))
    {
        FieldMotionList* motion = static_cast<FieldAnimatedActor*>(actor)->motion_list;

        if (motion == 0)
        {
            return retry_next_frame(list);
        }

        if (enable)
        {
            motion->flags |= MOTION_ANIMATE_HIDDEN;
        }
        else
        {
            motion->flags &= ~MOTION_ANIMATE_HIDDEN;
        }
    }

    if (features & ACTOR_FEATURE_DRAW_BUCKET_7)
    {
        actor->force_model_draw_bucket(enable != 0);
    }

    if (features & ACTOR_FEATURE_MODELS_VISIBLE)
    {
        actor->set_models_visible(enable);
    }

    if (features & ACTOR_FEATURE_MODEL_ALPHA_BIT)
    {
        set_models_alpha_bit(actor);
    }

    if (features & ACTOR_FEATURE_SHADOW_ALPHA_WRITE)
    {
        actor->set_shadow_alpha_write(enable != 0);
    }

    if ((features & ACTOR_FEATURE_REBUILD_MODELS) && (actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        rebuild_models(actor);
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

    if (features & ACTOR_FEATURE_SHADOW_DRAW_BUCKET)
    {
        actor->set_shadow_draw_bucket(enable ? LIB_BLENDED_DRAW_BUCKET : LIB_SHADOW_DEFAULT_DRAW_BUCKET);
    }

    if (features & ACTOR_FEATURE_PLAYER_SHADOW_OFFSET)
    {
        set_player_shadow_offset();
    }

    return 1;
}

/**
 * @brief Wait for the actor's colour fade to finish, retrying every frame.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitColorFadeCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);

    if (list->actor->has_actor_flags(ACTOR_FLAG_COLOR_FADING))
    {
        return retry_next_frame(list);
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
    // TODO: The game copies this as a FieldVec4B, but FieldObject needs color to be a FieldVec4A for its constructor.
    reinterpret_cast<FieldVec4B&>(actor->color) = color;
}

/**
 * @brief Fade the actor's colour from the start to the end colour over the duration, keeping its alpha.
 * @return One once the end colour is reached, zero while fading.
 */
s32 FieldColorFadeCommand::execute()
{
    FieldActor* actor = command_actor(this);

    elapsed += g_frame_ticks;

    if (elapsed >= duration)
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
    actor->apply_blend_mode(BLEND_MODE_KEEP);
    actor->actor_flags |= ACTOR_FLAG_COLOR_FADING;
    return 0;
}

/**
 * @brief Wait for the actor to land, retrying every frame.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitLandingCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);

    if (list->actor->has_actor_flags(ACTOR_FLAG_AIRBORNE))
    {
        return retry_next_frame(list);
    }

    return 1;
}

/**
 * @brief Launch the actor with the angle, fall speed and forward speed unless it is already airborne.
 * @return Always one.
 */
s32 FieldJumpCommand::execute()
{
    launch_actor(command_actor(this), angle, fall_speed, forward_speed);
    return 1;
}

/**
 * @brief Close at once the first door in use near the actor.
 * @return Always one.
 */
s32 FieldCloseNearbyDoorCommand::execute()
{
    close_door_near_actor(g_field_context_ref->context->loader->current_object, command_actor(this)->object_id, close_sound);
    return 1;
}

/**
 * @brief Wait while the actor is still going through a door.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldWaitDoorCommand::execute()
{
    if (is_actor_using_door(g_field_context_ref->context->loader->current_object, command_actor(this)->object_id))
    {
        return retry_next_frame(static_cast<FieldActorCommandList*>(owner));
    }

    return 1;
}

/**
 * @brief Have the actor open the nearest free door.
 * @return Always one.
 */
s32 FieldOpenNearestDoorCommand::execute()
{
    open_nearest_door(g_field_context_ref->context->loader->current_object, command_actor(this)->object_id, open_sound);
    return 1;
}

/**
 * @brief Pick one of the up to four other battles a start_encounter command lists, at random.
 * @param record Script command.
 * @param battle_id Receives the battle's id.
 * @param formation Receives its enemy formation.
 */
static inline void pick_battle(const FieldEncounterRecord* record, u32& battle_id, u8& formation)
{
    u8 formations[4];
    u32 battle_ids[4];
    u32 battle_count = 0;

    u32 first_pair = record->other_battles[0];

    if ((first_pair & 0xFFFF) != ENCOUNTER_NO_ID)
    {
        battle_ids[battle_count] = first_pair & 0xFFFF;
        formations[battle_count++] = record->get_other_formation(0);
    }

    if ((first_pair >> 16 & 0xFFFF) != ENCOUNTER_NO_ID)
    {
        battle_ids[battle_count] = first_pair >> 16 & 0xFFFF;
        formations[battle_count++] = record->get_other_formation(1);
    }

    u32 second_pair = record->other_battles[1];

    if ((second_pair & 0xFFFF) != ENCOUNTER_NO_ID)
    {
        battle_ids[battle_count] = second_pair & 0xFFFF;
        formations[battle_count++] = record->get_other_formation(2);
    }

    if ((second_pair >> 16 & 0xFFFF) != ENCOUNTER_NO_ID)
    {
        battle_ids[battle_count] = second_pair >> 16 & 0xFFFF;
        formations[battle_count++] = record->get_other_formation(3);
    }

    u32 pick = field_random() % battle_count;
    battle_id = battle_ids[pick];
    formation = formations[pick];
}

/**
 * @brief Set the actor's touch script and, once per enemy, take its battle from the start_encounter command there.
 *
 * A command with more than two operands lists up to four other battles; one is picked at random and written over the
 * command's own, so touching the enemy starts the battle the enemy was given.
 * @return Always one.
 */
s32 FieldSetTouchScriptCommand::execute()
{
    FieldActor* actor = command_actor(this);

    actor->touch_script = script_offset;

    if (actor->type_flags & FIELD_TYPE_ENEMY)
    {
        FieldEnemyActor* enemy = static_cast<FieldEnemyActor*>(actor);

        if (!enemy->battle_set)
        {
            FieldEncounterRecord* record = reinterpret_cast<FieldEncounterRecord*>(const_cast<u32*>(
                g_field_context_ref->context->script->find_next_record(script_offset, SCRIPT_OPCODE_START_ENCOUNTER)));

            if (record != 0)
            {
                u32 operand_count = record->operand_count;
                s32 area = record->get_battle_area();

                if (area == ENCOUNTER_NO_ID)
                {
                    area = -1;
                }

                u32 battle_id = record->get_battle_id();
                u8 formation = 0;

                if (operand_count > 1)
                {
                    formation = record->get_formation();
                }

                if (operand_count > 2)
                {
                    pick_battle(record, battle_id, formation);
                    record->set_battle_id(battle_id);
                    record->set_formation(formation);
                }

                enemy->battle_id = battle_id;
                enemy->battle_area = area;
                enemy->battle_formation = formation;
                enemy->battle_set = 1;
            }
        }
    }

    return 1;
}

/**
 * @brief Set the actor's talk script.
 * @return Always one.
 */
s32 FieldSetTalkScriptCommand::execute()
{
    command_actor(this)->talk_script = script_offset;
    return 1;
}

/**
 * @brief Drop the actor's idle commands and go back to its idle animation, once the actor is active.
 * @return One once done, zero while waiting.
 */
s32 FieldRestartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes)
    {
        return retry_next_frame(list);
    }

    nodes->restart_idle = 1;
    nodes->release_nodes();
    refresh_command_list_state(nodes);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        reset_key_table(static_cast<FieldCharacterActor*>(actor), 0);
    }

    return 1;
}

/**
 * @brief Wait until the actor is active and its idle commands have run.
 * @return One once ready, zero while waiting.
 */
s32 FieldWaitIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);
    FieldIdleCommandList* nodes = actor->idle_commands;

    if (!actor->is_active() || !nodes || nodes->running)
    {
        return retry_next_frame(list);
    }

    return 1;
}

/**
 * @brief Start the actor's idle commands, once it is active.
 * @return One once started, zero while waiting.
 */
s32 FieldStartIdleCommandsCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(list->actor);

    if (!actor->is_active())
    {
        return retry_next_frame(list);
    }

    start_queued_commands(actor->idle_commands, options);
    actor->motion_options = options;
    return 1;
}

/**
 * @brief Set the repeat mode of the actor's motion track, retrying every frame until it has one.
 * @return One once set, zero while the actor has no track.
 */
s32 FieldSetTrackRepeatModeCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldMotionTrack* track = list->actor->motion_track;

    if (track != 0)
    {
        track->repeat_mode = repeat_mode;
        return 1;
    }

    return retry_next_frame(list);
}

/**
 * @brief Append the copied keys to the actor's motion track.
 * @return One on completion, zero while the actor has no track.
 */
s32 FieldAppendTrackKeysCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldMotionTrack* track = list->actor->motion_track;

    if (track != 0)
    {
        FieldTrackKeyRecord* record = static_cast<FieldTrackKeyRecord*>(records);
        FieldVec4A position;
        FieldVec4A in_tangent;
        FieldVec4A out_tangent;

        position.w = 1.0f;
        in_tangent.w = 1.0f;
        out_tangent.w = 1.0f;

        for (s32 i = 0; i < record_count; i++)
        {
            float time = record->time;

            position.x = record->position[0];
            position.y = record->position[1];
            position.z = record->position[2];
            in_tangent.x = record->in_tangent[0];
            in_tangent.y = record->in_tangent[1];
            in_tangent.z = record->in_tangent[2];
            out_tangent.x = record->out_tangent[0];
            out_tangent.y = record->out_tangent[1];
            out_tangent.z = record->out_tangent[2];
            record++;
            track->append(&position, &in_tangent, &out_tangent, time);
        }

        return 1;
    }

    return retry_next_frame(list);
}

/**
 * @brief Rebuild the actor's motion track and start following it, once the actor has one and isn't held by an event.
 * @return One on completion, zero while waiting.
 */
s32 FieldStartTrackCommand::execute()
{
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);
    FieldActor* actor = list->actor;
    FieldMotionTrack* track = actor->motion_track;

    if (track != 0)
    {
        bool busy = actor->has_actor_flags(ACTOR_FLAG_IN_EVENT);

        if (!busy || (busy && during_event))
        {
            track->rebuild(&actor->position.x, (flags & TRACK_UPDATE_KEEP_KEY_TABLE) != 0);
            actor->start_track_mode(flags, lean_scale);
            return 1;
        }
    }

    return retry_next_frame(list);
}

/**
 * @brief Store the track flags and remember whether an event is running.
 * @param flags TRACK_UPDATE_ bits passed to start_track_mode.
 * @param lean_scale How far a character leans into turns.
 */
FieldStartTrackCommand::FieldStartTrackCommand(u8 flags, float lean_scale)
{
    code = FIELD_COMMAND_START_TRACK;
    this->flags = flags;
    this->lean_scale = lean_scale;
    during_event = g_field_context_ref->context->script->event_active != 0;
}

/**
 * @brief Set an enemy's behavior and its range, timing and flee points; other actors ignore it.
 * @return Always one.
 */
s32 FieldSetEnemyBehaviorCommand::execute()
{
    FieldActor* actor = command_actor(this);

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
    FieldActor* actor = command_actor(this);

    if (elapsed == 0.0f)
    {
        start_scale = actor->scale;
        start_scale.w = 1.0f;
    }

    elapsed += g_frame_ticks;

    if (elapsed >= duration)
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
 * @brief Start turning the actor towards the object plus the offset, level unless the actor flies.
 * @return Always 1.
 */
s32 FieldFaceObjectCommand::execute()
{
    FieldObject* target = g_field_context_ref->context->object_manager->find_object_by_id(key, (u32)-1);
    FieldActor* actor = command_actor(this);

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

/**
 * @brief Start the turn, towards the direction or the heading, and clear the actor's facing vector.
 * @return Always one.
 */
s32 FieldTurnCommand::execute()
{
    FieldActor* actor = command_actor(this);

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
        actor->set_heading(heading, duration / 60.0f);
        actor->facing = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

/**
 * @brief Set the actor's move speed.
 * @return Always one.
 */
s32 FieldSetMoveSpeedCommand::execute()
{
    set_move_speed(static_cast<FieldCharacterActor*>(command_actor(this)), speed);
    return 1;
}

/**
 * @brief Move the actor to the position; character actors also restart their landing timer at 10.
 * @return Always one.
 */
s32 FieldSetPositionCommand::execute()
{
    FieldActor* actor = command_actor(this);

    actor->set_position(&position);

    if (actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        set_physics_delay(actor, 10.0f);
        static_cast<FieldCharacterActor*>(actor)->landing_timer = 10.0f;
    }

    return 1;
}

/**
 * @brief Start the script in a packet of its own, with the actor as its object.
 * @return Always one.
 */
s32 FieldRunScriptCommand::execute()
{
    g_field_context_ref->context->script->select_packet(
        script_offset, OBJECT_SCRIPT_PACKET(command_actor(this)->object_id, SCRIPT_PACKET_PLAIN));
    return 1;
}

/**
 * @brief Store the wander centre, drop and ground offset that movement mode 1 uses.
 * @param actor Actor to update.
 * @param center Wander centre.
 * @param drop Wander drop.
 * @param ground_offset Wander ground offset.
 */
static inline void set_wander_parameters(FieldCharacterActor* actor, const FieldVec4B& center, float drop, float ground_offset)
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
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(command_actor(this));

    actor->move_mode = mode;

    if (actor->move_mode == MOVE_MODE_WANDER)
    {
        actor->wander_target.w = 0.0f;
    }

    switch (mode)
    {
    case MOVE_MODE_WANDER:
        set_wander_parameters(actor, wander_center, wander_drop, wander_ground_offset);
        set_move_speed(actor, move_speed);
        break;
    case MOVE_MODE_FOLLOW:
        actor->follow_target_id = follow_target_id;
        actor->follow_min_distance = follow_min_distance;
        actor->follow_max_distance = follow_max_distance;
        set_move_speed(actor, move_speed);
        actor->formation_rotation = formation_rotation;
        break;
    }

    return 1;
}

/**
 * @brief Test which of the chosen states a character is in.
 * @param mover Character to test.
 * @param flags WAIT_MOVEMENT_ bits of the states to test.
 * @param wanted Receives the bits of the tested states.
 * @param busy Receives the bits of those the character is in.
 */
static inline void get_movement_states(FieldCharacterActor* mover, u32 flags, u32& wanted, u32& busy)
{
    wanted = 0;
    busy = 0;

    if (flags & WAIT_MOVEMENT_MODE_SET)
    {
        wanted |= WAIT_MOVEMENT_MODE_SET;

        if (mover->move_mode != MOVE_MODE_NONE)
        {
            busy |= WAIT_MOVEMENT_MODE_SET;
        }
    }

    if (flags & WAIT_MOVEMENT_STEERING_TO_FOLLOW)
    {
        wanted |= WAIT_MOVEMENT_STEERING_TO_FOLLOW;

        if (mover->move_mode == MOVE_MODE_FOLLOW && mover->has_actor_flags(ACTOR_FLAG_STEERING))
        {
            busy |= WAIT_MOVEMENT_STEERING_TO_FOLLOW;
        }
    }

    if (flags & WAIT_MOVEMENT_NOT_BLOCKED)
    {
        wanted |= WAIT_MOVEMENT_NOT_BLOCKED;

        if (!mover->has_actor_flags(ACTOR_FLAG_HIT_OBJECT | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_MOVED_BY_MAP))
        {
            busy |= WAIT_MOVEMENT_NOT_BLOCKED;
        }
    }

    if (flags & WAIT_MOVEMENT_NOT_DEFLECTED)
    {
        wanted |= WAIT_MOVEMENT_NOT_DEFLECTED;

        if (!mover->has_actor_flags(ACTOR_FLAG_DEFLECTED))
        {
            busy |= WAIT_MOVEMENT_NOT_DEFLECTED;
        }
    }

    if (flags & WAIT_MOVEMENT_MOVING)
    {
        wanted |= WAIT_MOVEMENT_MOVING;

        const FieldVec4A* motion = &mover->displacement;

        if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
        {
            busy |= WAIT_MOVEMENT_MOVING;
        }
    }
}

/**
 * @brief Wait while a character is in the chosen states, or a track actor is moving.
 *
 * Nothing ever sets started, so started_in_event always matches the current frame and an event never holds the wait
 * back.
 * @return Zero while waiting, otherwise one.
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

        if (!started)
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

        get_movement_states(mover, flags, wanted, busy);

        if (flags & WAIT_MOVEMENT_UNTIL_ALL_END)
        {
            if (busy != 0)
            {
                return retry_next_frame(list);
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            return retry_next_frame(list);
        }
    }
    else if (actor->type_flags & FIELD_TYPE_TRACK)
    {
        if (actor->is_moving())
        {
            return retry_next_frame(list);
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
    FieldActorCommandList* list = static_cast<FieldActorCommandList*>(owner);

    if (list->actor->has_actor_flags(ACTOR_FLAG_ALPHA_FADING))
    {
        return retry_next_frame(list);
    }

    return 1;
}

/**
 * @brief Fade the actor's alpha towards the target over the duration, holding ACTOR_FLAG_ALPHA_FADING meanwhile.
 * @return One when complete, otherwise zero.
 */
s32 FieldAlphaFadeCommand::execute()
{
    FieldActor* actor = command_actor(this);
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
    set_color(actor, value);
    actor->apply_blend_mode(blend_mode);

    if (duration <= elapsed)
    {
        actor->actor_flags &= ~ACTOR_FLAG_ALPHA_FADING;
        return 1;
    }

    return 0;
}

/**
 * @brief Store the target alpha, the blend mode and the duration.
 * @param alpha Alpha to reach.
 * @param blend_mode Blend mode the actor draws with while it fades and after.
 * @param duration Frames the fade takes.
 */
FieldAlphaFadeCommand::FieldAlphaFadeCommand(float alpha, u32 blend_mode, float duration)
{
    code = FIELD_COMMAND_ALPHA_FADE;
    this->duration = duration;
    elapsed = 0.0f;
    this->blend_mode = blend_mode;
    target_alpha = alpha;
}

/**
 * @brief Take the actor out of the field and release it.
 * @return Always one.
 */
s32 FieldRemoveActorCommand::execute()
{
    field_detach_and_release(g_field_context_ref->context->object_manager, command_actor(this));
    return 1;
}

/**
 * @brief Hold back the rest of the command list for the delay.
 * @return Always one.
 */
s32 FieldDelayCommand::execute()
{
    static_cast<FieldCommandList*>(owner)->delay = delay;
    return 1;
}

/**
 * @brief Report whether the list is waiting or has commands left, not counting a lone footprint command.
 * @return One while it is busy, otherwise zero.
 */
s32 FieldActorCommandList::is_busy()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldCommandList::is_busy();
    }

    if (delay > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldCommandNode*>(list_head()->next)->code != FIELD_COMMAND_SET_FOOTPRINT_FLAGS;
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

/** @brief Resume the sound from its own place: it starts again on the next update. */
void FieldPlacedSound::resume()
{
    emitter = &transform;
    suspended = 0;
    handle = SOUND_HANDLE_RESUME;
}

FieldSetLightMaskCommand::~FieldSetLightMaskCommand()
{
}

FieldSetPhysicsDelayCommand::~FieldSetPhysicsDelayCommand()
{
}

FieldSetDrawLayersCommand::~FieldSetDrawLayersCommand()
{
}

FieldSelectModelCommand::~FieldSelectModelCommand()
{
}

FieldSetFacePartsCommand::~FieldSetFacePartsCommand()
{
}

FieldSetBreakFlagCommand::~FieldSetBreakFlagCommand()
{
}

FieldRestoreLightCommand::~FieldRestoreLightCommand()
{
}

FieldSetGazeCellCommand::~FieldSetGazeCellCommand()
{
}

FieldMoveGazeCommand::~FieldMoveGazeCommand()
{
}

FieldAttachActorCommand::~FieldAttachActorCommand()
{
}

FieldSetWakeScriptCommand::~FieldSetWakeScriptCommand()
{
}

FieldSetBreakScriptCommand::~FieldSetBreakScriptCommand()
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

FieldSetEyeModeCommand::~FieldSetEyeModeCommand()
{
}

FieldSetFaceMorphCommand::~FieldSetFaceMorphCommand()
{
}

FieldAimLightCommand::~FieldAimLightCommand()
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

FieldOpenNearestDoorCommand::~FieldOpenNearestDoorCommand()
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

FieldRunScriptCommand::~FieldRunScriptCommand()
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

FieldDelayCommand::~FieldDelayCommand()
{
}
