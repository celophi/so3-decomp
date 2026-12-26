#ifndef SO3_OVERLAYS_3454_00_EFFECTS_ELASTIC_LINE_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_ELASTIC_LINE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle3ABBD0Object;

/** Emitter that draws elastic lines, with vtable D_16EF90 in main data. */
class BattleElasticLineEmitter : public BattleImageModelOwner
{
public:
    virtual ~BattleElasticLineEmitter();

    /** Create the elastic line model and its particle grid from the settings and add the model to the effect manager. Lines with an image use the other grid. */
    virtual s32 create_model(const void* settings);

    /** Fill in the default settings of an elastic line emitter. */
    virtual void set_default_settings(void* settings);


};

/**
 * @brief Emit the elastic lines that are due in this frame. They start around the center, either in random directions or evenly on a circle, and fly outward or inward.
 * @param self Line model that emits.
 */
void emit_elastic_lines(Battle3ABBD0Object* self);

/**
 * @brief Emit elastic lines with the stack on the scratchpad.
 * @param self Line model that emits.
 */
void emit_elastic_lines_on_scratchpad(void* self);

#endif
