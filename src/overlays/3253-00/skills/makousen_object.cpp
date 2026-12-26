#include "overlays/3253-00/skills/makousen_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"

void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

extern float D_1B60E8[2];

/** @brief Find the two breath models of the effect, once its model exists. */
void BattleMakousenEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    breath_nodes[0] = (MakousenBreath*)func_004A1120(model, (const char*)D_3E46C0);
    breath_nodes[1] = (MakousenBreath*)func_004A1120(model, (const char*)D_3E46D0);
}

/** Settings of the drained particles. */
struct MakousenParticleParams
{
    FieldVec4A position;
    u8 unk10[0x4];
    float unk14;
    u8 unk18[0x8];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x14];
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c[0x24];
    s32 texture;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x10];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0xC];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    s32 unk10c;
    float unk110;
    float unk114;
    s32 unk118;
    u8 unk11c;
    u8 unk11d;
    u8 unk11e;
    u8 unk11f[0x1];
    u8 unk120;
    u8 unk121[0x5];
    u8 unk126;
    u8 unk127[0x9];
};

/** The members of the spark model that say what a drained particle gives to its receiver. */
struct MakousenDrainRequest
{
    u8 unk00[0xB30];
    FieldVec4A position;
    u8 unkb40[0x40];
    FieldVec4A unkb80;
    s32 unkb90;
    u8 unkb94[0x1C];
    void* receiver;
    s32 hp_change;
    s32 mp_change;
};

/**
 * @brief Create the particle emitter of the effect. It also shows what is drained from the victims.
 */
void BattleMakousenEffect::create_makousen_particles()
{
    BattleSparkEmitter* emitter = create_spark_emitter(304, D_3E46E0);

    if (emitter != 0)
    {
        BattleSparkSettings params;
        emitter->set_default_settings(&params);
        params.position = position;
        params.position.y -= 150.0f;
        particle_position = params.position;
        params.position_range.y = -0.5f;
        params.emission_flags = 0x40;
        params.color.x = 112.0f;
        params.color.y = 80.0f;
        params.color.z = 128.0f;
        params.color.w = 128.0f;
        params.emission_rate = 1.0f;
        params.primitive = 3;
        params.start_radius = 0;
        params.image_file = g_battle->app->effect_textures->get_texture();
        params.image_index = 0xB;
        params.velocity.x = 10.0f;
        params.velocity.y = 0.2f;
        params.velocity.z = 30.0f;
        params.spin_speed.x = 0.008726646f;
        params.spin_speed.y = 0.0038397243f;
        params.spin_speed.z = 0.48869219f;
        params.alpha_speed = 50.0f;
        params.alpha_acceleration = 300.0f;
        params.width = 2.5f;
        params.height = 2.5f;
        params.trail_kind = 3;
        params.trail_step = 1.0f;
        params.spark_count = 30;
        params.trail_length = 1;
        params.tail_line.start_color.x = 80.0f;
        params.tail_line.start_color.y = 80.0f;
        params.tail_line.start_color.z = 128.0f;
        params.tail_line.start_color.w = 96.0f;
        params.tail_line.end_color.x = 80.0f;
        params.tail_line.end_color.y = 80.0f;
        params.tail_line.end_color.z = 128.0f;
        params.tail_line.end_color.w = 0;
        params.tail_line.start_width = 3.0f;
        params.tail_line.end_width = 2.0f;
        params.tail_line.point_count = 20;
        params.tail_line.has_opacity = 1;
        params.tail_line.scales_with_distance = 0;
        params.tail_line.pause_mask = 0;
        params.has_tail_lines = 1;
        params.flies_to_target = 1;

        if (emitter->create_model(&params) == 0)
        {
            delete emitter;

            emitter = 0;
            FlushCache(0);
        }
    }

    this->emitter = emitter;

    if (emitter == 0)
    {
        battle_show_debug_text(new (355, D_3E46E0) BattleDebugText, D_3E4700);
    }
}

/**
 * @brief Let a particle carry drained points to their receiver.
 * @param emitter Emitter of the particles.
 * @param position Position of the victim.
 * @param velocity Starting speed.
 * @param receiver Actor that gets the points.
 * @param hp_change HP to take from the receiver, negative to give.
 * @param mp_change MP to take from the receiver, negative to give.
 */
static inline void emit_drained_points(BattleSparkEmitter* emitter, const FieldVec4A& position, const FieldVec4A& velocity, void* receiver, s32 hp_change,
                                       s32 mp_change)
{
    MakousenDrainRequest* request = (MakousenDrainRequest*)emitter->model;
    request->position = position;
    request->unkb90 = 0;
    request->unkb80 = velocity;
    request->receiver = receiver;
    request->hp_change = hp_change;
    request->mp_change = mp_change;
    ((BattleSparkModel*)emitter->model)->update_emission();
}

/** @brief Update the effect. It damages actors in reach at random and gives the lost HP and MP to its owner. */
void BattleMakousenEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();

        for (s32 i = 0; i < 2; i++)
        {
            MakousenBreath* breath = breath_nodes[i];

            if (breath != 0)
            {
                float phase = scroll_phases[i] + g_frame_ticks * D_1B60E8[i];

                if (!(phase <= 1.0f))
                {
                    phase -= 1.0f;
                }

                scroll_phases[i] = phase;
                breath->scroll_phase = phase;
            }
        }

        switch (state)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 60.0f))
            {
                state = 1;
                create_makousen_particles();
            }

            break;
        case 1:
            if (is_fading != 0 || g_battle->status->phase >= 6)
            {
                state = 3;
            }
            else
            {
                FieldVec4A center = position;
                MakousenVictim* victim = victims;
                s32 count = victim_count;

                for (s32 i = 0; i < count; i++)
                {
                    victim->delay -= g_frame_ticks;

                    if (victim->delay <= 0.0f && (resident_next_random_word() & 0xFF) < 8u)
                    {
                        victim->delay = 40.0f;
                        BattleActor* actor = victim->actor;

                        if (!actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            FieldVec4A offset = actor->position;
                            offset.x -= center.x;
                            offset.z -= center.z;
                            float distance = offset.x * offset.x + offset.z * offset.z;
                            distance = ee_sqrt(distance);

                            if (distance - actor->radius <= 750.0f)
                            {
                                const FieldVec4A* actor_position = &actor->position;
                                FieldVec4A drain_position = *actor_position;
                                drain_position.y -= 0.5f * get_height(actor);
                                vu0_subtract_xyz(&drain_position, &drain_position, &particle_position);
                                FieldVec4A zero_vector;
                                clear_vector((LibVector4*)&zero_vector);
                                zero_vector.w = 1.0f;
                                const FieldVec4A* hit_actor_position = &actor->position;
                                FieldVec4A hit_position = *hit_actor_position;
                                hit_position.y -= 0.5f * get_height(actor);
                                float dx = center.x - hit_position.x;
                                float dz = center.z - hit_position.z;
                                float inverse_distance = 1.0f / distance;
                                float radius = actor->radius;
                                dx *= inverse_distance;
                                dz *= inverse_distance;
                                hit_position.x += dx * radius;
                                hit_position.z += dz * radius;
                                battle_apply_attack_hit(attacker, actor, &hit_position, attack_kind, attack_index, &center, 0x100, 0, 0);
                                s32 hp_gain = actor->last_hp_damage;

                                if (hp_gain > 0)
                                {
                                    hp_gain = -hp_gain;
                                }
                                else
                                {
                                    hp_gain = 0;
                                }

                                s32 mp_gain = actor->last_mp_damage;

                                if (mp_gain > 0)
                                {
                                    mp_gain = -mp_gain;
                                }
                                else
                                {
                                    mp_gain = 0;
                                }

                                if (emitter != 0)
                                {
                                    emit_drained_points(emitter, drain_position, zero_vector, attacker, hp_gain, mp_gain);
                                }
                                else
                                {
                                    lose_hp((BattleActor*)attacker, hp_gain, 1);
                                    lose_mp((BattleActor*)attacker, mp_gain, 1);
                                }
                            }
                        }
                    }

                    victim++;
                }

                if (!(battle_get_part_frame(&part_set) < 102.0f))
                {
                    state = 3;
                }
            }

            break;
        default:
        {
            bool has_ended = 0;

            if (emitter != 0)
            {
                if (emitter->has_live_cells() == 0)
                {
                    delete emitter;
                    emitter = 0;
                    has_ended = 1;
                }
            }
            else
            {
                has_ended = 1;
            }

            if (battle_part_is_finished(&part_set) && !((BattleEffectOwner*)(&pool))->has_live_particles() && has_ended)
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }
        }

        timer += g_frame_ticks;
    }
}

/**
 * @brief Load the effect and list all actors it can drain.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleMakousenEffect::load_makousen_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    bool side = get_side((BattleActor*)attacker) == 0;
    MakousenVictim* victim = victims;
    s32 count = 0;
    s32 i;
    BattleCharacterManager* characters = g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && side == get_side(actor))
        {
            victim->actor = actor;
            count++;
            victim->delay = 0.0f;
            victim++;
        }
    }

    victim_count = count;
    return 1;
}

/** @brief Destroy the effect with its particle emitter. */
BattleMakousenEffect::~BattleMakousenEffect()
{
    delete emitter;
    emitter = 0;
}

/**
 * @brief Stop Makousen early and fade out its effect.
 */
void BattleAlbelActor::stop_albel_makousen()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 6)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}
