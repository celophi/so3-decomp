#include "overlays/3253-00/enemies/iron_golem.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/camera_motion.h"

extern const char D_3E7B30[];

class BattleActor;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;
class BattleIronGolemActor;
struct BattlePartSet;
struct Obj27E060;

extern const float D_3DDFE0[];
extern u8 D_3E5350[];
extern u8 D_3E5360[];

class Battle3525E0Object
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

struct Battle3525E0Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle3525E0Layer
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

struct Battle3525E0Particles
{
    Battle3525E0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Let a limb hit the ground: remember the place and make dust, a sound, two rings and a camera shake.
 * @param self Enemy that acts.
 * @param node_name Name of the node that hits the ground.
 * @param dust_size Size of the dust.
 * @param unused Unused.
 */
void start_iron_golem_impact(BattleIronGolemActor* self, void* node_name, float dust_size, float unused)
{
    FieldVec4A impact;

    Battle3525E0Object* node = (Battle3525E0Object*)func_004A0B70(self->model, node_name);

    if (node == 0)
    {
        func_115C20(214, D_3E7B30, 0x18A9A, 0, 0, 0, 0);
    }

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    impact.x = node->unk9c;
    impact.y = node->unkac;
    impact.z = node->unkbc;
    impact.w = 1.0f;
    battle_sample_ground_height((g_battle->app->stage_holder->stage), &impact, (Battle265660Object3*)&impact.y);
    func_003B7F70((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&impact, 0, dust_size);
    resident_sound_play_at(g_sound, 0x163, (ResidentSoundEmitter*)node, 0, 0, 0x7F, 0);
    FieldVec4A size;
    FieldVec4A end_size;
    Battle3525E0Particles particles;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    particles.layers[0].color = 0xA0FFFFFF;
    particles.layers[0].unk30 = -200.0f;
    particles.layers[0].unk34 = -120.0f;
    particles.layers[0].unk38 = 25.0f;
    particles.layers[0].unk3c = 0;
    size.x = size.y = 400.0f;
    end_size.x = end_size.y = 800.0f;
    particles.layers[1].unk30 = -200.0f;
    particles.layers[1].unk34 = -120.0f;
    particles.layers[1].unk38 = 0.0f;
    particles.layers[1].unk3c = 0;
    particles.layers[1].color = 0x10FFFFFF;
    particles.layers[0].size = size;
    particles.layers[0].end_size = end_size;
    size.x = size.y = 400.0f;
    end_size.x = end_size.y = 400.0f;
    particles.layers[1].size = size;
    particles.layers[1].end_size = end_size;
    particles.position = impact;
    particles.unkb0 = 0x24;
    particles.unkb4 = -1;
    particles.unkb8 = 0;
    particles.unkbc = 0;
    (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
    Battle3525E0Object4 amplitude;
    amplitude.unk00 = 20.0f;
    amplitude.unk08 = 0.0f;
    amplitude.unk04 = 20.0f;
    amplitude.unk0c = 1.0f;
    start_battle_camera_shake_at(g_battle->app->camera, &amplitude, 0, 15.0f, 0.0f);
}

/**
 * @brief Run a smash of the golem: when the fist or foot comes down, hit the ground and everyone near it. Skill 2 hits with both sides and an attack of its
 * own.
 * @param self Enemy that acts.
 */
void update_iron_golem_smash(BattleIronGolemActor* self)
{
    s32 unset_name;
    float unset_size;
    float unset_frame;
    void* node_name = (void*)unset_name;
    float dust_size = unset_size;
    float impact_frame = unset_frame;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        if (self->action == 0x13)
        {
            self->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(self, (Battle27BF90Object6*)D_3E5360, 4,
                                                                                   (Battle27BF90Object7*)&self->position, (Battle27BF90Object8*)&self->rotation,
                                                                                   (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 0.0f);
        }

        self->action_step++;
        break;
    case 1:
        switch (self->action)
        {
        case 0:
            dust_size = 85.0f;
            impact_frame = 35.0f;
            node_name = D_3E7B40;
            break;
        case 6:
            dust_size = 85.0f;
            impact_frame = 75.0f;
            node_name = D_3E7B50;
            break;
        case 0xF:
            dust_size = 120.0f;
            impact_frame = 42.0f;
            node_name = D_3E7B60;
            break;
        case 0x13:
            dust_size = 60.0f;
            node_name = D_3E7B50;
            impact_frame = 47.0f;
            break;
        }

        if (!(battle_get_part_frame(&self->part_set) < impact_frame))
        {
            start_iron_golem_impact(self, node_name, dust_size, 0.0f);

            if (self->action == 0x13)
            {
                start_iron_golem_impact(self, D_3E7B70, dust_size, 0.0f);
                resident_sound_play_at(g_sound, 0x184, self->sound_emitter, 0, 0, 100, 0x800);
            }

            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Run skill 1: three swings, each with a turn to the target and a sound. The attack follows the golem's rotation.
 */
void BattleIronGolemActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5350, 4, (Battle27BF90Object7*)&position,
                                                                  (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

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
            loop_motion_section((BattleActor*)attack, 2, 1, 1, 0);
            loop_motion_section(this, 2, 1, 1, 0);
        }

        action_step++;
        break;
    case 1:
    case 2:
    case 3:
        if (!(battle_get_part_frame(&part_set) < D_3DDFE0[action_step - 1]))
        {
            resident_sound_play_at(g_sound, 0x19E, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 4:
        if (battle_get_part_frame((BattlePartSet*)part_set.parts) < 72.0f)
        {
            action_step = 2;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleIronGolemActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleIronGolemActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x33:
        variant = 0;
        break;
    case 0x156:
        variant = 1;
        break;
    case 0x157:
        variant = 2;
        break;
    case 0x158:
        variant = 3;
        break;
    case 0x159:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
