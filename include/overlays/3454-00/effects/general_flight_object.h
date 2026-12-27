#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleGeneralFlight;

struct Battle3C8990Object2;
struct Battle3C8A10Object6;
struct Battle3C92E0Object;
struct Battle3C92E0Object2;
struct Battle3C9360Object6;
struct Battle3C9A30Object;
class FieldVec4A;
class FieldVec4A;
class FieldVec4A;

class BattleGeneralFlight;
class BattleGeneralFlightModel;
class BattleSophiaPachinkoShot;
class BattleSuccubusShot;

/** Battle object with vtable D_1702F0 in main data. */
class BattleFlightExplosion : public BattleEffect
{
public:
    virtual ~BattleFlightExplosion();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the effect and make room for one sound.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 func_003CA170(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_flight(BattleGeneralFlight* self, s32 origin, Battle3C8990Object2* point, void* hit_actor);

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 * @param self Flight to work on.
 */
void finish_flight(Battle3C8A10Object6* self);

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_model_flight(Battle3C92E0Object* self, s32 origin, Battle3C92E0Object2* point, void* hit_actor);

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 * @param self Flight to work on.
 */
void finish_model_flight(Battle3C9360Object6* self);

void* func_003C9DF0(FieldVec4A* self);

#endif
