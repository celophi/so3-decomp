#ifndef SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H
#define SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

class BattleMagicScript;

class BattleThunderEmitter;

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
    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* caster;
    BattleActor* target;
    s32 texture;
    BattleThunderEmitter* unk5c;
    float hit_timer;
    s32 attack_kind;
    s32 attack_index;
    float unk6c;
    u8 unk70;
};

#endif
