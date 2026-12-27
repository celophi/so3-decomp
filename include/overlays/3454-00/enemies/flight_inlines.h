#ifndef SO3_OVERLAYS_3454_00_ENEMIES_FLIGHT_INLINES_H
#define SO3_OVERLAYS_3454_00_ENEMIES_FLIGHT_INLINES_H

#include "types.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/effect_owner.h"

/** Part of a flight that turns it toward its goal. */
struct FlightHoming
{
    u8 unk00[0x50];
    FieldVec4A settings;
    s32 mode;
    u8 unk64[0x14];
    float duration;
    u8 unk7c[0x17];
    s8 has_duration;
};

/**
 * @brief Choose how a new flight turns toward its goal.
 * @param self Homing part of the flight.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode, or null to keep them.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void init_flight_homing(FlightHoming* self, s32 mode, const FieldVec4A* settings, float duration)
{
    self->mode = mode;

    if (settings != 0)
    {
        self->settings = *settings;
    }

    self->duration = duration;

    if (!(duration <= 0.0f))
    {
        self->has_duration = 1;
    }
}

/**
 * @brief Choose how a new flight turns toward its goal.
 * @param self Homing part of the flight.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void init_flight_homing(FlightHoming* self, s32 mode, const FieldVec4A& settings, float duration)
{
    const FieldVec4A* source = &settings;
    self->mode = mode;
    self->settings = *source;
    self->duration = duration;

    if (!(duration <= 0.0f))
    {
        self->has_duration = 1;
    }
}

/**
 * @brief Choose how a new flight turns toward its goal.
 * @param self Homing part of the flight.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode, or null to keep them.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void init_flight_homing(FlightHoming* self, s32 mode, const FieldVec4A* settings, float duration)
{
    self->mode = mode;

    if (settings != 0)
    {
        self->settings = *settings;
    }

    self->duration = duration;

    if (!(duration <= 0.0f))
    {
        self->has_duration = 1;
    }
}

/**
 * @brief Choose how a new flight turns toward its goal.
 * @param self Homing part of the flight.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
static inline void init_flight_homing(FlightHoming* self, s32 mode, const FieldVec4A& settings, float duration)
{
    const FieldVec4A* source = &settings;
    self->mode = mode;
    self->settings = *source;
    self->duration = duration;

    if (!(duration <= 0.0f))
    {
        self->has_duration = 1;
    }
}

/**
 * @brief Show the hit flash at a position, end the flight and count it if it missed.
 * @param flight Flight to end.
 * @param position Position of the hit.
 */
static inline void end_flight_at(BattleGeneralFlight* flight, const void* position)
{
    ((BattleEffectOwner*)(&flight->pool))->show_hit_flash((const FieldVec4A*)position);
    finish_flight((Battle3C8A10Object6*)flight);
    flight->count_flight_miss();
}

/**
 * @brief Show the hit flash at a position, end the model's flight and count it if it missed.
 * @param flight Flight to end.
 * @param position Position of the hit.
 */
static inline void end_model_flight_at(BattleGeneralFlightModel* flight, const void* position)
{
    ((BattleEffectOwner*)(&flight->pool))->show_hit_flash((const FieldVec4A*)position);
    finish_model_flight((Battle3C9360Object6*)flight);
    flight->count_model_flight_miss();
}

#endif
