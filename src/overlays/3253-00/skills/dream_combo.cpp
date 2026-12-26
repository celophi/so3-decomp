#include "overlays/3253-00/skills/dream_combo.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/dream_combo_object.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3454-00/battle_random.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleDreamComboEffect;
struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

extern float D_3E1E70[];

/**
 * @brief Update the ability with random strikes in a row.
 *
 * Each further strike needs the button and fury. The same strike never comes twice in a row.
 *
 * @param self Peppita.
 */
void update_dream_combo_skill(BattlePeppitaActor* self)
{
    float marker;
    u8 next_strike;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->action_counter2 = 0;
        self->action_counter3 = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (73, D_3E2918) BattleDebugText, D_3E2930);
        }

        battle_actor_turn_to_actor(self, self->target, (float)0.5f);
        BattleDreamComboEffect* effect = new (79, D_3E2918) BattleDreamComboEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)self->model;
            effect->holder = self;
            s32 impact_animation = battle_get_indexed_entry(record, 4);
            effect->impact_model_data = battle_get_indexed_entry(record, 3);
            effect->impact_animation_data = impact_animation;
            s32 shape_data = battle_get_indexed_entry(record, 1);
            s32 copy = battle_copy_aligned(shape_data, battle_get_indexed_entry(record, 2) - shape_data);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), copy, 1) & 0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        effect->hit_mode = 2;
                        self->ability_effect.pool = 4;
                        has_failed = 0;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (118, D_3E2918) BattleDebugText, D_3E2950);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (self->action_counter3 == 0 && check_chain_input(self, 0x1B, 0, -1) != 0)
        {
            self->action_counter3 = 1;
        }

        get_motion_marker(&self->part_set, &marker);

        if (self->action_counter2 < (u8)marker)
        {
            skip_motion_movement(&self->part_set);

            if (self->action_counter3 != 0 && pay_skill_step_fury(self, 0x1B, 0, 1) != 0)
            {
                next_strike = (u8)(battle_random_scaled(4.99f)) + 1;

                if (next_strike == self->action_counter2)
                {
                    next_strike++;

                    if (next_strike > 5)
                    {
                        next_strike = 1;
                    }
                }

                self->action_counter2 = next_strike;
                self->action_counter3 = 0;
            }
            else
            {
                next_strike = 6;
                self->action_step++;
            }

            battle_set_part_frame(&self->part_set, D_3E1E70[next_strike]);
            BattleDreamComboEffect* effect2 = (BattleDreamComboEffect*)self->ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->ability_effect.pool, self->ability_effect.slot,
                                                     self->ability_effect.serial);

                if (alive)
                {
                    start_dream_combo_step(effect2, next_strike, D_3E1E70[next_strike]);
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            battle_actor_turn_to_actor(self, self->target, (float)0.2f);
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

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 * @param self Peppita.
 */
void func_002C6FC0(BattlePeppitaActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (67, D_3E2970) BattleDebugText, D_3E2990);
        }

        BattleGeneralAttack* attack = new (71, D_3E2970) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            FieldVec4A position = self->position;
            attack->position = position;
            FieldVec4A rotation = self->rotation;
            attack->rotation = rotation;
            BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(record, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    Battle243E90Object3* effects = get_effect_manager();
                    slot = battle_add_effect(effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry(record, 3), battle_get_indexed_entry(record, 4));
                        attack->unk290 = 2;
                        has_failed = 0;
                        attack->unk294 = slot;
                        attack->hit_interval = 10.0f;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 46.0f, 105.0f);
                        s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 101.0f, 150.0f);
                        set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 50.0f, 30.0f);
                        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x145);
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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

        self->ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (128, D_3E2970) BattleDebugText, D_3E29B0);
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 105.0f))
        {
            BattleGeneralAttack* effect = (BattleGeneralAttack*)self->ability_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->hit_interval = 5.0f;
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 150.0f))
        {
            self->ability_effect.object = 0;
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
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
