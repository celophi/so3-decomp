#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the attack of Thunder Strike on the ground below the first target, with four windows in which it hits.
 */
void BattleMagicScript::create_thunder_strike_attack()
{
    BattleActor* target_actor = (BattleActor*)targets[0];
    BattleGeneralAttack* attack = new (120, g_thunder_strike_cpp_name) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->target = target_actor;
        attack->attacker = caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->set_attack(0, 13);
        attack->emitter_count = 8;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        attack->position = position;
        FieldVec4A rotation = target_actor->rotation;
        attack->rotation = rotation;
        s32 shape_data = battle_get_indexed_entry(&data, 2);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 3) - shape_data);
        bool has_failed = true;

        if (attack->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 1), shape_data, 1) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(attack, 1, 2);

            if (slot >= 0)
            {
                attack->pool = 2;
                attack->slot = slot;
                has_failed = false;
                attack->hit_interval = 25.0f;
                attack->add_window(4, 3.0f, 5.0f);
                attack->add_window(4, 17.0f, 20.0f);
                attack->add_window(4, 40.0f, 45.0f);
                attack->add_window(4, 75.0f, 200.0f);
            }
        }

        if (has_failed)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    if (attack == 0)
    {
        battle_show_debug_text(new (166, g_thunder_strike_cpp_name) BattleDebugText, g_thunder_strike_object_text);
    }

    if (state.is_file_borrowed == 0)
    {
        sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (172, g_thunder_strike_cpp_name) BattleDebugText, g_thunder_strike_sequencer_text);
        }
    }
}

/**
 * @brief Run the spell Thunder Strike. The caster is free after 240 ticks and the spell ends after 360.
 */
void BattleMagicScript::update_thunder_strike_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                create_magic_start_rings(4.0f);
            }

            create_thunder_strike_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 240.0f) || status->phase >= 6)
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
