#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/skills/aura_wall.h"
#include "overlays/3454-00/skills/goumashou.h"
#include "overlays/3454-00/skills/kikousyou.h"
#include "overlays/3454-00/skills/kouryuha.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/skills/makousen.h"
#include "overlays/3454-00/skills/makousen_object.h"
#include "overlays/3454-00/skills/mugen_kuhazan.h"
#include "overlays/3454-00/skills/mugen_souhazan.h"
#include "overlays/3454-00/skills/shockwave_swirl.h"
#include "overlays/3454-00/skills/souhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Remember when attack 8 hits Albel's target, then do what every player character does after a hit.
 * @param self Actor to work on.
 * @param hit_actor Actor that was hit.
 * @param kind One for a normal attack, two for a battle skill.
 * @param index Number of the attack.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_guarded Nonzero when the hit was guarded.
 */
void record_albel_hit(BattleAlbelActor* self, void* hit_actor, s32 kind, s32 index, s32 hp_damage, s32 mp_damage, s32 is_guarded)
{
    if ((s32)hit_actor == (s32)self->target && kind == 1 && index == 8)
    {
        self->has_hit_target = 1;
    }

    record_failed_player_hit(self, (Battle286650Object*)hit_actor, kind, index, hp_damage, mp_damage, is_guarded);
}

/** @brief Run the battle skill in use, unless it was canceled into another one. */
void BattleAlbelActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x4A:
            update_albel_kuhazan((Battle2E6C20Object5*)this);
            return;
        case 0x4B:
            update_albel_shockwave_swirl(this);
            return;
        case 0x4C:
            update_albel_kikousyou((Battle2E38C0Object5*)this);
            return;
        case 0x4D:
            update_albel_souhazan(this);
            return;
        case 0x4E:
            update_albel_kouryuha(this);
            return;
        case 0x4F:
            update_albel_goumashou((Battle2E2480Object2*)this);
            return;
        case 80:
            update_albel_aura_wall(this);
            return;
        case 0x51:
            update_albel_makousen((Battle2E5FF0Object4*)this);
            return;
        case 0x52:
            update_albel_mugen_souhazan((Battle2E78D0Object5*)this);
            return;
        case 0x53:
            update_albel_mugen_kuhazan((Battle2E71A0Object4*)this);
            break;
        }
    }
}

struct Battle2E41D0Object2
{
    u8 unk0[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x1C];
    FieldVec4A unk70;
    u8 unk80[0x10];
    u8 unk90[544];
    FieldVec4A unk2b0;
    u8 unk2c0[0xE2];
    s8 unk3a2;
};

/**
 * @brief Run Albel's flying dash attack. The dash ends when he slows down, is blocked, or after a short time.
 * @param self Actor to work on.
 */
void update_albel_dash_attack(BattleAlbelActor* self)
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A velocity;
    FieldVec4A direction;
    FieldVec4A effect_velocity;
    FieldVec4A angles;

    if (self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        s32 step = self->action_step;

        switch (step)
        {
        case 0:
            if (get_motion_marker(&self->part_set, (float*)&marker))
            {
                self->action_step++;
                self->action_timer = 0.0f;
                set_motion_hold(&self->part_set, 1);
                position = self->position;
                float height = self->height;
                position.y -= 0.5f * height;
                Battle2B2050Object* target_node = (Battle2B2050Object*)self->target->body_joint;

                if (target_node->unk61 == 0)
                {
                    target_node->func_slot60();
                }

                target_position.x = target_node->unk9c;
                target_position.y = target_node->unkac;
                target_position.z = target_node->unkbc;
                target_position.w = 1.0f;
                vu0_difference_xyz_vf1(&velocity, &position, &target_position);
                func_004CF5E0(&velocity);
                velocity.x *= 50.0f;
                velocity.y *= 50.0f;
                velocity.z *= 50.0f;
                velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
                self->dash_velocity = velocity;
                direction = velocity;
                func_004CF5E0(&direction);
                effect_velocity = direction;
                effect_velocity.x *= 32.0f;
                effect_velocity.y *= 32.0f;
                effect_velocity.z *= 32.0f;
                create_dash_effect((Battle275090Object4*)self, (Battle275090Object5*)&effect_velocity);
                Battle2E41D0Object2* dash_effect = (Battle2E41D0Object2*)self->dash_effect;

                if (dash_effect != 0)
                {
                    clear_vector((LibVector4*)&angles);
                    func_004CEE30(&angles, &direction, 0.0f);
                    dash_effect->unk2b0 = direction;
                    dash_effect->unk3a2 = 0;
                    lib_quaternion_from_euler((FieldVec4B*)dash_effect->unk90, (float*)&angles);
                }
            }

            break;
        case 1:
            self->action_timer += g_frame_ticks;
            float speed_x = ee_abs(self->velocity.x);
            float speed_z;
            float speed_y = ee_abs(self->velocity.y);
            speed_z = ee_abs(self->velocity.z);

            if ((speed_x < 20.0f && speed_z < 20.0f && speed_y < 20.0f && self->is_on_ground != 0) || self->is_blocked != 0 || !(self->action_timer < 12.0f))
            {
                self->velocity.x *= 0.1f;
                self->velocity.y *= 0.1f;
                self->velocity.z *= 0.1f;
                skip_motion_movement(&self->part_set);
                battle_set_part_frame(&self->part_set, 25.0f);
                resume_motion(&self->part_set);
                release_dash_effect(self);
                self->action_step++;
                return;
            }

            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&self->dash_velocity, 0, 1);
            break;
        case 2:
            if (self->is_on_ground != 0 || self->is_blocked != 0 || self->unk544_bits.touches_ground != 0)
            {
                skip_motion_movement(&self->part_set);
                battle_set_part_frame(&self->part_set, 34.0f);
                set_motion_hold(&self->part_set, 0);
                resume_motion(&self->part_set);
                self->action_step++;
            }

            break;
        }
    }
}

/**
 * @brief Run Albel's attack that swings from side to side. It goes on until it hits, he stops getting further, or he has done it eight times.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_zigzag_attack(BattleAlbelActor* self)
{
    FieldVec4A left_position;
    FieldVec4A left_offset;
    FieldVec4A left_origin;
    Battle2B17D0Object5 left_sine_cosine;
    FieldVec4A left_direction;
    FieldVec4A left_angles;
    FieldVec4A right_position;
    FieldVec4A right_offset;
    FieldVec4A right_origin;
    Battle2B17D0Object5 right_sine_cosine;
    FieldVec4A right_direction;
    FieldVec4A right_angles;

    switch (self->action_step)
    {
    case 0:
        self->action_counter2 = 0;

        if (choose_open_side(self, 0, 0.7853982f) == 0)
        {
            battle_set_part_frame(&self->part_set, 0.0f);
            self->action_step = 1;
        }
        else
        {
            battle_set_part_frame(&self->part_set, 24.0f);
            self->action_step = 2;
        }

        self->has_hit_target = 0;
        set_motion_hold(&self->part_set, 1);
        break;
    case 1:
        if (is_motion_held(&self->part_set) != 0)
        {
            left_position = self->position;
            float left_distance = vector_distance(&left_position, &self->unk2f20);
            bool ends_left = 1;
            skip_motion_movement(&self->part_set);
            resume_motion(&self->part_set);

            if (self->has_hit_target == 0 && !(left_distance <= 170.0f) && self->action_counter2 <= 7 &&
                battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->target) <= 1.5707964f)
            {
                ends_left = 0;
                battle_set_part_frame(&self->part_set, 72.0f);
                self->action_step = 2;
                self->action_counter2++;
                vu0_subtract_xyz(&left_offset, (void*)((s32)self->target + 0x60), &self->position);
                clear_vector((LibVector4*)&left_origin);
                float left_yaw = battle_get_angle_between(&left_origin, &left_offset, 0);
                left_yaw += 0.43633232f;
                func_004CC2D0(left_yaw, &left_sine_cosine);
                clear_vector((LibVector4*)&left_direction);
                left_direction.x = left_sine_cosine.unk08;
                left_direction.z = left_sine_cosine.unk0c;
                func_004CF5E0(&left_direction);
                clear_vector((LibVector4*)&left_angles);
                func_004CEE30(&left_angles, &left_direction, 0.0f);
                battle_actor_turn_to(self, &left_direction, 0.1f);
            }

            if (ends_left)
            {
                set_motion_hold(&self->part_set, 0);
                battle_set_part_frame(&self->part_set, 147.0f);
                self->action_step = 100;
            }

            self->unk2f20 = self->position;
        }

        break;
    case 2:
        if (is_motion_held(&self->part_set) != 0)
        {
            const FieldVec4A* position = &self->position;
            right_position = *position;
            float right_distance = vector_distance(&right_position, &self->unk2f20);
            bool ends_right = 1;
            skip_motion_movement(&self->part_set);
            resume_motion(&self->part_set);

            if (self->has_hit_target == 0 && !(right_distance <= 200.0f) && self->action_counter2 <= 7 &&
                battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->target) <= 1.4835298f)
            {
                ends_right = 0;
                battle_set_part_frame(&self->part_set, 46.0f);
                self->action_step = 1;
                self->action_counter2++;
                vu0_subtract_xyz(&right_offset, (void*)((s32)self->target + 0x60), &self->position);
                clear_vector((LibVector4*)&right_origin);
                float right_yaw = battle_get_angle_between(&right_origin, &right_offset, 0);
                right_yaw -= 0.5235988f;
                func_004CC2D0(right_yaw, &right_sine_cosine);
                clear_vector((LibVector4*)&right_direction);
                right_direction.x = right_sine_cosine.unk08;
                right_direction.z = right_sine_cosine.unk0c;
                func_004CF5E0(&right_direction);
                clear_vector((LibVector4*)&right_angles);
                func_004CEE30(&right_angles, &right_direction, 0.0f);
                battle_actor_turn_to(self, &right_direction, 0.1f);
            }

            if (ends_right)
            {
                battle_set_part_frame(&self->part_set, 98.0f);
                self->action_step = 3;
            }

            self->unk2f20 = self->position;
        }

        break;
    case 3:
        if (is_motion_held(&self->part_set) != 0)
        {
            self->start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

class Battle2E49D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x64];
    s32 unkd4;
    u8 unkd8[0x46E];
    union
    {
    u8 unk546;
    Battle2B17D0Object3Bits546 unk546_bits;
    };
    u8 unk547[0x18];
    s8 unk55f;
    u8 unk560[0x1];
    s8 unk561;
    u8 unk562[0xE];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    u8 unk573;
    u8 unk574[0x140];
    float unk6b4;
    u8 unk6b8[0x3D8];
    FieldVec4A unka90;
    u8 unkaa0[0xE8];
    BattleActor* unkb88;
    u8 unkb8c[0x159];
    s8 unkce5;
};

/**
 * @brief Gets the radius of an object's body.
 * @param object The object.
 * @return The radius.
 */
static inline float body_radius(BattleActor* actor)
{
    return actor->radius;
}

/**
 * @brief Let Albel step aside before his attack when the target attacks him, or use a high attack when the target is above him.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_sidestep_attack(Battle2E49D0Object2* self)
{
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A velocity;

    switch (self->unk573)
    {
    case 0:
        position = self->unk60;
        target_position = self->unkb88->position;

        if (!(position.y - target_position.y < 150.0f))
        {
            self->unk561 = 9;
            func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkb88, 9);
            return 1;
        }

        u8 target_state = self->unkb88->state;

        if (target_state != 5)
        {
            if (target_state == 0xC)
            {
                goto block_9;
            }

            goto block_16;
        }

    block_9:

        if (battle_get_angle_to((Battle3AD460Object*)self->unkb88, (Battle3AD460Object2*)self) <= 0.43633232f)
        {
            if (choose_open_side(self, &velocity, 0.7330383f) == 0)
            {
                self->unkce5 = 0xD;
            }
            else
            {
                self->unkce5 = 0xE;
            }

            self->unk573 = 100;
            float speed = 0.6f * body_radius(self->unkb88);
            speed = ee_max(speed, 20.0f);
            speed = ee_min(speed, 30.0f);
            velocity.x *= speed;
            velocity.y = -8.5f;
            velocity.z *= speed;
            self->unka90 = velocity;

            if (self->unk6b4 < 60.0f)
            {
                self->unk6b4 = 60.0f;
                self->unk546_bits.bit1 = 0;
            }

            func_002709E0((BattleEffectBody*)self, 0, 0);
            return 1;
        }

    block_16:
        self->unk573++;
    default:
        break;
    case 100:
        if (update_dodge_step((Battle278C40Object2*)self) != 0)
        {
            self->unk561 = 0;
            self->func_slot5C();
            self->unkd4 = -1;
            self->func_slot20(40, 0.0f, 0, 0);
            self->unk55f = 0;

            if (func_003AC860((BattleActor*)self) != 0)
            {
                set_camera_mode((Battle2492C0Object6*)g_battle->app->camera, 4, 0);
            }

            play_attack_voice((BattleActor*)self, 0);
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);
            self->unk570 = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
        }

        return 1;
    }

    return 0;
}

struct Battle2E4C70Object5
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
    BattleAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle2E4C70Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Run Albel's attack that creates one effect and can go on with a second step.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_two_step_attack(BattleAlbelActor* self)
{
    Battle2E4C70Object4 resource;
    Battle2E4C70Object5 settings;
    FieldVec4A velocity;

    switch (self->action_step)
    {
    case 0:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
        settings.unk00 = (s32)&resource;
        settings.unk04 = 0x1B;
        settings.unk08 = 0x1D;
        settings.unk0c = 0x1C;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 1;
        settings.unk30 = self->action;
        settings.unk34 = 30.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E0E58);
            add_attack_window((Battle3C8390Object2*)attack, 4, 24.0f, 48.0f);
            self->attack_effect.pool = settings.unk3a;
            self->attack_effect.slot = settings.unk38;
            self->attack_effect.serial = settings.unk3c;
        }

        self->attack_effect.object = attack;
        set_motion_hold((BattlePartSet*)self->part_set.parts, 1);
        self->action_step++;
        break;
    case 1:
        if (self->action_counter2 == 0 && check_chain_input(self, 2, 1, 1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (is_motion_held((BattlePartSet*)self->part_set.parts) != 0)
        {
            self->attack_effect.object = 0;

            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 2, 1, 0) != 0)
            {
                set_motion_hold((BattlePartSet*)self->part_set.parts, 0);
                resume_motion((BattlePartSet*)self->part_set.parts);
                skip_motion_movement((BattlePartSet*)self->part_set.parts);
                battle_set_part_frame((BattlePartSet*)self->part_set.parts, (float)63.0f);
                self->action_step++;
                func_004CCBE0(&self->rotation, &velocity);
                velocity.x *= 10.0f;
                velocity.y = -5.0f;
                velocity.z *= 10.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
                return 1;
            }

            self->start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

class Battle2E4ED0Object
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

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0xBA];
    float unk62c[343];
    BattleActor* unkb88;
};

/**
 * @brief Run Albel's attack that goes on while the player presses the button and has fury left.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_repeated_attack(Battle2E4ED0Object* self)
{
    s32 marker;
    s32 i;

    switch (self->unk570)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)((void*)self->unk1f0), (float*)((void*)&marker)))
        {
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)1);
            self->unk570++;
        }

        break;
    case 1:
    case 2:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0, (s32)1, (s32)1) != 0)
        {
            self->unk571 = 1;
        }

        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            skip_motion_movement((BattlePartSet*)((void*)self->unk1f0));

            if (self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)((void*)self), (s32)0, (s32)1, (s32)0) != 0)
            {
                self->unk571 = 0;
                battle_actor_turn_to_actor((BattleActor*)((void*)self), self->unkb88, (float)0.1f);

                if (self->unk570 == 1)
                {
                    battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)34.0f);
                    self->unk570 = 2;
                }
                else
                {
                    battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)9.0f);
                    self->unk570 = 1;
                }

                for (i = 0; i < 11; i++)
                {
                    self->unk62c[i] = 0.0f;
                }
            }
            else if (self->unk570 == 1)
            {
                battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)106.0f);
                self->unk570 = 4;
            }
            else
            {
                battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)61.0f);
                self->unk570 = 3;
            }
        }

        break;
    case 3:
        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            self->func_slot28();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Run Albel's normal attacks by action number. */
void BattleAlbelActor::update_attack()
{
    s32 marker;
    FieldVec4A velocity;
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (this->action)
    {
    case 0xC:
        update_dash_attack(this, 23.0f);
        break;
    case 0xD:
        update_albel_dash_attack(this);
        break;
    case 9:
        switch (action_step)
        {
        case 0:
            if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
            {
                action_step++;
                func_004CCBE0(&rotation, &velocity);
                velocity.x *= 16.0f;
                velocity.y = -22.0f;
                velocity.z *= 16.0f;
                velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            }

            break;
        }

        break;
    case 0:
        if (update_albel_repeated_attack((Battle2E4ED0Object*)this) != 0)
        {
            return;
        }

        break;
    case 2:
        if (update_albel_two_step_attack(this) != 0)
        {
            return;
        }

        break;
    case 6:
        if (update_albel_sidestep_attack((Battle2E49D0Object2*)this) != 0)
        {
            return;
        }

        break;
    case 8:
        if (update_albel_zigzag_attack(this) != 0)
        {
            return;
        }

        break;
    }

    this->BattlePlayerActor::update_attack();
}

struct Battle2BF720Object2;
class BattleActor;
class BattleGeneralAttack;

struct BattlePartSet;
class BattlePlayerActor;
struct FieldArgumentStore12;

struct Battle2E5850Object3;
class Battle2E5850Object5;
class Battle2E5850Object6;
struct Battle2E5D70Object3;

extern u8 D_161350[];
extern float D_1B6140[2];
extern u8 D_3E0E90[];
extern u8 D_3E0EA0[];

u32 func_0010CF80();

/**
 * @brief Clean up after a battle skill or attack that was interrupted, then do what every player character does on a state change.
 * @param self Actor to work on.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void change_albel_state(BattleAlbelActor* self, u8 new_state, s32 old_state)
{
    if (self->ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if ((u32)(state - 6) > 1 && state != 0x10)
        {
            if (self->cancel_buttons != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->ability)
            {
            case 0x51:
                stop_albel_makousen(self);
                break;
            case 0x52:
            case 0x4F:
            case 0x4E:
            case 0x4D:
            case 0x4C:
            case 0x4B:
                if (g_battle->status->phase <= 5)
                {
                    Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->skill_effect.is_registered();

                        if (is_loaded)
                        {
                            effect->unk3a9 = 1;
                            effect->unk360 = 0x3D124925;
                        }

                        self->skill_effect.object = 0;
                        self->skill_effect.pool = -1;
                        self->skill_effect.slot = -1;
                        self->skill_effect.serial = -1;
                    }
                }
                else
                {
                    self->skill_effect.object = 0;
                }
            default:
                self->ability_active = 0;
                void* sequencer = self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }

    if ((old_state & 0xFF) == 5)
    {
        BattleGeneralAttack* attack = self->attack_effect.object;

        if (attack != 0)
        {
            bool is_attack_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack_effect.pool, self->attack_effect.slot,
                                                            self->attack_effect.serial);

            if (is_attack_loaded)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
            }

            self->attack_effect.object = 0;
            self->attack_effect.pool = -1;
            self->attack_effect.slot = -1;
            self->attack_effect.serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, old_state);
}

/** @brief Update Albel. Aura Wall counts as finished once its motion has reached a certain frame. */
void BattleAlbelActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        this->BattlePlayerActor::update();

        if (!(g_battle->status->pause_flags & 0x13) && ability_active != 0 && ability == 80 && !(battle_get_part_frame(&part_set) < 300.0f))
        {
            ability_active = 0;
            unkcda = 0;
            void* sequencer = (void*)(s32)this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }
    }
}

struct Battle2E5560Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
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
    u8 unk2ef0[0xC];
    s32 unk2efc;
};

/**
 * @brief Construct Albel with no running effects.
 * @param self Actor to work on.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_albel_actor(Battle2E5560Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_161350;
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
    self->unk2efc = 0;
    return self;
}
