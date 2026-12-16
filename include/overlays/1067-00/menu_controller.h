#ifndef SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H
#define SO3_OVERLAYS_1067_00_MENU_CONTROLLER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/record_selection.h"

#ifdef __cplusplus
class FieldClass153E30;
#else
typedef struct FieldClass153E30 FieldClass153E30;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Partial field object with two object pointers and a signed state byte. */
typedef struct FieldObject153E20
{
    u8 unk00[0x20];
    void* unk20;
    void* unk24;
    s8 unk28;
} FieldObject153E20;
#ifdef __cplusplus
}
#endif

/** Head or value node in a linked list of opaque display payloads. */
typedef struct FieldListNode
{
    void* value;
    struct FieldListNode* next;
#ifdef __cplusplus

    ~FieldListNode()
    {
    }
#endif
} FieldListNode;

/** Linked display list with its head node and value count. */
typedef struct FieldCountedList
{
    FieldListNode* head;
    s32 count;
} FieldCountedList;

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Store the object pointer at offset 0x20. */
void func_00263C70(FieldObject153E20* object, void* value);

/** @brief Store the object pointer at offset 0x24. */
void func_00263C80(FieldObject153E20* object, void* value);

/** @brief Read the object pointer at offset 0x24. */
void* func_00263C90(const FieldObject153E20* object);

/** @brief Store the signed state byte at offset 0x28. */
void func_00263CA0(FieldObject153E20* object, s8 value);

/** @brief Read the signed state byte at offset 0x28. */
s8 func_00263CB0(const FieldObject153E20* object);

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
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Release every child the receiver holds.
 * @param receiver Callback receiver.
 * @return Always one.
 */
extern "C" s32 func_00264010(FieldClass153E30* receiver);
#endif

extern "C" void func_00264580(FieldCountedList* list);

extern "C" void func_00264460(FieldCountedList* list, void* value);

extern "C" s32 func_00264650(FieldCountedList* list, void** value);
#ifdef __cplusplus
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
    virtual void func_001DD7B0();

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

#endif
