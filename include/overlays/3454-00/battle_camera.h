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
