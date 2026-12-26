#include "overlays/3253-00/enemies/giant_mantis.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"

float func_004E7600(void* object0, void* object1);

struct Battle355400Object2;
struct Battle355400Object5;
struct Obj27E060;
extern u8 D_3E52E0[];
extern u8 D_3E52F0[];
extern float D_3E5300[];

class Battle355400Object10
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x8];
    s32 unk58;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[0x37A];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x8D];
    s32 unk600[30];
    float unk678;
    u8 unk67c[0x574];
    s32 unkbf8[2278];
    u8 unk2f90_old[0x10];
    Battle355400Object5* unk2f90;
    u8 unk2f94[0x10];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle355400Object2* unk2fb0;
};

struct Battle355400Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x38];
    s8 unk3a9;
};

struct Battle355400Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle355400Object4
{
    u8 unk00[0x78];
    Battle355400Object5* unk78[1];
};

struct Battle355400Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
    u8 unkb0[0x470];
    float unk520;
    u8 unk524[0x17C];
    float unk698;
};

struct Battle355400Object9
{
    u8 unk00[0x2];
    u16 unk02;
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

struct Battle355400Layer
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

    Battle355400Layer()
    {
    }
};

struct Battle355400Particles
{
    Battle355400Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Run skill 2: grab an actor that the attack touched, drag it along while hitting it, then throw it away.
 */
void BattleGiantMantisActor::update_skill_2()
{
    Battle355400Object10* self = (Battle355400Object10*)this;
    FieldVec4A pull;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        void* rotation = self->unk90;
        void* position = &self->unk60;
        self->unk2fb0 =
            (Battle355400Object2*)(s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E52F0, (Battle27BD10Object4*)position,
                                                                 (Battle27BD10Object5*)rotation, self->unk50, (Battle27BD10Object6*)&self->unk2fa4, 0.0f);
        self->unk570++;
        break;
    case 1:
        Battle355400Object3* timing = (Battle355400Object3*)(self->unkbf8[self->unk561] + 0x20);

        if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk04)
        {
            Battle355400Object4* characters = (Battle355400Object4*)g_battle->app->characters;
            s32 i = 0;

            while (i < 0xB)
            {
                Battle355400Object5* actor = characters->unk78[i];

                if (actor != 0 && ((BattleActor*)actor)->is_enemy == 0 && self->unk600[i] != 0 && !get_actor_disable_flags((BattleActor*)actor))
                {
                    self->unk2f90 = actor;
                    func_002AFE70((BattleActor*)actor);
                    self->unk570++;
                    self->unk571 = 0;
                    break;
                }

                i++;
            }
        }
        else
        {
            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
            {
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = -1;
                self->unk2fb0 = 0;
            }

            Battle355400Object2* effect = self->unk2fb0;

            if (is_other_object(effect, 0) != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
                self->unk2fb0 = 0;
            }

            self->unk570 = 100;
            self->func_slot28();
        }

        break;
    case 2:
        if (battle_actor_is_down((BattleActor*)self->unk2f90) || is_out_of_battle((const BattleObjectB84*)self->unk2f90))
        {
            self->unk2f90 = 0;
            self->unk570++;
        }

        Battle355400Object5* held_actor = self->unk2f90;

        if (held_actor != 0)
        {
            func_002AFE70((BattleActor*)held_actor);
            battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)self->unk2f90, 0.5f);
            clear_vector((LibVector4*)&pull);
            pull.z = 120.0f;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &pull, &pull);
            const FieldVec4A* position = (const FieldVec4A*)&self->unk60;
            pull.x += position->x;
            pull.y += position->y;
            pull.z += position->z;
            pull.w = position->w;
            subtract_vector(pull, *(FieldVec4A*)&self->unk2f90->unk60);

            if (!(vector_length(&pull) <= 10.0f))
            {
                func_004EA000(&pull);
                scale_vector(pull, 10.0f);
            }

            pull.y = 0.0f;
            self->unk2f90->unka0 = pull;
            float ring_timer = self->unk678;

            if (ring_timer <= 0.0f)
            {
                FieldVec4A size;
                clear_vector((LibVector4*)&size);
                FieldVec4A end_size;
                clear_vector((LibVector4*)&end_size);
                Battle355400Particles particles;
                Battle355400Layer* layer = particles.layers;
                layer->unk30 = -200.0f;
                layer->unk34 = -120.0f;
                layer->unk38 = 50.0f;
                layer->unk3c = 0;
                layer->color = 0x40FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 2000.0f;
                layer->size = size;
                layer->end_size = end_size;
                layer++;
                layer->unk30 = -200.0f;
                layer->unk34 = -120.0f;
                layer->unk38 = 0.0f;
                layer->unk3c = 0;
                layer->color = 0x10FFFFFF;
                size.x = size.y = 500.0f;
                end_size.x = end_size.y = 1500.0f;
                layer->size = size;
                layer->end_size = end_size;
                particles.position = self->unk2f90->unk60;
                particles.position.y = -15.0f;
                particles.unkb0 = 0x24;
                particles.unkb4 = -1;
                particles.unkb8 = 0;
                particles.unkbc = 0;
                Battle32F3B0Object5* wave = (Battle32F3B0Object5*)(s32)battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);

                if (wave != 0)
                {
                    wave->unk938 = 1;
                }

                ring_timer = 20.0f;
            }

            ring_timer -= g_frame_ticks;
            self->unk678 = ring_timer;
            Battle355400Object9* last_timing = (Battle355400Object9*)(self->unkbf8[self->unk561] + 0x30);
            float frame = battle_get_part_frame((BattlePartSet*)self->unk1f0);

            if (!(frame < D_3E5300[self->unk571]))
            {
                FieldVec4A contact;
                FieldVec4A actor_center;
                actor_center = self->unk2f90->unk60;
                float height = self->unk2f90->unk698;
                actor_center.y -= 0.5f * height;
                contact = actor_center;
                contact.x = ((const FieldVec4A*)&self->unk60)->x - contact.x;
                contact.y = ((const FieldVec4A*)&self->unk60)->y - contact.y;
                contact.z = ((const FieldVec4A*)&self->unk60)->z - contact.z;
                contact.w = ((const FieldVec4A*)&self->unk60)->w;
                func_004EA000(&contact);
                scale_vector(contact, self->unk2f90->unk520);
                contact.x += actor_center.x;
                contact.y += actor_center.y;
                contact.z += actor_center.z;
                contact.w = actor_center.w;
                battle_apply_attack_hit(self, self->unk2f90, &contact, 1, self->unk561, 0, 0x100, 0, 0);
                self->unk571++;
            }
            else if (!(frame < (float)(u32)last_timing->unk02))
            {
                FieldVec4A throw_velocity;
                func_004E7600(self->unk90, &throw_velocity);
                throw_velocity.x *= 25.0f;
                throw_velocity.y = -20.0f;
                throw_velocity.z *= 25.0f;
                battle_actor_set_state((Battle2A0720Object4*)self->unk2f90, 6);
                knock_back_actor((Battle2928D0Object2*)self->unk2f90, (Battle2928D0Object3*)&throw_velocity, 1, 1);
                self->unk570++;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unk2fb0 = 0;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run skill 1: make an attack that follows a node and has four hit windows. */
void BattleGiantMantisActor::update_skill_1()
{
    BattleActionTiming* timing;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E52E0, 0, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {

            BattleActionData* action_data = this->action_data[action];
            s32 i = 0;
            attack->hit_interval = (float)(s32)action_data->hit_interval;

            do
            {
                if (i < 0 || i >= 6)
                {
                    timing = 0;
                }
                else
                {
                    timing = action_data->timings;
                }

                add_attack_window((Battle3C8390Object2*)this->attack.object, 4, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
                i++;
                action_data = (BattleActionData*)((u8*)action_data + 8);
            } while (i < 4);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            this->attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleGiantMantisActor::update_special_attack_1()
{
    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack and the effect of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleGiantMantisActor::on_state_change(u8 new_state, u8 previous_state)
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

    if (previous_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
