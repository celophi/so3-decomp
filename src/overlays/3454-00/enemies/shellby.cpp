#include "overlays/3454-00/enemies/shellby.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Run skill 2: show an effect with its own sequence until the motion ends. */
void BattleShellbyActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        this->effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object =
            (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E17E0, &position, &rotation,
                                                     (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        void* effect = (void*)(s32)this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x1B), 0);
        }

        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            this->effect.object = 0;
        }

        break;
    }

    enemy_update_action();
}

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattleMotionPlayer;

extern u8 D_3E17D0[];

struct Battle356000Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleShellbyActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x3C];
};

/**
 * @brief Run skill 1: breathe on the characters. The breath repeats at least twice, then stops with a chance of 75 percent each time.
 */
void BattleShellbyActor::update_skill_1()
{
    void* records;
    s32 node;
    s32 marker;
    Battle356000Object3 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = (BattleBreathObject*)this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        motion_player.set_hold(0);
        motion_player.resume();
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        enemy_play_voice(0x159F);
        action_step++;
        break;
    case 1:
        if (motion_player.get_marker((float*)&marker))
        {
            action_step++;
            motion_player.set_hold(1);
            node = (s32)control_joint3;
            records = &effect_records;
            memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x17), 0x160);
            settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x16);
            settings.unk12c = 0x12;
            settings.unk128 = 1;
            settings.unk124 = this;
            this->breath = (BattleBreathObject*)battle_create_breath(this, &settings, node, 1, 1, 300.0f);

            if ((BattleBreathObject*)this->breath != 0)
            {
                this->breath->start_breath_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1A));
            }
        }

        break;
    case 2:
        if (motion_player.is_held() != 0)
        {
            action_counter2++;
            bool repeats = 1;

            if (action_counter2 >= 3)
            {
                if ((battle_random() & 0xFF) <= 0xBF)
                {
                    BattleBreathObject* breath = (BattleBreathObject*)this->breath;

                    if (breath != 0)
                    {
                        breath->stop();
                        this->breath = 0;
                    }

                    motion_player.set_hold(0);
                    repeats = 0;
                    action_step++;
                }
            }

            if (repeats)
            {
                motion_player.set_frame(67.0f);
            }

            motion_player.resume();
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run the special attack: make an attack that lasts until the motion ends. */
void BattleShellbyActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        attack.object =
            (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E17D0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

/**
 * @brief Handle a state change: stop the breath and let the effect and the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleShellbyActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            this->effect.object = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}
