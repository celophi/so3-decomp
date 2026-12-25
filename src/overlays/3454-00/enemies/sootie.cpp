#include "overlays/3454-00/enemies/sootie.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/general_attack_object.h"

/**
 * @brief Start a skill. The countdown to the explosion starts only once.
 * @param action Skill to start.
 * @param opponent Target of the skill.
 */
void BattleSootieActor::start_skill(s32 action, s32 opponent)
{
    if (action == 20)
    {
        if (is_other_object(self_destruct_attack.get(), 0) != 0)
        {
            return;
        }
    }

    start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
}

struct Battle33A430Object5
{
    u8 unk00[0x10];
};

struct Battle33A430Object
{
    Battle33A430Object5 unk00[1];
};

/** @brief Run skill 3: start the countdown to the explosion. */
void BattleSootieActor::update_skill_3()
{
    if (g_battle->status->phase <= 4)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        self_destruct_attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(
            this, (Battle27BF90Object6*)((void*)((s32)((Battle33A430Object*)D_3E2360) + variant * 0x10)), 4, (Battle27BF90Object7*)&position, 0, (s32)model,
            (Battle27BF90Object9*)&self_destruct_attack.slot, 15.0f);

        void* effect = self_destruct_attack.get();

        if (is_other_object(effect, 0) != 0)
        {
            BattleActionData* timing = action_data[20];
            BattleActionTiming* timing2 = &timing->timings[1];
            add_attack_window((Battle3C8390Object2*)effect, 8, (float)(u32)timing2->start_frame, (float)(u32)timing2->end_frame);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self_destruct_attack.object, 1, timing->unk54);
        }
    }
}

struct Battle33A590Object4
{
    u8 unk00[0x10];
};

struct Battle33A590Object
{
    Battle33A590Object4 unk00[1];
};

/** @brief Run skill 2: attack, with the files for the variant. */
void BattleSootieActor::update_skill_2()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(
            this, (Battle27BF90Object6*)((void*)((s32)((Battle33A590Object*)D_3E2310) + variant * 0x10)), 4, (Battle27BF90Object7*)&position,
            (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 15.0f);
        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            attack.object = 0;
            resident_sound_play_at(g_sound, 0x207, sound_emitter, 0, 0, 90, 0);
            resident_sound_play_at(g_sound, 0x20C, sound_emitter, 0, 0, 60, 0);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33A700Object5
{
    u8 unk00[0x10];
};

struct Battle33A700Object
{
    Battle33A700Object5 unk00[1];
};

/** @brief Run skill 1: attack, with the files for the variant and a sound while it can hit. */
void BattleSootieActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(
            this, (Battle27BF90Object6*)((void*)((s32)((Battle33A700Object*)D_3E22C0) + variant * 0x10)), 4, (Battle27BF90Object7*)&position,
            (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 15.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            this->sound_handle = resident_sound_play_at(g_sound, 0x1EC, sound_emitter, 0, 0, 100, 0xBB8);
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame2 < last_hit_frame))
        {
            s32 sound_handle = this->sound_handle;

            if (sound_handle >= 0)
            {
                resident_sound_stop(g_sound, sound_handle, 20);
                this->sound_handle = -1;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33A8E0Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/** @brief Keep the explosion at the enemy and defeat the enemy when it goes off. The party gets no reward. */
void BattleSootieActor::update()
{
    FieldVec4A joint_position;

    if (unk544_bits.is_countered != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 8)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self_destruct_attack.pool, self_destruct_attack.slot,
                                        self_destruct_attack.serial) == 0)
            {
                self_destruct_attack.slot = -1;
                self_destruct_attack.serial = -1;
                self_destruct_attack.pool = -1;
                self_destruct_attack.object = 0;
            }

            if (is_other_object(self_destruct_attack.object, 0) != 0)
            {
                if (g_battle->status->phase > 4 || character_flags(record) & 0x2D)
                {
                    BattleGeneralAttack* effect = self_destruct_attack.object;
                    effect->is_fading = 1;
                    effect->fade_rate = 0.25f;
                    self_destruct_attack.object = 0;
                }
                else
                {
                    Battle33A8E0Object2* emitter = (Battle33A8E0Object2*)sound_emitter;
                    joint_position.x = emitter->unk9c;
                    joint_position.y = emitter->unkac;
                    joint_position.z = emitter->unkbc;
                    joint_position.w = 1.0f;
                    self_destruct_attack.object->position = joint_position;
                    BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[20] + 40);

                    if (!(battle_get_part_frame((BattlePartSet*)self_destruct_attack.object->part_set.parts) < (float)(u32)timing->start_frame))
                    {
                        resident_sound_play_at(g_sound, 0x1B7, sound_emitter, 0, 0, 0x7F, -0x3E8);
                        withholds_reward = 1;
                        try_instant_defeat(this, 1, 0.0f);
                        self_destruct_attack.object = 0;
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Fade out the attack and stop the sound. The explosion goes on. */
void BattleSootieActor::on_state_change(u8, u8)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.25f;
        attack.object = 0;
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 10);
        this->sound_handle = -1;
    }
}

/** @brief Pick the variant from the character number. */
void BattleSootieActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x58:
        variant = 0;
        break;
    case 490:
        variant = 1;
        break;
    case 0x1EB:
        variant = 2;
        break;
    case 0x1EC:
        variant = 3;
        break;
    case 0x1ED:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
