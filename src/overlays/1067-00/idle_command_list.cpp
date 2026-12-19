#include "include_asm.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"

// TODO: The game inlines all five base destructors here, one more than the default inline depth allows.
#pragma push
#pragma inline_depth(5)
/** @brief Destroy the command node. */
FieldStartAnimationCommand::~FieldStartAnimationCommand()
{
}
#pragma pop

/**
 * @brief Read the callback of the player's current animation.
 * @param player Animation player.
 * @return The callback, or null when nothing is playing.
 */
static inline FieldCallback* field_current_callback(FieldMotionList* player)
{
    if (player->current)
    {
        return player->current->callback;
    }

    return 0;
}

/**
 * @brief Start the animation once the actor's current one has no callback; an animation that can't be found ends the
 * list's commands instead.
 * @return Zero while the actor is busy, otherwise one.
 */
s32 FieldStartAnimationCommand::execute()
{
    FieldIdleCommandList* list = reinterpret_cast<FieldIdleCommandList*>(owner);
    u32 motion_key;
    FieldAnimatedActor* actor = list->actor;
    FieldMotionList* player = actor->motion_list;

    if (!player || field_current_callback(player) || player->callback)
    {
        list->delay = 1.0f;
        return 0;
    }

    motion_key = key;
    motion_key = (motion_key & 0xFFFF) == 0xFFFF ? (motion_key & 0xFFFF0000) | actor->motion_set : motion_key;

    list->current_key = motion_key;
    list->move_flags = move_flags;

    if (!reinterpret_cast<FieldKeyedListNode54*>(player)->find_by_key(motion_key)
        && !g_field_context_ref->context->archives->find_entry_data('ANIM', motion_key, 0))
    {
        refresh_command_list_state(list);
        return 1;
    }

    float start;
    float blend;

    if (!(start_frame < 0.0f))
    {
        start = start_frame;
        blend = blend_time;
    }
    else
    {
        start = 0.0f;
        blend = -start_frame;
    }

    u16 flags = MOTION_FLAG_8;

    if (loop_count != -2)
    {
        flags |= MOTION_REPEAT;
    }

    player->set_parameters(motion_key, flags, start, start, blend, speed, end_frame);

    if (reinterpret_cast<FieldListLinks*>(owner) == next)
    {
        field_set_finish(player, list, loop_count);
    }
    else if (loop_count)
    {
        field_set_finish(player, list, loop_count);
    }

    FieldMotionNode* node = player->current;

    if (node && node->loop_count < 0)
    {
        node->loop_count = 0;
    }

    reinterpret_cast<FieldIdleCommandList*>(owner)->delay = 1.0f;
    return 1;
}

/**
 * @brief After the wait frames, take over the finished animation's root rotation or translation when asked, then run
 * the queued commands until the last one's animation ends.
 */
void FieldIdleCommandList::update_nodes()
{
    if (wait_frames != 0)
    {
        wait_frames--;
    }
    else
    {
        if (root_rotation_pending)
        {
            root_rotation_pending = 0;
            apply_root_rotation();
        }

        if (root_translation_pending)
        {
            FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&actor->motion_list->current->animation_target->translation);
            position.y = 0.0f;
            func_00433730(static_cast<LibTransformOwner*>(actor->transform)->get_transform_matrix(), &position, &position);
            actor->set_position(&position);
            root_translation_pending = 0;
        }
    }

    if (running)
    {
        FieldCommandList::update_nodes();
        FieldMotionList* animation = actor->motion_list;

        if (animation && animation->current && animation->current->loop_count < 0 && animation->current->flags.completed)
        {
            if (use_root_rotation)
            {
                root_rotation_pending = 1;
            }

            if (node_count == 0)
            {
                running = 0;
            }
        }
    }
}

/**
 * @brief Put the actor back in its walking state: pick its idle key table and loop its idle animation with no
 * callback.
 * @param list Command list whose actor to reset.
 */
static inline void field_restart_idle(FieldIdleCommandList* list)
{
    list->actor->set_move_state(0);
    FieldAnimatedActor* actor = list->actor;
    actor->key_table = actor->uses_alternate_idle ? g_alternate_key_table : g_default_key_table;
    actor = list->actor;
    FieldMotionList* restart = actor->motion_list;
    restart->set_parameters(actor->motion_set | ((actor->uses_alternate_idle ? MOTION_ALTERNATE_IDLE : 0) << 16), MOTION_FLAG_8 | MOTION_REPEAT, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    restart->loop_count = -1;
    restart->callback = 0;
}

/**
 * @brief Restart the actor's idle animation.
 */
void FieldIdleCommandList::restart_idle_animation()
{
    field_restart_idle(this);
}

/**
 * @brief Set the movement state.
 * @param value Movement state (MOVE_STATE_SCRIPTED hands the actor to its current animation).
 */
void FieldAnimatedActor::set_move_state(u32 value)
{
    move_state = value;
}

/**
 * @brief Take over the current animation's root rotation: combine it, turned a quarter turn about y, with the actor's
 * rotation and face that way.
 */
void FieldIdleCommandList::apply_root_rotation()
{
    FieldVec4B rotation = reinterpret_cast<const FieldVec4B&>(actor->motion_list->current->animation_target->orientation);
    rotation = multiply_rotations(
        multiply_rotations(rotation, FieldVec4B(0.0f, -lib_sine(0.7853982f), 0.0f, lib_cosine(0.7853982f))),
        reinterpret_cast<const FieldVec4B&>(actor->rotation));
    set_rotation_and_facing(actor, reinterpret_cast<const FieldVec4A*>(&rotation), 0.0f);
    actor->facing = FieldVec4A(0.0f);
}

/**
 * @brief Once the list is empty, finish its commands: restart the actor's idle animation (or let the current one run
 * out), flag the root motion to take over and wait a frame.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list)
{
    if (list->node_count == 0)
    {
        FieldMotionList* animation = list->actor->motion_list;

        if (list->restart_idle)
        {
            field_restart_idle(list);
        }
        else
        {
            animation->loop_count = 1;
            animation->callback = 0;
        }

        if (list->use_root_rotation)
        {
            list->root_rotation_pending = 1;
        }

        if (list->use_root_translation)
        {
            list->root_translation_pending = 1;
        }

        list->wait_frames = 1;
        animation->restart_current(0);

        animation->flags |= MOTION_FLAG_100;
        list->running = 0;
        return;
    }
}

/**
 * @brief Refresh the state, then run the queued commands.
 * @param arg Unused.
 */
void FieldIdleCommandList::on_notify(void* arg)
{
    refresh_command_list_state(this);
    update_nodes();
}

/**
 * @brief Start running the queued commands with the given options.
 * @param list Command list to start.
 * @param flags FieldIdleCommandStartFlags.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags)
{
    if (list->node_count != 0)
    {
        list->running = 1;
        list->restart_idle = !(flags & IDLE_START_KEEP_MOTION);
        list->use_root_rotation = (flags & IDLE_START_ROOT_ROTATION) != 0;
        list->use_root_translation = (flags & IDLE_START_ROOT_TRANSLATION) != 0;
        list->actor->set_move_state(MOVE_STATE_SCRIPTED);
        FieldMotionList* animation = list->actor->motion_list;

        if (flags & IDLE_START_MOTION_FLAG_100)
        {
            animation->flags |= MOTION_FLAG_100;
        }
        else
        {
            animation->flags &= ~MOTION_FLAG_100;
        }

        if (flags & IDLE_START_NOTIFY_LIST)
        {
            animation->restart_current(list);
        }
        else
        {
            animation->restart_current(0);

            animation->loop_count = 1;
            animation->callback = 0;

            if (animation->current)
            {
                animation->current->flags.repeat = 0;
            }
        }
    }
}

/** @brief Delete the listed objects and destroy the command list. */
FieldIdleCommandList::~FieldIdleCommandList()
{
    release_nodes();
}

/**
 * @brief Test whether nodes remain.
 * @return One when the list holds nodes.
 */
s32 FieldIdleCommandList::is_finished()
{
    return node_count != 0;
}

/**
 * @brief Report the key of the animation the last start-animation command played.
 * @return Animation key.
 */
u32 FieldIdleCommandList::animation_key()
{
    return current_key;
}
