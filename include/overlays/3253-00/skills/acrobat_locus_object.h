#ifndef SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

/** Battle object with vtable D_15C530 in main data. */
class BattleAcrobatLocusEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleAcrobatLocusEffect();

    virtual void update();

    virtual void on_hit_actor();
};

#endif
