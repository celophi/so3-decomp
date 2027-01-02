#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SHOT_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SHOT_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleAdrayCharge;

/** Battle object with vtable D_161A40 in main data. */
class BattleAdrayShot : public BattleGeneralFlight
{
public:
    BattleAdrayShot()
    {
        clear_vector((LibVector4*)&spin_angles);
        scroll_phases[0] = 0.0f;
        scroll_phases[1] = 0.0f;
        scroll_phases[2] = 0.0f;
        spin_time = 0;
    }

    virtual ~BattleAdrayShot();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void finish_at();

    /** @brief Stop the shot where it is and play the last part of its motion. */
    void end_shot();

    /** @brief Take the speed from the shot and skip to the last part of its motion. */
    void play_ending()
    {
        can_hit = 0;

        if (motion_player.get_frame() <= 95.0f)
        {
            motion_player.set_repeat(0);
            motion_player.set_frame(95.0f);
            end_mode = 1;
            end_limit = 0;
            FieldVec4A velocity;
            clear_vector((LibVector4*)&velocity);
            speed = velocity;
        }
    }

    LibBlendTarget* cylinders[2];
    float scroll_phases[3];
    s8 unk524;
    u8 unk525[0xB];
    FieldVec4A spin_angles;

    float spin_time;
    BattleAdrayCharge* charge;
    s32 charge_pool;
    s32 charge_slot;
    s32 charge_serial;
    u8 unk554[0xC];
};

/** Battle object with vtable D_161AD0 in main data. */
class BattleAdrayCharge : public BattleEffect
{
public:
    virtual ~BattleAdrayCharge();

    virtual void on_model_created();

    LibTransform* ball_node;
    u8 unk464[0xC];
};

#endif
