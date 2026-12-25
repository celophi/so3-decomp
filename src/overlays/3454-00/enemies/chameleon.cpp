#include "overlays/3454-00/enemies/chameleon.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Run skill 4: play one motion to its end. */
void BattleChameleonActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xED, 0.0f, 0, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run skill 3: play a chain of motions with a random branch while turning away from the target. */
void BattleChameleonActor::update_skill_3()
{
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    s32 is_finished = battle_part_is_finished(&part_set) != 0;

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (is_finished != 0)
        {
            set_motion(0xE9, 0.0f, 0, 0);
            action_step++;
        }

        break;
    case 2:
        if (is_finished != 0)
        {
            if (resident_next_random_word() & 1)
            {
                set_motion(0xEA, 0.0f, 0, 0);
                action_counter2 = 1;
            }

            action_step++;
        }

        break;
    case 3:
        if (is_finished != 0)
        {
            set_motion(action_counter2 != 0 ? 0xEC : 0xEB, 0.0f, 0, 0);
            action_step++;
        }

        break;
    default:
        if (is_finished != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }

    BattleActor* opponent = this->target;

    if (opponent != 0)
    {
        direction.x = position.x - opponent->position.x;
        direction.y = position.y - opponent->position.y;
        direction.z = position.z - opponent->position.z;
        direction.w = position.w;
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        battle_actor_turn_to(this, &direction, 0.16666667f);
    }
}

/** @brief Run skill 2: make an attack that follows a node of its own model. */
void BattleChameleonActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1B50, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

extern u8 D_3E1B40[];

struct Battle34D940Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle34D940Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleChameleonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 1: breathe on the characters while the hit window is open. */
void BattleChameleonActor::update_skill_1()
{
    Battle34D940Object5 settings;
    Battle34D940Object3* end_timing;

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

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            s32 node = (s32)control_joint3;

            if (node != 0)
            {
                end_timing = (Battle34D940Object3*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x20), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x1F);
                settings.unk12c = 0x12;
                settings.unk128 = 1;
                settings.unk124 = this;
                this->breath = battle_create_breath(this, &settings, node, 2, 1, 180.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)end_timing, 0x23));
                }
            }

            action_step++;
        }

        break;
    case 1:
        end_timing = (Battle34D940Object3*)((s32)action_data[action] + 0x20);
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = end_timing->unk04;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: make an attack that follows a node of its own model. */
void BattleChameleonActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1B40, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Handle a state change: stop the breath and the attack, and plan an idle skill or a time of near invisibility when HP is low.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleChameleonActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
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

    if (g_battle->status->phase == 4)
    {
        float hp_rate = (float)character_hp(record) / (float)character_max_hp(record);

        if (hp_rate < 0.4f && idle_skill_delay <= 0.0f && resident_random_fraction() < 0.2f)
        {
            wants_idle_skill = 1;
        }

        if (new_state == 6 && hp_rate <= 0.2f && target_opacity == 1.0f)
        {
            target_opacity = 0.1f;
            hidden_time = 300.0f;

            if (brief_invincibility_timer < 300.0f)
            {
                brief_invincibility_timer = 300.0f;
                unk546_bits.overrides_silent_hit = 0;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

/**
 * @brief Update the chameleon: start the planned skill, and move its opacity to the goal. It cannot be hit while the opacity changes.
 */
void BattleChameleonActor::update()
{
    FieldVec4A color;
    s32 next_action;
    float next_opacity;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase <= 8)
            {
                if (phase == 4 && wants_idle_skill != 0 && this->state == 0)
                {
                    wants_idle_skill = 0;
                    idle_skill_delay = 800.0f;
                    battle_actor_set_state((Battle2A0720Object4*)this, 0xC);

                    if (resident_next_random_word() & 1)
                    {
                        next_action = 20;
                    }
                    else
                    {
                        next_action = 0x15;
                    }

                    set_action(next_action & 0xFF);
                }

                float time_left = idle_skill_delay;

                if (!(time_left <= 0.0f))
                {
                    idle_skill_delay = time_left - g_frame_ticks;
                }

                float opacity = this->opacity;
                float opacity_goal = target_opacity;

                if (opacity != opacity_goal)
                {
                    next_opacity = ee_abs(opacity_goal - opacity);

                    if (next_opacity < 0.01f)
                    {
                        next_opacity = opacity_goal;
                    }
                    else if (opacity_goal < opacity)
                    {
                        next_opacity = opacity - 0.01f;
                    }
                    else
                    {
                        next_opacity = opacity;
                        next_opacity += 0.01f;
                    }

                    color.x = 1.0f;
                    color.y = 1.0f;
                    color.z = 1.0f;
                    color.w = next_opacity;
                    battle_effect_body_set_color((Battle270810Object6*)this, (const FieldVec4A*)(void*)((u32)&color));
                    this->opacity = next_opacity;

                    if (brief_invincibility_timer < 2.0f)
                    {
                        brief_invincibility_timer = 2.0f;
                        unk546_bits.overrides_silent_hit = 0;
                    }
                }

                float hidden_time_left = hidden_time;

                if (!(hidden_time_left <= 0.0f))
                {
                    hidden_time_left -= g_frame_ticks;

                    if (hidden_time_left <= 0.0f)
                    {
                        target_opacity = 1.0f;
                    }

                    hidden_time = hidden_time_left;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleChameleonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x22:
        variant = 0;
        break;
    case 0x106:
        variant = 1;
        break;
    case 0x107:
        variant = 2;
        break;
    case 0x108:
        variant = 3;
        break;
    case 0x109:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
