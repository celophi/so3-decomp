#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SEA_GATE_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SEA_GATE_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2F0E00Object3;

/** Battle object with vtable D_1619D0 in main data. */
class BattleSeaGateEffect : public BattleGeneralAttack
{
public:
    BattleSeaGateEffect()
    {
        spin_sequence = 0;
        end_sequence = 0;
    }

    virtual ~BattleSeaGateEffect();

    virtual void update();

    virtual void on_model_created();

    s32 wave_node;
    s32 spin_sequence;
    s32 end_sequence;
    float turn_angle;
};

void update_adray_sea_gate(Battle2F0E00Object3* self);

#endif
