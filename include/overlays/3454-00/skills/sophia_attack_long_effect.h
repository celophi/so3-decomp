#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_ATTACK_LONG_EFFECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_ATTACK_LONG_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleEffect;

/** Battle object with vtable D_1616E0 in main data. */
class BattleSophiaPachinkoCharge : public BattleEffect
{
public:
    virtual ~BattleSophiaPachinkoCharge();

    virtual void update();

    s32 shot_data;
    s32 shot_model_entry;
    s32 shot_animation_entry;
    s32 shot_shape_entry;
    u8 shot_kind;
    u8 unk471[0xF];
};

/** Battle object with vtable D_161650 in main data. */
class BattleSophiaPachinkoShot : public BattleGeneralFlight
{
public:
    virtual ~BattleSophiaPachinkoShot();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the flight and make its hits count as ranged.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    u8 func_003C90A0(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Load the shot and set the time until its first ring.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_pachinko_shot(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    float ring_timer;
    u8 leaves_rings;
    u8 unk515[0xB];
};

#endif
