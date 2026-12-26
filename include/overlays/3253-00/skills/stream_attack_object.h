#ifndef SO3_OVERLAYS_3253_00_SKILLS_STREAM_ATTACK_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_STREAM_ATTACK_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleActor;
class BattleRogerActor;
struct BattleIndexedData;

/** Battle object with vtable D_15BC70 in main data. */
class BattleStreamAttackEffect : public BattleEffect
{
public:
    virtual ~BattleStreamAttackEffect();

    virtual void update();

    virtual void on_hit_actor();

    BattleIndexedData* record;
    BattleActor* hit_actors[11];
    s32 hit_actor_count;
    u8 has_shell_target;
    u8 unk485[0xB];
};

/** Battle object with vtable D_15BBE0 in main data. */
class BattleStreamAttackShell : public BattleGeneralFlightModel
{
public:
    virtual ~BattleStreamAttackShell();

    virtual void on_hit_actor();

    BattleIndexedData* record;
    u8 unk2c4[0xC];
};

/**
 * @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out.
 * @param self Roger.
 */
void stop_stream_attack(BattleRogerActor* self);

#endif
