#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/item_effect.h"
#include "overlays/3253-00/magic/item_effect_list.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle3C0670Object11;
struct Battle3C0670Object12;
struct Battle3C0FB0Object;
struct Battle3C1B60Object11;
struct Battle3C1B60Object12;
struct Battle3C2260Object;
struct Battle3C3010Object10;
struct Battle3C3010Object11;
struct Battle3C3900Object;
struct Battle3C3FC0Object7;
struct Battle3C3FC0Object8;
struct Battle3C46C0Object;
struct Battle3C4E70Object3;
struct Battle3C4E70Object4;
struct Battle3C58C0Object3;
struct Battle3C58C0Object4;

struct Battle28F1D0Object4
{
    BattleActor* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    u8 unk14[0xC];
};

class Battle28F1D0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle28F1D0Object5
{
    BattleActor* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    u8 unk14[0xC];
};

/**
 * @brief Start the counterattack that the factors of an actor give when it is hit.
 *
 * The weaker one returns a quarter of the damage, the stronger one all of it.
 *
 * @param self Actor that was hit.
 * @param attacker Actor to strike back at.
 * @param hp_damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 */
void start_counter_attack(BattleActor* self, s32 attacker, s32 hp_damage, s32 mp_damage)
{
    Battle28F1D0Object4 weak_request;
    FieldVec4A weak_position;
    Battle28F1D0Object5 full_request;
    FieldVec4A full_position;
    Battle28F1D0Object* weak_effect;
    Battle28F1D0Object* full_effect;

    if (g_battle->status->phase <= 4)
    {
        switch (self->choose_counter_attack())
        {
        case 0x1AC:
            weak_request.unk04 = attacker;
            weak_request.unk00 = self;
            weak_position = self->position;
            weak_position.y -= 0.5f * self->height;
            weak_request.unk08 = (s32)&weak_position;
            weak_request.unk0c = hp_damage >> 2;
            weak_request.unk10 = mp_damage >> 2;
            weak_effect = (Battle28F1D0Object*)operator new(0x3C0, 291, D_3E1B20);

            if (weak_effect != 0)
            {
                weak_effect = (Battle28F1D0Object*)func_003BEF60((Battle3C3900Object*)weak_effect);
            }

            if (weak_effect != 0 && start_added_ring_shots((Battle3C3010Object10*)weak_effect, (Battle3C3010Object11*)&weak_request, 8, 1) == 0)
            {
                weak_effect->func_slot10();
                FlushCache(0);
                return;
            }

            break;
        case 0x292:
            full_request.unk04 = attacker;
            full_request.unk00 = self;
            full_position = self->position;
            full_position.y -= 0.5f * self->height;
            full_request.unk0c = hp_damage;
            full_request.unk10 = mp_damage;
            full_request.unk08 = (s32)&full_position;
            full_effect = (Battle28F1D0Object*)operator new(0x3C0, 309, D_3E1B20);

            if (full_effect != 0)
            {
                full_effect = (Battle28F1D0Object*)func_003BEF60((Battle3C3900Object*)full_effect);
            }

            if (full_effect != 0 && start_added_ring_shots((Battle3C3010Object10*)full_effect, (Battle3C3010Object11*)&full_request, 8, 1) == 0)
            {
                full_effect->func_slot10();
                FlushCache(0);
            }

            break;
        }
    }
}

struct Battle28F3A0Object13
{
    BattleActor* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    u8 unk14[0xC];
};

class Battle28F3A0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x238];
    s32 unk23c;
};

class Battle28F3A0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x238];
    s32 unk23c;
};

class Battle28F3A0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x238];
    s32 unk23c;
};

class Battle28F3A0Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x238];
    s32 unk23c;
};

/**
 * @brief Start the added attack that the factors of an actor give after a hit.
 *
 * Most of them pass on a part of the damage. One hits the target again and one hits the attacker itself, both with half of the damage.
 *
 * @param self Actor that made the hit.
 * @param target Actor that was hit.
 * @param position Place of the hit.
 * @param hit_kind Kind of the hit; only 1 adds an attack.
 * @param action Action number of the hit.
 * @param hp_damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void start_added_attack(BattleActor* self, void* target, s32 position, s32 hit_kind, s32 action, s32 hp_damage, s32 mp_damage)
{
    Battle28F3A0Object13 request;
    s32 added_attack;

    if (hit_kind == 1)
    {
        if (hp_damage > 0 || mp_damage > 0)
        {
            if (g_battle->status->phase <= 4 && (added_attack = self->choose_added_attack(), added_attack > 0))
            {
                if ((battle_get_side(self, 0) & 0xFF) != 1 || action <= 0x11)
                {
                    request.unk00 = self;
                    request.unk04 = (s32)target;
                    request.unk08 = position;

                    switch (added_attack)
                    {
                    case 0x179:
                        request.unk0c = hp_damage;
                        request.unk10 = mp_damage;
                        BattleClass170060* effect_179 = new (132, D_3E1B20) BattleClass170060;

                        if (effect_179 != 0)
                        {
                            effect_179->unk23c = action;
                        }

                        if (effect_179 != 0 && start_added_rolling_shot((Battle3C58C0Object3*)effect_179, (Battle3C58C0Object4*)&request) == 0)
                        {
                            effect_179->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x17A:
                        request.unk0c = hp_damage;
                        request.unk10 = mp_damage;
                        Battle28F3A0Object2* effect_17a = (Battle28F3A0Object2*)operator new(0x310, 143, D_3E1B20);

                        if (effect_17a != 0)
                        {
                            effect_17a = (Battle28F3A0Object2*)func_003BFE40((Battle3C46C0Object*)effect_17a);
                        }

                        if (effect_17a != 0)
                        {
                            effect_17a->unk23c = action;
                        }

                        if (effect_17a != 0 && start_added_homing_shots((Battle3C3FC0Object7*)effect_17a, (Battle3C3FC0Object8*)&request, 1) == 0)
                        {
                            effect_17a->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x17B:
                        request.unk0c = hp_damage;
                        request.unk10 = mp_damage;
                        BattleClass170000* effect_17b = new (154, D_3E1B20) BattleClass170000;

                        if (effect_17b != 0)
                        {
                            effect_17b->unk23c = action;
                        }

                        if (effect_17b != 0 && start_added_diving_shot((Battle3C4E70Object3*)effect_17b, (Battle3C4E70Object4*)&request) == 0)
                        {
                            effect_17b->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1A8:
                        request.unk0c = hp_damage >> 3;
                        request.unk10 = mp_damage >> 3;
                        Battle28F3A0Object4* effect_1a8 = (Battle28F3A0Object4*)operator new(0x3D0, 165, D_3E1B20);

                        if (effect_1a8 != 0)
                        {
                            effect_1a8 = (Battle28F3A0Object4*)func_003BEF60((Battle3C3900Object*)effect_1a8);
                        }

                        if (effect_1a8 != 0)
                        {
                            effect_1a8->unk23c = action;
                        }

                        if (effect_1a8 != 0 && start_added_ring_shots((Battle3C3010Object10*)effect_1a8, (Battle3C3010Object11*)&request, 6, 0) == 0)
                        {
                            effect_1a8->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1A9:
                        request.unk0c = hp_damage >> 2;
                        request.unk10 = mp_damage >> 2;
                        Battle28F3A0Object2* effect_1a9 = (Battle28F3A0Object2*)operator new(0x310, 176, D_3E1B20);

                        if (effect_1a9 != 0)
                        {
                            effect_1a9 = (Battle28F3A0Object2*)func_003BFE40((Battle3C46C0Object*)effect_1a9);
                        }

                        if (effect_1a9 != 0)
                        {
                            effect_1a9->unk23c = action;
                        }

                        if (effect_1a9 != 0 && start_added_homing_shots((Battle3C3FC0Object7*)effect_1a9, (Battle3C3FC0Object8*)&request, 3) == 0)
                        {
                            effect_1a9->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1AA:
                        request.unk0c = hp_damage >> 3;
                        request.unk10 = mp_damage >> 3;
                        Battle28F3A0Object6* effect_1aa = (Battle28F3A0Object6*)operator new(0x390, 187, D_3E1B20);

                        if (effect_1aa != 0)
                        {
                            effect_1aa = (Battle28F3A0Object6*)func_003BD850((Battle3C2260Object*)effect_1aa);
                        }

                        if (effect_1aa != 0)
                        {
                            effect_1aa->unk23c = action;
                        }

                        if (effect_1aa != 0 && start_added_scatter_shots((Battle3C1B60Object11*)effect_1aa, (Battle3C1B60Object12*)&request) == 0)
                        {
                            effect_1aa->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1AB:
                        request.unk0c = hp_damage >> 2;
                        request.unk10 = mp_damage >> 2;
                        Battle28F3A0Object7* effect_1ab = (Battle28F3A0Object7*)operator new(0x300, 198, D_3E1B20);

                        if (effect_1ab != 0)
                        {
                            effect_1ab = (Battle28F3A0Object7*)func_003BC4A0((Battle3C0FB0Object*)effect_1ab);
                        }

                        if (effect_1ab != 0)
                        {
                            effect_1ab->unk23c = action;
                        }

                        if (effect_1ab != 0 && start_added_blast_shots((Battle3C0670Object11*)effect_1ab, (Battle3C0670Object12*)&request) == 0)
                        {
                            effect_1ab->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x28E:
                        request.unk0c = hp_damage >> 2;
                        request.unk10 = mp_damage >> 2;
                        Battle28F3A0Object4* effect_28e = (Battle28F3A0Object4*)operator new(0x3D0, 209, D_3E1B20);

                        if (effect_28e != 0)
                        {
                            effect_28e = (Battle28F3A0Object4*)func_003BEF60((Battle3C3900Object*)effect_28e);
                        }

                        if (effect_28e != 0)
                        {
                            effect_28e->unk23c = action;
                        }

                        if (effect_28e != 0 && start_added_ring_shots((Battle3C3010Object10*)effect_28e, (Battle3C3010Object11*)&request, 6, 0) == 0)
                        {
                            effect_28e->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x28F:
                        request.unk0c = hp_damage >> 1;
                        request.unk10 = mp_damage >> 1;
                        Battle28F3A0Object2* effect_28f = (Battle28F3A0Object2*)operator new(0x310, 220, D_3E1B20);

                        if (effect_28f != 0)
                        {
                            effect_28f = (Battle28F3A0Object2*)func_003BFE40((Battle3C46C0Object*)effect_28f);
                        }

                        if (effect_28f != 0)
                        {
                            effect_28f->unk23c = action;
                        }

                        if (effect_28f != 0 && start_added_homing_shots((Battle3C3FC0Object7*)effect_28f, (Battle3C3FC0Object8*)&request, 3) == 0)
                        {
                            effect_28f->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x290:
                        request.unk0c = hp_damage >> 2;
                        request.unk10 = mp_damage >> 2;
                        Battle28F3A0Object6* effect_290 = (Battle28F3A0Object6*)operator new(0x390, 231, D_3E1B20);

                        if (effect_290 != 0)
                        {
                            effect_290 = (Battle28F3A0Object6*)func_003BD850((Battle3C2260Object*)effect_290);
                        }

                        if (effect_290 != 0)
                        {
                            effect_290->unk23c = action;
                        }

                        if (effect_290 != 0 && start_added_scatter_shots((Battle3C1B60Object11*)effect_290, (Battle3C1B60Object12*)&request) == 0)
                        {
                            effect_290->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x291:
                        request.unk0c = hp_damage >> 1;
                        request.unk10 = mp_damage >> 1;
                        Battle28F3A0Object7* effect_291 = (Battle28F3A0Object7*)operator new(0x300, 242, D_3E1B20);

                        if (effect_291 != 0)
                        {
                            effect_291 = (Battle28F3A0Object7*)func_003BC4A0((Battle3C0FB0Object*)effect_291);
                        }

                        if (effect_291 != 0)
                        {
                            effect_291->unk23c = action;
                        }

                        if (effect_291 != 0 && start_added_blast_shots((Battle3C0670Object11*)effect_291, (Battle3C0670Object12*)&request) == 0)
                        {
                            effect_291->func_slot10();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 380:
                        show_item_result(g_battle->app->item_effects, 380, (BattleActor*)target, self, 1, 1);
                        s32 target_hp_damage = hp_damage >> 1;

                        if (hp_damage < 0)
                        {
                            target_hp_damage = (hp_damage + 1) >> 1;
                        }

                        s32 target_mp_damage = mp_damage >> 1;

                        if (mp_damage < 0)
                        {
                            target_mp_damage = (mp_damage + 1) >> 1;
                        }

                        apply_effect_hit(self, (BattleActor*)target, target_hp_damage, target_mp_damage, (FieldVec4A*)((u8*)target + 0x60), (void*)position, 8,
                                         action);
                        break;
                    case 0x17D:
                        show_item_result(g_battle->app->item_effects, 0x17D, self, self, 1, 1);
                        s32 own_hp_damage = hp_damage >> 1;

                        if (hp_damage < 0)
                        {
                            own_hp_damage = (hp_damage + 1) >> 1;
                        }

                        s32 own_mp_damage = mp_damage >> 1;

                        if (mp_damage < 0)
                        {
                            own_mp_damage = (mp_damage + 1) >> 1;
                        }

                        apply_effect_hit(self, self, own_hp_damage, own_mp_damage, (FieldVec4A*)((u8*)target + 0x60), (void*)position, 8, action);
                        break;
                    }
                }
            }
        }
    }
}

struct Battle28FD00Object
{
    u8 unk00[0x57D];
    u8 unk574[1];
};

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; 10 for a deadly weakness.
 */
float get_element_damage_rate(void* self, Battle28FD00Object* target, u32 elements)
{
    u32 state3 = elements;
    u8 value574 = 0;
    s32 state2 = 0;

    do
    {
        if (state3 & 1)
        {
            s32 state = value574 & 0xFF;

            switch (state)
            {
            default:
                if (target->unk574[state2] < state)
                {
                    goto block_5;
                }

                break;
            case 0:
            block_5:
                value574 = target->unk574[state2];
                break;
            }
        }

        state2++;
        state3 >>= 1;
    } while (state2 < 4);

    switch (value574 & 0xFF)
    {
    default:
        return 1.0f;
    case 1:
        return -1.0f;
    case 2:
        return 0.0f;
    case 3:
        return 0.5f;
    case 4:
        return 2.0f;
    case 5:
        return 10.0f;
    }
}

/**
 * @brief Return the side of an actor.
 *
 * Outside a versus battle, or without a viewer, it only tells whether the actor is an enemy.
 *
 * @param self Actor to test.
 * @param viewer Actor whose view counts in a versus battle, or null.
 * @return 0 for the own side, 1 for the opponents.
 */
u8 battle_get_side(BattleActor* self, void* viewer)
{
    return self->is_enemy;

    if (viewer == (void*)self)
    {
        return self->is_enemy;
    }

    if (self->is_enemy == 0)
    {
        return 1;
    }

    return 0;
}
