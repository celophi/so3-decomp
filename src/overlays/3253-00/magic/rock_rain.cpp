#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Start the attack of Rock Rain on the ground below the first target.
 */
void BattleMagicScript::create_rock_rain_attack()
{
    BattleActor* target_actor = (BattleActor*)targets[0];
    BattleGeneralAttack* attack = new (115, g_rock_rain_cpp_name) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->target = target_actor;
        attack->attacker = caster;
        static_cast<BattleEffectOwner&>(*attack).link_owner();
        attack->set_attack(0, 10);
        attack->emitter_count = 6;
        FieldVec4A position = target_actor->position;
        position.y = get_ground_height(&position);
        attack->position = position;
        s32 shape_data = battle_get_indexed_entry(&data, 0);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 1) - shape_data);
        bool has_failed = true;

        if (shape_data != 0 && (attack->load((void*)battle_get_indexed_entry(&data, 1), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF))
        {
            s32 slot = g_battle->app->effects->add(attack, 1, 2);

            if (slot >= 0)
            {
                attack->pool = 2;
                attack->slot = slot;
                has_failed = false;
                attack->hit_interval = 40.0f;
                attack->add_window(4, 90.0f, 320.0f);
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
        battle_show_debug_text(new (154, g_rock_rain_cpp_name) BattleDebugText, g_rock_rain_object_text);
    }

    this->sequencer = battle_start_sequencer(caster, (void*)battle_get_indexed_entry(&data, 3));

    if (this->sequencer == 0)
    {
        battle_show_debug_text(new (158, g_rock_rain_cpp_name) BattleDebugText, g_rock_rain_sequencer_text);
    }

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
            create_magic_start_rings(2.5f);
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
