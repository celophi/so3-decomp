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
#include "overlays/lib/vector.h"

/**
 * @brief Start the attack of Earth Grave in front of the caster. It hits in three windows.
 */
void BattleMagicScript::create_earth_grave_attack()
{
    BattleGeneralAttack* attack = new (113, g_earth_grave_cpp_name) BattleGeneralAttack;

    if (attack != 0)
    {
        BattleActor* caster = this->caster;
        FieldVec4A direction;
        attack->rotation = caster->rotation;
        ((FieldVec4B*)&caster->rotation)->lib_quaternion_inverse_z_direction(&direction);
        attack->direction = direction;
        attack->takes_rotation_direction = 0;
        FieldVec4A position = caster->position;
        position.y = 0.0f;
        vu0_begin_move_along_xyz(&position, &direction, caster->radius);
        attack->set_actors(targets[0], caster);
        attack->set_attack(0, 6);
        attack->unk458[0] = 0;
        // TODO: My guess is that the original kept the sum in a vector register type; the store comes this late.
        vu0_end_move_along_xyzw(&attack->position);
        s32 shape_data = battle_get_indexed_entry(&data, 0);
        shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 1) - shape_data);
        bool was_added = false;

        if (attack->load((void*)battle_get_indexed_entry(&data, 1), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(attack, 1, 2);

            if (slot >= 0)
            {
                attack->pool = 2;
                attack->slot = slot;
                attack->hit_interval = 20.0f;
                attack->add_window(4, 32.0f, 80.0f);
                attack->add_window(8, 50.0f, 80.0f);
                attack->add_window(0x10, 65.0f, 80.0f);
                was_added = true;
            }
        }

        if (!was_added)
        {
            attack->destroy();
            attack = 0;
            FlushCache(0);
        }
    }

    if (attack == 0)
    {
        battle_show_debug_text(new (176, g_earth_grave_cpp_name) BattleDebugText, g_ethereal_blast_effect_text_2);
    }

    sequencer = battle_start_sequencer(this->caster, (void*)battle_get_indexed_entry(&data, 3));

    if (sequencer == 0)
    {
        battle_show_debug_text(new (180, g_earth_grave_cpp_name) BattleDebugText, g_earth_grave_sequencer_text);
    }
}

/**
 * @brief Run the spell Earth Grave. The caster is free after 90 ticks, or earlier when the battle is over, and the spell ends after 420.
 */
void BattleMagicScript::update_earth_grave_spell()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.5f);
            create_earth_grave_attack();
            step = 1;
            break;
        case 1:
            if (!(timer < 90.0f) || status->phase >= 6)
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
