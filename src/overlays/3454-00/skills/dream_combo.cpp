
class LibScene;

#include "overlays/3454-00/skills/dream_combo.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleDreamComboEffect;
struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle3C7E70Object3;

extern float D_3E04C0[];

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
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->action_counter2 = 0;
        self->action_counter3 = 0;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* record = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7)));
        ((BattleActor*)self)->turn_to_actor(self->target, (float)0.5f);
        BattleDreamComboEffect* new_effect = (BattleDreamComboEffect*)new (0) BattleDreamComboEffect;
        BattleDreamComboEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->target = (void*)((s32)self->target);
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            s32 index = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = index;
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)self->model;
            effect->holder = (s32)self;
            effect->position = self->position;
            effect->rotation = self->rotation;
            s32 impact_animation = battle_get_indexed_entry((BattleIndexedData*)record, (s32)4);
            effect->impact_model_data = battle_get_indexed_entry((BattleIndexedData*)record, (s32)3);
            effect->impact_animation_data = impact_animation;
            s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)record, (s32)1);
            s32 copy = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)record, (s32)2) - shape_data);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0)),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)func_00473390(effect->model, D_3E06E0);
                        effect->pool = 4;
                        effect->slot = slot;
                        effect->hit_mode = 2;
                        self->ability_effect.pool = 4;
                        has_failed = 0;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->ability_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (self->action_counter3 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x1B, (s32)0, -1) != 0)
        {
            self->action_counter3 = 1;
        }

        get_motion_marker((BattlePartSet*)&self->part_set, &marker);

        if (self->action_counter2 < (u8)marker)
        {
            skip_motion_movement((BattlePartSet*)&self->part_set);
            u8 is_controlled = ((BattleActor*)self)->func_003AC860();
            bool goes_on = 0;

            if (is_controlled != 0)
            {
                if (self->action_counter3 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury((s32)0x1B, (s32)0, (s32)1) != 0)
                {
                    goes_on = 1;
                }
            }
            else if ((self->action_counter3 != 0 || func_0010C8E0() <= 0.35f) && ((BattlePlayerActor*)self)->pay_skill_step_fury((s32)0x1B, (s32)0, (s32)1) != 0)
            {
                goes_on = 1;
            }

            if (goes_on)
            {
                next_strike = (u8)(4.99f * func_0010C8E0()) + 1;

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

            battle_set_part_frame((BattlePartSet*)&self->part_set, D_3E04C0[next_strike]);
            BattleDreamComboEffect* effect2 = (BattleDreamComboEffect*)self->ability_effect.object;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->ability_effect.pool, (s32)self->ability_effect.slot, self->ability_effect.serial);

                if (alive)
                {
                    start_dream_combo_step((BattleDreamComboEffect*)effect2, next_strike, D_3E04C0[next_strike]);
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.2f);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer2 = (void*)(s32)self->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2BEFF0Object3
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
    BattlePeppitaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 */
void BattlePeppitaActor::func_002BEFF0()
{
    Battle2BEFF0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* record = &ability_data[find_ability_slot(ability)];
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 7));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)record;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 2;
        settings.unk30 = ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry((BattleIndexedData*)record, 3),
                                battle_get_indexed_entry((BattleIndexedData*)record, 4));
            add_attack_window((Battle3C8390Object2*)attack, 4, 46.0f, 105.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 101.0f, 150.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 50.0f, 30.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x177);
            ability_effect.pool = settings.unk3a;
            ability_effect.slot = settings.unk38;
            ability_effect.serial = settings.unk3c;
        }

        ability_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 105.0f))
        {
            BattleGeneralAttack* effect = (BattleGeneralAttack*)ability_effect.object;

            if (effect != 0)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->hit_interval = 5.0f;
                }
                else
                {
                    ability_effect.object = 0;
                }
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 150.0f))
        {
            ability_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}
