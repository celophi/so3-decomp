#ifndef SO3_OVERLAYS_3454_00_BATTLE_FLIGHT_H
#define SO3_OVERLAYS_3454_00_BATTLE_FLIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_tail_line.h"

/** How the tail line of a flight looks, and whether it follows one frame late. */
struct BattleFlightTailSettings
{
    FieldVec4A start_color;
    FieldVec4A end_color;
    float start_width;
    float end_width;
    s32 point_count;
    s32 has_delay;
};

class BattleRootParticle;
class LibTransform;

/** First 0xA0 bytes of BattleFlightState: its data ahead of the vtable pointer. */
struct BattleFlightStateData
{
    enum HomingMode
    {
        HOMING_NONE = 0,
        HOMING_YAW_AND_PITCH = 1,
        HOMING_DIRECT = 2,
        HOMING_SCATTER = 3
    };

    FieldVec4A speed;
    FieldVec4A end_position;
    FieldVec4A fixed_goal;
    FieldVec4A trail_unk270;
    FieldVec4A previous_position;
    FieldVec4A homing_settings;
    s32 homing_mode;
    LibTransform* goal_node;
    BattleRootParticle* trail;
    s32 trail_particle_count;
    float trail_interval;
    float trail_time;
    float homing_duration;
    float homing_time;
    float distance;
    float end_fade_rate;
    float hit_line_radius;
    s32 tail_line;
    u8 hit_target_flags;
    u8 has_fixed_goal;
    u8 unk4f2;
    u8 is_homing;
    u8 is_ending;
    u8 deletes_itself;
    u8 ends_at_hit;
    u8 sets_trail_unk270;
    u8 can_hit;
    u8 hits_along_path;
    u8 is_moving;
    u8 counts_miss;
#ifndef SO3_BATTLE_3253
    u8 has_ended;
#endif
    u8 pierces;
};

/** Extra base of many battle effects, with vtable D_15EE20 in main data. It moves a projectile and turns it toward its goal. */
class BattleFlightState : public BattleFlightStateData
{
public:
    /** @brief Start without homing, trail or tail line. */
    BattleFlightState();

    virtual ~BattleFlightState()
    {
    }

    virtual void create_tail_line(const BattleFlightTailSettings* settings) = 0;

    /**
     * @brief Turn the flight in a way of its own. Homing modes above three use this.
     * @param position Position.
     * @param goal Point it flies to.
     * @param direction Direction, updated.
     */
    virtual void update_homing(const FieldVec4A* position, const FieldVec4A* goal, FieldVec4A* direction);

    /**
     * @brief Choose how the flight turns toward its goal.
     * @param mode How it turns.
     * @param settings Turn speeds of the mode, or null to keep them.
     * @param duration Time after which the flight stops turning, or zero for no turning.
     */
#ifdef SO3_BATTLE_3253
    inline void set_homing(s32 mode, const FieldVec4A* settings, float duration)
    {
        homing_mode = mode;

        if (settings)
        {
            homing_settings = *settings;
        }

        homing_duration = duration;

        if (!(duration <= 0.0f))
        {
            is_homing = 1;
        }
    }
#else
    void set_homing(s32 mode, const FieldVec4A* settings, float duration);
#endif

    /**
     * @brief Turn the flight by its homing mode and move it on for this frame, with its acceleration.
     * @param position Position, updated.
     * @param goal Point it flies to.
     * @param direction Direction, updated.
     */
    void move(FieldVec4A* position, const FieldVec4A* goal, FieldVec4A* direction);
};

/** Battle object with vtable D_1701D0 in main data. */
class BattleGeneralFlight : public BattleEffect, public BattleFlightState
{
public:
    virtual ~BattleGeneralFlight()
    {
    }

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void create_tail_line(const BattleFlightTailSettings* settings);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_leave_field(const FieldVec4A* origin);

    virtual void finish_at();

    /**
     * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
     * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
     */
    void count_flight_miss();

    /**
     * @brief Show the hit flash at a position, end the flight and count it if it missed.
     * @param position Position of the hit.
     */
    void finish_flight_at(void* position);

    /** @brief End the flight. The body moves out of sight, and its trail and particles fade on their own. */
    void finish_flight();
};

/** Battle object with vtable D_170260 in main data. */
class BattleGeneralFlightModel : public BattleModelEffect, public BattleFlightState
{
public:
    virtual ~BattleGeneralFlightModel()
    {
    }

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    virtual void create_tail_line(const BattleFlightTailSettings* settings);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_leave_field(const FieldVec4A* origin);

    virtual void finish_at();

    /**
     * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
     * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
     */
    void count_model_flight_miss();

    /**
     * @brief Show the hit flash at a position, end the flight and count it if it missed.
     * @param position Position of the hit.
     */
    void finish_model_flight_at(void* position);

    /** @brief End the flight. The body moves out of sight, and its trail and particles fade on their own. */
    void finish_model_flight();
};

/** Members of BattleFollowUpAttack in front of its vtable pointer. */
struct BattleFollowUpAttackData
{
    void* unk00;
    s8 follows_actor_hit;
    s8 follows_object_hit;
    s8 follows_ground_hit;
    s8 has_followed;
    s32 sound;
    s32 sound_volume;
    s32 unk10;
    float start_frame;
    float end_frame;
};

/** Settings in front of some battle effects, with vtable D_162048 in main data. */
class BattleFollowUpAttack : public BattleFollowUpAttackData
{
public:
    BattleFollowUpAttack()
    {
        follows_actor_hit = 0;
        follows_object_hit = 0;
        follows_ground_hit = 0;
        has_followed = 0;
        sound = -1;
        start_frame = 0;
        end_frame = 3.4028235e38f;
    }

    virtual s32 prepare_next_attack(void* object) = 0;
};

/** Battle effect with settings in front, with vtable D_161FA0 in main data. */
class BattleFollowUpFlightModel : public BattleFollowUpAttack, public BattleGeneralFlightModel
{
public:
    virtual s32 prepare_next_attack(void* object);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual ~BattleFollowUpFlightModel()
    {
    }
};

/** Battle effect with settings in front, with vtable D_161EF0 in main data. */
class BattleFollowUpFlight : public BattleFollowUpAttack, public BattleGeneralFlight
{
public:
    virtual s32 prepare_next_attack(void* object);

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual ~BattleFollowUpFlight();
};

#endif
