#ifndef SO3_OVERLAYS_3454_00_SKILLS_BURST_EMISSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_BURST_EMISSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2D5870Object5;
class BattleMariaActor;
struct Battle2D5500Object;

/** Battle object with vtable D_160BF0 in main data. */
class BattleBurstEmissionEffect : public BattleEffect
{
public:
    BattleBurstEmissionEffect()
    {
        state = 0;
        hit_particles = 0;
        is_looping = 0;
        is_canceled = 0;
    }

    virtual ~BattleBurstEmissionEffect();

    virtual void update();

    virtual void fade_out();

    virtual void on_hit_actor();

    u8 unk460[0x10];
    Battle2D5500Object* hit_particles;
    u8 hit_particle_data[0x4];
    u8 is_looping;
    u8 is_canceled;
    u8 unk47a[0x6];
};

/**
 * @brief Stop Burst Emission: end its sounds and tell the burst to end.
 * @param self Maria.
 */
void stop_burst_emission(BattleMariaActor* self);

/**
 * @brief Update Burst Emission. The firing part repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Maria.
 */
void update_burst_emission_skill(Battle2D5870Object5* self);

#endif
