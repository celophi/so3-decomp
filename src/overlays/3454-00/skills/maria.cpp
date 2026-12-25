#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/aiming_device.h"
#include "overlays/3454-00/skills/burst_emission.h"
#include "overlays/3454-00/skills/crescent_locus.h"
#include "overlays/3454-00/skills/gravity_bullet.h"
#include "overlays/3454-00/skills/laser_emission.h"
#include "overlays/3454-00/skills/magnetic_field.h"
#include "overlays/3454-00/skills/pluto_horn.h"
#include "overlays/3454-00/skills/pulse_emission.h"
#include "overlays/3454-00/skills/radiation_device.h"
#include "overlays/3454-00/skills/trident_arts.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Find the joints of Maria's model, and the two joints that are bent when she aims her gun. */
void BattleMariaActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    gun_joint = lib_find_named_entry((LibEntryManager*)model, (char*)D_3E0BE0);
    support_joint = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E0BF0);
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

        if (func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->selected_target, 4) != 0)
        {
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action_counter4 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            FieldVec4A push = self->dodge_velocity;
            push.y = 0.0f;
            func_004CF5E0(&push);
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
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;

float func_004CCBE0(void* object0, void* object1);

struct Battle2D6F30Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleMariaActor* unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0x7];
};

struct Battle2D6F30Object5
{
    FieldVec4A unk00;
};

struct Battle2D6F30Object6
{
    u8 unk00[0x8];
};

struct Battle2D6F30Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Show the flash of a shot at Maria's gun.
 * @param self Maria.
 * @param color Color of its two emitters.
 */
void create_muzzle_flash(BattleMariaActor* self, Battle2D6F30Object5* color)
{
    Battle2D6F30Object6 effect_data;
    Battle2D6F30Object7 settings;
    FieldVec4A gun_position;
    FieldVec4A direction;
    FieldVec4A angles;
    Battle2D6F30Object8 flash_rotation;
    set_indexed_data((CachedDescriptorF2520*)&effect_data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->battle_slot]));
    settings.unk1c = 0;
    settings.unk00 = (s32)&effect_data;
    settings.unk18 = 0;
    settings.unk04 = 0x1D;
    settings.unk10 = 0;
    settings.unk08 = 30;
    settings.unk14 = 0;
    settings.unk30 = 0;
    Battle2C8E60Object7* gun_node = (Battle2C8E60Object7*)self->control_joint3;

    if (gun_node->unk61 == 0)
    {
        gun_node->func_slot60();
    }

    gun_position.x = gun_node->unk9c;
    gun_position.y = gun_node->unkac;
    float gun_z = gun_node->unkbc;
    clear_vector((LibVector4*)&angles);
    gun_position.z = gun_z;
    gun_position.w = 1.0f;
    settings.unk0c = (s32)&gun_position;
    angles.y = -1.0f;
    vu0_dot_matrix_rows((void*)gun_node->func_slot64(), &angles, &direction);
    settings.unk10 = (s32)&direction;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction, 0.0f);
    func_004CE4C0(&flash_rotation, &angles);
    settings.unk20 = self;
    settings.unk14 = (s32)&flash_rotation;
    settings.unk24 = (s32)self->target;
    s32 flash = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);
    s32 index = 0;

    if (flash != 0)
    {
        while (index < 2)
        {
            s32 emitter_index = index & 0xFF;
            Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter((u8*)((void*)(flash + 0x290)), emitter_index);

            if (emitter != 0)
            {
                emitter->unk270 = color->unk00;
            }

            index++;
        }
    }
}

class Battle2D7110Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleMariaActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0xA];
    s8 unk1e2;
    u8 unk1e3[0x75];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    float unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

struct Battle2D7110Object5
{
    FieldVec4A unk00;
};

struct Battle2D7110Object6
{
    u8 unk00[0x8];
};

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
 * @param power Power in sixteenths.
 */
void create_laser_shot(BattleMariaActor* self, s32 step_count, s32 attack_kind, float speed, float max_length, float aim_range, s32 attack_index,
                       Battle2D7110Object5* fixed_direction, u8 power)
{
    Battle2D7110Object6 shot_data;
    FieldVec4A laser_position;
    FieldVec4A direction;
    FieldVec4A angles;
    Battle2D7110Object* laser;
    float inverse_length;
    Battle2B2050Object* gun_node;
    bool has_failed;
    s32 effect_slot;
    float scale2;
    void* memory = (void*)func_00100AC0(640, 0);

    if (memory != 0)
    {
        memory = func_003C7DA0((Battle3C7DA0Object*)memory);
    }

    laser = (Battle2D7110Object*)memory;

    if (laser != 0)
    {
        laser->unk174 = (s32)self->target;
        laser->unk178 = self;
        ((Battle2B2F50Object2*)&laser->unkd0)->func_slot2C();
        laser->unk198 = attack_kind;
        laser->unk19c = attack_index;
        laser->unk276 = 1;
        laser->unk264 = max_length;

        if (max_length != 0.0f)
        {
            inverse_length = 1.0f / max_length;
        }
        else
        {
            inverse_length = 1.0f;
        }

        laser->unk268 = inverse_length;
        set_hit_flash((Battle3B4160Object*)&laser->unkd0, 20, 0);
        laser->unk258 = speed;
        laser->unk25c = aim_range;
        laser->unk260 = 0.2f * aim_range;
        laser->unk270 = step_count;
        gun_node = (Battle2B2050Object*)self->control_joint3;

        if (gun_node->unk61 == 0)
        {
            gun_node->func_slot60();
        }

        laser_position.x = gun_node->unk9c;
        laser_position.y = gun_node->unkac;
        laser_position.z = gun_node->unkbc;
        laser_position.w = 1.0f;

        if (fixed_direction != 0)
        {
            direction = fixed_direction->unk00;
        }
        else
        {
            func_004CCBE0((void*)((s32)self->sound_emitter + 0x30), &direction);
            laser->unkf0 = direction;
            laser->unk1e2 = 0;
        }

        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(laser->unk90, &angles);
        vu0_move_along_xyz(&laser_position, &laser_position, &direction, 80.0f);
        laser->unk60 = laser_position;
        set_indexed_data((CachedDescriptorF2520*)&shot_data,
                         (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->battle_slot & 0xFF & 0xFF]));
        has_failed = 1;

        if (laser->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&shot_data, 0x1C), 0, 0) & 0xFF)
        {
            effect_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), laser, 1, 2);

            if (effect_slot >= 0)
            {
                laser->unk1d4 = from_sixteenths(power);
                laser->unkd0 = 2;
                laser->unkd4 = effect_slot;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            laser->func_slot10();
            func_00121FE0(0);
        }
    }

    resident_sound_play_at(g_sound, 0x162, (ResidentSoundEmitter*)(s32)self->sound_emitter, 0, 0, 0x7F, 0);
}

class Battle2B2050Object;
class BattleActor;
class BattleEffect;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

struct Battle2A23E0Object;
struct Battle2A23E0Object2;
struct Battle2D8420Object2;
class Battle2D8AD0Object2;
class Battle2D8AD0Object4;
struct Battle2D8AD0Object7;
class Battle2D9570Object5;
class Battle2D9E70Object5;
class Battle2DA6B0Object7;
struct Battle3ADD30Object;
struct Battle3B5870Object;

extern u8 D_160CC0[];
extern u8 D_160DE0[];
extern u8 D_160E04[];
extern Battle2B7510Object D_3E03C0[];
extern u8 D_3E0C50[];
extern u8 D_3E0C68[];

float func_004CCBE0(void* object0, void* object1);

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
            update_pluto_horn_skill((Battle2D9E70Object5*)this);
            return;
        case 0x2B:
            update_laser_emission_skill((Battle2D8AD0Object4*)this);
            return;
        case 0x2C:
            update_crescent_locus_skill(this);
            return;
        case 0x2D:
            update_maria_pulse_emission((Battle2DA6B0Object7*)this);
            return;
        case 0x2E:
            update_magnetic_field_skill(this);
            return;
        case 0x2F:
            update_trident_arts_skill((Battle2D4860Object5*)this);
            return;
        case 0x30:
            update_gravity_bullet_skill((Battle2D9570Object5*)this);
            return;
        case 0x31:
            update_burst_emission_skill((Battle2D5870Object5*)this);
            return;
        case 50:
            update_radiation_device_skill((Battle2D4100Object4*)this);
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
    u8 unk00[0x2F88];
    u8 value;
};

/** @brief Clear the hits of Maria's attack and forget that she has shot. */
void BattleMariaActor::clear_attack_hits()
{
    FieldByte2F88* maria = (FieldByte2F88*)this;
    clear_actor_attack_hits(this);
    maria->value = 0;
}

struct Battle2D7720Object3 : public BattlePlayerActor
{
    u8 unk2ec0[0xB0];
    FieldVec4A unk2f70;
    Battle2B2050Object* unk2f80;
    LibTransform* unk2f84;
    u8 unk2f88[0x2];
    u8 unk2f8a;
};

struct Battle2D7720Object4
{
    float unk00[4];
};

/**
 * @brief Point Maria's gun at the target. Without the flag for exact aim the direction gets a random error.
 *
 * With the lowest flag set the other hand is moved to the gun as well.
 *
 * @param self Maria.
 */
void aim_maria_gun(Battle2D7720Object3* self)
{
    FieldVec4A gun_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A zero;
    Battle2D7720Object4 random_direction;
    FieldVec4A hand_goal;
    float spread;
    Battle2B2050Object* gun_joint = self->unk2f80;

    if (gun_joint->unk61 == 0)
    {
        gun_joint->func_slot60();
    }

    Battle2B2050Object* ready_gun_joint = self->unk2f80;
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
    func_004CCBE0((void*)((s32)self->sound_emitter + 0x30), &direction);
    turn_direction_by_yaw_pitch(&gun_position, &goal, (Battle3AE190Object*)&direction, 0.0f, 0.55850536f);

    if (!(self->unk2f8a & 0x10) && g_battle->status->pause_flags == 0)
    {
        clear_vector((LibVector4*)&zero);
        float* component = random_direction.unk00;

        for (s32 i = 0; i < 3; i++)
        {
            *component = 1.0f - 2.0f * battle_random_fraction();
            component++;
        }

        float random = battle_random_fraction();
        s32 flags = self->unk2f8a;
        float random_share = random;

        if (flags & 0x1000)
        {
            spread = 0.034906585f * random_share;
        }
        else if (flags & 0x4000)
        {
            spread = 0.08726646f + 0.12217305f * random_share;
        }
        else
        {
            spread = 0.034906585f + 0.05235988f * random_share;
        }

        turn_direction_toward(&zero, &random_direction, (Battle3ADD30Object*)&direction, spread, 1);
    }

    self->unk2f70 = direction;
    vu0_move_along_xyz(&goal, &gun_position, &direction, vector_distance(&gun_position, &goal));
    lib_solve_ik_chain((LibTransform*)self->unk2f80, (LibVector4*)&goal, 3, 3, 0, 0.33333334f);

    if (self->unk2f8a & 1)
    {
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        Battle2B2050Object* bent_gun_joint = self->unk2f80;
        hand_goal.x = bent_gun_joint->unk9c;
        hand_goal.y = bent_gun_joint->unkac;
        hand_goal.z = bent_gun_joint->unkbc;
        hand_goal.x -= 14.0f * direction.z;
        hand_goal.z += 14.0f * direction.x;
        hand_goal.w = 1.0f;
        lib_solve_ik_chain(self->unk2f84, (LibVector4*)&hand_goal, 3, 3, 0, 0.33333334f);
    }
}

struct Battle2D7B00Object4
{
    s32 unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/**
 * @brief Update one shot: turn to the target, show the flash and fire the laser at the frame listed for the shot.
 * @param self Maria.
 * @param shot Entry of the frame table. Entry 2 fires where the gun points without aiming, and can be canceled.
 */
void update_maria_shot(BattleMariaActor* self, s32 shot)
{
    FieldVec4A gun_position;
    FieldVec4A gun_direction;
    FieldVec4A axis;
    Battle2D7B00Object4 flash_color;

    if (shot != 2 || self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        u8 step = self->action_step;
        bool is_aiming = 0;

        switch (step)
        {
        case 0:
            if (!(battle_get_part_frame(&self->part_set) < D_3E03C0[shot].unk00 - 6.0f))
            {
                battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)self->target, 0.1f);

                if (shot != 2)
                {
                    is_aiming = 1;
                }

                self->action_step++;
            }

            break;
        case 1:
            if (shot != 2)
            {
                is_aiming = 1;
            }

            float frame = battle_get_part_frame(&self->part_set);
            Battle2B7510Object* timing = &D_3E03C0[shot];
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

                    gun_position.x = gun_node->unk9c;
                    gun_position.y = gun_node->unkac;
                    float gun_z = gun_node->unkbc;
                    clear_vector((LibVector4*)&axis);
                    gun_position.z = gun_z;
                    gun_position.w = 1.0f;
                    axis.y = -1.0f;
                    vu0_dot_matrix_rows((void*)gun_node->func_slot64(), &axis, &gun_direction);
                    func_004CF5E0(&gun_direction);
                    self->aim_direction = gun_direction;
                }

                self->has_shot = 1;
                create_laser_shot(self, 5, 1, 150.0f, 800.0f, 1500.0f, self->action, (Battle2D7110Object5*)&self->aim_direction, 0x10);
                self->action_step++;
            }
            else if (!(frame < shot_frame - 1.0f))
            {
                flash_color.unk04 = 255.0f;
                flash_color.unk08 = 255.0f;
                flash_color.unk0c = 128.0f;
                flash_color.unk00 = 0;
                create_muzzle_flash(self, (Battle2D6F30Object5*)&flash_color);
            }

            break;
        default:
            self->BattlePlayerActor::update_attack();
            break;
        }

        if (is_aiming)
        {
            self->is_aiming = 1;

            switch (shot)
            {
            case 0:
                if (self->is_dodge_attack == 0)
                {
                    self->aim_flags = 0;
                    return;
                }

                self->aim_flags = 0;
                break;
            case 1:
                self->aim_flags = 0;
                break;
            default:
                self->aim_flags = 0;
                break;
            }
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
        is_dodge_attack = 1;
    case 2:
        if (action_counter4 == 0)
        {
            FieldVec4A own_position = position;
            FieldVec4A target_position = target->position;

            if (!(own_position.y - target_position.y < 150.0f))
            {
                this->action = 3;
                func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, 3);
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

struct Battle2D7FF0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xC2];
    u8 unk46c;
};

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
                    Battle2D7FF0Object* field_effect = (Battle2D7FF0Object*)self->magnetic_field_effect.object;

                    if (field_effect != 0 && field_effect->unk46c == 0)
                    {
                        self->ability_active = 0;
                        self->unkcda = 0;
                        void* field_sequencer = self->sequencer;

                        if (field_sequencer != 0)
                        {
                            schedule_sequencer_release(g_battle->app->sequencers, field_sequencer, 3);
                            self->sequencer = 0;
                        }

                        field_effect->unk3a9 = 1;
                        field_effect->unk360 = 0x3EAAAAAB;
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

    self->is_dodge_attack = 0;
    update_player_on_state_change((Battle276C80Actor*)self, state, previous_state);
}

/**
 * @brief Update Maria, aim her gun when an attack asked for it, and end the abilities that go on by themselves after their time.
 */
void BattleMariaActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        if (is_aiming != 0)
        {
            aim_maria_gun((Battle2D7720Object3*)this);
        }

        s32 is_paused = (g_battle->status->pause_flags & 0x13) != 0;

        if (is_paused == 0)
        {
            is_aiming = 0;
        }

        this->BattlePlayerActor::update();

        if (is_paused == 0 && ability_active != 0)
        {
            switch (ability)
            {
            case 0x2E:
                float field_time = unkcc0 + g_frame_ticks;
                unkcc0 = field_time;

                if (!(field_time < 263.0f))
                {
                    ability_active = 0;
                    unkcda = 0;
                    return;
                }

                break;
            case 0x30:
                float bullet_time = unkcc0 + g_frame_ticks;
                unkcc0 = bullet_time;

                if (!(bullet_time < 145.0f))
                {
                    ability_active = 0;
                    unkcda = 0;
                    return;
                }

                break;
            case 50:
                float bits_time = unkcc0 + g_frame_ticks;
                unkcc0 = bits_time;

                if (!(bits_time < radiation_bit_duration))
                {
                    ability_active = 0;
                    unkcda = 0;
                }

                break;
            }
        }
    }
}

struct Battle2D8380Object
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
void* func_002D8380(Battle2D8380Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_160CC0;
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
    self->unk2f8b = 0;
    return self;
}
