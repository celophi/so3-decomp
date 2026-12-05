#include "include_asm.h"
#include "overlays/1067-00/text_002F1B20.h"
#include "overlays/1067-00/text_002CD390.h"

extern "C" void func_002F31D0(FieldCountedList* list);

/** Partial target with a byte at offset 0x140. */
struct FieldByte140
{
    u8 pad[0x140];
    u8 value;
};

/** Partial global state with a target pointer at offset 0x20. */
struct FieldGlobal20
{
    u8 pad[0x20];
    FieldByte140* target;
};

extern "C" FieldGlobal20* D_001B643C;

/** Partial byte-buffer descriptor. */
struct FieldBufferView10
{
    u8* end;
    u8* start;
    s32 size;
    s32 used;
};

/** Partial owner of a 128-byte buffer and the two descriptors that point into it. */
struct FieldBufferOwner2F1B20
{
    u8 unk00[0x80];
    u8 buffer[0xF08];
    FieldBufferView10 view;
    u8 unkf98[0x60];
    u8* unkff8;
    s32 unkffc;
    s32 unk1000;
    FieldBufferView10* parent;
    u8 unk1008[3];
    u8 unk100b;
};

/**
 * @brief Point the owner's buffer descriptor at its 128-byte buffer and link the second descriptor to it.
 * @param owner Buffer owner.
 * @return Always 1.
 */
extern "C" s32 func_002F1B20(FieldBufferOwner2F1B20* owner)
{
    owner->view.end = &owner->unk100b;
    owner->view.start = owner->buffer;
    owner->view.size = 0x80;
    owner->view.used = 0;
    owner->unkff8 = &owner->unk100b;
    owner->unkffc = 1;
    owner->unk1000 = 0;
    owner->parent = &owner->view;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F1B60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F1E60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2340);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F23E0);

void func_002F2460(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2470);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2740);

extern "C" u8 func_002F2880(void* object)
{
    return D_001B643C->target->value;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2890);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2900);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2B20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2EC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F2F30);

FieldClass15B9F8::FieldClass15B9F8()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldClass15B9F8::~FieldClass15B9F8()
{
    func_002F31D0(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of the list.
 * @param list List to extend.
 * @param value Value to append.
 */
extern "C" void func_002F30A0(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F3130);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
extern "C" void func_002F31D0(FieldCountedList* list)
{
    FieldListNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

extern "C" void* func_002F3250(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

/**
 * @brief Remove the first value from the list.
 * @param list List to take from.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
extern "C" s32 func_002F3290(FieldCountedList* list, void** value)
{
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002F1B20", func_002F3300);
