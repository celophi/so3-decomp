#include "overlays/3454-00/enemies/bogle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/system/character_records.h"

class Battle343750Object3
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle343750Object9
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/** @brief Run the long attack, with the files for the kind of the enemy. */
void BattleBogleActor::update_attack()
{
    void* attack_files;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (can_fight != 0)
    {
        u8 action = this->action;

        if (action == 6)
        {
            switch (action_step)
            {
            case 0:
                BattleActionTiming* timing = (BattleActionTiming*)((u8*)action_data[action] + 0x28);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
                {
                    FieldVec4A joint_position = position;

                    switch (kind)
                    {
                    case 0:
                        Battle343750Object3* weapon_joint = this->weapon_joint;

                        if (weapon_joint != 0)
                        {
                            if (weapon_joint->unk61 == 0)
                            {
                                weapon_joint->func_slot60();
                            }

                            joint_position.x = weapon_joint->unk9c;
                            joint_position.y = weapon_joint->unkac;
                            joint_position.z = weapon_joint->unkbc;
                            joint_position.w = 1.0f;
                            joint_position.y = ((Battle343750Object9*)g_battle->app->stage_holder->stage)->func_slot38((s32)&joint_position, 0) - 10.0f;
                        }

                        attack_files = D_3E1F00;
                        break;
                    case 1:
                        attack_files = D_3E1F10;
                        break;
                    case 2:
                        attack_files = D_3E1F20;
                        break;
                    }

                    this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(
                        this, (Battle27BF90Object6*)attack_files, 4, (Battle27BF90Object7*)&joint_position, (Battle27BF90Object8*)&rotation, (s32)model,
                        (Battle27BF90Object9*)&this->attack.slot, 0.0f);

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
                    {
                        this->attack.slot = -1;
                        this->attack.serial = -1;
                        this->attack.pool = -1;
                        this->attack.object = 0;
                    }

                    BattleGeneralAttack* attack = this->attack.object;

                    if (is_other_object(attack, 0) != 0 && can_fight != 0 && kind == 2)
                    {
                        attack->shape_follows_node = 1;
                        attack->shape_node = (void*)func_00473390(attack->model, D_3E3860);
                    }

                    action_step++;
                }

                break;
            default:
                if (battle_part_is_finished((BattlePartSet*)part_set.parts))
                {
                    this->attack.object = 0;
                }

                break;
            }
        }
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Start a motion. The idle motion is sometimes replaced with a variation.
 * @param self Enemy.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void set_bogle_motion(BattleBogleActor* self, s32 motion, bool blend_frames, s32 is_looping, float keeps_time)
{
    bool has_replaced = 0;

    switch (motion)
    {
    case 0:
        if (self->can_fight == 0 && self->kind == 1 && self->is_idle_variation == 0 && func_0010C8E0() <= 0.2f)
        {
            motion = 0x12;
            blend_frames = 0;
            has_replaced = 1;
        }

        break;
    case 3:
    case 4:
    case 2:
        if (self->state == 0xF)
        {
            motion = 0xE8;
            blend_frames = 1;
        }

        break;
    }

    set_actor_motion(self, motion, keeps_time, blend_frames, is_looping);
    self->is_idle_variation = has_replaced;
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleBogleActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
    is_idle_variation = 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** @brief Update the enemy. A weak kind says a line and flees when it has less than 10 percent HP. */
void BattleBogleActor::update()
{
    s32 message_id;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (is_idle_variation != 0 && battle_part_is_finished((BattlePartSet*)part_set.parts))
            {
                set_motion(0, 0.0f, 1, 0);
            }

            if (g_battle->status->phase == 4)
            {
                switch (this->state)
                {
                case 0:
                    if (can_fight == 0)
                    {
                        if ((float)character_hp(this->record) / (float)character_max_hp(this->record) < 0.1f)
                        {
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xF);
                            escape_delay = 100.0f + battle_random_below(100.0f);

                            switch (kind)
                            {
                            case 0:
                                message_id = 0xB9;
                                break;
                            case 1:
                                message_id = 0xBA;
                                break;
                            case 2:
                                message_id = 0xBB;
                                break;
                            default:
                                message_id = 0xB9;
                                break;
                            }

                            show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, this, message_id, 1);
                        }
                    }

                    break;
                case 0xF:
                    if (update_escape((Battle291410Object2*)this))
                    {
                        LibCharacterRecord* record = this->record;

                        if ((s32)record->hp_checksum !=
                            ((s32)record->checksum_salt ^ ((s32)record->encoded_hp ^ (s32)record->encoded_base_hp + (s32)record->encoded_max_hp)))
                        {
                            func_001E4D40(record, 1);
                        }
                        else
                        {
                            s32 damage = limit_hp_by_type(record, 0);
                            s32 max_hp = (s32)record->encoded_max_hp ^ 0x7DE3F7E3;

                            if (max_hp < damage)
                            {
                                damage = max_hp;
                            }

                            if (damage == 0)
                            {
                                func_001E4D40(record, 1);
                            }

                            if (damage != 0 && ((s32)record->encoded_mp ^ 0x7DE3F7E3) != 0)
                            {
                                func_001E4C40(record, -2);
                            }

                            record->encoded_hp = damage ^ 0x7DE3F7E3;
                            record->hp_checksum =
                                (s32)record->checksum_salt ^ ((s32)record->encoded_hp ^ (s32)record->encoded_base_hp + (s32)record->encoded_max_hp);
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

/** @brief Pick the kind and the variant from the character number. */
void BattleBogleActor::on_model_created()
{
    s16 character_id = record->character_id;
    can_fight = 0;

    switch (character_id)
    {
    case 0xF:
    case 0x5D:
    case 0x5F:
        can_fight = 1;
    case 0x5C:
    case 0x5E:
    case 0x60:
        variant = 0;
        break;
    case 0x9E:
    case 0xA6:
    case 0xAE:
        can_fight = 1;
    case 0xA2:
    case 170:
    case 0xB2:
        variant = 1;
        break;
    case 0x9F:
    case 0xA7:
    case 0xAF:
        can_fight = 1;
    case 0xA3:
    case 0xAB:
    case 0xB3:
        variant = 2;
        break;
    case 160:
    case 0xA8:
    case 0xB0:
        can_fight = 1;
    case 0xA4:
    case 0xAC:
    case 180:
        variant = 3;
        break;
    case 0xA1:
    case 0xA9:
    case 0xB1:
        can_fight = 1;
    case 0xA5:
    case 0xAD:
    case 0xB5:
        variant = 4;
        break;
    }

    switch (character_id)
    {
    case 0xF:
    case 0x9E:
    case 0x9F:
    case 160:
    case 0xA1:
    case 0x5C:
    case 0xA2:
    case 0xA3:
    case 0xA4:
    case 0xA5:
        kind = 0;
        break;
    case 0x5D:
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0x5E:
    case 170:
    case 0xAB:
    case 0xAC:
    case 0xAD:
        kind = 1;
        break;
    case 0x5F:
    case 0xAE:
    case 0xAF:
    case 0xB0:
    case 0xB1:
    case 0x60:
    case 0xB2:
    case 0xB3:
    case 180:
    case 0xB5:
        kind = 2;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
