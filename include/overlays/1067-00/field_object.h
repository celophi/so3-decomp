#ifndef SO3_OVERLAYS_1067_00_FIELD_OBJECT_H
#define SO3_OVERLAYS_1067_00_FIELD_OBJECT_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"

#ifdef __cplusplus
class FieldClass150F90;
struct FieldVec4A;
struct ResidentContextObject58;
struct ResidentHeap;
#else
typedef struct FieldClass150F90 FieldClass150F90;
typedef struct FieldVec4A FieldVec4A;
typedef struct ResidentContextObject58 ResidentContextObject58;
typedef struct ResidentHeap ResidentHeap;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
 * @param object Resource list to search.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
 * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
 */
void* func_00201EA0(FieldResourceList14* object, u32 kind, u32 key, s8* result);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {
    u32 func_00204DC0(void* object);

    /**
     * @brief Push the object's position, rotation and scale to its bound transform.
     * @param object Object to sync.
     */
    void func_00204FC0(FieldClass150F90* object);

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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Light mask.
 */
void func_00204070(FieldClass150F90* object, u32 value);

/**
 * @brief Store a float on the scene entries of kinds 0x17-0x1A and 0x1E, recording in bit 7 at 0x8C whether it is
 * negative.
 * @param object FieldClass150F90 receiver with the scene.
 * @param value Float to apply.
 */
void func_002040E0(void* object, float value);

/**
 * @brief Append an object to the ring buffer at offset 0x20 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append, or null.
 * @return 1 when the object was appended or is null, 0 when the buffer is full.
 */
s32 func_0024CE80(void* queue, void* object);

/**
 * @brief Mark every listed object whose key matches.
 * @param object Object table.
 * @param key Key to match.
 */
void func_0027B640(ResidentContextObject58* object, s32 key);
#ifdef __cplusplus
}
#endif

extern FieldClass150F90* D_001B6434;

extern "C" void func_472720(LibEntryManager* manager, s32 enable);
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
#endif

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

#endif
