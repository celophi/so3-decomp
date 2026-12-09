#ifndef SO3_OVERLAYS_1067_00_TEXT_00202240_H
#define SO3_OVERLAYS_1067_00_TEXT_00202240_H

#include "types.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_00202240_callbacks.h"

#ifdef __cplusplus
/** Queued field object storing a channel index, float value and flags. */
class FieldClass150F50 : public FieldListObject
{
public:
    virtual ~FieldClass150F50();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Advance the keyed object's kind-0x17 scene entries by the stored time at 30 or 60 frames a second, then
     * detach and destroy this object; a non-negative float at 0x90 leaves it in place.
     */
    virtual void update();

    s32 unk14;
    float unk18;
    u32 unk1c;
};

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Combine the receiver and owner components into a packed resource key.
 * @param object Receiver supplying the key components.
 * @return The combined packed key.
 */
u32 func_00202240(const FieldPackedKeySource* object);

/**
 * @brief Initialize two aligned vectors and clear related fields.
 * @param obj Transform receiver.
 */
void func_00202BF0(FieldTransform* obj);

/**
 * @brief Set the receiver flag after a successful helper call.
 * @param obj Receiver to update.
 * @return True if the helper succeeds.
 */
bool func_00203930(FieldState3BA* obj);

/**
 * @brief Update target flags for marked list entries.
 * @param object List owner.
 * @param value Selects whether to clear or set the flag.
 */
void func_00206200(FieldListAC* object, bool value);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/**
 * Partial base of the field object classes, with vtable D_150F90 in main data.
 * Derived classes set a type bit in unk78 (0x1 FieldClass151510, 0x2
 * FieldClass152430, 0x400 FieldClass153330, 0x20000 FieldClass15B090).
 */
class FieldClass150F90 : public FieldListObject
{
public:
    /** @brief Set the default vectors, clear the table pointers and flags, and set unk74 to -1 and unk90 to 3.0. */
    FieldClass150F90();

    /** @brief Destroy the object. */
    virtual ~FieldClass150F90();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Virtual handler slot 2. */
    virtual void func_001DD7B0();

    /** @brief Virtual handler slot 3. */
    virtual void update();

    /** @brief Virtual handler slot 5. */
    virtual void func_00204210();

    /**
     * @brief Load the actor resource selected by its key.
     * @param key Resource key, or -1 for the sentinel path.
     * @return One on success, zero when resource setup fails.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Virtual handler slot 7.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Test or update the actor using another object.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 func_00204480(void* other);

    /**
     * @brief Test the table pointer, bit 0 at offset 0x8C and the float at offset 0x90.
     * @return True when the table at offset 0x7C is set, bit 0 at offset 0x8C is clear and the float is not positive.
     */
    virtual bool func_00204420();

    /**
     * @brief Virtual handler slot 10.
     * @return A value whose meaning is not yet known.
     */
    virtual s32 func_00205140();

    /**
     * @brief Virtual handler slot 11.
     * @param arg Argument whose meaning is not yet known.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Update the table at offset 0x7C and, when enabling, run slot 14; optionally store the setting in bit 5 at offset 0x8C.
     * @param enable Nonzero to enable.
     * @param update Nonzero to store !enable in bit 5 at offset 0x8C.
     */
    virtual void func_00204370(u8 enable, s32 update);

    /** @brief Default handler that performs no work. */
    virtual void func_001DE3B0();

    /**
     * @brief Store !enable in bit 6 at offset 0x8C, then update the matching table entries.
     * @param enable Nonzero to enable.
     */
    virtual void func_002042A0(u8 enable);

    /**
     * @brief Copy a 16-byte vector to offset 0x20.
     * @param value Vector to copy.
     */
    virtual void func_00205710(const FieldVec4A* value);

    /**
     * @brief Set type bits in unk78.
     * @param bits Bits to set.
     */
    void set_type_bits(u32 bits)
    {
        unk78 |= bits;
    }

    /**
     * @brief Move to a position, flagging the move when it differs from the current one.
     * @param position New position.
     */
    void set_position(const FieldVec4A& position)
    {
        if (reinterpret_cast<const u64*>(&unk40)[0] != reinterpret_cast<const u64*>(&position)[0] ||
            reinterpret_cast<const u64*>(&unk40)[1] != reinterpret_cast<const u64*>(&position)[1])
        {
            unk8c_4 = 1;
        }

        unk40 = position;
    }

    /**
     * @brief Test bits of the word at offset 0x70.
     * @param mask Bits to test.
     * @return True when any bit in mask is set.
     */
    bool test_unk70(u32 mask)
    {
        if (unk70 & mask)
        {
            return true;
        }

        return false;
    }

    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    s32 unk70;
    s32 unk74;
    u32 unk78;
    void* unk7c;
    void* unk80;
    FieldClass150F90* unk84;
    u32 unk88;
    u8 unk8c_0 : 1;
    u8 unk8c_1 : 1;
    u8 unk8c_2 : 1;
    u8 unk8c_3 : 1;
    u8 unk8c_4 : 1;
    u8 unk8c_5 : 1;
    u8 unk8c_6 : 1;
    u8 unk8c_7 : 1;
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
    u8 unk8e[2];
    float unk90;
};

struct FieldItem10;

/** Partial FieldClass150F90 with vtable D_1511F0 in main data. */
class FieldClass1511F0 : public FieldClass150F90
{
public:
    /** @brief Clear the item table, select mode two and mark the object type. */
    FieldClass1511F0()
    {
        unka0 = 0;
        items = 0;
        count = 0;
        unkac = 2;
        unkad_0 = 0;
        set_type_bits(0x40);
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass1511F0();

    /** @brief Run the item helper and clear the pending bit when an item source is present. */
    virtual void update();

    /**
     * @brief Virtual handler slot 11.
     * @param arg Argument whose meaning is not yet known.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Show or hide the targets of the active items with a mode.
     * @param enable Nonzero clears the targets' hidden bit; zero sets it.
     */
    virtual void func_002042A0(u8 enable);

    /** @brief Release the base object, then release every item target and free the item array. */
    virtual void func_001DD7B0();

    void* unka0;
    FieldItem10* items;
    s32 count;
    u8 unkac;
    u8 unkad_0 : 1;
    u8 unkad_1_7 : 7;
    u8 unkae[2];
};
#endif

#ifdef __cplusplus
struct FieldItemOwner;

extern "C"
{
    u32 func_00204DC0(void* object);

    /**
     * @brief Push the object's position, rotation and scale to its bound transform.
     * @param object Object to sync.
     */
    void func_00204FC0(FieldClass150F90* object);

    /**
     * @brief Set or clear bit 12 of the flags of every unused mode-one item.
     * @param object Owner of the item table.
     * @param enabled True to set the bit, false to clear it.
     */
    void func_00203E20(FieldItemOwner* object, bool enabled);

    /**
     * @brief Store a byte at offset 0x83C of every kind-0x120 renderable entry of the object.
     * @param object Object owning the renderable entries.
     * @param value Byte to store.
     */
    void func_00203EB0(FieldClass150F90* object, u8 value);

    /**
     * @brief Store a flag at offset 0x83E of every kind-0x120 renderable entry of the object.
     * @param object Object owning the renderable entries.
     * @param enabled Flag to store.
     */
    void func_00203F30(FieldClass150F90* object, u8 enabled);
}
#endif

#endif
