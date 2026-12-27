#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Start the attack of Southern Cross on the ground below the caster.
 */
void BattleMagicScript::create_southern_cross_attack()
{
    BattleAttackSettings settings;
    settings.data = &data;
    settings.shape_entry = 0;
    settings.model_entry = 1;
    settings.animation_entry = 2;
    FieldVec4A position;
    position = caster->position;
    float ground = get_ground_height(&position);
    settings.position = &position;
    position.y = ground;
    settings.rotation = &caster->rotation;
    settings.attacker = caster;
    settings.target = targets[0];
    settings.attack_index = 16;
    settings.hit_interval = 12.0f;
    settings.attack_kind = 0;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(caster->get_chain_bonus());
        }

        attack->add_window(4, 70.0f, 135.0f);
    }

    sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));
}

/**
 * @brief Run the spell Southern Cross. The caster is free after 180 ticks and the spell ends after 360.
 */
void BattleMagicScript::update_southern_cross_spell()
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

            create_southern_cross_attack();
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
            if (!(timer < 360.0f))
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
