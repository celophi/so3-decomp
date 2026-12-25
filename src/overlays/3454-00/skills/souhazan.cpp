#include "overlays/3454-00/skills/souhazan.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Albel's Souhazan: two slashes, turning to the target before the second.
 * @param actor Actor to work on.
 */
void update_albel_souhazan(void* actor)
{
    Battle2E29B0Object3 settings;
    FieldVec4A position;
    FieldVec4A direction;
    BattleAlbelActor* self = (BattleAlbelActor*)actor;

    if (g_battle->status->phase >= 6)
    {
        self->skill_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->unkcda = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        s32 aura_wall = self->aura_wall;

        if (aura_wall != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->aura_wall_pool, (s32)self->aura_wall_slot,
                                                     self->aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), (float)300.0f);
            }

            self->aura_wall = 0;
            self->aura_wall_pool = -1;
            self->aura_wall_slot = -1;
            self->aura_wall_serial = -1;
        }

        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, (s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* running_sequencer = self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[find_ability_slot(self, (s32)self->ability)];
        self->sequencer = (BattleSequencer*)(int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk00 = (s32)skill_data;
        settings.unk0c = 1;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 14.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 29.0f, 42.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 49.0f, 57.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (u32)0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)60.0f, (float)10.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x16E);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 49.0f))
        {
            battle_actor_turn_to_actor(self, self->target, (float)0.050000004f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 52.0f))
        {
            self->action_step++;
            BattleGeneralAttack* running_attack = self->skill_effect.object;

            if (running_attack != 0)
            {
                bool is_attack_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->skill_effect.pool,
                                                                (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_attack_loaded)
                {
                    func_004CCBE0(&self->rotation, &direction);
                    vu0_move_against_xyz(&position, (u8*)&self->position, &direction, 267.563f);
                    running_attack->position = position;
                    FieldVec4A* source = &self->rotation;
                    *(FieldVec4A*)((u8*)running_attack + 0x90) = *source;
                }

                self->skill_effect.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
