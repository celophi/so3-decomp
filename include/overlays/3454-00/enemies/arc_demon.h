#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ARC_DEMON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ARC_DEMON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleArcDemonActor;
class BattleGeneralAttack;
struct Battle367A10Object4;
struct Battle367A10Object5;
struct Battle367E00Object;
struct Battle368280Object3;
struct Battle368280Object4;
struct Battle368280Object5;
struct Battle368280Object6;
struct Battle368980Object4;

/** Battle object with vtable D_16B490 in main data. */
class BattleArcDemonActor : public BattleEnemyActor
{
public:
    BattleArcDemonActor();

    virtual ~BattleArcDemonActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    Battle368980Object4* waves;
    float opacity;
    float target_opacity;
    float fade_speed;
    float skill_time;
    s32 skill_sequencer;
    u8 unk2fbc[0x2C];
    u8 move_result;
    u8 current_render_mode;
    u8 unk2fea[0x6];
};

/**
 * @brief Hit every character within a radius of a point, each one again only after 30 ticks.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_arc_demon(Battle367A10Object4* self, Battle367A10Object5* position, float radius);

/**
 * @brief Replace the hit windows of the attack by those of a table that lie in a part of the motion.
 * @param self Enemy that acts.
 * @param attack Attack to change.
 * @param first_frame Frame the windows must reach, or 0.
 * @param last_frame Last frame a window may start at, or 0.
 */
void set_arc_demon_attack_windows(BattleArcDemonActor* self, BattleGeneralAttack* attack, s32 first_frame, s32 last_frame);

/**
 * @brief Pick a random character that is still standing.
 * @param unused Unused.
 * @return Character, or null.
 */
s32 choose_random_character(s32 unused);

/**
 * @brief Move the demon next to an actor and turn it to the actor, if the way is free.
 * @param self Enemy that acts.
 * @param actor Actor to appear at.
 * @param angle Side of the actor, from its front.
 * @return One if the demon was moved.
 */
u8 move_arc_demon_beside_actor(BattleArcDemonActor* self, Battle367E00Object* actor, float angle);

/**
 * @brief Start two more dark rings in the wave effect.
 * @param unused Unused.
 * @param waves Wave effect.
 */
void add_arc_demon_wave(s32 unused, void* waves);

/**
 * @brief Create the wave effect that holds up to eight waves around the demon.
 * @param enemy Demon that owns it.
 * @return Wave effect, or null if it could not be created.
 */
void* create_arc_demon_waves(void* enemy);

/**
 * @brief Make two red rings below a node of the attack.
 * @param unused Unused.
 * @param attack Attack that has the node.
 * @param spread Height difference of the first ring.
 */
void create_arc_demon_ripple(s32 unused, BattleGeneralAttack* attack, float spread);

/**
 * @brief Create an effect for the demon and place it.
 * @param self Enemy that acts.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts, or 0 to keep it until it is released.
 * @return Effect, or null if it could not be created.
 */
void* create_arc_demon_effect(BattleArcDemonActor* self, Battle368280Object3* records, Battle368280Object4* position, Battle368280Object5* rotation, s32 parent, Battle368280Object6* handle, float duration);

#endif
