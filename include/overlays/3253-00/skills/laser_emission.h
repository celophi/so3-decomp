#ifndef SO3_OVERLAYS_3253_00_SKILLS_LASER_EMISSION_H
#define SO3_OVERLAYS_3253_00_SKILLS_LASER_EMISSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2D85C0Object;
struct Battle2D89B0Object;
class BattleEffect;
class BattleMariaActor;

/** Battle object with vtable D_15C3E0 in main data. */
class BattleLaserEmissionEffect : public BattleEffect
{
public:
    BattleLaserEmissionEffect()
    {
        state = 0;
    }

    virtual ~BattleLaserEmissionEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor();

    void* beam_start_node;
    void* beam_end_node;
    void* fade_nodes[3];
    u8 unk474[0xC];
};

/**
 * @brief Stop Laser Emission: release its sounds and end the beam quickly if it has just started.
 * @param self Maria.
 */
void stop_laser_emission(BattleMariaActor* self);

/**
 * @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion.
 * @param self Maria.
 */
void update_laser_emission_skill(BattleMariaActor* self);

#endif
