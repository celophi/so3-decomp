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
    u8 unk4c4[0x1C];
    float distance;
    u8 unk4e4[0xC];
    s8 hit_target_flags;
    u8 unk4f1[0x2];
    u8 is_homing;
    u8 unk4f4[0x4];
    s8 can_hit;
    u8 unk4f9[0x2];
    u8 counts_miss;
    s8 has_ended;
    u8 unk4fd[0x3];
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
