#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2BF720Object2;
struct Battle2EE190Object;
class BattleGeneralAttack;

/** Battle object with vtable D_1617D0 in main data. */
class BattleMirageActor : public BattlePlayerActor
{
public:
    virtual ~BattleMirageActor();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    s32 hit_target;
    u8 unk2ed0[0x8];
    Battle2BF720Object2* combo_attack;
    s16 combo_attack_slot;
    s16 combo_attack_pool;
    s32 combo_attack_serial;
    u8 unk2ee4[0xC];
    FieldVec4A unk2ef0;
    float rush_speed;
    float rush_turn_angle;
    float rush_time;
    float attack_move_delay;
};

/**
 * @brief Let the player continue attack 6 with another attack, once its motion is over.
 * @param self Actor to work on.
 * @return Whether another attack was started.
 */
u8 update_mirage_attack_chain(BattleMirageActor* self);

/**
 * @brief Stop the battle skill early and fade out its effect, if the effect has not gone past a frame.
 * @param self Actor to work on.
 * @param last_frame Frame up to which the effect still fades, or a negative value for any frame.
 */
void stop_mirage_skill(BattleMirageActor* self, float last_frame);

void* construct_mirage_actor(Battle2EE190Object* self);

#endif
