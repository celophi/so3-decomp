#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/roger.h"

class Battle2B5570Object;
class BattleActor;

struct BattleMotionPlayer;

struct Battle2C8A10Object3;
struct Battle2C8C60Object;
struct Battle2C8C60Object4;
struct Battle3C92E0Object;
struct Battle3C92E0Object2;

struct Battle2C8A10Object5
{
    FieldVec4A unk00;
};

struct Battle2C8A10Object3
{
    u8 unk00[0x2FE1];
    s8 unk2fe1;
    u8 unk2fe2[0x30];
    s8 unk3012;
};

struct Battle2C8A10Object2Init2 : Battle2C7570Object7
{
    Battle2C8A10Object2Init2()
    {
    }

    ~Battle2C8A10Object2Init2();
};

struct Battle2C8A10Object2Made2 : Battle2C8A10Object2Init2
{
    Battle2C8A10Object2Made2()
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
 * @brief Show a burst where the shell hits, apply the hit and tell Roger that the shell has landed.
 * @param self Shell.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleStreamAttackShell::hit_actor_with_stream_shell(s32 origin, Battle2C8A10Object5* contact_point, s32 actor)
{
    bool has_failed;
    BattleBurstEffect* bursts = new (0) BattleBurstEffect;

    if (bursts != 0)
    {
        FieldVec4A bursts_position;
        clear_vector((LibVector4*)&bursts_position);
        bursts_position.w = 1.0f;
        bursts->position = bursts_position;
        has_failed = 1;

        if (bursts->load((void*)burst_data, 0, 0) & 0xFF)
        {
            s32 effect_slot = g_battle->app->effects->add(bursts, 1, 2);

            if (effect_slot >= 0)
            {
                bursts->pool = 2;
                bursts->slot = effect_slot;
                bursts->set_burst_particle_sizes(3.0f, 1.7f);
                has_failed = 0;
                Battle2C7570Object7* burst = new (0) Battle2C8A10Object2Made2;

                if (burst != 0)
                {
                    burst->unk10 = contact_point->unk00;
                    burst->unk20 = 8.0f;
                    burst->unk2c = 1.0f;
                    burst->unk28 = 1;
                    burst->unk34 = 1;
                    burst->unk38 = 30.0f;
                    burst->unk3c = 25.0f;
                    bursts->add_burst((Battle3CA3C0Object*)burst);
                }

                bursts->is_finished = 1;
            }
        }

        if (has_failed)
        {
            bursts->destroy();
            FlushCache(0);
        }
    }

    hit_actor_with_model_flight((Battle3C92E0Object*)this, origin, (Battle3C92E0Object2*)contact_point, (void*)actor);
    Battle2C8A10Object3* caster = (Battle2C8A10Object3*)attacker;

    if (battle_get_side((BattleActor*)caster, caster) == 0)
    {
        ((Battle2C8A10Object3*)attacker)->unk2fe1 = 1;
        return;
    }

    ((Battle2C8A10Object3*)attacker)->unk3012 = 1;
}

struct Battle2C8C60Object3
{
    FieldVec4A unk00;
};

struct Battle2C8C60Object2
{
    u8 unk00[0x338];
    Battle2C8C60Object* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0xDC];
    Battle2C8C60Object4* unk474[11];
    s32 unk4a0;
};

struct Battle2C8C60Object
{
    u8 unk00[0x541];
    u8 has_played_escape_voice : 1;
    u8 is_defeat_handled : 1;
    u8 tracks_with_head : 1;
    u8 has_experience_bonus : 1;
    u8 has_aura : 1;
    u8 unk541_5 : 1;
    u8 overrides_knockback : 1;
    u8 overrides_hit_sound : 1;
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543[0x79];
    s32 unk5bc;
    u8 unk5c0[0x4];
    s32 unk5c4;
    s32 unk5c8;
    u8 unk5cc[0x168];
    float unk734;
    float unk738;
};

struct Battle2C8C60Object4
{
    u8 unk00[0xA0];
    FieldVec4A unka0;
};

/**
 * @brief Hit an actor with a strong push to the side, and keep it in the list of actors the shell can follow.
 * @param self Attack effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_stream_attack(Battle2C8C60Object2* self, s32 origin, Battle2C8C60Object3* contact_point, Battle2C8C60Object4* actor)
{
    FieldVec4A hit_position;
    FieldVec4A velocity;
    FieldVec4A zero;
    FieldVec4A sine_cosine;
    hit_position = contact_point->unk00;
    Battle2C8C60Object* caster = self->unk338;
    caster->overrides_knockback = 1;
    caster->overrides_knockback_resistance = 1;
    caster->unk542_2 = 1;
    caster->overrides_hit_sound = 1;
    caster->unk734 = 55.0f;
    caster->unk738 = 95.0f;
    caster->unk5c4 = 0x20;
    caster->unk5c8 = 0xFF;
    caster->unk5bc = 0x171;
    battle_apply_attack_hit(caster, actor, &hit_position, self->unk358, self->unk35c, (void*)origin, (s32)(self->unk394 * self->unk390), 0, 0);
    velocity = actor->unka0;
    clear_vector((LibVector4*)&zero);
    float angle = battle_get_angle_between(&zero, &velocity, 0);
    angle -= 1.1868238f;
    lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
    velocity.x = 18.0f * sine_cosine.z;
    velocity.z = 18.0f * sine_cosine.w;
    actor->unka0 = velocity;
    caster->overrides_knockback = 0;
    caster->overrides_knockback_resistance = 0;
    caster->unk542_2 = 0;
    caster->overrides_hit_sound = 0;
    self->unk474[self->unk4a0] = actor;
    self->unk4a0++;
}

class Battle2C8E60Object3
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
    u8 unkd8[0x9C];
    BattleActor* unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x80];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

static inline void set_origin(Battle2C8E60Object3* object, s32 kind, s32 index)
{
    object->unk198 = kind;
    object->unk19c = index;
}

static inline void set_origin(BattleStreamAttackShell* object, s32 kind, s32 index)
{
    object->set_attack(kind, index);
}

/**
 * @brief Update the attack effect: fire five lasers in a fan, test the blow, and last shoot a shell after an actor the blow has hit.
 */
void BattleStreamAttackEffect::update()
{
    FieldVec4A origin;
    FieldVec4A aim_point;
    FieldVec4A aim_direction;
    FieldVec4A zero;
    FieldVec4A sine_cosine;
    FieldVec4A laser_direction;
    FieldVec4A laser_angles;
    FieldVec4A laser_position;
    FieldVec4A homing;
    FieldVec4A shell_position;
    FieldVec4A shell_direction;
    FieldVec4A axis;
    FieldVec4A shell_speed;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    BattleEffect::update();

    if (is_fading)
    {
        return;
    }

    switch (third_step)
    {
    case 0:
        if (!(motion_player.get_frame() < 38.0f))
        {
            hit_actor_count = 0;
            has_shell_target = 0;

            if (g_battle->status->phase < 5)
            {
                if (!get_emitter_position((BattleEffectOwner*)&pool, &origin, 3))
                {
                    origin = position;
                    origin.y -= 70.0f;
                }

                BattleActor* target_actor = (BattleActor*)target;
                BattleActor* attacker = (BattleActor*)this->attacker;
                aim_point = target_actor->position;
                float height = target_actor->height;
                aim_point.y -= 0.65f * height;
                aim_direction = direction;
                turn_direction_by_yaw_pitch(&origin, &aim_point, (FieldVec4A*)&aim_direction, 0.0f, 1.0471976f);
                clear_vector((LibVector4*)&zero);
                float angle = battle_get_angle_between(&zero, &aim_direction, 0) - 0.5235988f;
                float step = 0.2617994f;

                for (s32 i = 0; i < 5; i++)
                {
                    BattleGeneralLaser* laser = new (0) BattleGeneralLaser;

                    if (laser != 0)
                    {
                        laser->target = target_actor;
                        laser->attacker = attacker;
                        static_cast<BattleEffectOwner&>(*laser).link_owner();
                        set_effect_origin(laser, attack_kind, attack_index);
                        laser->stretches = 1;
                        laser->max_length = 350.0f;
                        laser->inverse_max_length = 0.0028571428f;
                        set_hit_flash((BattleEffectOwner*)&laser->pool, 20, 0);
                        laser->speed = 100.0f;
                        laser->range = 800.0f;
                        laser->ray_radius = 160.0f;
                        laser->step_count = 3;
                        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                        clear_vector((LibVector4*)&laser_direction);
                        laser_direction.x = sine_cosine.z;
                        laser_direction.z = sine_cosine.w;
                        lib_normalize_vector3((float*)&laser_direction);
                        clear_vector((LibVector4*)&laser_angles);
                        lib_direction_angles_xz((LibVector4*)&laser_angles, (const LibVector4*)&laser_direction, 0.0f);
                        lib_quaternion_from_euler((FieldVec4B*)&laser->rotation, (const float*)&laser_angles);
                        vu0_move_along_xyz(&laser_position, &origin, &laser_direction, 80.0f);
                        laser->position = laser_position;
                        bool has_laser_failed = 1;

                        if (laser->load((void*)laser_model_data, 0, 0) & 0xFF)
                        {
                            s32 laser_slot = g_battle->app->effects->add(laser, 1, 2);

                            if (laser_slot >= 0)
                            {
                                has_laser_failed = 0;
                                laser->power_rate = power_rate;
                                laser->pool = 2;
                                laser->slot = laser_slot;
                            }
                        }

                        if (has_laser_failed)
                        {
                            laser->destroy();
                            laser = 0;
                            FlushCache(0);
                        }
                    }

                    angle += step;
                }
            }

            hit_interval = 15.0f;
            hit_mode = 2;
            third_step++;
        }

        break;
    case 1:
        if (!(motion_player.get_frame() < 82.0f))
        {
            third_step++;
        }

        break;
    case 2:
        test_effect_hit((BattleEffectOwner*)&pool, (void*)(s32)&position, 3, 4);

        if (!(motion_player.get_frame() < 89.0f))
        {
            third_step++;
        }

        break;
    case 3:
        if (!(motion_player.get_frame() < 130.0f))
        {
            bool was_target_hit = 0;

            for (s32 i = 0; i < hit_actor_count; i++)
            {
                if (hit_actors[i] == target)
                {
                    was_target_hit = 1;
                    has_shell_target = 1;
                    break;
                }
            }

            if (!was_target_hit && hit_actor_count > 0)
            {
                target = hit_actors[0];
                has_shell_target = 1;
            }

            third_step++;
        }

        break;
    case 4:
        if (!(motion_player.get_frame() < 140.0f))
        {
            if (g_battle->status->phase < 5)
            {
                BattleStreamAttackShell* shell = new (0) BattleStreamAttackShell;

                if (shell != 0)
                {
                    shell->target = target;
                    shell->attacker = this->attacker;
                    static_cast<BattleEffectOwner&>(*shell).link_owner();
                    set_effect_origin(shell, attack_kind, attack_index);

                    if (has_shell_target)
                    {
                        homing.x = 0.11344640f;
                        homing.y = 0.017453292f;
                        homing.w = 0.0f;
                        homing.z = 0.20943952f;
                        shell->set_homing(2, &homing, 12.0f);
                    }
                    else
                    {
                        shell->set_homing(0, 0, 0.0f);
                    }

                    shell->deletes_itself = 1;
                    shell->end_mode = 1;
                    shell->end_limit = 800.0f;
                    LibTransform* node = (LibTransform*)lib_find_named_entry(model, g_dummy_box01_text);

                    if (!node->matrix_ready)
                    {
                        node->update_transform_matrix();
                    }

                    shell_position.x = node->transform.m[0][3];
                    shell_position.y = node->transform.m[1][3];
                    shell_position.z = node->transform.m[2][3];
                    shell_position.w = 1.0f;
                    shell->position = shell_position;
                    clear_vector((LibVector4*)&axis);
                    axis.y = -1.0f;
                    vu0_dot_matrix_rows((void*)node->get_transform_matrix(), &axis, &shell_direction);
                    shell->direction = shell_direction;
                    shell->takes_rotation_direction = 0;
                    set_vector((LibVector4*)&shell_speed, 55.0f, 0.0f, 55.0f, 0.0f);
                    shell->speed = shell_speed;
                    s32 shape_data = battle_copy_aligned(shell_shape_data, shell_shape_size);
                    bool has_shell_failed = 1;

                    if (shape_data != 0 && shell->load((void*)shell_model_data, shape_data, 1) & 0xFF)
                    {
                        s32 shell_slot = g_battle->app->effects->add(shell, 1, 2);

                        if (shell_slot >= 0)
                        {
                            has_shell_failed = 0;
                            shell->power_rate = power_rate;
                            shell->burst_data = burst_data;
                            shell->hit_line_radius = 15.0f;
                            shell->hits_along_path = 1;
                            shell->hit_mode = 1;
                            shell->pool = 2;
                            shell->slot = shell_slot;
                            shell->hit_override.knockback_forward = 40.0f;
                            shell->hit_override.knockback_up = 20.0f;
                            shell->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK;
                            shell->hit_override.sound = 0x1BB;
                            shell->hit_override_flags |= HIT_OVERRIDES_SOUND;
                            shell->hit_override.knockback_resistance = 0x20;
                            shell->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK_RESISTANCE;
                            shell->hit_override.down_chance = 0xFF;
                            shell->hit_override_flags |= HIT_OVERRIDES_DOWN_CHANCE;
                            shell->power = 0x180;
                        }
                    }

                    if (has_shell_failed)
                    {
                        shell->destroy();
                        shell = 0;
                        FlushCache(0);
                    }
                }
            }

            third_step++;
        }

        break;
    }
}

/**
 * @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out.
 */
void BattleRogerActor::stop_stream_attack()
{
    ability_active = 0;
    release_sequencer(3);

    for (s32 i = 0; i < 2; i++)
    {
        Battle2B5570Object* model = (Battle2B5570Object*)axe_shapes[i];

        if (model != 0)
        {
            model->func_slot84(0);
            FieldVec4A color = model->unk570;
            color.w = 128.0f;
            model->unk570 = color;
            model->func_slot8C();
        }
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}
