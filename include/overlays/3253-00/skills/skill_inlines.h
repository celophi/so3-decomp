#ifndef SO3_OVERLAYS_3253_00_SKILLS_SKILL_INLINES_H
#define SO3_OVERLAYS_3253_00_SKILLS_SKILL_INLINES_H

#include "types.h"
#include "vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

extern const char D_3E1FA0[];
extern const char D_3E2000[];
extern const char D_3E2020[];
extern const char D_3E2048[];
extern const char D_3E2060[];
extern const char D_3E2080[];
extern const char D_3E20A0[];
extern const char D_3E2238[];
extern const char D_3E2248[];
extern const char D_3E2260[];
extern const char D_3E2300[];
extern const char D_3E2350[];
extern const char D_3E2410[];
extern const char D_3E2640[];
extern const char D_3E27D8[];
extern const char D_3E27E8[];
extern const char D_3E2890[];
extern const char D_3E28E0[];
extern const char D_3E2900[];
extern const char D_3E29B0[];
extern const char D_3E2A20[];
extern const char D_3E2B40[];
extern const char D_3E2BA0[];
extern const char D_3E2BC0[];
extern const char D_3E2C70[];
extern const char D_3E2D18[];
extern const char D_3E2D30[];
extern const char D_3E2DB0[];
extern const char D_3E2DD0[];
extern const char D_3E2F98[];
extern const char D_3E2FD0[];
extern const char D_3E3090[];
extern const char D_3E3108[];
extern const char D_3E3110[];
extern const char D_3E3128[];
extern const char D_3E3130[];
extern const char D_3E3150[];
extern const char D_3E31A0[];
extern const char D_3E3200[];
extern const char D_3E3270[];
extern const char D_3E32D0[];
extern const char D_3E3320[];
extern const char D_3E3338[];
extern const char D_3E3420[];
extern const char D_3E3440[];
extern const char D_3E3480[];
extern const char D_3E3520[];
extern const char D_3E3530[];
extern const char D_3E3538[];
extern const char D_3E3540[];
extern const char D_3E3550[];
extern const char D_3E4BC0[];

extern const float D_3E1E10[];
extern const float D_3E1E28[];

class BattleRootParticle;

/**
 * @brief Get the object that keeps all running effects.
 * @return The effect manager.
 */
static inline Battle243E90Object3* get_effect_manager()
{
    return (Battle243E90Object3*)g_battle->app->effects;
}

/**
 * @brief Get one of the characters of the battle.
 * @param characters All characters of the battle.
 * @param index Place of the character.
 * @return The character, or null if the place is empty.
 */
static inline BattleActor* get_battle_character(BattleCharacterManager* characters, s32 index)
{
    return characters->actors[index];
}

/** A ring model whose edges are numbers and not raw words. */
struct RingShape
{
    u8 unk00[0x950];
    float outer_radius;
    float outer_alpha;
    u32 outer_color;
    float inner_radius;
    float inner_alpha;
    u32 inner_color;
    float height;
};

/** How one edge of a shock wave moves and fades. */
struct RingEdgeMotion
{
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A size;
    float alpha_speed;
    float alpha_acceleration;
};

/**
 * @brief Set the two edges of a ring model.
 * @param ring Ring to change.
 * @param outer_color Color of the outer edge. Its top byte is the alpha.
 * @param inner_color Color of the inner edge. Its top byte is the alpha.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
static inline void set_skill_ring_shape(RingShape* ring, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    ring->outer_radius = outer_radius;
    ring->outer_color = outer_color;
    ring->outer_alpha = (float)((outer_color >> 0x18) & 0xFF);
    ring->inner_radius = inner_radius;
    ring->inner_color = inner_color;
    ring->inner_alpha = (float)((inner_color >> 0x18) & 0xFF);
    ring->height = height;
}

/**
 * @brief Report an attack that has no attacker.
 * @param attacker Actor that attacks.
 * @param line Source line of the check.
 * @param file Source file name.
 */
static inline void check_attacker(const void* attacker, s32 line, const char* file)
{
    if (attacker == 0)
    {
        func_115C20(line, file, 0x18A97, 0, 0, 0, 0);
    }
}

/**
 * @brief Report an attack whose kind or index was never set.
 * @param value Kind or index of the attack.
 * @param line Source line of the check.
 * @param file Source file name.
 */
static inline void check_attack_number(s32 value, s32 line, const char* file)
{
    if (value == -1)
    {
        func_115C20(line, file, 0x18A98, 0, 0, 0, 0);
    }
}

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
template <class Effect> static inline void set_effect_origin(Effect* effect, s32 kind, s32 index)
{
    effect->attack_kind = kind;
    effect->attack_index = index;
}

/**
 * @brief Play a sound at the place of an emitter.
 * @param emitter Place of the sound.
 * @param sound_id Sound to play.
 * @param volume Volume from 0 to 127.
 * @return Handle of the sound.
 */
static inline s32 play_sound_at_emitter(ResidentSoundEmitter* emitter, s32 sound_id, s32 volume)
{
    return resident_sound_play_at(g_sound, sound_id, emitter, 0, 0, volume, 0);
}

/**
 * @brief Get the color modulation of a model.
 * @param model Model to look at.
 * @return Its color modulation.
 */
static inline const FieldVec4A* get_skill_model_color(const LibColorModel* model)
{
    return (const FieldVec4A*)&model->color_modulation;
}

/**
 * @brief Set the color modulation of a model and work out its combined color.
 * @param model Model to color.
 * @param color Color modulation.
 */
static inline void set_skill_model_color(LibColorModel* model, const FieldVec4A* color)
{
    *(FieldVec4A*)&model->color_modulation = *color;
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/** Flight data of a missile, by offset in its flight state. */
struct SkillFlight
{
    FieldVec4A speed;
    FieldVec4A end_position;
    FieldVec4A landing_point;
    u8 unk30[0x20];
    FieldVec4A turning;
    s32 homing_mode;
    u8 unk64[0x4];
    BattleRootParticle* trail;
    s32 trail_kind;
    float trail_scale;
    u8 unk74[0x4];
    float homing_time;
    u8 unk7c[0xC];
    float unk88;
    u8 unk8c[0x4];
    s8 hit_target_flags;
    s8 has_landing_point;
    u8 unk92;
    u8 is_homing;
    u8 unk94;
    s8 unk95;
    u8 unk96[0x3];
    s8 unk99;
};

/**
 * @brief Get the flight data of a missile.
 * @param missile Missile.
 * @return Its flight data.
 */
template <class Missile> static inline SkillFlight* get_skill_flight(Missile* missile)
{
    return (SkillFlight*)missile->unk460;
}

/**
 * @brief Choose how a missile turns toward its goal.
 * @param missile Missile.
 * @param mode Kind of homing.
 * @param turning Turn speeds of the mode, or null to keep the old ones.
 * @param duration Time after which it stops turning.
 */
template <class Missile> static inline void set_skill_flight_homing(Missile* missile, s32 mode, const FieldVec4A* turning, float duration)
{
    get_skill_flight(missile)->homing_mode = mode;

    if (turning)
    {
        *(FieldVec4A*)&missile->unk460[0x50] = *turning;
    }

    get_skill_flight(missile)->homing_time = duration;

    if (!(duration <= 0.0f))
    {
        get_skill_flight(missile)->is_homing = 1;
    }
}

/** What a hit of an effect does in place of the values of its attacker. */
struct SkillHitSettings
{
    float knockback_forward;
    float knockback_up;
    s32 sound;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

/**
 * @brief Get the values that an effect uses for its hits.
 * @param effect Effect to look at.
 * @return Its values.
 */
template <class Effect> static inline SkillHitSettings* get_hit_settings(Effect* effect)
{
    return (SkillHitSettings*)&effect->hit_emitter_index;
}

/**
 * @brief Check whether the effect of a handle is still there.
 * @param handle Handle of the effect.
 * @return Whether the effect is still registered.
 */
template <class Effect> static inline bool is_effect_live(const BattleEffectHandle<Effect>* handle)
{
    BattleState* battle = g_battle;
    s32 pool = handle->pool;
    s32 slot = handle->slot;
    s32 serial = handle->serial;
    return battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, pool, slot, serial);
}

/**
 * @brief Move a transform and rebuild its matrices at once.
 * @param transform Transform to change.
 * @param position New position.
 */
static inline void place_transform(LibTransform* transform, const FieldVec4A* position)
{
    transform->set_translation_vector((const LibVector4*)position);
    transform->update_transform_matrix();
    transform->unk20e_0 = 1;
    transform->unk20e_1 = 0;
    ee_transpose_matrix(&transform->transposed_transform, &transform->transform);
}

#endif
