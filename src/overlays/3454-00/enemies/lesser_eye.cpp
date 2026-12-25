#include "overlays/3454-00/enemies/lesser_eye.h"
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
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/damage_draw.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle30D720Timing
{
    u8 unk0[0x2];
    u16 unk2;
    u16 unk04;
};
struct Battle30D720Object4
{
    u8 unk00[0x1A];
    u16 unk1a;
    u8 unk1c[0xC];
    u8 unk28[4];
    u16 unk2c;
    u8 unk2e[0x38];
    u16 unk66;
};

struct Battle30D720Object8
{
    u8 unk00[0x78];
    Battle30D720Object6* unk78[1];
};

struct Battle30D720Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0xB14];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Run Misery Circle: while the circle is open, every opponent within 600 of the shadow loses HP and MP again
 *        and again, and the eye gets them. This never takes the last point.
 */
void BattleLesserEyeActor::update_skill_2()
{
    BattleState* battle;
    s32 stored;
    Battle30D720Object4* action_data;
    LibCharacterRecord* character;
    Battle30D720Object6* actor;
    s32 hp;
    s32 own_hp;
    Battle30D720Object8* table;
    s32 own_mp;
    s32 old_hp;
    s32 total_hp;
    s32 level;
    s32 damage;
    s32 drain;
    s32 total_mp;
    s32 old;
    s32 numbers;

    if (g_battle->status->phase >= 5)
    {
        skill_effect.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
        {
            this->shadow.slot = -1;
            this->shadow.serial = -1;
            this->shadow.pool = -1;
            this->shadow.object = 0;
        }

        BattleGeneralAttack* shadow = this->shadow.object;

        if (is_other_object(shadow, 0) != 0)
        {
            shadow->set_motion(2, 0.0f, 0, 0);
            BattleGeneralAttack* shadow2 = this->shadow.object;
            start_effect_sequencer(shadow2, (void*)battle_get_indexed_entry(&effect_records, 40), 0);
        }

        skill_effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3450, (Battle27BD10Object4*)get_position(),
                                                     (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);
        shadow_follow_goal = 0.0f;
        shadow_follow_rate = 0.0f;
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        Battle30D720Timing* timing2 = (Battle30D720Timing*)((Battle30D720Object4*)this->action_data[action])->unk28;
        battle = g_battle;

        if (battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
        {
            this->shadow.slot = -1;
            this->shadow.serial = -1;
            this->shadow.pool = -1;
            this->shadow.object = 0;
        }

        BattleGeneralAttack* shadow3 = this->shadow.object;

        if (is_equal((s32)shadow3, 0) || !(battle_get_part_frame((BattlePartSet*)shadow3->part_set.parts) < (float)(u32)timing2->unk2))
        {
            action_step++;
        }

        break;
    case 2:
        action_data = (Battle30D720Object4*)this->action_data[action];
        const Battle30D720Timing* timing = (const Battle30D720Timing*)action_data->unk28;
        BattleState* battle2 = g_battle;

        if (battle_is_effect_loaded((Battle243D50Object*)battle2->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
        {
            this->shadow.slot = -1;
            this->shadow.serial = -1;
            this->shadow.pool = -1;
            this->shadow.object = 0;
        }

        BattleGeneralAttack* shadow4 = this->shadow.object;

        if (is_equal((s32)shadow4, 0) || !(battle_get_part_frame((BattlePartSet*)shadow4->part_set.parts) < (float)(u32)timing->unk04))
        {
            action_step++;
        }
        else
        {
            action_timer -= D_1B6688;

            if (action_timer <= 0.0f)
            {
                total_hp = 0;
                total_mp = 0;
                BattleData_18* world = g_battle->app;
                numbers = world->damage_numbers;
                table = (Battle30D720Object8*)world->characters;

                for (s32 i = 0; i < 0xB; i++)
                {
                    actor = table->unk78[i];

                    if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !battle_actor_is_down((BattleActor*)actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor))
                    {
                        FieldVec4A offset;
                        subtract_xyz(&offset, &actor->unk60, &this->shadow.object->position);

                        if (vector_length(&offset) < 600.0f)
                        {
                            LibCharacterRecord* own = record;
                            s32 stored = own->level_checksum;
                            s32 points = own->encoded_base_level;
                            s32 salt = own->checksum_salt;
                            s32 encoded = own->encoded_level;
                            level = stored != (salt ^ (encoded ^ (points + salt))) ? 1 : encoded ^ 0x7E93;
                            damage = level * 4 + (battle_random() & 0x3F);
                            damage *= action_data->unk1a;
                            damage >>= 10;
                            old_hp = character_hp(actor->unkb84);
                            hp = old_hp - damage;

                            if (hp <= 0)
                            {
                                damage = old_hp - 1;
                                hp = 1;
                            }

                            if (damage > 0)
                            {
                                lower_hp(actor->unkb84, hp);

                                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)actor, damage, 0);
                            }

                            total_hp += damage;
                            drain = level + (battle_random() & 0x1F);
                            drain *= action_data->unk66;
                            drain >>= 7;
                            old = character_mp(actor->unkb84);
                            hp = old - drain;

                            if (hp <= 0)
                            {
                                drain = old - 1;
                                hp = 1;
                            }

                            if (drain > 0)
                            {
                                lower_mp(actor->unkb84, hp);

                                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)actor, drain, 1);
                            }

                            total_mp += drain;
                        }
                    }
                }

                if (total_hp > 0)
                {
                    own_hp = total_hp + character_hp(record);
                    character = record;

                    if (character->hp_checksum !=
                        (character->checksum_salt ^ (character->encoded_hp ^ (character->encoded_base_hp + character->encoded_max_hp))))
                    {
                        lib_character_add_flags(character, 1);
                    }
                    else
                    {
                        own_hp = lib_character_limit_hp(character, own_hp);

                        if (own_hp > decoded_max_hp(character))
                        {
                            own_hp = decoded_max_hp(character);
                        }

                        if (own_hp == 0)
                        {
                            lib_character_add_flags(character, 1);
                        }

                        if (own_hp != 0 && (character->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
                        {
                            lib_character_mask_flags(character, ~1);
                        }

                        character->encoded_hp = own_hp ^ LIB_CHARACTER_XOR_WORD;
                        character->hp_checksum = character->checksum_salt ^ (character->encoded_hp ^ (character->encoded_base_hp + character->encoded_max_hp));
                    }

                    add_damage_number((Battle2510E0Object6*)numbers, this, total_hp, 2);
                }

                if (total_mp > 0)
                {
                    own_mp = total_mp + character_mp(record);
                    character = record;

                    if (character->mp_checksum !=
                        (character->checksum_salt ^ (character->encoded_mp ^ (character->encoded_base_mp + character->encoded_max_mp))))
                    {
                        lib_character_add_flags(character, 1);
                    }
                    else
                    {
                        own_mp = lib_character_limit_mp(character, own_mp);

                        if (own_mp > decoded_max_mp(character))
                        {
                            own_mp = decoded_max_mp(character);
                        }

                        if (own_mp == 0)
                        {
                            lib_character_add_flags(character, 1);
                        }

                        if (own_mp != 0 && (character->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
                        {
                            lib_character_mask_flags(character, ~1);
                        }

                        character->encoded_mp = own_mp ^ LIB_CHARACTER_XOR_WORD;
                        character->mp_checksum = character->checksum_salt ^ (character->encoded_mp ^ (character->encoded_base_mp + character->encoded_max_mp));
                    }

                    add_damage_number((Battle2510E0Object6*)numbers, this, total_mp, 3);
                }

                action_timer = 20.0f;
            }
        }

        break;
    }

    if (action_step != 100)
    {
        if (action_counter2 == 0 && (battle_part_is_finished((BattlePartSet*)part_set.parts) & 0xFF) == 1)
        {
            set_motion(0, 0.0f, 1, 0);
            action_counter2++;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
        {
            this->shadow.slot = -1;
            this->shadow.serial = -1;
            this->shadow.pool = -1;
            this->shadow.object = 0;
        }

        BattleGeneralAttack* shadow5 = this->shadow.object;

        if (is_equal((s32)shadow5, 0) || (battle_part_is_finished((BattlePartSet*)shadow5->part_set.parts) & 0xFF) == 1)
        {
            start_next_state();
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}

class Battle30E3C0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot24();

    virtual void func_slot28();

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x106];
    float unk678;
    u8 unk67c[0x508];
    LibCharacterRecord* unkb84;
    s32 unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[50];
    u8 unkcc0[8916];
    u8 unk2f94[12];
    s32 unk2fa0;
    u8 unk2fa4[0x30];
    s32 unk2fd4;
    s32 unk2fd8;
    s32 unk2fdc;
    Battle30E3C0Object2* unk2fe0;
};

struct Battle30E3C0Source
{
    s32 kind;
    s32 part;

    void set(s32 new_kind, s32 new_part)
    {
    kind = new_kind;
    part = new_part;
    }
};

class Battle30E3C0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x1EC];
    u8 unk1f0[324];
    s32 unk334;
    u8 unk338[0x18];
    float unk350;
    u8 unk354[0x4];
    Battle30E3C0Source unk358;
};

struct Battle30E3C0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle30E3C0Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle30E3C0Object5
{
    u8 unk00[0x4];
    u16 unk04;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** @brief Run Fear Circle: open the shadow as an attack and give the eye HP and MP back while it lasts. */
void BattleLesserEyeActor::update_skill_1()
{
    Battle30E3C0Object6* self = (Battle30E3C0Object6*)this;
    LibCharacterRecord* record;
    s32 hp;
    s32 mp;
    s32 numbers;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fa0 = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E3450, (Battle27BD10Object4*)self->unk60,
                                                       (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)self->unk2f94, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
        {
            self->unk2fd4 = -1;
            self->unk2fd8 = -1;
            self->unk2fdc = -1;
            self->unk2fe0 = 0;
        }

        Battle30E3C0Object2* shadow = self->unk2fe0;

        if (is_other_object(shadow, 0) != 0)
        {
            shadow->func_slot20(1, 0.0f, 0, 0);
            Battle30E3C0Object2* shadow2 = self->unk2fe0;
            start_effect_sequencer((BattleGeneralAttack*)shadow2, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, (s32)0x27), 0);
            Battle30E3C0Object3* timing = (Battle30E3C0Object3*)(self->unkbf8[self->unk561] + 0x20);
            add_attack_window((Battle3C8390Object2*)self->unk2fe0, (s8)4, (float)(u32)timing->unk02, (float)(u32)timing->unk04);
            self->unk2fe0->unk334 = self->unkb88;
            self->unk2fe0->unk358.set(1, self->unk561);
            self->unk2fe0->unk350 = 60.0f;
        }

        self->unk570++;
        self->unk571 = 0;
        self->unk678 = 0.0f;
        break;
    case 1:
        Battle30E3C0Object4* timing2 = (Battle30E3C0Object4*)(self->unkbf8[self->unk561] + 40);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
        {
            self->unk2fd4 = -1;
            self->unk2fd8 = -1;
            self->unk2fdc = -1;
            self->unk2fe0 = 0;
        }

        Battle30E3C0Object2* shadow3 = self->unk2fe0;

        if (is_equal((s32)shadow3, 0) || !(battle_get_part_frame((BattlePartSet*)shadow3->unk1f0) < (float)(u32)timing2->unk02))
        {
            self->unk570++;
        }

        break;
    case 2:
        Battle30E3C0Object5* timing3 = (Battle30E3C0Object5*)(self->unkbf8[self->unk561] + 40);

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
        {
            self->unk2fd4 = -1;
            self->unk2fd8 = -1;
            self->unk2fdc = -1;
            self->unk2fe0 = 0;
        }

        Battle30E3C0Object2* shadow4 = self->unk2fe0;

        if (is_equal((s32)shadow4, 0) || !(battle_get_part_frame((BattlePartSet*)shadow4->unk1f0) < (float)(u32)timing3->unk04))
        {
            self->unk570++;
        }
        else
        {
            float time = self->unk678 - D_1B6688;
            self->unk678 = time;

            if (time <= 0.0f)
            {
                numbers = g_battle->app->damage_numbers;
                record = self->unkb84;
                s32 level = lib_character_level(record);
                hp = level * 8 + (0x40 - (battle_random() & 0x3F));
                mp = level * 2 + (0x10 - (battle_random() & 0xF));
                s32 new_hp = character_hp(self->unkb84) + hp;
                record = self->unkb84;
                lower_hp(record, new_hp);
                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)self, hp, 2);
                s32 new_mp = character_mp(self->unkb84) + mp;
                record = self->unkb84;
                lower_mp(record, new_mp);
                add_damage_number((Battle2510E0Object6*)numbers, (BattleLesserEyeActor*)self, mp, 3);
                self->unk678 = 20.0f;
            }
        }

        break;
    }

    if (self->unk570 != 100)
    {
        if (self->unk571 == 0 && (battle_part_is_finished((BattlePartSet*)self->unk1f0) & 0xFF) == 1)
        {
            self->func_slot20(0, 0.0f, 1, 0);
            self->unk571++;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
        {
            self->unk2fd4 = -1;
            self->unk2fd8 = -1;
            self->unk2fdc = -1;
            self->unk2fe0 = 0;
        }

        Battle30E3C0Object2* shadow5 = self->unk2fe0;

        if (is_equal((s32)shadow5, 0) || (battle_part_is_finished((BattlePartSet*)shadow5->unk1f0) & 0xFF) == 1)
        {
            self->func_slot28();
        }

        test_attack_hits((Battle2916B0Object4*)self);
    }
}
#pragma pop

struct Battle30EC50Object4
{
    u8 unk00[0x90];
    u8 unk90[12036];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle30EC50Object6* unk2fa0;
};

struct Battle30EC50Object6
{
    u8 unk00[0x50];
    void* unk50;
};

class Battle30EC50Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle30EC50Object3
{
    u8 unk00[0x279];
    s8 unk279;
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Shoot a projectile of a random kind from one of the emitters, roughly backward and upward.
 * @param self Enemy that acts.
 * @param emitter_index Number of the emitter, 0 to 5.
 */
void shoot_lesser_eye_projectile(Battle30EC50Object4* self, s32 emitter_index)
{
    FieldVec4A turn;
    FieldVec4A node_position;

    if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
    {
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = -1;
        self->unk2fa0 = 0;
    }

    if (!is_equal((s32)self->unk2fa0, 0))
    {
        D_3DDB38[0] = emitter_index + 0x30;
        Battle30EC50Object2* node = (Battle30EC50Object2*)func_00473390(self->unk2fa0->unk50, D_3DDB30);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        float named27 = 0.017453292f * (90.0f * battle_random_fraction() - 225.0f);
        func_004CE4C0(&turn, &FieldVec4A(-0.5235988f, named27, 0.0f, 1.0f));
        vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)self->unk90);
        func_004CD8A0(&turn);
        node_position.x = node->unk9c;
        node_position.y = node->unkac;
        node_position.z = node->unkbc;
        node_position.w = 1.0f;
        s32 index = battle_random() & 3;
        Battle30EC50Object3* projectile =
            (Battle30EC50Object3*)shoot_enemy_projectile((BattleEnemyActor*)self, D_3E3460[index], (Battle27B1F0Object3*)D_3E3490, &node_position,
                                                         (Battle27B1F0Object4*)&turn, (D_3E3470[index] | 0x20) & 0xFF, 0);

        if (projectile != 0)
        {
            projectile->unk279 = 1;
        }

        resident_sound_play_at(g_sound, 0x1A7, (ResidentSoundEmitter*)node, 0, 0, 100, 0);
    }
}

/** @brief Run the special attack: shoot from all six emitters between frames 56 and 66. */
void BattleLesserEyeActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3440, 0, 0, (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 56.0f))
        {
            action_step++;
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 3);
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 60.0f))
        {
            action_step++;
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 4);
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 62.0f))
        {
            action_step++;
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 0);
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 1);
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&part_set) < 64.0f))
        {
            action_step++;
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 5);
        }

        break;
    case 5:
        if (!(battle_get_part_frame(&part_set) < 66.0f))
        {
            action_step++;
            shoot_lesser_eye_projectile((Battle30EC50Object4*)this, 2);
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle30F0F0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Run the current attack. The light attack sprays projectiles from random emitters, the heavy one is a blow
 *        that turns to the target.
 */
void BattleLesserEyeActor::update_attack()
{
    FieldVec4A node_position;
    FieldVec4A turn;
    FieldVec4A unused;

    if (g_battle->status->phase >= 5)
    {
        skill_effect.object = 0;
        this->attack.object = 0;
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            skill_effect.object =
                (BattleEffect*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3420, (Battle27BD10Object4*)get_position(),
                                                              (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect.pool, skill_effect.slot, skill_effect.serial) == 0)
            {
                skill_effect.slot = -1;
                skill_effect.serial = -1;
                skill_effect.pool = -1;
                skill_effect.object = 0;
            }

            if (is_other_object(skill_effect.object, 0) != 0)
            {
                for (s32 i = 0; i < 6; i++)
                {
                    D_3DDB28[0] = i + 0x30;
                    emitter_nodes[i] = (Battle30F0F0Object6*)func_00473390(skill_effect.object->model, D_3DDB20);
                }
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_timer = 0.0f;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                action_step++;
            }
            else
            {
                float time = action_timer - D_1B6688;
                action_timer = time;

                if (time <= 0.0f)
                {
                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect.pool, skill_effect.slot, skill_effect.serial) == 0)
                    {
                        skill_effect.slot = -1;
                        skill_effect.serial = -1;
                        skill_effect.pool = -1;
                        skill_effect.object = 0;
                    }

                    if (is_other_object(skill_effect.object, 0) != 0)
                    {
                        Battle30F0F0Object6* roll = (Battle30F0F0Object6*)emitter_nodes[battle_random() % 6];

                        if (roll != 0)
                        {
                            if (roll->unk61 == 0)
                            {
                                roll->func_slot60();
                            }

                            node_position.x = roll->unk9c;
                            node_position.y = roll->unkac;

                            node_position.z = roll->unkbc;
                            node_position.w = 1.0f;

                            float angle = 0.017453292f * (90.0f * battle_random_fraction() - 45.0f);
                            func_004CE4C0((void*)&turn, &(const FieldVec4A&)FieldVec4A(-0.5235988f, angle, 0.0f, 1.0f));
                            vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&rotation);
                            func_004CD8A0(&turn);
                            u32 roll2 = battle_random();
                            Battle30EC50Object3* projectile = (Battle30EC50Object3*)shoot_enemy_projectile(
                                this, D_3E3460[roll2 & 3], (Battle27B1F0Object3*)D_3E3480, &node_position, (Battle27B1F0Object4*)&turn,
                                (u8)((D_3E3470[roll2 & 3] | 0x20) & 0xFF), (Battle27B1F0Object5*)0);

                            if (projectile != 0)
                            {
                                projectile->unk279 = 1;
                            }

                            action_timer = 2.0f;
                            resident_sound_play_at(g_sound, 0x1A7, (ResidentSoundEmitter*)roll, 0, 0, 100, 0);
                        }
                    }
                }
            }

            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
                this, (Battle27BF90Object6*)D_3E3430, (s32)4, (Battle27BF90Object7*)get_position(), (Battle27BF90Object8*)get_rotation(), (s32)model,
                (Battle27BF90Object9*)&this->attack.slot, (float)30.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack = this->attack.object;

            if (is_other_object(attack, 0) != 0)
            {
                start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, (s32)0x26), 0);
            }

            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 78.0f))
            {
                battle_actor_turn_to_actor(this, this->target, (float)0.1f);
                action_step++;
            }

            break;
        case 2:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack2 = this->attack.object;

            if (is_other_object(attack2, 0) != 0)
            {
                attack2->rotation = rotation;

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 86.0f))
                {
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Start a motion. In place of the standing motion a rare idle motion plays now and then.
 * @param self Enemy that acts.
 * @param motion Number of the motion.
 * @param blend_time Frames to blend from the old motion.
 * @param repeats Whether the motion repeats.
 * @param keeps_time Nonzero to keep the time of the old motion.
 */
void set_lesser_eye_motion(BattleLesserEyeActor* self, s32 motion, float blend_time, bool repeats, s32 keeps_time)
{
    u8 is_idle_motion = 0;

    if (motion == 0x1A && self->is_playing_idle_motion == 0 && resident_random_fraction() <= 0.2f)
    {
        motion = 0x12;
        repeats = 0;
        is_idle_motion = 1;
    }

    set_actor_motion(self, motion, blend_time, repeats, keeps_time);
    self->is_playing_idle_motion = is_idle_motion;
}

class Battle30F8C0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    float unk60;
    u8 unk64[0x4];
    float unk68;
    u8 unk6c[0x184];
    u8 unk1f0[852];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A87];
    float unk2fcc;
    float unk2fd0;
    s32 unk2fd4;
    s32 unk2fd8;
    s32 unk2fdc;
    Battle30F8C0Object4* unk2fe0;
    Battle30F8C0Object5* unk2fe4[3];
    FieldVec4A unk2ff0;

    const FieldVec4A& get_unk2ff0() const
    {
    return unk2ff0;
    }

    float unk3000;
    u8 unk3004;
};

struct Battle30F8C0Object
{
    Battle243D50Object* unk00;
};

class Battle30F8C0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual float func_slot38(void* value0, s32 value1);
};

struct Battle30F8C0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle30F8C0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(void* value0);
};

struct Battle30F8C0Object3
{
    u8 unk00[0x10];
};

/**
 * @brief Update the eye once per frame: let the shadow follow it on the ground, turn the two rings of the shadow and
 *        go back to the standing motion after the idle one.
 */
void BattleLesserEyeActor::update()
{
    Battle30F8C0Object2* self = (Battle30F8C0Object2*)this;
    FieldVec4A rotation;
    Battle30F8C0Object3 rotation2;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (self->unk3004 != 0 && battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->func_slot20(0x1A, 0.0f, 1, 0);
            }

            self->unk2fcc += 0.05f * (self->unk2fd0 - self->unk2fcc);
            Battle30F8C0Object* effects = (Battle30F8C0Object*)&g_battle->app->effects;

            if (battle_is_effect_loaded(effects->unk00, self->unk2fdc, self->unk2fd4, self->unk2fd8) == 0)
            {
                self->unk2fd4 = -1;
                self->unk2fd8 = -1;
                self->unk2fdc = -1;
                self->unk2fe0 = 0;
            }

            if (is_other_object(self->unk2fe0, 0) != 0)
            {
                float offset_z = self->unk68 - self->unk2ff0.z;
                float offset_x = self->unk60 - self->get_unk2ff0().x;
                self->unk2ff0.x += offset_x * self->unk2fcc;
                self->unk2ff0.y = ((Battle30F8C0Object6*)g_battle->app->stage_holder->stage)->func_slot38(&self->unk60, 0);
                self->unk2ff0.z += offset_z * self->unk2fcc;
                self->unk2fe0->unk60 = self->unk2ff0;
                float time = self->unk3000 + g_frame_ticks;
                self->unk3000 = time;

                if (!(time < 320.0f))
                {
                    self->unk3000 = 0.0f;
                }

                clear_vector((LibVector4*)&rotation);

                for (s32 i = 0; i < 2; i++)
                {
                    if (self->unk2fe4[i] != 0)
                    {
                        rotation.y = 0.017453292f * (1.125f * self->unk3000);

                        if (i != 0)
                        {
                            rotation.y = -rotation.y;
                        }

                        lib_quaternion_from_euler((FieldVec4B*)&rotation2, (float*)&rotation);
                        self->unk2fe4[i]->func_slot34(&rotation2);
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

struct Battle30FB20Object2
{
    u8 unk00[0xB0];
    s32 unkb0;
};

/**
 * @brief Close the shadow after a skill and fade the effect and the attack out when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleLesserEyeActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleGeneralAttack* shadow = this->shadow.get();

        if (is_other_object(shadow, 0) != 0)
        {
            shadow->set_motion(0, 0.0f, 1, 0);
            BattleGeneralAttack* shadow2 = this->shadow.object;
            set_attack_windows_enabled((Battle3C8350Object*)shadow2, 0);
            shadow2->window_count = 0;
            Battle30FB20Object2* joint = (Battle30FB20Object2*)&this->shadow.object->unk290;
            void* sequencer = (void*)joint->unkb0;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                joint->unkb0 = 0;
            }
        }

        shadow_follow_goal = 1.0f;
    }

    BattleEffect* skill_effect = this->skill_effect.get();

    if (is_other_object(skill_effect, 0) != 0)
    {
        skill_effect->is_fading = 1;
        skill_effect->fade_rate = 0.035714287f;
        this->skill_effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
    is_playing_idle_motion = 0;
}

u8 load_motion(BattleGeneralAttack* self, s32 value, u32 value2, u8 value3, s32 value4);

/** @brief Create the shadow on the ground with its three motions, then go on with the common appearance. */
void BattleLesserEyeActor::update_appearance()
{

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
    {
        this->shadow.slot = -1;
        this->shadow.serial = -1;
        this->shadow.pool = -1;
        this->shadow.object = 0;
    }

    if (is_equal((s32)this->shadow.object, 0))
    {
        this->shadow.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E34A0, 0, (Battle27BF90Object7*)&position, 0, 0,
                                                                               (Battle27BF90Object9*)&this->shadow.slot, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->shadow.pool, this->shadow.slot, this->shadow.serial) == 0)
        {
            this->shadow.slot = -1;
            this->shadow.serial = -1;
            this->shadow.pool = -1;
            this->shadow.object = 0;
        }

        BattleGeneralAttack* shadow = this->shadow.object;

        if (is_other_object(shadow, 0) != 0)
        {
            set_attack_windows_enabled((Battle3C8350Object*)shadow, 0);
            shadow->window_count = 0;
            this->shadow.object->ends_itself = 0;

            if (allocate_motions(this->shadow.object, 3) == 0)
            {
                return;
            }

            void* records = &effect_records;
            s32 i;

            for (i = 0; i < 3; i++)
            {
                BattleGeneralAttack* shadow2 = this->shadow.object;

                if (load_motion(shadow2, battle_get_indexed_entry((BattleIndexedData*)records, D_3E34B0[i]), i, (u8)i, 1) == 0)
                {
                    return;
                }
            }

            this->shadow.object->advances_motion = 1;
            this->shadow.object->set_motion(0, 0.0f, 1, 0);
            this->shadow.object->ends_with_animation = 0;
            shadow_position = position;
            second_shadow_node = (void*)func_00473390(this->shadow.object->model, D_3E3B18);
            third_shadow_node = func_00473390(this->shadow.object->model, D_3E3B28);
        }
    }

    update_actor_appearance(this);
}

/** @brief Store which kind of this enemy it is and find the joints in the new model. */
void BattleLesserEyeActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x55:
        variant = 0;
        break;
    case 0x1DE:
        variant = 1;
        break;
    case 0x1DF:
        variant = 2;
        break;
    case 480:
        variant = 3;
        break;
    case 0x1E1:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
