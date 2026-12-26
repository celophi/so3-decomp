#ifndef SO3_OVERLAYS_3454_00_EFFECTS_LASER_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_LASER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle3A5550Object3;
struct Battle3A5C30Object2;
class FieldVec4A;
struct FieldArgumentStore12;

/** Emitter that draws laser beams, with vtable D_16EB10 in main data. */
class BattleLaserEmitter : public BattleImageModelOwner
{
public:
    BattleLaserEmitter();

    virtual ~BattleLaserEmitter();

    /** Create the laser model and its particle grid from the settings and add the model to the effect manager. */
    virtual s32 create_model(const void* settings);

    /** Fill in the default settings of a laser emitter. */
    virtual void set_default_settings(void* settings);


};

/**
 * @brief Put all points of a new laser trail on its start position.
 * @param self Grid that owns the trail.
 * @param index Trail to start.
 */
void start_laser_trail(Battle3A5550Object3* self, s32 index);

/**
 * @brief Emit one laser trail that starts at a position and turns toward a goal.
 * @param self Laser model that emits.
 * @param position Where the trail starts.
 * @param goal Place the trail turns to.
 */
void emit_laser_trail(Battle3A5C30Object2* self, FieldVec4A* position, FieldVec4A* goal);

#endif
