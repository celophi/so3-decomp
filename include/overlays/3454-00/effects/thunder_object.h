#ifndef SO3_OVERLAYS_3454_00_EFFECTS_THUNDER_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_THUNDER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle399010Object2;
struct Battle399320Object;
struct Battle3993A0Object2;
struct FieldArgumentStore12;

/** Emitter that draws lightning bolts, with vtable D_16E140 in main data. */
class BattleThunderEmitter : public BattleImageModelOwner
{
public:
    BattleThunderEmitter();

    virtual ~BattleThunderEmitter();

    /** Create the thunder model and its particle grid from the settings and add the model to the effect manager. */
    virtual s32 create_model(const void* settings);

    /** Fill in the default settings of a thunder emitter. */
    virtual void set_default_settings(void* settings);


};

/**
 * @brief Choose the next random offset of a thunder segment and store the way to it.
 * @param segment Segment to change.
 */
void choose_thunder_offset(Battle399010Object2* segment);

/**
 * @brief Point a thunder model from one place to another. The distance becomes the length of its strands.
 * @param self Thunder model to change.
 * @param start Place where the strands start.
 * @param end Place that the strands reach.
 */
void set_thunder_direction(Battle399320Object* self, void* start, void* end);

/**
 * @brief Emit the thunder strands that are due in this frame. Every strand is a chain of segments with random direction, width, speed and picture.
 * @param self Thunder model that emits.
 */
void emit_thunder_strands(Battle3993A0Object2* self);

/**
 * @brief Emit thunder strands with the stack on the scratchpad.
 * @param self Thunder model that emits.
 */
void emit_thunder_strands_on_scratchpad(void* self);

#endif
