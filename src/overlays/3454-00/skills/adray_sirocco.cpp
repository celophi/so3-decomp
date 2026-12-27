#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern u8 D_161B30[];
extern float D_3DD648[];
extern float D_3DD658[];
extern char g_lazer_text[5][0x11];
extern float D_3E0120[];
extern const char g_dummy_link_text[];
extern const char g_sfxmajic_wave_a_text[];
extern const char g_cylinder01_text[];
extern const char g_cylinder02_text[];
extern const char g_dummy_tama_text[];
extern const char g_efob_wave00_text[];
extern const char g_efob_wave01_text[];
extern const char g_sfxshockwave00_text[];

/**
 * @brief Run Adray's Sirocco: one attack with a long hit window and a last hit that pushes the target up.
 */
void BattleAdrayActor::update_adray_sirocco()
{
    switch (action_step)
    {
    case 0:
    {
        reset_adray_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat(0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &this->position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.emitter_count = 8;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 193.0f, 267.0f);
            s32 last_window = attack->add_window(4, 268.0f, 285.0f);
            attack->set_all_windows_resistance(0x20);
            attack->set_window_down_chance(last_window, 0xFF);
            attack->set_window_knockback(last_window, 30.0f, 40.0f);
            attack->set_window_sound(last_window, 0x17A);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 191.0f))
        {
            BattleGeneralAttack* moved_attack = skill_effect.object;

            if (moved_attack != 0)
            {
                FieldVec4A position;
                position = this->position;
                FieldVec4A direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                position.x -= 571.048f * direction.x;
                position.z -= 571.048f * direction.z;
                position.y = get_ground_height(&position);
                moved_attack->position = position;
            }

            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 268.0f))
        {
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                running_attack->hit_interval = 10.0f;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
