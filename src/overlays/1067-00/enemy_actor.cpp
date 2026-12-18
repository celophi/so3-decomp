#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/character_actor.h"

/**
 * @brief Test bits of the actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set, otherwise zero.
 */
static inline u8 has_unk204_bits(FieldCharacterActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

/**
 * @brief Mark the actor's third flag, then run the base slot 0x24 handler.
 * @param mode Mode passed through to the base handler.
 */
void FieldEnemyActor::func_00239940(s32 mode)
{
    reload_started = 1;
    FieldCharacterActor::unload(mode);
}

/** @brief Destroy the object, clearing the list at unk5d0 first. */
FieldEnemyActor::~FieldEnemyActor()
{
    patrol_points.release_nodes();
}

/**
 * @brief Set or clear bit 0 of the actor byte at 0x69F.
 * @param actor Actor containing the flag byte.
 * @param enabled Nonzero to set the bit; zero to clear it.
 */
void func_00239A10(FieldEnemyActor* actor, u32 enabled)
{
    actor->ignores_player_contact = enabled;
}

/** List node holding one point, with vtable D_153080 in main data. */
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
 * @brief Store three supplied floats and replace the actor's point list.
 * @param actor Actor receiving the points.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 * @param count Number of three-word integer points.
 * @param points Integer points converted to vectors.
 */
void set_point_list(FieldEnemyActor* actor, float first, float second, float third, s32 count, const u32* points)
{
    actor->patrol_points.release_nodes();
    actor->sight_range = first;
    actor->chase_interval = second;
    actor->chase_speed = third;

    for (s32 i = 0; i < count; i++)
    {
        FieldPatrolPoint* node = new FieldPatrolPoint;
        node->point.x = (s32)points[0];
        node->point.y = (s32)points[1];
        node->point.z = (s32)points[2];
        points += 3;
        actor->patrol_points.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Copy the actor's position and store three supplied floats.
 * @param actor Actor containing the vector and float fields.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 */
void func_00239B60(FieldEnemyActor* actor, float first, float second, float third)
{
    actor->home.set(actor->position);
    actor->sight_range = first;
    actor->chase_interval = second;
    actor->chase_speed = third;
}

s32 func_00239B80(void* object, s32 key)
{
    return load_alternative_models(object, key) != 0;
}

/** One of the two nearest listed actors behind the receiver, kept while searching. */
struct FieldNearActor20
{
    float distance;
    FieldActor* actor;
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
void FieldEnemyActor::chase_or_flee()
{
    FieldVec4B velocity;

    if (is_streamed && (!load_requested || !load_finished))
    {
        return;
    }

    if (((ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unk1bc > 0)
    {
        const FieldVec4A* still = &FieldVec4A(0.0f);
        velocity.set(*still);
        this->velocity = reinterpret_cast<const FieldVec4A&>(velocity);
        reinterpret_cast<FieldVec4B&>(correction) = move_by_velocity(velocity, 0) - reinterpret_cast<const FieldVec4B&>(displacement);
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->script->event_active)
    {
        FieldCharacterActor::update_movement();
        return;
    }

    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(context->player);
    u8 active = 0;

    if (behavior && player->repel_time <= 0.0f)
    {
        u8 busy = has_unk204_bits(player, 0x200);

        if (!busy)
        {
            if ((chase_timer -= field_frame_ticks()) <= 0.0f)
            {
                last_player_position.set(player->position);
                chase_timer = chase_interval;

                switch (behavior)
                {
                case 1:
                    velocity = last_player_position - home;
                    break;
                case 2:
                    velocity = last_player_position - reinterpret_cast<const FieldVec4B&>(position);
                    break;
                }

                if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) <= sight_range)
                {
                    if (move_mode != 4)
                    {
                        idle_move_mode = move_mode;
                        move_mode = 4;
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

    if (!active && move_mode == 4)
    {
        move_mode = idle_move_mode;
    }

    if (move_mode != 4)
    {
        FieldCharacterActor::update_movement();
        return;
    }

    previous_position = position;
    reset_unit(&correction);
    const FieldVec4A* zero = &FieldVec4A(0.0f);
    velocity.set(*zero);

    switch (behavior)
    {
    case 1:
    {
        velocity = last_player_position - actor_position(this);

        if (offset_length(reinterpret_cast<const FieldVec4A&>(velocity)) < 50.0f)
        {
            const FieldVec4A* stop = &FieldVec4A(0.0f);
            velocity.set(*stop);
        }
        else
        {
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= chase_speed;
        }

        break;
    }
    case 2:
        if (patrol_points.node_count)
        {
            FieldNearActor20 nearest[2];
            LibListSentinel* node = &patrol_points.sentinel;

            for (s32 i = 0; i < 2; i++)
            {
                nearest[i].distance = 3.4028235e38f;
                nearest[i].actor = 0;
            }

            FieldVec4B to_player;
            to_player = last_player_position - reinterpret_cast<const FieldVec4B&>(position);

            for (;;)
            {
                node = node->next;

                if (at_sentinel(&patrol_points, node))
                {
                    break;
                }

                FieldActor* other = reinterpret_cast<FieldActor*>(node);
                FieldVec4B offset;
                offset = reinterpret_cast<const FieldVec4B&>(other->position) - reinterpret_cast<const FieldVec4B&>(position);

                if (dot_xyz(offset, to_player) <= 0.0f)
                {
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));

                    for (s32 i = 0; i < 2; i++)
                    {
                        if (!(nearest[i].distance <= distance))
                        {
                            nearest[i].distance = distance;
                            nearest[i].actor = other;
                            nearest[i].offset.set(offset);
                            break;
                        }
                    }
                }
            }

            s32 count = 0;

            for (s32 i = 0; i < 2; i++)
            {
                if (!nearest[i].actor)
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
                        FieldNearActor20 swap;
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

                velocity.set(nearest[pick].offset);
                velocity.w = 1.0f;
                func_004CF640(&velocity.x);
                velocity *= chase_speed;
            }
        }

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) == 0.0f)
        {
            velocity = reinterpret_cast<const FieldVec4B&>(position) - last_player_position;
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= chase_speed;
        }

        break;
    }

    if (!has_unk204_bits(this, 2))
    {
        velocity.y = 0.0f;
    }

    reinterpret_cast<FieldVec4B&>(this->velocity) = velocity;
    reinterpret_cast<FieldVec4B&>(correction) = move_by_velocity(velocity, 0) - reinterpret_cast<const FieldVec4B&>(displacement);
}

/**
 * @brief Update the actor, then while it can act: write its pending key and level back to its script record
 * once, and mark its animation.
 */
void FieldEnemyActor::update()
{
    FieldCharacterActor::update();

    if (update_unless_paused() && scene != 0 && !motions_pending)
    {
        if (reload_started && battle_set)
        {
            reload_started = 0;

            u32* record = const_cast<u32*>(reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->find_next_record(touch_script, 0x38));

            if (record != 0)
            {
                record[1] = (record[1] & 0xFFFF0000) | (u16)battle_group;
                record[2] = (record[2] & 0xFFFFFF) | (battle_kind << 24);
            }
        }

        if (motion_list != 0)
        {
            motion_list->unkb4 |= 0x200;
        }
    }
}

FieldPatrolPoint::~FieldPatrolPoint()
{
}
