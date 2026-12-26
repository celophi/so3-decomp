#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits.
 */
void BattleMagicScript::create_ifrit_sword_attack()
{
    BattleAttackSettings settings;
    settings.data = &data;
    settings.model_entry = 0;
    settings.animation_entry = 2;
    settings.shape_entry = 1;
    settings.position = &caster->position;
    settings.rotation = &caster->rotation;
    settings.attacker = caster;
    settings.target = targets[0];
    settings.attack_index = 8;
    settings.hit_interval = 30.0f;
    settings.attack_kind = 0;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(&data, 3), battle_get_indexed_entry(&data, 4));
        attack->add_window(4, 30.0f, 210.0f);
        attack->add_window(8, 32.0f, 212.0f);
        attack->add_window(0x10, 39.0f, 51.0f);
        attack->add_window(0x10, 130.0f, 165.0f);
    }

    if (state.is_file_borrowed == 0)
    {
        sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 5));
    }
}

/**
 * @brief Run the spell Ifrit Sword. The caster is free after 180 ticks and the spell ends after 420.
 */
void BattleMagicScript::update_ifrit_sword_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                create_magic_start_rings(0, 3.0f);
            }

            create_ifrit_sword_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 180.0f) || status->phase >= 6)
            {
                state.is_caster_free = 1;
                step = 2;
            }

            break;
        case 2:
            if (!(timer < 420.0f))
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
