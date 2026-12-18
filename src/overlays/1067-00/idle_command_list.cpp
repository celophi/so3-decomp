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
    if (player->unk7c)
    {
        return player->unk7c->unk50;
    }

    return 0;
}

/**
 * @brief Start the animation once the actor's current one has no callback.
 * @return Zero while the actor is busy, otherwise one.
 */
s32 FieldStartAnimationCommand::execute()
{
    FieldIdleCommandList* list = reinterpret_cast<FieldIdleCommandList*>(owner);
    u32 key;
    FieldAnimatedActor* actor = list->unk84;
    FieldMotionList* player = actor->motion_list;

    if (!player || field_current_callback(player) || player->unk88)
    {
        list->unk78 = 1.0f;
        return 0;
    }

    key = unk1c;
    key = (key & 0xFFFF) == 0xFFFF ? (key & 0xFFFF0000) | actor->motion_set : key;

    list->unk88 = key;
    list->unk04 = unk20;

    if (!reinterpret_cast<FieldKeyedListNode54*>(player)->find_by_key(key)
        && !g_field_context_ref->context->archives->find_entry_data('ANIM', key, 0))
    {
        refresh_command_list_state(list);
        return 1;
    }

    float start;
    float end;

    if (!(unk2c < 0.0f))
    {
        start = unk2c;
        end = unk34;
    }
    else
    {
        start = 0.0f;
        end = -unk2c;
    }

    u16 flags = 8;

    if (unk24 != -2)
    {
        flags |= 4;
    }

    player->set_parameters(key, flags, start, start, end, unk28, unk30);

    if (reinterpret_cast<FieldListLinks*>(owner) == next)
    {
        field_set_finish(player, list, unk24);
    }
    else if (unk24)
    {
        field_set_finish(player, list, unk24);
    }

    FieldMotionNode* node = player->unk7c;

    if (node && node->unk5c < 0)
    {
        node->unk5c = 0;
    }

    reinterpret_cast<FieldIdleCommandList*>(owner)->unk78 = 1.0f;
    return 1;
}

/** @brief Count down the delay, apply pending state, then run the queued commands until the actor's motion ends. */
void FieldIdleCommandList::update_nodes()
{
    if (unk8c != 0)
    {
        unk8c--;
    }
    else
    {
        if (unk8e_4)
        {
            unk8e_4 = 0;
            apply_pending_state();
        }

        if (unk8e_5)
        {
            FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&unk84->motion_list->unk7c->unk18->translation);
            position.y = 0.0f;
            func_00433730(static_cast<LibTransformOwner*>(unk84->transform)->get_transform_matrix(), &position, &position);
            unk84->set_position(&position);
            unk8e_5 = 0;
        }
    }

    if (unk8e_3)
    {
        FieldCommandList::update_nodes();
        FieldMotionList* animation = unk84->motion_list;

        if (animation && animation->unk7c && animation->unk7c->unk5c < 0 && animation->unk7c->flags.bit5)
        {
            if (unk8e_1)
            {
                unk8e_4 = 1;
            }

            if (node_count == 0)
            {
                unk8e_3 = 0;
            }
        }
    }
}

/**
 * @brief Clear the actor's word at 0x3B4, pick its idle table and restart its idle animation with no callback.
 * @param list Command list whose actor to reset.
 */
static inline void field_restart_idle(FieldIdleCommandList* list)
{
    list->unk84->func_00200110(0);
    FieldAnimatedActor* actor = list->unk84;
    actor->key_table = actor->uses_alternate_idle ? D_3014A0 : D_3013A0;
    actor = list->unk84;
    FieldMotionList* restart = actor->motion_list;
    restart->set_parameters(actor->motion_set | ((actor->uses_alternate_idle ? 0x20 : 0) << 16), 0xC, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    restart->unk94 = -1;
    restart->unk88 = 0;
}

/**
 * @brief Restart the actor's idle animation.
 */
void FieldIdleCommandList::restart_idle_animation()
{
    field_restart_idle(this);
}

/**
 * @brief Store the word at offset 0x3B4.
 * @param value Word to store.
 */
void FieldAnimatedActor::func_00200110(u32 value)
{
    move_state = value;
}

/**
 * @brief Turn the actor's current animation rotation a quarter turn about y, then apply the actor's orientation.
 */
void FieldIdleCommandList::apply_pending_state()
{
    FieldVec4B rotation = reinterpret_cast<const FieldVec4B&>(unk84->motion_list->unk7c->unk18->orientation);
    rotation = multiply_rotations(
        multiply_rotations(rotation, FieldVec4B(0.0f, -lib_sine(0.7853982f), 0.0f, lib_cosine(0.7853982f))),
        reinterpret_cast<const FieldVec4B&>(unk84->rotation));
    set_rotation_and_facing(unk84, reinterpret_cast<const FieldVec4A*>(&rotation), 0.0f);
    unk84->facing = FieldVec4A(0.0f);
}

/**
 * @brief Restart the actor's animation for the queued commands once the list is empty.
 * @param list Command list to refresh.
 */
void refresh_command_list_state(FieldIdleCommandList* list)
{
    if (list->node_count == 0)
    {
        FieldMotionList* animation = list->unk84->motion_list;

        if (list->unk8e_0)
        {
            field_restart_idle(list);
        }
        else
        {
            animation->unk94 = 1;
            animation->unk88 = 0;
        }

        if (list->unk8e_1)
        {
            list->unk8e_4 = 1;
        }

        if (list->unk8e_2)
        {
            list->unk8e_5 = 1;
        }

        list->unk8c = 1;
        animation->restart_current(0);

        animation->unkb4 |= 0x100;
        list->unk8e_3 = 0;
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
 * @param flags Options: bit 0 keeps the actor's animation, bit 1 sets animation flag 0x100, bit 2 hands the
 *        animation to the list, bits 3 and 4 select pending state.
 */
void start_queued_commands(FieldIdleCommandList* list, u32 flags)
{
    if (list->node_count != 0)
    {
        list->unk8e_3 = 1;
        list->unk8e_0 = !(flags & 0x1);
        list->unk8e_1 = (flags & 0x8) != 0;
        list->unk8e_2 = (flags & 0x10) != 0;
        list->unk84->func_00200110(0xFF);
        FieldMotionList* animation = list->unk84->motion_list;

        if (flags & 0x2)
        {
            animation->unkb4 |= 0x100;
        }
        else
        {
            animation->unkb4 &= ~0x100;
        }

        if (flags & 0x4)
        {
            animation->restart_current(list);
        }
        else
        {
            animation->restart_current(0);

            animation->unk94 = 1;
            animation->unk88 = 0;

            if (animation->unk7c)
            {
                animation->unk7c->flags.bit0 = 0;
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
 * @brief Read the word at offset 0x88.
 * @return The stored word.
 */
u32 FieldIdleCommandList::func_002006E0()
{
    return unk88;
}
