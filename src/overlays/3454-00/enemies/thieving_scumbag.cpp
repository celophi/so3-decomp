#include "overlays/3454-00/enemies/thieving_scumbag.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/system/character_records.h"

/** @brief Run skill 3: keep a pose while a character casts, for a limited time. */
void BattleThievingScumbagActor::update_skill_3()
{
    float marker;

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            set_motion_repeat((BattlePartSet*)part_set.parts, 1);
            action_step++;
        }

        break;
    case 2:
        pose_time -= g_battle->frame_step;

        if (is_character_casting((Battle35DB90Object2*)this) == 0 || pose_time < 0.0f)
        {
            action_timer = battle_random_below(50.0f);
            action_step++;
            return;
        }

        break;
    case 3:
        action_timer -= g_battle->frame_step;

        if (action_timer < 0.0f)
        {
            set_motion_repeat((BattlePartSet*)part_set.parts, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

struct Battle35DB90Object2
{
    u8 unk00[0x10];
    Battle35DB90Object2* unk10;
    u8 unk14[0x64];
    Battle35DB90Object* unk78;
};

struct Battle35DB90Object
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x4];
    u8 unk563;
};

struct Battle35DB90Object3
{
    u8 unk00[0xA];
    s16 unk0a;
    u8 unk0c[0x4];
};

/**
 * @brief Return whether a character is casting an attack spell.
 * @param self Enemy that asks.
 * @return One if there is one, otherwise zero.
 */
s32 is_character_casting(Battle35DB90Object2* self)
{
    Battle35DB90Object3 magic_settings;
    s32 i = 0;
    self = self->unk10;

    do
    {
        Battle35DB90Object* actor = self->unk78;

        if (actor != 0 && (battle_get_side((BattleActor*)actor, 0) & 0xFF) != 1 && !battle_actor_is_down((BattleActor*)actor) && actor->unk55e == 0xB &&
            read_magic_settings((s32)g_battle->app->magic, actor->unk563, (Battle264D50Object2*)&magic_settings) != 0 && magic_settings.unk0a == 0)
        {
            return 1;
        }

        i++;
        self = (Battle35DB90Object2*)((u8*)self + 4);
    } while (i < 0xB);

    return 0;
}

/**
 * @brief Play a motion. Running away and one character id have motions of their own.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 * @param blend_frames Frames to blend from the old motion.
 */
void set_thieving_scumbag_motion(BattleThievingScumbagActor* self, s32 motion, bool is_looping, s32 keeps_time, float blend_frames)
{
    bool loops;
    s32 new_motion = motion;

    if (self->state == 0xF && (new_motion == 3 || new_motion == 4 || new_motion == 2))
    {
        loops = is_looping;
        new_motion = 0xE9;
        loops = 1;
    }

    if (self->record->character_id == 0x26 && ((new_motion == 0 && (battle_random() & 0xFF) < 0x40) || (self->previous_state == 5 && new_motion == 0)))
    {
        new_motion = 0xEA;
    }

    set_actor_motion(self, new_motion, blend_frames, loops, keeps_time);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Update the enemy. When idle it may run away with low HP or MP, or take its pose when a character casts. If the escape succeeds it leaves the battle.
 */
void BattleThievingScumbagActor::update()
{
    s16 character_id;
    float escape_limit;
    s32 name_index;
    LibCharacterRecord* record;
    u32 escape_chance;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            s32 phase = status->phase;

            if (phase <= 4 && phase <= 8)
            {
                switch (this->state)
                {
                case 0:
                    record = this->record;
                    character_id = record->character_id;

                    if (character_id == 280)
                    {
                        escape_limit = 0.4f;
                        escape_chance = 0xAF0;
                    }
                    else
                    {
                        escape_chance = 450;
                        escape_limit = 0.2f;
                    }

                    if (func_0010CE00() < escape_chance && !is_status_immune((const BattleObjectB84*)this))
                    {
                        float hp = character_hp(record);
                        float max_hp = character_max_hp(record);
                        float mp = character_mp(record);
                        float max_mp = character_max_mp(record);

                        if (max_hp <= 0.0f)
                        {
                            max_hp = 1.0f;
                        }

                        if (max_mp <= 0.0f)
                        {
                            max_mp = 1.0f;
                        }

                        if (hp / max_hp < escape_limit || mp / max_mp < escape_limit)
                        {
                            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0xF);

                            if (character_id == 280)
                            {
                                escape_delay = 15.0f + battle_random_below(15.0f);
                            }
                            else
                            {
                                escape_delay = 100.0f + battle_random_below(100.0f);
                            }

                            switch (character_id)
                            {
                            case 0x211:
                                name_index = 0x12;
                                break;
                            case 530:
                                name_index = 0x15;
                                break;
                            case 0x213:
                                name_index = 0x18;
                                break;
                            default:
                                name_index = 0xF;
                                break;
                            }

                            show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, this, name_index, 1);
                        }
                    }
                    else
                    {
                        s16 idle_character_id = this->record->character_id;

                        if (idle_character_id != 0x241 && idle_character_id != 0x119 && idle_character_id != 280 && func_0010CE00() <= 0x31F &&
                            is_character_casting((Battle35DB90Object2*)this) != 0)
                        {
                            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0xC);
                            set_action(20);
                            pose_time = 450.0f + battle_random_below(50.0f);
                        }
                    }

                    break;
                case 0xF:
                    if (update_escape((Battle291410Object2*)this))
                    {
                        LibCharacterRecord* leaving_record = this->record;

                        if ((s32)leaving_record->hp_checksum !=
                            ((s32)leaving_record->checksum_salt ^
                             ((s32)leaving_record->encoded_hp ^ (s32)leaving_record->encoded_base_hp + (s32)leaving_record->encoded_max_hp)))
                        {
                            func_001E4D40(leaving_record, 1);
                        }
                        else
                        {
                            s32 new_hp = limit_hp_by_type(leaving_record, 0);
                            s32 hp_limit = (s32)leaving_record->encoded_max_hp ^ 0x7DE3F7E3;

                            if (hp_limit < new_hp)
                            {
                                new_hp = hp_limit;
                            }

                            if (new_hp == 0)
                            {
                                func_001E4D40(leaving_record, 1);
                            }

                            if (new_hp != 0 && ((s32)leaving_record->encoded_mp ^ 0x7DE3F7E3) != 0)
                            {
                                func_001E4C40(leaving_record, -2);
                            }

                            leaving_record->encoded_hp = new_hp ^ 0x7DE3F7E3;
                            leaving_record->hp_checksum =
                                (s32)leaving_record->checksum_salt ^
                                ((s32)leaving_record->encoded_hp ^ (s32)leaving_record->encoded_base_hp + (s32)leaving_record->encoded_max_hp);
                        }

                        battle_actor_set_state((Battle2A0720Object4*)this, (u8)0xFF);
                        set_motion(0, 0, 0, 0.0f);
                    }

                    break;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}
#pragma pop
