#ifndef SO3_OVERLAYS_3253_00_ENEMIES_BLAIR_H
#define SO3_OVERLAYS_3253_00_ENEMIES_BLAIR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBlairActor;
class BattleGeneralAttack;
struct Battle360570Object;
struct Battle360650Object3;
struct Battle360650Object4;
struct Battle360650Object5;
struct Battle360650Object6;

/** Battle object with vtable D_164C80 in main data. */
class BattleBlairActor : public BattleEnemyActor
{
public:
    BattleBlairActor();

    virtual ~BattleBlairActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

/**
 * @brief Make two dark rings on the ground at a place.
 * @param unused Unused.
 * @param position Place of the rings.
 * @param inner_height Inner height of the rings.
 * @param outer_height Outer height of the rings.
 * @param start_size Size at the start.
 * @param end_radius Size at the end.
 */
void create_blair_ripple(void* unused, Battle360570Object* position, float inner_height, float outer_height, float start_size, float end_radius);

/**
 * @brief Shoot the wave of attack 6.
 * @param self Enemy that acts.
 * @param records Records of the shot.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param handle Receives the effect slot and the shot, or null.
 * @param range Distance it flies.
 * @return Shot, or null if it could not be created.
 */
void* shoot_blair_wave(BattleBlairActor* self, Battle360650Object3* records, Battle360650Object4* position, Battle360650Object5* direction, Battle360650Object6* handle, float range);

#endif
