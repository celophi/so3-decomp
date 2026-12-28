#ifndef SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H
#define SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

class FieldEnemyActor;
struct FieldVec4A;
struct FieldVec4B;

/** FieldEnemyActor::behavior values. */
enum FieldEnemyBehavior
{
    ENEMY_BEHAVIOR_NONE = 0,
    ENEMY_BEHAVIOR_CHASE = 1,
    ENEMY_BEHAVIOR_FLEE = 2
};

#define ENCOUNTER_NO_ID 0xFFFF

/**
 * Script record of a start_encounter command: the command word, then its operands. The last three are optional and
 * list up to four other battles to pick from, two ids to a word, with one formation byte for each. ENCOUNTER_NO_ID
 * stands for a battle or area left out.
 */
struct FieldEncounterRecord
{
    /**
     * @brief Get the battle's id.
     * @return Battle id, or ENCOUNTER_NO_ID.
     */
    u32 get_battle_id() const
    {
        return battle & 0xFFFF;
    }

    /**
     * @brief Get the area the battle takes place in.
     * @return Battle area, or ENCOUNTER_NO_ID.
     */
    u32 get_battle_area() const
    {
        return battle >> 16;
    }

    /**
     * @brief Get the battle's enemy formation.
     * @return Formation.
     */
    u8 get_formation() const
    {
        return options >> 24;
    }

    /**
     * @brief Get the enemy formation of one of the other battles.
     * @param slot Which of the four battles.
     * @return Formation.
     */
    u8 get_other_formation(u32 slot) const
    {
        return other_formations >> (slot * 8);
    }

    /**
     * @brief Replace the battle's id, keeping its area.
     * @param id Battle id.
     */
    void set_battle_id(u32 id)
    {
        battle = (battle & 0xFFFF0000) | (id & 0xFFFF);
    }

    /**
     * @brief Replace the battle's enemy formation, keeping its flags.
     * @param formation Formation.
     */
    void set_formation(u8 formation)
    {
        options = (options & 0xFFFFFF) | (formation << 24);
    }

    u8 operand_count;
    u8 unk01[3];
    u32 battle;
    u32 options;
    u32 other_battles[2];
    u32 other_formations;
};

/**
 * Field enemy, with vtable D_152FE0 in main data: a character that chases the player around its home or flees to
 * its patrol points while the player is in sight, and starts a battle on contact.
 */
class FieldEnemyActor : public FieldCharacterActor
{
public:
    /** @brief Start with no behavior, an unlimited sight range, no battle and the enemy type set. */
    FieldEnemyActor()
    {
        behavior = 0;
        chase_timer = 0;
        chase_interval = 0.0f;
        sight_range = 3.4028235e38f;
        actor_kind = ACTOR_KIND_ENEMY;
        home.set(FieldVec4A(0.0f));
        last_player_position.set(FieldVec4A(0.0f));
        spawn_position.set(FieldVec4A(0.0f));
        battle_id = -1;
        battle_area = -1;
        battle_formation = 0;
        ignores_player_contact = 0;
        battle_set = 0;
        record_write_pending = 0;
        set_type_bits(FIELD_TYPE_ENEMY);
    }

    /** @brief Release the patrol points, then destroy the enemy. */
    virtual ~FieldEnemyActor();

    /**
     * @brief Load the enemy's alternative models.
     * @param key Resource key.
     * @return 1 when they load; otherwise 0.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Update the actor, then while it can act: write its battle back to its touch script once, and
     * keep its animation running even when it isn\'t drawn.
     */
    virtual void update();

    /**
     * @brief Mark the enemy's script record for writing back, then unload through the base.
     * @param mode Release mode; the release ring passes zero.
     */
    virtual void unload(s32 mode);

    /**
     * @brief Chase or flee the player while it is within range, otherwise run FieldCharacterActor's movement.
     */
    virtual void step_motion();

    FieldUpdateList flee_points;
    u8 unk648[8];
    FieldVec4B home;
    FieldVec4B last_player_position;
    FieldVec4B spawn_position;
    float sight_range;
    float chase_timer;
    float chase_interval;
    float chase_speed;
    s32 battle_id;
    s32 battle_area;
    s32 battle_flag;
    u8 battle_formation;
    u8 behavior;
    u8 idle_move_mode;
    u8 ignores_player_contact : 1;
    u8 battle_set : 1;
    u8 record_write_pending : 1;
    u8 unk69f_3_7 : 5;
};

#endif
