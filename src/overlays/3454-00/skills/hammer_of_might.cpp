#include "overlays/3454-00/skills/hammer_of_might.h"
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
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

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

struct Battle2E0040Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleCliffActor* unk20;
    BattleCliffActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

struct Battle2E0040Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleCliffActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Run Cliff's Hammer of Might: an effect that follows him, then an attack on the ground in front of him.
 * @param self Actor to work on.
 */
void update_cliff_hammer_of_might(BattleCliffActor* self)
{
    float ground_height;
    Battle2E0040Object6 effect_settings;
    FieldVec4A position;
    FieldVec4A direction;
    Battle2E0040Object7 attack_settings;
    Battle2E0040Object2* running_object;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        running_object = (Battle2E0040Object2*)self->sequencer;

        if (running_object != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_object, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((Battle2E0040Object2*)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7)));
        effect_settings.unk1c = 0;
        effect_settings.unk18 = 0;
        effect_settings.unk10 = 0;
        effect_settings.unk14 = 0;
        effect_settings.unk00 = (s32)skill_data;
        effect_settings.unk08 = 1;
        effect_settings.unk0c = (s32)&self->position.x;
        effect_settings.unk30 = 0;
        effect_settings.unk04 = 0;
        effect_settings.unk14 = (s32)&self->rotation;
        effect_settings.unk18 = (s32)self->model;
        effect_settings.unk20 = self;
        effect_settings.unk24 = self;
        Battle2E0040Object2* effect = (Battle2E0040Object2*)create_effect_from_settings((Battle3AC3F0Object5*)&effect_settings);

        if (effect != 0)
        {
            effect->unk3a5 = 1;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->skill_effect.pool = effect_settings.unk2a;
            self->skill_effect.slot = effect_settings.unk28;
            self->skill_effect.serial = effect_settings.unk2c;
        }

        self->skill_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->action_step = step + 1;
            return;
        }

        if (battle_get_part_frame((BattlePartSet*)&self->part_set) < 69.0f)
        {
            return;
        }

        self->action_step++;
        running_object = (Battle2E0040Object2*)self->skill_effect.object;
        bool has_position = 0;

        if (running_object != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

            if (is_loaded && get_effect_emitter(running_object->unk290, 2) != 0)
            {
                LibTransform* node = (LibTransform*)get_effect_emitter(running_object->unk290, 2);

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
            func_004CCBE0(&self->rotation, &direction);
            position = *(FieldVec4A*)&self->position.x;
            position.x += 530.0f * direction.x;
            position.z += 530.0f * direction.z;
        }

        self->skill_effect.object = 0;
        (g_battle->app->stage_holder->stage)->sample_ground_height(&position, (Battle265660Object3*)&ground_height);
        attack_settings.unk20 = 0;
        attack_settings.unk1c = 0;
        attack_settings.unk14 = 0;
        position.y = ground_height;
        attack_settings.unk18 = 0;
        s32 attack_data = (s32)&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        attack_settings.unk04 = 2;
        attack_settings.unk00 = attack_data;
        attack_settings.unk08 = 3;
        attack_settings.unk0c = 4;
        attack_settings.unk10 = (s32)&position;
        attack_settings.unk18 = (s32)&self->rotation;
        attack_settings.unk24 = self;
        attack_settings.unk28 = (s32)self->target;
        attack_settings.unk2c = 2;
        attack_settings.unk30 = self->ability;
        attack_settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&attack_settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 0.0f, 30.0f);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            Battle2E0040Object2* finished_sequencer = (Battle2E0040Object2*)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
