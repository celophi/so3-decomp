#ifndef SO3_OVERLAYS_3454_00_SKILLS_SKILL_INLINES_H
#define SO3_OVERLAYS_3454_00_SKILLS_SKILL_INLINES_H

#include "types.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_sounds.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector.h"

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
#ifdef SO3_BATTLE_3253
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
#else
    model->update_combined_color_factor();
#endif
}

/**
 * @brief Set the own color of a model and work out its combined color.
 * @param model Model to color.
 * @param color Color.
 */
static inline void set_skill_model_base_color(LibColorModel* model, const FieldVec4A* color)
{
    *(FieldVec4A*)&model->base_color_factor = *color;
#ifdef SO3_BATTLE_3253
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
#else
    model->update_combined_color_factor();
#endif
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

/**
 * @brief Have an effect take over what it needs from the actor it belongs to.
 * @param effect Effect whose owner is set.
 */
static inline void link_effect(BattleEffectOwner& effect)
{
    effect.link_owner();
}

/**
 * @brief Get the height of an actor.
 * @param actor Actor.
 * @return Its height.
 */
static inline float get_height(const BattleActor* actor)
{
    return actor->height;
}

/**
 * @brief Get the side an actor fights on.
 * @param actor Actor.
 * @return One for the enemies.
 */
static inline u8 get_side(const BattleActor* actor)
{
    return actor->is_enemy;
}

/** How a laser aims. The members lie over the unknown ones behind its speed. */
struct SkillLaserAim
{
    float range;
    float unk4;
};

/**
 * @brief Get the aim settings of a laser.
 * @param laser Laser to set up.
 * @return Its settings.
 */
static inline SkillLaserAim* get_laser_aim(BattleGeneralLaser* laser)
{
    return (SkillLaserAim*)&laser->range;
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

#endif
