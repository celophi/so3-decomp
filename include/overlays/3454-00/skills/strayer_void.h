#ifndef SO3_OVERLAYS_3454_00_SKILLS_STRAYER_VOID_H
#define SO3_OVERLAYS_3454_00_SKILLS_STRAYER_VOID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2B6A60Object8;
class BattleFaytActor;
class BattleGeneralAttack;

/** Battle object with vtable D_15FC70 in main data. */
class BattleStrayerVoidEffect : public BattleGeneralAttack
{
public:
    BattleStrayerVoidEffect()
    {
        aura_scroll_time = 0;
        aura_ball_scroll_time = 0;
        is_ending = 0;
    }

    virtual ~BattleStrayerVoidEffect();

    virtual void update();

    virtual void on_model_created();

    s32 aura_shape;
    s32 aura_ball_shape;
    s32 aura_scroll_time;
    s32 aura_ball_scroll_time;
    s32 spin_node;
    u8 is_ending;
    u8 unk615[0xB];
};

/**
 * @brief Stop the ability, fade its effect out and make Fayt visible again.
 * @param self Fayt.
 */
void stop_strayer_void(BattleFaytActor* self);

/**
 * @brief Update the ability that strikes a wide area and ends next to the target.
 *
 * The first part can be kept up with the button and fury. Then Fayt fades away, appears again beside his target and strikes once more.
 *
 * @param self Fayt.
 */
void update_strayer_void_skill(Battle2B6A60Object8* self);

#endif
