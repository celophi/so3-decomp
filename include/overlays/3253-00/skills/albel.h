#ifndef SO3_OVERLAYS_3253_00_SKILLS_ALBEL_H
#define SO3_OVERLAYS_3253_00_SKILLS_ALBEL_H

#include "types.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2E5560Object;

/** Battle object with vtable D_15C940 in main data. */
class BattleAlbelActor : public BattlePlayerActor
{
public:
    virtual ~BattleAlbelActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    u8 unk2ecc[0x24];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    BattleEffectHandle<BattleGeneralAttack> aura_wall;
    u8 unk2f08[0x8];
    FieldVec4A dash_velocity;
    FieldVec4A last_position;
    u8 has_hit_target;
    u8 unk2f31[0xF];
};

/** When a series of slashes turns and moves Albel in one of its steps, and how. */
struct AlbelSlashStep
{
    float turn_frame;
    float turn_rate;
    float move_frame;
    float distance;
};

/**
 * @brief Clean up what an earlier skill left behind before a new one starts. An aura wall jumps to its end.
 * @param self Actor to work on.
 */
static inline void prepare_albel_skill(BattleAlbelActor* self)
{
    self->ability_active = 0;
    self->has_placed_object = 0;

    if (self->sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
        self->sequencer = 0;
    }

    BattleGeneralAttack* aura_wall = self->aura_wall.object;

    if (aura_wall != 0)
    {
        bool is_loaded = self->aura_wall.is_registered();

        if (is_loaded)
        {
            battle_set_part_frame(&aura_wall->part_set, 300.0f);
        }

        self->aura_wall.object = 0;
        self->aura_wall.pool = -1;
        self->aura_wall.slot = -1;
        self->aura_wall.serial = -1;
    }
}

/**
 * @brief Run Albel's flying dash attack. The dash ends when he slows down, is blocked, or after a short time.
 * @param self Actor to work on.
 */
void update_albel_dash_attack(BattleAlbelActor* self);

/**
 * @brief Run Albel's attack that swings from side to side. It goes on until it hits, he stops getting further, or he has done it eight times.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_zigzag_attack(BattleAlbelActor* self);

/**
 * @brief Let Albel step aside before his attack when the target attacks him, or use a high attack when the target is above him.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_sidestep_attack(BattleAlbelActor* self);

/**
 * @brief Run Albel's attack that creates one effect and can go on with a second step.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_two_step_attack(BattleAlbelActor* self);

/**
 * @brief Run Albel's attack that goes on while the player presses the button and has fury left.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_repeated_attack(BattleAlbelActor* self);

void* construct_albel_actor(Battle2E5560Object* self);

#endif
