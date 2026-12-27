#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits.
 */
void BattleMagicScript::create_ifrit_sword_attack()
{
    BattleActor* target_actor = (BattleActor*)targets[0];
    BattleGeneralAttack* attack = new (119, g_ifrit_sword_cpp_name) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->target = target_actor;
        attack->attacker = caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->set_attack(0, 8);
        FieldVec4A position = caster->position;
        attack->position = position;
        FieldVec4A rotation = caster->rotation;
        attack->rotation = rotation;
        s32 shape_data = battle_get_indexed_entry(&data, 1);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 2) - shape_data);
        bool has_failed = true;

        if (shape_data != 0 && (attack->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF))
        {
            s32 slot = g_battle->app->effects->add(attack, 1, 2);

            if (slot >= 0)
            {
                attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(&data, 3), battle_get_indexed_entry(&data, 4));
                attack->pool = 2;
                attack->slot = slot;
                has_failed = false;
                attack->hit_interval = 30.0f;
                attack->add_window(4, 30.0f, 210.0f);
                attack->add_window(8, 32.0f, 212.0f);
                attack->add_window(0x10, 39.0f, 51.0f);
                attack->add_window(0x10, 130.0f, 165.0f);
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
        battle_show_debug_text(new (166, g_ifrit_sword_cpp_name) BattleDebugText, g_ifrit_sword_object_text);
    }

    if (state.is_file_borrowed == 0)
    {
        sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (172, g_ifrit_sword_cpp_name) BattleDebugText, g_ifrit_sword_sequencer_text);
        }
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
                create_magic_start_rings(3.0f);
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
