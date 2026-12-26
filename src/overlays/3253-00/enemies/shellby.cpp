#include "overlays/3253-00/enemies/shellby.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/system/battle_setup.h"

extern u8 D_3E52D0[];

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
            (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E52D0, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                     (s32)model, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        void* effect = (void*)(s32)this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x1B), 0);
        }

        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            this->effect.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

extern u8 D_3E52C0[];
extern const char D_3E7C40[];
extern const char D_3E7C28[];

struct Battle356000Object2 : public BattleEnemyActor
{
    BattleBreathObject* unk2f90;
};

struct Battle356000Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle356000Object2* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x3C];
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run skill 1: breathe on the characters. The breath repeats at least twice, then stops with a chance of 75 percent each time.
 */
void BattleShellbyActor::update_skill_1()
{
    void* records;
    s32 node;
    s32 marker;
    Battle356000Object3 settings;
    Battle356000Object2* self = (Battle356000Object2*)this;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = self->unk2f90;

        if (target != 0)
        {
            target->stop();
            self->unk2f90 = 0;
        }

        set_motion_hold((BattlePartSet*)self->part_set.parts, 0);
        resume_motion((BattlePartSet*)self->part_set.parts);
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        battle_enemy_play_voice(self, 0x10FC);
        self->action_step++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->part_set.parts, (float*)&marker))
        {
            self->action_step++;
            set_motion_hold((BattlePartSet*)self->part_set.parts, 1);
            node = (s32)self->control_joint3;
            records = &((BattleEnemyActor*)self)->effect_records;

            if (node == 0)
            {
                func_115C20(148, D_3E7C28, 0x18A89, 0, 0, 0, 0);
            }

            memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x17), 0x160);
            settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x16);
            settings.unk12c = 0x12;
            settings.unk128 = 1;
            settings.unk124 = self;
            self->unk2f90 = battle_create_breath(self, &settings, node, 1, 1, 300.0f);

            if (self->unk2f90 != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)self->unk2f90, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1A));
            }

            if (self->unk2f90 == 0)
            {
                battle_show_debug_text(new (166, D_3E7C28) BattleDebugText, D_3E7C40);
            }
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)self->part_set.parts) != 0)
        {
            self->action_counter2++;
            bool repeats = 1;

            if (self->action_counter2 >= 3)
            {
                if ((battle_random() & 0xFF) <= 0xBF)
                {
                    BattleBreathObject* breath = self->unk2f90;

                    if (breath != 0)
                    {
                        breath->stop();
                        self->unk2f90 = 0;
                    }

                    set_motion_hold((BattlePartSet*)self->part_set.parts, 0);
                    repeats = 0;
                    self->action_step++;
                }
            }

            if (repeats)
            {
                battle_set_part_frame((BattlePartSet*)self->part_set.parts, 67.0f);
            }

            resume_motion((BattlePartSet*)self->part_set.parts);
        }

        break;
    }

    battle_enemy_update_action(self);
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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E52C0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 20.0f);
        action_step++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            attack.object = 0;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle356340Object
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
};

/**
 * @brief Handle a state change: stop the breath and let the effect and the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleShellbyActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xC)
    {
        Battle356340Object* breath = this->breath;

        if (breath != 0)
        {
            breath->func_slot28();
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

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
