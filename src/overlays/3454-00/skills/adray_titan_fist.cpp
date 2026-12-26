#include "overlays/3454-00/skills/adray_titan_fist.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2F3850Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleAdrayActor* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0x7];
};

struct Battle2F3850Object2
{
    u8 unk00;
    u8 unk01[0x3];
    s32 unk04;
    s32 unk08;
    u8 unk0c;
    u8 unk0d;
};

struct Battle2F3850Object7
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
    BattleAdrayActor* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2F3850Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Run Adray's Titan Fist: an attack placed near the target that shakes the camera. Its model and its added effects depend on the skill level.
 * @param self Actor to work on.
 */
void update_adray_titan_fist(BattleAdrayActor* self)
{
    Battle2F3850Object5 start_settings;
    FieldVec4A direction;
    FieldVec4A position;
    Battle2F3850Object6 rotation;
    FieldVec4A angles;
    Battle2F3850Object7 attack_settings;
    FieldVec4A shake;
    float distance;
    s32 animation_entry;

    switch (self->action_step)
    {
    case 0:
        ((BattleAdrayActor*)self)->reset_adray_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0xB)));
        start_settings.unk00 = (s32)skill_data;
        start_settings.unk08 = 1;
        start_settings.unk0c = (s32)&self->position;
        start_settings.unk14 = (s32)&self->rotation;
        start_settings.unk1c = 0;
        start_settings.unk18 = 0;
        start_settings.unk10 = 0;
        start_settings.unk30 = 0;
        start_settings.unk04 = 0;
        start_settings.unk18 = (s32)self->model;
        start_settings.unk20 = self;
        start_settings.unk24 = self->target;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&start_settings);

        if (start_effect != 0)
        {
            self->skill_effect.pool = start_settings.unk2a;
            self->skill_effect.slot = start_settings.unk28;
            self->skill_effect.serial = start_settings.unk2c;
        }

        self->skill_effect.object = (BattleGeneralAttack*)start_effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 108.0f))
        {
            s32 skill_level = self->get_ability_level(0x6C);

            if (skill_level < 0)
            {
                skill_level = -skill_level;
            }

            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            direction.x = 0.5f - battle_random_fraction();
            direction.z = 0.5f * battle_random_fraction();
            func_004CF5E0(&direction);
            vu0_load_bounds_vf1_vf2(&self->target->position, &direction);
            Battle2F3850Object2* action_data = (Battle2F3850Object2*)self->action_data[19];

            switch (skill_level)
            {
            case 2:
            case 1:
            case 0:
                distance = 560.0f;
                animation_entry = 4;
                break;
            case 4:
            case 3:
                animation_entry = 5;
                distance = 640.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 50;
                break;
            case 6:
            case 5:
                animation_entry = 6;
                distance = 710.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 0x80;
                break;
            case 8:
            case 7:
                animation_entry = 7;
                distance = 770.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 0x80;
                action_data->unk08 = 0x10;
                action_data->unk0d = 100;
                break;
            default:
                animation_entry = 8;
                distance = 840.0f;
                action_data->unk04 = 0x80000000;
                action_data->unk0c = 160;
                s32 roll = battle_random() & 0xFF;

                if (roll <= 7)
                {
                    action_data->unk08 = 4;
                    action_data->unk0d = 0x40;
                }
                else if (roll <= 0xBF)
                {
                    action_data->unk08 = 0x10;
                    action_data->unk0d = 160;
                }
                else
                {
                    action_data->unk08 = 2;
                    action_data->unk0d = 80;
                }

                break;
            }

            distance += self->target->radius;
            vu0_set_vf3(distance);
            vu0_end_move_along_xyz(&position);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&direction, &angles, 0.0f);
            func_004CE4C0(&rotation, &direction);
            attack_settings.unk20 = 0;
            attack_settings.unk1c = 0;
            attack_settings.unk14 = 0;
            attack_settings.unk18 = 0;
            s32 fist_data = (s32)&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
            attack_settings.unk08 = animation_entry;
            void* fist_resource = (void*)fist_data;
            attack_settings.unk24 = self;
            attack_settings.unk00 = (s32)fist_resource;
            attack_settings.unk0c = 3;
            attack_settings.unk04 = 2;
            attack_settings.unk10 = (s32)&position;
            attack_settings.unk18 = (s32)&rotation;
            attack_settings.unk28 = self->target;
            attack_settings.unk2c = 2;
            attack_settings.unk30 = self->ability;
            attack_settings.unk34 = 20.0f;
            BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&attack_settings);

            if (attack != 0)
            {
                attack->power_rate = from_sixteenths(self->get_chain_bonus());
                add_attack_window((Battle3C8390Object2*)attack, 4, 25.0f, 42.0f);
                ((BattleGeneralAttack*)attack)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)fist_resource, (s32)0xC), 0);
                self->titan_fist_effect.pool = attack_settings.unk3a;
                self->titan_fist_effect.slot = attack_settings.unk38;
                self->titan_fist_effect.serial = attack_settings.unk3c;
            }

            self->titan_fist_effect.object = attack;
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 144.0f))
        {
            BattleEffect* running_attack = self->titan_fist_effect.object;

            if (running_attack != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->titan_fist_effect.pool, (s32)self->titan_fist_effect.slot, self->titan_fist_effect.serial);

                if (is_loaded)
                {
                    void* wave_node = (void*)func_00473390(running_attack->model, D_3E1078);

                    if (wave_node != 0)
                    {
                        shake.x = 30.0f;
                        shake.y = 30.0f;
                        shake.z = 30.0f;
                        shake.w = 1.0f;
                        start_battle_camera_shake_at(g_battle->app->camera, &shake, (LibTransform*)wave_node, 20.0f, 1.0f);
                    }
                }
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
