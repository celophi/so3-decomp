#include "overlays/3253-00/skills/makousen_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_player_actor.h"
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
 * @param self Effect to work on.
 */
void create_makousen_particles(BattleMakousenEffect* self)
{
    BattleSparkEmitter* emitter = create_spark_emitter(304, D_3E46E0);

    if (emitter != 0)
    {
        MakousenParticleParams params;
        emitter->set_default_settings(&params);
        params.position = self->position;
        params.position.y -= 150.0f;
        self->particle_position = params.position;
        params.unk14 = -0.5f;
        params.unk88 = 0x40;
        params.unk20 = 112.0f;
        params.unk24 = 80.0f;
        params.unk28 = 128.0f;
        params.unk2c = 128.0f;
        params.unk8c = 1.0f;
        params.unk94 = 3;
        params.unk9c = 0;
        params.texture = get_effect_texture(g_battle->app->clut_changer);
        params.unka0 = 0xB;
        params.unk30 = 10.0f;
        params.unk34 = 0.2f;
        params.unk38 = 30.0f;
        params.unk50 = 0.008726646f;
        params.unk54 = 0.0038397243f;
        params.unk58 = 0.48869219f;
        params.unkb4 = 50.0f;
        params.unkb8 = 300.0f;
        params.unkbc = 2.5f;
        params.unkc0 = 2.5f;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unkdc = 30;
        params.unke0 = 1;
        params.unkf0 = 80.0f;
        params.unkf4 = 80.0f;
        params.unkf8 = 128.0f;
        params.unkfc = 96.0f;
        params.unk100 = 80.0f;
        params.unk104 = 80.0f;
        params.unk108 = 128.0f;
        params.unk10c = 0;
        params.unk110 = 3.0f;
        params.unk114 = 2.0f;
        params.unk118 = 20;
        params.unk11c = 1;
        params.unk11d = 0;
        params.unk11e = 0;
        params.unk120 = 1;
        params.unk126 = 1;

        if (emitter->create_model(&params) == 0)
        {
            delete emitter;
            emitter = 0;
            FlushCache(0);
        }
    }

    self->emitter = emitter;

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
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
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
                create_makousen_particles(this);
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

                    if (victim->delay <= 0.0f && (func_0010DA50() & 0xFF) < 8u)
                    {
                        victim->delay = 40.0f;
                        BattleActor* actor = victim->actor;

                        if (!battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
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
                                battle_apply_attack_hit(unk338, actor, &hit_position, attack_kind, attack_index, &center, 0x100, 0, 0);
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
                                    emit_drained_points(emitter, drain_position, zero_vector, unk338, hp_gain, mp_gain);
                                }
                                else
                                {
                                    lose_hp((BattleActor*)unk338, hp_gain, 1);
                                    lose_mp((BattleActor*)unk338, mp_gain, 1);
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

            if (battle_part_is_finished(&part_set) && !has_live_particles((Battle3B5CC0Object7*)&unk290) && has_ended)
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
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_makousen_effect(BattleMakousenEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    bool side = get_side((BattleActor*)self->unk338) == 0;
    MakousenVictim* victim = self->victims;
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

    self->victim_count = count;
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
 * @param self Actor to work on.
 */
void stop_albel_makousen(BattleAlbelActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 6)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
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
}
