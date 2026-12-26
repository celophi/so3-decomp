#ifndef SO3_OVERLAYS_3253_00_SKILLS_FAIRY_ARTS_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_FAIRY_ARTS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_models.h"

class BattleFairyArtsEffect;
class BattlePeppitaActor;
struct Battle2BCCD0Object;
struct Battle2BD950Object;

/** Battle object with vtable D_15B590 in main data. */
class BattleFairyArtsEffect : public BattleEffect
{
public:
    BattleFairyArtsEffect()
    {
        state = 0;
        ground_ring = 0;
        is_canceled = 0;
    }

    virtual ~BattleFairyArtsEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor();

    LibTransform* fairy_node;
    BattleRangeCircleModel* ground_ring;
    u8 is_canceled;
    u8 unk459[0x7];
};

extern float D_3E1ED0[];

/**
 * @brief Create the effect on the ground below the fairy.
 * @param self Fairy effect.
 */
void create_fairy_arts_ring(BattleFairyArtsEffect* self);

/**
 * @brief Stop the ability and let the fairy leave at its next exit time.
 * @param self Peppita.
 */
void stop_fairy_arts(BattlePeppitaActor* self);

#endif
