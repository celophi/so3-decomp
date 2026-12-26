#ifndef SO3_OVERLAYS_3454_00_SKILLS_PULSE_EMISSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_PULSE_EMISSION_H

#include "types.h"

class BattleMariaActor;
class BattleMariaActor;

/**
 * @brief Run Maria's Pulse Emission. Each of its volleys fires more lasers at higher skill levels.
 * @param self Actor to work on.
 */
void update_maria_pulse_emission(BattleMariaActor* self);

#endif
