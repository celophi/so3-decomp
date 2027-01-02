#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/BtlItemEffect.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

/**
 * @brief Start the counterattack that the factors of an actor give when it is hit.
 *
 * The weaker one returns a quarter of the damage, the stronger one all of it.
 *
 * @param attacker Actor to strike back at.
 * @param hp_damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 */
void BattleActor::start_counter_attack(BattleActor* attacker, s32 hp_damage, s32 mp_damage)
{
    BattleAddedAttackSettings weak_request;
    FieldVec4A weak_position;
    BattleAddedAttackSettings full_request;
    FieldVec4A full_position;
    BattleItemLightBall* weak_effect;
    BattleItemLightBall* full_effect;

    if (g_battle->status->phase <= 4)
    {
        switch (choose_counter_attack())
        {
        case 0x1AC:
            weak_request.target = attacker;
            weak_request.attacker = this;
            weak_position = position;
            weak_position.y -= 0.5f * height;
            weak_request.position = &weak_position;
            weak_request.hp_damage = hp_damage >> 2;
            weak_request.mp_damage = mp_damage >> 2;
            weak_effect = new (0) BattleItemLightBall;

            if (weak_effect != 0 && weak_effect->start(&weak_request, 8, 1) == 0)
            {
                weak_effect->destroy();
                FlushCache(0);
                return;
            }

            break;
        case 0x292:
            full_request.target = attacker;
            full_request.attacker = this;
            full_position = position;
            full_position.y -= 0.5f * height;
            full_request.hp_damage = hp_damage;
            full_request.mp_damage = mp_damage;
            full_request.position = &full_position;
            full_effect = new (0) BattleItemLightBall;

            if (full_effect != 0 && full_effect->start(&full_request, 8, 1) == 0)
            {
                full_effect->destroy();
                FlushCache(0);
            }

            break;
        }
    }
}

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
void BattleActor::start_added_attack(BattleActor* target, const FieldVec4A* position, s32 hit_kind, s32 action, s32 hp_damage, s32 mp_damage)
{
    BattleAddedAttackSettings request;
    s32 added_attack;

    if (hit_kind == 1)
    {
        if (hp_damage > 0 || mp_damage > 0)
        {
            if (g_battle->status->phase <= 4 && (added_attack = choose_added_attack(), added_attack > 0))
            {
                if ((battle_get_side(this, 0) & 0xFF) != 1 || action <= 0x11)
                {
                    request.attacker = this;
                    request.target = target;
                    request.position = position;

                    switch (added_attack)
                    {
                    case 0x179:
                        request.hp_damage = hp_damage;
                        request.mp_damage = mp_damage;
                        BattleItemStar* effect_179 = new (0) BattleItemStar;

                        if (effect_179 != 0)
                        {
                            effect_179->source_attack_number = action;
                        }

                        if (effect_179 != 0 && effect_179->start(&request) == 0)
                        {
                            effect_179->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x17A:
                        request.hp_damage = hp_damage;
                        request.mp_damage = mp_damage;
                        BattleItemFire* effect_17a = new (0) BattleItemFire;

                        if (effect_17a != 0)
                        {
                            effect_17a->source_attack_number = action;
                        }

                        if (effect_17a != 0 && effect_17a->start(&request, 1) == 0)
                        {
                            effect_17a->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x17B:
                        request.hp_damage = hp_damage;
                        request.mp_damage = mp_damage;
                        BattleItemShockWave* effect_17b = new (0) BattleItemShockWave;

                        if (effect_17b != 0)
                        {
                            effect_17b->source_attack_number = action;
                        }

                        if (effect_17b != 0 && effect_17b->start(&request) == 0)
                        {
                            effect_17b->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1A8:
                        request.hp_damage = hp_damage >> 3;
                        request.mp_damage = mp_damage >> 3;
                        BattleItemLightBall* effect_1a8 = new (0) BattleItemLightBall;

                        if (effect_1a8 != 0)
                        {
                            effect_1a8->source_attack_number = action;
                        }

                        if (effect_1a8 != 0 && effect_1a8->start(&request, 6, 0) == 0)
                        {
                            effect_1a8->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1A9:
                        request.hp_damage = hp_damage >> 2;
                        request.mp_damage = mp_damage >> 2;
                        BattleItemFire* effect_1a9 = new (0) BattleItemFire;

                        if (effect_1a9 != 0)
                        {
                            effect_1a9->source_attack_number = action;
                        }

                        if (effect_1a9 != 0 && effect_1a9->start(&request, 3) == 0)
                        {
                            effect_1a9->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1AA:
                        request.hp_damage = hp_damage >> 3;
                        request.mp_damage = mp_damage >> 3;
                        BattleItemThunder* effect_1aa = new (0) BattleItemThunder;

                        if (effect_1aa != 0)
                        {
                            effect_1aa->source_attack_number = action;
                        }

                        if (effect_1aa != 0 && effect_1aa->start(&request) == 0)
                        {
                            effect_1aa->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x1AB:
                        request.hp_damage = hp_damage >> 2;
                        request.mp_damage = mp_damage >> 2;
                        BattleItemIceBullet* effect_1ab = new (0) BattleItemIceBullet;

                        if (effect_1ab != 0)
                        {
                            effect_1ab->source_attack_number = action;
                        }

                        if (effect_1ab != 0 && effect_1ab->start(&request) == 0)
                        {
                            effect_1ab->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x28E:
                        request.hp_damage = hp_damage >> 2;
                        request.mp_damage = mp_damage >> 2;
                        BattleItemLightBall* effect_28e = new (0) BattleItemLightBall;

                        if (effect_28e != 0)
                        {
                            effect_28e->source_attack_number = action;
                        }

                        if (effect_28e != 0 && effect_28e->start(&request, 6, 0) == 0)
                        {
                            effect_28e->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x28F:
                        request.hp_damage = hp_damage >> 1;
                        request.mp_damage = mp_damage >> 1;
                        BattleItemFire* effect_28f = new (0) BattleItemFire;

                        if (effect_28f != 0)
                        {
                            effect_28f->source_attack_number = action;
                        }

                        if (effect_28f != 0 && effect_28f->start(&request, 3) == 0)
                        {
                            effect_28f->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x290:
                        request.hp_damage = hp_damage >> 2;
                        request.mp_damage = mp_damage >> 2;
                        BattleItemThunder* effect_290 = new (0) BattleItemThunder;

                        if (effect_290 != 0)
                        {
                            effect_290->source_attack_number = action;
                        }

                        if (effect_290 != 0 && effect_290->start(&request) == 0)
                        {
                            effect_290->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x291:
                        request.hp_damage = hp_damage >> 1;
                        request.mp_damage = mp_damage >> 1;
                        BattleItemIceBullet* effect_291 = new (0) BattleItemIceBullet;

                        if (effect_291 != 0)
                        {
                            effect_291->source_attack_number = action;
                        }

                        if (effect_291 != 0 && effect_291->start(&request) == 0)
                        {
                            effect_291->destroy();
                            FlushCache(0);
                            return;
                        }

                        break;
                    case 0x17C:
                        g_battle->app->item_effects->show_item_result(0x17C, (BattleActor*)target, this, 1, 1);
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

                        ::apply_effect_hit(this, (BattleActor*)target, target_hp_damage, target_mp_damage, &target->position, (void*)position, ELEMENT_WIND,
                                           action);
                        break;
                    case 0x17D:
                        g_battle->app->item_effects->show_item_result(0x17D, this, this, 1, 1);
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

                        ::apply_effect_hit(this, this, own_hp_damage, own_mp_damage, &target->position, (void*)position, ELEMENT_WIND, action);
                        break;
                    }
                }
            }
        }
    }
}

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; DEADLY_ELEMENT_RATE for a deadly weakness.
 */
float get_element_damage_rate(void* self, BattleActor* target, u32 elements)
{
    u32 state3 = elements;
    u8 value574 = 0;
    s32 state2 = 0;

    do
    {
        if (state3 & 1)
        {
            s32 state = value574 & 0xFF;

            if (state == 0 || target->elemental_responses[state2] < state)
            {
                value574 = target->elemental_responses[state2];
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
    if (g_battle->flags.is_versus == 0 || viewer == 0)
    {
        return self->is_enemy;
    }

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
