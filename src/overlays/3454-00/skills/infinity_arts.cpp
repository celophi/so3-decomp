#include "overlays/3454-00/skills/infinity_arts.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_infinity_arts()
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

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

extern Battle2B2050Object2 D_3E0340[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E1EB0Object6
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
 * @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_cliff_infinity_arts(BattleCliffActor* self)
{
    Battle2E1EB0Object6 settings;
    FieldVec4A heading;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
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
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)5)));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk20 = 10;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 12.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E0CE0);
            add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 28.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 54.0f, 70.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 4, 94.0f, 100.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 114.0f, 118.0f);
            s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 131.0f, 134.0f);
            s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 158.0f, 162.0f);
            s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, 4, 175.0f, 180.0f);
            s32 eighth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 204.0f, 213.0f);
            s32 ninth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 234.0f, 242.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 264.0f, 270.0f);
            set_all_attack_windows_resistance((BattleGeneralAttack*)attack, (s32)0x20);
            set_attack_windows_down_chance((s32)attack, third_window, last_window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)30.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (float)24.0f, (float)38.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, (float)22.0f, (float)30.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, (float)26.0f, (float)32.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, (float)26.0f, (float)25.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, (float)26.0f, (float)35.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, (float)35.0f, (float)45.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, ninth_window, (float)35.0f, (float)12.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)20.0f, (float)90.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0x169);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
    case 0xD:
    case 0xB:
    case 9:
    case 7:
    case 5:
    case 3:
    case 1:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0340[step >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < turn->unk00))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, turn->unk04);
            self->action_step++;
        }

        break;
    case 0xE:
    case 0xC:
    case 10:
    case 8:
    case 6:
    case 4:
    case 2:
        Battle2B2050Object2* move = &D_3E0340[(step - 1) >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < move->unk08))
        {
            BattleEffect* running_attack = self->skill_effect.object;

            if (running_attack != 0)
            {
                func_004CCBE0(&self->rotation, &heading);
                vu0_move_against_xyz(&running_attack->position, &self->position, &heading, move->unk0c);
                const FieldVec4A* direction = &self->rotation;
                running_attack->rotation = *direction;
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
