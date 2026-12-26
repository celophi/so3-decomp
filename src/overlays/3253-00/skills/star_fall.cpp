#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Stop what is left of Star Fall: release its two moving sounds and fade the effect out.
 * @param self Roger.
 */
void stop_roger_skill_effects(BattleRogerActor* self)
{
    void* first_sequencer = (void*)self->first_sound_sequencer;

    if (first_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, first_sequencer, 3);
        self->first_sound_sequencer = 0;
    }

    void* second_sequencer = (void*)self->second_sound_sequencer;

    if (second_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, second_sequencer, 3);
        self->second_sound_sequencer = 0;
    }

    self->star_fall_effect.release(0.035714287f);
}

/**
 * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
 * @param self Roger.
 */
void update_star_fall_skill(BattleRogerActor* self)
{
    FieldVec4A target_position;

    if (g_battle->status->phase >= 6)
    {
        void* first_sequencer = (void*)self->first_sound_sequencer;

        if (first_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, first_sequencer, 3);
            self->first_sound_sequencer = 0;
        }

        void* second_sequencer = (void*)self->second_sound_sequencer;

        if (second_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, second_sequencer, 3);
            self->second_sound_sequencer = 0;
        }
    }

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* current_sequencer = self->sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E30D8) BattleDebugText, D_3E30F0);
        }

        BattleGeneralAttack* attack = new (68, D_3E30D8) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->attacker = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->emitter_count = 8;
            target_position = self->target->position;
            attack->position = target_position;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        has_failed = 0;
                        attack->slot = slot;
                        attack->hit_interval = 10.0f;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 86.0f, 200.0f);
                        add_attack_window((Battle3C8390Object2*)attack, 0x10, 114.0f, 238.0f);
                        s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 213.0f, 220.0f);
                        s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 221.0f, 256.0f);
                        add_attack_window((Battle3C8390Object2*)attack, 8, 225.0f, 250.0f);
                        s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 265.0f, 270.0f);
                        s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 271.0f, 307.0f);
                        s32 eighth_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 326.0f, 330.0f);
                        s32 ninth_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 336.0f, 420.0f);
                        s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 430.0f, 435.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 10.0f, 30.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 10.0f, 30.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, 10.0f, 40.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 10.0f, 60.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, ninth_window, 0xFF);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0xFF);
                        self->star_fall_effect.pool = 2;
                        self->star_fall_effect.slot = slot;
                        self->star_fall_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                        self->first_sound_sequencer = (s32)start_transform_sequencer((LibTransform*)(void*)func_004A1120(attack->model, D_3E3108),
                                                                                     (void*)battle_get_indexed_entry(ability_data, 6), 0);

                        if (self->first_sound_sequencer == 0)
                        {
                            battle_show_debug_text(new (125, D_3E30D8) BattleDebugText, D_3E3110);
                        }

                        self->second_sound_sequencer = (s32)start_transform_sequencer((LibTransform*)(void*)func_004A1120(attack->model, D_3E3128),
                                                                                      (void*)battle_get_indexed_entry(ability_data, 7), 0);

                        if (self->second_sound_sequencer == 0)
                        {
                            battle_show_debug_text(new (128, D_3E30D8) BattleDebugText, D_3E3130);
                        }
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        self->star_fall_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (138, D_3E30D8) BattleDebugText, D_3E3150);
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 0);
                self->sequencer = 0;
            }

            void* finished_first_sequencer = (void*)self->first_sound_sequencer;

            if (finished_first_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_first_sequencer, 0);
                self->first_sound_sequencer = 0;
            }

            void* finished_second_sequencer = (void*)self->second_sound_sequencer;

            if (finished_second_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_second_sequencer, 0);
                self->second_sound_sequencer = 0;
            }
        }

        break;
    }
}
