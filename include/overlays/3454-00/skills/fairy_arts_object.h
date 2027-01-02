#ifndef SO3_OVERLAYS_3454_00_SKILLS_FAIRY_ARTS_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_FAIRY_ARTS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

extern float D_3E0540[];

class BattleFairyArtsEffect;
class BattlePeppitaActor;
struct Battle2BD950Object;

/** Battle object with vtable D_15FF60 in main data. */
class BattleFairyArtsEffect : public BattleEffect
{
public:
    BattleFairyArtsEffect()
    {
        state = 0;
        ground_ring = 0;
        is_canceled = 0;
    }

    /** @brief Cancel the attack. It leaves at the next of three exit times, or runs on to its end if all have passed. */
    void cancel()
    {
        is_canceled = 1;

        for (s32 i = 0; i < 3; i++)
        {
            s32 row = i * 2;

            if (!!(timer <= D_3E0540[row]))
            {
                second_step = i;
                return;
            }
        }

        second_step = 100;
    }

    virtual ~BattleFairyArtsEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /** @brief Cancel the attack. It leaves at the next of three exit times, or runs on to its end if all have passed. */
    void cancel_fairy_arts();

    /** @brief Create the effect on the ground below the fairy. */
    void create_fairy_arts_ring();

    /**
     * @brief Hit an actor. The step of the attack decides how far the actor is thrown.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_fairy_arts(void* origin, void* point, void* hit_actor);

    LibTransform* fairy_node;
    BattleEffect* ground_ring;
    void* impact_node;
    void* second_impact_node;
    u8 is_canceled;
    u8 unk471[0xF];
};

void* func_002BD950(Battle2BD950Object* self);

#endif
