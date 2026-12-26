#include "overlays/3454-00/skills/kyoumensatsu.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

extern u8 D_3E0490[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2CB4B0Object6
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
    BattleNelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
 * @param self Nel.
 */
void update_kyoumensatsu_skill(BattleNelActor* self)
{
    Battle2CB4B0Object6 settings;
    FieldVec4A facing;

    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        ((BattleNelActor*)self)->stop_nel_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* ability_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5)));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk04 = 0;
        settings.unk0c = 1;
        settings.unk08 = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        s32 model = (s32)self->model;
        settings.unk1c = model;
        settings.unk20 = 0xB;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)33.0f, (float)41.0f);
            add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)50.0f, (float)58.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)75.0f, (float)83.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)94.0f, (float)106.0f);
            s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)140.0f, (float)155.0f);
            s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)160.0f, (float)162.0f);
            s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)209.0f, (float)215.0f);
            set_all_attack_windows_resistance((BattleGeneralAttack*)attack, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 22.0f, 28.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 28.0f, 52.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0x18D);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 6.0f, 20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0x18E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 20.0f, 54.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0x18E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 20.0f, 60.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0x18D);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    case 5:
    case 3:
    case 1:
        Battle2B2050Object2* turn_entry = (Battle2B2050Object2*)((s32)D_3E0490 + (step >> 1) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < turn_entry->unk00))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, turn_entry->unk04);
            self->action_step++;
        }

        break;
    case 6:
    case 4:
    case 2:
        s32 strike = (step - 1) >> 1;
        Battle2B2050Object2* move_entry = &((Battle2B2050Object2*)D_3E0490)[strike];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < move_entry->unk08))
        {
            BattleEffect* current_attack = self->ability_effect.object;

            if (current_attack != 0)
            {
                func_004CCBE0(&self->rotation, &facing);
                vu0_move_against_xyz(&current_attack->position, &self->position, &facing, move_entry->unk0c);
                const FieldVec4A* direction = (const FieldVec4A*)&self->rotation;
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
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)(s32)self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
