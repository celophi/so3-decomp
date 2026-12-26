#ifndef SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECT_BASE_H
#define SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECT_BASE_H

#include "types.h"

struct Battle377190Object;
struct Battle377190Object2;
struct Battle3772A0Object;
struct Battle3772A0Object2;
struct Battle377550Object3;
struct Battle377550Object4;
struct Battle377630Object4;
struct Battle377630Object5;
struct Battle3776F0Object2;
class BattleItemEffectPlayer;
class BattleItemEffect;

/**
 * @brief Update the item effect and let its light follow the first emitter until the effect fades.
 * @param self Item effect to work on.
 */
void update_item_effect(BattleItemEffect* self);

/**
 * @brief Load an item effect and let it follow an actor.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param actor Actor that receives the effect.
 * @return One if the effect started, zero otherwise.
 */
u8 start_item_effect_on_actor(Battle377190Object* self, void* model_data, s32 animation_data, Battle377190Object2* actor);

/**
 * @brief Load an item effect that has no animation file and let it follow an actor.
 * @param self Item effect to work on.
 * @param model_data Model file.
 * @param actor Actor that receives the effect.
 * @return One if the effect started, zero otherwise.
 */
u8 start_item_effect_model_on_actor(Battle3772A0Object* self, void* model_data, Battle3772A0Object2* actor);

/**
 * @brief Widen the first three emitters of an item effect to fit the actor. The scale stays between 0.5 and 2.5.
 * @param item_part Part with the flag that asks for the scaling.
 * @param links Address of the part that owns the emitters.
 * @param target_actor Actor that receives the effect.
 */
void scale_item_effect_to_actor(void* item_part, s32 links, void* target_actor);

/**
 * @brief Make the light of an item effect as strong as the animation of its first emitter is far.
 * @param self Strength and progress of the light.
 * @param links Part that owns the emitter and the light.
 */
void update_item_light(Battle377550Object3* self, Battle377550Object4* links);

/**
 * @brief Keep the strength of the light, turn the light off and work out how long the animation of the first emitter is.
 * @param self Strength and progress of the light.
 * @param links Part that owns the emitter and the light.
 */
void set_up_item_light(Battle377630Object4* self, Battle377630Object5* links);

/**
 * @brief Color the first two emitters and the light of an item effect. A color of zero is skipped.
 * @param self Not used.
 * @param owner Effect that owns the emitters.
 * @param first_color Color of the first emitter and of the light.
 * @param second_color Color of the second emitter.
 * @param has_base_color Nonzero to set the emitters with a second fixed color.
 */
void set_item_effect_colors(void* self, Battle3776F0Object2* owner, u32 first_color, void* second_color, u32 has_base_color);

/**
 * @brief Free the index of the file with the item effects.
 * @param self Item effect player.
 */
void release_item_effect_data(BattleItemEffectPlayer* self);

#endif
