#include "overlays/3454-00/enemies/nobleman.h"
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
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/system/character_records.h"

struct Battle320030Object4
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

/**
 * @brief Shake the camera around a point.
 * @param world Holder of the camera shake.
 * @param strength Strength of the shake.
 * @param falloff How fast the shake fades with the distance.
 * @param x Range on the x axis.
 * @param y Range on the y axis.
 * @param z Range on the z axis.
 * @param origin Center of the shake.
 */
static inline void start_shake(void* world, float strength, float falloff, float x, float y, float z, void* origin)
{
    FieldVec4A range(x, y, z, 1.0f);
    start_battle_camera_shake_at(world, &range, (Battle249560Object*)origin, strength, falloff);
}

/**
 * @brief Run skill 2: show an effect for two seconds and raise the money of the battle.
 *
 * The amount depends on the variant. The money rises at most 100 times.
 *
 */
void BattleNoblemanActor::update_skill_2()
{
    s32 roll;

    if (g_battle->status->phase >= 5)
    {
        money_effect.object = 0;
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, money_effect.pool, money_effect.slot, money_effect.serial) == 0)
            {
                money_effect.slot = -1;
                money_effect.serial = -1;
                money_effect.pool = -1;
                money_effect.object = 0;
            }

            BattleModelEffect* effect = money_effect.object;

            if (is_other_object(effect, 0) != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.33333334f;
            }

            money_effect.object = (BattleModelEffect*)create_enemy_effect(this, 0x11, 0, 0, 0, (s32)model, (Battle27C2A0Object7*)&money_effect.slot);
            money_effect_time = 120.0f;
            resident_sound_play_at(g_sound, 0x199, sound_emitter, 0, 0, 120, 0);
            resident_sound_play_at(g_sound, 450, sound_emitter, 0, 0, 0x7F, 0);
            start_shake(g_battle->app->camera, 18.0f, 0.8f, 5.0f, 20.0f, 5.0f, sound_emitter);
            action_step++;
        }

        break;
    case 1:
        action_step = step + 1;
        break;
    case 2:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, money_effect.pool, money_effect.slot, money_effect.serial) == 0)
        {
            money_effect.slot = -1;
            money_effect.serial = -1;
            money_effect.pool = -1;
            money_effect.object = 0;
        }

        if (is_other_object(money_effect.object, 0) != 0)
        {
            for (s32 i = 0; i < 5; i++)
            {
                D_3DDA18[0] = i + 0x30;
                Battle320030Object4* node = (Battle320030Object4*)func_00473040(money_effect.object->model, D_3DDA10);

                if (node != 0)
                {
                    node->unk3ec = 0;
                }
            }

            battle_enemy_play_voice(this, 0x1633);

            if (money_raise_count <= 0x63)
            {
                BattleStatus* status = g_battle->status;
                s32 encoded_money = status->encoded_money;

                if (encoded_money == (status->money_check ^ 0xF3CA49))
                {
                    roll = (encoded_money ^ 0xC843D) - 0x22D1;
                }
                else
                {
                    roll = func_0010CF80() & 0x3F;
                }

                s32 base_amount = D_3E2E40[variant];
                s32 new_money = base_amount + roll;
                new_money += 0x22D1;
                BattleState* battle = g_battle;

                if (new_money > 0x98B950)
                {
                    new_money = 0x98B950;
                }
                else if (new_money < 0x22D1)
                {
                    new_money = 0x22D1;
                }

                battle->status->encoded_money = new_money ^ 0xC843D;
                battle->status->money_check = new_money ^ 0xFF4E74;
                money_raise_count++;
            }
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class Battle3203E0Object2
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x13A];
    float unk6ac;
    u8 unk6b0[0x28F4];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle3203E0Object* unk2fb0;
    u8 unk2fb4[0x8];
    float unk2fbc;
};

struct Battle3203E0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/** @brief Run skill 1: repeat an effect three times, drop an item and leave the battle. */
void BattleNoblemanActor::update_skill_1()
{
    Battle3203E0Object2* self = (Battle3203E0Object2*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
        self->unk2fb0 = 0;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fb0 =
            (Battle3203E0Object*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2E20, (Battle27BD10Object4*)self->unk60,
                                                           (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2fa4, 0.0f);
        battle_enemy_play_voice((BattleEnemyActor*)self, 0x162E);
        self->unk570++;
        break;
    case 1:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->func_slot20(0xB9, 0.0f, 1, 0);
            self->unk2fb0 =
                (Battle3203E0Object*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2E30, (Battle27BD10Object4*)self->unk60,
                                                               (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2fa4, 0.0f);
            self->unk2fbc = 0.0f;
            self->unk570++;
            self->unk571 = 0;
        }

        break;
    case 2:
        if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < self->unk2fbc)
        {
            if (self->unk571 == 3)
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
                {
                    self->unk2fa4 = -1;
                    self->unk2fa8 = -1;
                    self->unk2fac = -1;
                    self->unk2fb0 = 0;
                }

                Battle3203E0Object* skill_effect = self->unk2fb0;

                if (is_other_object(skill_effect, 0) != 0)
                {
                    skill_effect->unk3a9 = 1;
                    skill_effect->unk360 = 0x3D124925;
                    self->unk2fb0 = 0;
                }

                self->func_slot20(0xBA, 0.0f, 0, 0);
                self->unk570++;
            }
            else
            {
                self->unk2fb0 =
                    (Battle3203E0Object*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2E30, (Battle27BD10Object4*)self->unk60,
                                                                   (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2fa4, 0.0f);
                self->unk571++;
            }
        }

        self->unk2fbc = battle_get_part_frame((BattlePartSet*)self->unk1f0);
        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) <= 90.0f))
        {
            self->func_slot8C(1, 1, 0);
            self->unk570++;
        }

        break;
    case 4:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0xF);
            self->unk6ac = 60.0f;
            self->unk570++;
        }

        break;
    }

    test_attack_hits((Battle2916B0Object4*)self);
}

/** @brief Run the attacks. Only the motion plays. */
void BattleNoblemanActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle320710Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

/**
 * @brief Update the enemy and end the effect of skill 2 in time.
 *
 * After its escape the enemy takes damage equal to its own HP and gives no reward.
 *
 */
void BattleNoblemanActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 8)
        {
            Battle320710Object* target = (Battle320710Object*)money_effect.get();

            if (is_other_object(target, 0) != 0)
            {
                if (money_effect_time <= 0.0f)
                {
                    target->unk1e9 = 1;
                    target->unk1a0 = 0x3D124925;
                    money_effect.object = 0;
                }

                money_effect_time -= g_frame_ticks;
            }

            if (this->state == 0xF && update_escape((Battle291410Object2*)this))
            {
                LibCharacterRecord* record = this->record;

                if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
                {
                    func_001E4D40(record, 1);
                }
                else
                {
                    s32 hp_damage = limit_hp_by_type(record, 0);
                    s32 max_hp = record->encoded_max_hp ^ 0x7DE3F7E3;

                    if (max_hp < hp_damage)
                    {
                        hp_damage = max_hp;
                    }

                    if (hp_damage == 0)
                    {
                        func_001E4D40(record, 1);
                    }

                    if (hp_damage != 0 && (record->encoded_mp ^ 0x7DE3F7E3) != 0)
                    {
                        func_001E4C40(record, -2);
                    }

                    record->encoded_hp = hp_damage ^ 0x7DE3F7E3;
                    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
                }

                withholds_reward = 1;
                battle_actor_set_state((Battle2A0720Object4*)this, 0xFF);
                set_motion(0, 0.0f, 0, 0);
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Fade out the effect of skill 1.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleNoblemanActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = skill_effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.33333334f;
        skill_effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleNoblemanActor::on_model_created()
{
    switch (record->character_id)
    {
    case 40:
        variant = 0;
        break;
    case 0x11E:
        variant = 1;
        break;
    case 0x11F:
        variant = 2;
        break;
    case 0x120:
        variant = 3;
        break;
    case 0x121:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
