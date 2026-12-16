#include "include_asm.h"
#include "overlays/1067-00/window_base.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"

extern "C" s32 func_002CF190(FieldCountedList* list, void** object);

extern "C" s32 func_002CEFA0(FieldCountedList* list, void** object);

struct FieldByteCB
{
    u8 pad[0xCB];
    u8 value;
};

struct FieldBytePtr10
{
    u8 pad[0x10];
    FieldByteCB* target;
};

/**
 * @brief Find the final window in the associated-window chain.
 * @return Last window, including this window when it has no association.
 */
void* FieldClass15AE70::func_slot3c()
{
    FieldClass15AE70* window = this;

    if (window->func_slot44())
    {
        do
        {
            window = (FieldClass15AE70*)window->func_slot44();
        } while (window->func_slot44());
    }

    return window;
}

/**
 * @brief Enable window control and store the state code and flags.
 * @param code Byte state code.
 * @param flags Halfword state flags.
 */
void FieldClass15AE70::set_state(u8 code, u16 flags)
{
    func_slot24(1);
    unk08 = code;
    unk0a = flags;
}

/**
 * @brief Store the low byte of the activation value in the nested display.
 * @param object Receiver containing the display.
 * @param value Activation value.
 */
extern "C" void func_002CE510(FieldBytePtr10* object, u32 value)
{
    if (object->target)
    {
        object->target->value = value;
    }
}

/**
 * @brief Set display flags on the selected window lists.
 * @param flag Flag word forwarded to grids; its low byte updates other displays.
 * @param list_mask List groups selected by bits 0 through 6.
 */
void FieldClass15AE70::func_slot18(u32 flag, u32 list_mask)
{
    if (list_mask & 1)
    {
        FieldListNode* node = unk14.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 2)
    {
        FieldListNode* node = unk2c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 4)
    {
        for (FieldListNode* node = unk74.head->next; node; node = node->next)
        {
            func_0023CEA0(static_cast<FieldObject23CEA0*>(node->value), flag);
        }

        FieldListNode* node = unk80.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<FieldObject23CEA0*>(node->value)->unkad = value;
        }
    }

    if (list_mask & 8)
    {
        FieldListNode* node = unk38.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x10)
    {
        FieldListNode* node = unk44.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x20)
    {
        FieldListNode* node = unk8c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & 0x40)
    {
        FieldListNode* node = unk5c.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }
}

/**
 * @brief Queue a constructed container.
 * @param container Container to queue.
 * @return Zero for a null container, otherwise one.
 */
static inline u8 queue_container(LibContainer* container)
{
    if (!container)
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, container);
    return 1;
}

/** @brief Allocate and queue the container, configure its transform, and associate it with the window. */
s32 FieldClass15AE70::func_slot14(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z)
{
    unk10 = new (0) LibContainer;

    if (queue_container(unk10) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(unk10, first, x, y, second, z, third);
    func_slot50(associated);
    unka0 = x;
    unka4 = y;
    return 1;
}

/** @brief Allocate and queue the container with default mode words and zero depth. */
s32 FieldClass15AE70::func_slot10(u32 associated, float x, float y, s32 code)
{
    unk10 = new (0) LibContainer;

    if (queue_container(unk10) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(unk10, code, x, y, 0, 0.0f, 0);
    func_slot50(associated);
    unka0 = x;
    unka4 = y;
    return 1;
}

void FieldClass15AE70::func_slot0c()
{
    void* first = 0;

    while (func_002CF190(&unk74, &first))
    {
        ((LibListObject*)first)->destroy();
    }

    void* second = 0;

    while (func_002CEFA0(&unk80, &second))
    {
        ((LibListObject*)second)->destroy();
    }

    if (unk10)
    {
        static_cast<LibCallbackTransform&>(*unk10).destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldClass15AE70::~FieldClass15AE70()
{
}

FieldClass15AE70::FieldClass15AE70()
{
    unk04 = 0;
    unk08 = 0;
    unk0a = 0x80;
    unk0c = 0;
    unk10 = 0;
    unk98 = 0;
    unk9c = 0;
    unk0d = 0;
    unka4 = 0.0f;
    unka0 = 0;
}
