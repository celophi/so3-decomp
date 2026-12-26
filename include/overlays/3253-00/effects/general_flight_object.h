#ifndef SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle3C8990Object;
struct Battle3C8990Object2;
struct Battle3C8A10Object6;
struct Battle3C92E0Object;
class FieldVec4A;
struct Battle3C9360Object6;
struct Battle3C9A30Object;
class FieldVec4A;
class Battle3C9A70Object;
class FieldVec4A;
struct Battle3C9DF0Object;
class BattleGeneralFlight;
class BattleGeneralFlightModel;
class BattleSophiaPachinkoShot;
class BattleSuccubusShot;

/** Battle object with vtable D_16A080 in main data. */
class BattleFlightExplosion : public BattleEffect
{
public:
    virtual ~BattleFlightExplosion();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_flight(Battle3C8990Object* self, s32 origin, Battle3C8990Object2* point, void* hit_actor);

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
void hit_actor_with_model_flight(Battle3C92E0Object* self, s32 origin, FieldVec4A* point, void* hit_actor);

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 * @param self Flight to work on.
 */
void finish_model_flight(Battle3C9360Object6* self);

struct Battle3C9A30Object
{
    u8 unk00[0x50];
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    u8 unk7c[0x17];
    s8 unk93;
};

/**
 * @brief Turn a flight by its homing mode and move it on for this frame, with its acceleration.
 *
 * Mode 1 turns sideways and up at two speeds, mode 2 turns at one speed that can change, mode 3 turns by a
 * random angle now and then. Other modes are left to the flight's own function.
 *
 * @param self Flight state.
 * @param position Position, updated.
 * @param goal Point it flies to.
 * @param direction Direction, updated.
 */
void move_flight(Battle3C9A70Object* self, FieldVec4A* position, void* goal, FieldVec4A* direction);

void* func_003C53C0(Battle3C9DF0Object* self);

#endif
