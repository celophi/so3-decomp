#include "include_asm.h"
#include "clamp.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00213F40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/debug_build.h"

void func_0027D300(void* object, u32 value, u8 old_flags);

struct FieldFlagAt69F
{
    u8 pad00[0x69F];
    u8 unk69f_0 : 1;
    u8 unk69f_1 : 1;
    u8 unk69f_2 : 1;
    u8 unk69f_3 : 5;
};

/**
 * @brief Set bit 2 at receiver offset 0x69F, then pass the old byte to the helper.
 * @param object Receiver whose flag byte is updated.
 * @param value Second value forwarded to the helper.
 */
void func_00219560(FieldFlagAt69F* object, u32 value)
{
    u8 old_flags = *(u8*)((u8*)object + 0x69F);
    object->unk69f_2 = 1;
    func_0027D300(object, value, old_flags);
}

/** @brief Release the patrol points, then destroy the enemy. */
FieldEnemyActor::~FieldEnemyActor()
{
    flee_points.release_nodes();
}

void FieldCharacterActor::set_position(const FieldVec4A* value)
{
    FieldAnimatedActor::set_position(value);
    home_position = *value;
}

void func_00219670(void* object)
{
}

/**
 * @brief Set whether the enemy ignores contact with the player, and turn its shape channel's lines on or off with it.
 * @param actor Enemy to change.
 * @param enabled Nonzero to ignore contact.
 */
void set_enemy_ignores_player(FieldEnemyActor* actor, u8 enabled)
{
    actor->ignores_player_contact = enabled;

    if (actor->shape_channel && actor->ignores_player_contact != enabled)
    {
        static_cast<FieldBoundShapeChannel*>(actor->shape_channel)->set_shape_lines(enabled);
    }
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

struct FieldVectorState19810
{
    u8 pad00[0x20];
    unsigned __int128 value20;
    u8 pad30[0x620];
    unsigned __int128 value650;
    u8 pad660[0x20];
    float value680;
    u8 pad684[4];
    float value688;
    float value68C;
};

void func_00219810(void* object, float x, float y, float z)
{
    FieldVectorState19810* state = (FieldVectorState19810*)object;
    state->value650 = state->value20;
    state->value680 = x;
    state->value688 = y;
    state->value68C = z;
}

/**
 * @brief Test whether a model entry is listed and has its byte at 0x18 set.
 * @param entry Model entry.
 * @return True when both hold.
 */
static inline bool entry_is_used(const LibModelEntry* entry)
{
    return entry->listed && entry->unk18;
}

/**
 * @brief Load the enemy's alternative models, and report in the debug state how many matrix entries (kind 1) of
 *        its models are in use.
 * @param key Resource key.
 * @return 1 when they load; otherwise 0.
 */
s32 FieldEnemyActor::load_resource(s32 key)
{
    if (!FieldCharacterActor::load_resource(key))
    {
        return 0;
    }

    if (unk90)
    {
        unk90->unk18 = 2;
    }

    if (scene)
    {
        LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(scene, 0));
        s32 count = 0;

        while (model)
        {
            LibListSentinel* head = &model->children.sentinel;
            LibListSentinel* node = head;

            for (;;)
            {
                node = node->next;

                if (head == node)
                {
                    break;
                }

                LibModelEntry* entry = static_cast<LibModelEntry*>(node);

                if (entry->kind == 1 && entry_is_used(entry))
                {
                    count++;
                }
            }

            model = static_cast<LibModel*>(lib_find_next_renderable_entry(scene, model));
        }

        if (count)
        {
            func_002BB300(g_field_context_ref->context->debug_state, 0x75, key, reinterpret_cast<void*>(count));
        }
    }

    return 1;
}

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

/** One of the two nearest patrol points away from the player, kept while searching. */
struct FieldFleeCandidate
{
    float distance;
    FieldPatrolPoint* point;
    FieldVec4B offset;
};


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
 * @brief Get the actor's position.
 * @param actor Actor to read.
 * @return Position.
 */
static inline const FieldVec4B& actor_position(const FieldEnemyActor* actor)
{
    return reinterpret_cast<const FieldVec4B&>(actor->position);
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
 * @brief Chase or flee the player while it is within range, otherwise run FieldCharacterActor's movement.
 */
void FieldEnemyActor::step_motion()
{
    FieldVec4B move;

    if (is_streamed && (!load_requested || !load_finished))
    {
        return;
    }

    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if ((field_debug_options(g_field_context_ref->context->debug_state) & 0x80) || values->fixed.enemies_halted > 0)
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
        if (!(field_debug_options(context->debug_state) & 0x2000))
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
 * @brief Update the actor, then while it can act: write its pending key and level back to its script record
 * once, and mark its animation.
 */
void FieldEnemyActor::update()
{
    FieldCharacterActor::update();

    if (update_unless_paused() && scene != 0 && !motions_pending)
    {
        if (record_write_pending && battle_set)
        {
            record_write_pending = 0;

            u32* record = const_cast<u32*>(g_field_context_ref->context->script->find_next_record(touch_script, 0x38));

            if (record != 0)
            {
                record[1] = (record[1] & 0xFFFF0000) | (u16)battle_group;
                record[2] = (record[2] & 0xFFFFFF) | (battle_kind << 24);
            }
        }

        if (motion_list != 0)
        {
            motion_list->flags |= 0x200;
        }
    }
}

FieldPatrolPoint::~FieldPatrolPoint()
{
}
