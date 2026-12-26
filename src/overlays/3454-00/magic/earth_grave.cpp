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
 * @brief Start the attack of Earth Grave in front of the caster. It hits in three windows.
 */
void BattleMagicScript::create_earth_grave_attack()
{
    BattleAttackSettings settings;
    settings.data = &data;
    settings.model_entry = 1;
    settings.animation_entry = 2;
    settings.shape_entry = 0;
    BattleActor* caster = this->caster;
    void* rotation = ((u8*)&caster->rotation);
    settings.rotation = (FieldVec4A*)rotation;
    FieldVec4A direction;
    ((FieldVec4B*)rotation)->lib_quaternion_inverse_z_direction(&direction);
    settings.direction = &direction;
    FieldVec4A position;
    position = caster->position;
    position.y = 0.0f;
    vu0_move_along_xyzw(&position, &position, &direction, caster->radius);
    settings.position = &position;
    settings.attacker = caster;
    settings.target = targets[0];
    settings.attack_index = 6;
    settings.hit_interval = 20.0f;
    settings.attack_kind = 0;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        if (state.is_chained != 0)
        {
            attack->power_rate = from_sixteenths(this->caster->get_chain_bonus());
        }

        attack->add_window(4, 32.0f, 80.0f);
        attack->add_window(8, 50.0f, 80.0f);
        attack->add_window(0x10, 65.0f, 80.0f);
    }

    sequencer = (BattleSequencer*)(int)battle_start_sequencer(this->caster, (void*)battle_get_indexed_entry(&data, (s32)3));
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
            create_magic_start_rings(0, 1.5f);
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
