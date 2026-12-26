#include "overlays/3253-00/enemies/lesser_eye.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/damage_draw.h"
#include "overlays/3253-00/system/battle_setup.h"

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
 * @brief Run Misery Circle: while the circle is open, every opponent within 500 of the shadow loses one HP and one MP
 *        again and again. This never takes the last point.
 */
void BattleLesserEyeActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        skill_effect.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleGeneralAttack* shadow = this->shadow.get();

        if (is_other_object(shadow, 0) != 0)
        {
            shadow->set_motion(2, 0.0f, 0, 0);
            BattleGeneralAttack* shadow2 = this->shadow.object;
            start_effect_sequencer(shadow2, (void*)battle_get_indexed_entry(&effect_records, 40), 0);
        }

        skill_effect.object =
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6F30, (Battle27BD10Object4*)get_position(),
                                                     (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);
        shadow_follow_goal = 0.0f;
        shadow_follow_rate = 0.0f;
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        Battle30D720Timing* timing2 = (Battle30D720Timing*)((Battle30D720Object4*)this->action_data[action])->unk28;
        BattleState* battle = g_battle;

        BattleGeneralAttack* shadow3 = this->shadow.get();

        if (is_equal((s32)shadow3, 0) || !(battle_get_part_frame((BattlePartSet*)shadow3->part_set.parts) < (float)(u32)timing2->unk2))
        {
            action_step++;
        }

        break;
    case 2:
        Battle30D720Object4* action_data = (Battle30D720Object4*)this->action_data[action];
        const Battle30D720Timing* timing = (const Battle30D720Timing*)action_data->unk28;
        BattleState* battle2 = g_battle;

        BattleGeneralAttack* shadow4 = this->shadow.get();

        if (is_equal((s32)shadow4, 0) || !(battle_get_part_frame((BattlePartSet*)shadow4->part_set.parts) < (float)(u32)timing->unk04))
        {
            action_step++;
        }
        else
        {
            action_timer -= g_frame_ticks;

            if (action_timer <= 0.0f)
            {
                BattleData_18* world = g_battle->app;
                Battle30D720Object8* table = (Battle30D720Object8*)world->characters;

                for (s32 i = 0; i < 0xB; i++)
                {
                    Battle30D720Object6* actor = table->unk78[i];

                    if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && !battle_actor_is_down((BattleActor*)actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor))
                    {
                        FieldVec4A offset;
                        subtract_xyz(&offset, &actor->unk60, &this->shadow.object->position);

                        if (vector_length(&offset) < 500.0f)
                        {
                            Battle2510E0Object6* numbers = (Battle2510E0Object6*)g_battle->app->damage_numbers;
                            s32 points;
                            s32 old_points = character_hp(actor->unkb84);
                            points = old_points - 1;

                            if (points <= 0)
                            {
                                points = 1;
                            }

                            lower_hp(actor->unkb84, points);
                            old_points -= character_hp(actor->unkb84);
                            add_damage_number(numbers, (BattleLesserEyeActor*)actor, old_points, 0);

                            old_points = character_mp(actor->unkb84);
                            points = old_points - 1;

                            if (points <= 0)
                            {
                                points = 1;
                            }

                            lower_mp(actor->unkb84, points);
                            old_points -= character_mp(actor->unkb84);
                            add_damage_number(numbers, (BattleLesserEyeActor*)actor, old_points, 1);
                        }
                    }
                }

                action_timer = 15.0f;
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

        BattleGeneralAttack* shadow5 = this->shadow.get();

        if (is_equal((s32)shadow5, 0) || (battle_part_is_finished((BattlePartSet*)shadow5->part_set.parts) & 0xFF) == 1)
        {
            start_next_state();
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}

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

// TODO: this one only matches with level 4, and with one pointer for the timing and the damage numbers and the record
// fetched again before every use. My guess is that the original kept them in shared locals.
#pragma push
#pragma optimization_level 4
/** @brief Run Fear Circle: open the shadow as an attack and give the eye HP and MP back while it lasts. */
void BattleLesserEyeActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        skill_effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        skill_effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6F30, (Battle27BD10Object4*)get_position(),
                                                       (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);

        BattleGeneralAttack* shadow = this->shadow.get();

        if (is_other_object(shadow, 0) != 0)
        {
            shadow->set_motion(1, 0.0f, 0, 0);
            BattleGeneralAttack* shadow2 = this->shadow.object;
            start_effect_sequencer(shadow2, (void*)battle_get_indexed_entry(&effect_records, (s32)0x27), 0);
            BattleActionTiming* timing = &action_data[action]->timings[0];
            add_attack_window((Battle3C8390Object2*)this->shadow.object, (s8)4, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            this->shadow.object->target = target;
            ((Battle30E3C0Source*)&this->shadow.object->attack_kind)->set(1, action);
            this->shadow.object->hit_interval = 60.0f;
        }

        action_step++;
        action_counter2 = 0;
        action_timer = 0.0f;
        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        BattleGeneralAttack* shadow3 = this->shadow.get();

        if (is_equal((s32)shadow3, 0) || !(battle_get_part_frame((BattlePartSet*)shadow3->part_set.parts) < (float)(u32)timing2->start_frame))
        {
            action_step++;
        }

        break;
    case 2:
        void* data = &action_data[action]->timings[1];

        BattleGeneralAttack* shadow4 = this->shadow.get();

        if (is_equal((s32)shadow4, 0) || !(battle_get_part_frame((BattlePartSet*)shadow4->part_set.parts) < (float)(u32)((BattleActionTiming*)data)->end_frame))
        {
            action_step++;
        }
        else
        {
            float time = action_timer - g_frame_ticks;
            action_timer = time;

            if (time <= 0.0f)
            {
                LibCharacterRecord* owner;

                data = (void*)g_battle->app->damage_numbers;
                owner = record;
                s32 points = character_hp(owner) + 10;
                owner = record;
                lower_hp(owner, points);
                add_damage_number((Battle2510E0Object6*)data, this, 10, 2);

                owner = record;
                points = character_mp(owner) + 10;
                owner = record;
                lower_mp(owner, points);
                add_damage_number((Battle2510E0Object6*)data, this, 10, 3);
                action_timer = 15.0f;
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

        BattleGeneralAttack* shadow5 = this->shadow.get();

        if (is_equal((s32)shadow5, 0) || (battle_part_is_finished((BattlePartSet*)shadow5->part_set.parts) & 0xFF) == 1)
        {
            start_next_state();
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}
#pragma pop

struct Battle30EC50Object4
{
    u8 unk00[0x90];
    u8 unk90[0x2F14];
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

float func_004E8EE0(void* object0, const void* object1);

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
        D_3DE158[0] = emitter_index + 0x30;
        Battle30EC50Object2* node = (Battle30EC50Object2*)func_004A0B70(self->unk2fa0->unk50, D_3DE150);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        float named27 = 0.017453292f * (90.0f * battle_random_fraction() - 225.0f);
        func_004E8EE0(&turn, &FieldVec4A(-0.5235988f, named27, 0.0f, 1.0f));
        vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)self->unk90);
        func_004E82C0(&turn);
        node_position.x = node->unk9c;
        node_position.y = node->unkac;
        node_position.z = node->unkbc;
        node_position.w = 1.0f;
        s32 index = battle_random() & 3;
        shoot_enemy_projectile((BattleEnemyActor*)self, D_3E6F40[index], (Battle27B1F0Object3*)D_3E6F70, &node_position, (Battle27B1F0Object4*)&turn,
                               (D_3E6F50[index] | 0x10) & 0xFF, 0);

        resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)node, 0, 0, 100, 0);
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
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6F20, 0, 0, (s32)model, (Battle27BD10Object6*)&skill_effect.slot, 0.0f);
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

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Run the current attack. The light attack sprays projectiles from random emitters, the heavy one is a blow.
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
                (BattleEffect*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6F00, (Battle27BD10Object4*)get_position(),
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
                    D_3DE148[0] = i + 0x30;
                    emitter_nodes[i] = (Battle30F0F0Object6*)func_004A0B70(skill_effect.object->model, D_3DE140);
                }
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_timer = 0.0f;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                action_step++;
            }
            else
            {
                float time = action_timer - D_1B66B4;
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
                            func_004E8EE0((void*)&turn, &(const FieldVec4A&)FieldVec4A(-0.5235988f, angle, 0.0f, 1.0f));
                            vu0_quaternion_multiply_assign((FieldVec4B*)&turn, (FieldVec4B*)&rotation);
                            func_004E82C0(&turn);
                            u32 roll2 = battle_random();
                            shoot_enemy_projectile(this, D_3E6F40[roll2 & 3], (Battle27B1F0Object3*)D_3E6F60, &node_position, (Battle27B1F0Object4*)&turn,
                                                   (u8)((D_3E6F50[roll2 & 3] | 0x10) & 0xFF), (Battle27B1F0Object5*)0);
                            action_timer = 2.0f;
                            resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)roll, 0, 0, 100, 0);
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
                this, (Battle27BF90Object6*)D_3E6F10, (s32)4, (Battle27BF90Object7*)get_position(), (Battle27BF90Object8*)get_rotation(), (s32)model,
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
    if (motion == 0x1A && resident_random_fraction() <= 0.2f)
    {
        motion = 0x12;
        repeats = 0;
    }

    set_actor_motion(self, motion, blend_time, repeats, keeps_time);
}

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

/** @brief Update the eye once per frame: let the shadow follow it on the ground and turn the two rings of the shadow. */
void BattleLesserEyeActor::update()
{
    FieldVec4A angles;
    FieldVec4A turn;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            shadow_follow_rate += 0.05f * (shadow_follow_goal - shadow_follow_rate);

            if (is_other_object(shadow.get(), 0) != 0)
            {
                float offset_z = position.z - shadow_position.z;
                const FieldVec4A& old_position = shadow_position;
                float offset_x = position.x - old_position.x;
                shadow_position.x += offset_x * shadow_follow_rate;
                shadow_position.y = ((Battle30F8C0Object6*)g_battle->app->stage_holder->stage)->func_slot38(&position, 0);
                shadow_position.z += offset_z * shadow_follow_rate;
                shadow.object->position = shadow_position;
                shadow_turn_time += g_frame_ticks;

                if (!(shadow_turn_time < 320.0f))
                {
                    shadow_turn_time = 0.0f;
                }

                clear_vector((LibVector4*)&angles);

                for (s32 i = 0; i < 2; i++)
                {
                    if (shadow_nodes[i] != 0)
                    {
                        angles.y = 0.017453292f * (1.125f * shadow_turn_time);

                        if (i != 0)
                        {
                            angles.y = -angles.y;
                        }

                        lib_quaternion_from_euler((FieldVec4B*)&turn, (float*)&angles);
                        ((Battle30F8C0Object5*)shadow_nodes[i])->func_slot34(&turn);
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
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
        this->shadow.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6F80, 0, (Battle27BF90Object7*)&position, 0, 0,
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

                if (load_motion(shadow2, battle_get_indexed_entry((BattleIndexedData*)records, D_3E6F90[i]), i, (u8)i, 1) == 0)
                {
                    return;
                }
            }

            this->shadow.object->advances_motion = 1;
            this->shadow.object->set_motion(0, 0.0f, 1, 0);
            this->shadow.object->ends_with_animation = 0;
            shadow_position = position;
            shadow_nodes[0] = (void*)func_004A0B70(this->shadow.object->model, D_3E70E8);
            shadow_nodes[1] = (void*)func_004A0B70(this->shadow.object->model, D_3E70F8);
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
