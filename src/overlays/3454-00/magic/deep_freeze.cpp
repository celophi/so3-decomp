#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Start the attack of Deep Freeze on the ground below the first target, with its sequence.
 */
void BattleMagicScript::create_deep_freeze_attack()
{
    BattleAttackSettings settings;
    settings.data = &data;
    settings.animation_entry = 2;
    settings.shape_entry = 1;
    settings.model_entry = 0;
    BattleModelObject* target_actor = targets[0];
    FieldVec4A position;
    position = target_actor->position;
    float ground_y = get_ground_height(&position);
    settings.position = &position;
    position.y = ground_y;
    settings.attacker = caster;
    settings.attack_index = 9;
    settings.hit_interval = 45.0f;
    settings.target = (BattleActor*)target_actor;
    settings.attack_kind = 0;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        attack->releases_at_end = 0;
        attack->add_window(4, 95.0f, 314.0f);
        effects[0].slot = settings.slot;
        effects[0].pool = settings.pool;
    }

    effects[0].effect = attack;
    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && attack != 0)
    {
        sequencer->transform = attack->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Deep Freeze. It ends when the attack is over; the caster is free after 120 ticks.
 */
void BattleMagicScript::update_deep_freeze_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(0, 2.0f);
            create_deep_freeze_attack();
            step = 1;
            break;
        case 1:
            if (g_battle->status->phase <= 5)
            {
                BattleMagicScriptEffect* first_entry = effects;
                BattleEffect* effect = first_entry->effect;
                BattleMagicScriptEffect* entry = first_entry;

                if (effect != 0)
                {
                    if (effect->is_finished != 0)
                    {
                        g_battle->app->effects->remove(entry->pool, entry->slot);
                        first_entry->effect = 0;
                        step = 2;
                    }
                }
                else
                {
                    step = 2;
                }
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_data = 0;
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

            if (!(time < 120.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
