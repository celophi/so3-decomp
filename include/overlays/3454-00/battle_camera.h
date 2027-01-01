#ifndef SO3_OVERLAYS_3454_00_BATTLE_CAMERA_H
#define SO3_OVERLAYS_3454_00_BATTLE_CAMERA_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

class BattleActor;
class LibCamera;
class LibClass1727E0;

/** Owner of the renderer's camera and its screen filter, with vtable D_15E840 in main data. */
class BattleCameraElement : public LibListObject
{
public:
    /** How the camera opens a battle. */
    enum IntroKind
    {
        INTRO_SWEEP,
        INTRO_FLY_IN,
        INTRO_PULL_BACK,
        INTRO_AMBUSH_SWEEP,
        INTRO_ENEMY_SHOT,
        INTRO_VERSUS
    };

    BattleCameraElement(void* display);

    virtual ~BattleCameraElement();

    /** Pass the position, target, roll and scales on to the renderer's camera and the display. */
    virtual void update();

    /** Get the point at the origin. It lives on the stack, so the caller has to copy it at once. */
    virtual FieldVec4A* turn_by_yaw(FieldVec4A* direction);

    FieldVec4A position;
    FieldVec4A target;
    LibCamera* camera;
    LibClass1727E0* hidden_actor_filter;
    float roll;
    float distance_scale;
    float display_scale;
    float filter_time_left;
    s32 filter_step;
    u8 is_display_scaled;

    /**
     * @brief Return the camera.
     * @return Current value.
     */
    LibCamera* get_camera() const
    {
        return camera;
    }
};

class FieldVec4A;
class LibDisplay;
class LibRenderer;

/** Camera that follows the fight, with vtable D_15E860 in main data. Its modes set goals, and the camera moves towards them. */
class BattleCamera : public BattleCameraElement
{
public:
    BattleCamera(void* display);

    virtual ~BattleCamera();

    /** Run the mode, count the timers down, apply the shake and keep the camera above the ground. */
    virtual void update();

    /** Turn a direction by the camera's yaw, in place. */
    virtual FieldVec4A* turn_by_yaw(FieldVec4A* direction);

    /**
     * @brief Pass the position, target, roll and scales of the battle camera on to the renderer's camera and the display.
     * Also steps the filter that is switched on while actors are hidden.
     */
    void apply_camera_state();

    /** @brief Move the camera's goal around or over parts of the stage that block the view of the followed actor. */
    void avoid_camera_obstacles();

    /** @brief Collect the players a boss defeat shot can show, starting with the one that ended the battle. */
    void collect_closeup_players();

    /**
     * @brief Let the camera follow an actor if it is the controlled one, or a standing one during an escape.
     * @param object Actor to follow.
     */
    void follow_actor_with_camera(BattleActor* object);

    /**
     * @brief Place the camera's goal so that both actors of a boss defeat shot fit on the screen.
     * @param tilt_offset Pitch added to the computed one, in degrees.
     * @param margin Extra width kept around the actors; 1 adds 45 percent.
     */
    void frame_closeup_actors(float tilt_offset, float margin);

    /**
     * @brief Place the camera's goal so that a near actor and a far actor sit at given places on the screen.
     * @param near Actor close to the camera.
     * @param far Actor further away.
     * @param width Part of the screen width the near actor fills.
     * @param near_side Sideways place of the near actor, 0 for the middle.
     * @param far_side Sideways place of the far actor, 0 for the middle.
     * @param near_height Part of the near actor's height the camera sits at.
     * @param far_height Part of the far actor's height the camera looks at.
     */
    void frame_two_actors(BattleActor* near, BattleActor* far, float width, float near_side, float far_side, float near_height, float far_height);

    /**
     * @brief Measure the area the standing actors cover: its center, width, depth, top and bottom.
     * @param side 0 for all actors, 1 for the players or 2 for the enemies.
     * @param yaw Degrees to turn the positions by before measuring.
     * @param pivot_x X of the point to turn around.
     * @param pivot_z Z of the point to turn around.
     */
    void measure_fighter_bounds(s32 side, float yaw, float pivot_x, float pivot_z);

    /** @brief Move the camera's distance scale and its roll towards their goals. */
    void move_camera_scale_and_roll();

    /** @brief Move the camera's position and target towards their goals, limited by the current speed. */
    void move_camera_to_goal();

    /**
     * @brief Place the camera's goal around an actor at the current yaw, far enough away to fit the actor's height.
     * @param actor Actor to look at.
     * @param preset Entry of the pitch and distance tables.
     */
    void place_camera_around_actor(BattleActor* actor, s32 preset);

    /**
     * @brief Let the camera follow an actor.
     * @param actor Actor to follow; null keeps the current one.
     */
    void set_camera_actor(s32 actor);

    /**
     * @brief Give the action camera a place to keep on the screen.
     * @param position Center of the place; null keeps the current one.
     * @param shape 1 for an upright cylinder, otherwise a sphere.
     * @param radius Radius of the place.
     * @param height Height of the cylinder.
     */
    void set_camera_focus(FieldVec4A* position, s8 shape, float radius, float height);

    /**
     * @brief Choose what the action camera shows and turn it sideways to the line between the actor and its subject.
     * @param uses_focus_position Nonzero to aim at the focus position, 0 to aim at the actor's target.
     * @param framed_objects Bit 0 keeps the target on the screen, bit 1 the focus position.
     * @param added_distance Distance added to the computed one.
     */
    void set_camera_framing(s32 uses_focus_position, s32 framed_objects, float added_distance);

    /**
     * @brief Switch the battle camera to another mode and load the mode's delays and speeds.
     * Versus battles, the player's camera setting and an escape can change or block the request.
     */
    void set_camera_mode(s32 value, s32 value2);

    /**
     * @brief Give the camera the renderer's extra full screen filter with its default colors, switched off.
     * @param renderer Renderer that owns the filter.
     * @param display Display the filter works on.
     * TODO: My guess is that the filter blurs or tints the picture during camera effects; I have not seen it in the game.
     */
    void set_up_camera_filter(LibRenderer* renderer, LibDisplay* display);

    /** @brief Shake the battle camera, unless a longer shake is running. */
    void start_battle_camera_shake(FieldVec4A* object, FieldVec4A* object2, float amount, float amount2);

    /** @brief Aim at the upper body of the introduced enemy, reset the camera's delays and speeds and work out the distance at which the enemy fits the screen. */
    void start_enemy_shot();

    /** @brief Turn the camera's yaw towards its goal, slowly at first when the goal is far away. */
    void turn_camera_to_goal();

    /** @brief Keep the acting actor, its target and the focus position on the screen during a skill or a spell. */
    void update_action_camera();

    /** @brief Update the battle camera: run its mode, count its timers down, apply the shake and keep it above the ground. */
    void update_battle_camera();

    /** @brief Show a dying boss: first together with the player, then past a player's shoulder, then from the front while turning. */
    void update_boss_dying_camera();

    /** @brief Run the camera's current mode, then move the camera towards the goals the mode has set. */
    void update_camera_mode();

    /** @brief Show one actor from close by, using the shot chosen for the victory pose or the level up. */
    void update_closeup_camera();

    /** @brief Look straight down at a fallen party member and rise slowly while rolling. */
    void update_defeat_camera();

    /** @brief Introduce an enemy: pick a shot by the enemy's id, size and the number of enemies, then run it until it ends. */
    void update_enemy_shot();

    /** @brief Enemy introduction shot that cuts between several close views and ends by zooming out from the head. */
    void update_enemy_shot_cuts();

    /** @brief Enemy introduction shot that drops from high above to a low view of the enemy's front. */
    void update_enemy_shot_descent();

    /** @brief Enemy introduction shot that first shows the enemy from the side, then looks past it at a player. */
    void update_enemy_shot_face_player();

    /** @brief Enemy introduction shot from very far away that pans sideways past the enemy while the target sways a little. */
    void update_enemy_shot_far_pan();

    /** @brief Enemy introduction shot that shows two enemies, one near the camera and one behind it. */
    void update_enemy_shot_pair();

    /** @brief Enemy introduction shot that rises from the enemy's feet to its head. */
    void update_enemy_shot_rise();

    /** @brief Enemy introduction shot that starts high on one side of the enemy and swings around to a low view from the other. */
    void update_enemy_shot_swing();

    /** @brief Enemy introduction shot that moves around the enemy's front from a close view to a wider one. */
    void update_enemy_shot_turn();

    /** @brief Follow the actor from far away at a fixed angle, as when nothing happens or the party escapes. */
    void update_far_camera();

    /**
     * @brief Follow the controlled actor and look ahead in the direction it moves.
     * Distance and pitch depend on the player's camera settings.
     */
    void update_follow_camera();

    /** @brief Keep all actors of the chosen side on the screen, as versus battles do. */
    void update_group_camera();

    /** @brief Run the battle introduction, then make all actors visible and hand over to the normal camera. */
    void update_intro_camera();

    /** @brief Battle introduction that starts far away and flies in to the enemies. Used for encounter kind 1. */
    void update_intro_fly_in();

    /**
     * @brief Battle introduction that starts behind the enemies and backs away in a straight line until all of them are visible.
     * Used for encounter kind 3. A versus battle would frame both sides.
     */
    void update_intro_pull_back();

    /** @brief Battle introduction that starts low behind the enemies and sweeps back to an overview of them. */
    void update_intro_sweep();

    /** @brief Look at the followed actor from close by, as when the battle menu is open. */
    void update_near_camera();

    /** @brief Watch the followed actor from high up while swinging slowly from side to side. Used by a long skill and a spell. */
    void update_swinging_camera();

    /** @brief Show the followed actor and its target, turning sideways to the line between them. */
    void update_target_camera();

    /**
     * @brief Let the second controller switch a free camera on and off and fly it around.
     * The directional buttons and two shoulder buttons move the point the camera looks at, or the camera itself while Start is held.
     */
    void move_free_camera();

    FieldVec4A goal_position;
    FieldVec4A goal_target;
    FieldVec4A position_offset;
    FieldVec4A target_offset;
    FieldVec4A sight_point;
    float obstacle_height;
    float obstacle_yaw;
    FieldVec4A look_ahead;
    FieldVec4A shake_amplitude;
    FieldVec4A shake_origin;
    FieldVec4A focus_position;
    LibMatrix44Value orientation_matrix;
    s16 mode_step;
    s16 mode_substep;
    s16 is_shot_mirrored;
    s16 is_shot_random;
    BattleActor* followed_actor;
    BattleActor* introduced_enemy;
    float focus_height;
    float focus_radius;
    float aperture;
    float projection_distance;
    float target_distance;
    float yaw;
    float goal_yaw;
    float turn_delay;
    float mode_time;
    float swing_time;
    s32 unk178;
    float mode_time_left;
    float swing_distance;
    float move_delays[2];
    float scale_delays[2];
    float speed;
    float max_speed;
    float acceleration;
    float goal_distance_scale;
    float scale_speed;
    float max_scale_speed;
    float scale_acceleration;
    float goal_roll;
    float roll_speed;
    float max_roll_speed;
    float roll_acceleration;
    float shake_time_left;
    float shake_duration;
    float shake_falloff;
    float last_distance;
    float last_distance_scale;
    float follow_distance;
    float wide_view_time;
    float bounds_center_x;
    float bounds_center_z;
    float bounds_width;
    float bounds_depth;
    float bounds_top;
    float bounds_bottom;
    float intro_duration_scale;
    float focus_distance;
    s32 uses_focus_position;
    s32 framed_objects;
    u8 focus_shape;
    u8 mode;
    u8 framed_side;
    u8 closeup_kind;
    u8 intro_kind;
    u8 is_intro_over;
    u8 is_mode_new;
    u8 unk20b;
    u8 measures_target_distance;
#ifdef SO3_BATTLE_3253
    BattleActor* closeup_players[3];
#else
    BattleActor* closeup_players[6];
#endif
    s32 closeup_player_count;
    float shot_time_left;
    float shot_distance;
    BattleActor* near_actor;
    BattleActor* far_actor;
    float enemy_shot_distance;
#ifdef SO3_BATTLE_3253
    u8 is_free_camera;
    FieldVec4A free_position;
    u8 unk250[0x10];
#endif
};

#endif
