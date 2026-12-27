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
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

extern const char g_reflect_strife_object_text[];
extern const char g_vertical_air_raid_object_text[];
extern const char g_bip01_text_2[];
extern const char g_adummy04_text[];
extern const char g_blade_reactor_attack01_text[];
extern const char g_blade_reactor_attack02_text[];
extern const char g_blade_reactor_attack03_text[];
extern const char g_fate_cpp_name[];
extern const char g_adummy00_text[];
extern const char g_fate_attack_high_change_text[];
extern const char g_ethereal_blast_effect_text[];
extern const char g_shotgun_volt_emitter_text[];
extern const char g_strayer_void_warp_text[];
extern const char g_doqun_blast_hit_effect_text[];
extern const char g_impact00_text[];
extern const char g_impact01_text[];
extern const char g_dream_combo_object_cpp_name[];
extern const char g_dream_combo_light_text[];
extern const char g_dream_combo_hit_effect_text[];
extern const char g_papapa_splash_effect_text[];
extern const char g_last_ditch_hit_effect_text[];
extern const char g_tri_funnel_ball_bomb_text[];
extern const char g_turrell_mine_object_cpp_name[];
extern const char g_turrell_mine_explode_text[];
extern const char g_heat_whip_object_cpp_name[];
extern const char g_roger_cpp_name[];
extern const char g_kikousyou_emitter_text[];
extern const char g_heat_axe_object_cpp_name[];
extern const char g_heat_axe_explode_text[];
extern const char g_ex_arm_object_text[];
extern const char g_stream_attack_explode_text[];
extern const char g_stream_attack_jump_dust_text[];
extern const char g_moai_text[];
extern const char g_star_fall_sequencer01_text[];
extern const char g_ufo_text[];
extern const char g_star_fall_sequencer02_text[];
extern const char g_star_fall_object_text[];
extern const char g_sieg_beam_object_text[];
extern const char g_kyoumensatsu_object_text[];
extern const char g_kageharai_object_text[];
extern const char g_fujin_seiraiha_object_text[];
extern const char g_raikouha_emitter_text[];
extern const char g_weapon02_text[];
extern const char g_nel_attack06_text[];
extern const char g_nel_attack_high_effect_text[];
extern const char g_nel_attack_low_derive_text[];
extern const char g_fujin_object_cpp_name[];
extern const char g_wind01_text[];
extern const char g_dummy06_text[];
extern const char g_dummy_wind_text[];
extern const char g_box01_text[];
extern const char g_base_polygon_object_h_name[];

extern const float D_3E1E10[];
extern const float D_3E1E28[];

class BattleRootParticle;

/**
 * @brief Get the object that keeps all running effects.
 * @return The effect manager.
 */
static inline BattleEffectManager* get_effect_manager()
{
    return g_battle->app->effects;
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
        debug_report_error(line, file, 0x18A97, 0, 0, 0, 0);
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
        debug_report_error(line, file, 0x18A98, 0, 0, 0, 0);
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
    effect->set_attack(kind, index);
}

/**
 * @brief Play a sound at the place of an emitter.
 * @param emitter Place of the sound.
 * @param sound_id Sound to play.
 * @param volume Volume from 0 to 127.
 * @return Handle of the sound.
 */
static inline s32 play_sound_at_emitter(LibTransform* emitter, s32 sound_id, s32 volume)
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
