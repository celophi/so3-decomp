#include "overlays/3253-00/enemies/dire_wolf.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"

/** @brief Run skill 2: darken, charge at the target and brighten again. The enemy cannot be hit meanwhile. */
void BattleDireWolfActor::update_skill_2()
{
    FieldVec4A color;
    FieldVec4A direction;
    FieldVec4A color2;
    s32 step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->action_timer = 1.0f;
        action_step++;
        break;
    case 1:
        float action_timer = this->action_timer;
        action_timer -= 0.05f;

        if (action_timer <= 0.0f)
        {
            action_timer = 0.0f;
            play_emitter_sound(sound_emitter, 0x1D3, 0x7F, -0xBB8);
            action_value = 0.0f;
            action_step++;
        }

        color.w = this->scale.w;
        color.x = action_timer;
        color.y = action_timer;
        color.z = action_timer;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        this->action_timer = action_timer;
        break;
    case 2:
        float ticks = action_value + D_1B66B4;
        action_value = ticks;

        if (!(ticks < 60.0f))
        {
            action_step++;
        }
        else
        {
            direction.x = 0.0f;
            direction.y = 0.0f;
            float ticks2 = ticks;
            ticks2 -= 30.0f;
            direction.w = 0.0f;
            float brightness = ticks2 * ticks2;
            brightness /= -30.0f;
            brightness += 30.0f;
            direction.z = brightness;
            vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &direction, &direction);
            velocity = direction;
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)target->sound_emitter, &direction);
            direction.y = 0.0f;
            battle_actor_turn_to(this, &direction, 0.3f);
        }

        break;
    case 3:
        float action_timer2 = this->action_timer;
        action_timer2 += 0.05f;

        if (!(action_timer2 < 1.0f))
        {
            action_timer2 = 1.0f;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        color2.w = this->scale.w;
        color2.x = action_timer2;
        color2.y = action_timer2;
        color2.z = action_timer2;
        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        this->action_timer = action_timer2;
        break;
    }

    step = action_step;

    if (step > 0 && step <= 3 && invincibility_timer < 10.0f)
    {
        invincibility_timer = 10.0f;
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle329610Object4;
struct Battle329610Object7;
struct Battle3C9480Object4;

extern u8 D_3E62D0[];
extern u8 D_3E62E0[];

struct Battle329610Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDireWolfActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle329610Object7
{
    u8 unk00[0xB88];
    s8 unkb88;
};

struct Battle329610Object4
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
};

/** @brief Run skill 1: breathe in random colors. */
void BattleDireWolfActor::update_skill_1()
{
    Battle329610Object6 settings;
    FieldVec4A random_color;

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
        loop_motion_section(this, 2, 1, 1, 0);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            BattleIndexedData* records = &effect_records;
            action_step++;
            LibTransform* joint = (LibTransform*)control_joint3;

            if (joint == 0)
            {
                func_115C20(334, D_3E7518, 0x18A89, 0, 0, 0, 0);
            }

            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x1B), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x13);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;
            this->breath = battle_create_breath(this, &settings, (s32)joint, 2, 1, 180.0f);

            if (this->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry(records, 0x1C));
                ((Battle329610Object7*)this->breath->model)->unkb88 = 3;
            }

            if (this->breath == 0)
            {
                battle_show_debug_text(new (355, D_3E7518) BattleDebugText, D_3E7530);
            }
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing2->end_frame))
        {
            action_step++;
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }
        }

        if (this->breath != 0)
        {
            for (s32 i = 0; i < 3; i++)
            {
                if (battle_random() % 100 < 50)
                {
                    *(s32*)((u8*)&random_color + i * 4) = 0;
                }
                else
                {
                    *(float*)((u8*)&random_color + i * 4) = 255.0f;
                }
            }

            Battle329610Object4* breath_emitter = (Battle329610Object4*)this->breath->grid;
            breath_emitter->unk90 = random_color;
            breath_emitter->unka0 = random_color;
            breath_emitter->unkb0 = random_color;
            breath_emitter->unk90.w = 1.0f / random_color.w;
            breath_emitter->unkb0.w = 1.0f / (random_color.w - random_color.w);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: fade out, attack the place where the target stood and fade in. */
void BattleDireWolfActor::update_special_attack_1()
{
    FieldVec4A color;
    FieldVec4A color2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->action_timer = 1.0f;
        attack_position = this->target->position;
        action_step++;
        break;
    case 1:
        float action_timer = this->action_timer;
        action_timer -= 0.05f;

        if (action_timer <= 0.0f)
        {
            action_timer = 0.0f;
            BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack(
                this, (Battle27BF90Object6*)D_3E62D0, 4, (Battle27BF90Object7*)&attack_position, (Battle27BF90Object8*)&rotation, 0, 0, 30.0f);

            if (attack != 0)
            {
                resident_sound_play_at(g_sound, 462, attack->sound_emitter, 0, 0, 100, 0x7D0);
            }

            action_value = 0.0f;
            action_step++;
        }

        color.w = this->scale.w;
        color.x = action_timer;
        color.y = action_timer;
        color.z = action_timer;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        this->action_timer = action_timer;
        break;
    case 2:
        float ticks = action_value + g_frame_ticks;
        action_value = ticks;

        if (!(ticks < 40.0f))
        {
            action_step++;
        }

        break;
    case 3:
        float action_timer2 = this->action_timer;
        action_timer2 += 0.05f;

        if (!(action_timer2 < 1.0f))
        {
            action_timer2 = 1.0f;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        color2.w = this->scale.w;
        color2.x = action_timer2;
        color2.y = action_timer2;
        color2.z = action_timer2;
        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        this->action_timer = action_timer2;
        break;
    }

    u8 step = action_step;

    if (step > 0 && step <= 3 && invincibility_timer < 10.0f)
    {
        invincibility_timer = 10.0f;
    }
}

/** @brief Run the attacks: a chain of bites, or an attack with an effect at the mouth. */
void BattleDireWolfActor::update_attack()
{
    FieldVec4A forward;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        mouth_effect.object = 0;
        action_step = 100;
    }

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            unk542_bits.has_experience_bonus = 1;

            if (battle_part_is_finished(&part_set))
            {
                set_motion(0x29, 0.0f, 0, 0);
                unk542_bits.has_experience_bonus = 0;
                action_step++;
            }

            break;
        case 1:
            bool has_hit = false;

            for (s32 i = 0; i < 11; i++)
            {
                if ((&hit_counts)[i] != 0)
                {
                    has_hit = true;
                    break;
                }
            }

            if (has_hit & 0xFF || battle_part_is_finished(&part_set))
            {
                set_motion(0x2A, 0.0f, 0, 0);
                unk542_bits.has_experience_bonus = 1;
                action_step++;
            }

            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = 17.0f;
            forward.w = 0.0f;
            void* node = sound_emitter;
            vu0_dot_matrix_rows((void*)((s32)node + 0x90), &forward, &forward);
            velocity = forward;
            break;
        case 2:
            if (battle_part_is_finished(&part_set))
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
                action_step++;
            }

            break;
        }

        test_attack_hits((Battle2916B0Object4*)this);
        return;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)target->sound_emitter, &direction);
            direction.y = 0.0f;
            battle_actor_turn_to(this, &direction, 0.5f);
            clear_vector((LibVector4*)&position);
            clear_vector((LibVector4*)&rotation);
            rotation.w = 1.0f;
            mouth_effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E62E0, (Battle27BD10Object4*)&position,
                                                         (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&mouth_effect.slot, -1.0f);
            BattleEffect* effect = mouth_effect.get();

            if (is_other_object(effect, 0) != 0)
            {
                LibTransform* joint = (LibTransform*)control_joint3;
                ((LibTransform*)effect->sound_emitter)->parent_transform = joint;
                resident_sound_play_at(g_sound, 0x1D6, (ResidentSoundEmitter*)joint, 0, 0, 0x7F, 0);
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing2->end_frame))
        {
            BattleEffect* effect2 = mouth_effect.get();

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->release();
                mouth_effect.object = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief End the breath and the effect, and restore the color.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleDireWolfActor::on_state_change(u8 new_state, u8 previous_state)
{
    FieldVec4A color;
    FieldVec4A color2;
    s32 old_state = previous_state;

    if (old_state == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
    }

    if (old_state == 0xD)
    {
        color2.x = 1.0f;
        color2.y = 1.0f;
        color2.z = 1.0f;
        color2.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
    }

    BattleEffect* effect = mouth_effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->release();
        mouth_effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleDireWolfActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x1C:
        variant = 0;
        break;
    case 230:
        variant = 1;
        break;
    case 0xE7:
        variant = 2;
        break;
    case 0xE8:
        variant = 3;
        break;
    case 0xE9:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
