#ifndef SO3_OVERLAYS_3253_00_MAGIC_LIGHTNING_BLAST_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_LIGHTNING_BLAST_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"

class Battle386D60Line;

class BattleActor;

/** Lightning of Lightning Blast, with vtable D_166190 in main data. */
class BattleLightningBlast : public BattlePooledEffect
{
public:
    BattleLightningBlast()
    {
        thunder = 0;
        hit_timer = 6.0f;
        is_finished = 0;
    }

    virtual ~BattleLightningBlast();

    virtual void update();

    virtual s32 create();

    /**
     * @brief Make the visible lightning along the line. If that fails, the blast counts as over.
     * @return Always one.
     */
    s32 start_lightning_blast();

    /** @brief Hit every living actor that the lightning goes through, every six ticks, and end when the lightning is over. */
    void update_lightning_blast();

    FieldVec4A position;
    FieldVec4A direction;
    BattleActor* caster;
    BattleActor* target;
    s32 texture;
    Battle386D60Line* thunder;
    float hit_timer;
    s32 attack_kind;
    s32 attack_index;
    u8 is_finished;
    u8 unk6d[0x3];
};

#endif
