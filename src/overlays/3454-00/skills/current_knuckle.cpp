#include "overlays/3454-00/skills/current_knuckle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Stop Current Knuckle early. The attack only fades if its last punch has not come yet.
 */
void BattleCliffActor::stop_cliff_current_knuckle()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    BattleEffect* effect = skill_effect.object;

    if (effect != 0)
    {
        if (battle_get_part_frame(&part_set) < 77.0f)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
            return;
        }

        skill_effect.object = 0;
    }
}

struct Battle2DCCA0Object4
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
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_cliff_current_knuckle(BattleCliffActor* self)
{
    Battle2DCCA0Object4 settings;
    FieldVec4A first_position;
    FieldVec4A first_direction;
    FieldVec4A second_position;
    FieldVec4A second_direction;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->skill_effect.object = 0;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)]),
                                                  (s32)5)));
        break;
    case 1:
        self->action_step = step + 1;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        s32 skill_data = (s32)&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        settings.unk04 = 0;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk00 = skill_data;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        s32 owner_model = (s32)self->model;
        settings.unk1c = owner_model;
        settings.unk20 = 7;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E0CE0);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 19.0f, 30.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 44.0f, 52.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 77.0f, 85.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, 0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 60.0f, 25.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0xFF);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 33.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.050000004f);
            self->action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 36.0f))
        {
            self->action_step++;
            BattleEffect* running_attack = self->skill_effect.object;

            if (running_attack != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_loaded)
                {
                    func_004CCBE0(&self->rotation, &first_direction);
                    vu0_move_against_xyz(&first_position, &self->position, &first_direction, 360.277f);
                    const FieldVec4A* direction = &self->rotation;
                    running_attack->position = first_position;
                    running_attack->rotation = *direction;
                    return;
                }

                self->skill_effect.object = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 68.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.083333336f);
            self->action_step++;
            return;
        }

        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 73.0f))
        {
            self->action_step++;
            BattleEffect* turned_attack = self->skill_effect.object;

            if (turned_attack != 0)
            {
                bool is_still_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_still_loaded)
                {
                    func_004CCBE0(&self->rotation, &second_direction);
                    vu0_move_against_xyz(&second_position, &self->position, &second_direction, 442.233f);
                    const FieldVec4A* direction2 = &self->rotation;
                    turned_attack->position = second_position;
                    turned_attack->rotation = *direction2;
                    return;
                }

                self->skill_effect.object = 0;
                return;
            }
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
