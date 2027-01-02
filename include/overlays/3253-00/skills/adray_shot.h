#ifndef SO3_OVERLAYS_3253_00_SKILLS_ADRAY_SHOT_H
#define SO3_OVERLAYS_3253_00_SKILLS_ADRAY_SHOT_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2F13A0Object;

/** Battle object with vtable D_161A40_old in main data. */
class BattleAdrayShot : public BattleGeneralFlight
{
public:
    BattleAdrayShot()
    {
        clear_vector((LibVector4*)&spin_x);
        scroll_phase = 0.0f;
        second_scroll_phase = 0;
        third_scroll_phase = 0;
        spin_time = 0;
    }

    virtual ~BattleAdrayShot();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void finish_at();

    void* cylinder;
    s32 second_cylinder;
    float scroll_phase;
    s32 second_scroll_phase;
    s32 third_scroll_phase;
    u8 unk524[0xC];
    float spin_x;
    float spin_y;
    float spin_z;
    u8 unk53c[0x4];

    union
    {
        s32 spin_time;
        u8 unk540;
        BattleFlagBits unk540_bits;
    };

    union
    {
        u8 unk544;
        BattleFlagBits unk544_bits;
    };

    s32 charge_pool;
    s32 charge_slot;
    s32 charge_serial;
    u8 unk554[0xC];
};

/** Battle object with vtable D_161AD0_old in main data. */
class BattleAdrayCharge : public BattleEffect
{
public:
    virtual ~BattleAdrayCharge();

    virtual void on_model_created();

    s32 ball_node;
    u8 unk464[0xC];
};

#endif
