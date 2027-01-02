#ifndef SO3_OVERLAYS_3253_00_ENEMIES_LUCIFER_AFTER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_LUCIFER_AFTER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleScreenFade;

class Battle313FC0Object4;
class BattleEffect;
class BattleGeneralAttack;
class LibTransform;
struct Battle30FFE0Object;
struct Battle3100F0Object4;
class BattleLuciferAfterActor;
struct Battle370690Object4;

/** Battle object with vtable D_15D790 in main data. */
class BattleLuciferAfterShot : public BattleGeneralFlight
{
public:
    BattleLuciferAfterShot()
    {
        shooter = 0;
        unk514 = 0;
        kind = 0;
        turn_angle = 0.0f;
        scroll_time = 0.0f;
        beam_node = 0;
        beam_box = 0;
    }

    virtual ~BattleLuciferAfterShot();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief Hit an actor unless one of the shots hit it a moment ago.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     * @param unused Unused.
     */
    void hit_actor_with_lucifer_after_shot(s32 origin, s32 point, Battle370690Object4* hit_actor, s32 unused);

    s32 shooter;
    s32 unk514;
    s32 kind;
    float turn_angle;
    float scroll_time;
    Battle30FFE0Object* beam_node;
    LibTransform* beam_box;
    u8 unk51c[0x4];
};

/** Battle object with vtable D_15D820 in main data. */
class BattleLuciferAfterActor : public BattleEnemyActor
{
public:
    BattleLuciferAfterActor();

    virtual ~BattleLuciferAfterActor();

    virtual void update();

    virtual void update_appearance();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_pushed();

    virtual void update_cast();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_special_attack_1();

    /** @brief Shoot the flights of the current attack: one forward, three in a fan, or one backward for the special attack. */
    void shoot_luther_flights();

    /**
     * @brief Run the current attack: create it with the files for its distance, turn to the target once and shoot the
     *        flights.
     * @param unused Not used.
     */
    void update_luther_attack(s32 unused);

    BattleObjectRef<BattleEffect> wings;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleLuciferAfterShot> beams[2];
    s32 wing_nodes[2];
    Battle313FC0Object4* wing_node;
    float wing_fade_time;
    LibTransform* unk2fe0;
    float unk2fe4[11];
    BattleScreenFade* screen_fade;
    s16 screen_fade_slot;
    s16 screen_fade_pool;
    float wing_follow_rate;
    float wing_follow_goal;
    float wing_turn_rate;
    float follow_change_time;
    s32 death_step;
    s32 sound;
    BattleSequencer* skill_sequencer;
    u8 unk3044[0xC];
};

/**
 * @brief Create the explosion of a shot at the place it hit, with the values of the fourth skill.
 * @param self Enemy that acts.
 * @param position Place of the hit.
 * @param target Actor the attack is meant for.
 */
void create_luther_explosion(Battle3100F0Object4* self, void* position, s32 target);

#endif
