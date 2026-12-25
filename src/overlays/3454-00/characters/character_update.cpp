#include "overlays/3454-00/characters/character_update.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/animation_manager.h"
#include "overlays/3454-00/characters/character_collision.h"
#include "overlays/3454-00/characters/character_condition.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element_palette.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"

class BattleActor;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle2A7900Object4;
class Battle2A7900Object5;
class Battle2A7900Object6;
class Battle2A8300Object;

extern u8 D_15ED50[];
extern u8 D_15F610[];
extern u8 D_15F8D0[];

/**
 * @brief Members of the party give no money.
 * @return Always 0.
 */
s32 BattleActor::get_money()
{
    return 0;
}

/**
 * @brief Members of the party have no reward to withhold.
 * @return Always 0.
 */
s32 BattleActor::is_reward_withheld()
{
    return 0;
}

class Battle2A7900Object8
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    u8 unkc0[0x130];
    Battle2A7900Object4* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31C];
    s8 unk530;
    u8 unk531[0x1];
    u8 unk532;
    u8 unk533;
    u8 unk534[0xC];
    union
    {
    u8 unk540;
    BattleFlagBits unk540_bits;
    };
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    u8 unk542[0x1];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    union
    {
    u8 unk545;
    BattleFlagBits unk545_bits;
    };
    u8 unk546[0x13];
    u8 unk559;
    u8 unk55a[0x3];
    u8 unk55d;
    u8 unk55e;
    u8 unk55f[0x7];
    u8 unk566;
    u8 unk567[0xC];
    u8 unk573;
    u8 unk574[0x4];
    u8 unk578;
    u8 unk579[0xE3];
    float unk65c;
    float unk660;
    float unk664;
    u8 unk668[0x4];
    float unk66c;
    float unk670;
    float unk674;
    float unk678[4];
    float unk688;
    s32 unk68c;
    u8 unk690[0x64];
    float unk6f4;
    float unk6f8;
    u8 unk6fc[0x6C];
    float unk768;
    float unk76c;
    u8 unk770[0x290];
    FieldVec4A unka00;
    FieldVec4A unka10;
    FieldVec4A unka20;
    u8 unka30[0x10];
    FieldVec4A unka40;
    FieldVec4A unka50;
    FieldVec4A unka60;
    u8 unka70[0x114];
    LibCharacterRecord* unkb84;
};

struct Battle2A7900Object4
{
    u8 unk00[0x50];
    Battle2A7900Object5* unk50;
    u8 unk54[0x3C];
    float unk90;
    u8 unk94[0x172];
    u8 unk206;
    u8 unk207[0x4];
    s8 unk20b;
};

class Battle2A7900Object5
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

    virtual void func_slot50(float* value0, float value1);
};

class Battle2A7900Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C(FieldVec4A* value0);
};

float func_004CE4C0(void* object0, const void* object1);

/** Read the frame the current motion has reached; zero without a motion. */
static inline float motion_frame(Battle2A7900Object8* self)
{
    Battle2A7900Object4* motion = self->unk1f0[self->unk213];

    if (motion == 0)
    {
        return 0.0f;
    }

    float frame = 0.0f;

    if (motion->unk50 != 0)
    {
        motion->unk50->func_slot50(&frame, motion->unk90);
    }

    return frame;
}

/** @brief Advance an actor by one frame. */
void BattleActor::update()
{
    Battle2A7900Object8* self = (Battle2A7900Object8*)this;
    bool paused = false;

    switch (self->unk578)
    {
    case 0:
        if (self->unk544_bits.is_countered == 0)
        {
            return;
        }

        self->unk578++;
    case 1:
        if (self->unk540_bits.silent_hit != 0)
        {
            if ((character_status_flags(self->unkb84) & 1) == 0 || self->unk559 != 0 || self->unk55e == 8)
            {
                self->func_slot2C();
            }
        }

        break;
    case 2:
        if (g_battle->status->phase > 8)
        {
            return;
        }

        if (g_battle->status->pause_flags & 0x3B)
        {
            paused = true;
        }

        if (!paused)
        {
            recover_fury((BattleActor*)self);
        }

        break;
    }

    float* value = self->unk678;

    for (s32 i = 0; i < 4; value++, i++)
    {
        if (!(*value <= 1000000.0f))
        {
            *value = 0.0f;
        }
    }

    if (g_battle->status->phase >= 6 && self->unk540_bits.slows_in_air == 0)
    {
        self->func_slot24();
    }

    float level = self->unk6f8;
    float limit = self->unk6f4;

    if (level < limit)
    {
        level += D_1B6688;
        level = ee_min(level, limit);
        self->unk6f8 = level;
        blend_tint((BattleActor*)self);
    }

    if (self->unk545_bits.overrides_silent_hit != 0)
    {
        return;
    }

    if (paused)
    {
        if (g_battle->status->unk08_bits.is_changing_equipment == 0)
        {
            update_trails((Battle2A2220Object5*)self);

            if (self->unk541_bits.silent_hit != 0)
            {
                update_head_tracking((BattleActor*)self);
            }
        }

        ((BattleEffectBody*)((Battle2AE610Object3*)self))->BattleEffectBody::update();
        return;
    }

    if (self->unk540_bits.silent_hit != 0 && !is_out_of_battle((const BattleObjectB84*)self))
    {
        self->func_slot50();
    }

    self->unk76c += D_1B6688;

    if (self->unk541_bits.silent_hit != 0)
    {
        update_head_tracking((BattleActor*)self);
    }

    FieldVec4A movement;
    FieldVec4A push;
    FieldVec4A target;
    FieldVec4A slowed;
    FieldVec4A ground;
    FieldVec4A place;
    FieldVec4A angles;
    clear_vector((LibVector4*)&movement);
    clear_vector((LibVector4*)&push);
    float speed;
    bool running = false;

    if (self->unk55e == 4)
    {
        speed = self->unk660 * self->unk664;
        running = true;
    }
    else if (self->unk55e == 1 || (self->unk55e == 0 && self->unk55d == 0 && g_battle->status->phase >= 4))
    {
        speed = self->unk664;
        running = true;
    }
    else
    {
        speed = self->unk65c;
    }

    if (running)
    {
        s32 effects = g_battle->status->party_effects;
        speed *= self->unk66c * self->unk670;

        if (self->unk559 == 0)
        {
            if (effects & 8)
            {
                speed += 0.05f;
            }

            if (effects & 0x10)
            {
                speed += 0.1f;
            }

            if (effects & 0x80)
            {
                speed -= 0.5f;
            }
        }
        else
        {
            if (effects & 0x20)
            {
                speed -= 0.05f;
            }

            if (effects & 0x40)
            {
                speed -= 0.1f;
            }
        }

        if (!(speed <= self->unk768))
        {
            speed = self->unk768;
        }

        if (speed < 0.3f)
        {
            speed = 0.3f;
        }

        self->unk674 = speed;
    }

    if (self->unk545_bits.touches_ground != 0 && self->unk55e == 0)
    {
        if (!(motion_frame(self) <= 0.0f))
        {
            Battle2A7900Object4* motion = self->unk1f0[self->unk213];

            if (motion != 0)
            {
                motion->unk20b = 1;
            }
        }
        else
        {
            self->unk545_bits.touches_ground = 0;
        }
    }

    advance_motion((BattlePartSet*)self->unk1f0, &movement, 0, speed);

    if (self->unk55e == 1)
    {
        follow_path((Battle29F7F0Object2*)self, &movement, (Battle29F7F0Object4*)&target);

        if (self->unk566 == 1)
        {
            movement.x = target.x - self->unk60.x;
            movement.y = target.y - self->unk60.y;
            movement.z = target.z - self->unk60.z;
        }
    }

    self->unka20 = self->unk60;

    if (!(motion_frame(self) <= 0.0f))
    {
        rotate_movement_to_actor(self, &movement, &push);

        if (self->unk55e == 0xF)
        {
            if (self->unk573 == 1)
            {
                clear_vector((LibVector4*)&movement);
            }
            else
            {
                movement.x *= 0.38f;
                movement.y *= 0.38f;
                movement.z *= 0.38f;
                movement.w *= 0.38f;
                slowed = movement;
            }
        }
    }

    push = self->unka40;
    clear_vector((LibVector4*)&self->unka40);

    if (self->unk55e == 4)
    {
        Battle2A7900Object6* world = (Battle2A7900Object6*)g_battle->app->camera;
        world->func_slot1C(&movement);
        world->func_slot1C(&push);
    }

    if (self->unk543_bits.has_experience_bonus == 0)
    {
        float x = push.x;
        float z = push.z;
        x = ee_abs(x);
        z = ee_abs(z);

        if (!(x <= 0.001f) || !(z <= 0.001f))
        {
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &push, 0.0f);
            func_004CE4C0(&self->unka00, &angles);
            self->unka10 = self->unk90;
            self->unk688 = 0.25f;
            self->unk68c = 0;
            float angle = self->unk90.z * self->unka00.z + (self->unk90.x * self->unka00.x + self->unk90.y * self->unka00.y) + self->unk90.w * self->unka00.w;
            angle = func_004CD010(angle);
            self->unk688 = 0.5f * angle / 3.1415927f;
        }
    }
    else
    {
        self->unk543_bits.has_experience_bonus = 0;
    }

    Battle2A7900Object4* motion = self->unk1f0[self->unk213];

    if ((motion == 0 ? false : motion->unk206) && self->unk55e != 0x10)
    {
        self->unk544_bits.slows_in_air = 0;
        self->unk530 = 0;
        self->unk532 = 0;
        self->unka0.y = 0.0f;
    }
    else
    {
        self->unk532 = 1;
    }

    float ticks = g_battle->frame_step;

    if (self->unk532 != 0 && self->unk533 == 0 && self->unk544_bits.ignores_gravity == 0)
    {
        if (!(ticks < 1.0f))
        {
            s32 count = (s32)ticks;

            for (s32 i = 0; i < count; i++)
            {
                self->unka0.y += 0.98f;
                movement.y += self->unka0.y;
            }
        }
        else
        {
            self->unka0.y += 0.98f * ticks;
            movement.y += self->unka0.y * ticks;
        }
    }
    else
    {
        movement.y += self->unka0.y;
    }

    movement.x += self->unka0.x * ticks;
    movement.z += self->unka0.z * ticks;
    update_actor_footsteps((Battle2A1520Object5*)self, &movement);
    test_movement((BattleActor*)self, &movement, 0, 1);
    self->unk60.x += movement.x;
    self->unk60.y += movement.y;
    self->unk60.z += movement.z;
    place = self->unk60;
    ground = self->unk60;
    update_face((BattleActor*)self);
    update_ground_contact((Battle2A2610Object4*)self);
    update_trails((Battle2A2220Object5*)self);
    ((BattleEffectBody*)((Battle2AE610Object3*)self))->BattleEffectBody::update();
    clear_vector((LibVector4*)&self->unkb0);
    self->unkb0.w = 1.0f;
    self->unka60 = self->unka50;
    self->unka50 = movement;
}

struct Battle2A8300Object2
{
    s32 unk00;
    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0xA44];
    u8 unkaa0[112];
    s32 unkb10;
    u8 unkb14[0xA8];
    Battle2A8300Object* unkbbc[1];
};

class Battle2A8300Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy an actor.
 * @param self Actor to destroy.
 * @param flags Positive to free the memory.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_actor(Battle2A8300Object2* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F8D0;

        for (s32 i = 0; i < 4; i++)
        {
            Battle2A8300Object* target = self->unkbbc[i];

            if (target != 0)
            {
                lib_object_detach_owner(target);
                self->unkbbc[i]->func_slot10();
                self->unkbbc[i] = 0;
            }
        }

        free_tint_palettes((Battle2817A0Object2*)self);
        resident_sound_iclear_target(g_sound, self->unk58);

        if (self->unkaa0 != 0)
        {
            self->unkb10 = (s32)D_15F628;
        }

        destroy_actor_body((Battle2700B0Object2*)self, 0);

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2A83F0Object
{
    s32 unk00;
};

/** @brief Construct an actor with plain rates, full timers cleared, no target and no action data. */
// TODO: The vtables of the parts at 0xB10 and 0xB20 are stored by hand; give them their classes.
BattleActor::BattleActor()
{
    unkb10 = (s32)D_15F628;
    unkab8 = 45.0f;
    unkab0 = 0.34906584f;
    unkabc = 11.5f;
    ground_path = (s32)D_15ED50;
    ground_path = (s32)D_15F610;
    turn_ticks = 0.0f;
    clear_vector((LibVector4*)&turn_target_rotation);
    turn_target_rotation.w = 1.0f;
    clear_vector((LibVector4*)&turn_start_rotation);
    turn_start_rotation.w = 1.0f;
    clear_vector((LibVector4*)&look_direction);
    look_direction.z = 1.0f;
    look_direction.w = 1.0f;
    clear_vector((LibVector4*)&previous_position);
    clear_vector((LibVector4*)&last_movement);
    clear_vector((LibVector4*)&previous_movement);
    clear_vector((LibVector4*)&path_movement);
    clear_vector((LibVector4*)&destination);
    target = 0;
    item_thief = 0;
    state = 0;
    next_state = 0;
    enemy_kind = 0;
    controller = 0;
    action = 0xFF;
    previous_action = 0xFF;
    step_motion = 0;
    movement_step = 0;
    last_hp_damage = 0;
    last_mp_damage = 0;
    delayed_damage_head = 0;
    delayed_damage_tail = 0;
    memset(delayed_damage, 0, 640);
    disable_flags = 0;
    unk5b8 = 0;
    attack_bonus = 0;
    defense_bonus = 0;
    agility_bonus = 0;
    hit_bonus = 0;
    unk5e0 = 0;
    stamina_bonus = 0;
    luck_bonus = 0;
    factor_flags = 0;
    factor_flags2 = 0;
    factor_flags3 = 0;
    factor_flags4 = 0;
    item_effect_flags = 0;
    reaction_step = 0;
    cast_ability = 0;
    unk565[0] = 0x80;
    defeat_resistance = 0x30;
    debuff_resistance = 0x80;
    status_resistance = 0x80;
    unk567[0] = 0xFF;
    weight = 0;
    gauge_bonus = 0;
    echo_count = 0;
    regeneration_count = 0;
    survive_chance = 0;
    aura_break_fury_loss = 0;
    Battle2A83F0Object* action_entry = (Battle2A83F0Object*)action_data;
    aura_break_fury_damage = 0;
    defeat_fury_bonus = 0;
    fury_cost_bonus = 0;
    fury_cost_rate = 0x100;
    attack_rate = 0x100;
    fury_recovery_rate = 0x100;
    mp_recovery_percent = 0;
    hp_damage_avoid_chance = 0;
    mp_damage_avoid_chance = 0;
    stun_resistance = 0;
    critical_bonus = 0;
    path_state = 0;
    attack_elements = 0;
    base_cast_delay = 90;
    cast_delay = base_cast_delay;
    down_time = 30;
    height = 0.0f;
    motion_speed = 1.0f;
    run_input_rate = 1.0f;
    walk_speed = 1.0f;
    equipment_speed_rate = 1.0f;
    reaction_motion_speed = 1.0f;
    slow_rate = 1.0f;
    max_reach = 0.0f;
    min_reach = 0.0f;
    flight_height = 0.0f;
    escape_delay = 0.0f;
    stun_timer = 0.0f;
    brief_invincibility_timer = 0.0f;
    invincibility_timer = 0.0f;
    aura_timer = 0.0f;
    miss_effect_timer = 0.0f;
    attack_recovery_timer = 0.0f;
    fury_recovery_delay = 0.0f;
    paralysis_timer = 0.0f;
    confusion_timer = 0.0f;
    freeze_timer = 0.0f;
    silence_timer = 0.0f;
    down_invincibility_timer = 0.0f;
    dodge_invincibility_cooldown = 0.0f;
    confusion_damage_timer = 0.0f;
    poison_damage_timer = 0.0f;
    approach_time = 200.0f;
    approach_timer = 200.0f;
    tint_duration = 0.0f;
    tint_time = 0.0f;
    attack_boost_timer = 0.0f;
    defense_boost_timer = 0.0f;
    all_boost_timer = 0.0f;
    magic_guard_timer = 0.0f;
    defense_down_timer = 0.0f;
    slow_timer = 0.0f;
    anger_timer = 0.0f;
    unk718 = 0.0f;
    regeneration_timer = 0.0f;
    hesitation_timer = 0.0f;
    free_mp_cost_timer = 0.0f;
    free_hp_cost_timer = 0.0f;
    doom_timer = 0.0f;
    attack_ban_timer = 0.0f;
    max_movement_speed = 1.45f;
    battle_time = 0.0f;
    movement_speed = 1.0f;
    unkc0 = 1;
    tint_palette_count = 0;
    unkb48 = 0;
    unkb4c[0] = 0;
    unkb4c[1] = 0;
    unkb4c[2] = 0;
    unkb4c[3] = 0;
    unkb4c[4] = 0;
    unkb4c[5] = 0;
    unkb4c[6] = 0;
    unkb4c[7] = 0;
    unkb4c[8] = 0;
    unkb4c[9] = 0;
    unkb4c[10] = 0;
    unkb4c[11] = 0;
    unkb4c[12] = 0;
    unkb4c[13] = 0;
    footstep_effect_size = 0.0f;
    downed_motion_frame = 0.0f;
    unk540_bits.ignores_invincibility = 0;
    unk540_bits.overrides_silent_hit = 0;
    unk540_bits.silent_hit = 0;
    unk540_bits.has_experience_bonus = 0;
    unk540_bits.slows_in_air = 0;
    unk540_bits.is_countered = 0;
    unk540_bits.touches_ground = 0;
    unk540_bits.ignores_gravity = 0;
    unk541_bits.ignores_invincibility = 0;
    unk541_bits.overrides_silent_hit = 0;
    unk541_bits.silent_hit = 0;
    unk541_bits.has_experience_bonus = 0;
    unk541_bits.touches_ground = 0;
    unk541_bits.ignores_gravity = 0;
    unk542_bits.ignores_invincibility = 0;
    unk542_bits.overrides_silent_hit = 0;
    unk542_bits.silent_hit = 0;
    unk543_bits.overrides_silent_hit = 0;
    unk543_bits.silent_hit = 0;
    unk543_bits.has_experience_bonus = 0;
    unk542_bits.has_experience_bonus = 0;
    unk542_bits.slows_in_air = 0;
    unk542_bits.touches_ground = 0;
    unk542_bits.ignores_gravity = 0;
    unk543_bits.ignores_invincibility = 0;
    unk542_bits.is_countered = 0;
    unk544_bits.slows_in_air = 0;
    unk544_bits.is_countered = 0;
    unk544_bits.touches_ground = 0;
    unk544_bits.ignores_gravity = 0;
    unk545_bits.ignores_invincibility = 0;
    unk545_bits.overrides_silent_hit = 0;
    unk543_bits.ignores_gravity = 0;
    unk544_bits.ignores_invincibility = 0;
    unk545_bits.silent_hit = 0;
    unk545_bits.has_experience_bonus = 0;
    unk546_bits.overrides_silent_hit = 0;
    unk543_bits.is_countered = 1;
    unk545_bits.slows_in_air = 0;
    unk545_bits.touches_ground = 0;
    unk545_bits.ignores_gravity = 0;
    unk545_bits.is_countered = 1;
    unk544_bits.overrides_silent_hit = 0;
    unk544_bits.silent_hit = 0;
    unk544_bits.has_experience_bonus = 0;
    unk546_bits.ignores_invincibility = 0;
    eyelid_shape = 0;
    face_shape = 0;
    mouth_shape = 0;
    aura_effect = 0;
    cast_effect = 0;
    stun_effect = 0;
    paralysis_effect = 0;
    confusion_effect = 0;
    poison_effect = 0;
    freeze_effect = 0;
    sequencer = 0;
    action_step = 0;
    life_step = 0;
    action_timer = 0.0f;
    action_counter2 = 0;
    unk579[0] = 0;
    action_value = 0.0f;
    action_counter3 = 0;
    unk579[1] = 0;
    action_value2 = 0.0f;
    action_counter4 = 0;
    unk579[2] = 0;
    action_value3 = 0.0f;

    for (s32 i = 0; i < 0x24; i++)
    {
        action_entry->unk00 = 0;
        action_entry++;
    }

    elemental_responses[0] = 0;
    elemental_responses[1] = 0;
    elemental_responses[2] = 0;
    elemental_responses[3] = 0;
    is_foot_down = 1;
    was_foot_down = 1;
    footstep_timer = 8.0f;
    are_feet_down[0] = 1;
    were_feet_down[0] = 1;
    footstep_timers[0] = 8.0f;
    are_feet_down[1] = 1;
    were_feet_down[1] = 1;
    footstep_timers[1] = 8.0f;
    are_feet_down[2] = 1;
    were_feet_down[2] = 1;
    footstep_timers[2] = 8.0f;
    are_feet_down[3] = 1;
    were_feet_down[3] = 1;
    footstep_timers[3] = 8.0f;
    are_feet_down[4] = 1;
    were_feet_down[4] = 1;
    footstep_timers[4] = 8.0f;
    appearance_delay = 6;
    voice_set = -1;
    cast_slot = -1;
    attack_boost = 0;
    voice_index = 0;
    voice_handles[0] = -1;
    voice_handles[1] = -1;
}
