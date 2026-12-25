#include "overlays/3454-00/skills/mirage_triple_kick.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2EF230Object7
{
    float unk00;
};

struct Battle2EF230Object2
{
    u8 unk00[0x8];
    Battle2EF230Object7 unk08[1];
};

/**
 * @brief Run Mirage's Triple Kick: three kicks, turning to the target between them.
 * @param self Actor to work on.
 */
void update_mirage_triple_kick(BattleMirageActor* self)
{
    Battle2EE910Object3 settings;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->part_set.parts, 0);
        self->action_step++;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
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
        settings.unk1c = (s32)self->model;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E0FF8);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 14.0f, 22.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 48.0f, 56.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 83.0f, 96.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, 20.0f, 45.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, 40.0f, 50.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 70.0f, 35.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0x20);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
    case 1:
    case 3:
        Battle2B7510Object* turn = (Battle2B7510Object*)((s32)((Battle2EF230Object2*)D_3E0160) + (step != 1) * 0xC);

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < turn->unk00))
        {
            battle_actor_turn_to_actor(self, self->target, turn->unk04);
            self->action_step++;
        }

        break;
    case 2:
    case 4:
        s32 move_offset = step != 2;
        move_offset *= 0xC;

        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < *(float*)((u8*)((Battle2EF230Object2*)D_3E0160) + move_offset + 8)))
        {
            BattleGeneralAttack* running_attack = self->skill_effect.object;

            if (running_attack != 0)
            {
                running_attack->rotation = self->rotation;
            }

            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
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
