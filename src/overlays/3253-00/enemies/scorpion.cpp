#include "overlays/3253-00/enemies/scorpion.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleModelEffect;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

class Battle353110Object;

struct Battle352EF0Object5
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2F4C];
    BattleActor* unk2f90[3];
    s32 unk2f9c;
};

class Battle352EF0Object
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

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every character within 3 meters of the tail node once.
 * @param self Enemy that acts.
 */
void hit_actors_near_scorpion_tail(Battle352EF0Object5* self)
{
    FieldVec4A tail_position;
    FieldVec4A center;
    bool is_new;
    Battle352EF0Object* node = (Battle352EF0Object*)func_004A0B70(self->unk50, D_3E7B80);

    if (node == 0)
    {
        func_115C20(242, D_3E7B90, 0x18A9A, 0, 0, 0, 0);
    }

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    s32 i = 0;
    tail_position.x = node->unk9c;
    tail_position.y = node->unkac;
    tail_position.z = node->unkbc;
    tail_position.w = 1.0f;
    center = tail_position;
    BattleCharacterManager* characters = g_battle->app->characters;

    do
    {
        BattleActor* actor = characters->actors[0];

        if (actor != 0 && actor->is_enemy == 0)
        {
            is_new = 1;

            Battle352EF0Object5* hit_list = self;

            for (s32 i2 = 0; i2 < self->unk2f9c; i2++)
            {
                if (hit_list->unk2f90[i2] == actor)
                {
                    is_new = 0;
                    break;
                }
            }

            if (is_new && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, actor, 300.0f))
            {
                float tail_y = tail_position.y;
                float center_y = center.y;
                bool is_level = 0;

                if (!(tail_y < center_y))
                {
                    if (tail_y + actor->height <= 300.0f + center_y)
                    {
                        is_level = 1;
                    }
                }
                else if (!(tail_y < center_y - 300.0f))
                {
                    is_level = 1;
                }

                if (is_level)
                {
                    battle_apply_attack_hit(self, actor, &center, 1, 0x13, 0, 0x100, 0, 0);
                    self->unk2f90[self->unk2f9c] = actor;
                    self->unk2f9c++;
                }
            }
        }

        i++;
        characters = (BattleCharacterManager*)((u8*)characters + 4);
    } while (i < 0xB);
}

struct Battle353110Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x10];
    Battle353110Object* unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
};

class Battle353110Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xF3];
    s8 unk1df;
};

/**
 * @brief Start the effect and the sound at the tail node, if they are not running yet.
 * @param self Enemy that acts.
 */
void start_scorpion_tail_effect(Battle353110Object3* self)
{
    FieldVec4A scale;
    FieldVec4A position;
    FieldVec4A rotation;

    if (self->unk2fa0 == 0 && g_battle->status->phase <= 4)
    {
        self->unk2fa8 = resident_sound_play_at(g_sound, 0x1B4, self->sound_emitter, 0, 0, 100, 0x5DC);
        Battle353110Object* effect = (Battle353110Object*)new (183, D_3E7B90) BattleModelEffect;

        if (effect != 0)
        {
            LibTransform* node = (LibTransform*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E7B80);

            if (node == 0)
            {
                func_115C20(224, D_3E7B90, 0x18A9A, 0, 0, 0, 0);
            }

            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            position.x = node->transform.m[0][3];
            position.y = node->transform.m[1][3];
            position.z = node->transform.m[2][3];
            position.w = 1.0f;
            lib_matrix_to_quaternion((FieldVec4B*)&rotation, &node->transform);
            effect->unk60 = position;
            effect->unk90 = rotation;
            self->unk2fa4 = 50;
            bool has_failed = 1;
            scale.x = 4.0f;
            scale.y = 4.0f;
            scale.z = 4.0f;
            scale.w = 1.0f;
            effect->unk70 = scale;

            if (effect->func_slot50(battle_get_indexed_entry(&self->effect_records, 0x11), 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->unkd0 = 2;
                    effect->unkd4 = slot;
                }
            }

            if (has_failed)
            {
                if (effect != 0)
                {
                    effect->func_slot08(1);
                }

                effect = 0;
                FlushCache(0);
            }
        }

        self->unk2fa0 = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (211, D_3E7B90) BattleDebugText, D_3E7BA0);
        }
    }
}

/** @brief Run skill 2: start the tail effect, then hit everyone near the tail for 50 frames. */
void BattleScorpionActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        if (this->effect != 0)
        {
            resident_sound_stop(g_sound, effect_sound, 0);
            resident_sound_play_at(g_sound, 0x1B3, sound_emitter, 0, 0, 0x7F, 0x5DC);
            BattleModelEffect* effect = this->effect;
            effect->release();
            this->effect = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 103.0f))
        {
            hit_count = 0;
            start_scorpion_tail_effect((Battle353110Object3*)this);
            action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 153.0f))
        {
            action_step++;
        }

        hit_actors_near_scorpion_tail((Battle352EF0Object5*)this);
        break;
    }

    this->BattleEnemyActor::update_skill_2();
}

/** @brief Run skill 1: play a sound at frame 53. */
void BattleScorpionActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 53.0f))
        {
            resident_sound_play_at(g_sound, 0x1D0, sound_emitter, 0, 0, 0x7F, 0x5DC);
            action_step++;
        }

        break;
    }

    this->BattleEnemyActor::update_skill_1();
}

/**
 * @brief Handle a state change: end the tail effect and its sound.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleScorpionActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (this->effect != 0)
    {
        resident_sound_stop(g_sound, effect_sound, 0);
        resident_sound_play_at(g_sound, 0x1B3, sound_emitter, 0, 0, 0x7F, 0x5DC);
        BattleModelEffect* effect = this->effect;
        effect->release();
        this->effect = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Update the scorpion and keep the tail effect on its node until its time is over. */
void BattleScorpionActor::update()
{
    FieldVec4A position;
    FieldVec4A rotation;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && this->effect != 0)
        {
            s32 ticks_left = effect_time;

            if (ticks_left == 0)
            {
                resident_sound_stop(g_sound, effect_sound, 0);
                resident_sound_play_at(g_sound, 0x1B3, sound_emitter, 0, 0, 0x7F, 0x5DC);
                BattleModelEffect* effect = this->effect;
                effect->release();
                this->effect = 0;
            }
            else
            {
                effect_time = ticks_left - 1;
                BattleModelEffect* effect2 = this->effect;
                LibTransform* node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E7B80);

                if (node == 0)
                {
                    func_115C20(224, D_3E7B90, 0x18A9A, 0, 0, 0, 0);
                }

                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                position.x = node->transform.m[0][3];
                position.y = node->transform.m[1][3];
                position.z = node->transform.m[2][3];
                position.w = 1.0f;
                lib_matrix_to_quaternion((FieldVec4B*)&rotation, &node->transform);
                effect2->position = position;
                effect2->rotation = rotation;
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}
