#include "overlays/3253-00/enemies/necromancer.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"

class BattleActor;
class BattleEffect;

extern const char D_3E7A00[];
extern u8 D_3E5640[];
extern u8 D_3E5658[];
extern u8 D_3E5670[];
extern u8 D_3E5680[];
extern u8 D_3E5698[];
extern u8 D_3E56B0[];
extern u8 D_3E79E8[];

float func_004E7600(void* object0, void* object1);

struct Battle34D010Object4
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x3C];
    u8 unk90[2808];
    BattleActor* unkb88;
};

class Battle34D010Object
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

struct Battle34D010Object3
{
    u8 unk00[0x2B0];
    FieldVec4A unk2b0;
    u8 unk2c0[0xD6];
    s8 unk3a2;
    u8 unk3a3[0x141];
    float unk4e8;
    u8 unk4ec[0xD];
    s8 unk4f9;
};

/**
 * @brief Shoot a magic shot at the target from the necromancer's hand.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param speed Speed of the shot.
 * @param range Distance it flies.
 * @param tail_time Time it keeps its tail, or 0.
 * @return Shot, or 0.
 */
s32 shoot_necromancer_magic(Battle34D010Object4* self, void* records, void* speed, float range, float tail_time)
{
    FieldVec4A start;
    FieldVec4A direction;
    FieldVec4A goal;
    Battle34D010Object* node = (Battle34D010Object*)func_004A0B70(self->unk50, D_3E79E8);

    if (node == 0)
    {
        func_115C20(209, D_3E7A00, 0x18A9A, 0, 0, 0, 0);
    }

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    start.x = node->unk9c;
    start.y = node->unkac;
    start.z = node->unkbc;
    start.w = 1.0f;
    BattleActor* opponent = self->unkb88;
    goal = opponent->position;
    goal.y -= 0.5f * opponent->height;
    func_004E7600(self->unk90, &direction);
    turn_direction_by_yaw_pitch(&start, &goal, (Battle3AE190Object*)&direction, 30.0f, 30.0f);
    Battle34D010Object3* flight = (Battle34D010Object3*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)records, range,
                                                                                   (Battle27B490Object7*)&start, 0, (const FieldVec4A*)speed, 0);

    if (flight != 0)
    {
        if (tail_time != 0.0f)
        {
            flight->unk4e8 = tail_time;
            flight->unk4f9 = 1;
        }

        flight->unk2b0 = direction;
        flight->unk3a2 = 0;
    }
}

/**
 * @brief Run a normal attack. Attacks 0 and 6 show a charge effect and shoot a magic shot when the hit window opens.
 */
void BattleNecromancerActor::update_attack()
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
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5658, (Battle27BD10Object4*)&position,
                                                                     (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                action_step++;
                shoot_necromancer_magic((Battle34D010Object4*)this, D_3E5640, D_3E5670, 700.0f, 20.0f);
            }

            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                effect.object = 0;
            }

            break;
        }
    }

    u8 action2 = this->action;

    if (action2 == 6)
    {
        switch (action_step)
        {
        case 0:
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5698, (Battle27BD10Object4*)&position,
                                                                     (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action2]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
            {
                action_step++;
                s32 flight = shoot_necromancer_magic((Battle34D010Object4*)this, D_3E5680, D_3E56B0, 700.0f, 20.0f);

                if (flight != 0)
                {
                    set_hit_flash((Battle3B4160Object*)((void*)(flight + 0x290)), 6, 0);
                }
            }

            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                effect.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the effect of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleNecromancerActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 5)
    {
        BattleEffect* effect = this->effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            this->effect.object = 0;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleNecromancerActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x2B:
        variant = 0;
        break;
    case 0x12A:
        variant = 1;
        break;
    case 0x12B:
        variant = 2;
        break;
    case 300:
        variant = 3;
        break;
    case 0x12D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
