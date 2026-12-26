#ifndef SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H
#define SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleMagicScript;

class Battle386D60Line;
class BattleActor;

/** Burst of lightning at a target, with vtable D_16C3B0 in main data. */
class BattleLightningBlast : public BattlePooledEffect
{
public:
    virtual ~BattleLightningBlast();

    /** Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over. */
    virtual void update();

    /** Make the visible lightning along the line. If that fails, the blast counts as over. */
    virtual s32 create();

    /**
     * @brief Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over.
     */
    void update_lightning_blast();

    /**
     * @brief Make the visible lightning along the line. If that fails, the blast counts as over.
     * @return Always one.
     */
    s32 start_lightning_blast();

    u8 unk28[0x8];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleActor* unk50;
    BattleActor* unk54;
    s32 unk58;
    Battle386D60Line* unk5c;
    float unk60;
    s32 unk64;
    s32 unk68;
    float unk6c;
    u8 unk70;
};

#endif
