#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/skills/blade_reactor.h"
#include "overlays/3454-00/skills/ethereal_blast.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/strayer_void.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/tutorial/battle_tutorial_script.h"

/**
 * @brief Remember whom an attack of Fayt has hit. The high light attack keeps those actors in the air afterwards.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void BattleFaytActor::record_fayt_damage_dealt(void* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    if ((s32)target == (s32)this->target)
    {
        has_hit_target = 1;
    }

    if (action == 3 && is_ignored == 0 && (hp_damage > 0 || mp_damage > 0) && action_step == 1)
    {
        hit_actors[action_counter2] = target;
        action_counter2++;
    }

    record_failed_player_hit((BattleActor*)target, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/**
 * @brief Pick the motion for movement. The approach to the long heavy attack has its own two motions.
 * @return Whether the movement needs its default motion.
 */
bool BattleFaytActor::update_fayt_movement_motion()
{
    if (state == 1 && next_state == 5 && action == 8)
    {
        switch (movement_step)
        {
        case 0:
            set_motion(0x69, 0.0f, 0, 0);
            movement_step++;
            break;
        case 1:
            if (battle_part_is_finished(&part_set))
            {
                set_motion(0x6A, 0.0f, 1, 0);
                movement_step++;
            }

            break;
        default:
            if (brief_invincibility_timer < 4.0f)
            {
                brief_invincibility_timer = 4.0f;
                has_dodge_invincibility = 0;
            }

            break;
        }

        return 0;
    }

    return update_actor_movement_motion((Battle2A0C90Object5*)this);
}

/**
 * @brief Give off enchantment particles at a position while the enchantment with ability 0x21 is active.
 * @param context Where the particles appear.
 */
void BattleFaytActor::func_slot30(void* context)
{
    u8* self = (u8*)this;

    if (self[0xCD1] != 0)
    {
        if (self[0xCDF] == 0x21)
        {
            emit_enchant_particles((Battle2B3100Object3*)self, context);
        }
    }
}

/** @brief Update the ability Fayt is using, unless the player cancels it into another one. */
void BattleFaytActor::update_ability()
{
    if (can_cancel != 0 && check_ability_cancel((Battle278710Object4*)this, 0))
    {
        void* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            ((BattleTutorial*)tutorial)->show_tutorial_action_message(1);
        }

        return;
    }

    switch (ability)
    {
    case 0x25:
    case 0x22:
    case 0x21:
    case 30:
        update_enchant_weapon((Battle2B3610Object4*)this);
        return;
    case 0x1F:
        update_blade_reactor();
        return;
    case 0x20:
        update_sidestep_attack((Battle2B17D0Object3*)this);
        return;
    case 0x23:
        update_ethereal_blast_skill((Battle2B60B0Object4*)this);
        return;
    case 0x24:
        func_002B1DD0();
        return;
    case 0x26:
        update_strayer_void_skill((Battle2B6A60Object8*)this);
        return;
    case 0x27:
        update_swordless_attack();
    default:
        return;
    }
}

struct FieldByte570
{
    u8 unk00[0x570];
    u8 value;
};

/** @brief Forget which targets the attack has hit, and start the attack over at its first step. */
void BattleFaytActor::clear_attack_hits()
{
    FieldByte570* self = (FieldByte570*)this;
    clear_actor_attack_hits();
    self->value = 0;
}

struct Battle2B3D50Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[16];
    FieldVec4A unka0;
    u8 unkb0[0x140];
    u8 unk1f0[832];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x12];
    u8 was_strengthened : 1;
    u8 has_petrify_tint : 1;
    u8 has_poison_tint : 1;
    u8 has_freeze_tint : 1;
    u8 slows_in_air : 1;
    u8 is_ready : 1;
    u8 touches_ground : 1;
    u8 ignores_gravity : 1;
    u8 unk545[0x2B];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x144];
    u8 unkcd0;
};

/**
 * @brief Update the attack in which Fayt jumps toward his target and dives down on it. An ability button can cancel it.
 * @param self Fayt.
 */
void update_fayt_jump_attack(Battle2B3D50Object2* self)
{
    s32 marker;
    s32 marker2;
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A velocity;

    if (self->unkcd0 != 0 && check_ability_cancel((Battle278710Object4*)self, 0))
    {
        void* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            ((BattleTutorial*)tutorial)->show_tutorial_action_message(1);
        }

        return;
    }

    switch (self->unk570)
    {
    case 0:
        ((BattleFaytActor*)self)->end_enchant_weapon();
        self->unk570++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            self->unk570++;
            position = self->unk60;
            Battle2B2050Object* body_node = (Battle2B2050Object*)self->unkb88->body_joint;

            if (body_node->unk61 == 0)
            {
                body_node->func_slot60();
            }

            target_position.x = body_node->unk9c;
            target_position.y = body_node->unkac;
            target_position.z = body_node->unkbc;
            target_position.w = 1.0f;
            float height = position.y - target_position.y;
            height = ee_abs(height);
            float lift = 0.025f * height;
            lift = ee_max(lift, 7.0f);
            lift = ee_min(lift, 14.0f);
            target_position.y = position.y;
            float reach = 0.01f * vector_distance(&position, &target_position);
            reach = ee_min(reach, 2.5f);
            func_004CCBE0(self->unk90, &velocity);
            float push = 10.0f * reach;
            velocity.x *= push;
            velocity.y = -2.5f * lift;
            velocity.z *= push;
            velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
            ((BattleActor*)self)->set_fall_motion_speed();
            set_motion_hold((BattlePartSet*)self->unk1f0, 1);
        }

        break;
    case 2:
        if (!(self->unka0.y < -3.0f))
        {
            clear_vector((LibVector4*)&self->unka0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 17.0f);
            set_motion_hold((BattlePartSet*)self->unk1f0, 0);
            resume_motion((BattlePartSet*)self->unk1f0);
            self->unk570++;
            ((BattleActor*)self)->battle_actor_turn_to_actor(self->unkb88, 0.2f);
            return;
        }

        break;
    case 3:
        self->unka0.y = 0.0f;

        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker2))
        {
            self->unka0.y = 1.0f;
            self->unk570++;
            set_motion_hold((BattlePartSet*)self->unk1f0, 1);
            return;
        }

        break;
    case 4:
        if (self->unk530 != 0 || self->unk531 != 0 || self->touches_ground != 0)
        {
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 71.0f);
            set_motion_hold((BattlePartSet*)self->unk1f0, 0);
            resume_motion((BattlePartSet*)self->unk1f0);
            self->unk570++;
        }

        break;
    }
}

struct Battle2B40C0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleFaytActor* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle2B40C0Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Update the heavy attack against a target high above. It can go on with a light attack while the target stays up there.
 * @return Nonzero if another action was started.
 */
u8 BattleFaytActor::update_high_heavy_attack()
{
    Battle2B40C0Object4 records;
    Battle2B40C0Object5 settings;
    FieldVec4A position;
    FieldVec4A target_position;

    switch (action_step)
    {
    case 0:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)g_battle->app->characters->files[battle_slot]);
        settings.unk00 = (s32)&records;
        settings.unk04 = 30;
        settings.unk08 = 0x20;
        settings.unk0c = 0x1F;
        settings.unk10 = (s32)&this->position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 20.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E05D0);
            add_attack_window((Battle3C8390Object2*)attack, 4, 15.0f, 24.0f);
            attack_effect.pool = settings.unk3a;
            attack_effect.slot = settings.unk38;
            attack_effect.serial = settings.unk3c;
        }

        attack_effect.object = attack;
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 24.0f))
        {
            attack_effect.object = 0;
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 50.0f))
        {
            action_step++;
        }

        break;
    default:
        if (action_counter2 == 0 && check_chain_input(0, 0, 1) != 0)
        {
            action_counter2 = 1;
        }

        if (battle_part_is_finished((BattlePartSet*)((void*)part_set.parts)))
        {
            if (action_counter2 != 0)
            {
                position = this->position;
                target_position = target->position;

                if (!(position.y - target_position.y < 150.0f))
                {
                    action_step = 0;
                    action_counter2 = 0;
                    action_counter3 = 0;
                    action_counter4 = 0;
                    action = 0;

                    if (func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, 0) != 0)
                    {
                        battle_actor_turn_to_actor((BattleActor*)((void*)target), (float)0.1f);
                        func_002709E0(0, 0);
                        continues_high_attack = 1;
                        return 1;
                    }
                }
            }

            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle2B4380Object2
{
    s32 unk00;
    float unk04;
    s32 unk08;
    float unk0c;
    u8 unk10[0xC];
};

/**
 * @brief Update the heavy attack from a distance: jump, come down and go on with a light or heavy attack if the button was pressed.
 * @return Nonzero if another action was started.
 */
u8 BattleFaytActor::update_long_heavy_attack()
{
    s32 marker;
    Battle2B4380Object2 velocity;
    FieldVec4A position;
    FieldVec4A target_position;
    u8 next_action;
    get_motion_marker((BattlePartSet*)((void*)&part_set), (float*)((void*)&marker));
    float frame = battle_get_part_frame((BattlePartSet*)((void*)&part_set));

    switch (action_step)
    {
    case 0:
        if (!(frame < 37.0f))
        {
            velocity.unk04 = -16.0f;
            velocity.unk0c = 1.0f;
            velocity.unk00 = 0;
            velocity.unk08 = 0;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            set_fall_motion_speed();
            motion_speed = 33.0f / (25.0f * reaction_motion_speed);
            set_motion_hold((BattlePartSet*)((void*)&part_set), (u8)1);
            action_step++;
        }

        break;
    case 1:
        this->velocity.y += 0.35f;

        if (!(this->velocity.y < -3.0f))
        {
            this->velocity.y += 6.0f;
            motion_speed = 10.0f / (25.0f * reaction_motion_speed);
            set_motion_hold((BattlePartSet*)((void*)&part_set), (u8)1);
            resume_motion((BattlePartSet*)((void*)&part_set));
            battle_set_part_frame((BattlePartSet*)((void*)&part_set), (float)71.0f);
            action_step++;
        }
        else if (is_on_ground != 0 || is_blocked != 0 || touches_ground != 0)
        {
            battle_set_part_frame((BattlePartSet*)((void*)&part_set), (float)81.0f);
            set_motion_hold((BattlePartSet*)((void*)&part_set), (u8)0);
            resume_motion((BattlePartSet*)((void*)&part_set));
            action_step += 2;
        }

        break;
    case 2:
        this->velocity.y += 0.35f;

        if (is_on_ground != 0 || is_blocked != 0 || touches_ground != 0)
        {
            battle_set_part_frame((BattlePartSet*)((void*)&part_set), (float)81.0f);
            set_motion_hold((BattlePartSet*)((void*)&part_set), (u8)0);
            resume_motion((BattlePartSet*)((void*)&part_set));
            action_step++;
        }

        break;
    default:
        if (action_counter2 == 0)
        {
            if (func_003AC860() != 0)
            {
                if (((BattlePlayerActor*)((void*)this))->check_chain_input(-6, (s32)0, (s32)2) != 0)
                {
                    action_counter2 = 1;
                }
                else if (action_counter3 == 0 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0, (s32)0, (s32)1) != 0)
                {
                    action_counter3 = 1;
                }
            }
            else
            {
                if (action_counter4 == 0)
                {
                    if ((resident_next_random_word() & 0xFF) <= 0x7F)
                    {
                        action_counter4 = 1;
                    }
                    else
                    {
                        action_counter4 = 2;
                    }
                }
                else if (action_counter4 == 1 && ((BattlePlayerActor*)((void*)this))->check_chain_input(-6, (s32)0, (s32)2) != 0)
                {
                    action_counter2 = 1;
                }
                else if (action_counter4 == 2 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0, (s32)0, (s32)1) != 0)
                {
                    action_counter3 = 1;
                }
            }
        }

        if (battle_part_is_finished((BattlePartSet*)((void*)&part_set)))
        {
            if (action_counter2 != 0 || action_counter3 != 0)
            {
                position = this->position;
                target_position = target->position;

                if (!(position.y - target_position.y < 150.0f))
                {
                    bool goes_on = 0;

                    if (action_counter2 != 0)
                    {
                        goes_on = 1;
                        next_action = 6;
                    }
                    else if (action_counter3 != 0)
                    {
                        goes_on = 1;
                        next_action = 0;
                        func_002709E0((s32)0, (s32)0);
                    }

                    if (goes_on)
                    {
                        action_step = 0;
                        action_counter2 = 0;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        action = next_action;

                        if (func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, next_action & 0xFF) != 0)
                        {
                            ((BattleActor*)((void*)this))->battle_actor_turn_to_actor((BattleActor*)((void*)target), (float)0.0f);
                            return 1;
                        }
                    }
                }
            }

            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Update the heavy attack at close range. Its second part needs the button and fury.
 * @return Nonzero if another action was started.
 */
u8 BattleFaytActor::update_short_heavy_attack()
{
    float marker;
    FieldVec4A position;
    FieldVec4A target_position;

    switch (action_step)
    {
    case 0:
        position = this->position;
        target_position = target->position;

        if (!(position.y - target_position.y < 150.0f))
        {
            action = 9;
            func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, 9);
            return 1;
        }

        store_model_direction();
        action_step = 1;
    case 1:
        if (action_counter2 == 0 && check_chain_input(6, 1, 2) != 0)
        {
            action_counter2 = 1;
        }

        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            if (action_counter2 != 0 && pay_skill_step_fury(6, 1, 0) != 0)
            {
                action_step = 2;
                set_motion_hold((BattlePartSet*)part_set.parts, 1);

                if ((resident_next_random_word() & 0xFFFF) < 0x9C40)
                {
                    play_attack_voice(1);
                }
                else
                {
                    play_attack_voice(2);
                }
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, 166.0f);
                action_step = 3;
            }
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    case 3:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            unk545_2 = 1;
            aligns_to_model = 1;
            return 0;
        }

        break;
    }

    return 0;
}

/**
 * @brief Update the light attack against a target high above. Every actor it hits is lifted up again.
 */
void BattleFaytActor::update_high_light_attack()
{
    switch (action_step)
    {
    case 0:
        if (continues_high_attack != 0)
        {
            battle_set_part_frame(&part_set, 7.0f);
            continues_high_attack = 0;
        }

        BattleActionData* attack_data = action_data[action];
        attack_data->knockback_forward = 0;
        attack_data->knockback_up = 0;
        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        u8 count = action_counter2;

        for (s32 i = 0; i < count; i++)
        {
            void* hit_actor = (void*)(s32)hit_actors[i];

            if (!((BattleActor*)hit_actor)->battle_actor_is_down() && !is_out_of_battle((const BattleObjectB84*)hit_actor))
            {
                FieldVec4A velocity;
                clear_vector((LibVector4*)&velocity);
                velocity.y = -11.5f;
                knock_back_actor((Battle2928D0Object2*)hit_actor, (Battle2928D0Object3*)&velocity, 0, 1);
            }
        }

        action_counter2 = 0;

        if (!(battle_get_part_frame(&part_set) < 30.0f))
        {
            BattleActionData* attack_data2 = action_data[action];
            attack_data2->knockback_forward = 40;
            attack_data2->knockback_up = -20;
            action_step++;
        }

        break;
    }
}

class Battle2B4BD0Object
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

    u8 unk04[0x5C];
    u8 unk60[48];
    u8 unk90[16];
    float unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x144];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0xC];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x3E];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x106];
    float unk678;
};

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust and strike. Its second part needs the button and fury.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_long_light_attack(Battle2B4BD0Object* self)
{
    float marker;
    FieldVec4A velocity;

    switch (self->unk570)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->unk1f0)) < 15.0f))
        {
            func_004CCBE0(self->unk90, &velocity);
            velocity.x *= 34.0f;
            velocity.y = 0.0f;
            velocity.z *= 34.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
            self->unk570++;
        }

        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)self->unk1f0), (float*)((void*)&marker));

        if (!(marker < 1.0f))
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
            self->unk570++;
        }

        break;
    case 2:
        float speed_x = ee_abs(self->unka0);
        float speed_z = ee_abs(self->unka8);

        if ((speed_x < 8.0f && speed_z < 8.0f && self->unk530 != 0) || self->unk531 != 0)
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
            self->unk570++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)self->unk1f0)) < 31.0f))
        {
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)1);

            if (self->unk571 != 0 && ((BattlePlayerActor*)((void*)self))->pay_skill_step_fury((s32)2, (s32)1, (s32)0) != 0)
            {
                if ((resident_next_random_word() & 0xFFFF) < 0x9C40)
                {
                    ((BattleActor*)((void*)self))->play_attack_voice((s32)1);
                }
                else
                {
                    ((BattleActor*)((void*)self))->play_attack_voice((s32)2);
                }

                battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)32.0f);
                self->unk570++;
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)121.0f);
                self->unk570++;
            }
        }

        break;
    default:
        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            self->func_slot28();
            return 1;
        }

        break;
    }

    if (self->unk571 == 0 && ((BattlePlayerActor*)((void*)self))->check_chain_input((s32)2, (s32)1, (s32)1) != 0)
    {
        self->unk571 = 1;
    }

    s32 step = self->unk570;

    if (step > 0 && step <= 2)
    {
        self->unk678 += g_battle->frame_step;

        if (!(self->unk678 < 1.0f))
        {
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)self->unk60, 2, self->unk520);
            self->unk678 = 0.0f;
        }
    }

    return 0;
}

/**
 * @brief Update the light attack at close range. Its second part needs the button and fury.
 * @return Nonzero if another action was started.
 */
u8 BattleFaytActor::update_short_light_attack()
{
    float marker;
    FieldVec4A position;
    FieldVec4A target_position;

    switch (action_step)
    {
    case 0:
        position = this->position;
        target_position = target->position;

        if (!(position.y - target_position.y < 150.0f))
        {
            action = 3;
            func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, 3);
            return 1;
        }

        continues_high_attack = 0;
        action_step++;
        break;
    case 1:
        if (action_counter2 == 0 && check_chain_input(0, 1, 1) != 0)
        {
            action_counter2 = 1;
        }

        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            if (action_counter2 != 0 && pay_skill_step_fury(0, 1, 0) != 0)
            {
                action_step = 2;
                set_motion_hold((BattlePartSet*)part_set.parts, 1);

                if ((resident_next_random_word() & 0xFFFF) < 0x9C40)
                {
                    play_attack_voice(1);
                }
                else
                {
                    play_attack_voice(2);
                }
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, 103.0f);
                action_step = 3;
            }
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Update the attack Fayt is using, unless the player cancels it into an ability. */
void BattleFaytActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        void* tutorial = g_battle->app->tutorial;

        if (tutorial != 0)
        {
            ((BattleTutorial*)tutorial)->show_tutorial_action_message(1);
        }

        return;
    }

    s32 has_moved_on = 0;

    switch (action)
    {
    case 0xD:
        update_fayt_jump_attack((Battle2B3D50Object2*)this);
        break;
    case 0xC:
        if (action_counter4 == 0)
        {
            end_enchant_weapon();
            action_counter4++;
        }

        update_dash_attack(27.0f);
        break;
    case 0:
        has_moved_on = update_short_light_attack() & 0xFF;
        break;
    case 3:
        update_high_light_attack();
        break;
    case 2:
        has_moved_on = update_long_light_attack((Battle2B4BD0Object*)this) & 0xFF;
        break;
    case 6:
        has_moved_on = update_short_heavy_attack() & 0xFF;
        break;
    case 8:
        has_moved_on = update_long_heavy_attack() & 0xFF;
        break;
    case 9:
        has_moved_on = update_high_heavy_attack() & 0xFF;
        break;
    }

    if (has_moved_on == 0)
    {
        this->BattlePlayerActor::update_attack();
    }
}

/**
 * @brief Stop the running ability and the hit effect of the attack when Fayt changes his state.
 * @param new_state State to enter.
 * @param previous_state State to leave.
 */
void BattleFaytActor::change_fayt_state(u8 new_state, s32 previous_state)
{
    if (ability_active != 0)
    {
        u32 state = new_state & 0xFF;

        if ((state == 6 || state == 7 || state == 0x10) || (cancel_buttons != 0 && state == 0xFF))
        {
            u8 ability = this->ability;

            switch (ability)
            {
            case 0x20:
                stop_sidestep_attack();
                break;
            case 0x23:
                stop_ethereal_blast();
                break;
            case 0x25:
            case 0x22:
            case 0x21:
            case 30:
                cancel_enchant_weapon();
                break;
            case 0x24:
                func_002B1CE0();
                break;
            case 0x26:
                stop_strayer_void();
                break;
            case 0x27:
                stop_swordless_attack();
                break;
            default:
                ability_active = 0;
                void* sequencer = (void*)(s32)this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                break;
            }
        }
    }

    if ((previous_state & 0xFF) == 5)
    {
        attack_effect.release(0.035714287f);
    }

    update_player_on_state_change((Battle276C80Actor*)this, new_state, previous_state);
}

/** @brief Update Fayt, and watch a running enchantment. */
void BattleFaytActor::update()
{
    if (is_ready != 0)
    {
        if (!(g_battle->status->pause_flags & 0x13) && ability_active != 0)
        {
            u8 ability = this->ability;

            switch (ability)
            {
            case 30:
            case 0x21:
            case 0x22:
            case 0x25:
                update_active_enchant();
                break;
            }
        }

        this->BattlePlayerActor::update();
    }
}

/** @brief Find the joints of the model and the shape of the sword. */
void BattleFaytActor::on_model_created()
{
    N57Owner2F0C* self = (N57Owner2F0C*)this;
    find_model_joints((Battle2A1390Object4*)this);
    self->unk2f0c = func_473940(self->unk50, D_3E06A8);
}

struct Battle2B54D0Object
{
    s32 unk00;
    u8 unk04[0x660];
    float unk664;
    u8 unk668[0x2858];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x1C];
    s32 unk2f10;
    u8 unk2f14[0x4];
    s32 unk2f18;
    u8 unk2f1c[0x4];
    s32 unk2f20;
    s32 unk2f24;
    u8 unk2f28[0x20];
    s8 unk2f48;
};

/**
 * @brief Create Fayt with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B54D0(Battle2B54D0Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15FAF0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2f10 = 0;
    self->unk2f18 = -1;
    self->unk2f20 = 0;
    self->unk2f24 = 0;
    self->unk664 = 1.0f;
    self->unk2f48 = 0;
    return self;
}

class Battle2B5570Object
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(s32 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/**
 * @brief Stop the attack without the sword: show the sword again and fade the hit effect out.
 */
void BattleFaytActor::stop_swordless_attack()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    Battle2B5570Object* sword = sword_shape;

    if (sword != 0)
    {
        sword->func_slot84(0);
        FieldVec4A color = (sword_shape)->unk570;
        color.w = 128.0f;
        Battle2B5570Object* sword2 = sword_shape;
        sword2->unk570 = color;
        sword2->func_slot8C();
    }

    if (g_battle->status->phase <= 5)
    {
        ability_effect.release(0.035714287f);
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update the ability in which Fayt fades his sword away, hits many times and gets the sword back.
 */
void BattleFaytActor::update_swordless_attack()
{
    Battle2B1DD0Object3 settings;
    FieldVec4A color;
    FieldVec4A color2;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* record = &ability_data[find_ability_slot(ability)];

        if (this->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, this->sequencer, 3);
            this->sequencer = 0;
        }

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 7));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk0c = 1;
        settings.unk00 = (s32)record;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk20 = 0xF;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 2;
        settings.unk30 = ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry((BattleIndexedData*)record, 3),
                                battle_get_indexed_entry((BattleIndexedData*)record, 4));
            attack->follows_owner_position = 0;
            attack->follows_owner_rotation = 1;
            attack->follows_owner_direction = 0;
            add_attack_window((Battle3C8390Object2*)attack, 4, 260.0f, 360.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 8, 383.0f, 388.0f);
            s32 middle_window = add_attack_window((Battle3C8390Object2*)attack, 8, 390.0f, 420.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 20.0f, 50.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0xFF);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, middle_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, middle_window, 20.0f, 20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, middle_window, 0xFF);
            ability_effect.pool = settings.unk3a;
            ability_effect.slot = settings.unk38;
            ability_effect.serial = settings.unk3c;
        }

        ability_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 79.0f))
        {
            Battle2B5570Object* sword = sword_shape;

            if (sword != 0)
            {
                sword->func_slot84(2);
            }

            action_timer = 0.0f;
            action_step++;
        }

        break;
    case 2:
        float timer = action_timer + g_frame_ticks;

        if (!(timer < 10.0f))
        {
            timer = 10.0f;
            action_step = step + 1;
        }

        action_timer = timer;
        Battle2B5570Object* sword2 = sword_shape;

        if (sword2 != 0)
        {
            color = sword2->unk570;
            color.w = 128.0f - 12.8f * timer;
            Battle2B5570Object* sword3 = sword_shape;
            sword3->unk570 = color;
            sword3->func_slot8C();
            return;
        }

        break;
    case 3:
        if (g_battle->status->phase >= 6)
        {
            action_timer = 0.0f;
            action_step += 2;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 230.0f))
        {
            battle_actor_turn_to_actor(target, 0.15f);
            action_step++;
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase >= 6)
        {
            action_timer = 0.0f;
            action_step++;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 397.0f))
        {
            action_timer = 0.0f;
            action_step++;
            return;
        }

        break;
    case 5:
        float timer2 = action_timer + g_frame_ticks;

        if (!(timer2 < 10.0f))
        {
            action_step = step + 1;
            Battle2B5570Object* sword4 = sword_shape;
            timer2 = 10.0f;

            if (sword4 != 0)
            {
                sword4->func_slot84(0);
            }
        }

        action_timer = timer2;
        Battle2B5570Object* sword5 = sword_shape;

        if (sword5 != 0)
        {
            color2 = sword5->unk570;
            color2.w = 12.8f * timer2;
            Battle2B5570Object* sword6 = sword_shape;
            sword6->unk570 = color2;
            sword6->func_slot8C();
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}
