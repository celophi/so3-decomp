#ifndef SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_GENERAL_FLIGHT_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3C8990Object;
struct Battle3C8990Object2;
struct Battle3C8A10Object6;
struct Battle3C92E0Object;
struct Battle3C92E0Object2;
struct Battle3C9360Object6;
struct Battle3C9A30Object;
struct Battle3C9A30Object2;
class Battle3C9A70Object;
struct Battle3C9A70Object2;
struct Battle3C9A70Object3;
struct Battle3C9DF0Object;
class BattleGeneralFlight;
class BattleGeneralFlightModel;
class BattleSophiaPachinkoShot;
class BattleSuccubusShot;

/** Battle object with vtable D_16A080 in main data. */
class BattleClass1702F0 : public BattleEffect
{
public:
    virtual ~BattleClass1702F0();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);
};

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * @param self Flight to work on.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void count_flight_miss(BattleGeneralFlight* self);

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
 * @brief Load the flight and make its hits silent.
 * @param self Flight.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 func_003C4680(BattleSophiaPachinkoShot* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * @param self Flight to work on.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void count_model_flight_miss(BattleGeneralFlightModel* self);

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

/**
 * @brief Load the flight and make its hits silent.
 * @param self Flight.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 func_003C5010(BattleSuccubusShot* self, void* model_data, s32 shape_data, s32 owns_shape_data);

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

struct Battle3C9A30Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Choose how the flight turns toward its goal.
 * @param self Flight to work on.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode, or null to keep them.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void set_flight_homing(Battle3C9A30Object* self, s32 mode, Battle3C9A30Object2* settings, float duration)
{
    self->unk60 = mode;

    if (settings != 0)
    {
        self->unk50 = settings->unk00;
    }

    self->unk78 = duration;

    if (!(duration <= 0.0f))
    {
        self->unk93 = 1;
    }
}

/**
 * @brief Choose how the flight turns toward its goal, with new turn speeds.
 * @param self Flight to work on.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void set_flight_homing_speeds(Battle3C9A30Object* self, s32 mode, const FieldVec4A* settings, float duration)
{
    // TODO: My guess is that the original read the speeds through a pointer of its own; without it the load differs.
    const FieldVec4A* speeds = settings;
    self->unk60 = mode;
    self->unk50 = *speeds;
    self->unk78 = duration;

    if (!(duration <= 0.0f))
    {
        self->unk93 = 1;
    }
}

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
void move_flight(Battle3C9A70Object* self, Battle3C9A70Object2* position, void* goal, Battle3C9A70Object3* direction);

void* func_003C53C0(Battle3C9DF0Object* self);

#endif
