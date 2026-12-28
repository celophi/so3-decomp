#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"

/**
 * @brief Test bits of the actor flags.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set, otherwise zero.
 */
static inline u8 test_actor_flags(FieldCharacterActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

/**
 * @brief Mark the enemy's script record for writing back, then unload through the base.
 * @param mode Release mode; the release ring passes zero.
 */
void FieldEnemyActor::unload(s32 mode)
{
    record_write_pending = 1;
    FieldCharacterActor::unload(mode);
}

/** @brief Release the patrol points, then destroy the enemy. */
FieldEnemyActor::~FieldEnemyActor()
{
    flee_points.release_nodes();
}

/**
 * @brief Set whether the enemy ignores contact with the player.
 * @param actor Enemy to change.
 * @param enabled Nonzero to ignore contact.
 */
void set_enemy_ignores_player(FieldEnemyActor* actor, u32 enabled)
{
    actor->ignores_player_contact = enabled;
}

/** Point an enemy can flee to, with vtable D_153080 in main data. */
class FieldPatrolPoint : public FieldListObject
{
public:
    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldPatrolPoint();

    u8 unk14[0xC];
    FieldVec4A point;
};

/**
 * @brief Set the enemy's flee range and timing and replace the points it flees to.
 * @param actor Enemy to set up.
 * @param sight_range Distance from the player within which the enemy flees.
 * @param chase_interval Ticks between looks at the player.
 * @param chase_speed Flee speed.
 * @param count Number of points.
 * @param points Points as three integer words each.
 */
void set_flee_points(FieldEnemyActor* actor, float sight_range, float chase_interval, float chase_speed, s32 count,
                    const u32* points)
{
    actor->flee_points.release_nodes();
    actor->sight_range = sight_range;
    actor->chase_interval = chase_interval;
    actor->chase_speed = chase_speed;

    for (s32 i = 0; i < count; i++)
    {
        FieldPatrolPoint* node = new FieldPatrolPoint;
        node->point.x = (s32)points[0];
        node->point.y = (s32)points[1];
        node->point.z = (s32)points[2];
        points += 3;
        actor->flee_points.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Make the enemy's current position its home and set its chase range and timing.
 * @param actor Enemy to set up.
 * @param sight_range Distance from home within which the enemy chases the player.
 * @param chase_interval Ticks between looks at the player.
 * @param chase_speed Chase speed.
 */
void set_chase_home(FieldEnemyActor* actor, float sight_range, float chase_interval, float chase_speed)
{
    actor->home.set(actor->position);
    actor->sight_range = sight_range;
    actor->chase_interval = chase_interval;
    actor->chase_speed = chase_speed;
}

/**
 * @brief Load the enemy's alternative models.
 * @param key Resource key.
 * @return 1 when they load; otherwise 0.
 */
s32 FieldEnemyActor::load_resource(s32 key)
{
    return FieldCharacterActor::load_resource(key) != 0;
}

/** One of the two nearest patrol points away from the player, kept while searching. */
struct FieldFleeCandidate
{
    float distance;
    FieldPatrolPoint* point;
    FieldVec4B offset;
};

/**
 * @brief Test whether a list walk is back at the list's sentinel.
 * @param list List being walked.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool at_sentinel(const FieldUpdateList* list, const LibListSentinel* node)
{
    return (&list->sentinel == node) ? true : false;
}

/**
 * @brief Set a vector to (0, 0, 0, 1).
 * @param out Vector to set.
 */
static inline void reset_unit(FieldVec4A* out)
{
    const FieldVec4A* unit = &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    *out = *unit;
}

/**
 * @brief Get the actor's position.
 * @param actor Actor to read.
 * @return Position.
 */
static inline const FieldVec4B& actor_position(const FieldEnemyActor* actor)
{
    return reinterpret_cast<const FieldVec4B&>(actor->position);
}

/**
 * @brief Length of an offset's x, y and z through the VU0 helper.
 * @param offset Offset to measure.
 * @return Length.
 */
static inline float offset_length(const FieldVec4A& offset)
{
    FieldVec4A out;
    // TODO: Same as field_vector_length, but the registers only match with this pointer.
    FieldVec4A* length = &out;
    vu0_length_xyz(length, &offset);
    return out.x;
}

/**
 * @brief Chase or flee the player while it is within range, otherwise run FieldCharacterActor's movement.
 */
void FieldEnemyActor::step_motion()
{
    FieldVec4B move;

    if (is_streamed && (!load_requested || !load_finished))
    {
        return;
    }

    if (((FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->fixed.enemies_halted > 0)
    {
        const FieldVec4A* still = &FieldVec4A(0.0f);
        move.set(*still);
        velocity = reinterpret_cast<const FieldVec4A&>(move);
        reinterpret_cast<FieldVec4B&>(correction) = move_by_velocity(move, 0) - reinterpret_cast<const FieldVec4B&>(displacement);
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->script->event_active)
    {
        FieldCharacterActor::step_motion();
        return;
    }

    FieldPlayerActor* player = context->player;
    u8 active = 0;

    if (behavior && player->repel_time <= 0.0f)
    {
        u8 busy = test_actor_flags(player, ACTOR_FLAG_ON_EDGE);

        if (!busy)
        {
            if ((chase_timer -= field_frame_ticks()) <= 0.0f)
            {
                last_player_position.set(player->position);
                chase_timer = chase_interval;

                switch (behavior)
                {
                case ENEMY_BEHAVIOR_CHASE:
                    move = last_player_position - home;
                    break;
                case ENEMY_BEHAVIOR_FLEE:
                    move = last_player_position - reinterpret_cast<const FieldVec4B&>(position);
                    break;
                }

                if (field_vector_length(reinterpret_cast<const FieldVec4A&>(move)) <= sight_range)
                {
                    if (move_mode != MOVE_MODE_CHASE)
                    {
                        idle_move_mode = move_mode;
                        move_mode = MOVE_MODE_CHASE;
                    }

                    active = 1;
                }
            }
            else
            {
                active = 1;
            }
        }
    }

    if (!active && move_mode == MOVE_MODE_CHASE)
    {
        move_mode = idle_move_mode;
    }

    if (move_mode != MOVE_MODE_CHASE)
    {
        FieldCharacterActor::step_motion();
        return;
    }

    previous_position = position;
    reset_unit(&correction);
    const FieldVec4A* zero = &FieldVec4A(0.0f);
    move.set(*zero);

    switch (behavior)
    {
    case ENEMY_BEHAVIOR_CHASE:
    {
        move = last_player_position - actor_position(this);

        if (offset_length(reinterpret_cast<const FieldVec4A&>(move)) < 50.0f)
        {
            const FieldVec4A* stop = &FieldVec4A(0.0f);
            move.set(*stop);
        }
        else
        {
            move.w = 1.0f;
            lib_normalize4(&move.x);
            move *= chase_speed;
        }

        break;
    }
    case ENEMY_BEHAVIOR_FLEE:
        if (flee_points.node_count)
        {
            FieldFleeCandidate nearest[2];
            LibListSentinel* node = &flee_points.sentinel;

            for (s32 i = 0; i < 2; i++)
            {
                nearest[i].distance = 3.4028235e38f;
                nearest[i].point = 0;
            }

            FieldVec4B to_player;
            to_player = last_player_position - reinterpret_cast<const FieldVec4B&>(position);

            for (;;)
            {
                node = node->next;

                if (at_sentinel(&flee_points, node))
                {
                    break;
                }

                FieldPatrolPoint* other = reinterpret_cast<FieldPatrolPoint*>(node);
                FieldVec4B offset;
                offset = reinterpret_cast<const FieldVec4B&>(other->point) - reinterpret_cast<const FieldVec4B&>(position);

                if (dot_xyz(offset, to_player) <= 0.0f)
                {
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));

                    for (s32 i = 0; i < 2; i++)
                    {
                        if (!(nearest[i].distance <= distance))
                        {
                            nearest[i].distance = distance;
                            nearest[i].point = other;
                            nearest[i].offset.set(offset);
                            break;
                        }
                    }
                }
            }

            s32 count = 0;

            for (s32 i = 0; i < 2; i++)
            {
                if (!nearest[i].point)
                {
                    break;
                }

                count++;
            }

            if (count)
            {
                s32 pick;

                if (count == 2)
                {
                    if (!(nearest[0].distance <= nearest[1].distance))
                    {
                        FieldFleeCandidate swap;
                        swap = nearest[0];
                        nearest[0] = nearest[1];
                        nearest[1] = swap;
                    }

                    if (1.5f * nearest[0].distance < nearest[1].distance)
                    {
                        pick = 0;
                    }
                    else
                    {
                        count = resident_random_range(0, count);
                        pick = count;
                    }
                }
                else
                {
                    pick = 0;
                }

                move.set(nearest[pick].offset);
                move.w = 1.0f;
                lib_normalize4(&move.x);
                move *= chase_speed;
            }
        }

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(move)) == 0.0f)
        {
            move = reinterpret_cast<const FieldVec4B&>(position) - last_player_position;
            move.w = 1.0f;
            lib_normalize4(&move.x);
            move *= chase_speed;
        }

        break;
    }

    if (!test_actor_flags(this, ACTOR_FLAG_FLYING))
    {
        move.y = 0.0f;
    }

    reinterpret_cast<FieldVec4B&>(velocity) = move;
    reinterpret_cast<FieldVec4B&>(correction) = move_by_velocity(move, 0) - reinterpret_cast<const FieldVec4B&>(displacement);
}

/**
 * @brief Update the actor, then while it can act: write its battle back to its touch script once, and
 * keep its animation running even when it isn\'t drawn.
 */
void FieldEnemyActor::update()
{
    FieldCharacterActor::update();

    if (update_unless_paused() && scene != 0 && !motions_pending)
    {
        if (record_write_pending && battle_set)
        {
            record_write_pending = 0;

            FieldEncounterRecord* record = reinterpret_cast<FieldEncounterRecord*>(const_cast<u32*>(
                g_field_context_ref->context->script->find_next_record(touch_script, SCRIPT_OPCODE_START_ENCOUNTER)));

            if (record != 0)
            {
                record->set_battle_id(battle_id);
                record->set_formation(battle_formation);
            }
        }

        if (motion_list != 0)
        {
            motion_list->flags |= MOTION_ANIMATE_HIDDEN;
        }
    }
}

FieldPatrolPoint::~FieldPatrolPoint()
{
}
