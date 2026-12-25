#include "overlays/3454-00/enemies/executioner02.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_owner.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle344D10Object3;
struct Battle344D10Object6;
struct Battle345080Object7;

extern u8 D_3E1E70[];
extern u8 D_3E1EC0[];
extern u8 D_3E1ED0[];
extern u8 D_3E1EE0[];
extern u8 D_3E1EF0[];

struct Battle344A80Object5
{
    u8 unk00[0x10];
};

/** @brief Run skill 2: attack from a joint every 15 ticks. */
void BattleExecutioner02Actor::update_skill_2()
{
    FieldVec4A joint_position;
    Battle344A80Object5 rotation;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            u32 roll = battle_random();
            s32 voice_id = 0x15D8;

            if ((roll & 0xFF) <= 0x7F)
            {
                voice_id = 0x15D7;
            }

            battle_enemy_play_voice(this, voice_id);
            sound_handles[0] = resident_sound_play_at(g_sound, 0x1EE, sound_emitter, 0, 0, 0x7F, 0);
            action_timer = 0.0f;
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            s32 sound_handle = sound_handles[0];

            if (sound_handle >= 0)
            {
                resident_sound_stop(g_sound, sound_handle, 20);
                sound_handles[0] = -1;
            }

            action_step++;
        }
        else
        {
            float ticks = action_timer - g_frame_ticks;
            action_timer = ticks;

            if (ticks <= 0.0f)
            {
                LibTransform* joint = (LibTransform*)control_joint3;

                if (!joint->matrix_ready)
                {
                    joint->update_transform_matrix();
                }

                joint_position.x = joint->transform.m[0][3];
                joint_position.y = joint->transform.m[1][3];
                joint_position.z = joint->transform.m[2][3];
                joint_position.w = 1.0f;
                lib_matrix_to_quaternion((FieldVec4B*)&rotation, &joint->transform);
                battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1EF0, 4, (Battle27BF90Object7*)&joint_position, (Battle27BF90Object8*)&rotation, 0,
                                           0, 30.0f);
                action_timer = 15.0f;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle344D10Object6
{
    u8 unk00[0x208];
    s32 unk208;
};

struct Battle344D10Object3
{
    s32 unk00;
};

/** @brief Run skill 1: attack, with a sound that follows the enemy. */
void BattleExecutioner02Actor::update_skill_1()
{
    FieldVec4A angles;
    FieldVec4A angles2;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            clear_vector((LibVector4*)&angles);
            clear_vector((LibVector4*)&angles2);
            angles2.w = 1.0f;
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1ED0, 4, (Battle27BF90Object7*)&angles,
                                                                 (Battle27BF90Object8*)&angles2, 0, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                ((Battle344D10Object6*)attack->sound_emitter)->unk208 = (s32)sound_emitter;
                allocate_sound_slots((Battle3B5AC0Object2*)&this->attack.object->unk290, 1);
                s32 sound_handle = resident_sound_play_at(g_sound, 0x1FC, this->attack.object->sound_emitter, 0, 0, 0x7F, 0);
                Battle344D10Object3* attack_sound = (Battle344D10Object3*)this->attack.object->sounds;

                if (attack_sound != 0)
                {
                    attack_sound->unk00 = sound_handle;
                }

                this->attack.object->sound_fade_time = 0x18;
            }

            u32 roll = battle_random();
            s32 voice_id = 0x15D6;

            if ((roll & 0xFF) <= 0x7F)
            {
                voice_id = 0x15D5;
            }

            battle_enemy_play_voice(this, voice_id);
            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            this->attack.object = 0;
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleExecutioner02Actor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle345080Object15
{
    float unk00;
};

struct Battle345080Object2
{
    Battle345080Object15 unk00[1];
};

extern Battle345080Object2 D_3E1E88[];

struct Battle345080Object16
{
    float unk00;
};

struct Battle345080Object3
{
    Battle345080Object16 unk00[1];
};

extern Battle345080Object3 D_3E1E80[];

struct Battle345080Object5
{
    float unk00;
    u8 unk04[0xC];
};

extern Battle345080Object5 D_3E1E84[];

struct Battle345080Object6
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[172];
    s32 unk33c;
    u8 unk340[0x4];
    Battle345080Object7* unk344;
    u8 unk348[0x4];
    s32 unk34c;
    u8 unk350[0x5A];
    s8 unk3aa;
};

struct Battle345080Object7
{
    s32 unk00;
};

struct Battle345080Object11
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

/** @brief Run the attacks: four attacks around the enemy, or a marked place that is struck several times. */
void BattleExecutioner02Actor::update_attack()
{
    void* emitter_rotation;
    s32 i;
    s32 i2;
    BattleActionTiming* timing;
    BattleActionTiming* timing2;
    FieldVec4A forward;
    FieldVec4A rotation;
    FieldVec4A position;
    Battle345080Object11 direction;
    FieldVec4A sine_cosine;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            i = 0;
            emitter_rotation = (void*)((s32)sound_emitter + 0x90);
            rotation = this->rotation;

            while (i < 4)
            {
                s32 entry_offset = i * 0x10;
                float x_offset;
                float z_offset;
                z_offset = *(float*)((u8*)D_3E1E88 + entry_offset);
                x_offset = *(float*)((u8*)D_3E1E80 + entry_offset);
                forward.x = x_offset;
                forward.y = 0.0f;
                forward.z = z_offset;
                forward.w = 0.0f;
                vu0_dot_matrix_rows(emitter_rotation, &forward, &forward);
                const FieldVec4A* origin = (const FieldVec4A*)&this->position.x;
                forward.y = D_3E1E84[i].unk00;
                forward.x += origin->x;
                forward.y += origin->y;
                forward.z += origin->z;
                forward.w = origin->w;
                Battle345080Object6* attack =
                    (Battle345080Object6*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1E70, (s32)4, (Battle27BF90Object7*)&forward,
                                                                          (Battle27BF90Object8*)&rotation, (s32)0, (Battle27BF90Object9*)0, (float)30.0f);

                if (attack != 0)
                {
                    attack->unk3aa = 1;
                    attack->unk33c = func_00473390(attack->unk50, D_3E3860);

                    if (i == 1)
                    {
                        allocate_sound_slots((Battle3B5AC0Object2*)attack->unk290, 1);
                        s32 result = resident_sound_play_at(g_sound, 0x1FB, (ResidentSoundEmitter*)((u32)attack->unk58), 0, 0, 0x7F, 0);
                        Battle345080Object7* attack_sound = attack->unk344;

                        if (attack_sound != 0)
                        {
                            attack_sound->unk00 = result;
                        }

                        attack->unk34c = 0x18;
                    }
                }

                i++;
            }

            action_step++;
            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)this->target->sound_emitter, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(this, &direction, 0.25f);
            aim_position = this->target->position;
            aim_position.y -= 10.0f;
            clear_vector((LibVector4*)&position);
            position.w = 1.0f;
            marker_effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1EC0, (Battle27BD10Object4*)&aim_position,
                                                         (Battle27BD10Object5*)&position, (s32)0, (Battle27BD10Object6*)&marker_effect.slot, (float)0.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, marker_effect.pool, marker_effect.slot, marker_effect.serial) == 0)
            {
                marker_effect.slot = -1;
                marker_effect.serial = -1;
                marker_effect.pool = -1;
                marker_effect.object = 0;
            }

            void* effect = marker_effect.object;

            if (is_other_object(effect, 0) != 0)
            {
                loop_motion_section((BattleActor*)effect, 1, 1, 1, 0);
                sound_handles[0] = resident_sound_play_at(g_sound, 0x232, (ResidentSoundEmitter*)((u32)((s32)sound_emitter)), 0, 0, 80, 0);
            }

            action_step++;
            break;
        case 1:
            timing = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
            {
                sound_handles[1] = resident_sound_play_at(g_sound, 0x1EE, (ResidentSoundEmitter*)((u32)((s32)sound_emitter)), 0, 0, 100, 0);
                action_timer = 0.0f;
                action_step++;
            }

            break;
        case 2:
            timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing2->end_frame))
            {
                marker_effect.object = 0;
                i2 = 0;

                while (i2 < 2)
                {
                    s32 sound_handle = sound_handles[i2];

                    if (sound_handle >= 0)
                    {
                        func_00110920(D_1B65F8, sound_handle, 20);
                        sound_handles[i2] = -1;
                    }

                    i2++;
                }

                action_step++;
            }
            else
            {
                float ticks = action_timer - D_1B6688;
                action_timer = ticks;

                if (ticks <= 0.0f)
                {
                    func_004CC2D0(2.0f * (3.1415927f * battle_random_fraction()), &sine_cosine);
                    sine_cosine.y = 0.0f;
                    sine_cosine.x = 80.0f * sine_cosine.w - 40.0f;
                    sine_cosine.z = 80.0f * sine_cosine.z - 40.0f;
                    sine_cosine.w = 0.0f;
                    sine_cosine.x += aim_position.x;
                    sine_cosine.y += aim_position.y;
                    sine_cosine.z += aim_position.z;
                    sine_cosine.w = aim_position.w;
                    clear_vector((LibVector4*)&angles);
                    angles.w = 1.0f;
                    (s32) battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1EE0, (s32)4, (Battle27BF90Object7*)&sine_cosine,
                                                     (Battle27BF90Object8*)&angles, (s32)0, (Battle27BF90Object9*)0, (float)30.0f);
                    action_timer = 12.0f + (6.0f * battle_random_fraction() - 3.0f);
                }
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack and the marker, and stop the sounds.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleExecutioner02Actor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    BattleEffect* effect = marker_effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        marker_effect.object = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 sound_handle = sound_handles[i];

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 10);
            sound_handles[i] = -1;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleExecutioner02Actor::on_model_created()
{
    switch (record->character_id)
    {
    case 80:
        variant = 0;
        break;
    case 0x1CA:
        variant = 1;
        break;
    case 0x1CB:
        variant = 2;
        break;
    case 460:
        variant = 3;
        break;
    case 0x1CD:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
