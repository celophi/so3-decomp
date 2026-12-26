#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Start the attack of Rock Rain on the ground below the first target.
 */
void BattleMagicScript::create_rock_rain_attack()
{
    BattleAttackSettings settings;
    settings.data = &data;
    settings.model_entry = 1;
    settings.animation_entry = 2;
    settings.shape_entry = 0;
    BattleModelObject* target_actor = targets[0];
    FieldVec4A position;
    position = target_actor->position;
    float ground = get_ground_height(&position);
    settings.position = &position;
    position.y = ground;
    settings.attacker = caster;
    settings.attack_index = 10;
    settings.hit_interval = 40.0f;
    settings.target = (BattleActor*)target_actor;
    settings.attack_kind = 0;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        attack->add_window(4, 90.0f, 320.0f);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0 && attack != 0)
    {
        sequencer->transform = attack->sound_emitter;
        sequencer->owns_transform = 0;
    }
}

/**
 * @brief Run the spell Rock Rain. The caster is free after 150 ticks and the spell ends after 600.
 */
void BattleMagicScript::update_rock_rain_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(0, 2.5f);
            create_rock_rain_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 150.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 600.0f))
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

        timer += g_frame_ticks;
    }
}
