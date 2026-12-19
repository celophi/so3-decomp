#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/timed_command_list.h"

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param code Command code to remove.
 */
void FieldListLinks::remove_commands_with_code(u32 code)
{
    FieldListLinks* current;
    FieldListLinks* node = next;

    for (;;)
    {
        current = node;

        if (null_node(node) || this == node)
        {
            break;
        }

        node = node->next;

        if (code == static_cast<FieldCommandNode*>(current)->code)
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

/** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
void FieldCommandList::update_nodes()
{
    FieldListLinks* list = reinterpret_cast<FieldListLinks*>(&sentinel);
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;
            break;
        }

        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldCommandNode*>(current)->execute())
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

/**
 * @brief Test the timer and remaining node count.
 * @return One when the timer is active or nodes remain.
 */
s32 FieldCommandList::is_finished()
{
    if (delay > 0.0f)
    {
        return 1;
    }

    return node_count != 0;
}

/** @brief Destroy the command list. */
FieldCommandList::~FieldCommandList()
{
    release_nodes();
}
