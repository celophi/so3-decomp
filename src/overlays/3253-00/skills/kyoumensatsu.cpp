#include "overlays/3253-00/skills/kyoumensatsu.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

struct Battle3C8150Object2;

extern u8 D_3E1E40[];

float func_004E7600(void* object0, void* object1);

/**
 * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
 * @param self Nel.
 */
void update_kyoumensatsu_skill(BattleNelActor* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A facing;

    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (81, D_3E31C0) BattleDebugText, D_3E31E0);
        }

        BattleGeneralAttack* attack = new (84, D_3E31C0) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            attack->emitter_count = 11;
            attack->model->linked = (LibEntryManager*)self->model;
            start_position = self->position;
            attack->position = start_position;
            start_rotation = self->rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, attack, 1, 4);

                    if (slot >= 0)
                    {
                        attack->unk290 = 4;
                        has_failed = 0;
                        attack->unk294 = slot;
                        attack->hit_interval = 15.0f;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 33.0f, 41.0f);
                        add_attack_window((Battle3C8390Object2*)attack, 4, 50.0f, 58.0f);
                        s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 4, 75.0f, 83.0f);
                        s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 94.0f, 106.0f);
                        s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, 8, 140.0f, 155.0f);
                        s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, 8, 160.0f, 162.0f);
                        s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, 8, 209.0f, 215.0f);
                        set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 22.0f, 28.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 28.0f, 52.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0xFF);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0x153);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 6.0f, 20.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0xFF);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0x154);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 20.0f, 54.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0xFF);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0x154);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 20.0f, 60.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0xFF);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0x153);
                        self->ability_effect.pool = 4;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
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

        if (attack == 0)
        {
            battle_show_debug_text(new (159, D_3E31C0) BattleDebugText, D_3E3200);
        }

        self->ability_effect.object = attack;
        break;
    case 5:
    case 3:
    case 1:
        Battle2B2050Object2* turn_entry = (Battle2B2050Object2*)((s32)D_3E1E40 + (step >> 1) * 0x10);

        if (!(battle_get_part_frame(&self->part_set) < turn_entry->unk00))
        {
            battle_actor_turn_to_actor(self, self->target, turn_entry->unk04);
            self->action_step++;
        }

        break;
    case 6:
    case 4:
    case 2:
        s32 strike = (step - 1) >> 1;
        Battle2B2050Object2* move_entry = &((Battle2B2050Object2*)D_3E1E40)[strike];

        if (!(battle_get_part_frame(&self->part_set) < move_entry->unk08))
        {
            BattleEffect* current_attack = self->ability_effect.object;

            if (current_attack != 0)
            {
                func_004E7600(&self->rotation, &facing);
                vu0_move_against_xyz(&current_attack->position, &self->position, &facing, move_entry->unk0c);
                const FieldVec4A* direction = &self->rotation;
                current_attack->rotation = *direction;

                if (strike == 1)
                {
                    current_attack->hit_interval = 5.0f;
                }
                else if (strike == 2)
                {
                    current_attack->hit_interval = 15.0f;
                }
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
