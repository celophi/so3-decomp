#ifndef SO3_OVERLAYS_3454_00_BATTLE_MOTION_H
#define SO3_OVERLAYS_3454_00_BATTLE_MOTION_H

#include "types.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector.h"

class FieldMotionBlend;

/** Tracks that a motion keeps next to the pose of the model. */
enum
{
    /** Above zero while the motion moves the actor over the ground. */
    BATTLE_MOTION_TRACK_MOVES_GROUND = 0,

    /** Above zero while the motion moves the actor up and down. */
    BATTLE_MOTION_TRACK_MOVES_HEIGHT = 1,

    /** Two keys for each section, its start and its end. */
    BATTLE_MOTION_TRACK_SECTIONS = 2,

    BATTLE_MOTION_TRACK_RATE = 3,

    BATTLE_MOTION_TRACK_COUNT = 16
};

/** Start and end time of one section of a motion. */
struct BattleMotionSection
{
    float start;
    float end;
};

/** One motion of a battle model: its animation, the tracks that come with it and its sections. */
class BattleMotion
{
public:
    LibEntryManager* model;
    LibTransform* root_node;
    FieldMotionBlend* blend;
    BattleMotionSection* sections;
    void* channel_nodes[BATTLE_MOTION_TRACK_COUNT];
    LibTrackRoot* channels[BATTLE_MOTION_TRACK_COUNT];
    float frame;
    float wrapped_frame;
    float marker;
    float end_frame;
    u8 unka0[0x4];
    s32 section_count;
    u8 unka8[0x8];
    LibAnimation animation;
    LibAnimationTarget target;
    FieldVec4A movement;
    u8 play_mode;
    u8 unk201;
    u8 is_looping;
    u8 is_finished;
    u8 is_held;
    u8 is_blending;
    u8 sets_height;
    u8 is_at_section_end;
    u8 repeats_section;
    u8 holds_at_section_end;
    u8 ignores_sections;
    u8 skips_movement;
    u8 has_sections;
    u8 is_loaded;
    u8 unk20e[0x2];

    /** @brief Start without a motion. */
    BattleMotion();

    /** @brief End the blend from the last motion. */
    void end_blend();

    /** @brief Look up the track of every node that has one in this motion. */
    void find_tracks();

#ifdef SO3_BATTLE_3253
    /**
     * @brief Let the motion animate a model.
     * @param model Model to animate; a blend that is still running ends.
     * @return Nonzero if the motion was bound.
     */
    u8 bind_model(LibEntryManager* model);
#endif

    /** @brief Free the sections, end the blend and give the channels back. */
    virtual ~BattleMotion();

    /**
     * @brief Return a section of a motion.
     * @param index Section number.
     * @return Section, or 0 if there is none.
     */
    BattleMotionSection* get_motion_section(s32 index);

    /** @brief Read the start and end times of a motion's sections from its section track. */
    void load_motion_sections();

    /**
     * @brief Put a motion back to its start.
     * @param is_blending Nonzero to leave the pose to the blend.
     */
    void reset_battle_motion(s32 is_blending);

    /**
     * @brief Advance the motion by one frame and read how it moves the actor.
     *
     * Sections can stop or repeat. A looping motion wraps to its start, any other one is marked as finished at its end.
     *
     * @param movement_out Receives the movement, or null.
     * @param turn_out Receives the rotation, or null.
     * @param speed Speed factor.
     */
    void update(FieldVec4A* movement_out, FieldVec4A* turn_out, float speed);
};

/** Plays the motions of a body: the current one and, while it blends, the one before. */
struct BattleMotionPlayer
{
    /** @brief Start without motions. */
    BattleMotionPlayer()
    {
        start();
    }

    /** @brief Put the scratchpad to use and begin without motions. */
    void start()
    {
        uses_scratchpad = 1;
        index = 0;
        motions[0] = 0;
        motions[1] = 0;
        release();
    }

    /** @brief Release the current motion and forget the hit shape. */
    void release();

    /** @brief Advance the current motion with the outputs and the speed stored for it. */
    void advance_now();

    /** @brief Advance the current motion with the stack in the scratchpad. */
    void advance_on_scratchpad();

    /**
     * @brief Advance the current motion.
     * @param movement Receives the movement, or null.
     * @param turn Receives the rotation, or null.
     * @param speed Speed factor.
     */
    void advance(FieldVec4A* movement, FieldVec4A* turn, float speed);

    /**
     * @brief Start the stored motion.
     *
     * With blend frames the pose of the old motion is mixed in. Without them the old motion is released and the new one
     * starts at once.
     */
    void start_motion_now();

    /** @brief Start the stored motion with the stack in the scratchpad. */
    void start_motion_on_scratchpad();

    /**
     * @brief Start a motion and blend it with the current one.
     * @param motion Motion to start.
     * @param is_looping True to repeat it.
     * @param keeps_time Nonzero to go on at the frame the old motion had reached.
     * @param blend_frames Frames to blend over.
     */
    void start_motion(BattleMotion* motion, bool is_looping, s32 keeps_time, float blend_frames);

    /** @brief Let a held motion go on. */
    void resume();

    /**
     * @brief Return whether the current motion waits at the end of its section.
     * @return Nonzero if it does.
     */
    s32 is_held();

    /**
     * @brief Set whether the motion stops at the end of its section.
     * @param hold Nonzero to stop there.
     */
    void set_hold(u8 hold);

    /**
     * @brief Leave out the movement of the current motion for the next step.
     *
     * This is used when the motion jumps to another frame, so that the actor does not jump with it.
     */
    void skip_movement();

    /**
     * @brief Read a track of the current motion.
     * @param track Track, 0 to 15.
     * @return Value, or zero without the track.
     */
    float get_track_value(s32 track);

    /**
     * @brief Return the animation of the current motion.
     * @return Animation, or null without a motion.
     */
    LibAnimation* get_animation();

    /**
     * @brief Set whether the motion repeats its section.
     * @param repeat Nonzero to repeat it.
     */
    void set_repeat(u8 repeat);

    /**
     * @brief Read the marker of the current motion.
     * @param marker Receives the marker.
     * @return Nonzero at the end of a section.
     */
    u8 get_marker(float* marker);

    /**
     * @brief Return whether the current motion moves the actor up and down itself.
     * @return Nonzero if it does.
     */
    s32 sets_height();

    /**
     * @brief Return whether the current motion is over.
     * @return Nonzero if it is, or without a motion.
     */
    u8 is_finished();

    /**
     * @brief Return the frame of the current motion.
     * @return Frame, or zero without a motion.
     */
    float get_frame();

    /**
     * @brief Set the frame of the current motion.
     * @param frame Frame to go to.
     */
    void set_frame(float frame);

    BattleMotion* motions[2];
    FieldShapeResource* shape;
    FieldVec4A* movement;
    FieldVec4A* turn;
    BattleMotion* next_motion;
    float blend_frames;
    float speed;
    u8 is_looping;
    u8 keeps_time;
    u8 uses_scratchpad;
    u8 index;
};

#endif
