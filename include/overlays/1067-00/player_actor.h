#ifndef SO3_OVERLAYS_1067_00_PLAYER_ACTOR_H
#define SO3_OVERLAYS_1067_00_PLAYER_ACTOR_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

class FieldPlayerActor;
struct FieldObject22CC0;
struct FieldMapWindowTexts;
struct FieldVec4A;
struct FieldVec4B;
class LibClass1788B0;
class LibListObject;
class LibTransform;

/**
 * @brief Reset the actor to its idle animation, then load its animations until they are all loaded.
 * @param object Animated actor.
 */
void poll_until_ready(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00224C30(void* object);

/**
 * @brief Test whether the map only shows the cells the player has explored.
 * @param map Map window.
 * @return One when the map image is loaded and flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 field_map_shows_explored_cells(FieldMapWindowTexts* map);

/** Callback with vtable D_152340 that plays the next edge action animation, embedded in FieldPlayerActor. */
class FieldPlayerMotionCallback : public FieldCallback
{
public:
    /**
     * @brief Play the next edge step's animation from the given frame, then make it the owner's edge step.
     * @param arg Pointer to the frame to start from.
     */
    virtual void on_notify(void* arg);

    FieldPlayerActor* owner;
    u16 motion_key;
    s16 next_edge_step;
    u8 is_reversed : 1;
    u8 unk0c_1_7 : 7;
};

class FieldActor;
class FieldShapeResource;
class FieldShapeChannel;

/**
 * The player's FieldCharacterActor, with vtable D_152350 in main data: moved by the pad, with the edge action, the
 * knockback and invincibility timers and the outline models. Its constructor sets FIELD_TYPE_PLAYER.
 */
class FieldPlayerActor : public FieldCharacterActor
{
public:
    static void* operator new(u32 size);

    /** @brief Start with no attached models or effect, the scale at one and the state bits clear. */
    FieldPlayerActor();

    virtual ~FieldPlayerActor();

    /** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
    virtual void release();

    /**
     * @brief Test whether the object may act now: the base test passes and the field has a current object.
     * @return True when it may.
     */
    virtual bool is_active();

    /**
     * @brief On a slope of 0.3 or more, raise the movement state to 2 (walking) or 3 (running), unless the actor uses
     *        the alternate idle.
     * @param state Movement state word.
     */
    virtual void update_movement_state(s32* state);

    /**
     * @brief Move the actor by a velocity for this frame, or along the edge while ACTOR_FLAG_ON_EDGE is set.
     * @param requested Requested velocity.
     * @param mode Movement mode; the player's input passes one.
     * @return The velocity actually applied.
     */
    virtual FieldVec4B move_by_velocity(const FieldVec4B& requested, s32 mode);

    /**
     * @brief Count down the timers, run the field update and the move, turn the camera from the shoulder buttons and
     * blink the actor while it is invulnerable.
     */
    virtual void update();

    /**
     * @brief Apply the enable state to the scene, re-arming the actor's effect when enabled; the two attached
     * models stay hidden either way.
     * @param enable Whether the actor's scene is enabled.
     */
    virtual void set_models_visible(u8 enable);

    /**
     * @brief Run the base handler, then give both attached models the actor's blend mode and color modulation.
     * @param arg Argument passed to the base handler.
     */
    virtual void apply_blend_mode(void* arg);

    /**
     * @brief Apply the enable setting, then refresh the attached models and list.
     * @param enable True to enable the receiver.
     * @param update Nonzero to store the setting on the receiver.
     */
    void apply_enable_setting(bool enable, s32 update);

    /**
     * @brief Check whether the actor may act on the field action button now.
     * @param confirm Nonzero to only check the conditions; zero also needs the button and calls func_001E95B0.
     * @return 1 when allowed (or func_001E95B0's result), otherwise 0. A pending one-shot block is cleared and
     * returns 0.
     */
    s32 can_act(s32 confirm);

    /**
     * @brief Pick the ground entry under the player. Once the player has kept moving into a kind-3 shape for 30 ticks,
     *        start the edge action for the side of the shape's record the player is on and keep a copy of the contact.
     */
    void pick_ground_entry();

    /**
     * @brief Test a move against a shape; when it is blocked, try headings up to 70 degrees either side in 7-degree
     *        steps and take the first one that is free.
     * @param channel Player's channel.
     * @param other Shape the player is tested against.
     * @param position Player position.
     * @param offset Requested move; only x and z are used.
     * @param out Receives the free move that was found.
     * @param target In: actor to push. Out: actor touched, or null.
     * @return Zero when a move was found or the player is blocked, one when the move is free.
     */
    s32 test_move(FieldShapeChannel* channel, FieldShapeResource* other, const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                  FieldActor** target);

    /**
     * @brief Find the first live actor touching the player and fire its contact handler.
     * @return 1 when an actor was touched, otherwise 0.
     */
    s32 fire_contact_handler();

    /**
     * @brief Handle the player's action button.
     */
    void handle_action_button();

    /**
     * @brief Load the actor's scene, then attach a draw-setup object and up to two outline models to its kind-0x120
     * models, find its named entry and kind-0x1C entry, and pick the initial state.
     */
    void load_scene_with_outline();

    /**
     * @brief Turn the outline on or off in five seconds, unless keep_outline is set.
     * @param flag Whether the outline is enabled when the delay runs out.
     */
    void arm_outline(u8 flag)
    {
        if (!keep_outline)
        {
            outline_pending = 1;
            stored_outline_enabled = flag;
            outline_delay = 5.0f;
        }
    }

    /**
     * @brief Put the player back in its default state: clear its motion vectors and flags, the foot placement, the blend,
     * the shadow track and the motion list, then, with a model, reset the look-at helper and the slot objects.
     * @param keep Nonzero to keep the current hold flag and counters.
     */
    void reset_state(s32 keep);

    /**
     * @brief Destroy the actor's two attached models and its owned effect object.
     * @param mode Unused.
     */
    void release_attached_models(s32 mode);

    FieldPlayerMotionCallback motion_callback;
    u32 emitter_entry;
    float edge_push_time;
    float edge_root_height;
    LibTransform* waist_transform;
    LibClass1788B0* outlines[2];
    LibListObject* outline_setup;
    float outline_delay;
    u32 unk600;
    float invincible_time;
    float knockback_time;
    u8 unk60c[4];
    FieldVec4A knockback_velocity;
    FieldVec4A extra_velocity;
    float walk_scale;
    float run_scale;
    float repel_time;
    float record_timer;
    float input_delay;
    u8 unk644[0xC];
    FieldActorContact edge_contact;
    float edge_distance;
    u8 unk6b4[0xC];
    FieldVec4A edge_direction;
    s16 edge_step;
    u8 edge_backward : 1;
    u8 unk6d2_1 : 1;
    u8 edge_path_blocked : 1;
    u8 always_runs : 1;
    u8 outline_enabled : 1;
    u8 saved_outline_enabled : 1;
    u8 outline_pending : 1;
    u8 stored_outline_enabled : 1;
    u8 uses_single_outline : 1;
    u8 skip_next_action : 1;
    u8 keep_outline : 1;
    u8 unk6d3_3_7 : 5;
    u8 unk6d4[0xC];
};

#endif
