#ifndef SO3_OVERLAYS_3454_00_SKILLS_DREAM_COMBO_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_DREAM_COMBO_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleObject;
class BattlePeppitaActor;
class BattleDreamComboEffect;
class BattleDreamComboEffect;
class BattleDreamComboEffect;
struct Battle2BE8D0Object;

/** Battle object with vtable D_15FFD0 in main data. */
class BattleDreamComboEffect : public BattleEffect
{
public:
    BattleDreamComboEffect()
    {
        second_step = 0;
        has_tested_hit = 0;
        lights[0] = 0;
        lights[1] = 0;
        lights[2] = 0;
        hit_interval = 20.0f;
    }

    virtual ~BattleDreamComboEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_no_hit(const FieldVec4A* origin);

    /**
     * @brief Create the impact of a strike. It can hit others too, but not the actor that was hit already.
     * @param position Position of the impact.
     * @param hit_actor Actor that was hit already, or null.
     */
    void create_dream_combo_impact(void* position, void* hit_actor);

    /**
     * @brief Show the impact on the ground for the steps that strike it, when the hit test found nothing.
     * @param position Position of the strike.
     */
    void miss_with_dream_combo(void* position);

    BattleActor* holder;
    s32 impact_model_data;
    s32 impact_animation_data;
    LibTransform* hit_node;
    BattleObject* lights[3];
    u8 unk47c[0x4];
    FieldVec4A throw_angles;
    FieldVec4A throw_position;
    FieldVec4A throw_velocity;
    u8 has_tested_hit;
    u8 unk4b1[0xF];
};

/**
 * @brief Take the weapon off its owner and throw it away.
 *
 * Its position and direction come from two nodes of the model. Without them the effect just ends.
 *
 * @param self Combo effect.
 */
void attach_dream_combo(BattleDreamComboEffect* self);

/**
 * @brief Start one strike of the combo: set its frame and turn the effect to the target.
 * @param self Combo effect.
 * @param step Number of the strike.
 * @param frame Frame of the motion to go on at.
 */
void start_dream_combo_step(BattleDreamComboEffect* self, u8 step, float frame);

void* func_002BE8D0(Battle2BE8D0Object* self);

#endif
