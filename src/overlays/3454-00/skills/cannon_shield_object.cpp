#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/battle_root_particle.h"

/**
 * @brief Turn a missile toward a waypoint that is chosen again at a fixed interval. Far from the target the waypoint lies up to 300 units ahead with a random
 * offset, close to it the waypoint is the target.
 * @param position Position of the missile.
 * @param target_position Position of the target.
 * @param direction Direction of the flight, which is turned.
 */
void BattleCannonShieldMissile::update_homing(const FieldVec4A* position, const FieldVec4A* target_position, FieldVec4A* direction)
{
    FieldVec4A turning;
    FieldVec4A to_target;
    FieldVec4A next_waypoint;
    FieldVec4A goal;
    turning = homing_settings;
    float time_left = waypoint_timer - g_frame_ticks;
    waypoint_timer = time_left;

    if (time_left <= 0.0f)
    {
        waypoint_timer = turning.w;

        if (vector_distance(position, target_position) <= 450.0f)
        {
            waypoint = *target_position;
        }
        else
        {
            vu0_subtract_xyz(&to_target, target_position, (void*)position);
            lib_normalize_vector3((float*)&to_target);
            vu0_scale_and_add_vf2_xyz(&next_waypoint, &to_target, 300.0f);
            next_waypoint.x += 120.0f - 240.0f * battle_random_fraction();

            if (!(next_waypoint.y <= -120.0f))
            {
                next_waypoint.y -= 50.0f + 120.0f * battle_random_fraction();
            }
            else
            {
                next_waypoint.y += 60.0f - 150.0f * battle_random_fraction();
            }

            next_waypoint.z += 120.0f - 240.0f * battle_random_fraction();
            waypoint = next_waypoint;
        }
    }

    goal = waypoint;
    turn_direction_toward(position, &goal, direction, turning.x * g_frame_ticks, 0);
    turning.x += turning.y * g_frame_ticks;

    if (!(turning.y < 0.0f))
    {
        float turn_rate = turning.x;
        turning.x = ee_min(turn_rate, turning.z);
    }
    else
    {
        float turn_rate = turning.x;
        turning.x = ee_max(turn_rate, turning.z);
    }

    homing_settings = turning;
}

/**
 * @brief Fade out the cannon and stop firing.
 */
void BattleSouffleDanceEffect::fade_out_cannon_shield()
{
    fade_out_effect((BattleEffect*)this);
    state = 4;
}

class BattleRootParticle;

class BattleActor;
class LibTransform;

struct BattleMotionPlayer;

struct Battle2C74B0Object;
struct Battle2C74B0Object2;
struct Battle2C7570Object6;
struct Battle3C8A10Object6;
struct Battle3CA3C0Object;
extern const char g_ctrl03_text[];
extern const char g_ctrl05_text[];
extern const char g_ctrl04_text[];
extern const char g_ctrl06_text[];
extern const char g_ctrl07_text[];
extern const char g_dummy_shield_text[];

class Battle2C6CB0Object4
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

static inline void set_origin(BattleCannonShieldMissile* object, s32 kind, s32 index)
{
    object->set_attack(kind, index);
}

/**
 * @brief Fire one missile from a node of the cannon. A lobbed missile goes up and comes down at a random place near the cannon, the others look for the target.
 * @param node_name Name of the node the missile starts at.
 * @param is_lobbed 1 for a lobbed missile.
 * @return The missile, or null if it could not be made.
 */
void* BattleCannonShieldEffect::create_cannon_missile(const char* node_name, u8 is_lobbed)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A axis;
    FieldVec4A landing_point;
    FieldVec4A angles;
    FieldVec4A homing;
    FieldVec4A lobbed_homing;
    FieldVec4A speed_settings;
    BattleCannonShieldMissile* made;
    BattleCannonShieldMissile* missile;
    Battle2C6CB0Object4* node;
    s32 shape_data;
    bool has_failed;
    s32 effect_slot;
    BattleRootParticle* trail;

    if (g_battle->status->phase >= 6)
    {
        return 0;
    }

    made = new (0) BattleCannonShieldMissile;

    missile = made;

    if (missile != 0)
    {
        missile->target = target;
        missile->attacker = attacker;
        static_cast<BattleEffectOwner&>(*missile).link_owner();
        set_origin(missile, attack_kind, attack_index);
        node = (Battle2C6CB0Object4*)lib_find_named_entry(model, (const char*)node_name);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        position.x = node->unk9c;
        position.y = node->unkac;
        position.z = node->unkbc;
        position.w = 1.0f;
        missile->position = position;
        clear_vector((LibVector4*)&axis);
        axis.x = 1.0f;
        vu0_dot_matrix_rows((void*)node->func_slot64(), &axis, &direction);
        direction.x += direction.x * battle_random_fraction();
        direction.y -= 0.25f + 0.1f * battle_random_fraction();
        direction.z += direction.z * battle_random_fraction();

        if (is_lobbed == 1)
        {
            direction.y = -2.0f;
            landing_point = position;
            landing_point.x += 350.0f - 700.0f * battle_random_fraction();
            landing_point.z += 350.0f - 700.0f * battle_random_fraction();
            landing_point.y = get_ground_height(&landing_point);
            missile->has_fixed_goal = 1;
            missile->fixed_goal = landing_point;
            missile->hit_target_flags = 8;
        }

        lib_normalize_vector3((float*)&direction);
        missile->direction = direction;
        missile->takes_rotation_direction = 0;
        clear_vector((LibVector4*)&angles);
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&missile->rotation, (const float*)&angles);

        if (is_lobbed == 0)
        {
            homing.x = 0.1308997f;
            homing.y = 0.01134464f;
            homing.z = 0.43633232f;
            homing.w = 10.0f + 5.0f * battle_random_fraction();
            missile->set_homing(100, &homing, 100.0f);
        }
        else
        {
            lobbed_homing.x = 0.08726646f;
            lobbed_homing.y = 0.008726646f;
            lobbed_homing.z = 0.4537856f;
            lobbed_homing.w = 0.0f;
            missile->set_homing(2, &lobbed_homing, 100.0f);
        }

        speed_settings.x = 20.0f;
        speed_settings.y = 0.1f;
        speed_settings.z = 35.0f;
        missile->speed = speed_settings;
        shape_data = battle_copy_aligned(missile_shape_data, missile_shape_size);
        has_failed = 1;

        if (shape_data != 0 && missile->load((void*)missile_model_data, missile_animation_data, shape_data, 1) & 0xFF)
        {
            effect_slot = g_battle->app->effects->add(missile, 1, 2);

            if (effect_slot >= 0)
            {
                has_failed = 0;
                missile->power_rate = power_rate;
                missile->hit_mode = 1;
                missile->pool = 2;
                missile->slot = effect_slot;
                trail = trail_particles;
                missile->trail = (BattleRootParticle*)trail;
                missile->trail_kind = 1;
                missile->trail_interval = 1.0f;

                if (trail != 0)
                {
                    trail->user_count++;
                }
            }
        }

        if (has_failed)
        {
            missile->destroy();
            missile = 0;
            FlushCache(0);
        }
    }

    return missile;
}

struct Battle2C74B0Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x11F];
    Battle2C74B0Object* unk48c;
    Battle2C74B0Object2* unk490;
};

struct Battle2C74B0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2C74B0Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

/**
 * @brief Skip the rest of the shots: go to the end of the motion and let the trail and the bursts end.
 * @param self Cannon effect.
 */
void cancel_cannon_shield(Battle2C74B0Object3* self)
{
    ((BattleEffectBody*)self)->motion_player.set_frame(120.0f);
    self->unk36c = 3;
    Battle2C74B0Object* trail = self->unk48c;

    if (trail != 0)
    {
        trail->unk1dd = 1;
        self->unk48c = 0;
    }

    Battle2C74B0Object2* bursts = self->unk490;

    if (bursts != 0)
    {
        bursts->unk1dd = 1;
        self->unk490 = 0;
    }
}

struct Battle2C7520Object
{
    u8 unk00[0x36F];
    s8 unk36f;
};

/**
 * @brief Set how many missiles each of the three shots fires: one, two from level 4 and three from level 8.
 * @param self Cannon effect.
 * @param level Level of the ability.
 */
void set_cannon_shield_level(Battle2C7520Object* self, u32 level)
{
    u8 missile_level;

    switch (level)
    {
    case 0:
        missile_level = 0;
        break;
    case 3:
    case 2:
    case 1:
        missile_level = 0;
        break;
    case 7:
    case 6:
    case 5:
    case 4:
        missile_level = 1;
        break;
    default:
        missile_level = 2;
        break;
    }

    self->unk36f = missile_level;
}

struct Battle2C7570Object13
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4B];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x8F];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x8];
    s32* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0xC8];
    BattleActor* unk460;
    u8 unk464[0x10];
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    s32 unk488;
    BattleRootParticle* unk48c;
    BattleBurstEffect* unk490;
    Battle2C7570Object6* unk494[9];
};

struct Battle2C7570Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2F0];
    s32 unk360;
    u8 unk364[0x39];
    u8 unk39d;
    u8 unk39e[0xB];
    s8 unk3a9;
    u8 unk3aa[0xC6];
    FieldVec4A unk470;
    u8 unk480[0x75];
    s8 unk4f5;
    u8 unk4f6[0x2E];
    u8 unk524;
};

struct Battle2C7570Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    u8 unk44[0x8];
    s8 unk4c;
};

struct Battle2C7570Object16
{
    u8 unk00[0x208];
    s32 unk208;
};

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
struct Battle2C7570Object7Init2 : Battle2C7570Object7
{
    Battle2C7570Object7Init2()
    {
    }

    ~Battle2C7570Object7Init2();
};

struct Battle2C7570Object7Made2 : Battle2C7570Object7Init2
{
    Battle2C7570Object7Made2()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15FA70;
    unk24 = 0;
    unk30 = 0;
    unk40 = 0;
    unk4c = 0;
    }
};

struct Battle2C7570Object12Init3 : Battle2C7570Object7
{
    Battle2C7570Object12Init3()
    {
    }

    ~Battle2C7570Object12Init3();
};

struct Battle2C7570Object12Made3 : Battle2C7570Object12Init3
{
    Battle2C7570Object12Made3()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15FA70;
    unk24 = 0;
    unk30 = 0;
    unk40 = 0;
    unk4c = 0;
    }
};

/**
 * @brief Update the cannon: follow its owner, fire three shots and watch the missiles. A missile that ends in the air bursts, one that lands leaves an
 * explosion that can hit.
 */
void BattleCannonShieldEffect::update()
{
    Battle2C7570Object13* self = (Battle2C7570Object13*)this;
    FieldVec4A origin;
    FieldVec4A burst_position;
    FieldVec4A explosion_position;
    FieldVec4A last_position;
    u8 pause_mask = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    self->unk60 = self->unk460->position;
    self->unk90 = self->unk460->rotation;

    switch (self->unk36c)
    {
    case 0:
        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 71.0f))
        {
            self->unk36c = 0;
            BattleBurstEffect* made_bursts = new (0) BattleBurstEffect;
            BattleBurstEffect* bursts = made_bursts;

            if (bursts != 0)
            {
                clear_vector((LibVector4*)&origin);
                origin.w = 1.0f;
                bursts->position = origin;
                bool has_bursts_failed = 1;

                if (bursts->load((void*)self->unk474, 0, 0) & 0xFF)
                {
                    s32 bursts_slot = g_battle->app->effects->add(bursts, (s32)1, (s32)2);

                    if (bursts_slot >= 0)
                    {
                        bursts->pool = 2;
                        bursts->slot = bursts_slot;
                        bursts->set_burst_particle_sizes(3.0f, 1.7f);
                        has_bursts_failed = 0;
                    }
                }

                if (has_bursts_failed)
                {
                    bursts->destroy();
                    bursts = 0;
                    FlushCache(0);
                }
            }

            self->unk490 = bursts;
            BattleRootParticle* trail = new (0) BattleRootParticle;

            if (trail != 0)
            {
                bool has_trail_failed = 1;

                if (trail->load((void*)self->unk478, 0, 0) & 0xFF)
                {
                    s32 trail_slot = g_battle->app->effects->add(trail, (s32)1, (s32)2);

                    if (trail_slot >= 0)
                    {
                        has_trail_failed = 0;
                        trail->pool = 2;
                        trail->slot = trail_slot;
                    }
                }

                if (has_trail_failed)
                {
                    trail->destroy();
                    trail = 0;
                    FlushCache(0);
                }
            }

            self->unk48c = trail;
            self->unk494[0] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(((g_ctrl02_text)), (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[1] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl03_text, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[2] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl05_text, (u8)0);
                }
            }

            self->unk36c = 1;
        }

        break;
    case 1:
        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 94.0f))
        {
            self->unk494[3] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl03_text, (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[4] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl04_text, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[5] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl06_text, (u8)0);
                }
            }

            self->unk36c = 2;
        }

        break;
    case 2:
        if (!(((BattleEffectBody*)self)->motion_player.get_frame() < 112.0f))
        {
            self->unk494[6] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl04_text, (u8)0);

            if (self->unk36f > 0)
            {
                self->unk494[7] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl05_text, (u8)1);

                if (self->unk36f >= 2)
                {
                    self->unk494[8] = (Battle2C7570Object6*)((BattleCannonShieldEffect*)self)->create_cannon_missile(g_ctrl07_text, (u8)0);
                }
            }

            self->unk36c = 3;
            BattleRootParticle* old_trail = self->unk48c;

            if (old_trail != 0)
            {
                old_trail->is_finished = 1;
                self->unk48c = 0;
            }
        }

        break;
    default:
        if (self->unk36d == 0 && ((BattleEffectBody*)self)->motion_player.is_finished())
        {
            Battle2C7570Object16* node = (Battle2C7570Object16*)lib_find_named_entry((const LibEntryManager*)self->unk50, g_dummy_shield_text);
            node->unk208 = self->unk58;
            self->unkeb = 0;
            stop_effect_emitters(self->unk290);
            self->unk36d = 1;
        }

        if (self->unk36d != 0 && self->unk36e != 0 && !((BattleEffectOwner*)self->unk290)->has_live_particles())
        {
            ((BattleEffectOwner*)self->unk290)->release();
        }

        break;
    }

    if (self->unk36e == 0)
    {
        bool are_missiles_done = 1;

        if (g_battle->status->phase <= 5)
        {
            Battle2C7570Object6** child = self->unk494;

            for (s32 j = 0; j < 9; j++, child++)
            {
                Battle2C7570Object6* missile = *child;

                if (missile != 0)
                {
                    if (missile->unk39d == 0)
                    {
                        are_missiles_done = 0;
                    }
                    else if (missile->unk524 == 0)
                    {
                        if (self->unk490 != 0 && self->unk36c <= 3)
                        {
                            Battle2C7570Object7* burst = new (0) Battle2C7570Object7Made2;

                            if (burst != 0)
                            {
                                burst->unk10 = burst_position = missile->unk470;
                                burst->unk20 = 8.0f;
                                burst->unk2c = 1.0f;
                                burst->unk28 = 1;
                                burst->unk34 = 1;
                                burst->unk38 = 30.0f;
                                burst->unk3c = 25.0f;
                                self->unk490->add_burst((Battle3CA3C0Object*)burst);
                            }

                            s32 sound_index = ((BattleEffectOwner*)self->unk290)->find_free_sound_slot();

                            if (sound_index >= 0)
                            {
                                s32 sound = resident_sound_play_at(g_sound, 0x1BB, (LibTransform*)self->unk58, 0, 0, 0x7F, 0);
                                s32* sounds = self->unk344;

                                if (sounds != 0)
                                {
                                    sounds[sound_index] = sound;
                                }
                            }
                        }

                        missile->unk4f5 = 1;
                        missile->unk3a9 = 1;
                        missile->unk360 = 0x3EAAAAAB;
                        *child = 0;
                    }
                    else
                    {
                        BattleGeneralAttack* explosion = new (0) BattleGeneralAttack;

                        if (explosion != 0)
                        {
                            explosion->target = (void*)self->unk334;
                            explosion->attacker = (void*)self->unk338;
                            static_cast<BattleEffectOwner&>(*explosion).link_owner();
                            s32 index = self->unk35c;
                            explosion->set_attack(self->unk358, index);
                            explosion->position = explosion_position = missile->unk470;
                            s32 shape_data = battle_copy_aligned(self->unk484, self->unk488);
                            bool has_explosion_failed = 1;

                            if (shape_data != 0 && explosion->load((void*)self->unk47c, self->unk480, shape_data, 1) & 0xFF)
                            {
                                s32 explosion_slot = g_battle->app->effects->add(explosion, (s32)1, (s32)2);

                                if (explosion_slot >= 0)
                                {
                                    explosion->hit_mode = 2;
                                    explosion->pool = 2;
                                    explosion->slot = explosion_slot;
                                    has_explosion_failed = 0;
                                    explosion->power_rate = self->unk394;
                                    explosion->power = 0x40;
                                    explosion->hit_interval = 16.0f;
                                    explosion->add_window((s8)4, (float)1.0f, (float)32.0f);

                                    if (((BattleEffectOwner*)(&explosion->pool))->allocate_sound_slots(1) != 0)
                                    {
                                        s32 explosion_sound = resident_sound_play_at(g_sound, 440, explosion->sound_emitter, 0, 0, 0x7F, 0);
                                        s32* explosion_sounds = explosion->sounds;

                                        if (explosion_sounds != 0)
                                        {
                                            explosion_sounds[0] = explosion_sound;
                                        }
                                    }
                                }
                            }

                            if (has_explosion_failed)
                            {
                                explosion->destroy();
                                FlushCache(0);
                            }
                        }

                        missile->unk4f5 = 1;
                        missile->unk3a9 = 1;
                        missile->unk360 = 0x3EAAAAAB;
                        *child = 0;
                    }
                }
            }

            if (are_missiles_done && self->unk36c >= 3)
            {
                self->unk36e = 1;
                BattleBurstEffect* old_bursts = self->unk490;

                if (old_bursts != 0)
                {
                    old_bursts->is_finished = 1;
                    self->unk490 = 0;
                }
            }
        }
        else
        {
            Battle2C7570Object6** child = self->unk494;

            for (s32 i = 0; i < 9; i++, child++)
            {
                Battle2C7570Object6* flying_missile = *child;

                if (flying_missile != 0)
                {
                    if (self->unk490 != 0)
                    {
                        Battle2C7570Object7* last_burst = new (0) Battle2C7570Object12Made3;

                        if (last_burst != 0)
                        {
                            last_burst->unk10 = last_position = flying_missile->unk60;
                            last_burst->unk20 = 8.0f;
                            last_burst->unk2c = 1.0f;
                            last_burst->unk28 = 1;
                            last_burst->unk34 = 1;
                            last_burst->unk38 = 30.0f;
                            last_burst->unk3c = 25.0f;
                            self->unk490->add_burst((Battle3CA3C0Object*)last_burst);
                        }
                    }

                    flying_missile->unk4f5 = 1;
                    finish_flight((Battle3C8A10Object6*)flying_missile);
                    flying_missile->unk3a9 = 1;
                    flying_missile->unk360 = 0x3EAAAAAB;
                    *child = 0;
                }
            }

            self->unk36e = 1;
            BattleRootParticle* last_trail = self->unk48c;

            if (last_trail != 0)
            {
                last_trail->is_finished = 1;
                self->unk48c = 0;
            }

            BattleBurstEffect* last_bursts = self->unk490;

            if (last_bursts != 0)
            {
                last_bursts->is_finished = 1;
                self->unk490 = 0;
            }
        }
    }
}
#pragma pop

/** @brief Destroy the object. */
BattleCannonShieldEffect::~BattleCannonShieldEffect()
{
}

#pragma push
struct Battle2C7F70Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0x11F];
    s32 unk48c;
    s32 unk490;
    s32 unk494[1];
};

#pragma auto_inline on
/** @brief Construct the cannon effect without missiles, trail or bursts. */
BattleCannonShieldEffect::BattleCannonShieldEffect()
{
    state = 0;
    trail_particles = 0;
    burst_effect = 0;

    for (s32 i = 0; i < 9; i++)
    {
        missiles[i] = 0;
    }
}
#pragma pop

/**
 * @brief Stop Cannon Shield: release the sounds and skip the shots that are left.
 */
void BattleRogerActor::stop_cannon_shield()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleCannonShieldEffect* effect = (BattleCannonShieldEffect*)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->motion_player.set_frame(120.0f);
                effect->state = 3;
                BattleRootParticle* trail = (BattleRootParticle*)effect->trail_particles;

                if (trail != 0)
                {
                    trail->is_finished = 1;
                    effect->trail_particles = 0;
                }

                BattleBurstEffect* bursts = (BattleBurstEffect*)effect->burst_effect;

                if (bursts != 0)
                {
                    bursts->is_finished = 1;
                    effect->burst_effect = 0;
                }
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}
