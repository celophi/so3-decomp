#include "overlays/3454-00/skills/trident_arts.h"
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
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

extern Battle2D0EB0Object6 D_3E0400[];

/**
 * @brief Stop Trident Arts: release its sounds and fade the hit effect out.
 */
void BattleMariaActor::stop_trident_arts()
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
        ability_effect.release(0.035714287f);
    }
    else
    {
        ability_effect.object = 0;
    }
}

struct Battle2D4860Object6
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
    BattleMariaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update Trident Arts: create an attack with three hit windows. Maria turns to the target before the second and the third kick.
 * @param self Maria.
 */
void update_trident_arts_skill(BattleMariaActor* self)
{
    Battle2D4860Object6 settings;
    s32 kick;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        ((BattleMariaActor*)self)->stop_maria_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)&self->part_set, (u8)0);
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
        settings.unk18 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk04 = 0;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk1c = (s32)self->model;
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
            attack->shape_node = (void*)func_00473390(attack->model, D_3E05E8);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 14.0f, 22.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 50.0f, 59.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 4, 83.0f, 96.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, 20.0f, 45.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, 40.0f, 50.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 70.0f, 35.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0x20);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    case 1:
    case 3:
        kick = step != 1;
        Battle2D0EB0Object6* turn_entry = &D_3E0400[kick];

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < turn_entry->unk00))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, turn_entry->unk04);
            self->action_step++;
        }

        break;
    case 2:
    case 4:
        kick = step != 2;
        float frame = battle_get_part_frame((BattlePartSet*)&self->part_set);
        Battle2D0EB0Object6* follow_entry = &D_3E0400[kick];

        if (!(frame < follow_entry->unk08))
        {
            BattleEffect* current_attack = self->ability_effect.object;

            if (current_attack != 0)
            {
                current_attack->rotation = self->rotation;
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
