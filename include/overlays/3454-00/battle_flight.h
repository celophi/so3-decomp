#ifndef SO3_OVERLAYS_3454_00_BATTLE_FLIGHT_H
#define SO3_OVERLAYS_3454_00_BATTLE_FLIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** First 0xA0 bytes of BattleFlightState: its data ahead of the vtable pointer. */
struct BattleFlightStateData
{
    u8 unk460[0x60];
    s32 homing_mode;
    s32 unk4c4;
    void* unk4c8;
    s32 unk4cc;
    float unk4d0;
    float unk4d4;
    s32 unk4d8;
    u8 unk4dc[0x4];
    float distance;
    u8 unk4e4[0xC];
    s8 hit_target_flags;
    s8 unk4f1;
    u8 unk4f2[0x1];
    u8 is_homing;
    u8 unk4f4[0x4];
    s8 can_hit;
    s8 unk4f9;
    u8 unk4fa;
    u8 counts_miss;
    s8 has_ended;
    u8 unk4fd;
    u8 unk4fe[0x2];
};

/** Extra base of many battle effects, with vtable D_15EE20 in main data. */
class BattleFlightState : public BattleFlightStateData
{
public:
    BattleFlightState();

    virtual ~BattleFlightState()
    {
    }

    virtual void create_tail_line() = 0;

    virtual void update_homing();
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

    virtual void create_tail_line();

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    virtual void on_leave_field();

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

    u8 unk504[0xC];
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

    virtual void create_tail_line();

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    virtual void on_leave_field();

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

    u8 unk2c4[0xC];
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

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    virtual ~BattleFollowUpFlightModel()
    {
    }
};

/** Battle effect with settings in front, with vtable D_161EF0 in main data. */
class BattleFollowUpFlight : public BattleFollowUpAttack, public BattleGeneralFlight
{
public:
    virtual s32 prepare_next_attack(void* object);

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    virtual ~BattleFollowUpFlight();
};

#endif
