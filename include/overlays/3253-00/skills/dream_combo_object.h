#ifndef SO3_OVERLAYS_3253_00_SKILLS_DREAM_COMBO_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_DREAM_COMBO_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/character_animation.h"

class BattlePeppitaActor;
class LibLight;
class LibTransform;
class LibTransformOwner;
struct Battle2BDF60Object4;

class FieldVec4A;

/** Battle object with vtable D_15B600 in main data. */
class BattleDreamComboEffect : public BattleEffect
{
public:
    /** @brief Start without lights and with nothing hit yet. */
    BattleDreamComboEffect();

    virtual ~BattleDreamComboEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_no_hit(const FieldVec4A* origin);

    /**
     * @brief Create the impact of a strike.
     * @param position Position of the impact.
     */
    void create_dream_combo_impact(const FieldVec4A* position);

    /** @brief Create the wave on the ground and the light of a strike. */
    void create_dream_combo_light();

    /**
     * @brief Show the impact on the ground for the strikes that reach it, when the hit test found nothing.
     * @param position Position of the strike.
     */
    void miss_with_dream_combo(void* position);

    BattleActor* holder;
    s32 impact_model_data;
    s32 impact_animation_data;
    LibTransform* hit_node;
    LibLight* lights[3];
    u8 unk46c[0x4];
    FieldVec4A throw_angles;
    FieldVec4A throw_position;
    FieldVec4A throw_velocity;
    FieldVec4A impact_position;
    u8 has_tested_hit;
    u8 has_new_impact;
    u8 unk4b2[0xE];
};

/**
 * @brief Take the weapon off its owner and throw it away.
 *
 * Its position and direction come from two nodes of the model. Without them the effect just ends.
 *
 * @param self Combo effect.
 */
void attach_dream_combo(Battle2BDF60Object4* self);

/**
 * @brief Set the type ID of an object.
 * @param object Object to change.
 * @param type_id New type ID.
 */
void set_object_type_id(LibTransformOwner* object, u16 type_id);

/**
 * @brief Start one strike of the combo.
 * @param effect Combo effect.
 * @param step Number of the strike.
 * @param frame Frame of the motion to go on at.
 */
static inline void start_dream_combo_step(BattleDreamComboEffect* effect, u8 step, float frame)
{
    effect->motion_player.set_frame(frame);
    effect->timer = frame;
    effect->second_step = step;
    effect->has_tested_hit = 0;
}

#endif
