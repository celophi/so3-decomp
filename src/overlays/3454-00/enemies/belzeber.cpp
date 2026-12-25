#include "overlays/3454-00/enemies/belzeber.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/enemies/lesser_eye.h"
#include "overlays/3454-00/interface/damage_draw.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle270480Object4;
struct Battle32E520Object10;
struct Battle32E520Target;
struct Battle32F3B0Object2;
struct Battle32F6D0Object5;
struct Battle32F6D0Object6;
struct Battle32F6D0Object7;
struct Battle32F6D0Object8;
struct Battle32F6D0Object9;
struct Battle32FCC0Object2;
class Battle32FCC0Object3;
struct Battle32FE70Object3;
struct Battle3C9360Object6;

extern u8 D_3E2600[];
extern u8 D_3E2610[];
extern u8 D_3E2620[];
extern u8 D_3E2630[];
extern u8 D_3E2640[];
extern u8 D_3E2650[];
extern u8 D_3E2660[];
extern u8 D_3E2670[];
extern u8 D_3E2680[];
extern u8 D_3E3D68[];

s32 func_0010CAA0(s32 value0);

void func_0043ADF0(void* object0, s32 value1);

struct Battle32E520Object6
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x613];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x70];
    s32 unkbf8[50];
    u8 unkcc0[8916];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
};

struct Battle32E520Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle32E520Object10
{
    u8 unk00[0x78];
    Battle32E520Target* unk78[1];
};

struct Battle32E520Target
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Take a tenth of the HP or MP of every opponent and give it to the enemy.
 * @param self Enemy.
 * @param kind Zero for HP, one for MP.
 */
void drain_all_opponents(Battle32E520Object6* self, s32 kind)
{
    s32 total_drained;
    s32 stored2;
    s32 j;
    s32 target_count;
    s32 hp_amount;
    s32 stored3;
    s32 stored1;
    s32 i;
    LibCharacterRecord* record2;
    Battle32E520Target** list;
    s32 stored4;
    s32 voice_id;
    Battle32E520Target* member;
    LibCharacterRecord* record1;
    Battle32E520Target** end;
    s32 mp_amount;
    LibCharacterRecord* record4;
    Battle32E520Target* target_list[11];
    LibCharacterRecord* record3;
    void* effect_files;
    s32 sequencer_index;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        if (kind == 0)
        {
            u32 result4 = battle_random();
            effect_files = D_3E2670;

            voice_id = (result4 & 0xFF) > 0x80 ? 0x15E8 : 0x15EA;

            sequencer_index = 0x1D;
        }
        else
        {
            u32 roll = battle_random();
            effect_files = D_3E2680;

            voice_id = (roll & 0xFF) > 0x80 ? 0x15E9 : 0x15EB;

            sequencer_index = 30;
        }

        self->unk2fa0 = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)effect_files, (Battle27BD10Object4*)self->unk60,
                                                       (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2f94, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        void* effect = (void*)self->unk2fa0;

        if (is_other_object(effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, sequencer_index), 0);
        }

        battle_enemy_play_voice((BattleEnemyActor*)self, voice_id);
        self->unk570++;
        break;
    case 1:
        Battle32E520Object2* timing = (Battle32E520Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            total_drained = 0;
            BattleData_18* world = g_battle->app;
            s32 numbers = world->damage_numbers;
            Battle32E520Object10* table = (Battle32E520Object10*)world->characters;
            target_count = 0;
            s32 side = (character_flags(self->unkb84) & 0x10) != 0;
            list = target_list;

            for (i = 0, end = list; i < 0xB; i++)
            {
                member = table->unk78[i];

                if (member != 0 && side == member->unkb84->stat_limit_type && !battle_actor_is_down((BattleActor*)member) &&
                    !is_out_of_battle((const BattleObjectB84*)member))
                {
                    *end = member;
                    target_count++;
                    end++;
                }
            }

            for (j = 0; j < target_count; j++)
            {
                if (kind == 0)
                {
                    s32 old_hp = character_hp(list[j]->unkb84);
                    hp_amount = old_hp / 10;
                    old_hp -= hp_amount;
                    record1 = list[j]->unkb84;
                    total_drained += hp_amount;

                    if (record1->hp_checksum != (record1->checksum_salt ^ (record1->encoded_hp ^ (record1->encoded_base_hp + record1->encoded_max_hp))))
                    {
                        lib_character_add_flags(record1, 1);
                    }
                    else
                    {
                        stored1 = lib_character_limit_hp(record1, old_hp);

                        if (stored1 > decoded_max_hp(record1))
                        {
                            stored1 = decoded_max_hp(record1);
                        }

                        if (stored1 == 0)
                        {
                            lib_character_add_flags(record1, 1);
                        }

                        if (stored1 != 0 && (record1->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
                        {
                            lib_character_mask_flags(record1, ~1);
                        }

                        record1->encoded_hp = stored1 ^ LIB_CHARACTER_XOR_WORD;
                        record1->hp_checksum = record1->checksum_salt ^ (record1->encoded_hp ^ (record1->encoded_base_hp + record1->encoded_max_hp));
                    }

                    add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)list[j], hp_amount, 0);
                }
                else
                {
                    s32 old_mp = character_mp(list[j]->unkb84);
                    mp_amount = old_mp / 10;
                    old_mp -= mp_amount;
                    record2 = list[j]->unkb84;
                    total_drained += mp_amount;

                    if (record2->mp_checksum != (record2->checksum_salt ^ (record2->encoded_mp ^ (record2->encoded_base_mp + record2->encoded_max_mp))))
                    {
                        lib_character_add_flags(record2, 1);
                    }
                    else
                    {
                        stored2 = lib_character_limit_mp(record2, old_mp);

                        if (stored2 > decoded_max_mp(record2))
                        {
                            stored2 = decoded_max_mp(record2);
                        }

                        if (stored2 == 0)
                        {
                            lib_character_add_flags(record2, 1);
                        }

                        if (stored2 != 0 && (record2->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
                        {
                            lib_character_mask_flags(record2, ~1);
                        }

                        record2->encoded_mp = stored2 ^ LIB_CHARACTER_XOR_WORD;
                        record2->mp_checksum = record2->checksum_salt ^ (record2->encoded_mp ^ (record2->encoded_base_mp + record2->encoded_max_mp));
                    }

                    add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)list[j], mp_amount, 1);
                }
            }

            if (kind == 0)
            {
                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)self, total_drained, 2);
                total_drained += character_hp(self->unkb84);
                record3 = self->unkb84;

                if (record3->hp_checksum != (record3->checksum_salt ^ (record3->encoded_hp ^ (record3->encoded_base_hp + record3->encoded_max_hp))))
                {
                    lib_character_add_flags(record3, 1);
                }
                else
                {
                    stored3 = lib_character_limit_hp(record3, total_drained);

                    if (stored3 > decoded_max_hp(record3))
                    {
                        stored3 = decoded_max_hp(record3);
                    }

                    if (stored3 == 0)
                    {
                        lib_character_add_flags(record3, 1);
                    }

                    if (stored3 != 0 && (record3->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record3, ~1);
                    }

                    record3->encoded_hp = stored3 ^ LIB_CHARACTER_XOR_WORD;
                    record3->hp_checksum = record3->checksum_salt ^ (record3->encoded_hp ^ (record3->encoded_base_hp + record3->encoded_max_hp));
                }
            }
            else
            {
                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)self, total_drained, 3);
                total_drained += character_mp(self->unkb84);
                record4 = self->unkb84;

                if (record4->mp_checksum != (record4->checksum_salt ^ (record4->encoded_mp ^ (record4->encoded_base_mp + record4->encoded_max_mp))))
                {
                    lib_character_add_flags(record4, 1);
                }
                else
                {
                    stored4 = lib_character_limit_mp(record4, total_drained);

                    if (stored4 > decoded_max_mp(record4))
                    {
                        stored4 = decoded_max_mp(record4);
                    }

                    if (stored4 == 0)
                    {
                        lib_character_add_flags(record4, 1);
                    }

                    if (stored4 != 0 && (record4->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record4, ~1);
                    }

                    record4->encoded_mp = stored4 ^ LIB_CHARACTER_XOR_WORD;
                    record4->mp_checksum = record4->checksum_salt ^ (record4->encoded_mp ^ (record4->encoded_base_mp + record4->encoded_max_mp));
                }
            }

            self->unk2fa0 = 0;
            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}
#pragma pop

s32 func_00473940(void* object0, const char* name);

/** @brief Run the special attack: play an effect that takes its shape from a node of the enemy. */
void BattleBelzeberActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2660, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            void* node = ((LibScene*)effect->model)->func_00473040((char*)D_3E2F58);
            s32 source_node = func_00473940(model, (const char*)D_3E3D68);

            if (node != 0 && source_node != 0)
            {
                func_0043ADF0(node, source_node);
            }
        }

        resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)right_hand_joint, 0, 0, 0x7F, 0);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

s32 func_00473940(void* object0, const char* name);

/** @brief Run the attacks: play an effect that takes its shape from a node of the enemy. */
void BattleBelzeberActor::update_attack()
{
    void* effect_files;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (action == 0)
        {
            effect_files = D_3E2640;
        }
        else
        {
            effect_files = D_3E2650;
        }

        this->effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)effect_files, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            void* node = ((LibScene*)effect->model)->func_00473040((char*)D_3E2F58);
            s32 source_node = func_00473940(model, (const char*)D_3E3D68);

            if (node != 0 && source_node != 0)
            {
                func_0043ADF0(node, source_node);
            }
        }

        resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)right_hand_joint, 0, 0, 0x7F, 0);
        action_step++;
        break;
    case 1:
        if (action == 6 && !(battle_get_part_frame(&part_set) < 62.0f))
        {
            resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)right_hand_joint, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleBelzeberActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleBelzeberActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x201:
        variant = 0;
        break;
    case 0x239:
        variant = 1;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
