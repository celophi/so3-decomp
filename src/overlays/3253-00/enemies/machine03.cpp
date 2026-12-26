#include "overlays/3253-00/enemies/machine03.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle3580E0Object;
class Battle358250Object;

extern u8 D_3E5220[];
extern const char D_3E7CE0[];
extern const char D_3E7CC0[];
extern const char D_3E7CA8[];
extern u8 D_3E5230[];
extern u8 D_3E5240[];
extern u8 D_3E5250[];
extern u8 D_3E5260[];

struct Battle3580E0Object3
{
    u8 unk00[0x214];
    Battle3580E0Object* unk214[211];
    u8 unk560[0xA];
    u8 unk561;
    u8 unk56b_old[0x5];
};

class Battle3580E0Object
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

struct Battle3580E0Object4
{
    Battle3580E0Object3* unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle3580E0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle3580E0Particles
{
    Battle3580E0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Make a shock wave on the ground below a joint that also hits the characters.
 * @param self Enemy that acts.
 * @param joint Joint of the machine.
 */
void create_machine03_shock_wave(Battle3580E0Object3* self, s32 joint)
{
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A end_size;
    Battle3580E0Particles particles;
    Battle3580E0Object4 hit_settings;
    Battle3580E0Object* node = self->unk214[joint];

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    position.x = node->unk9c;
    position.y = node->unkac;
    position.z = node->unkbc;
    position.w = 1.0f;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1000.0f;
    particles.layers[0].unk30 = -400.0f;
    particles.layers[0].unk34 = -250.0f;
    particles.layers[0].unk38 = 50.0f;
    particles.layers[0].unk3c = 0;
    particles.layers[0].color = 0x6040FFFF;
    particles.layers[1].unk30 = -400.0f;
    particles.layers[1].unk34 = -250.0f;
    particles.layers[1].unk38 = 0.0f;
    particles.layers[1].unk3c = 0;
    particles.layers[1].color = 0x0040FFFF;
    particles.layers[0].size = size;
    particles.layers[0].end_size = end_size;
    size.x = size.y = 500.0f;
    end_size.x = end_size.y = 1000.0f;
    particles.layers[1].size = size;
    particles.layers[1].end_size = end_size;
    particles.position = position;
    particles.position.y = -15.0f;
    particles.unkb0 = 0x24;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    hit_settings.unk00 = self;
    hit_settings.unk04 = 1;
    hit_settings.unk08 = self->unk561;
    hit_settings.unk0c = 1000.0f;
    Battle32F3B0Object5* wave = (Battle32F3B0Object5*)(s32)battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, (Battle39FAD0Object7*)&hit_settings);

    if (wave != 0)
    {
        wave->unk938 = 1;
    }
}

class Battle358250Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle358250Object3
{
    u8 unk00[0x10];
};

/**
 * @brief Shoot one bullet from the muzzle.
 * @param self Enemy that acts.
 */
void shoot_machine03_bullet(BattleMachine03Actor* self)
{
    FieldVec4A start;
    Battle358250Object3 rotation;
    FieldVec4A local_vector;
    FieldVec4A direction;

    if (g_battle->status->phase <= 4)
    {
        Battle358250Object* node = (Battle358250Object*)self->control_joint3;

        if (node == 0)
        {
            func_115C20(309, D_3E7CA8, 0x18A89, 0, 0, 0, 0);
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        start.x = node->unk9c;
        start.y = node->unkac;
        start.z = node->unkbc;
        start.w = 1.0f;
        clear_vector((LibVector4*)&local_vector);
        local_vector.y = -1.0f;
        vu0_dot_matrix_rows((void*)node->func_slot64(), &local_vector, &direction);
        func_004EA000(&direction);
        clear_vector((LibVector4*)&local_vector);
        func_004E9850(&local_vector, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&local_vector);

        if (shoot_enemy_projectile(self, 0x1B, (Battle27B1F0Object3*)D_3E5260, &start, (Battle27B1F0Object4*)&rotation, 0x11, 0) != 0)
        {
            resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0x3E8);
        }
    }
}

/** @brief Run skill 3: shoot bullets at uneven intervals from frame 145 to 230. */
void BattleMachine03Actor::update_skill_3()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 145.0f))
        {
            action_timer = 0.0f;
            action_step++;
        block_15:;
        }

        break;
    case 1:
        float time_left = action_timer - g_frame_ticks;

        if (time_left <= 0.0f)
        {
            shoot_machine03_bullet(this);
            time_left = 10.0f;
        }
        else if (time_left <= 6.0f)
        {
            if ((battle_random() & 0xFF) <= 0x1F)
            {
                shoot_machine03_bullet(this);
                time_left = 10.0f;
            }
        }

        action_timer = time_left;

        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 230.0f))
        {
            action_step++;
            goto block_15;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 2: make an attack with a second hit window and a sequence of its own. */
void BattleMachine03Actor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 68.0f))
        {
            action_step++;
            this->attack.object = ((BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5250, 4, (Battle27BF90Object7*)&position,
                                                                                    (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                    (Battle27BF90Object9*)&this->attack.slot, 12.0f));

            BattleGeneralAttack* target = this->attack.get();

            if (is_other_object(target, 0) != 0)
            {
                BattleActionTiming* timing = &action_data[action]->timings[1];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                add_attack_window((Battle3C8390Object2*)target, 8, start_time, end_time);
                BattleGeneralAttack* attack2 = this->attack.object;
                start_effect_sequencer(attack2, (void*)battle_get_indexed_entry(&effect_records, 0x1F), 0);
            }

            if (is_same_object(this->attack.get(), 0) != 0)
            {
                battle_show_debug_text(new (221, D_3E7CA8) BattleDebugText, D_3E7CC0);
            }
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 129.0f))
        {
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->hit_interval = 250.0f;
                this->attack.object = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: make an attack whose second hit window always knocks the target down. */
void BattleMachine03Actor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 59.0f))
        {
            action_step++;
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5240, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 12.0f);

            void* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionTiming* timing = &action_data[action]->timings[1];
                s32 start_frame = timing->start_frame;
                float start_time = (float)(u32)start_frame;
                s32 end_frame = timing->end_frame;
                float end_time = (float)(u32)end_frame;
                s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
                set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, 0x20);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, 0xFF);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, window, 15.0f, 25.0f);
                void* attack2 = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)attack2, (void*)battle_get_indexed_entry(&effect_records, 30), 0);
            }

            if (is_same_object(this->attack.get(), 0) != 0)
            {
                battle_show_debug_text(new (176, D_3E7CA8) BattleDebugText, D_3E7CE0);
            }
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 129.0f))
        {
            this->attack.object = 0;
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Attack 0 makes one shock wave, attack 6 makes two. */
void BattleMachine03Actor::update_attack()
{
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
            effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5220, 0, 0, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 36.0f))
            {
                action_step++;
                create_machine03_shock_wave((Battle3580E0Object3*)this, 2);
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5230, 0, 0, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 110.0f))
            {
                action_step++;
                create_machine03_shock_wave((Battle3580E0Object3*)this, 2);
                create_machine03_shock_wave((Battle3580E0Object3*)this, 1);
            }

            break;
        }
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Handle a state change: let the effect or the attack of the old action fade.
 * @param self Enemy whose state changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void handle_machine03_state_change(BattleMachine03Actor* self, s32 new_state, u8 previous_state)
{
    if (previous_state == 5)
    {
        if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->effect.pool, self->effect.slot, self->effect.serial) & 0xFF))
        {
            self->effect.slot = -1;
            self->effect.serial = -1;
            self->effect.pool = -1;
            self->effect.object = 0;
        }

        BattleEffect* effect = self->effect.object;

        if (is_other_object(effect, 0) != 0)
        {
            effect->release();
            self->effect.object = 0;
        }
    }
    else if (previous_state == 0xC)
    {
        if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) & 0xFF))
        {
            self->attack.slot = -1;
            self->attack.serial = -1;
            self->attack.pool = -1;
            self->attack.object = 0;
        }

        BattleGeneralAttack* attack = self->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            attack->is_fading = 1;
            attack->fade_rate = 0.035714287f;
            self->attack.object = 0;
        }
    }
}
