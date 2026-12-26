#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 */
void BattleCliffActor::stop_cliff_hammer_of_might()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

struct Battle2E0040Object2
{
    u8 unk00[0x290];
    u8 unk290[277];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

/**
 * @brief Run Cliff's Hammer of Might: an effect that follows him, then an attack on the ground in front of him.
 */
void BattleCliffActor::update_cliff_hammer_of_might()
{
    float ground_height;

    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 7));
        BattleEffectSettings effect_settings;
        effect_settings.data = skill_data;
        effect_settings.animation_entry = 1;
        effect_settings.position = &this->position;
        effect_settings.model_entry = 0;
        effect_settings.rotation = &this->rotation;
        effect_settings.parent = model;
        effect_settings.attacker = this;
        effect_settings.target = this;
        BattleEffect* effect = create_effect_from_settings(&effect_settings);

        if (effect != 0)
        {
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            skill_effect.pool = effect_settings.pool;
            skill_effect.slot = effect_settings.slot;
            skill_effect.serial = effect_settings.serial;
        }

        skill_effect.object = effect;
        break;
    }
    case 1:
    {
        if (g_battle->status->phase >= 6)
        {
            action_step++;
            return;
        }

        if (battle_get_part_frame(&part_set) < 69.0f)
        {
            return;
        }

        action_step++;
        FieldVec4A hit_position;
        bool has_position = 0;
        BattleEffect* emitters = skill_effect.object;

        if (emitters != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded && get_effect_emitter((u8*)&emitters->pool, 2) != 0)
            {
                LibTransform* node = (LibTransform*)get_effect_emitter((u8*)&emitters->pool, 2);

                if (node->matrix_ready == 0)
                {
                    node->update_transform_matrix();
                }

                has_position = 1;
                hit_position.x = node->transform.m[0][3];
                hit_position.y = node->transform.m[1][3];
                hit_position.z = node->transform.m[2][3];
                hit_position.w = 1.0f;
            }
        }

        if (!has_position)
        {
            FieldVec4A direction;
            ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&direction);
            hit_position = this->position;
            hit_position.x += 530.0f * direction.x;
            hit_position.z += 530.0f * direction.z;
        }

        skill_effect.object = 0;
        (g_battle->app->stage_holder->stage)->sample_ground_height(&hit_position, (Battle265660Object3*)&ground_height);
        hit_position.y = ground_height;
        BattleAttackSettings attack_settings;
        BattleIndexedData* attack_data = &ability_data[find_ability_slot(ability)];
        attack_settings.model_entry = 2;
        attack_settings.data = attack_data;
        attack_settings.animation_entry = 3;
        attack_settings.shape_entry = 4;
        attack_settings.position = &hit_position;
        attack_settings.rotation = &this->rotation;
        attack_settings.attacker = this;
        attack_settings.target = target;
        attack_settings.attack_kind = 2;
        attack_settings.attack_index = ability;
        attack_settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&attack_settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 0.0f, 30.0f);
            return;
        }

        break;
    }
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
