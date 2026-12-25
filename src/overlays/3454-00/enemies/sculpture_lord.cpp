#include "overlays/3454-00/enemies/sculpture_lord.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"

class BattleEffect;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle27BD10Object3;
struct Battle27BD10Object4;
struct Battle27BD10Object5;
struct Battle27BD10Object6;
struct Battle27BF90Object6;
struct Battle27BF90Object7;
struct Battle27BF90Object8;
struct Battle27BF90Object9;
class Battle2928D0Object2;
struct Battle2928D0Object3;
struct Battle3AE190Object;
struct Battle3C8350Object;
struct Battle3C8390Object2;
struct IndexedRecordTableOwnertext_003C1A40;

extern u8 D_3E3800[];
extern u8 D_3E3810[];
extern u8 D_3E3820[];
extern u8 D_3E3830[];
extern u8 D_3E3840[];
extern u8 D_3E3850[];

float func_004CCBE0(void* object0, void* object1);

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00473940(void* object0, const char* name);

void battle_set_part_frame(BattlePartSet* object, float value);

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00100AC0(u32 value0, s32 value1);

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00473940(void* object0, const char* name);

struct Battle2F13A0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

void battle_set_part_frame(BattlePartSet* object, float value);

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00100AC0(u32 value0, s32 value1);

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00473940(void* object0, const char* name);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void battle_set_part_frame(BattlePartSet* object, float value);

void battle_set_part_frame(BattlePartSet* object, float value);

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Tear down the actor. It has nothing of its own to free. */
BattleSculptureLordActor::~BattleSculptureLordActor()
{
}

/**
 * @brief Run the second skill: show an effect around the body, play a sound at frame 60 and start an attack where the
 *        target stands at frame 150.
 */
void BattleSculptureLordActor::update_skill_2()
{
    switch (action_step)
    {
    case 0:
        effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3840, (Battle27BD10Object4*)&position,
                                                                 (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 60.0f))
        {
            skill_sounds[0] = resident_sound_play_at(g_sound, 0x1EE, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 150.0f))
        {
            s32 skill_sound = skill_sounds[0];

            if (skill_sound >= 0)
            {
                resident_sound_stop(g_sound, skill_sound, 0);
                skill_sounds[0] = -1;
            }

            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3850, 4, (Battle27BF90Object7*)&target->position, (Battle27BF90Object8*)&rotation, 0, 0,
                                       0.0f);
            resident_sound_play_at(g_sound, 0x1F0, target->sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

float func_004CE4C0(void* object0, const void* object1);

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the first skill: rush at the place where the target stood while the attack stays active. In three of four
 *        cases another rush to a random place on the field follows.
 */
void BattleSculptureLordActor::update_skill_1()
{
    s32 marker;
    FieldVec4A direction2;
    FieldVec4A angles;
    FieldVec4A velocity;

    switch (action_step)
    {
    case 0:
        u8* direction = (u8*)&rotation;
        u8* position = (u8*)&this->position;
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3830, 4, (Battle27BF90Object7*)position,
                                                             (Battle27BF90Object8*)direction, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 25.0f);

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
            attack->hit_emitter_index = 2;
            attack->unk374 = 50.0f;
        }

        action_step++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)part_set.parts, 1);
            action_step++;
            dash_goal = this->target->position;
            skill_sounds[1] = resident_sound_play_at(g_sound, 0x202, (ResidentSoundEmitter*)((u32)sound_emitter), 0, 0, 0x7F, 0);
            action_timer = 0.0f;
        }

        break;
    case 2:
        float timer = action_timer;

        if (timer < 25.0f)
        {
            float time = timer + D_1B6688;
            action_timer = time;

            if (!(time < 25.0f))
            {
                skill_sounds[2] = resident_sound_play_at(g_sound, 0x1BC, (ResidentSoundEmitter*)((u32)sound_emitter), 0, 0, 0x7F, 0);
            }
        }

        func_004CCBE0(&rotation, &direction2);
        turn_direction_by_yaw_pitch(&this->position, &dash_goal, (Battle3AE190Object*)&direction2, 0.05235988f, 0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction2, 0.0f);
        func_004CE4C0(&rotation, (const void*)&angles);
        vu0_scale_xyz(&velocity, &direction2, 10.0f);
        knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);

        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);

            if ((battle_random() & 0xFF) > 0x40)
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, 29.0f);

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
                    battle_set_part_frame(&attack2->part_set, 29.0f);
                    set_attack_windows_enabled((Battle3C8350Object*)this->attack.object, 1);
                }

                BattleStage* field = g_battle->app->stage_holder->stage;
                float min_x = field->unk1b4;
                float min_z = field->unk1bc;
                float width = field->unk1b8 - min_x;
                float depth = field->unk1c0 - min_z;
                dash_goal.x = min_x + 0.1f * width + 0.85f * width * battle_random_fraction();
                dash_goal.z = min_z + 0.1f * depth + 0.85f * depth * battle_random_fraction();
            }
            else
            {
                set_motion_hold((BattlePartSet*)part_set.parts, 0);
                s32 skill_sound = skill_sounds[1];

                if (skill_sound >= 0)
                {
                    func_00110920(D_1B65F8, skill_sound, 0);
                    skill_sounds[1] = -1;
                }

                s32 skill_sound2 = skill_sounds[2];

                if (skill_sound2 >= 0)
                {
                    func_00110920(D_1B65F8, skill_sound2, 60);
                    skill_sounds[2] = -1;
                }

                action_step++;
            }

            resume_motion((BattlePartSet*)part_set.parts);
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack: start the attack and its sound at frame 70. */
void BattleSculptureLordActor::update_special_attack_1()
{
    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 70.0f))
        {
            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E3820, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)&rotation, 0, 0, 60.0f);
            resident_sound_play_at(g_sound, 440, control_joint3, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the heavy attack for the middle distance: one attack whose shape follows a node of its model, with sounds
 *        at frame 70.
 * @param self Enemy that acts.
 */
void update_sculpture_lord_middle_heavy_attack(BattleSculptureLordActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->attack.object =
            ((BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E3810, 4, (Battle27BF90Object7*)&self->position,
                                                              (Battle27BF90Object8*)&self->rotation, 0, (Battle27BF90Object9*)&self->attack.slot, 22.0f));

        BattleGeneralAttack* attack = self->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 70.0f))
        {
            resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0xBB8);
            resident_sound_play_at(g_sound, 0x211, self->sound_emitter, 0, 0, 0x7F, 0xBB8);
            self->action_step++;
        }

        break;
    }
}

/**
 * @brief Run the heavy attack for the close distance: one attack with four hit windows and a sound for each blow.
 * @param self Enemy that acts.
 */
void update_sculpture_lord_close_heavy_attack(BattleSculptureLordActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->attack.object = ((BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E3800, 0, (Battle27BF90Object7*)&self->position,
                                                                                (Battle27BF90Object8*)&self->rotation, (s32)self->model,
                                                                                (Battle27BF90Object9*)&self->attack.slot, 0.0f));

        BattleGeneralAttack* attack = self->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->hit_interval = 20.0f;
            s32 window = add_attack_window((Battle3C8390Object2*)self->attack.object, 4, 65.0f, 81.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)self->attack.object, 8, 102.0f, 116.0f);
            s32 window3 = add_attack_window((Battle3C8390Object2*)self->attack.object, 4, 142.0f, 154.0f);
            s32 window4 = add_attack_window((Battle3C8390Object2*)self->attack.object, 8, 142.0f, 154.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window, 0x185);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window2, 0x185);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window3, 0x187);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window4, 0x187);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window3, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window3, 50.0f, 30.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window4, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)self->attack.object, window4, 50.0f, 30.0f);
        }

        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 65.0f))
        {
            resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 102.0f))
        {
            resident_sound_play_at(g_sound, 0x209, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
            return;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 142.0f))
        {
            resident_sound_play_at(g_sound, 0x20C, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
        }

        break;
    }
}

/** @brief Run the current attack. The two heavy attacks have their own steps, all others use the common ones. */
void BattleSculptureLordActor::update_attack()
{
    switch (action)
    {
    case 6:
        update_sculpture_lord_close_heavy_attack(this);
        break;
    case 7:
        update_sculpture_lord_middle_heavy_attack(this);
        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Fade the attack and the effect out and stop the three sounds when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleSculptureLordActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        s32 skill_sound = skill_sounds[i];

        if (skill_sound >= 0)
        {
            if (i != 2)
            {
                resident_sound_stop(g_sound, skill_sound, 0);
            }
            else
            {
                resident_sound_stop(g_sound, skill_sound, 60);
            }

            skill_sounds[i] = -1;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Create the actor with no attack and no effect. */
BattleSculptureLordActor::BattleSculptureLordActor()
{
    attack.slot = -1;
    attack.serial = -1;
    attack.pool = -1;
    attack.object = 0;
    effect.slot = -1;
    effect.serial = -1;
    effect.pool = -1;
    effect.object = 0;
    attack.object = 0;
    effect.object = 0;
    skill_sounds[0] = -1;
    skill_sounds[1] = -1;
    skill_sounds[2] = -1;
}
