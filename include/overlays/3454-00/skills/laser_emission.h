#ifndef SO3_OVERLAYS_3454_00_SKILLS_LASER_EMISSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_LASER_EMISSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2D85C0Object;
struct Battle2D89B0Object;
class Battle2D8AD0Object4;
class BattleEffect;
class BattleMariaActor;

/** Battle object with vtable D_160DE0 in main data. */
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

    /** @brief Fade out the beam and its three extra nodes. */
    void fade_out_laser_emission();

    /**
     * @brief Hit an actor with four times the normal power.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_laser_emission(void* origin, void* contact_point, void* actor);

    void* beam_start_node;
    void* beam_end_node;
    void* fade_nodes[3];
    u8 unk474[0xC];
};

/**
 * @brief End the beam quickly if it has not finished its first hits yet.
 * @param self Beam effect.
 */
void cancel_laser_emission(Battle2D85C0Object* self);

void* func_002D89B0(Battle2D89B0Object* self);

/**
 * @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion.
 * @param self Maria.
 */
void update_laser_emission_skill(Battle2D8AD0Object4* self);

#endif
