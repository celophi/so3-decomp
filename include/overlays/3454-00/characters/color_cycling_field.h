#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_COLOR_CYCLING_FIELD_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_COLOR_CYCLING_FIELD_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"

struct Battle266080Object2;
struct Battle2689C0Object2;

/** Plain stage used for stage number 0, with vtable D_15F180 in main data. */
class BattlePlainStage : public BattleStage
{
public:
    BattlePlainStage();

    virtual ~BattlePlainStage();

    /** Advance the stage; it has nothing of its own to do. */
    virtual void update();

    /** Unused here. */
    virtual void on_model_created();


};

/** Stage whose color keeps changing, with vtable D_15F130 in main data. */
class BattleColorCyclingStage : public BattleStage
{
public:
    BattleColorCyclingStage();

    virtual ~BattleColorCyclingStage();

    /** Let the color of the stage move from one enabled color to the next, with a rest in between. */
    virtual void update();

    /** Unused here. */
    virtual void on_model_created();

    s32 unk200;
    s32 unk204;
    s32 unk208;
    s32 unk20c[4];
    float unk21c;
};

#endif
