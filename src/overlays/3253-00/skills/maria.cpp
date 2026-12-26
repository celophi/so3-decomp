#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/aiming_device.h"
#include "overlays/3253-00/skills/burst_emission.h"
#include "overlays/3253-00/skills/crescent_locus.h"
#include "overlays/3253-00/skills/gravity_bullet.h"
#include "overlays/3253-00/skills/laser_emission.h"
#include "overlays/3253-00/skills/magnetic_field.h"
#include "overlays/3253-00/skills/magnetic_field_object.h"
#include "overlays/3253-00/skills/pluto_horn.h"
#include "overlays/3253-00/skills/pulse_emission.h"
#include "overlays/3253-00/skills/radiation_device.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/trident_arts.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2C8E60Object7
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

/** @brief Find the joints of Maria's model, and the two joints that are bent when she aims her gun. */
void BattleMariaActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    gun_joint = lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3A68);
    support_joint = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3A78);
}

/**
 * @brief Let Maria attack out of a dodge: remember the button and start the shot at frame 21, still sliding in the direction of the dodge.
 * @param self Maria.
 */
void check_maria_dodge_attack(BattleMariaActor* self)
{
    if (self->action_counter3 == 0 && check_chain_input(self, 4, 0, 1) != 0)
    {
        self->action_counter3 = 1;
    }

    if (!(battle_get_part_frame(&self->part_set) < 21.0f) && self->action_counter3 != 0)
    {
        self->action = 4;

        if (func_0027F830((Battle277C90Object4*)self, (Battle277C90Object5*)self->selected_target, 4) != 0)
        {
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action_counter4 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            FieldVec4A push = self->dodge_velocity;
            push.y = 0.0f;
            func_004EA000(&push);
            push.x *= 20.0f;
            push.z *= 20.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&push, 0, 1);
            battle_set_part_frame(&self->part_set, 12.0f);
            battle_actor_turn_to_actor(self, (BattleActor*)self->selected_target, 0.1f);
        }
    }
}

/** @brief Update Maria's dodge, which can be turned into an attack. */
void BattleMariaActor::update_dodge()
{
    ((BattlePlayerActor*)this)->BattlePlayerActor::update_dodge();
    check_maria_dodge_attack(this);
}

/** @brief Update Maria's dodge to the back, which can be turned into an attack. */
void BattleMariaActor::update_back_dodge()
{
    ((BattlePlayerActor*)this)->BattlePlayerActor::update_back_dodge();
    check_maria_dodge_attack(this);
}

class Battle2B2050Object;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Show the flash of a shot at Maria's gun.
 * @param self Maria.
 * @param color Color of its two emitters.
 */
void create_muzzle_flash(BattleMariaActor* self, const FieldVec4A* color)
{
    BattleIndexedData data;
    BattleEffect* flash = new (722, D_3E3A88) BattleEffect;

    if (flash != 0)
    {
        bool has_failed = 1;
        set_effect_actors(*flash, self->target, self);
        flash->ends_itself = 1;
        Battle2C8E60Object7* gun_node = (Battle2C8E60Object7*)self->control_joint3;

        if (gun_node->unk61 == 0)
        {
            gun_node->func_slot60();
        }

        FieldVec4A position;
        position.x = gun_node->unk9c;
        position.y = gun_node->unkac;
        position.z = gun_node->unkbc;
        position.w = 1.0f;
        flash->position = position;
        FieldVec4A direction;
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        angles.y = -1.0f;
        vu0_dot_matrix_rows((void*)gun_node->func_slot64(), &angles, &direction);
        flash->direction = direction;
        flash->takes_rotation_direction = 0;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        func_004E8EE0(&flash->rotation, &angles);
        set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);

        if (flash->load((void*)battle_get_indexed_entry(&data, 0x1D), battle_get_indexed_entry(&data, 0x1E), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flash, 1, 2);

            if (slot >= 0)
            {
                flash->unk290 = 2;
                has_failed = 0;
                flash->unk294 = slot;
                flash->waits_for_particles = 1;
                flash->set_range(3, 0);

                for (s32 i = 0; i < 2; i++)
                {
                    Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter((u8*)&flash->unk290, i);

                    if (emitter != 0)
                    {
                        emitter->unk270 = *color;
                    }
                }
            }
        }

        if (has_failed)
        {
            flash->destroy();
            FlushCache(0);
        }
    }
}

/**
 * @brief Fire a laser from Maria's gun, with its sound.
 * @param self Maria.
 * @param step_count Number of steps the laser moves in one update.
 * @param attack_kind Kind of the attack.
 * @param speed Speed of the laser.
 * @param max_length Greatest length of the laser.
 * @param aim_range Range in which the laser is aimed.
 * @param attack_index Index of the attack.
 * @param fixed_direction Direction of the shot, or null for the one Maria faces.
 */
void create_laser_shot(BattleMariaActor* self, s32 step_count, s32 attack_kind, float speed, float max_length, float aim_range, s32 attack_index,
                       const FieldVec4A* fixed_direction)
{
    BattleIndexedData data;
    BattleGeneralLaser* laser = create_laser(605, D_3E3A88);

    if (laser != 0)
    {
        set_effect_actors(*laser, self->target, self);
        set_effect_attack(*laser, attack_kind, attack_index);
        laser->stretches = 1;
        laser->max_length = max_length;
        laser->inverse_max_length = 1.0f / max_length;
        set_hit_flash((Battle3B4160Object*)&laser->unk290, 20, 0);
        laser->speed = speed;
        get_laser_aim(laser)->range = aim_range;
        get_laser_aim(laser)->unk4 = 0.2f * aim_range;
        laser->step_count = step_count;
        Battle2B2050Object* gun_node = (Battle2B2050Object*)self->control_joint3;
        check_node(gun_node, 623, D_3E3A88);

        if (gun_node->unk61 == 0)
        {
            gun_node->func_slot60();
        }

        FieldVec4A position;
        position.x = gun_node->unk9c;
        position.y = gun_node->unkac;
        position.z = gun_node->unkbc;
        position.w = 1.0f;
        FieldVec4A direction;

        if (fixed_direction != 0)
        {
            direction = *fixed_direction;
        }
        else
        {
            func_004E7600((void*)((s32)self->sound_emitter + 0x30), &direction);
            laser->direction = direction;
            laser->takes_rotation_direction = 0;
        }

        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        func_004E8EE0(&laser->rotation, &angles);
        vu0_move_along_xyz(&position, &position, &direction, 80.0f);
        laser->position = position;
        set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot & 0xFF & 0xFF]);
        bool has_failed = 1;

        if (laser->load((void*)battle_get_indexed_entry(&data, 0x1C), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                laser->unk290 = 2;
                laser->unk294 = slot;
            }
        }

        if (has_failed)
        {
            laser->destroy();
            laser = 0;
            FlushCache(0);
        }
    }

    if (laser == 0)
    {
        battle_show_debug_text(new (703, D_3E3A88) BattleDebugText, D_3E3AA0);
    }

    play_emitter_sound(self->sound_emitter, 0x130, 0x7F, 0);
}

class Battle2B2050Object;
class BattleActor;
class BattleEffect;
struct BattleIndexedData;
class LibTransform;

class BattlePlayerActor;

struct Battle3ADD30Object;

extern u8 D_15C2D0[];
extern u8 D_15C3E0[];
extern u8 D_15C404[];
extern Battle2B7510Object D_3E1D70[];
extern u8 D_3E3B30[];
extern u8 D_3E3B48[];

float func_004E7600(void* object0, void* object1);

/** @brief Update the ability Maria is using, unless the player cancels it into another one. */
void BattleMariaActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x29:
            update_aiming_device_skill(this);
            return;
        case 0x2A:
            update_pluto_horn_skill(this);
            return;
        case 0x2B:
            update_laser_emission_skill(this);
            return;
        case 0x2C:
            update_crescent_locus_skill(this);
            return;
        case 0x2D:
            update_maria_pulse_emission(this);
            return;
        case 0x2E:
            update_magnetic_field_skill(this);
            return;
        case 0x2F:
            update_trident_arts_skill(this);
            return;
        case 0x30:
            update_gravity_bullet_skill(this);
            return;
        case 0x31:
            update_burst_emission_skill(this);
            return;
        case 50:
            update_radiation_device_skill(this);
            break;
        }
    }
}

/**
 * @brief Stop what is left of Maria's earlier skills: the sounds, the magnetic field, the gravity bullet and the four bits.
 * @param self Maria.
 */
void stop_maria_skill_effects(BattleMariaActor* self)
{
    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = (void*)(s32)self->sequencer;
    BattleMariaActor* maria = self;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        maria->sequencer = 0;
    }

    maria->magnetic_field_effect.release(0.035714287f);

    maria->gravity_bullet_effect.release(0.035714287f);

    for (s32 i = 0; i < 4; i++)
    {
        BattleEffect* bit = maria->radiation_bits[i].object;

        if (bit != 0)
        {
            bool is_loaded = maria->radiation_bits[i].is_registered();

            if (is_loaded && bit->state <= 1)
            {
                bit->state = 2;
                battle_set_part_frame(&bit->part_set, 82.0f);
                set_motion_repeat(&bit->part_set, 0);
            }

            maria->radiation_bits[i].clear();
        }
    }
}

struct FieldByte2F88
{
    u8 unk00[0x2F68];
    u8 value;
};

/** @brief Clear the hits of Maria's attack and forget that she has shot. */
void BattleMariaActor::clear_attack_hits()
{
    FieldByte2F88* maria = (FieldByte2F88*)this;
    clear_actor_attack_hits(this);
    maria->value = 0;
}

/**
 * @brief Point Maria's gun at the target. Without the flag for exact aim the direction gets a random error.
 *
 * With the lowest flag set the other hand is moved to the gun as well.
 *
 * @param self Maria.
 */
void aim_maria_gun(BattleMariaActor* self)
{
    FieldVec4A gun_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A zero;
    float random_direction[4];
    FieldVec4A hand_goal;
    Battle2B2050Object* gun_joint = (Battle2B2050Object*)self->gun_joint;

    if (gun_joint->unk61 == 0)
    {
        gun_joint->func_slot60();
    }

    Battle2B2050Object* ready_gun_joint = (Battle2B2050Object*)self->gun_joint;
    gun_position.x = ready_gun_joint->unk9c;
    gun_position.y = ready_gun_joint->unkac;
    gun_position.z = ready_gun_joint->unkbc;
    gun_position.w = 1.0f;
    Battle2B2050Object* target_node = (Battle2B2050Object*)self->target->body_joint;

    if (target_node->unk61 == 0)
    {
        target_node->func_slot60();
    }

    goal.x = target_node->unk9c;
    goal.y = target_node->unkac;
    goal.z = target_node->unkbc;
    goal.w = 1.0f;
    func_004E7600((void*)((s32)self->sound_emitter + 0x30), &direction);
    turn_direction_by_yaw_pitch(&gun_position, &goal, (Battle3AE190Object*)&direction, 0.0f, 0.55850536f);

    if (!(self->aim_flags & 0x10) && g_battle->status->pause_flags == 0)
    {
        clear_vector((LibVector4*)&zero);
        float* component = random_direction;

        for (s32 i = 0; i < 3; i++)
        {
            *component = 1.0f - 2.0f * battle_random_fraction();
            component++;
        }

        turn_direction_toward(&zero, random_direction, (Battle3ADD30Object*)&direction, 0.06981317f * battle_random_fraction(), 0);
    }

    self->aim_direction = direction;
    vu0_move_along_xyz(&goal, &gun_position, &direction, vector_distance(&gun_position, &goal));
    lib_solve_ik_chain((LibTransform*)self->gun_joint, (LibVector4*)&goal, 3, 3, 0, 0.33333334f);

    if (self->aim_flags & 1)
    {
        direction.y = 0.0f;
        func_004EA000(&direction);
        Battle2B2050Object* bent_gun_joint = (Battle2B2050Object*)self->gun_joint;
        hand_goal.x = bent_gun_joint->unk9c;
        hand_goal.y = bent_gun_joint->unkac;
        hand_goal.z = bent_gun_joint->unkbc;
        hand_goal.x -= 14.0f * direction.z;
        hand_goal.z += 14.0f * direction.x;
        hand_goal.w = 1.0f;
        lib_solve_ik_chain((LibTransform*)self->support_joint, (LibVector4*)&hand_goal, 3, 3, 0, 0.33333334f);
    }
}

/**
 * @brief Update one shot: turn to the target, show the flash and fire the laser at the frame listed for the shot.
 * @param self Maria.
 * @param shot Entry of the frame table. Entry 2 fires where the gun points without aiming, and can be canceled.
 */
void update_maria_shot(BattleMariaActor* self, s32 shot)
{
    if (shot != 2 || self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        switch (self->action_step)
        {
        case 0:
            if (!(battle_get_part_frame(&self->part_set) < D_3E1D70[shot].unk00 - 6.0f))
            {
                battle_actor_turn_to_actor(self, self->target, 0.1f);

                if (shot != 2)
                {
                    self->is_aiming = 1;
                    self->aim_flags = 0;
                }

                self->action_step++;
            }

            break;
        case 1:
        {
            if (shot != 2)
            {
                self->is_aiming = 1;
                self->aim_flags = 0;
            }

            float frame = battle_get_part_frame(&self->part_set);
            const Battle2B7510Object* timing = &D_3E1D70[shot];
            float shot_frame = timing->unk04;

            if (!(frame < shot_frame))
            {
                if (shot == 2)
                {
                    Battle2C8E60Object7* gun_node = (Battle2C8E60Object7*)self->control_joint3;

                    if (gun_node->unk61 == 0)
                    {
                        gun_node->func_slot60();
                    }

                    FieldVec4A gun_position;
                    gun_position.x = gun_node->unk9c;
                    gun_position.y = gun_node->unkac;
                    gun_position.z = gun_node->unkbc;
                    gun_position.w = 1.0f;
                    FieldVec4A direction;
                    FieldVec4A axis;
                    clear_vector((LibVector4*)&axis);
                    axis.y = -1.0f;
                    vu0_dot_matrix_rows((void*)gun_node->func_slot64(), &axis, &direction);
                    func_004EA000(&direction);
                    self->aim_direction = direction;
                }

                self->has_shot = 1;
                create_laser_shot(self, 5, 1, 150.0f, 800.0f, 2000.0f, self->action, &self->aim_direction);
                self->action_step++;
            }
            else if (!(frame < shot_frame - 1.0f))
            {
                FieldVec4A color(0.0f, 255.0f, 255.0f, 128.0f);
                create_muzzle_flash(self, &color);
            }

            break;
        }
        default:
            self->BattlePlayerActor::update_attack();
            break;
        }
    }
}

/**
 * @brief Update the attack Maria is using, unless the player cancels it into an ability.
 *
 * The light attack from a distance changes to the one with several shots when the target is 150 units higher.
 *
 */
void BattleMariaActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) & 0xFF)
    {
        can_cancel = 1;
        return;
    }

    switch (action)
    {
    case 0xC:
        update_dash_attack(this, 15.0f);

        if (!battle_part_is_finished(&part_set))
        {
            return;
        }

        start_next_state();
        return;
    case 0xD:
        update_maria_shot(this, 2);
        return;
    case 3:
        if (action_counter2 == 0)
        {
            action_counter2 = 3;
        }

        update_maria_shot(this, action_counter2);

        if (has_shot != 0 && action_counter2 <= 5)
        {
            action_step = 0;
            action_counter2++;
            has_shot = 0;
            return;
        }

        break;
    case 4:
        this->action = 2;
        action_counter4 = 1;
    case 2:
        if (action_counter4 == 0)
        {
            FieldVec4A own_position = position;
            FieldVec4A target_position = target->position;

            if (!(own_position.y - target_position.y < 150.0f))
            {
                this->action = 3;
                func_0027F830((Battle277C90Object4*)this, (Battle277C90Object5*)target, 3);
                return;
            }

            action_counter4++;
        }

        update_maria_shot(this, 0);
        return;
    case 8:
        update_maria_shot(this, 1);
        return;
    default:
        this->BattlePlayerActor::update_attack();
        break;
    }
}

/**
 * @brief Stop the running ability when Maria is hurt, pushed or disabled or its button is used to cancel.
 * @param self Maria.
 * @param state New state.
 * @param previous_state State she leaves.
 */
void change_maria_state(BattleMariaActor* self, u8 state, s32 previous_state)
{
    if (self->ability_active != 0)
    {
        s32 new_state = state & 0xFF;

        if ((u32)(new_state - 6) > 1 && new_state != 0x10)
        {
            if (self->cancel_buttons != 0 && new_state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->ability)
            {
            case 0x2B:
                stop_laser_emission(self);
                break;
            case 0x2C:
                stop_crescent_locus(self);
                break;
            case 0x2D:
                stop_pulse_emission(self);
                break;
            case 0x2E:
                if (g_battle->status->phase <= 5)
                {
                    BattleEffect* field_effect = self->magnetic_field_effect.object;

                    if (field_effect != 0 && ((BattleMagneticFieldEffect*)field_effect)->has_started == 0)
                    {
                        self->ability_active = 0;
                        self->unkcda = 0;
                        void* field_sequencer = self->sequencer;

                        if (field_sequencer != 0)
                        {
                            schedule_sequencer_release(g_battle->app->sequencers, field_sequencer, 3);
                            self->sequencer = 0;
                        }

                        static_cast<BattleEffectOwner&>(*field_effect).release();
                        self->magnetic_field_effect.object = 0;
                    }
                }

                break;
            case 0x2F:
                stop_trident_arts(self);
                break;
            case 0x30:
                self->ability_active = 0;
                self->unkcda = 0;
                void* bullet_sequencer = self->sequencer;

                if (bullet_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, bullet_sequencer, 3);
                    self->sequencer = 0;
                }

                if (g_battle->status->phase <= 5 && self->action_step <= 1)
                {
                    BattleEffect* bullet_effect = self->gravity_bullet_effect.object;

                    if (bullet_effect != 0)
                    {
                        bullet_effect->advances_motion = 0;
                        bullet_effect->is_finished = 1;
                        self->gravity_bullet_effect.object = 0;
                    }
                }

                break;
            case 0x31:
                stop_burst_emission(self);
                break;
            case 50:
                cancel_radiation_device(self);
                break;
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

    update_player_on_state_change((Battle276C80Actor*)self, state, previous_state);
}

/**
 * @brief Update Maria, aim her gun when an attack asked for it, and end the abilities that go on by themselves after their time.
 */
void BattleMariaActor::update()
{
    if (flag546 != 0)
    {
        if (is_aiming != 0)
        {
            aim_maria_gun(this);
        }

        if (!(g_battle->status->pause_flags & 0x13))
        {
            is_aiming = 0;
            this->BattlePlayerActor::update();

            if (ability_active != 0)
            {
                switch (ability)
                {
                case 0x2E:
                    unkcc0 += g_frame_ticks;

                    if (!(unkcc0 < 263.0f))
                    {
                        ability_active = 0;
                        unkcda = 0;
                    }

                    break;
                case 0x30:
                    unkcc0 += g_frame_ticks;

                    if (!(unkcc0 < 145.0f))
                    {
                        ability_active = 0;
                        unkcda = 0;
                    }

                    break;
                case 50:
                    unkcc0 += g_frame_ticks;

                    if (!(unkcc0 < radiation_bit_duration))
                    {
                        ability_active = 0;
                        unkcda = 0;
                    }

                    break;
                }
            }
        }
    }
}

struct Battle2D8380Object
{
    s32 unk00;
    u8 unk04[0x2E9C];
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
    u8 unk2ef0[0x38];
    s32 unk2f28;
    u8 unk2f2c[0x8];
    s32 unk2f34;
    u8 unk2f38[0x8];
    s32 unk2f40;
    u8 unk2f44[0x8];
    s32 unk2f4c;
    u8 unk2f50[0x8];
    s32 unk2f58;
    u8 unk2f5c[0x8];
    s32 unk2f64;
    u8 unk2f68[0x21];
    s8 unk2f89;
    u8 unk2f8a[0x1];
    s8 unk2f8b;
};

/**
 * @brief Construct Maria without any skill effects.
 * @param self Memory of the actor.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E5900(Battle2D8380Object* self)
{
    func_002826F0((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15C2D0;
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
    self->unk2f28 = 0;
    self->unk2f34 = 0;
    self->unk2f40 = 0;
    self->unk2f4c = 0;
    self->unk2f58 = 0;
    self->unk2f64 = 0;
    self->unk2f89 = 0;
    return self;
}
