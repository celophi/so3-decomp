#include "overlays/3454-00/enemies/demon_imp.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/system/character_records.h"

struct Battle354320Object
{
    u8 unk00[0x78];
    BattleActor* unk78;
};

struct Battle354320Object6
{
    u8 unk00[0xA];
    s16 unk0a;
    u8 unk0c[0x4];
};

struct Battle354320Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle354320Object5
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/**
 * @brief Find a character that is casting an attack spell.
 * @param self Enemy that asks.
 * @param position Receives the place of the caster, or null.
 * @return One if there is one, otherwise zero.
 */
s32 find_casting_character(BattleDemonImpActor* self, Battle354320Object5* position)
{
    Battle354320Object6 magic_settings;
    Battle354320Object* character_entry = (Battle354320Object*)self->owner;
    s32 i = 0;

    do
    {
        BattleActor* actor = character_entry->unk78;

        if (actor != 0 && (battle_get_side(actor, 0) & 0xFF) != 1 && !battle_actor_is_down(actor) && actor->state == 0xB &&
            read_magic_settings((s32)g_battle->app->magic, actor->cast_ability, (Battle264D50Object2*)&magic_settings) != 0 && magic_settings.unk0a == 0)
        {
            if (position != 0)
            {
                Battle354320Object3* node = (Battle354320Object3*)actor->sound_emitter;
                position->unk00 = node->unk9c;
                position->unk04 = node->unkac;
                position->unk08 = node->unkbc;
                position->unk0c = 1.0f;
            }

            return 1;
        }

        i++;
        character_entry = (Battle354320Object*)((u8*)character_entry + 4);
    } while (i < 0xB);

    return 0;
}

struct Battle354430Object
{
    u8 unk00[0x90];
    float unk90[4][4];
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Get a row of a node's matrix.
 * @param bone Node to read.
 * @param axis Row from 0 to 2.
 * @return Four numbers of the row.
 */
static inline const float* get_row(const Battle354430Object* bone, s32 axis)
{
    return bone->unk90[axis];
}

/**
 * @brief Get one coordinate of a node's place.
 * @param bone Node to read.
 * @param axis Coordinate from 0 to 2.
 * @return Coordinate.
 */
static inline float get_translation(const Battle354430Object* bone, s32 axis)
{
    return get_row(bone, axis)[3];
}

/** @brief Run skill 2: turn to the caster that was found and play one motion. */
void BattleDemonImpActor::update_skill_2()
{
    FieldVec4A new_angles;
    FieldVec4A rotation;
    FieldVec4A angles;

    switch (action_step)
    {
    case 0:
        set_motion(0xEA, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        Battle354430Object* node = (Battle354430Object*)sound_emitter;
        float delta_x = unk2fb0 - get_translation(node, 0);
        float delta_z = unk2fb8 - get_translation(node, 2);
        func_004CDA40(&angles, &this->rotation);
        new_angles = angles;
        new_angles.y = 1.5707964f - func_00142148(delta_z, delta_x);
        new_angles.w = 1.0f;
        float yaw = new_angles.y;

        if (!(yaw < 3.1415927f))
        {
            new_angles.y = yaw - 6.2831855f;
        }

        func_004CE4C0(&rotation, (const void*)&new_angles);
        this->rotation = rotation;
        action_step++;
        return;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        return;
    }
}

struct Battle354590Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Run skill 1: take 50 fury from every character near the enemy, with a chance of 25 percent to stun each.
 */
void BattleDemonImpActor::update_skill_1()
{
    s32 i;
    BattleCharacterManager* characters;
    void* actor;
    Battle354590Object2* node;
    bool is_new;
    s32 j;

    FieldVec4A center;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 40.0f))
        {
            drained_count = 0;
            action_step++;
        }

        break;
    case 2:
        node = (Battle354590Object2*)sound_emitter;
        center.x = node->unk9c;
        center.y = node->unkac;
        center.z = node->unkbc;
        center.w = 1.0f;

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 57.0f))
        {
            action_step++;
            return;
        }

        i = 0;
        characters = g_battle->app->characters;

        do
        {
            actor = characters->actors[0];

            if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
            {

                is_new = 1;

                for (j = 0; j < drained_count; j++)
                {
                    if (drained_actors[j] == (s32)actor)
                    {
                        is_new = 0;
                        break;
                    }
                }

                if (is_new && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    is_actor_in_range(&center, (BattleActor*)actor, 300.0f))
                {
                    battle_actor_use_fury((BattleActor*)actor, 50.0f);
                    drained_actors[drained_count] = (s32)actor;
                    drained_count++;

                    if (battle_random_fraction() <= 0.25f)
                    {
                        silence_actor((BattleActor*)actor, 0, 1.0f);
                    }
                }
            }

            i++;
            characters = (BattleCharacterManager*)((u8*)characters + 4);
        } while (i < 0xB);

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/**
 * @brief Play a motion. While the enemy runs away the walking motions are replaced by the escape motion.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the old motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 */
void set_demon_imp_motion(BattleDemonImpActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    u32 new_motion = motion;

    if (self->state == 0xF && (new_motion - 3 <= 1 || new_motion == 2))
    {
        new_motion = 0xE8;
    }

    set_actor_motion(self, new_motion, blend_frames, is_looping, keeps_time);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the enemy. When idle it may use skill 1 with high HP, or run away or answer a caster with low HP. If the escape succeeds it leaves the battle.
 */
void BattleDemonImpActor::update()
{
    s32 new_motion;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            s32 phase = status->phase;

            if (phase <= 8 && phase == 4)
            {
                switch (this->state)
                {
                case 0:
                    LibCharacterRecord* record = this->record;
                    float health = character_hp(record);
                    float hp_rate = health / character_max_hp(record);

                    if (!(hp_rate < 0.9f))
                    {
                        if (battle_random_fraction() < 0.001f * hp_rate)
                        {
                            battle_enemy_play_voice(this, 0x1697);
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(0x12);
                            show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, this, 0xBD, 1);
                        }
                    }
                    else if (hp_rate <= 0.5f)
                    {
                        float chance = 0.001f * hp_rate;

                        if (hp_rate <= 0.1f && battle_random_fraction() < chance)
                        {
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xF);
                            show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, this, 0xBC, 1);
                        }
                        else if (battle_random_fraction() < chance && find_casting_character(this, (Battle354320Object5*)&unk2fb0) != 0)
                        {
                            battle_enemy_play_voice(this, 0x1698);
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(0x13);
                        }
                    }

                    break;
                case 0xF:
                    if (update_escape((Battle291410Object2*)this))
                    {
                        LibCharacterRecord* record2 = this->record;

                        if ((s32)record2->hp_checksum !=
                            ((s32)record2->checksum_salt ^ ((s32)record2->encoded_hp ^ (s32)record2->encoded_base_hp + (s32)record2->encoded_max_hp)))
                        {
                            func_001E4D40(record2, 1);
                        }
                        else
                        {
                            s32 new_hp = limit_hp_by_type(record2, 0);
                            s32 max_hp = (s32)record2->encoded_max_hp ^ 0x7DE3F7E3;

                            if (max_hp < new_hp)
                            {
                                new_hp = max_hp;
                            }

                            if (new_hp == 0)
                            {
                                func_001E4D40(record2, 1);
                            }

                            if (new_hp != 0 && ((s32)record2->encoded_mp ^ 0x7DE3F7E3) != 0)
                            {
                                func_001E4C40(record2, -2);
                            }

                            record2->encoded_hp = new_hp ^ 0x7DE3F7E3;
                            record2->hp_checksum =
                                (s32)record2->checksum_salt ^ ((s32)record2->encoded_hp ^ (s32)record2->encoded_base_hp + (s32)record2->encoded_max_hp);
                        }

                        battle_actor_set_state((Battle2A0720Object4*)this, 0xFF);
                        set_motion(0, 0.0f, 0, 0);
                    }

                    break;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}
#pragma pop

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleDemonImpActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x1B:
        variant = 0;
        break;
    case 0xE2:
        variant = 1;
        break;
    case 0xE3:
        variant = 2;
        break;
    case 0xE4:
        variant = 3;
        break;
    case 0xE5:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
