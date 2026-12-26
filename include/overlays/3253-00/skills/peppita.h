#ifndef SO3_OVERLAYS_3253_00_SKILLS_PEPPITA_H
#define SO3_OVERLAYS_3253_00_SKILLS_PEPPITA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2BAB50Object;
class BattleEffect;

/** Battle object with vtable D_15B410 in main data. */
class BattlePeppitaActor : public BattlePlayerActor
{
public:
    virtual ~BattlePeppitaActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleEffect> ability_effect;
    u8 unk2ecc[0x24];
    FieldVec4A pull_position;
    FieldVec4A lure_direction;
    float step_timer;
    float lure_length;
    float lure_speed;
    s32 unk2f1c;
    void* lure_target;
    void* lure_tip;
    s32 lure_motion;
    u8 is_lure_out;
    u8 unk2f2d[0x3];
};

/**
 * @brief Update the light attack from a distance: turn to the target and rush at it.
 * @param actor Peppita.
 */
void update_peppita_long_light_attack(void* actor);

/**
 * @brief Turn a close attack into its counter version when the target faces Peppita and is attacking. She cannot be hit for a while then.
 * @param self Peppita.
 */
void start_peppita_counter(BattlePeppitaActor* self);

void* func_002C20D0(Battle2BAB50Object* self);

#endif
