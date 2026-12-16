#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/timed_command_list.h"

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param sentinel Command list sentinel.
 * @param code Command code to remove.
 */
extern "C" void func_00239720(FieldClass150060* sentinel, u32 code)
{
    FieldClass150060* current;
    FieldClass150060* node = sentinel->unk08;

    for (;;)
    {
        current = node;

        if (null_node(node) || sentinel == node)
        {
            break;
        }

        node = node->unk08;

        if (code == static_cast<FieldClass150440*>(current)->unk18)
        {
            lib_object_detach_owner(current);
            static_cast<FieldClass150440*>(current)->func_001DD7B0();
        }
    }
}

void FieldClass152FA0::update_nodes()
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
    FieldClass150060* current;
    FieldClass150060* node = list->unk08;

    for (;;)
    {
        if (unk78 > 0.0f)
        {
            unk78 -= g_frame_ticks;
            break;
        }

        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->unk08;

        if (static_cast<FieldClass150440*>(current)->execute())
        {
            lib_object_detach_owner(current);
            static_cast<FieldClass150440*>(current)->func_001DD7B0();
        }
    }
}

s32 FieldClass152FA0::func_00239880()
{
    if (unk78 > 0.0f)
    {
        return 1;
    }

    return node_count != 0;
}

FieldClass152FA0::~FieldClass152FA0()
{
    func_001DD730();
}
