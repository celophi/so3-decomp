#include "overlays/3454-00/skills/splitting_sky.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2CBCA0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Stop Splitting Sky: release its sounds, end the motion loop of the hit effect and fade it out.
 * @param self Nel.
 */
void stop_splitting_sky(BattleNelActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2CBCA0Object* effect = (Battle2CBCA0Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                set_motion_repeat((BattlePartSet*)effect->unk1f0, 0);
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2CBD80Object4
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
    u8 unk40[0xC];
};

/**
 * @brief Update Splitting Sky. The hitting part of the motion repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Nel.
 */
void update_splitting_sky_skill(BattleNelActor* self)
{
    s32 marker;
    Battle2CBD80Object4 settings;

    if (g_battle->status->phase >= 6)
    {
        set_motion_repeat((BattlePartSet*)self->part_set.parts, 0);
        self->action_step = 100;
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleSequencer* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            attack->follows_owner_direction = 0;
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 175.0f, 213.0f);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->part_set.parts, (float*)&marker))
        {
            self->action_step++;
            self->unk2f40 = 0.0f;
            set_motion_repeat((BattlePartSet*)self->part_set.parts, 1);
            BattleGeneralAttack* looping_attack = (BattleGeneralAttack*)self->ability_effect.object;

            if (looping_attack != 0)
            {
                bool is_loaded = self->ability_effect.is_registered();

                if (is_loaded)
                {
                    battle_set_part_frame((BattlePartSet*)looping_attack->part_set.parts, battle_get_part_frame((BattlePartSet*)self->part_set.parts));
                    set_motion_repeat((BattlePartSet*)looping_attack->part_set.parts, 1);
                    return;
                }

                self->ability_effect.object = 0;
            }
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        float loop_time = self->unk2f40 + g_frame_ticks;
        self->unk2f40 = loop_time;

        if (!(loop_time < 4.0f))
        {
            self->unk2f40 = 0.0f;

            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                self->action_counter2 = 0;
                return;
            }

            self->action_step++;
            set_motion_repeat((BattlePartSet*)self->part_set.parts, 0);
            BattleGeneralAttack* ending_attack = (BattleGeneralAttack*)self->ability_effect.object;

            if (ending_attack != 0)
            {
                bool is_still_loaded = self->ability_effect.is_registered();

                if (is_still_loaded)
                {
                    set_motion_repeat((BattlePartSet*)ending_attack->part_set.parts, 0);
                }

                self->ability_effect.object = 0;
            }

            BattleSequencer* looping_sequencer = self->sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
