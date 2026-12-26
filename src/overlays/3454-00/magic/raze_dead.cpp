#include "overlays/3454-00/magic/raze_dead.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;

/**
 * @brief Update the effect and apply the spell to the target after 140 ticks. Finish once the particles are gone.
 */
void BattleRazeDeadEffect::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    switch (state)
    {
    case 0:
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 140.0f))
        {
            state++;
            ((BattleActor*)attacker)->battle_apply_attack_hit((BattleActor*)this->target, &position, attack_kind, attack_index, 0, 0x100, 0, 0);
        }

        break;
    case 1:
        if (battle_part_is_finished(&part_set))
        {
            stop_effect_emitters(&pool);
            state++;
            return;
        }

        break;
    default:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            is_finished = 1;
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRazeDeadEffect::~BattleRazeDeadEffect()
{
}

struct Battle3822C0Object3Base
{
    u8 unk00[0x18];
};

class Battle3822C0Object3 : public Battle3822C0Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

/**
 * @brief Start the effect of Raze Dead on the first target. If it cannot be made, the spell is applied right away.
 * @param self Spell script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleMagicScript::create_raze_dead_effect()
{
    BattleModelObject* target_actor = targets[0];
    FieldVec4A position = target_actor->position;
    BattleRazeDeadEffect* made = new (0) BattleRazeDeadEffect;
    BattleRazeDeadEffect* effect = made;

    if (effect != 0)
    {
        effect->target = target_actor;
        effect->attacker = (void*)((s32)(void*)caster);
        ((Battle3822C0Object3*)&effect->pool)->func_slot2C();
        effect->attack_kind = 0;
        effect->attack_index = 0x1B;
        effect->unk458[0] = 0;
        bool has_failed = 1;
        effect->position = position;
        effect->rotation = target_actor->rotation;

        if (effect->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

            if (slot >= 0)
            {
                effects[0].slot = slot;
                effects[0].pool = 2;
                has_failed = 0;
                effect->pool = 2;
                effect->slot = slot;
            }
        }

        if (has_failed)
        {
            effect->destroy();
            effect = 0;
            FlushCache(0);
        }
    }

    effects[0].effect = effect;

    if (effect == 0)
    {
        caster->battle_apply_attack_hit((BattleActor*)target_actor, &position, 0, 0x1B, 0, 0x100, 0, 0);
    }

    sequencer = (BattleSequencer*)(s32)battle_start_sequencer(target_actor, (void*)battle_get_indexed_entry(&data, 2));
}

/**
 * @brief Run the spell Raze Dead. It ends when its effect is over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_raze_dead_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(0, 1.0f);
            create_raze_dead_effect();
            step = 1;
            break;
        case 1:
            u8 is_finished = 1 & 0xFF;
            BattleEffect* effect = effects[0].effect;

            if (effect != 0)
            {
                if (effect->is_finished == 0)
                {
                    is_finished = 0;
                }
                else
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, effects[0].pool, effects[0].slot);
                    effects[0].effect = 0;
                }
            }

            if (!!is_finished)
            {
                step = 2;
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_index = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
