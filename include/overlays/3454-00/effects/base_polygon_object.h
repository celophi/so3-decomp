#ifndef SO3_OVERLAYS_3454_00_EFFECTS_BASE_POLYGON_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_BASE_POLYGON_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3B24E0Object6;
struct Battle3B2F80Object;
class Battle3B31B0Object2;
struct Battle3B3C00Object2;
class BattleBloodScyllaEffect;
class BattleFireBoltEffect;
class BattleGeneralAttack;
class LibTransform;

/** Battle object with vtable D_16F520 in main data. */
class BattlePolygonFilter : public BattleEffect
{
public:
    virtual ~BattlePolygonFilter();

    virtual void update();

    LibTransform* node;
    u8 unk464[0xC];
};

/**
 * @brief Let the child effects fade out and release the effect.
 * @param self Effect to release.
 */
void release_effect_with_children(BattleBloodScyllaEffect* self);

/**
 * @brief Fade out the effect and stop its emitters. The effect is finished once nothing is visible.
 * @param self Effect to work on.
 */
void fade_out_effect(Battle3B24E0Object6* self);

/**
 * @brief Set up a child effect that follows one of the effect's control nodes.
 * @param self Effect to work on.
 * @param index Number of the node and of the child.
 * @param model_data Model file of the child.
 * @param animation_data Animation file of the child.
 */
void attach_child_effect(Battle3B2F80Object* self, s32 index, s32 model_data, s32 animation_data);

/**
 * @brief Start a sequence that belongs to the effect.
 * @param self Effect to work on.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void start_effect_sequencer(BattleGeneralAttack* self, void* data, s32 stays_in_place);

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 load_effect(Battle3B31B0Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

/**
 * @brief Start a sequence that belongs to the effect.
 * @param self Effect to work on.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void start_model_effect_sequencer(BattleFireBoltEffect* self, void* data, s32 stays_in_place);

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 load_model_effect(Battle3B3C00Object2* self, void* model_data, s32 shape_data, s32 owns_shape_data);

#endif
