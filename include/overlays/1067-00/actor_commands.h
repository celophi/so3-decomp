#ifndef SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_ACTOR_COMMANDS_H

#include "types.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/timed_command_list.h"

struct FieldActorKeyCommandView;
struct FieldSetBreakFlagCommandView;
struct FieldSetFaceCellCommandView;
struct FieldMoveFaceCoordinatesCommandView;
struct FieldSetRightFootCommandView;
struct FieldSetLeftFootCommandView;
struct FieldSoundIdCommandView;
struct FieldFollowObjectCommandView;
struct FieldFadeLightIntensityCommandView;
struct FieldSelectMotionSetCommandView;
struct FieldLookAtCommandView;
struct FieldJumpCommandView;
struct FieldDoorCommandView;
struct FieldSetTrackRepeatModeCommandView;
class FieldIdleCommandList;
class FieldAnimatedActor;
class FieldActor;
class FieldCharacterActor;
class FieldEnemyActor;
class FieldRigidBody;
class FieldProxyActor;
class FieldLightActor;
struct FieldWaitFlagCommandView;
struct FieldFloatState28F00;
struct FieldSetMoveSpeedCommandView;
struct FieldCharacterReflectionView;
struct FieldCharacterMotionView;
struct FieldActorLaunchView;
struct FieldCharacterSpeedView;
struct FieldSoundSourceView;
struct FieldFaceBlendState;
struct FieldEntrySoundView;
struct FieldVec4A;
struct FieldVec4B;
struct LibBlendSubTarget;
class LibModel;
struct LibMorphTarget;

/** Partial receiver with a bit flag at byte offset 0x4B5. */
typedef struct FieldFlags4B5
{
    /**
     * @brief Set or clear a rigid body's asleep flag; callers pass zero to wake the body.
     * @param value New flag value.
     */
    void set_asleep(u8 value);

    u8 unk00[0x4B5];
    u8 asleep : 1;
    u8 rest : 7;
} FieldFlags4B5;

/** Partial object that shows one cell of a sheet: the cell index at 0x48 and a pointer to the cell count at 0x54. */
typedef struct FieldCellTarget
{
    u8 unk00[0x48];
    u32 cell;
    u8 unk4c[8];
    const u16* limit;
} FieldCellTarget;

/** Partial target whose vector at offset 0x40 func_0028F710 sets. */
typedef struct FieldBlendTarget28F710
{
    u8 unk00[0x10];
    FieldObject* unk10;
    u8 unk14[4];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4B unk40;
    s32 unk50;
} FieldBlendTarget28F710;

/** Eye modes of FieldFaceBlendState; the blinking modes 1 to 7 blink more often the higher they are. */
enum EyeBlendModes
{
    EYE_MODE_OPEN = 0,
    EYE_MODE_CLOSED = 8,
    EYE_MODE_MANUAL = 9
};

/**
 * 0x80-byte blend state an actor keeps at offset 0x584, whose mode and rates func_0028F8F0 sets. unk40[i] holds the
 * current coordinates (x, y) and the frames left (w); unk60[i] holds the per-frame rates (x, y) and the goals (z, w).
 */
typedef struct FieldFaceBlendState
{
    /**
     * @brief Move both coordinate pairs toward new goals over a number of frames, or apply them at once.
     * @param second_x Second pair's x goal.
     * @param second_y Second pair's y goal.
     * @param first_x First pair's x goal.
     * @param first_y First pair's y goal.
     * @param frames Frames to take, or zero to apply the goals at once.
     */
    void move_coordinates(float second_x, float second_y, float first_x, float first_y, float frames);

    /**
     * @brief Set the eye mode: open, closed, held at a weight, or blinking (modes 1 to 7, more often the higher).
     * @param rate Speed the eyelid moves at, or zero for one.
     * @param target Eyelid weight (and cell) the manual mode holds.
     * @param mode New eye mode.
     */
    void set_mode_and_rates(float rate, float target, s32 mode);

    /**
     * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
     * child, run the blink weight and pick the eye cell.
     */
    void advance_frame();

    /**
     * @brief Construct the blend state for an actor.
     * @param actor Owning actor.
     * @return The constructed state.
     */
    FieldFaceBlendState* init_for_actor(FieldAnimatedActor* actor);

    FieldAnimatedActor* actor;
    struct LibMorphTarget* morph;
    FieldCellTarget* cells;
    LibModel* model;
    FieldBlendTarget28F710* unk10;
    struct LibBlendSubTarget* unk14;
    struct LibBlendSubTarget* unk18;
    FieldCellTarget* child;
    u32 value;
    float blink_timer;
    float blink_rate;
    float eyelid_goal;
    float eyelid_weight;
    u8 mode;
    u8 unk35[2];
    u8 eye_row;
    u8 unk38[8];
    FieldVec4A coordinates[2];
    FieldVec4A coordinate_rates[2];
} FieldFaceBlendState;

/**
 * @brief Refresh the command list's state from its actor.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list);

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags Options: bit 0 keeps the actor's animation, bit 1 sets animation flag 0x100, bit 2 hands the
 *        animation to the list, bits 3 and 4 select pending state.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags);

/**
 * @brief Start the actor's selected reaction when it has one.
 * @param actor Actor to update.
 * @return One when the reaction started, otherwise zero.
 */
s32 start_selected_reaction(FieldAnimatedActor* actor);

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
void set_enemy_ignores_player(FieldEnemyActor* actor, u32 enabled);

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
void select_model_node(struct FieldCharacterActor* actor, u32 key);

/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void queue_idle_animation(FieldAnimatedActor* actor);

/**
 * @brief Store a float on the receiver and its attached object when present.
 * @param object Receiver containing the float and optional attachment.
 * @param value Float to store.
 */
void set_move_speed(FieldCharacterSpeedView* object, float value);

void set_shadow_target_flags(FieldCharacterReflectionView* object, bool value);

/**
 * @brief Launch an actor into the air unless it is already airborne.
 * @param object Actor to launch.
 * @param heading Heading it moves along.
 * @param fall_speed Starting vertical speed.
 * @param forward_speed Speed along the heading.
 */
void launch_actor(FieldActorLaunchView* object, float heading, float fall_speed, float forward_speed);

/**
 * @brief Unless flags bit 0x4 (keep the key table) is set, go back to the default (or alternate idle) key table and
 *        movement state 0.
 * @param object Actor to reset.
 * @param flags Track update bits.
 */
void reset_key_table(FieldCharacterMotionView* object, u8 flags);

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
 * @param flags Bit 0 breaks the actor at once.
 */
void break_named_actor(FieldRigidBody* object, u32 flags);

/**
 * @brief Add a scaled direction to the vector at offset 0x2F0.
 * @param actor Actor to move.
 * @param direction Direction to add.
 * @param amount Scale, multiplied by the actor's rate at offset 0x4AC over 60.
 */
void add_scaled_direction(FieldRigidBody* actor, const FieldVec4A* direction, float amount);

/**
 * @brief Start or stop the actor's animation over a duration, then refresh its nodes unless it was started.
 * @param actor Actor to update.
 * @param enabled Nonzero to start the animation.
 * @param duration Animation duration; a negative one also sets state bit 3.
 */
void set_animation_running(FieldProxyActor* actor, u8 enabled, float duration);

/**
 * @brief Test whether an actor is still going through one of the map object's doors.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @return Nonzero while the actor is in a door.
 */
s32 is_actor_using_door(void* context, s32 selector);

/**
 * @brief Close at once the first driven door within 200 units of an actor.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param value Close sound passed to fade_out.
 * @return Zero.
 */
s32 close_door_near_actor(void* context, s32 selector, u32 value);

/**
 * @brief Have an actor drive the nearest free door within 300 units.
 * @param context Map object.
 * @param selector Object ID of the actor.
 * @param value Value passed to start_actor_drive.
 * @return 1 when the actor starts driving a door; otherwise 0.
 */
s32 drive_nearest_door(void* context, s32 selector, u32 value);

/**
 * @brief Set a float immediately or start a timed change toward it.
 * @param object Receiver with current and target float values.
 * @param target Value to store or move toward.
 * @param duration Time divisor; zero stores the value immediately.
 */
void set_light_intensity(FieldFloatState28F00* object, float target, float duration);

/**
 * @brief Follow a list node with an attached transform offset by the data, or release the transform.
 * @param actor Actor to update.
 * @param node List node to follow, or null to release the attached transform.
 * @param data Sixteen-byte offset, also kept in the actor.
 * @return Zero when the actor has no target for a new transform, otherwise 1.
 */
s32 light_look_at_object(FieldLightActor* actor, FieldObject* node, const void* data);

/**
 * @brief Set up an object sound: its id, sound and play values, and the object and named entry to play it from.
 * @param object Sound to set up.
 * @param id Sound id, for the commands that change or stop it.
 * @param source Object to play from.
 * @param name Name of the object's scene entry, 16 characters, or null for the object's transform.
 * @param sound Sound number, with the bank kind in the top byte.
 * @param volume Volume before the sound volume setting.
 * @param low Value passed as the low half of the play request.
 * @param value Value passed with the play request.
 */
void setup_object_sound(FieldEntrySoundView* object, u32 id, const FieldSoundSourceView* source, const void* name, u32 sound,
                   u32 volume, u32 low, u32 value);

/**
 * @brief Change the volume and two other voice settings of the sound with an id, five updates from now.
 * @param context Field sound list.
 * @param id Sound id.
 * @param volume New volume.
 * @param command1 Argument of voice command 1.
 * @param command5 Argument of voice command 5.
 * @param argument Second argument of all three commands.
 */
void change_sound_by_id(void* context, s32 id, u32 volume, u32 command1, u32 command5, u32 argument);

/**
 * @brief Stop the sound with an id.
 * @param context Field sound list.
 * @param id Sound id.
 * @param mode Stop mode.
 */
void stop_sound_by_id(void* context, s32 id, u32 mode);

/** Queued command appending a copied list of keys to the actor's motion track. */
class FieldAppendTrackKeysCommand : public FieldCommandNode
{
public:
    /** @brief Start with no keys. */
    FieldAppendTrackKeysCommand()
    {
        code = 0x1001A;
        records = 0;
        record_count = 0;
    }

    /** @brief Release the retained record buffer and destroy the node. */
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
        resident_heap_release(records);
    }
}

/** Queued command waiting for the actor's alpha fade to finish. */
class FieldWaitAlphaFadeCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitAlphaFadeCommand()
    {
        code = 0x10014;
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
     * @brief Store the target alpha, the blend argument and the duration.
     * @param value Alpha to reach.
     * @param word Argument passed to the actor's apply_blend_mode.
     * @param duration Frames the fade takes.
     */
    FieldAlphaFadeCommand(float value, u32 word, float duration);

    virtual ~FieldAlphaFadeCommand();

    /**
     * @brief Step the actor's alpha toward the target.
     * @return One when complete, otherwise zero.
     */
    virtual s32 execute();

    float target_alpha;
    float start_alpha;
    u32 blend_arg;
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
        code = 0x10012;
    }

    virtual ~FieldRemoveActorCommand();

    /**
     * @brief Detach and release the actor.
     * @return Always one.
     */
    virtual s32 execute();
};

/** Queued command delaying the rest of its command list. */
class FieldSetTimerCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the delay.
     * @param timer Frames to wait.
     */
    FieldSetTimerCommand(float timer)
    {
        code = 0x10011;
        delay = timer;
    }

    virtual ~FieldSetTimerCommand();

    /**
     * @brief Set the command list's delay.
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
     * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
     * @return One when the timer is active or a node other than a lone 0x100AB command remains.
     */
    virtual s32 is_finished();

    FieldActor* actor;
};

/** FieldSoundObject variant with vtable D_1526E0, allocated from the Lib heap. */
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

    /** @brief Set state bit 5. */
    FieldActorCommandSound()
    {
        keep_on_stop = 1;
    }

    virtual ~FieldActorCommandSound();

    u8 unk6c[4];
};

/** FieldPlacedSound variant with vtable D_152710. */
class FieldTrackActorSound : public FieldPlacedSound
{
public:
    /** @brief Set flag bit 3. */
    FieldTrackActorSound()
    {
        kind_flags |= 8;
    }

    virtual ~FieldTrackActorSound();

    u32 object_id;
    u8 unk274[0xC];
};

/** Queued command rebuilding the actor's motion track and starting it with set_motion_state. */
class FieldStartTrackCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the motion state and remember whether an event is running.
     * @param setting Motion state passed to set_motion_state; bit 2 also asks the rebuild to reuse the track.
     * @param value Scalar passed to set_motion_state.
     */
    FieldStartTrackCommand(u8 setting, float value);

    virtual ~FieldStartTrackCommand();

    /**
     * @brief Start the track once the actor has one and isn't held by an event the command didn't start in.
     * @return One on completion, zero while waiting.
     */
    virtual s32 execute();

    u8 setting;
    u8 unk1d[3];
    float value;
    u8 during_event : 1;
    u8 unk24_1_7 : 7;
};

/** Queued command enabling or disabling a named entry of the actor's scene. */
class FieldEnableSceneEntryCommand : public FieldCommandNode
{
public:
    /**
     * @brief Copy the entry name and store the setting.
     * @param enable True to enable the entry, false to disable it.
     * @param words Entry name, 16 bytes.
     */
    FieldEnableSceneEntryCommand(bool enable, const u32* words)
    {
        code = 0x100EC;
        this->enable = enable;
        memcpy_guess(entry_name, words, sizeof(entry_name));
        unk2c = 0;
    }

    virtual ~FieldEnableSceneEntryCommand();

    /**
     * @brief Clear or set bit 0 of the entry's flags.
     * @return One once the actor's scene is usable, zero while it is not.
     */
    virtual s32 execute();

    u8 entry_name[16];
    u8 unk2c;
    u8 enable : 1;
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
        code = 0x100E1;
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

/** Queued command storing a float for the selected target. */
class FieldStoreFloatCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the target float.
     * @param value Float to apply.
     */
    FieldStoreFloatCommand(float value)
    {
        code = 0x100E0;
        this->value = value;
    }

    virtual ~FieldStoreFloatCommand();

    /**
     * @brief Apply the stored float.
     * @return Always one.
     */
    virtual s32 execute();

    float value;
};

/** Queued command setting the actor's draw layers. */
class FieldSetDrawLayersCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param layers Draw layer bits.
     */
    FieldSetDrawLayersCommand(u32 layers)
    {
        code = 0x100D5;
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

/** Queued command making one of the actor's model nodes current. */
class FieldSelectModelNodeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param key Node key, or -1 for the last flagged node.
     */
    FieldSelectModelNodeCommand(u32 key)
    {
        code = 0x100CE;
        this->key = key;
    }

    virtual ~FieldSelectModelNodeCommand();

    /**
     * @brief Make the model node with the key current.
     * @return Always one.
     */
    virtual s32 execute();

    u32 key;
};

/** Queued command handing an object to the actor's update list once the list exists. */
class FieldHandToUpdateListCommand : public FieldCommandNode
{
public:
    /**
     * @brief Hold an object to append to the actor's update list.
     * @param object Object the command appends.
     */
    FieldHandToUpdateListCommand(FieldListObject* object)
    {
        code = 0x10024;
        this->object = object;
        appended = 0;
    }

    /** @brief Delete the object unless the list took it. */
    virtual ~FieldHandToUpdateListCommand();

    /**
     * @brief Append the object to the actor's update list.
     * @return One once appended, zero while the actor has no list.
     */
    virtual s32 execute();

    FieldListObject* object;
    u8 appended : 1;
    u8 unk20_1_7 : 7;
};

/** Queued command storing four packed bytes into the actor's sub-objects, selected by a mask. */
class FieldPackedBytesCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the packed bytes and the mask that selects them.
     * @param value Four packed bytes, lowest first.
     * @param mask Bits selecting which bytes to apply.
     */
    FieldPackedBytesCommand(u32 value, u32 mask)
    {
        code = 0x1009F;
        values = value;
        this->mask = mask;
    }

    virtual ~FieldPackedBytesCommand();

    /**
     * @brief Apply each byte whose mask bit is set and whose target exists.
     * @return Always one.
     */
    virtual s32 execute();

    u32 values;
    u32 mask;
};

/** Queued command giving a named actor a break flag, with vtable D_152830 in main data. */
class FieldSetBreakFlagCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the break flag.
     * @param flag Runtime flag recording the break, -1 for none, or -2 to keep the current one.
     */
    FieldSetBreakFlagCommand(u32 flag)
    {
        code = 0x1009E;
        break_flag = flag;
    }

    virtual ~FieldSetBreakFlagCommand();

    /**
     * @brief Give the named actor the break flag with set_break_flag.
     * @return Always one.
     */
    virtual s32 execute();

    u32 break_flag;
};

/** Queued command restoring the actor's saved transform parts. */
class FieldRestoreTransformCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the restore mask.
     * @param mask Bits selecting the transform parts to restore.
     */
    FieldRestoreTransformCommand(u32 mask)
    {
        code = 0x100BF;
        this->mask = mask;
    }

    virtual ~FieldRestoreTransformCommand();

    /**
     * @brief Restore the selected transform parts.
     * @return Always one.
     */
    virtual s32 execute();

    u32 mask;
};

/** Queued command picking the cell the actor's eye blend shows. */
class FieldSetFaceCellCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param cell Cell index.
     */
    FieldSetFaceCellCommand(u32 cell)
    {
        code = 0x100B9;
        this->cell = cell;
    }

    virtual ~FieldSetFaceCellCommand();

    /**
     * @brief Store the cell on the actor's eye blend and its child sheet.
     * @return Always one.
     */
    virtual s32 execute();

    u32 cell;
};

/** Queued command moving the actor's eye blend coordinates toward new goals. */
class FieldMoveFaceCoordinatesCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the four scalars and the converted fifth operand.
     * @param second_x Second pair's x goal.
     * @param second_y Second pair's y goal.
     * @param first_x First pair's x goal.
     * @param first_y First pair's y goal.
     * @param frames Frames to take, or zero to apply the goals at once.
     */
    FieldMoveFaceCoordinatesCommand(float second_x, float second_y, float first_x, float first_y, float frames)
    {
        code = 0x100B8;
        this->second_x = second_x;
        this->second_y = second_y;
        this->first_x = first_x;
        this->first_y = first_y;
        this->frames = frames;
    }

    virtual ~FieldMoveFaceCoordinatesCommand();

    /**
     * @brief Move the eye blend coordinates toward the goals.
     * @return Always one.
     */
    virtual s32 execute();

    float second_x;
    float second_y;
    float first_x;
    float first_y;
    float frames;
};

/** Queued command attaching the actor to a keyed object, optionally by name. */
class FieldAttachActorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the key and copy the name, or clear it.
     * @param key Key word.
     * @param source Name bytes, or null to clear the name.
     */
    FieldAttachActorCommand(u32 key, const char* source)
    {
        code = 0x100B6;
        this->key = key;

        if (source == 0)
        {
            memset_guess(name, 0, sizeof(name));
        }
        else
        {
            memcpy_guess(name, source, sizeof(name));
        }
    }

    virtual ~FieldAttachActorCommand();

    /**
     * @brief Look up the keyed object and attach the actor to it.
     * @return Always one.
     */
    virtual s32 execute();

    u32 key;
    char name[0x11];
    u8 unk31[3];
};

/** Queued command storing a script word over a character's right_foot, with vtable D_1528D0 in main data. */
class FieldSetRightFootCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the word.
     * @param word Word the command stores as the right foot.
     */
    FieldSetRightFootCommand(u32 word)
    {
        code = 0x100BA;
        foot = word;
    }

    virtual ~FieldSetRightFootCommand();

    /**
     * @brief Store the word as the character's right_foot.
     * @return Always one.
     */
    virtual s32 execute();

    u32 foot;
};

/** Queued command storing a script word over a character's left_foot, with vtable D_1528F0 in main data. */
class FieldSetLeftFootCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the word.
     * @param word Word the command stores as the left foot.
     */
    FieldSetLeftFootCommand(u32 word)
    {
        code = 0x100B5;
        foot = word;
    }

    virtual ~FieldSetLeftFootCommand();

    /**
     * @brief Store the word as the character's left_foot.
     * @return Always one.
     */
    virtual s32 execute();

    u32 foot;
};

/** Queued command queueing the actor's idle animation. */
class FieldQueueIdleAnimationCommand : public FieldCommandNode
{
public:
    FieldQueueIdleAnimationCommand()
    {
        code = 0x100B3;
    }

    virtual ~FieldQueueIdleAnimationCommand();

    /**
     * @brief Queue the actor's idle animation.
     * @return Always one.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor to stop, then starting its reaction. */
class FieldWaitThenReactCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitThenReactCommand()
    {
        code = 0x100B2;
    }

    virtual ~FieldWaitThenReactCommand();

    /**
     * @brief Wait until the actor stops turning, then start its reaction.
     * @return Zero while waiting or when the reaction does not start, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command changing the volume and voice settings of the sound with an id. */
class FieldChangeSoundCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the sound id and its new settings.
     * @param sound_id Sound id.
     * @param new_volume New volume.
     * @param command5_argument Argument of voice command 5.
     * @param shared_argument Second argument of the voice commands.
     */
    FieldChangeSoundCommand(u32 sound_id, u32 new_volume, u32 command5_argument, u32 shared_argument)
    {
        code = 0x100B1;
        id = sound_id;
        volume = new_volume;
        command5 = command5_argument;
        argument = shared_argument;
    }

    virtual ~FieldChangeSoundCommand();

    /**
     * @brief Change the sound with change_sound_by_id, using 0x40 for voice command 1.
     * @return Always one.
     */
    virtual s32 execute();

    u32 id;
    u32 volume;
    u32 command5;
    u32 argument;
};

/** Queued command stopping the sound with an id. */
class FieldStopSoundCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the sound id and the stop mode.
     * @param sound_id Sound id.
     * @param stop_mode Stop mode.
     */
    FieldStopSoundCommand(u32 sound_id, u32 stop_mode)
    {
        code = 0x1002C;
        id = sound_id;
        mode = stop_mode;
    }

    virtual ~FieldStopSoundCommand();

    /**
     * @brief Stop the sound with stop_sound_by_id.
     * @return Always one.
     */
    virtual s32 execute();

    u32 id;
    u32 mode;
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
     * @param low Value passed as the low half of the play request.
     * @param value Value passed with the play request.
     * @param source Name of the actor's scene entry to play from, or null.
     */
    FieldPlaySoundCommand(u32 sound_id, u32 sound_number, u32 sound_volume, u32 low, u32 value, const char* source)
    {
        code = 0x1002B;
        id = sound_id;
        sound = sound_number;
        volume = sound_volume;
        play_low = low;
        play_value = value;

        if (source)
        {
            memcpy_guess(name, source, 16);
            name[16] = 0;
        }
        else
        {
            memset_guess(name, 0, sizeof(name));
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
    u32 play_low;
    u32 play_value;
    char name[17];
};

/** Queued command setting the mode and rates of the actor's eye blend. */
class FieldSetEyeBlendModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the rate, mode and target.
     * @param rate Speed the eyelid moves at, or zero for one.
     * @param mode New eye mode.
     * @param target Eyelid weight the manual mode holds, stored as a float.
     */
    FieldSetEyeBlendModeCommand(float rate, s32 mode, s32 target)
    {
        code = 0x100AF;
        this->rate = rate;
        this->mode = mode;
        this->target = target;
    }

    virtual ~FieldSetEyeBlendModeCommand();

    /**
     * @brief Set the owning actor's blend mode and rates when it has a blend state.
     * @return Always one.
     */
    virtual s32 execute();

    float rate;
    s32 mode;
    float target;
};

/** Queued command passing two scalars to one of the actor's mouth or expression morphs. */
class FieldSetFaceMorphCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the morph slot and the fade.
     * @param slot Morph slot: 1 to 4 pick a mouth morph, 5 and up an expression morph.
     * @param goal_weight Weight to fade the morph to.
     * @param fade_frames Frames the fade takes, or zero to set the weight at once.
     */
    FieldSetFaceMorphCommand(u32 slot, float goal_weight, float fade_frames)
    {
        code = 0x100AC;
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

/** Queued command making the actor follow the object with a key at an offset. */
class FieldFollowObjectCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the word and the vector.
     * @param key Object key, or negative to release.
     * @param offset Offset from the followed object.
     */
    FieldFollowObjectCommand(u32 key, const FieldVec4A& offset)
    {
        code = 0x100AA;
        this->key = key;
        this->offset = offset;
    }

    virtual ~FieldFollowObjectCommand();

    /**
     * @brief Follow the keyed object, or release the follow for a negative key.
     * @return Zero while the actor has nothing to follow with, otherwise one.
     */
    virtual s32 execute();

    u32 key;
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
        code = 0x100A9;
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
     * @param flags break_named_actor flags; bit 1 resets the pose instead.
     */
    FieldBreakNamedActorCommand(u32 flags)
    {
        code = 0x100A5;
        this->flags = flags;
    }

    virtual ~FieldBreakNamedActorCommand();

    /**
     * @brief Reset the rigid body to its initial pose when bit 1 is set, otherwise break the named actor.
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
     * @brief Store the operand word.
     * @param motion_set Motion set, or -1 for the shared one.
     */
    FieldSelectMotionSetCommand(u32 motion_set)
    {
        code = 0x100A4;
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
     * @param packed Object ID to look at in the low half (0xFFFF keeps the current one), then the mode and flag bytes.
     * @param distance Farthest distance the actor turns to its target from.
     * @param head_rate Speed the head turns at.
     * @param gesture_speed Speed of the nod or shake gesture.
     */
    FieldLookAtCommand(u32 packed, float distance, float head_rate, float gesture_speed)
    {
        code = 0x100A1;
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
     * @brief Store the word, the flag and the scalar.
     * @param features Feature mask.
     * @param scalar Scalar.
     * @param enable Nonzero to set the features, zero to clear them.
     */
    FieldSetActorFeaturesCommand(u32 features, float scalar, bool enable)
    {
        code = 0x10025;
        this->features = features;
        this->enable = enable;
        this->scalar = scalar;
    }

    virtual ~FieldSetActorFeaturesCommand();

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
        code = 0x100A0;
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
     * @brief Move from one vector to another over a duration.
     * @param from Start colour.
     * @param to End colour.
     * @param duration Frames the fade takes.
     */
    FieldColorFadeCommand(const FieldVec4A& from, const FieldVec4A& to, float duration)
    {
        set_code(0x10037);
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
        code = 0x10036;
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
     * @brief Store the angle and the two scalars.
     * @param heading Heading in radians.
     * @param fall_speed Starting fall speed.
     * @param forward_speed Forward speed.
     */
    FieldJumpCommand(float heading, float fall_speed, float forward_speed)
    {
        code = 0x1002D;
        this->heading = heading;
        this->fall_speed = fall_speed;
        this->forward_speed = forward_speed;
    }

    virtual ~FieldJumpCommand();

    /**
     * @brief Launch the actor unless it is already airborne.
     * @return Always one.
     */
    virtual s32 execute();

    float heading;
    float fall_speed;
    float forward_speed;
};

/** Queued command closing at once the first door the actor drives near it on the current map. */
class FieldCloseNearbyDoorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the close sound.
     * @param sound Close sound passed to the door.
     */
    FieldCloseNearbyDoorCommand(u32 sound)
    {
        code = 0x10035;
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
        code = 0x10034;
    }

    virtual ~FieldWaitDoorCommand();

    /**
     * @brief Wait while is_actor_using_door says the actor is in a door.
     * @return Zero while waiting, otherwise one.
     */
    virtual s32 execute();
};

/** Queued command having the actor drive the nearest free door of the current map within 300 units. */
class FieldDriveNearestDoorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the word passed to the door.
     * @param value Value passed to start_actor_drive.
     */
    FieldDriveNearestDoorCommand(u32 value)
    {
        code = 0x10033;
        drive_value = value;
    }

    virtual ~FieldDriveNearestDoorCommand();

    /**
     * @brief Drive the door with drive_nearest_door.
     * @return Always one.
     */
    virtual s32 execute();

    u32 drive_value;
};

/** Queued command setting the actor's touch script. */
class FieldSetTouchScriptCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the operand word.
     * @param script_offset Touch script offset.
     */
    FieldSetTouchScriptCommand(u32 script_offset)
    {
        code = 0x1002F;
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
     * @brief Store the operand word.
     * @param script_offset Talk script offset.
     */
    FieldSetTalkScriptCommand(u32 script_offset)
    {
        code = 0x1002E;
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

/** Queued command restarting the actor's idle command list. */
class FieldRestartIdleCommandsCommand : public FieldCommandNode
{
public:
    FieldRestartIdleCommandsCommand()
    {
        code = 0x10032;
    }

    virtual ~FieldRestartIdleCommandsCommand();

    /**
     * @brief Release and restart the idle command list once the actor is active.
     * @return One once restarted, zero while waiting.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor's idle command list. */
class FieldWaitIdleCommandsCommand : public FieldCommandNode
{
public:
    FieldWaitIdleCommandsCommand()
    {
        code = 0x1002A;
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
     * @brief Store the operand word.
     * @param options start_queued_commands options.
     */
    FieldStartIdleCommandsCommand(u32 options)
    {
        code = 0x10024;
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

/** Queued command setting the repeat mode of the actor's motion track, with vtable D_152C50 in main data. */
class FieldSetTrackRepeatModeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the repeat mode.
     * @param mode Track repeat mode.
     */
    FieldSetTrackRepeatModeCommand(u8 mode)
    {
        code = 0x10029;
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
    FieldSetEnemyBehaviorCommand(u32 behavior, float range, float speed, float interval, u32 point_count, u32* points)
    {
        code = 0x10023;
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
    u32* points;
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
        code = 0x10022;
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

/** Queued command turning the actor toward the object with a key. */
class FieldFaceObjectCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the word, the duration and the vector.
     * @param key Object key.
     * @param duration Duration.
     * @param offset Offset added to the direction.
     */
    FieldFaceObjectCommand(s32 key, float duration, const FieldVec4A& offset)
    {
        code = 0x10021;
        this->key = key;
        this->duration = duration;
        this->offset = offset;
    }

    virtual ~FieldFaceObjectCommand();

    /**
     * @brief Turn the actor toward the keyed object plus the offset.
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
     * @param duration Turn duration.
     */
    FieldTurnCommand(float heading, float duration)
    {
        code = 0x10020;
        this->heading = heading;
        this->duration = duration;
        use_direction = 0;
    }

    /**
     * @brief Turn towards a direction.
     * @param direction Direction to copy.
     * @param duration Turn duration.
     */
    FieldTurnCommand(const FieldVec4A& direction, float duration)
    {
        code = 0x10020;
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
    u8 unk24[0xC];
    FieldVec4B direction;
    u8 use_direction : 1;
    u8 unk40_1_7 : 7;
};

/** Queued command setting the actor's move speed, with vtable D_152D30 in main data. */
class FieldSetMoveSpeedCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the speed.
     * @param speed_per_frame Move speed per frame.
     */
    FieldSetMoveSpeedCommand(float speed_per_frame)
    {
        code = 0x1001F;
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
        code = 0x1001E;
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

/** Queued command selecting a script event for the actor. */
class FieldSelectEventCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the offset.
     * @param offset Offset word.
     */
    FieldSelectEventCommand(u32 offset)
    {
        code = 0x1001D;
        this->offset = offset;
    }

    virtual ~FieldSelectEventCommand();

    /**
     * @brief Pass the script offset and the actor's event word to the field script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 offset;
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
        code = 0x1001C;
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
        code = 0x1001C;
        this->mode = mode;
        move_speed = speed;
        // TODO: The game keeps a copy of the assignment's result, which only FieldVec4B's operator= returns; unk20 is probably a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(wander_center) = FieldVec4A(x, y, z, w);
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
        code = 0x1001C;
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

    FieldVec4A wander_center;
    FieldVec4A formation_rotation;
    s32 mode;
    float move_speed;
    u32 follow_target_id;
    float follow_min_distance;
    float follow_max_distance;
    float wander_drop;
    float wander_ground_offset;
};

/** Queued command waiting until the actor's selected movement states have ended. */
class FieldWaitMovementCommand : public FieldCommandNode
{
public:
    /**
     * @brief Store the flags and clear the started bit.
     * @param flags Flag word.
     */
    FieldWaitMovementCommand(u32 flags)
    {
        code = 0x1001B;
        this->flags = flags;
        unk20_0 = 0;
    }

    virtual ~FieldWaitMovementCommand();

    /**
     * @brief Test the states selected by the flags.
     * @return Zero while the actor is still busy, otherwise one.
     */
    virtual s32 execute();

    u32 flags;
    u8 unk20_0 : 1;
    u8 started_in_event : 1;
    u8 unk20_2_7 : 6;
};

/** Actor sub-object at 0x5A0 that picks a cell for its target from a mode, a row and an expression. */
struct FieldFaceCells
{
    /**
     * @brief Pick the face's cell from its row and expression and store it into the target: mode 5 flaps between two
     * cells while the expression is set, mode 6 steps toward the expression a few frames at a time and back.
     */
    void apply_face_cell();

    struct FieldCellTarget* target;
    float timer;
    u8 mode;
    u8 row;
    u8 expression;
    u8 stage;
    u8 shown_expression;
    u8 holding : 1;
    u8 close_fully : 1;
    u8 unk0d_2_7 : 6;
};

#endif
