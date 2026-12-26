#ifndef SO3_OVERLAYS_3253_00_SKILLS_STRAYER_VOID_H
#define SO3_OVERLAYS_3253_00_SKILLS_STRAYER_VOID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleFaytActor;
class BattleGeneralAttack;

/** Battle object with vtable D_15B2B0 in main data. */
/** Shape of the effect whose texture scrolls. */
struct ScrollingAuraShape
{
    u8 unk00[0x7D0];
    float scroll_x;
    float scroll_y;
};

class BattleStrayerVoidEffect : public BattleGeneralAttack
{
public:
    BattleStrayerVoidEffect()
    {
        scroll_times[0] = 0.0f;
        scroll_times[1] = 0.0f;
        is_ending = 0;
    }

    virtual ~BattleStrayerVoidEffect();

    virtual void update();

    virtual void on_model_created();

    ScrollingAuraShape* aura_shapes[2];
    float scroll_times[2];
    LibTransform* spin_node;
    u8 is_ending;
    u8 unk615[0xB];
};

#endif
