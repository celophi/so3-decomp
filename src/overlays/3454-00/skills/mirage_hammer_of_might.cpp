#include "overlays/3454-00/skills/mirage_hammer_of_might.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 */
void BattleMirageActor::stop_mirage_hammer_of_might()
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

/**
 * @brief Run Mirage's Hammer of Might: an effect that follows her, then an attack on the ground in front of her.
 * @param self Actor to work on.
 */
void update_mirage_hammer_of_might(BattleMirageActor* self)
{
    bool has_position;
    BattleEffect* running_effect;
    BattleIndexedData* skill_data;
    float ground_height;

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->release_sequencer(3);

        skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry(skill_data, (s32)7)));
        BattleEffectSettings effect_settings;
        effect_settings.data = skill_data;
        effect_settings.animation_entry = 1;
        effect_settings.position = (FieldVec4A*)&self->position.x;
        effect_settings.model_entry = 0;
        effect_settings.parent = self->model;
        effect_settings.attacker = self;
        effect_settings.target = self;
        BattleEffect* effect = (BattleEffect*)create_effect_from_settings(&effect_settings);

        if (effect != 0)
        {
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            self->skill_effect.pool = effect_settings.pool;
            self->skill_effect.slot = effect_settings.slot;
            self->skill_effect.serial = effect_settings.serial;
        }

        self->skill_effect.object = (BattleGeneralAttack*)effect;
        break;
    }
    case 1:
    {
        if (g_battle->status->phase >= 6)
        {
            self->action_step = step + 1;
            return;
        }

        if (self->motion_player.get_frame() < 61.0f)
        {
            return;
        }

        self->action_step++;
        running_effect = (BattleEffect*)self->skill_effect.object;
        has_position = 0;

        FieldVec4A position;

        if (running_effect != 0)
        {
            bool is_loaded = g_battle->app->effects->is_loaded((s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

            if (is_loaded && get_effect_emitter((unsigned char*)&running_effect->pool, 2) != 0)
            {
                LibTransform* node = (LibTransform*)get_effect_emitter((unsigned char*)&running_effect->pool, 2);

                if (node->matrix_ready == 0)
                {
                    node->update_transform_matrix();
                }

                has_position = 1;
                position.x = node->transform.m[0][3];
                position.y = node->transform.m[1][3];
                position.z = node->transform.m[2][3];
                position.w = 1.0f;
            }
        }

        if (!has_position)
        {
            FieldVec4A direction;
            ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&direction);
            position = *(FieldVec4A*)&self->position.x;
            position.x += 530.0f * direction.x;
            position.z += 530.0f * direction.z;
        }

        self->skill_effect.object = 0;
        (g_battle->app->stage_holder->stage)->sample_ground_height(&position, (Battle265660Object3*)&ground_height);
        position.y = ground_height;
        BattleAttackSettings attack_settings;
        BattleIndexedData* attack_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        attack_settings.model_entry = 2;
        attack_settings.data = attack_data;
        attack_settings.animation_entry = 4;
        attack_settings.shape_entry = 3;
        attack_settings.position = &position;
        attack_settings.rotation = &self->rotation;
        attack_settings.attacker = self;
        attack_settings.target = self->target;
        attack_settings.attack_kind = 2;
        attack_settings.attack_index = self->ability;
        attack_settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&attack_settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->add_window(4, 0.0f, 30.0f);
            return;
        }

        break;
    }
    default:
        if (self->motion_player.is_finished())
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->release_sequencer(3);
        }

        break;
    }
}
