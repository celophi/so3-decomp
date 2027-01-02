#ifndef SO3_OVERLAYS_3253_00_SKILLS_FLASH_CHARIOT_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_FLASH_CHARIOT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class Battle2B2050Object;

struct LibVector4;

/** Battle object with vtable D_15C5A0 in main data. */
class BattleFlashChariotEffect : public BattleGeneralAttack
{
public:
    BattleFlashChariotEffect()
    {
        end_sequence = 0;
    }

    virtual ~BattleFlashChariotEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor with the current punch. The fast punches land at a random point near the fist, and the last two knock the target away.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     * @param unused Not used.
     * @param unused2 Not used.
     * @param unused3 Not used.
     * @param unused4 Not used.
     */
    void hit_actor_with_flash_chariot(void* origin, const LibVector4* point, void* hit_actor, s32 unused, s32 unused2, s32 unused3, s32 unused4);

    Battle2B2050Object* fist_node;
    s32 end_sequence;
    u8 unk608[0x8];
};

#endif
