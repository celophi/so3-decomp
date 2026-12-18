#ifndef SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H
#define SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/record_selection.h"

class FieldClass153E30;

/** Partial field object with two object pointers and a signed state byte. */
typedef struct FieldObject153E20
{
    void func_00263C70(void* value);

    void func_00263C80(void* value);

    void* func_00263C90() const;

    void func_00263CA0(s8 value);

    s8 func_00263CB0() const;

    u8 unk00[0x20];
    void* unk20;
    void* unk24;
    s8 unk28;
} FieldObject153E20;

/** Head or value node in a linked list of opaque display payloads. */
typedef struct FieldListNode
{
    void* value;
    struct FieldListNode* next;

    ~FieldListNode()
    {
    }
} FieldListNode;

/** Linked display list with its head node and value count. */
typedef struct FieldCountedList
{
    /**
     * @brief Append a value at the tail of the list.
     * @param value Value to append.
     */
    void func_00264460(void* value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CEDA0();

    /**
     * @brief Unlink and free a node.
     * @param node Node to remove.
     * @return One when the node was found, otherwise zero.
     */
    s32 func_002644F0(FieldListNode* node);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CEF20();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_00264580();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 func_002CEFA0(void** value);

    /**
     * @brief Find the node holding a value.
     * @param value Value to find.
     * @param after Node to search after, or null to search from the start.
     * @return The matching node, or null.
     */
    FieldListNode* func_00264600(void* value, FieldListNode* after);

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 func_00264650(void** value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF110();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 func_002CF190(void** value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF300();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF480();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF600();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF780();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CF900();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CFA80();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CFC00();

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002CFD80();

    /**
     * @brief Append a value at the tail of the list.
     * @param value Value to append.
     */
    void func_002F30A0(void* value);

    /**
     * @brief Unlink and delete the node at an index.
     * @param index Zero-based node index.
     * @return One when the node existed, otherwise zero.
     */
    s32 func_002F3130(s32 index);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void func_002F31D0();

    /**
     * @brief Remove the first value from the list.
     * @param value Receives the removed value.
     * @return One when a value was removed, otherwise zero.
     */
    s32 func_002F3290(void** value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026E4E0(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026E850(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026E8E0(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026E970(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026EA00(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026EA90(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026EB60(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026EC30(void* value);

    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void func_0026ECC0(void* value);

    FieldListNode* head;
    s32 count;
} FieldCountedList;

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CD0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263D40(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D60(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00263D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00263E80(void* object);

/** Pointer list with vtable D_153EC0 in main data. */
class FieldClass153EC0 : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldClass153EC0();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldClass153EC0();
};

/** Partial FieldListObject receiver with MAIN vtable 0x153E30. */
class FieldClass153E30 : public FieldListObject
{
public:
    /** @brief Initialize the callback receiver and its Field base storage. */
    FieldClass153E30();

    virtual ~FieldClass153E30();

    /**
     * @brief Release the callback receiver through its virtual handler.
     */
    virtual void release();

    /**
     * @brief Report the receiver state.
     * @return Receiver state byte.
     */
    virtual u8 func_00264110();

    /**
     * @brief Append a non-null display child to the receiver list.
     * @param value Child to append.
     * @return One when a child was supplied, otherwise zero.
     */
    virtual s32 add_child(void* value);

    /**
     * @brief Unlink a registered display child and invoke its release hook.
     * @param value Child to remove.
     * @return Zero for a null child, otherwise one.
     */
    virtual s32 remove_child(void* value);

    /**
     * @brief Report the handler state.
     * @return Handler result.
     */
    virtual s32 func_00264080();

    /**
     * @brief Store the pointer at offset 0x20.
     * @param value Pointer to store.
     */
    virtual void func_00263C70(void* value);

    /**
     * @brief Get the pointer at offset 0x20.
     * @return Stored pointer.
     */
    virtual void* func_00261150();

    /**
     * @brief Store the pointer at offset 0x24.
     * @param value Pointer to store.
     */
    virtual void func_00263C80(void* value);

    /**
     * @brief Get the pointer at offset 0x24.
     * @return Stored pointer.
     */
    virtual void* func_00263C90();

    /**
     * @brief Store the byte at offset 0x28.
     * @param value Byte to store.
     */
    virtual void func_00263CA0(s8 value);

    /**
     * @brief Get the signed byte at offset 0x28.
     * @return Stored byte.
     */
    virtual s8 func_00263CB0();

    /**
     * @brief Return the loaded resource slot.
     * @return Zero in the base implementation.
     */
    virtual u32 get_resource_slot();

    /**
     * @brief Update the callback receiver.
     */
    virtual void func_00263E90();

    /**
     * @brief Report whether window setup finished.
     * @return Zero in the base implementation.
     */
    virtual u8 windows_ready();

    /**
     * @brief Load the completed resource buffer and create the windows.
     * @param buffer Completed resource buffer.
     * @return Zero in the base implementation.
     */
    virtual s32 on_resource_loaded(void* buffer);

    /**
     * @brief Create the menu windows.
     * @return Zero in the base implementation.
     */
    virtual s32 init_windows();

    /**
     * @brief Forward the flag to each child with all seven list bits selected.
     * @param flag Flag forwarded without narrowing.
     */
    virtual void func_00263E20(u32 flag);

    /** @brief Release the receiver's associated objects and queued children. */
    virtual void func_slot5c();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot60();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot64();

    /** @brief Default receiver hook. */
    virtual void func_slot68();

    /**
     * @brief Return the receiver's selection object.
     * @return Null in the base implementation.
     */
    virtual FieldRecordSelection* selected_records();

    /** @brief Default receiver hook. */
    virtual void func_slot70();

    /** @brief Default receiver hook. */
    virtual void func_slot74();

    /** @brief Default receiver hook. */
    virtual void func_slot78();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot7c();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot80();

    /**
     * @brief Default receiver hook.
     * @return Zero.
     */
    virtual s32 func_slot84();

    /** @brief Default receiver hook. */
    virtual void func_slot88();

    /**
     * @brief Release every child the receiver holds.
     * @return Always one.
     */
    s32 release_children();

    FieldClass153EC0 unk14;
    void* unk20;
    void* unk24;
    s8 unk28;
    u8 unk29;
    u8 unk2a[2];
    void* unk2c;
    class FieldClass153270* unk30;
};

#endif
