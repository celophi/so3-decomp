#ifndef SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H
#define SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

class FieldEnemyActor;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief Run the field update and report whether it succeeds.
 * @param object Receiver to update.
 * @param key Load key passed through to the base load.
 * @return 1 when the update succeeds; otherwise 0.
 */
s32 func_00239B80(void* object, s32 key);

/**
 * Partial 0x6A0-byte FieldCharacterActor with vtable D_152FE0 in main data. Its
 * constructor sets type bit 0x20. Overrides and new virtual slots are not
 * declared yet.
 */
class FieldEnemyActor : public FieldCharacterActor
{
public:
    /** @brief Clear the vectors and state, and set type bit 0x20. */
    FieldEnemyActor()
    {
        behavior = 0;
        chase_timer = 0;
        chase_interval = 0.0f;
        sight_range = 3.4028235e38f;
        actor_kind = 2;
        home.set(FieldVec4A(0.0f));
        last_player_position.set(FieldVec4A(0.0f));
        spawn_position.set(FieldVec4A(0.0f));
        battle_group = -1;
        battle_area = -1;
        battle_kind = 0;
        ignores_player_contact = 0;
        battle_set = 0;
        reload_started = 0;
        set_type_bits(0x20);
    }

    /** @brief Destroy the object, clearing the list at unk5d0 first. */
    virtual ~FieldEnemyActor();

    /**
     * @brief Update the actor, then while it can act: write its pending key and level back to its script record
     * once, and mark its animation.
     */
    virtual void update();

    /**
     * @brief Mark the actor's third flag, then run the base slot 0x24 handler.
     * @param mode Mode passed through to the base handler.
     */
    void func_00239940(s32 mode);

    /**
     * @brief Chase or flee the player while it is within range, otherwise run FieldCharacterActor's movement.
     */
    void chase_or_flee();

    FieldUpdateList patrol_points;
    u8 unk648[8];
    FieldVec4B home;
    FieldVec4B last_player_position;
    FieldVec4B spawn_position;
    float sight_range;
    float chase_timer;
    float chase_interval;
    float chase_speed;
    s32 battle_group;
    s32 battle_area;
    s32 battle_flag;
    u8 battle_kind;
    u8 behavior;
    u8 idle_move_mode;
    u8 ignores_player_contact : 1;
    u8 battle_set : 1;
    u8 reload_started : 1;
    u8 unk69f_3_7 : 5;
};

#endif
