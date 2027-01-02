#ifndef SO3_OVERLAYS_3454_00_SKILLS_ACROBAT_LOCUS_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_ACROBAT_LOCUS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

/** Battle object with vtable D_160F30 in main data. */
class BattleAcrobatLocusEffect : public BattleGeneralAttack
{
public:
    BattleAcrobatLocusEffect()
    {
        is_mirage = 0;
    }

    virtual ~BattleAcrobatLocusEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    s8 is_mirage;
    u8 unk601[0xF];
};

#endif
