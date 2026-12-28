#ifndef SO3_OVERLAYS_1067_00_ACTOR_LOOK_AT_H
#define SO3_OVERLAYS_1067_00_ACTOR_LOOK_AT_H

#include "types.h"
#include "overlays/lib/vector_inlines.h"

class FieldAnimatedActor;
class FieldExtraMatrixTransform;
class FieldObject;
class LibImageSequenceChannel;
class LibModel;
class LibTextureScrollChannel;
class LibUvOffsetEntry;
struct LibMorphTarget;

#define LOOK_AT_KIND_MASK 0xF
#define LOOK_GESTURE_MASK 0xF0
#define LOOK_GESTURE_SHIFT 4

/** What an actor's head does about its target: the low nibble of FieldLookAtState::mode. */
enum LookAtKinds
{
    LOOK_AT_OFF = 0,
    LOOK_AT_TARGET = 1,
    LOOK_AT_AWAY = 2,
    LOOK_AT_KEEP_KIND = 0xF
};

/** Head gestures: the high nibble of FieldLookAtState::mode. */
enum LookAtGestures
{
    LOOK_GESTURE_NOD = 1,
    LOOK_GESTURE_SHAKE = 2
};

enum LookAtFlags
{
    LOOK_AT_USE_SPINE = 0x1,
    LOOK_AT_CAMERA = 0x2,
    LOOK_AT_OBJECT = 0x4
};

/** Point to look at with LOOK_AT_CAMERA; every other number means the focus too. */
enum LookAtCameraPoints
{
    LOOK_AT_CAMERA_POSITION = 0,
    LOOK_AT_CAMERA_FOCUS = 1
};

/** Turns an actor's head, and its spine if asked, toward or away from a target, and nods or shakes the head. */
struct FieldLookAtState
{
    /** @brief Turn the head and spine by a frame. */
    void turn_head();

    /**
     * @brief Set what the actor looks at and how.
     * @param target_id Object ID, or a LookAtCameraPoints value with LOOK_AT_CAMERA; -1 keeps the current one.
     * @param mode LookAtKinds value in the low nibble, LookAtGestures value in the high one.
     * @param flags LookAtFlags bits.
     * @param reach Farthest distance to a target the actor looks at.
     * @param turn_rate Speed the head turns at.
     * @param gesture_rate Speed of the nod or shake.
     */
    void apply_look_at_settings(s32 target_id, u8 mode, u8 flags, float reach, float turn_rate, float gesture_rate);

    /**
     * @brief Bind to an actor and find its head and spine; the neck stands in for a missing spine.
     * @param actor Actor to bind to.
     */
    void bind_to_actor(FieldAnimatedActor* actor);

    /** @brief Reset to the defaults, with no target and no head or spine. */
    void reset_look_at();

    u8 unk00[0x10];
    FieldVec4B head_angles;
    FieldVec4B spine_angles;
    FieldVec4B look_direction;
    FieldObject* target_object;
    FieldAnimatedActor* actor;
    FieldExtraMatrixTransform* head;
    FieldExtraMatrixTransform* spine;
    float max_distance;
    s32 target_id;
    float gesture_time;
    float gesture_offset;
    float turn_speed;
    float gesture_speed;
    float target_height;
    u8 mode;
    u8 flags;
    u8 tracking : 1;
    u8 shake_rising : 1;
    u8 shake_falling : 1;
};

/** Eye modes of FieldActorEyes; the blinking modes 1 to 7 blink more often the higher they are. */
enum FieldEyeModes
{
    EYE_MODE_OPEN = 0,
    EYE_MODE_BLINK_NORMAL = 4,
    EYE_MODE_CLOSED = 8,
    EYE_MODE_MANUAL = 9,
    EYE_MODE_FROZEN = 10
};

/** The character's own right and left eye, as indices of FieldActorEyes::gaze. */
enum FieldEyeSides
{
    EYE_RIGHT,
    EYE_LEFT,
    EYE_COUNT
};

/**
 * Eyes of an actor: where they look, the picture on them and the eyelids. gaze[i] holds an eye's gaze (x, y) and the
 * frames left (w); gaze_rates[i] holds the change per frame (x, y) and the goal (z, w).
 */
struct FieldActorEyes
{
    /**
     * @brief Move both eyes' gaze over a number of frames.
     * @param left_x Left eye's x goal.
     * @param left_y Left eye's y goal.
     * @param right_x Right eye's x goal.
     * @param right_y Right eye's y goal.
     * @param frames Frames to take, or zero to move at once.
     */
    void move_gaze(float left_x, float left_y, float right_x, float right_y, float frames);

    /**
     * @brief Set the eye mode.
     * @param rate Eyelid speed, or zero for the normal one.
     * @param target Eyelid weight, or picture, that the manual mode holds.
     * @param mode New FieldEyeModes value.
     */
    void set_mode(float rate, float target, s32 mode);

    /** @brief Advance the gaze and the eyelids by a frame. */
    void advance_frame();

    /**
     * @brief Start with the eyes blinking and looking ahead.
     * @param actor Owning actor.
     * @return The constructed state.
     */
    FieldActorEyes* init_for_actor(FieldAnimatedActor* actor);

    FieldAnimatedActor* actor;
    LibMorphTarget* morph;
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

#endif
