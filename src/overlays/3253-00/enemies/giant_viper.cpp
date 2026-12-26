#include "overlays/3253-00/enemies/giant_viper.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"

class Battle328B00Object3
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

/** @brief Run skill 2: an attack that follows a node of the model. */
void BattleGiantViperActor::update_skill_2()
{
    FieldVec4A joint_position;

    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            action_step++;

            if ((Battle328B00Object3*)this->attack_node != 0)
            {
                attack.object = ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6300, 4, 0, (Battle27BF90Object8*)&rotation,
                                                                                  (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f));
            }
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 35.0f))
        {
            this->sound_handle = resident_sound_play_at(g_sound, 0x1C9, (ResidentSoundEmitter*)(Battle328B00Object3*)this->attack_node, 0, 0, 90, -0xBB8);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 72.0f))
        {
            s32 sound_handle = this->sound_handle;

            if (sound_handle >= 0)
            {
                resident_sound_stop(g_sound, sound_handle, 0);
                this->sound_handle = -1;
            }
        }

        if (battle_part_is_finished(&part_set))
        {
            attack.object = 0;
        }

        break;
    }

    if (is_other_object(attack.get(), 0) != 0)
    {
        LibTransform* attack_node = (LibTransform*)this->attack_node;

        if (!attack_node->matrix_ready)
        {
            attack_node->update_transform_matrix();
        }

        Battle328B00Object3* attack_node2 = (Battle328B00Object3*)this->attack_node;
        joint_position.x = attack_node2->unk9c;
        joint_position.y = attack_node2->unkac;
        joint_position.z = attack_node2->unkbc;
        joint_position.w = 1.0f;
        joint_position.y += 135.0f;
        (attack.object)->position = joint_position;
    }

    battle_enemy_update_action(this);
}

struct Battle328DA0Object4
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleGiantViperActor* unk124;
    u8 unk128[0x38];
};

/** @brief Run skill 1: breathe. */
void BattleGiantViperActor::update_skill_1()
{
    Battle328DA0Object4 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            if (breath_node != 0)
            {
                BattleIndexedData* records = &effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x18), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, 0x17);
                settings.unk124 = this;
                this->breath = battle_create_breath(this, &settings, breath_node, 2, 1, 50.0f);
            }

            action_step++;
        }

        break;
    case 1:
        s32 timing2 = action_data[action]->timings[1].end_frame;
        float ticks = action_timer + g_frame_ticks;

        if (!(ticks < (float)(u32)timing2))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        action_timer = ticks;
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack. */
void BattleGiantViperActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        attack.object = 0;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        unk2fb0 = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x1B));
        store_model_direction(this);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E62F0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief End the breath, fade out the attack and stop the sound.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleGiantViperActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state;

    if (old_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (old_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
        void* sequencer = (void*)unk2fb0;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 0);
            unk2fb0 = 0;
        }
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

extern u8 D_3E58A0[];
extern u8 D_3E7510[];

/** @brief Pick the variant from the character number and find the nodes of the attack and the breath. */
void BattleGiantViperActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x20:
        variant = 0;
        break;
    case 250:
        variant = 1;
        break;
    case 0xFB:
        variant = 2;
        break;
    case 0xFC:
        variant = 3;
        break;
    case 0xFD:
        variant = 4;
        break;
    }

    attack_node = lib_find_named_entry((LibEntryManager*)model, (char*)D_3E58A0);

    if (attack_node == 0)
    {
        func_115C20(88, D_3E7500, 0x18A9A, 0, 0, 0, 0);
    }

    breath_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7510);

    if (breath_node == 0)
    {
        func_115C20(91, D_3E7500, 0x18A9A, 0, 0, 0, 0);
    }

    find_model_joints((Battle2A1390Object4*)this);
}
