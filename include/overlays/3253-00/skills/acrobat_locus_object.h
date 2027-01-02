#ifndef SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_ACROBAT_LOCUS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

struct LibVector4;

/** Battle object with vtable D_15C530 in main data. */
class BattleAcrobatLocusEffect : public BattleGeneralAttack
{
public:
    virtual ~BattleAcrobatLocusEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor with the current kick, using the knockback, resistance and sound of that kick.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_acrobat_locus(void* origin, const LibVector4* point, void* hit_actor);
};

#endif
