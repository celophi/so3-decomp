#ifndef SO3_OVERLAYS_3454_00_SKILLS_ETHEREAL_BLAST_H
#define SO3_OVERLAYS_3454_00_SKILLS_ETHEREAL_BLAST_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2B5C60Object;
class Battle2B60B0Object4;
class BattleEffect;
class BattleFaytActor;

/** Battle object with vtable D_15FC10 in main data. */
class BattleEtherealBlastEffect : public BattleEffect
{
public:
    BattleEtherealBlastEffect()
    {
        hit_mode = 2;
        hit_interval = 6.0f;
        is_ending = 0;
    }

    virtual ~BattleEtherealBlastEffect();

    virtual void update();

    virtual void fade_out();

    Battle2B5C60Object* light;
    float light_brightness;
    u8 is_ending;
    u8 unk469[0x7];
};

/**
 * @brief Stop the ability and let its beam fade.
 * @param self Fayt.
 */
void stop_ethereal_blast(BattleFaytActor* self);

/**
 * @brief Update the ability that shoots a beam. It creates a flash and the beam, then waits for the motion to end.
 * @param self Fayt.
 */
void update_ethereal_blast_skill(Battle2B60B0Object4* self);

#endif
