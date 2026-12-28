#ifndef SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H

#include "types.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/timed_command_list.h"

class FieldIdleCommandList;
class FieldAnimatedActor;
class FieldActor;
class FieldCharacterActor;
class FieldEnemyActor;
class FieldRigidBody;
class FieldProxyActor;
class FieldLightActor;
struct FieldActorEyes;
struct FieldVec4A;
struct FieldVec4B;
class LibTextureScrollChannel;
class LibImageSequenceChannel;
class LibModel;
class LibUvOffsetEntry;
struct LibMorphTarget;

/** Eye modes of FieldActorEyes; the blinking modes 1 to 7 blink more often the higher they are. */
enum FieldEyeModes
{
    EYE_MODE_OPEN = 0,
    EYE_MODE_BLINK_NORMAL = 4,
    EYE_MODE_CLOSED = 8,
    EYE_MODE_MANUAL = 9
};

/** Kinds of the render channels on a face's materials; FieldMouthCells::mode is the kind of its channel. */
enum FieldFaceChannels
{
    FACE_CHANNEL_EYE_1 = 1,
    FACE_CHANNEL_EYE_2 = 2,
    FACE_CHANNEL_MOUTH_4_SHAPES = 3,
    FACE_CHANNEL_EYELIDS = 4,
    FACE_CHANNEL_MOUTH_FLAP = 5,
    FACE_CHANNEL_MOUTH_STEPPED = 6,
    FACE_CHANNEL_MOUTH_5_SHAPES = 7
};

/** Bits of FieldSetFacePartsCommand's mask: the parts of the face it sets. */
enum FieldFaceParts
{
    FACE_PART_EYE_ROW = 0x1,
    FACE_PART_MOUTH_ROW = 0x2,
    FACE_PART_EYELID = 0x4,
    FACE_PART_MOUTH_SHAPE = 0x8
};

/** Flags of FieldBreakNamedActorCommand. */
enum FieldBreakFlags
{
    BREAK_AT_ONCE = 0x1,
    BREAK_RESET_POSE = 0x2
};

#define LOOK_AT_KEEP_TARGET 0xFFFF

/** Values of FieldAttachActorCommand::key besides a plain object ID. */
enum FieldAttachKeys
{
    ATTACH_KEY_FOLLOW_POSITION = 0x80000000,
    ATTACH_KEY_DETACH = 0xFFFFFFFF
};

/** Morph numbers of an actor's face, as the model data and FieldSetFaceMorphCommand give them. */
enum FieldFaceMorphs
{
    FACE_MORPH_EYELIDS = 0,
    FACE_MORPH_FIRST_MOUTH = 1,
    FACE_MORPH_LAST_MOUTH = 4,
    FACE_MORPH_FIRST_EXPRESSION = 5,
    FACE_MORPH_LAST_EXPRESSION = 10
};

/** Bits of FieldSetActorFeaturesCommand::features; those in ACTOR_FEATURE_ACTOR_FLAGS are actor_flags bits. */
enum FieldActorFeatures
{
    ACTOR_FEATURE_VISIBLE = 0x1,
    ACTOR_FEATURE_PROXY_ANIMATION = 0x40,
    ACTOR_FEATURE_ANIMATE_HIDDEN = 0x80,
    ACTOR_FEATURE_DRAW_BUCKET_7 = 0x100,
    ACTOR_FEATURE_MODELS_VISIBLE = 0x400,
    ACTOR_FEATURE_MODEL_ALPHA_BIT = 0x800,
    ACTOR_FEATURE_SHADOW_ALPHA_WRITE = 0x1000,
    ACTOR_FEATURE_REBUILD_MODELS = 0x2000,
    ACTOR_FEATURE_IGNORE_PLAYER = 0x4000,
    ACTOR_FEATURE_LOAD_RANGE_SCALE = 0x8000,
    ACTOR_FEATURE_TRANSFORM_LOCKED = 0x10000,
    ACTOR_FEATURE_SHADOW_DRAW_BUCKET = 0x200000,
    ACTOR_FEATURE_PLAYER_SHADOW_OFFSET = 0x400000,
    ACTOR_FEATURE_ACTOR_FLAGS = 0xFF9E003E
};

/**
 * States FieldWaitMovementCommand waits on. It stops waiting as soon as one of them ends, or with
 * WAIT_MOVEMENT_UNTIL_ALL_END once they all have.
 */
enum FieldWaitMovementFlags
{
    WAIT_MOVEMENT_MODE_SET = 0x1,
    WAIT_MOVEMENT_STEERING_TO_FOLLOW = 0x2,
    WAIT_MOVEMENT_NOT_BLOCKED = 0x4,
    WAIT_MOVEMENT_NOT_DEFLECTED = 0x8,
    WAIT_MOVEMENT_MOVING = 0x10,
    WAIT_MOVEMENT_UNTIL_ALL_END = 0x80000000
};

/** One key of FieldAppendTrackKeysCommand's records: the time, then the vectors FieldMotionTrack::append takes. */
struct FieldTrackKeyRecord
{
    float time;
    float position[3];
    float in_tangent[3];
    float out_tangent[3];
};

/** The character's own right and left eye, as indices of FieldActorEyes::gaze. */
enum FieldEyeSides
{
    EYE_RIGHT,
    EYE_LEFT,
    EYE_COUNT
};

/**
 * Eyes of an actor: the gaze, which slides both eyes' textures (or the model's texture offset), the picture on those
 * textures and the eyelids. gaze[i] holds an eye's gaze (x, y) and the frames left (w); gaze_rates[i] holds the change
 * per frame (x, y) and the goal (z, w); i is a FieldEyeSides value. On a face model whose eyes share one texture
 * offset, both follow the right eye's gaze.
 */
struct FieldActorEyes
{
    /**
     * @brief Move both eyes' gaze toward new goals over a number of frames, or apply them at once.
     *
     * Applied at once, eye1_scroll takes the right eye's goal and eye2_scroll the left eye's, the other way round from
     * advance_frame, which corrects it the next frame. That never shows: these channels move by whole texels, and the
     * scripts' goals are either smaller than one or the same for both eyes.
     * @param left_x Left eye's x goal.
     * @param left_y Left eye's y goal.
     * @param right_x Right eye's x goal.
     * @param right_y Right eye's y goal.
     * @param frames Frames to take, or zero to apply the goals at once.
     */
    void move_gaze(float left_x, float left_y, float right_x, float right_y, float frames);

    /**
     * @brief Set the eye mode: open, closed, held at a weight, or blinking (modes 1 to 7, more often the higher).
     * @param rate Speed the eyelid moves at, or zero for one.
     * @param target Eyelid weight (and cell) the manual mode holds.
     * @param mode New eye mode.
     */
    void set_mode(float rate, float target, s32 mode);

    /**
     * @brief Advance the eyes by a frame: move the gaze and apply it, show gaze_cell, run the blink and pick the eyelid
     * cell.
     */
    void advance_frame();

    /**
     * @brief Start with the eyes blinking and the gaze centred.
     * @param actor Owning actor.
     * @return The constructed state.
     */
    FieldActorEyes* init_for_actor(FieldAnimatedActor* actor);

    FieldAnimatedActor* actor;
    struct LibMorphTarget* morph;
    LibImageSequenceChannel* cells;
    LibModel* model;
    LibUvOffsetEntry* uv_offset;
    LibTextureScrollChannel* eye2_scroll;
    LibTextureScrollChannel* eye1_scroll;
    LibImageSequenceChannel* gaze_cells;
    u32 gaze_cell;
    float blink_timer;
    float blink_rate;
    float eyelid_goal;
    float eyelid_weight;
    u8 mode;
    u8 blink_frame;
    u8 eye_channel_kind;
    u8 eye_row;
    FieldVec4A gaze[EYE_COUNT];
    FieldVec4A gaze_rates[EYE_COUNT];
};

/**
 * @brief Go back to the actor's idle animation when the list asks for it and the actor isn't playing one.
 * @param list Idle command list.
 */
void refresh_command_list_state(FieldIdleCommandList* list);

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags FieldIdleCommandStartFlags.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags);

/**
 * @brief Drop the actor's idle commands and play its reaction animation.
 * @param actor Actor to update.
 * @return One when it plays, zero while the actor has no motion or idle command list yet.
 */
#ifdef SO3_FIELD_1070
void start_selected_reaction(FieldAnimatedActor* actor);
#else
s32 start_selected_reaction(FieldAnimatedActor* actor);
#endif

/**
 * @brief Set the enemy's flee range and timing and replace the points it flees to.
 * @param actor Enemy to set up.
 * @param sight_range Distance from the player within which the enemy flees.
 * @param chase_interval Ticks between looks at the player.
 * @param chase_speed Flee speed.
 * @param count Number of points.
 * @param points Points as three integer words each.
 */
void set_flee_points(FieldEnemyActor* actor, float sight_range, float chase_interval, float chase_speed, s32 count,
                    const u32* points);

/**
 * @brief Make the enemy's current position its home and set its chase range and timing.
 * @param actor Enemy to set up.
 * @param sight_range Distance from home within which the enemy chases the player.
 * @param chase_interval Ticks between looks at the player.
 * @param chase_speed Chase speed.
 */
void set_chase_home(FieldEnemyActor* actor, float sight_range, float chase_interval, float chase_speed);

/**
 * @brief Set whether the enemy ignores contact with the player.
 * @param actor Enemy to change.
 * @param enabled Nonzero to ignore contact.
 */
#ifdef SO3_FIELD_1070
void set_enemy_ignores_player(FieldEnemyActor* actor, u8 enabled);
#else
void set_enemy_ignores_player(FieldEnemyActor* actor, u32 enabled);
#endif

/**
 * @brief Switch the actor to one of its alternate models, or with key -1 back to its own.
 * @param actor Actor to update.
 * @param key Key of the alternate model, or -1.
 */
void select_model(struct FieldCharacterActor* actor, u32 key);

/**
 * @brief Play the actor's idle animation with its root motion, and go back to its idle key table.
 * @param actor Actor to update.
 */
void queue_idle_animation(FieldAnimatedActor* actor);

/**
 * @brief Set the actor's move speed, and its reflection's.
 * @param object Actor to change.
 * @param value Move speed per frame.
 */
void set_move_speed(FieldCharacterActor* object, float value);

/**
 * @brief Show or hide the actor's reflection.
 * @param object Actor whose reflection changes.
 * @param value True to show it.
 */
void set_character_reflection_visible(FieldCharacterActor* object, bool value);

/**
 * @brief Launch an actor into the air unless it is already airborne.
 * @param object Actor to launch.
 * @param angle Angle from the way the actor faces, in radians; zero launches it straight ahead.
 * @param fall_speed Starting vertical speed.
 * @param forward_speed Speed along that angle. The player ignores both outside events, where the pad moves it.
 */
void launch_actor(FieldActor* object, float angle, float fall_speed, float forward_speed);

/**
 * @brief Unless flags bit 0x4 (keep the key table) is set, go back to the default (or alternate idle) key table and
 *        movement state 0.
 * @param object Actor to reset.
 * @param flags TRACK_UPDATE_ bits.
 */
void reset_key_table(FieldCharacterActor* object, u8 flags);

/**
 * @brief Give a named actor a break flag: break it at once when the flag is already set, otherwise put it back intact.
 * @param object Named actor.
 * @param break_flag Runtime flag recording the break, -1 for none, or -2 to keep the current one.
 */
void set_break_flag(void* object, s32 break_flag);

/**
 * @brief Break a named actor: at once, lifting it away, or by starting the 40-frame break fade unless it is already
 *        breaking.
 * @param object Named actor.
 * @param flags BREAK_AT_ONCE to skip the fade, or zero.
 */
void break_named_actor(FieldRigidBody* object, u32 flags);

/**
 * @brief Push a body: add a direction to its linear momentum, scaled by an amount times its mass over 60.
 * @param actor Body to push.
 * @param direction Direction of the push.
 * @param amount Push strength.
 */
void push_body(FieldRigidBody* actor, const FieldVec4A* direction, float amount);

/**
 * @brief Start the actor's node animation at a time, or stop it there and pose the actor.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation, zero to stop it.
 * @param time Animation time to go to; stopping at a negative one also freezes the pose.
 */
void set_animation_running(FieldProxyActor* actor, u8 enabled, float time);

/**
 * @brief Test whether an actor is still going through one of the map object's doors.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @return Nonzero while the actor is in a door.
 */
s32 is_actor_using_door(void* context, s32 selector);

/**
 * @brief Close at once the first door in use within 200 units of an actor.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param sound Close sound: a sound number, 0 for the door's own or -1 for none.
 * @return Zero.
 */
s32 close_door_near_actor(void* context, s32 selector, u32 sound);

/**
 * @brief Have an actor open the nearest free door within 300 units and walk through it.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param sound Open sound: a sound number, 0 for the door's own or -1 for none.
 * @return 1 when the actor opens a door; otherwise 0.
 */
s32 open_nearest_door(void* context, s32 selector, u32 sound);

/**
 * @brief Make the actor's light look at an object, or stop it.
 * @param actor Light actor.
 * @param node Object to look at, or null to stop.
 * @param offset Offset from the object.
 * @return Zero when the actor has no light to aim, otherwise one.
 */
#ifdef SO3_FIELD_1070
void light_look_at_object(FieldLightActor* actor, FieldObject* node, const FieldVec4A* offset);
#else
s32 light_look_at_object(FieldLightActor* actor, FieldObject* node, const FieldVec4A* offset);
#endif

/**
 * @brief Set up an object sound: its id, sound and play values, and the object and named entry to play it from.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param source Object to play from.
 * @param name Name of the object's scene entry, 16 characters, or null for the object's transform.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param pitch Pitch bend, 0x2000 for an octave.
 * @param fade_in Fade-in frames.
 */
void setup_object_sound(FieldSoundObject* object, u32 id, const FieldObject* source, const void* name, u32 sound,
                   u32 volume, u32 pitch, u32 fade_in);

/**
 * @brief Change the volume, pan and pitch of the sound with an id, five updates from now.
 * @param list Field sound list.
 * @param id Sound id.
 * @param volume New volume.
 * @param pan New pan; a sound played from an emitter keeps its own.
 * @param pitch New pitch bend, 0x2000 for an octave.
 * @param frames Frames the change takes.
 */
void change_sound_by_id(FieldSoundList* list, s32 id, u32 volume, u32 pan, u32 pitch, u32 frames);

/**
 * @brief Stop the sound with an id.
 * @param list Field sound list.
 * @param id Sound id.
 * @param fade_out Fade-out frames, or zero to stop it at once.
 */
void stop_sound_by_id(FieldSoundList* list, s32 id, u32 fade_out);

/** Queued command appending a copied list of keys to the actor's motion track. */
class FieldAppendTrackKeysCommand : public FieldCommandNode
{
public:
    /** @brief Start with no keys. */
    FieldAppendTrackKeysCommand()
    {
        code = FIELD_COMMAND_APPEND_TRACK_KEYS;
        records = 0;
        record_count = 0;
    }

    /** @brief Release the copied keys. */
    virtual ~FieldAppendTrackKeysCommand();

    /**
     * @brief Append the keys to the actor's motion track, retrying every frame until it has one.
     * @return One once appended, zero while the actor has no track.
     */
    virtual s32 execute();

    void* records;
    s32 record_count;
};

/** @brief Release the copied keys. */
inline FieldAppendTrackKeysCommand::~FieldAppendTrackKeysCommand()
{
    if (records)
    {
#ifdef SO3_FIELD_1070
        g_field_context_ref->context->field_heap->release(records);
#else
        resident_heap_release(records);
#endif
    }
}

/** Queued command waiting for the actor's alpha fade to finish. */
class FieldWaitAlphaFadeCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitAlphaFadeCommand()
    {
        code = FIELD_COMMAND_WAIT_ALPHA_FADE;
    }

    virtual ~FieldWaitAlphaFadeCommand();

    /**
     * @brief Wait while the actor has ACTOR_FLAG_ALPHA_FADING.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command fading the actor's alpha (the w of its colour) over a duration. */
class FieldAlphaFadeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the target alpha, the blend mode and the duration.
     * @param alpha Alpha to reach.
     * @param blend_mode Blend mode the actor draws with while it fades and after.
     * @param duration Frames the fade takes.
     */
    FieldAlphaFadeCommand(float alpha, u32 blend_mode, float duration);

    virtual ~FieldAlphaFadeCommand();

    /**
     * @brief Step the actor's alpha toward the target.
     * @return One when complete, otherwise zero.
     */
    virtual s32 execute();

    float target_alpha;
    float start_alpha;
    u32 blend_mode;
    float duration;
    float elapsed;
};

/** Queued command removing the actor from the field. */
class FieldRemoveActorCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldRemoveActorCommand()
    {
        code = FIELD_COMMAND_REMOVE_ACTOR;
    }

    virtual ~FieldRemoveActorCommand();

    /**
     * @brief Detach and release the actor.
     * @return Always one.
     */
    virtual s32 execute();
};

/** Queued command delaying the rest of its command list, an actor's or its idle commands'. */
class FieldDelayCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the delay.
     * @param timer Frames to wait.
     */
    FieldDelayCommand(float timer)
    {
        code = FIELD_COMMAND_DELAY;
        delay = timer;
    }

    virtual ~FieldDelayCommand();

    /**
     * @brief Hold back the rest of the command list for the delay.
     * @return Always one.
     */
    virtual s32 execute();

    float delay;
};

/** Command list an actor runs its queued script commands from. */
class FieldActorCommandList : public FieldCommandList
{
public:
    virtual ~FieldActorCommandList();

    /**
     * @brief Report whether the list is waiting or has commands left, not counting a lone footprint command.
     * @return One while it is busy, otherwise zero.
     */
    virtual s32 is_busy();

    FieldActor* actor;
};

/**
 * @brief Get the actor that runs a queued command.
 * @param command Command on the actor's command list.
 * @return The list's actor.
 */
inline FieldActor* command_actor(const FieldCommandNode* command)
{
    return static_cast<FieldActorCommandList*>(command->owner)->actor;
}

/**
 * @brief Make a command run again next frame.
 * @param list Command list the command is on.
 * @return Zero, for the command to return.
 */
inline s32 retry_next_frame(FieldActorCommandList* list)
{
    list->delay = 1.0f;
    return 0;
}

/** Object sound a script starts on an actor: it is kept when the field's sounds stop, and starts again on resume. */
class FieldActorCommandSound : public FieldSoundObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Keep the sound when it is stopped. */
    FieldActorCommandSound()
    {
        keep_on_stop = 1;
    }

    virtual ~FieldActorCommandSound();

    u8 unk6c[4];
};

/** Sound a script starts where a track actor stands. */
class FieldTrackActorSound : public FieldPlacedSound
{
public:
    /** @brief Mark the sound as owned by an object. */
    FieldTrackActorSound()
    {
        kind_flags |= SOUND_KIND_OWNED;
    }

    virtual ~FieldTrackActorSound();

    u32 object_id;
};

/** Queued command rebuilding the actor's motion track and starting it with start_track_mode. */
class FieldStartTrackCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the track flags and remember whether an event is running.
     * @param flags TRACK_UPDATE_ bits passed to start_track_mode; TRACK_UPDATE_KEEP_KEY_TABLE also makes the rebuild
     *        reuse the track.
     * @param lean_scale How far a character leans into turns.
     */
#ifdef SO3_FIELD_1070
    FieldStartTrackCommand(u8 flags, float lean_scale)
    {
        code = FIELD_COMMAND_START_TRACK;
        this->flags = flags;
        this->lean_scale = lean_scale;
    }
#else
    FieldStartTrackCommand(u8 flags, float lean_scale);
#endif

    virtual ~FieldStartTrackCommand();

    /**
     * @brief Start the track once the actor has one and isn't held by an event the command didn't start in.
     * @return One on completion, zero while waiting.
     */
    virtual s32 execute();

    u8 flags;
    float lean_scale;
#ifndef SO3_FIELD_1070
    u8 during_event : 1;
    u8 unk24_1_7 : 7;
#endif
};

/** Queued command showing or hiding a named entry of the actor's scene. */
class FieldShowSceneEntryCommand : public FieldCommandNode
{
public:
    /**
     * @brief Copy the entry name and store the setting.
     * @param show True to show the entry, false to hide it.
     * @param words Entry name, 16 bytes.
     */
    FieldShowSceneEntryCommand(bool show, const u32* words)
    {
        code = FIELD_COMMAND_SHOW_SCENE_ENTRY;
        this->show = show;
        memcpy(entry_name, words, sizeof(entry_name));
        name_terminator = 0;
    }

    virtual ~FieldShowSceneEntryCommand();

    /**
     * @brief Show or hide the entry.
     * @return One once the actor is loaded and shown, zero before.
     */
    virtual s32 execute();

    u8 entry_name[16];
    u8 name_terminator;
    u8 show : 1;
    u8 unk2d_1_7 : 7;
};

/** Queued command setting the actor's light mask. */
class FieldSetLightMaskCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the mask.
     * @param value Light mask.
     */
    FieldSetLightMaskCommand(u32 value)
    {
        code = FIELD_COMMAND_SET_LIGHT_MASK;
        mask = value;
    }

    virtual ~FieldSetLightMaskCommand();

    /**
     * @brief Set the actor's light mask.
     * @return Always one.
     */
    virtual s32 execute();

    u32 mask;
};

/** Queued command setting the start delay of the actor's link physics. */
class FieldSetPhysicsDelayCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the delay.
     * @param delay Ticks before the physics starts, or negative to keep it stopped.
     */
    FieldSetPhysicsDelayCommand(float delay)
    {
        code = FIELD_COMMAND_SET_PHYSICS_DELAY;
        this->delay = delay;
    }

    virtual ~FieldSetPhysicsDelayCommand();

    /**
     * @brief Set the delay on the owning actor.
     * @return Always one.
     */
    virtual s32 execute();

    float delay;
};

/** Queued command setting the actor's draw layers. */
class FieldSetDrawLayersCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param layers Draw layer bits.
     */
    FieldSetDrawLayersCommand(u32 layers)
    {
        code = FIELD_COMMAND_SET_DRAW_LAYERS;
        this->layers = layers;
    }

    virtual ~FieldSetDrawLayersCommand();

    /**
     * @brief Set the actor's draw layers.
     * @return Always one.
     */
    virtual s32 execute();

    u32 layers;
};

/** Queued command switching the actor to one of its alternate models, or back to its own. */
class FieldSelectModelCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param key Key of the alternate model, or -1 for the actor's own.
     */
    FieldSelectModelCommand(u32 key)
    {
        code = FIELD_COMMAND_SELECT_MODEL;
        this->key = key;
    }

    virtual ~FieldSelectModelCommand();

    /**
     * @brief Switch to the model.
     * @return Always one.
     */
    virtual s32 execute();

    u32 key;
};

/** Queued command appending a command to the actor's idle commands once it has that list. */
class FieldAppendIdleCommandCommand : public FieldCommandNode
{
public:
    /**
     * @brief Hold the command to append.
     * @param command Idle command to append.
     */
    FieldAppendIdleCommandCommand(FieldListObject* command)
    {
        code = FIELD_COMMAND_START_ANIMATION;
        this->command = command;
        appended = 0;
    }

    /** @brief Delete the held command unless the list took it. */
    virtual ~FieldAppendIdleCommandCommand();

    /**
     * @brief Append the command to the actor's idle commands.
     * @return One once appended, zero while the actor has no list.
     */
    virtual s32 execute();

    FieldListObject* command;
    u8 appended : 1;
    u8 unk20_1_7 : 7;
};

/** Queued command setting the eye and mouth pictures, the eyelids and the mouth's shape. */
class FieldSetFacePartsCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the values and the parts to set.
     * @param value One byte for each part, lowest first.
     * @param mask FACE_PART_ bits of the parts to set.
     */
    FieldSetFacePartsCommand(u32 value, u32 mask)
    {
        code = FIELD_COMMAND_SET_FACE_PARTS;
        values = value;
        this->mask = mask;
    }

    virtual ~FieldSetFacePartsCommand();

    /**
     * @brief Set each part the mask picks that the actor has.
     * @return Always one.
     */
    virtual s32 execute();

    u32 values;
    u32 mask;
};

/** Queued command giving a named actor a break flag. */
class FieldSetBreakFlagCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the break flag.
     * @param flag Runtime flag recording the break, -1 for none, or -2 to keep the current one.
     */
    FieldSetBreakFlagCommand(u32 flag)
    {
        code = FIELD_COMMAND_SET_BREAK_FLAG;
        break_flag = flag;
    }

    virtual ~FieldSetBreakFlagCommand();

    /**
     * @brief Give the named actor the break flag with set_break_flag.
     * @return Always one.
     */
    virtual s32 execute();

    s32 break_flag;
};

/** Queued command putting a light actor back to its first position, rotation, intensity and colour. */
class FieldRestoreLightCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the restore mask.
     * @param mask FieldLightParts to restore.
     */
    FieldRestoreLightCommand(u32 mask)
    {
        code = FIELD_COMMAND_RESTORE_LIGHT;
        this->mask = mask;
    }

    virtual ~FieldRestoreLightCommand();

    /**
     * @brief Put the selected parts of the light actor back to their first values.
     * @return Always one.
     */
    virtual s32 execute();

    u32 mask;
};

/** Queued command picking the picture on the eye textures the gaze moves. */
class FieldSetGazeCellCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param cell Cell index.
     */
    FieldSetGazeCellCommand(u32 cell)
    {
        code = FIELD_COMMAND_SET_GAZE_CELL;
        this->cell = cell;
    }

    virtual ~FieldSetGazeCellCommand();

    /**
     * @brief Show the cell, when the actor has eyes.
     * @return Always one.
     */
    virtual s32 execute();

    u32 cell;
};

/** Queued command moving the gaze of the actor's eyes. */
class FieldMoveGazeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store where both eyes look and how long they take.
     * @param left_x Left eye's x goal.
     * @param left_y Left eye's y goal.
     * @param right_x Right eye's x goal.
     * @param right_y Right eye's y goal.
     * @param frames Frames to take, or zero to apply the goals at once.
     */
    FieldMoveGazeCommand(float left_x, float left_y, float right_x, float right_y, float frames)
    {
        code = FIELD_COMMAND_MOVE_GAZE;
        this->left_x = left_x;
        this->left_y = left_y;
        this->right_x = right_x;
        this->right_y = right_y;
        this->frames = frames;
    }

    virtual ~FieldMoveGazeCommand();

    /**
     * @brief Start moving the gaze, when the actor has eyes.
     * @return Always one.
     */
    virtual s32 execute();

    float left_x;
    float left_y;
    float right_x;
    float right_y;
    float frames;
};

/** Queued command attaching the actor to an object, or to one of its named scene entries, or detaching it. */
class FieldAttachActorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the object and the entry name.
     * @param key Object ID, with ATTACH_KEY_FOLLOW_POSITION to follow the position only, or ATTACH_KEY_DETACH.
     * @param source Entry name, or null for the object itself.
     */
    FieldAttachActorCommand(u32 key, const char* source)
    {
        code = FIELD_COMMAND_ATTACH_ACTOR;
        this->key = key;

        if (source == 0)
        {
            memset(name, 0, sizeof(name));
        }
        else
        {
            memcpy(name, source, sizeof(name));
        }
    }

    virtual ~FieldAttachActorCommand();

    /**
     * @brief Attach the actor to the object, or detach it.
     * @return Always one.
     */
    virtual s32 execute();

    u32 key;
    char name[0x11];
};

/** Queued command setting the script a named actor runs when it wakes up. */
class FieldSetWakeScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the script offset.
     * @param script_offset Offset of the wake script.
     */
    FieldSetWakeScriptCommand(u32 script_offset)
    {
        code = FIELD_COMMAND_SET_WAKE_SCRIPT;
        this->script_offset = script_offset;
    }

    virtual ~FieldSetWakeScriptCommand();

    /**
     * @brief Set the wake script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 script_offset;
};

/** Queued command setting the script a named actor runs when it breaks. */
class FieldSetBreakScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the script offset.
     * @param script_offset Offset of the break script.
     */
    FieldSetBreakScriptCommand(u32 script_offset)
    {
        code = FIELD_COMMAND_SET_BREAK_SCRIPT;
        this->script_offset = script_offset;
    }

    virtual ~FieldSetBreakScriptCommand();

    /**
     * @brief Set the break script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 script_offset;
};

/** Queued command queueing the actor's idle animation. */
class FieldQueueIdleAnimationCommand : public FieldCommandNode
{
public:
    FieldQueueIdleAnimationCommand()
    {
        code = FIELD_COMMAND_QUEUE_IDLE_ANIMATION;
    }

    virtual ~FieldQueueIdleAnimationCommand();

    /**
     * @brief Queue the actor's idle animation.
     * @return Always one.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor to stop turning, then playing its reaction animation. */
class FieldWaitThenReactCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitThenReactCommand()
    {
        code = FIELD_COMMAND_WAIT_THEN_REACT;
    }

    virtual ~FieldWaitThenReactCommand();

    /**
     * @brief Wait until the actor stops turning, then start its reaction.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command changing the volume and pitch of the sound with an id. */
class FieldChangeSoundCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the sound id and its new settings.
     * @param sound_id Sound id.
     * @param new_volume New volume.
     * @param new_pitch New pitch bend, 0x2000 for an octave.
     * @param change_frames Frames the change takes.
     */
    FieldChangeSoundCommand(u32 sound_id, u32 new_volume, u32 new_pitch, u32 change_frames)
    {
        code = FIELD_COMMAND_CHANGE_SOUND;
        id = sound_id;
        volume = new_volume;
        pitch_bend = new_pitch;
        frames = change_frames;
    }

    virtual ~FieldChangeSoundCommand();

    /**
     * @brief Change the sound; one without an emitter also moves back to the centre.
     * @return Always one.
     */
    virtual s32 execute();

    s32 id;
    u32 volume;
    u32 pitch_bend;
    u32 frames;
};

/** Queued command stopping the sound with an id, or fading it out. */
class FieldStopSoundCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the sound id and its fade-out.
     * @param sound_id Sound id.
     * @param fade_out Fade-out frames, or zero to stop it at once.
     */
    FieldStopSoundCommand(u32 sound_id, u32 fade_out)
    {
        code = FIELD_COMMAND_STOP_SOUND;
        id = sound_id;
        fade_out_frames = fade_out;
    }

    virtual ~FieldStopSoundCommand();

    /**
     * @brief Stop the sound.
     * @return Always one.
     */
    virtual s32 execute();

    s32 id;
    u32 fade_out_frames;
};

/** Queued command starting a sound on the actor. */
class FieldPlaySoundCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the sound's id and play values and copy the entry name, or clear it.
     * @param sound_id Sound id, for the commands that change or stop it.
     * @param sound_number Sound number, with the bank kind in the top byte.
     * @param sound_volume Volume before the sound volume setting.
     * @param pitch Pitch bend, 0x2000 for an octave.
     * @param fade_in Fade-in frames.
     * @param source Name of the actor's scene entry to play from, or null.
     */
    FieldPlaySoundCommand(u32 sound_id, u32 sound_number, u32 sound_volume, u32 pitch, u32 fade_in, const char* source)
    {
        code = FIELD_COMMAND_PLAY_SOUND;
        id = sound_id;
        sound = sound_number;
        volume = sound_volume;
        pitch_bend = pitch;
        fade_in_frames = fade_in;

        if (source)
        {
            memcpy(name, source, sizeof(name) - 1);
            name[sizeof(name) - 1] = 0;
        }
        else
        {
            memset(name, 0, sizeof(name));
        }
    }

    virtual ~FieldPlaySoundCommand();

    /**
     * @brief Start the sound on the actor.
     * @return Always one.
     */
    virtual s32 execute();

    u32 id;
    u32 sound;
    s32 volume;
    u32 pitch_bend;
    u32 fade_in_frames;
    char name[17];
};

/** Queued command opening, closing, holding or blinking the actor's eyes. */
class FieldSetEyeModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the rate, mode and target.
     * @param rate Speed the eyelid moves at, or zero for one.
     * @param mode New eye mode, an FieldEyeModes value.
     * @param target Eyelid weight the manual mode holds, stored as a float.
     */
    FieldSetEyeModeCommand(float rate, s32 mode, s32 target)
    {
        code = FIELD_COMMAND_SET_EYE_MODE;
        this->rate = rate;
        this->mode = mode;
        this->target = target;
    }

    virtual ~FieldSetEyeModeCommand();

    /**
     * @brief Set the eye mode, when the actor has eyes.
     * @return Always one.
     */
    virtual s32 execute();

    float rate;
    s32 mode;
    float target;
};

/** Queued command fading one of the actor's mouth or expression morphs to a weight. */
class FieldSetFaceMorphCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the morph slot and the fade.
     * @param slot FieldFaceMorphs number of a mouth or expression morph.
     * @param goal_weight Weight to fade the morph to.
     * @param fade_frames Frames the fade takes, or zero to set the weight at once.
     */
    FieldSetFaceMorphCommand(u32 slot, float goal_weight, float fade_frames)
    {
        code = FIELD_COMMAND_SET_FACE_MORPH;
        this->slot = slot;
        this->goal_weight = goal_weight;
        frames = fade_frames;
    }

    virtual ~FieldSetFaceMorphCommand();

    /**
     * @brief Start the morph's fade toward the weight.
     * @return One when the slot had a morph, otherwise whether the actor is active.
     */
    virtual s32 execute();

    u32 slot;
    float goal_weight;
    float frames;
};

/** Queued command aiming a light actor's light at an object, or letting it go. */
class FieldAimLightCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the object and the offset.
     * @param key Object ID, or negative to stop aiming.
     * @param offset Offset from the object.
     */
    FieldAimLightCommand(s32 key, const FieldVec4A& offset)
    {
        code = FIELD_COMMAND_AIM_LIGHT;
        this->key = key;
        this->offset = offset;
    }

    virtual ~FieldAimLightCommand();

    /**
     * @brief Aim the light at the object, or stop aiming it.
     * @return Zero while the actor has no light to aim, otherwise one.
     */
    virtual s32 execute();

    s32 key;
    FieldVec4A offset;
};

/** Queued command setting a light actor's intensity at once or fading it there over a duration. */
class FieldFadeLightIntensityCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the intensity and the duration.
     * @param intensity Intensity to reach.
     * @param ticks Fade duration in ticks; zero sets it at once.
     */
    FieldFadeLightIntensityCommand(float intensity, float ticks)
    {
        code = FIELD_COMMAND_FADE_LIGHT_INTENSITY;
        target_intensity = intensity;
        duration = ticks;
    }

    virtual ~FieldFadeLightIntensityCommand();

    /**
     * @brief Set the intensity at once or start fading it.
     * @return Always one.
     */
    virtual s32 execute();

    float target_intensity;
    float duration;
};

/** Queued command holding a rigid body asleep, or letting it go with a push along a direction. */
class FieldHoldBodyCommand : public FieldCommandNode
{
public:
    inline FieldHoldBodyCommand(bool flag, float amount, const FieldVec4A& direction);

    virtual ~FieldHoldBodyCommand();

    /**
     * @brief Set the body's asleep and held bits, and push it when letting it go.
     * @return Always one.
     */
    virtual s32 execute();

    float amount;
    FieldVec4A direction;
    u8 hold : 1;
    u8 unk30_1_7 : 7;
};

/** Queued command breaking a named actor, or resetting its rigid body to the initial pose. */
class FieldBreakNamedActorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the flags.
     * @param flags FieldBreakFlags.
     */
    FieldBreakNamedActorCommand(u32 flags)
    {
        code = FIELD_COMMAND_BREAK_NAMED_ACTOR;
        this->flags = flags;
    }

    virtual ~FieldBreakNamedActorCommand();

    /**
     * @brief Put the actor back in its initial pose for BREAK_RESET_POSE, otherwise break it.
     * @return Always one.
     */
    virtual s32 execute();

    u32 flags;
};

/** Queued command selecting the actor's motion set. */
class FieldSelectMotionSetCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param motion_set Motion set, or -1 for the shared one.
     */
    FieldSelectMotionSetCommand(u32 motion_set)
    {
        code = FIELD_COMMAND_SELECT_MOTION_SET;
        this->motion_set = motion_set;
    }

    virtual ~FieldSelectMotionSetCommand();

    /**
     * @brief Select the motion set, or the shared one for -1.
     * @return Always one.
     */
    virtual s32 execute();

    u32 motion_set;
};

/** Queued command applying settings to the actor's look-at helper. */
class FieldLookAtCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the packed target and the look-at speeds.
     * @param packed Object ID to look at in the low half (LOOK_AT_KEEP_TARGET keeps the current one), then the mode and flag bytes.
     * @param distance Farthest distance the actor turns to its target from.
     * @param head_rate Speed the head turns at.
     * @param gesture_speed Speed of the nod or shake gesture.
     */
    FieldLookAtCommand(u32 packed, float distance, float head_rate, float gesture_speed)
    {
        code = FIELD_COMMAND_LOOK_AT;
        this->packed = packed;
        reach = distance;
        turn_rate = head_rate;
        gesture_rate = gesture_speed;
    }

    virtual ~FieldLookAtCommand();

    /**
     * @brief Apply the settings to the look-at helper.
     * @return Always one.
     */
    virtual s32 execute();

    u32 packed;
    float reach;
    float turn_rate;
    float gesture_rate;
};

/** Queued command setting or clearing actor features selected by a mask. */
class FieldSetActorFeaturesCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the features and what to do with them.
     * @param features FieldActorFeatures bits and ACTOR_FLAG_ bits.
     * @param scalar Animation time, load range scale or shadow offset, for the features that take one.
     * @param enable Nonzero to set the features, zero to clear them.
     */
    FieldSetActorFeaturesCommand(u32 features, float scalar, bool enable)
    {
        code = FIELD_COMMAND_SET_ACTOR_FEATURES;
        this->features = features;
        this->enable = enable;
        this->scalar = scalar;
    }

    virtual ~FieldSetActorFeaturesCommand();

    /**
     * @brief Set or clear the alpha bit the actor's color models draw with, unless the renderer's extra pass is on.
     * @param actor Actor whose models change.
     */
    void set_models_alpha_bit(FieldActor* actor);

    /** @brief Set how far the player's shadows are drawn above the ground, or go back to the normal distance. */
    void set_player_shadow_offset();

    /**
     * @brief Set or clear the selected features, retrying every frame while a feature needs the actor ready.
     * @return One once applied, zero while waiting.
     */
    virtual s32 execute();

    u32 features;
    float scalar;
    bool enable;
};

/** Queued command waiting for the actor's colour fade to finish. */
class FieldWaitColorFadeCommand : public FieldCommandNode
{
public:
    FieldWaitColorFadeCommand()
    {
        code = FIELD_COMMAND_WAIT_COLOR_FADE;
    }

    virtual ~FieldWaitColorFadeCommand();

    /**
     * @brief Wait for the colour fade to finish.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command fading the actor's colour. */
class FieldColorFadeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the colours and the duration.
     * @param from Start colour.
     * @param to End colour.
     * @param duration Frames the fade takes.
     */
    FieldColorFadeCommand(const FieldVec4A& from, const FieldVec4A& to, float duration)
    {
        set_code(FIELD_COMMAND_COLOR_FADE);
        start.set(from);
        end.set(to);
        delta = end - start;
        this->duration = duration;
        elapsed = 0.0f;
    }

    virtual ~FieldColorFadeCommand();

    /**
     * @brief Fade the colour toward the end colour.
     * @return One once the end colour is reached, zero while fading.
     */
    virtual s32 execute();

    FieldVec4B start;
    FieldVec4B end;
    FieldVec4B delta;
    float duration;
    float elapsed;
};

/** Queued command waiting for the actor to land. */
class FieldWaitLandingCommand : public FieldCommandNode
{
public:
    FieldWaitLandingCommand()
    {
        code = FIELD_COMMAND_WAIT_LANDING;
    }

    virtual ~FieldWaitLandingCommand();

    /**
     * @brief Wait for the actor to land.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command launching the actor into a jump. */
class FieldJumpCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the angle and the speeds.
     * @param angle Angle from the way the actor faces, in radians.
     * @param fall_speed Starting vertical speed; negative goes up.
     * @param forward_speed Forward speed.
     */
    FieldJumpCommand(float angle, float fall_speed, float forward_speed)
    {
        code = FIELD_COMMAND_JUMP;
        this->angle = angle;
        this->fall_speed = fall_speed;
        this->forward_speed = forward_speed;
    }

    virtual ~FieldJumpCommand();

    /**
     * @brief Launch the actor unless it is already airborne.
     * @return Always one.
     */
    virtual s32 execute();

    float angle;
    float fall_speed;
    float forward_speed;
};

/** Queued command closing at once the first door in use near the actor on the current map. */
class FieldCloseNearbyDoorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the close sound.
     * @param sound Close sound: a sound number, 0 for the door's own or -1 for none.
     */
    FieldCloseNearbyDoorCommand(u32 sound)
    {
        code = FIELD_COMMAND_CLOSE_NEARBY_DOOR;
        close_sound = sound;
    }

    virtual ~FieldCloseNearbyDoorCommand();

    /**
     * @brief Close the door with close_door_near_actor.
     * @return Always one.
     */
    virtual s32 execute();

    u32 close_sound;
};

/** Queued command waiting while the actor is still going through one of the current map's doors. */
class FieldWaitDoorCommand : public FieldCommandNode
{
public:
    FieldWaitDoorCommand()
    {
        code = FIELD_COMMAND_WAIT_DOOR;
    }

    virtual ~FieldWaitDoorCommand();

    /**
     * @brief Wait while is_actor_using_door says the actor is in a door.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command having the actor open the nearest free door of the current map within 300 units. */
class FieldOpenNearestDoorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the open sound.
     * @param sound Open sound: a sound number, 0 for the door's own or -1 for none.
     */
    FieldOpenNearestDoorCommand(u32 sound)
    {
        code = FIELD_COMMAND_OPEN_NEAREST_DOOR;
        open_sound = sound;
    }

    virtual ~FieldOpenNearestDoorCommand();

    /**
     * @brief Open the door with open_nearest_door.
     * @return Always one.
     */
    virtual s32 execute();

    u32 open_sound;
};

/** Queued command setting the actor's touch script. */
class FieldSetTouchScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param script_offset Touch script offset.
     */
    FieldSetTouchScriptCommand(u32 script_offset)
    {
        code = FIELD_COMMAND_SET_TOUCH_SCRIPT;
        this->script_offset = script_offset;
    }

    virtual ~FieldSetTouchScriptCommand();

    /**
     * @brief Set the touch script; an enemy also reads its battle record from it once.
     * @return Always one.
     */
    virtual s32 execute();

    u32 script_offset;
};

/** Queued command setting the actor's talk script. */
class FieldSetTalkScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting.
     * @param script_offset Talk script offset.
     */
    FieldSetTalkScriptCommand(u32 script_offset)
    {
        code = FIELD_COMMAND_SET_TALK_SCRIPT;
        this->script_offset = script_offset;
    }

    virtual ~FieldSetTalkScriptCommand();

    /**
     * @brief Set the talk script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 script_offset;
};

/** Queued command dropping the actor's idle commands and going back to its idle animation. */
class FieldRestartIdleCommandsCommand : public FieldCommandNode
{
public:
    FieldRestartIdleCommandsCommand()
    {
        code = FIELD_COMMAND_RESTART_IDLE_COMMANDS;
    }

    virtual ~FieldRestartIdleCommandsCommand();

    /**
     * @brief Drop the idle commands and start the idle animation once the actor is active.
     * @return One once done, zero while waiting.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor's idle commands to finish. */
class FieldWaitIdleCommandsCommand : public FieldCommandNode
{
public:
    FieldWaitIdleCommandsCommand()
    {
        code = FIELD_COMMAND_WAIT_IDLE_COMMANDS;
    }

    virtual ~FieldWaitIdleCommandsCommand();

    /**
     * @brief Wait until the actor is active and its idle command list isn't running.
     * @return One once ready, zero while waiting.
     */
    virtual s32 execute();
};

/** Queued command starting the actor's queued idle commands. */
class FieldStartIdleCommandsCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the setting. The command shares its code with start_animation instead of using its own opcode, 0x30.
     * @param options FieldIdleCommandStartFlags.
     */
    FieldStartIdleCommandsCommand(u32 options)
    {
        code = FIELD_COMMAND_START_ANIMATION;
        this->options = options;
    }

    virtual ~FieldStartIdleCommandsCommand();

    /**
     * @brief Start the idle commands with start_queued_commands once the actor is active.
     * @return One once started, zero while waiting.
     */
    virtual s32 execute();

    u32 options;
};

/** Queued command setting the repeat mode of the actor's motion track. */
class FieldSetTrackRepeatModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the repeat mode.
     * @param mode Track repeat mode.
     */
    FieldSetTrackRepeatModeCommand(u8 mode)
    {
        code = FIELD_COMMAND_SET_TRACK_REPEAT_MODE;
        repeat_mode = mode;
    }

    virtual ~FieldSetTrackRepeatModeCommand();

    /**
     * @brief Set the repeat mode of the actor's motion track, retrying every frame until it has one.
     * @return One once set, zero while the actor has no track.
     */
    virtual s32 execute();

    u8 repeat_mode;
};

/** Queued command setting an enemy's behavior and its parameters. */
class FieldSetEnemyBehaviorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the behavior, its range and timing and the optional point list.
     * @param behavior Behavior, a FieldEnemyBehavior.
     * @param range Distance within which the enemy chases or flees.
     * @param speed Chase or flee speed.
     * @param interval Ticks between looks at the player.
     * @param point_count Number of three-word points in the list.
     * @param points Points to flee to, or null.
     */
    FieldSetEnemyBehaviorCommand(u32 behavior, float range, float speed, float interval, u32 point_count, const u32* points)
    {
        code = FIELD_COMMAND_SET_ENEMY_BEHAVIOR;
        this->behavior = behavior;
        sight_range = range;
        chase_speed = speed;
        chase_interval = interval;
        this->point_count = point_count;
        this->points = points;
    }

    virtual ~FieldSetEnemyBehaviorCommand();

    /**
     * @brief Set the enemy behavior and apply its parameters.
     * @return Always one.
     */
    virtual s32 execute();

    u32 behavior;
    float sight_range;
    float chase_speed;
    float chase_interval;
    u32 point_count;
    const u32* points;
};

/** Queued command scaling the actor. */
class FieldScaleCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the target scale and the duration.
     * @param x Scale x.
     * @param y Scale y.
     * @param z Scale z.
     * @param duration Frames the change takes.
     */
    FieldScaleCommand(float x, float y, float z, float duration)
    {
        code = FIELD_COMMAND_SCALE;
        target_scale.x = x;
        target_scale.y = y;
        target_scale.z = z;
        target_scale.w = 1.0f;
        this->duration = duration;
        elapsed = 0;
    }

    virtual ~FieldScaleCommand();

    /**
     * @brief Step the actor's scale toward the target scale.
     * @return One once the target scale is reached, zero while scaling.
     */
    virtual s32 execute();

    FieldVec4A target_scale;
    FieldVec4B start_scale;
    float duration;
    float elapsed;
};

/** Queued command turning the actor toward an object. */
class FieldFaceObjectCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the object, the duration and the offset.
     * @param key Object ID.
     * @param duration Seconds the turn takes.
     * @param offset Offset from the object.
     */
    FieldFaceObjectCommand(s32 key, float duration, const FieldVec4A& offset)
    {
        code = FIELD_COMMAND_FACE_OBJECT;
        this->key = key;
        this->duration = duration;
        this->offset = offset;
    }

    virtual ~FieldFaceObjectCommand();

    /**
     * @brief Start turning the actor toward the object.
     * @return Always one.
     */
    virtual s32 execute();

    s32 key;
    float duration;
    FieldVec4A offset;
};

/** Queued command turning the actor towards a heading or a direction. */
class FieldTurnCommand : public FieldCommandNode
{
public:
    /**
     * @brief Turn towards a heading.
     * @param heading Heading in radians.
     * @param duration Frames the turn takes.
     */
    FieldTurnCommand(float heading, float duration)
    {
        code = FIELD_COMMAND_TURN;
        this->heading = heading;
        this->duration = duration;
        use_direction = 0;
    }

    /**
     * @brief Turn towards a direction.
     * @param direction Direction to face.
     * @param duration Frames the turn takes.
     */
    FieldTurnCommand(const FieldVec4A& direction, float duration)
    {
        code = FIELD_COMMAND_TURN;
        this->direction.set(direction);
        this->duration = duration;
        use_direction = 1;
    }

    virtual ~FieldTurnCommand();

    /**
     * @brief Start the turn and clear the actor's facing.
     * @return Always one.
     */
    virtual s32 execute();

    float heading;
    float duration;
    FieldVec4B direction;
    u8 use_direction : 1;
    u8 unk40_1_7 : 7;
};

/** Queued command setting the actor's move speed. */
class FieldSetMoveSpeedCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the speed.
     * @param speed_per_frame Move speed per frame.
     */
    FieldSetMoveSpeedCommand(float speed_per_frame)
    {
        code = FIELD_COMMAND_SET_MOVE_SPEED;
        speed = speed_per_frame;
    }

    virtual ~FieldSetMoveSpeedCommand();

    /**
     * @brief Set the actor's move speed with set_move_speed.
     * @return Always one.
     */
    virtual s32 execute();

    float speed;
};

/** Queued command moving the actor to a position. */
class FieldSetPositionCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the position.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     */
    FieldSetPositionCommand(float x, float y, float z)
    {
        code = FIELD_COMMAND_SET_POSITION;
        position.x = x;
        position.y = y;
        position.z = z;
    }

    virtual ~FieldSetPositionCommand();

    /**
     * @brief Move the actor to the position; character actors also restart their landing timer at 10.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A position;
};

/** Queued command starting a script for the actor. */
class FieldRunScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the script offset.
     * @param script_offset Offset of the script.
     */
    FieldRunScriptCommand(u32 script_offset)
    {
        code = FIELD_COMMAND_RUN_SCRIPT;
        this->script_offset = script_offset;
    }

    virtual ~FieldRunScriptCommand();

    /**
     * @brief Start the script in a packet of its own, with the actor as its object.
     * @return Always one.
     */
    virtual s32 execute();

    u32 script_offset;
};

/** Queued command switching the actor's movement mode and its parameters. */
class FieldMovementModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Select a mode without parameters.
     * @param mode Mode.
     */
    FieldMovementModeCommand(s32 mode)
    {
        code = FIELD_COMMAND_MOVEMENT_MODE;
        this->mode = mode;
    }

    /**
     * @brief Select the wander mode and its parameters.
     * @param mode Mode, MOVE_MODE_WANDER.
     * @param speed Move speed.
     * @param x Wander centre x.
     * @param y Wander centre y.
     * @param z Wander centre z.
     * @param w Wander centre w.
     * @param drop Wander drop.
     * @param ground_offset Wander ground offset.
     */
    FieldMovementModeCommand(s32 mode, float speed, float x, float y, float z, float w, float drop, float ground_offset)
    {
        code = FIELD_COMMAND_MOVEMENT_MODE;
        this->mode = mode;
        move_speed = speed;
        wander_center = FieldVec4A(x, y, z, w);
        wander_drop = drop;
        wander_ground_offset = ground_offset;
    }

    /**
     * @brief Select the follow mode and its parameters.
     * @param mode Mode, MOVE_MODE_FOLLOW.
     * @param speed Move speed.
     * @param target_id Object ID to follow.
     * @param min_distance Minimum follow distance.
     * @param max_distance Maximum follow distance.
     * @param rotation Formation rotation.
     */
    FieldMovementModeCommand(s32 mode, float speed, u32 target_id, float min_distance, float max_distance,
                             const FieldVec4A& rotation)
    {
        code = FIELD_COMMAND_MOVEMENT_MODE;
        this->mode = mode;
        move_speed = speed;
        follow_target_id = target_id;
        follow_min_distance = min_distance;
        follow_max_distance = max_distance;
        formation_rotation = rotation;
    }

    virtual ~FieldMovementModeCommand();

    /**
     * @brief Store the mode and copy the parameters that mode uses.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4B wander_center;
    FieldVec4A formation_rotation;
    s32 mode;
    float move_speed;
    u32 follow_target_id;
    float follow_min_distance;
    float follow_max_distance;
    float wander_drop;
    float wander_ground_offset;
};

/** Queued command waiting while the actor is in the chosen movement states. */
class FieldWaitMovementCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the states to wait on.
     * @param flags FieldWaitMovementFlags.
     */
    FieldWaitMovementCommand(u32 flags)
    {
        code = FIELD_COMMAND_WAIT_MOVEMENT;
        this->flags = flags;
        started = 0;
    }

    virtual ~FieldWaitMovementCommand();

    /**
     * @brief Wait while the actor is in the chosen states.
     * @return Zero while the actor is still busy, otherwise one.
     */
    virtual s32 execute();

    u32 flags;
    u8 started : 1;
    u8 started_in_event : 1;
    u8 unk20_2_7 : 6;
};

/** Mouth of an actor without mouth morphs: picks the picture its texture shows from a row and a shape. */
struct FieldMouthCells
{
    /**
     * @brief Pick the mouth's cell from its row and shape and show it: one kind flaps between two
     * cells while a shape is set, another steps toward the shape a few frames at a time and back.
     */
    void apply_mouth_cell();

    LibImageSequenceChannel* channel;
    float timer;
    u8 mode;
    u8 row;
    u8 shape;
    u8 stage;
    u8 shown_shape;
    u8 holding : 1;
    u8 close_fully : 1;
    u8 unk0d_2_7 : 6;
};

#endif
