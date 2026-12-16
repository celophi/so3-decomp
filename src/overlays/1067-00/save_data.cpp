#include "include_asm.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"

extern "C" {

extern const char D_30ED00[];
extern u8 D_30ED80[];
extern const char D_31B118[];
extern char D_30ED40[];
extern const char D_31B588[];
extern const char D_30EDC0[];
extern const char D_31B590[];
extern const char D_31B598[];
extern const char D_30EF70[][36];
extern const s32 D_30EEC0[4][4];
extern const float D_30EF00[3][4];
extern const float D_30EF30[3][4];
extern const float D_30EF60[4];
extern const char D_30EE40[];

s32 func_004339F0();

/**
 * @brief Record a slot's result and pick the slot to use next.
 * @param object Card access object.
 * @param index Slot that reported.
 * @param value Slot result.
 */
void func_002ED8D0(FieldObject15B9A0* object, s32 index, s16 value);

/**
 * @brief Get an entry of the object's pointer list.
 * @param object List owner.
 * @param index Zero-based entry index.
 * @return The entry, or null when the index is negative or past the count.
 */
void* func_002EEDA0(FieldClass15B9C0* object, s16 index);

/**
 * @brief Set up a one-file request that reads a listed save's 0x80-byte header.
 * @param object Field object.
 * @param index Index of the save in the directory list at unkF7C.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 func_002EEE90(FieldClass15B9C0* object, s16 index);

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool func_002F0D90(FieldClass15B9C0* object, FieldClass15B9C0Record* record);

/**
 * @brief Validate the loaded header and its data's CRC, then decode the data.
 * @param object Save state.
 * @return Whether the decoder consumed the whole buffer.
 */
u8 func_002EF070(FieldClass15B9C0* object);

/**
 * @brief Append a value to the object's pointer list at 0x104C.
 * @param object List owner.
 * @param value Value to append.
 */
void func_002EEE00(FieldClass15B9C0* object, void* value);

extern u8 func_002F2470(FieldClass15B9C0* object, u8 mode);

/** Partial attached state with two status words. */
typedef struct FieldAttached148
{
    u8 pad[0x48];
    u32 value48;
    u8 pad4C[0xFC];
    u32 value148;
} FieldAttached148;

/** Partial active holder of the attached state. */
typedef struct FieldInner20
{
    u8 pad[0x14];
    FieldAttached148* attached;
    u8 pad18[8];
    u8 active20;
} FieldInner20;

struct FieldOuter14
{
    u8 pad[0x14];
    FieldInner20* inner;
};

// Large dispatcher; needs callback and runtime-record interfaces.
/**
 * @brief Decode a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldObject15B9A0::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Read the receiver's state byte.
 * @param object Receiver containing the state.
 * @return Value stored in unk68.
 */
u8 func_002ECF80(FieldObject15B9A0* object)
{
    return object->unk68;
}

/**
 * @brief Read one of the receiver's two signed halfword values.
 * @param object Receiver containing the values.
 * @param index Element index; no bounds check is performed.
 * @return Selected signed halfword.
 */
s32 func_002ECF90(FieldObject15B9A0* object, s32 index)
{
    return object->unk5E[index];
}

/**
 * @brief Select a halfword slot and clear the receiver's related state.
 * @param object Receiver containing the indexed state.
 * @param index Slot to select.
 */
void func_002ECFA0(FieldObject15B9A0* object, s16 index)
{
    object->unk64 = index;
    object->unk5E[object->unk64] = -1;
    object->unk5C[object->unk64] = 0;
    object->unk80 = 0;
    object->unk84 = 0;
    object->unk68 = 0;
}

/**
 * @brief Report which of two attached status words equal two.
 * @param object Receiver with the nested status object.
 * @return Bit 0 for the first word and bit 1 for the second, or zero when inactive.
 */
u16 func_002ECFE0(const FieldOuter14* object)
{
    FieldAttached148* attached;
    u16 flags;

    if (!object->inner->active20)
    {
        return 0;
    }

    attached = object->inner->attached;
    flags = 0;

    if (attached->value48 == 2)
    {
        flags |= 1;
    }

    if (attached->value148 == 2)
    {
        flags |= 2;
    }

    return flags;
}

/**
 * @brief Advance the load: run the load step, start the card transfer, then wait for its result.
 * @param object Load object.
 * @return -1 when the load step fails, 1 once the result arrived, otherwise 0 or the transfer's start result.
 */
s32 func_002ED040(FieldObject15B9A0* object)
{
    s32 result = 0;

    switch (object->unk70)
    {
    case 0:
        if (!object->unk88->unk1009)
        {
            result = func_002EFFF0(object->unk88);
        }

        if (!result)
        {
            return -1;
        }

        result = object->unk14->start_transfer(object->unk64, func_002EF000(object->unk88));

        if (result == 0)
        {
            object->unk70++;
        }

        break;
    case 1:
        if (object->unk14->get_result(object->unk64, &object->unk98))
        {
            object->unk70++;
            result = 1;
        }

        break;
    case 2:
        break;
    }

    return result;
}

/**
 * @brief Advance the save: pack the data, start the card write, then wait for its result.
 * @param object Save object.
 * @return -1 when packing fails, otherwise the write's start or result code.
 */
s32 func_002ED130(FieldObject15B9A0* object)
{
    s32 result = 0;

    switch (object->unk70)
    {
    case 0:
        if (!object->unk88->unk1008)
        {
            object->unk14->func_00432710(2);
            object->unk88->unk1244 = 0;
            result = func_002F1B60(object->unk88);
        }

        if (!result)
        {
            return -1;
        }

        result = object->unk14->func_004324D0(object->unk64, func_002EF000(object->unk88));

        if (result == 0)
        {
            object->unk70++;
        }

        break;
    case 1:
        result = object->unk14->get_result(object->unk64, &object->unk98);

        if (result && result == 1)
        {
            object->unk70++;
            object->unk14->func_00432710(0x202);
        }

        break;
    }

    return result;
}

/** @brief Run the card load state machine: probe the card, read every save header, then load the chosen save. */
void FieldObject15B9A0::update()
{
    if (unk14 && unk14->ready && unk64 != -1)
    {
        s32 card_state = unk1a;

        if (unk68 != 1)
        {
            s32 previous = card_state;
            card_state = unk14->slots[unk64].card_state;

            if (card_state != (s16)previous)
            {
                unk1a = card_state;
                unk18 = 1;
            }
        }

        s32 result = 0;

        switch ((u16)unk18)
        {
        case 0:
            break;

        case 1:
            if (card_state != 2)
            {
                func_002ED8D0(this, unk64, -10);
                break;
            }

            if (!unk14->slots[unk64].formatted)
            {
                func_002ED8D0(this, unk64, -2);
                break;
            }

            if (unk14->probe_file(unk64, unk1c, 0, 50, unk88->unkF7C) != -1)
            {
                unk18 = 2;
            }

            break;

        case 2:
        {
            s32 status = unk14->get_result(unk64, &result);

            if (status == 0 || status != 1)
            {
                break;
            }

            if (result == 0)
            {
                func_002ED8D0(this, unk64, -12);
                break;
            }

            if (result > 0)
            {
                if (!unk62)
                {
                    func_002ED8D0(this, unk64, 1);
                    break;
                }

                unk84 = result;
                unk80 = 0;
                unk8c = 0;
                func_002EF010(unk88, unk84);
                func_002F2890(unk88);

                if (func_002EEE90(unk88, unk80) == 0)
                {
                    func_002ED8D0(this, unk64, -1);
                    break;
                }

                if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                {
                    unk18 = 3;
                    break;
                }

                func_002ED8D0(this, unk64, -1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            break;
        }

        case 3:
            if (unk14->get_result(unk64, &result) == 0)
            {
                return;
            }

            if (result == 0)
            {
                FieldClass15B9C0Record* header = new (0) FieldClass15B9C0Record;
                memset_guess(header, 0, sizeof(*header));
                memcpy_guess(header, unk88->unkF88[0].data, sizeof(*header));
                func_002EEE00(unk88, header);

                if (unk7c == header->unk58)
                {
                    unk8c = 1;
                    unk90 = header->unk34;
                    unk94 = unk80;
                }

                unk80++;

                if (unk80 < unk84)
                {
                    if (func_002EEE90(unk88, unk80) == 0)
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                    {
                        unk18 = 3;
                    }
                    else
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    return;
                }

                if (unk80 == unk84)
                {
                    if (unk8c)
                    {
                        if (func_002F0D90(unk88, (FieldClass15B9C0Record*)func_002EEDA0(unk88, unk94)) != 0)
                        {
                            func_002EF030(unk88, unk94);
                            unk88->unk1009 = 0;
                            unk70 = 0;
                            unk18 = 5;
                            return;
                        }

                        func_002ED8D0(this, unk64, -8);
                        return;
                    }

                    func_002ED8D0(this, unk64, -7);
                    return;
                }

                break;
            }

            if (result == -4)
            {
                FieldClass15B9C0Record* header = new (0) FieldClass15B9C0Record;
                memset_guess(header, 0, sizeof(*header));
                func_002EEE00(unk88, header);
                unk80++;

                if (unk80 < unk84)
                {
                    if (func_002EEE90(unk88, unk80) == 0)
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                    {
                        unk18 = 3;
                    }
                    else
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    return;
                }

                if (unk80 == unk84)
                {
                    if (unk8c)
                    {
                        if (func_002F0D90(unk88, (FieldClass15B9C0Record*)func_002EEDA0(unk88, unk94)) != 0)
                        {
                            func_002EF030(unk88, unk94);
                            unk88->unk1009 = 0;
                            unk70 = 0;
                            unk18 = 5;
                            return;
                        }

                        func_002ED8D0(this, unk64, -8);
                        return;
                    }

                    func_002ED8D0(this, unk64, -7);
                    return;
                }

                func_002ED8D0(this, unk64, -1);
                return;
            }

            func_002ED8D0(this, unk64, -1);
            return;

        case 4:
            if (!func_002ED130(this))
            {
                break;
            }

            if (unk98 >= 0)
            {
                func_002ED8D0(this, unk64, 1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            break;

        case 5:
            if (!func_002ED040(this))
            {
                break;
            }

            if (unk98 >= 0)
            {
                if (func_002EF070(unk88) != 0)
                {
                    unk88->unk1008 = 0;
                    unk88->unk124c = 1;
                    func_002EEE20(unk88, unk90, 0);
                    unk70 = 0;
                    unk18 = 4;
                    unk66 = unk64;
                    break;
                }

                func_002ED8D0(this, unk64, -1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            return;
        }
    }
}

/**
 * @brief Pick the slot to use after a slot reported its result, or start another round of checks.
 * @param object Card access object.
 * @param index Slot that reported.
 */
static inline void check_slot_results(FieldObject15B9A0* object, s32 index)
{
    if (index == 1)
    {
        if (object->unk5E[1] < 0)
        {
            object->unk64 = 0;
            object->unk1a = -1;
        }
        else
        {
            object->unk68 = 1;
            object->unk18 = 0;
            return;
        }
    }

    if (index == 0)
    {
        if (object->unk5E[0] < 0)
        {
            object->unk64 = 1;
            object->unk1a = -1;
        }
        else
        {
            object->unk68 = 1;
            object->unk18 = 0;
            return;
        }
    }

    if (object->unk6c < 2)
    {
        if (object->unk5E[0] < 0 && object->unk5E[1] < 0 && object->unk5C[0] == 1 && object->unk5C[1] == 1)
        {
            object->unk5E[0] = -1;
            object->unk5C[0] = 0;
            object->unk5E[1] = -1;
            object->unk5C[1] = 0;
            object->unk64 = 0;
            object->unk1a = -1;
            object->unk6c++;
        }
    }
    else if (object->unk5C[0] && object->unk5C[1])
    {
        object->unk68 = 1;
        object->unk18 = 0;
    }
}

/**
 * @brief Record a slot's result and pick the slot to use next.
 * @param object Card access object.
 * @param index Slot that reported.
 * @param value Slot result.
 */
void func_002ED8D0(FieldObject15B9A0* object, s32 index, s16 value)
{
    object->unk5E[index] = value;
    object->unk5C[index] = 1;

    if (!object->unk62)
    {
        check_slot_results(object, index);
    }
    else if (!object->unk74)
    {
        check_slot_results(object, index);
    }
    else
    {
        object->unk18 = 0;
        object->unk68 = 1;
    }
}

/**
 * @brief Create the memory card object and the save data object, and set the directory name.
 * @param object Card access object.
 * @param mode 1 to also allocate the second data buffer.
 * @return 1 once set up, 0 when an allocation failed.
 */
u8 func_002EDB20(FieldObject15B9A0* object, u8 mode)
{
    object->unk14 = new (0) LibMemoryCard;

    if (!object->unk14)
    {
        return 0;
    }

    object->unk14->init(g_update_list);
    object->unk14->open_slot(0, 0, 0);
    object->unk14->open_slot(1, 1, 0);
    object->unk88 = new (0) FieldClass15B9C0;

    if (!object->unk88)
    {
        return 0;
    }

    u8 second = 0;

    if (mode == 1)
    {
        second = 1;
    }

    s32 ok = func_002F2470(object->unk88, second);

    if (!ok)
    {
        return 0;
    }

    object->unk18 = 0;
    object->unk62 = mode;

    for (s32 i = 0; i < 0x40; i++)
    {
        object->unk1c[i] = 0;
    }

    strcpy_guess(object->unk1c, D_30ED00);
    strcat(object->unk1c, D_31B118);
    object->unk64 = 0;
    return 1;
}

/** @brief Delete the owned object, destroy the child object and queue this object for release. */
void FieldObject15B9A0::func_001DD7B0()
{
    if (unk88)
    {
        if (unk88)
        {
            delete unk88;
            unk88 = 0;
        }
    }

    if (unk14)
    {
        lib_object_detach_owner(unk14);
        unk14->destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldObject15B9A0::~FieldObject15B9A0()
{
}

/** @brief Reset the slots and state, and read the system settings entry. */
FieldObject15B9A0::FieldObject15B9A0()
{
    unk14 = 0;
    unk18 = 0;
    unk64 = 0;
    unk1a = -1;
    memset_guess(unk1c, 0, sizeof(unk1c));
    unk62 = 0;
    unk64 = -1;
    unk5E[0] = -1;
    unk5C[0] = 0;
    unk5E[1] = -1;
    unk5C[1] = 0;
    unk68 = 0;
    unk6c = 0;
    unk80 = 0;
    unk84 = 0;
    unk70 = -1;
    unk74 = 0;
    unk78 = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);
    unk7c = unk78->unk188;
    unk80 = 0;
    unk8c = 0;
    unk98 = -1;
    unk90 = -1;
    unk94 = -1;
    unk66 = -1;
}

/**
 * @brief Add an entry to the object's list, replacing the last entry with the same key at 0x34.
 * @param object List owner.
 * @param entry Entry to add.
 */
void func_002EDEC0(FieldClass15B9C0* object, FieldClass15B9C0Entry* entry)
{
    s32 found = -1;
    u16 count = object->unk104c.count;

    for (s32 i = 0; i < count; i++)
    {
        FieldClass15B9C0Entry* other = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, i);

        if (other && other->unk34 == entry->unk34)
        {
            found = i;
        }
    }

    if (found != -1)
    {
        FieldClass15B9C0Entry* replaced = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, found);

        if (replaced)
        {
            delete replaced;
        }

        func_002F3130(&object->unk104c, found);
    }

    func_002F30A0(&object->unk104c, entry);
}

/** Partial owner of a 128-byte work buffer. */
struct FieldBufferOwner180
{
    u8 unk00[0x180];
    u8* buffer;
};

/**
 * @brief Clear the owner's 128-byte work buffer.
 * @param object Buffer owner.
 */
extern "C" void func_002EDFA0(FieldBufferOwner180* object)
{
    memset_guess(object->buffer, 0, 0x80);
}

extern const char D_31B120[];
extern const char D_31B128[];
extern const char D_31B130[];
extern const char D_31B138[];
extern const char D_31B140[];
extern const char D_31B148[];
extern const char D_31B150[];
extern const char D_31B158[];
extern const char D_31B160[];
extern const char D_31B168[];
extern const char D_31B170[];
extern const char D_31B178[];
extern const char D_31B180[];
extern const char D_31B188[];
extern const char D_31B190[];
extern const char D_31B198[];
extern const char D_31B1A0[];
extern const char D_31B1A8[];
extern const char D_31B1B0[];
extern const char D_31B1B8[];
extern const char D_31B1C0[];
extern const char D_31B1C8[];
extern const char D_31B1D0[];
extern const char D_31B1D8[];
extern const char D_31B1E0[];
extern const char D_31B1E8[];
extern const char D_31B1F0[];
extern const char D_31B1F8[];
extern const char D_31B200[];
extern const char D_31B208[];
extern const char D_31B210[];
extern const char D_31B218[];
extern const char D_31B220[];
extern const char D_31B228[];
extern const char D_31B230[];
extern const char D_31B238[];
extern const char D_31B240[];
extern const char D_31B248[];
extern const char D_31B250[];
extern const char D_31B258[];
extern const char D_31B260[];
extern const char D_31B268[];
extern const char D_31B270[];
extern const char D_31B278[];
extern const char D_31B280[];
extern const char D_31B288[];
extern const char D_31B290[];
extern const char D_31B298[];
extern const char D_31B2A0[];
extern const char D_31B2A8[];
extern const char D_31B2B0[];
extern const char D_31B2B8[];
extern const char D_31B2C0[];
extern const char D_31B2C8[];
extern const char D_31B2D0[];
extern const char D_31B2D8[];
extern const char D_31B2E0[];
extern const char D_31B2E8[];
extern const char D_31B2F0[];
extern const char D_31B2F8[];
extern const char D_31B300[];
extern const char D_31B308[];
extern const char D_31B310[];
extern const char D_31B318[];
extern const char D_31B320[];
extern const char D_31B328[];
extern const char D_31B330[];
extern const char D_31B338[];
extern const char D_31B340[];
extern const char D_31B348[];
extern const char D_31B350[];
extern const char D_31B358[];
extern const char D_31B360[];
extern const char D_31B368[];
extern const char D_31B370[];
extern const char D_31B378[];
extern const char D_31B380[];
extern const char D_31B388[];
extern const char D_31B390[];
extern const char D_31B398[];
extern const char D_31B3A0[];
extern const char D_31B3A8[];
extern const char D_31B3B0[];
extern const char D_31B3B8[];
extern const char D_31B3C0[];
extern const char D_31B3C8[];
extern const char D_31B3D0[];
extern const char D_31B3D8[];
extern const char D_31B3E0[];
extern const char D_31B3E8[];
extern const char D_31B3F0[];
extern const char D_31B3F8[];
extern const char D_31B400[];
extern const char D_31B408[];

/**
 * @brief Convert ASCII text in place to full-width Shift-JIS.
 * @param object Unused receiver.
 * @param text Text to convert.
 * @return Zero when the work buffer cannot be allocated.
 */
s32 func_002EDFD0(FieldClass15B9C0* object, char* text)
{
    char* write;
    char* read;
    char* converted = new (0) char[strlen(text) * 2 + 1];

    if (!converted)
    {
        return 0;
    }

    memset_guess(converted, 0, strlen(text) * 2 + 1);
    read = text;
    write = converted;

    while (*read)
    {
        switch (*read)
        {
        case ' ':
            strcpy_guess(write, D_31B120);
            write += 2;
            break;
        case '!':
            strcpy_guess(write, D_31B128);
            write += 2;
            break;
        case '"':
            strcpy_guess(write, D_31B130);
            write += 2;
            break;
        case '#':
            strcpy_guess(write, D_31B138);
            write += 2;
            break;
        case '$':
            strcpy_guess(write, D_31B140);
            write += 2;
            break;
        case '%':
            strcpy_guess(write, D_31B148);
            write += 2;
            break;
        case '&':
            strcpy_guess(write, D_31B150);
            write += 2;
            break;
        case '\'':
            strcpy_guess(write, D_31B158);
            write += 2;
            break;
        case '(':
            strcpy_guess(write, D_31B160);
            write += 2;
            break;
        case ')':
            strcpy_guess(write, D_31B168);
            write += 2;
            break;
        case '*':
            strcpy_guess(write, D_31B170);
            write += 2;
            break;
        case '+':
            strcpy_guess(write, D_31B178);
            write += 2;
            break;
        case ',':
            strcpy_guess(write, D_31B180);
            write += 2;
            break;
        case '-':
            strcpy_guess(write, D_31B188);
            write += 2;
            break;
        case '.':
            strcpy_guess(write, D_31B190);
            write += 2;
            break;
        case '/':
            strcpy_guess(write, D_31B198);
            write += 2;
            break;
        case '0':
            strcpy_guess(write, D_31B1A0);
            write += 2;
            break;
        case '1':
            strcpy_guess(write, D_31B1A8);
            write += 2;
            break;
        case '2':
            strcpy_guess(write, D_31B1B0);
            write += 2;
            break;
        case '3':
            strcpy_guess(write, D_31B1B8);
            write += 2;
            break;
        case '4':
            strcpy_guess(write, D_31B1C0);
            write += 2;
            break;
        case '5':
            strcpy_guess(write, D_31B1C8);
            write += 2;
            break;
        case '6':
            strcpy_guess(write, D_31B1D0);
            write += 2;
            break;
        case '7':
            strcpy_guess(write, D_31B1D8);
            write += 2;
            break;
        case '8':
            strcpy_guess(write, D_31B1E0);
            write += 2;
            break;
        case '9':
            strcpy_guess(write, D_31B1E8);
            write += 2;
            break;
        case ':':
            strcpy_guess(write, D_31B1F0);
            write += 2;
            break;
        case ';':
            strcpy_guess(write, D_31B1F8);
            write += 2;
            break;
        case '<':
            strcpy_guess(write, D_31B200);
            write += 2;
            break;
        case '=':
            strcpy_guess(write, D_31B208);
            write += 2;
            break;
        case '>':
            strcpy_guess(write, D_31B210);
            write += 2;
            break;
        case '?':
            strcpy_guess(write, D_31B218);
            write += 2;
            break;
        case '@':
            strcpy_guess(write, D_31B220);
            write += 2;
            break;
        case 'A':
            strcpy_guess(write, D_31B228);
            write += 2;
            break;
        case 'B':
            strcpy_guess(write, D_31B230);
            write += 2;
            break;
        case 'C':
            strcpy_guess(write, D_31B238);
            write += 2;
            break;
        case 'D':
            strcpy_guess(write, D_31B240);
            write += 2;
            break;
        case 'E':
            strcpy_guess(write, D_31B248);
            write += 2;
            break;
        case 'F':
            strcpy_guess(write, D_31B250);
            write += 2;
            break;
        case 'G':
            strcpy_guess(write, D_31B258);
            write += 2;
            break;
        case 'H':
            strcpy_guess(write, D_31B260);
            write += 2;
            break;
        case 'I':
            strcpy_guess(write, D_31B268);
            write += 2;
            break;
        case 'J':
            strcpy_guess(write, D_31B270);
            write += 2;
            break;
        case 'K':
            strcpy_guess(write, D_31B278);
            write += 2;
            break;
        case 'L':
            strcpy_guess(write, D_31B280);
            write += 2;
            break;
        case 'M':
            strcpy_guess(write, D_31B288);
            write += 2;
            break;
        case 'N':
            strcpy_guess(write, D_31B290);
            write += 2;
            break;
        case 'O':
            strcpy_guess(write, D_31B298);
            write += 2;
            break;
        case 'P':
            strcpy_guess(write, D_31B2A0);
            write += 2;
            break;
        case 'Q':
            strcpy_guess(write, D_31B2A8);
            write += 2;
            break;
        case 'R':
            strcpy_guess(write, D_31B2B0);
            write += 2;
            break;
        case 'S':
            strcpy_guess(write, D_31B2B8);
            write += 2;
            break;
        case 'T':
            strcpy_guess(write, D_31B2C0);
            write += 2;
            break;
        case 'U':
            strcpy_guess(write, D_31B2C8);
            write += 2;
            break;
        case 'V':
            strcpy_guess(write, D_31B2D0);
            write += 2;
            break;
        case 'W':
            strcpy_guess(write, D_31B2D8);
            write += 2;
            break;
        case 'X':
            strcpy_guess(write, D_31B2E0);
            write += 2;
            break;
        case 'Y':
            strcpy_guess(write, D_31B2E8);
            write += 2;
            break;
        case 'Z':
            strcpy_guess(write, D_31B2F0);
            write += 2;
            break;
        case '[':
            strcpy_guess(write, D_31B2F8);
            write += 2;
            break;
        case '\\':
            strcpy_guess(write, D_31B300);
            write += 2;
            break;
        case ']':
            strcpy_guess(write, D_31B308);
            write += 2;
            break;
        case '^':
            strcpy_guess(write, D_31B310);
            write += 2;
            break;
        case '_':
            strcpy_guess(write, D_31B318);
            write += 2;
            break;
        case '`':
            strcpy_guess(write, D_31B320);
            write += 2;
            break;
        case 'a':
            strcpy_guess(write, D_31B328);
            write += 2;
            break;
        case 'b':
            strcpy_guess(write, D_31B330);
            write += 2;
            break;
        case 'c':
            strcpy_guess(write, D_31B338);
            write += 2;
            break;
        case 'd':
            strcpy_guess(write, D_31B340);
            write += 2;
            break;
        case 'e':
            strcpy_guess(write, D_31B348);
            write += 2;
            break;
        case 'f':
            strcpy_guess(write, D_31B350);
            write += 2;
            break;
        case 'g':
            strcpy_guess(write, D_31B358);
            write += 2;
            break;
        case 'h':
            strcpy_guess(write, D_31B360);
            write += 2;
            break;
        case 'i':
            strcpy_guess(write, D_31B368);
            write += 2;
            break;
        case 'j':
            strcpy_guess(write, D_31B370);
            write += 2;
            break;
        case 'k':
            strcpy_guess(write, D_31B378);
            write += 2;
            break;
        case 'l':
            strcpy_guess(write, D_31B380);
            write += 2;
            break;
        case 'm':
            strcpy_guess(write, D_31B388);
            write += 2;
            break;
        case 'n':
            strcpy_guess(write, D_31B390);
            write += 2;
            break;
        case 'o':
            strcpy_guess(write, D_31B398);
            write += 2;
            break;
        case 'p':
            strcpy_guess(write, D_31B3A0);
            write += 2;
            break;
        case 'q':
            strcpy_guess(write, D_31B3A8);
            write += 2;
            break;
        case 'r':
            strcpy_guess(write, D_31B3B0);
            write += 2;
            break;
        case 's':
            strcpy_guess(write, D_31B3B8);
            write += 2;
            break;
        case 't':
            strcpy_guess(write, D_31B3C0);
            write += 2;
            break;
        case 'u':
            strcpy_guess(write, D_31B3C8);
            write += 2;
            break;
        case 'v':
            strcpy_guess(write, D_31B3D0);
            write += 2;
            break;
        case 'w':
            strcpy_guess(write, D_31B3D8);
            write += 2;
            break;
        case 'x':
            strcpy_guess(write, D_31B3E0);
            write += 2;
            break;
        case 'y':
            strcpy_guess(write, D_31B3E8);
            write += 2;
            break;
        case 'z':
            strcpy_guess(write, D_31B3F0);
            write += 2;
            break;
        case '{':
            strcpy_guess(write, D_31B3F8);
            write += 2;
            break;
        case '|':
            strcpy_guess(write, D_31B400);
            write += 2;
            break;
        case '}':
            strcpy_guess(write, D_31B408);
            write += 2;
            break;
        default:
            *write++ = *read;
            *write = 0;
            break;
        }

        read++;
    }

    strcpy_guess(text, converted);

    if (converted)
    {
        delete[] converted;
    }

    return 1;
}

/**
 * @brief Return the receiver's unsigned halfword at offset 0x1050.
 * @param object Receiver containing the halfword.
 * @return Stored halfword.
 */
u16 func_002EE9B0(const FieldClass15B9C0* object)
{
    return object->unk104c.count;
}

/**
 * @brief Store a nonnull pointer in the receiver.
 * @param object Receiver containing the pointer field at offset 0x1254.
 * @param value Pointer to store.
 * @return One if stored, or zero when value is null.
 */
s32 func_002EE9C0(FieldClass15B9C0* object, void* value)
{
    if (value == 0)
    {
        return 0;
    }

    object->unk1254 = value;
    return 1;
}

/**
 * @brief Set or clear one trophy flag.
 * @param flags Trophy flags.
 * @param index Flag index.
 * @param enabled Nonzero to set the flag, zero to clear it.
 */
static inline void set_trophy_flag(LibTrophyFlags* flags, u32 index, s32 enabled)
{
    u32 byte_index = index / 8;
    u32 bit_index = index % 8;
    u8 mask;

    if (enabled)
    {
        mask = 1ULL << bit_index;
        flags->flags.bytes[byte_index] |= mask;
    }
    else
    {
        mask = ~(1ULL << bit_index);
        flags->flags.bytes[byte_index] &= mask;
    }
}

/**
 * @brief Copy the trophy flags read from the card into the system settings.
 * @param object Field object holding the loaded trophy data at unk1220.
 */
void func_002EE9E0(FieldClass15B9C0* object)
{
    if (object->unk1220)
    {
        u8* source = object->unk1220 + 0x4B4;
        LibTrophyFlags* flags = &object->unk280->trophy_flags;
        u8 bits[0x26];

        memset_guess(bits, 0, sizeof(bits));
        memcpy_guess(bits, source, sizeof(bits));

        for (s32 i = 0; i < 300; i++)
        {
            set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
        }

        flags->trophy_key = *(s32*)object->unk1220;
        memcpy_guess(&flags->checksum_seed, source + sizeof(bits), 8);
        object->unk280->unk25_bit6 = 1;
        object->unk280->unk18D = 1;
    }
}

// TODO: with conditional rebuilding on, the checksum test folds to xor/sltiu; the game branches to both returns.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Check whether the trophy data read from the card holds a valid trophy checksum.
 * @param object Field object holding the loaded trophy data at unk1220.
 * @return One when the loaded flags pass their checksum, otherwise zero.
 */
s32 func_002EEB30(FieldClass15B9C0* object)
{
    if (*(s32*)object->unk1220 == 0)
    {
        return 0;
    }

    u8* source = object->unk1220 + 0x4B4;
    u8 bits[0x26];

    memset_guess(bits, 0, sizeof(bits));
    memcpy_guess(bits, source, sizeof(bits));

    LibTrophyFlags* flags = &object->unk1224;

    for (s32 i = 0; i < 300; i++)
    {
        set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
    }

    object->unk1224.trophy_key = *(s32*)object->unk1220;
    memcpy_guess(&object->unk1224.checksum_seed, source + sizeof(bits), 8);

    u32 seed = object->unk1224.checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(&object->unk1224, &seed, &checksum);

    if (object->unk1224.checksum == checksum)
    {
        return 1;
    }

    return 0;
}
#pragma pop

/**
 * @brief Set the trophy file name and set up a one-file request for the 0x4E2-byte trophy buffer.
 * @param object Field object.
 * @return 1 once set up, 0 when the buffer can't be allocated.
 */
u8 func_002EEC90(FieldClass15B9C0* object)
{
    field_save_set_name(object, D_30ED40, D_31B588);

    if (object->unk1220 == 0)
    {
        object->unk1220 = new (0) u8[0x4E2];

        if (object->unk1220 == 0)
        {
            return 0;
        }
    }

    memset_guess(object->unk1220, 0, 0x4E2);
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = object->unk1220;
    object->unkF88[0].size = 0x4E2;
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk121e = 1;
    return 1;
}

/**
 * @brief Read the receiver's byte at offset 0x121E.
 * @param object Receiver containing the byte.
 * @return Stored byte.
 */
u8 func_002EED90(const FieldClass15B9C0* object)
{
    return object->unk121e;
}

/**
 * @brief Get an entry of the object's pointer list.
 * @param object List owner.
 * @param index Zero-based entry index.
 * @return The entry, or null when the index is negative or past the count.
 */
void* func_002EEDA0(FieldClass15B9C0* object, s16 index)
{
    s32 count = object->unk104c.count;

    if (index < 0 || index > count)
    {
        return 0;
    }

    return *(void**)func_002F3250(&object->unk104c, index);
}

/**
 * @brief Append a value to the object's pointer list at 0x104C.
 * @param object List owner.
 * @param value Value to append.
 */
void func_002EEE00(FieldClass15B9C0* object, void* value)
{
    func_002F30A0(&object->unk104c, value);
}

/**
 * @brief Store the halfword and byte state values.
 * @param object State receiver.
 * @param value Value to store in unk105e.
 * @param flag Value to store in unk1060.
 */
void func_002EEE20(FieldClass15B9C0* object, s16 value, u8 flag)
{
    object->unk105e = value;
    object->unk1060 = flag;
}

/**
 * @brief Get a character's name from the field runtime's name table.
 * @param index One-based character slot.
 * @return Stored name, one 24-byte record in resource section four.
 */
char* FieldClass15B9C0::get_character_name(s32 index)
{
    ResidentSystem* system;
    FieldRuntimeSections* sections;
    u8* base;
    system = resident_get_system();
    sections = (FieldRuntimeSections*)resident_get_entry_table(system);
    base = (u8*)resident_find_entry(sections, 4);
    return (char*)(base + 0xC6B0 + (index - 1) * 24);
}

/**
 * @brief Set up a one-file request that reads a listed save's 0x80-byte header.
 * @param object Field object.
 * @param index Index of the save in the directory list at unkF7C.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 func_002EEE90(FieldClass15B9C0* object, s16 index)
{
    if (index < 0 || index > object->unk105a)
    {
        return 0;
    }

    memset_guess(object->unk100b, 0, sizeof(object->unk100b));
    field_save_set_name(object, (const char*)(object->unkF7C + index * 0x40 + 0x20), 0);
    field_save_clear_files(object);
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = object->unk180;
    object->unkF88[0].size = sizeof(FieldClass15B9C0Record);
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk1210 = 1;
    return 1;
}

/**
 * @brief Get the object's memory card request.
 * @param object Field object.
 * @return Address of the request.
 */
LibCardFileRequest* func_002EF000(FieldClass15B9C0* object)
{
    return &object->unkFF8;
}

/**
 * @brief Store the selection limit without clamping it.
 * @param object State receiver.
 * @param value New selection limit.
 */
void func_002EF010(FieldClass15B9C0* object, s16 value)
{
    if (value > 50)
    {
        object->unk105a = 50;
    }

    object->unk105a = value;
}

/**
 * @brief Select an index within the stored inclusive limit.
 * @param object State receiver.
 * @param index Requested index.
 * @return One if selected, or zero if outside the range.
 */
s32 func_002EF030(FieldClass15B9C0* object, s16 index)
{
    if (index < 0 || index > object->unk105a)
    {
        return 0;
    }

    object->unk1058 = index;
    return 1;
}

/**
 * @brief Compare the first bytes of two strings.
 * @param a First string, or null.
 * @param b Second string, or null.
 * @param size Byte count.
 * @return Zero when the bytes match; size when either string is null, size + 1 on a mismatch.
 */
static inline s32 header_compare(const char* a, const char* b, s32 size)
{
    if (a == 0 || b == 0)
    {
        return size;
    }

    for (s32 i = 0; i < size; i++)
    {
        if (a[i] != b[i])
        {
            return size + 1;
        }
    }

    return 0;
}

/**
 * @brief Check a header's signature and CRC; the CRC is cleared while it is computed and stays cleared when it fails.
 * @param header Save header.
 * @return Whether both hold.
 */
static inline bool header_valid(FieldClass15B9C0Record* header)
{
    bool ok = false;

    if (header_compare((const char*)D_30ED80, (const char*)header, strlen((const char*)D_30ED80)) == 0)
    {
        u32 crc = header->header_crc;

        if (header->unk4c == 0x65)
        {
            header->unk4c = 0;
        }

        header->header_crc = 0;

        if (crc == save_crc32((u8*)header, sizeof(*header)))
        {
            header->header_crc = crc;
            ok = true;
            header->unk4c = 0x65;
        }
        else
        {
            header->header_crc = 0;
        }
    }

    return ok;
}

/**
 * @brief Validate the loaded header and its data's CRC, then decode the data.
 * @param object Save state.
 * @return Whether the decoder consumed the whole buffer.
 */
u8 func_002EF070(FieldClass15B9C0* object)
{
    if (header_valid(&object->unk100) == 0)
    {
        return 0;
    }

    u32 crc = object->unk100.data_crc;
    u32 actual = save_crc32(object->unk2b8, object->unk100.data_size);

    if (actual != crc)
    {
        return 0;
    }

    object->unk120c = object->unk100.unk50;
    s32 size = func_002F0750(object, object->unk2b8, object->unk2a4, 0);
    return size == object->unk2a4;
}

/**
 * @brief Validate the loaded header and the second buffer's CRC, then decode it; the buffer is freed on failure.
 * @param object Save state.
 * @param mode Unused.
 * @return One when the data decoded completely, zero otherwise.
 */
u8 func_002EF2B0(FieldClass15B9C0* object, s32 mode)
{
    if (header_valid(&object->unk100) == 0)
    {
        return 0;
    }

    u32 crc = object->unk100.data_crc;
    u32 actual = save_crc32(object->unk2b0, object->unk100.data_size);

    if (actual != crc)
    {
        if (object->unk2b0)
        {
            delete[] object->unk2b0;
            object->unk2b0 = 0;
        }

        return 0;
    }

    object->unk120c = object->unk100.unk50;

    s32 size = func_002F0750(object, object->unk2b0, object->unk2a4, 0);

    if (size != object->unk2a4)
    {
        if (object->unk2b0)
        {
            delete[] object->unk2b0;
            object->unk2b0 = 0;
        }

        return 0;
    }

    return 1;
}

/**
 * @brief Validate the kept header copy and mark it valid (0x65 at 0x4C) when it passes.
 * @param object Save state.
 * @return One when the header is valid, zero otherwise.
 */
u8 func_002EF520(FieldClass15B9C0* object)
{
    if (header_valid(object->unk180) == 0)
    {
        return 0;
    }

    object->unk180->unk4c = 0x65;
    return 1;
}

/** Resident entry 6 as the save code sees it: the loader buffer, its commands and the saved positions. */
struct FieldSaveEntry6
{
    /** @brief Clear the commands and positions, and reset the loader buffer. */
    void reset()
    {
        memset_guess(commands, 0, sizeof(commands));
        memset_guess(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        unk17e4 = 0;
        buffer.func_003F5AC0();
    }

    /**
     * @brief Append a position while there is room.
     * @param position Position to append.
     */
    void add_position(const FieldVec4A& position)
    {
        if (position_count < 0x100)
        {
            positions[position_count] = position;
            position_count++;
        }
    }

    u32 unk00;
    LibClass3F5B80 buffer;
    u32 unk798;
    u8 commands[0x40];
    u8 unk7dc[4];
    FieldVec4A positions[0x100];
    s16 position_count;
    u8 command_count;
    u8 state;
    u8 unk17e4;
    u8 unk17e5[0xB];
};

/** The saved field block as the loader reads it back: where the player stood. */
struct FieldSaveWorld
{
    u8 unk0000[0xC7A4];
    s32 unkC7A4;
    float unkC7A8;
    u8 unkC7AC[4];
    float position[3];
    float unkC7BC;
    u8 unkC7C0[0x1320];
};

/** Partial menu runtime shared through D_001B643C. */
struct FieldSaveMenuRuntime
{
    u8 unk00[0xC];
    struct FieldSaveMenu* menu;
    u8 unk10[0x10];
    FieldBufferSlots* buffer_slots;
};

/** Partial menu the loader checks before restoring the colour unlock level. */
struct FieldSaveMenu
{
    /**
     * @brief Report whether the menu is busy.
     * @return Whether offset 0x2D is set.
     */
    bool busy() const
    {
        return unk2d;
    }

    u8 unk00[0x2D];
    u8 unk2d;
};

extern "C" FieldSaveMenuRuntime* D_001B643C;

extern "C" void func_4587C0(LibSystemSettings* settings);

/**
 * @brief Seal a record: encode its fields, then give it a new key and checksum. A record already sealed is kept, and
 * one with any other mark is cleared.
 * @param record Record to seal.
 */
static inline void reseal_record(LibSealedRecord* record)
{
    s32 i;

    if (record->sealed == 0)
    {
        record->sealed = LIB_RECORD_SEALED;
        record->unk00 ^= LIB_RECORD_XOR_BYTE;
        record->unk02 ^= LIB_RECORD_XOR_HALFWORD;
        record->unk04 ^= LIB_RECORD_XOR_WORD;
        record->unk08 ^= LIB_RECORD_XOR_WORD;
        record->unk0C ^= LIB_RECORD_XOR_WORD;
        record->unk10 ^= LIB_RECORD_XOR_WORD;
        record->unk14 ^= LIB_RECORD_XOR_WORD;
        record->unk18 ^= LIB_RECORD_XOR_WORD;
        record->unk1C ^= LIB_RECORD_XOR_WORD;
        record->unk20 ^= LIB_RECORD_XOR_WORD;
        record->unk24 ^= LIB_RECORD_XOR_WORD;
        record->unk28 ^= LIB_RECORD_XOR_WORD;
        record->unk2C ^= LIB_RECORD_XOR_WORD;
        record->unk30 ^= LIB_RECORD_XOR_WORD;
        record->unk34 ^= LIB_RECORD_XOR_WORD;
        record->unk38 ^= LIB_RECORD_XOR_WORD;
        record->unk3C ^= LIB_RECORD_XOR_WORD;
        record->unk40 ^= LIB_RECORD_XOR_WORD;
        record->unk44 ^= LIB_RECORD_XOR_WORD;
        record->unk48 ^= LIB_RECORD_XOR_WORD;
        record->unk4C ^= LIB_RECORD_XOR_WORD;
        record->unk50 ^= LIB_RECORD_XOR_WORD;
        record->unk54 ^= LIB_RECORD_XOR_WORD;
        record->unk58 ^= LIB_RECORD_XOR_WORD;

        for (i = 0; i < LIB_RECORD_ENCODED_TAIL_SIZE; i++)
        {
            record->encoded_tail[i] ^= LIB_RECORD_XOR_BYTE;
        }

        record->key = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }
    else if (record->sealed != LIB_RECORD_SEALED)
    {
        memset_guess(record, 0, sizeof(LibSealedRecord));
    }
}

/**
 * @brief Read the colour unlock level when the settings' extra block passes its checksum.
 * @param settings System settings.
 * @return The level, or zero when the checksum fails.
 */
static inline u8 checked_color_unlock_level(LibSystemSettings* settings)
{
    u8* start = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, start, (u8*)&settings->extra_checksum - start))
    {
        return 0;
    }

    return settings->color_unlock_level;
}

/**
 * @brief Read the play time when the settings block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 checked_seconds(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk2C ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_positions(FieldClass15B9C0* object)
{
    ((FieldSaveEntry6*)object->unk290)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->unk2b0;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->unk290)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Load the decoded save data: the sealed record alone when only that was saved, otherwise the system settings,
 * character records, party data, resident entries and loader positions, keeping the higher colour unlock level.
 * @param object Save state.
 * @return One when the data was loaded, zero when it failed to decode.
 */
u8 func_002EF6B0(FieldClass15B9C0* object)
{
    s32 i;
    LibSealedRecord* record;
    LibSystemSettings* settings;
    s32 size;
    u8* start;
    u8 level;
    s32 record_offset;
    s32 j;
    s32 party_offset;

    if (func_002EF2B0(object, 0) == 0)
    {
        return 0;
    }

    u8* data = object->unk2b0;

    if (object->unk124d)
    {
        object->unk2b0 += 0xD4;
        record = &object->unk280->sealed_record;
        memcpy_guess(record, object->unk2b0, sizeof(LibSealedRecord));
        reseal_record(record);
        u16 checksum = record->checksum;
        s32 length = (u8*)&record->checksum - (u8*)record;

        if (checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length))
        {
            record->unk00 = 0 ^ LIB_RECORD_XOR_BYTE;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length);
        }
    }
    else
    {
        level = checked_color_unlock_level(object->unk280);
        memcpy_guess(object->unk280, data, 0x1A8);
        record = &object->unk280->sealed_record;
        reseal_record(record);
        resident_input_set_seconds(g_input_system, checked_seconds((LibSystemSettings*)data));
        object->unk2b0 += 0x1A8;

        for (i = 0, record_offset = 0; i < 8; i++, record_offset += 0xC4)
        {
            memcpy_guess((u8*)object->unk284 + record_offset, object->unk2b0, 0xC4);
            object->unk2b0 += 0xC4;
        }

        for (j = 0, party_offset = 0; j < 8; j++, party_offset += 0x114)
        {
            memcpy_guess((u8*)object->unk288 + party_offset, object->unk2b0, 0x114);
            object->unk2b0 += 0x114;
        }

        FieldSaveWorld* world = (FieldSaveWorld*)object->unk2b0;
        memcpy_guess((void*)object->unk28c, world, sizeof(FieldSaveWorld));
        object->unk2b0 += sizeof(FieldSaveWorld);
        object->unk1070 = object->unk100.unk40;
        float* position = world->position;
        object->unk1080.x = position[0];
        object->unk1080.y = position[1];
        object->unk1080.z = position[2];
        object->unk1080.w = 1.0f;
        object->unk1090 = world->unkC7A8;
        object->unk1094 = world->unkC7BC;
        object->unk1098 = world->unkC7A4;
        restore_positions(object);

        object->unk2b0 += 0x17F0;
        memcpy_guess((void*)object->unk294, object->unk2b0, 0x5C);
        object->unk2b0 += 0x5C;
        memcpy_guess(object->unk298, object->unk2b0, 0x117C4);
        object->unk2b0 += 0x117C4;
        memcpy_guess((void*)object->unk29c, object->unk2b0, 0xA0);
        object->unk2b0 += 0xA0;

        if (D_001B643C->menu && D_001B643C->menu->busy() == false && !((u8*)object->unk1254)[0x50])
        {
            if (checked_color_unlock_level(object->unk280) < level && !(0 > level || level >= 4))
            {
                settings = object->unk280;
                start = &settings->extra_checksum_start;
                size = (u8*)&settings->extra_checksum - start;

                if (settings->extra_checksum == lib_compute_checksum(settings->extra_key, start, size))
                {
                    settings->color_unlock_level = level;
                    settings->extra_key = resident_next_random_word();
                    settings->extra_checksum = lib_compute_checksum(settings->extra_key, start, size);
                }
            }
        }
    }

    object->unk280->unk188 = object->unk100.unk58;
    func_4587C0(object->unk280);
    return 1;
}

/**
 * @brief Load step run before a card transfer: name the selected slot and request its header and data files.
 * @param object Field object.
 * @return Nonzero when the transfer can start.
 */
u8 func_002EFFF0(FieldClass15B9C0* object)
{
    if (object->unk1058 < 0 || object->unk1058 > 48)
    {
        return 0;
    }

    FieldClass15B9C0Entry* entry = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, object->unk1058);

    if (entry == 0)
    {
        return 0;
    }

    object->unk1248 = entry->data_size;
    memset_guess(object->unk100b, 0, sizeof(object->unk100b));
    field_save_set_name(object, (const char*)(object->unkF7C + object->unk1058 * 0x40 + 0x20), 0);
    memset_guess(&object->unk100, 0, sizeof(object->unk100));
    memset_guess(object->unkF84, 0, 0x3C4);
    memset_guess(object->unk2b0, 0, object->unk2a4);

    if (object->unk124c)
    {
        memset_guess(object->unk2b4, 0, object->unk2a4);
        object->unk2b8 = object->unk2b4;
    }

    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk100;
    object->unkF88[0].size = sizeof(object->unk100);
    object->unkF88[0].offset = 0;
    object->unkF88[1].name = object->unk100b;

    if (object->unk124c)
    {
        object->unkF88[1].data = object->unk2b8;
    }
    else
    {
        object->unkF88[1].data = object->unk2b0;
    }

    object->unkF88[1].size = object->unk1248;
    object->unkF88[1].offset = sizeof(object->unk100);
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 2;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk1009 = 1;
    return 1;
}

/**
 * @brief Regenerate the 55 words of a subtractive random table.
 * @param random Random state.
 */
static inline void refresh_random_table(FieldRandomTable* random)
{
    for (s32 i = 1; i <= 24; i++)
    {
        random->table[i] -= random->table[i + 31];
    }

    for (s32 i = 25; i <= 55; i++)
    {
        random->table[i] -= random->table[i - 24];
    }
}

/**
 * @brief Seed the object's subtractive random sequence used to scramble the save data.
 * @param object Field object.
 * @param seed Seed.
 */
void func_002F0190(FieldClass15B9C0* object, u32 seed)
{
    object->unk1128.table[55] = seed;
    u32 value = 1;

    for (s32 i = 1; i <= 54; i++)
    {
        s32 index = (21 * i) % 55;
        object->unk1128.table[index] = value;
        value = seed - value;
        seed = object->unk1128.table[index];
    }

    refresh_random_table(&object->unk1128);
    refresh_random_table(&object->unk1128);
    refresh_random_table(&object->unk1128);
    object->unk1128.index = 55;
}

/**
 * @brief Advance the object's subtractive random sequence and return its next word.
 * @param random Random state.
 * @return Next word.
 */
static inline u32 next_random_word(FieldRandomTable* random)
{
    if (++random->index > 55)
    {
        refresh_random_table(random);
        random->index = 1;
    }

    return random->table[random->index];
}

/**
 * @brief Fold a random word into the byte the save data is scrambled with.
 * @param random Random state.
 * @return Scramble byte.
 */
static inline u8 next_scramble_byte(FieldRandomTable* random)
{
    u32 word = next_random_word(random);
    return word ^ (word >> 8) ^ (word >> 16) ^ (word << 24) ^ 0xAA;
}

/**
 * @brief Encode or decode the save data: zero runs are packed as (0, 0, length - 2) and every byte is scrambled
 * with the seeded random sequence. Data that would not shrink is kept unpacked.
 * @param object Field object to save.
 * @param data Save data buffer, rewritten in place.
 * @param length Buffer size.
 * @param encode One to encode with a new seed, zero to decode with the stored one.
 * @return Resulting byte count, or -1 when the work buffer cannot be allocated.
 */
s32 func_002F0750(FieldClass15B9C0* object, u8* data, u32 length, u8 encode)
{
    func_004339F0();

    if (encode == 1)
    {
        object->unk120c = resident_next_random_word();
        func_002F0190(object, object->unk120c);
    }
    else
    {
        func_002F0190(object, object->unk120c);
    }

    u8* buffer = new (0) u8[object->unk2a4];

    if (buffer == 0)
    {
        return -1;
    }

    memset_guess(buffer, 0, object->unk2a4);
    s32 count = 0;
    s32 size = length;

    if (encode)
    {
        bool packed = true;
        s32 zeros = 0;

        for (s32 i = 0; i < size; i++)
        {
            if (data[i] == 0)
            {
                zeros++;

                if (zeros >= 0x101)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
            }
            else
            {
                if (zeros >= 2)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
                else if (zeros == 1)
                {
                    zeros = 0;
                    buffer[count] = 0;
                    count++;
                }

                buffer[count] = data[i];
                count++;
            }

            if (count >= size - 8)
            {
                memcpy_guess(buffer, data, size);
                packed = false;
                count = size;
                break;
            }
        }

        if (packed == true)
        {
            if (zeros >= 2)
            {
                buffer[count++] = 0;
                buffer[count++] = 0;
                buffer[count++] = zeros - 2;
            }
            else if (zeros == 1)
            {
                buffer[count] = 0;
                count++;
            }
        }

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&object->unk1128);
            data[i] = mask ^ buffer[i];
        }

        object->unk80.unk7c = packed;
    }
    else
    {
        bool packed = object->unk100.unk7c != 0;

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&object->unk1128);
            buffer[i] = mask ^ data[i];
        }

        if (packed)
        {
            s32 i = 0;

            do
            {
                if (buffer[i] == 0 && buffer[i + 1] == 0)
                {
                    s32 length = buffer[i + 2] + 2;
                    i += 3;

                    for (s32 j = 0; j < length; j++)
                    {
                        data[count++] = 0;

                        if (count >= size)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    data[count] = buffer[i];
                    i++;
                    count++;
                }
            } while (count < size);
        }
        else
        {
            memcpy_guess(data, buffer, size);
        }

        count = size;
    }

    if (buffer)
    {
        delete[] buffer;
    }

    return count;
}

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool func_002F0D90(FieldClass15B9C0* object, FieldClass15B9C0Record* record)
{
    return header_valid(record);
}

/**
 * @brief Fill the icon.sys buffer: header, title with the slot number, play time and area name, lights and icons.
 * @param object Field object to save.
 * @return One.
 */
s32 func_002F0EF0(FieldClass15B9C0* object)
{
    memset_guess(object->unkF80, 0, sizeof(LibIconSys));
    object->unkF80->magic[0] = 'P';
    object->unkF80->magic[1] = 'S';
    object->unkF80->magic[2] = '2';
    object->unkF80->magic[3] = 'D';
    char title[sizeof(object->unkF80->title)];
    char text[sizeof(object->unkF80->title)];
    memset_guess(title, 0, sizeof(title));
    memset_guess(text, 0, sizeof(text));
    strcpy_guess(title, D_30EDC0);
    memset_guess(text, 0, sizeof(text));
    sprintf_guess(text, D_31B590, object->unk105e);
    func_002EDFD0(object, text);
    strcat(title, text);
    memset_guess(text, 0, sizeof(text));
    FieldDuration duration;
    u32 seconds = resident_input_get_seconds(g_input_system);
    duration.set_seconds(seconds);
    LibSystemSettings* settings = object->unk280;
    u16 checksum = settings->checksum;
    s32 size = (u8*)&settings->checksum - &settings->checksum_start;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, size))
    {
        settings->unk2C = seconds ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, size);
    }

    s16 hours = duration.hour_digit(0);
    s16 minutes = duration.minute_digit(0);
    sprintf_guess(text, D_31B598, hours, minutes);
    func_002EDFD0(object, text);
    strcat(title, text);
    strcat(title, D_30EF70[(s16)g_field_context_ref->context->unk08->unkb8]);
    strcpy_guess(object->unkF80->title, title);
    object->unkF80->title_line_offset = 0x1E;
    object->unkF80->background_alpha = 0x40;
    memcpy_guess(object->unkF80->background_colors, D_30EEC0, sizeof(object->unkF80->background_colors));
    memcpy_guess(object->unkF80->light_directions, D_30EF00, sizeof(object->unkF80->light_directions));
    memcpy_guess(object->unkF80->light_colors, D_30EF30, sizeof(object->unkF80->light_colors));
    memcpy_guess(object->unkF80->ambient_color, D_30EF60, sizeof(object->unkF80->ambient_color));
    memcpy_guess(object->unkF80->list_icon, D_30EE40, strlen(D_30EE40));
    memcpy_guess(object->unkF80->copy_icon, D_30EE40, strlen(D_30EE40));
    memcpy_guess(object->unkF80->delete_icon, D_30EE40, strlen(D_30EE40));
    return 1;
}

/** Resident entry 4 as the save code sees it: only the flag it sets for the 0x321 area. */
struct FieldSaveEntry4
{
    u8 unk00[0x8E];

    /**
     * @brief Test flag bits.
     * @param mask Bits to test.
     * @return Whether any is set.
     */
    bool test_flags(u8 mask) const
    {
        if (flags & mask)
        {
            return true;
        }

        return false;
    }

    u8 flags;
};

/**
 * @brief Get resident entry 4.
 * @return Entry 4.
 */
static inline FieldSaveEntry4* save_entry4()
{
    return (FieldSaveEntry4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/**
 * @brief Read the sealed record's halfword when the record passes its checksum.
 * @param record Sealed record.
 * @return Decoded halfword, or zero when the checksum fails.
 */
static inline u16 save_sealed_halfword(LibSealedRecord* record)
{
    if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        return 0;
    }

    return record->unk02 ^ LIB_RECORD_XOR_HALFWORD;
}

/**
 * @brief Read the settings' play time when its block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 save_settings_seconds(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk2C ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_saved_positions(FieldClass15B9C0* object)
{
    ((FieldSaveEntry6*)object->unk290)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->unk2b8;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->unk290)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Write the save data that follows the header: the system settings, character records, party data, the
 * resident entries and the loader positions. When saving over a loaded game, the loaded settings and entries come
 * back first.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written, or -1 when the work buffer cannot be allocated.
 */
s32 func_002F11F0(FieldClass15B9C0* object, u8* data)
{
    u16 sealed;
    u8* cursor;
    LibSealedRecord* record;
    u8* buffer;
    LibSystemSettings* settings;
    LibSystemSettings* current;
    u32 seconds;
    s32 size;

    if ((u16)g_field_context_ref->context->unk08->unkb8 == 0x321 && !save_entry4()->test_flags(8))
    {
        // TODO: Only matches with the cursor reused here; find the real local.
        cursor = (u8*)save_entry4();
        ((FieldSaveEntry4*)cursor)->flags = (((FieldSaveEntry4*)cursor)->flags & ~8) | 8;
    }

    void* block = new (0) u8[object->unk2a4];
    buffer = static_cast<u8*>(block);

    if (!buffer)
    {
        return -1;
    }

    memset_guess(block, 0, object->unk2a4);
    cursor = data;

    if (object->unk124c && object->unk2b8)
    {
        sealed = save_sealed_halfword(&object->unk280->sealed_record);
        LibSystemSettings* loaded = (LibSystemSettings*)object->unk2b8;
        memcpy_guess(object->unk280, loaded, 0x1A8);
        resident_input_set_seconds(g_input_system, save_settings_seconds(loaded));
        object->unk2b8 += 0x1A8;

        for (s32 i = 0; i < 8; i++)
        {
            memcpy_guess(&object->unk284[i], object->unk2b8, 0xC4);
            object->unk2b8 += 0xC4;
        }

        for (s32 i = 0; i < 8; i++)
        {
            memcpy_guess((u8*)object->unk288 + i * 0x114, object->unk2b8, 0x114);
            object->unk2b8 += 0x114;
        }

        memcpy_guess((void*)object->unk28c, object->unk2b8, 0xDAE0);
        object->unk2b8 += 0xDAE0;
        restore_saved_positions(object);
        object->unk2b8 += 0x17F0;
        memcpy_guess((void*)object->unk294, object->unk2b8, 0x5C);
        object->unk2b8 += 0x5C;
        memcpy_guess(object->unk298, object->unk2b8, 0x117C4);
        object->unk2b8 += 0x117C4;
        memcpy_guess((void*)object->unk29c, object->unk2b8, 0xA0);
        object->unk2b8 += 0xA0;
    }

    if (!object->unk2a0)
    {
        object->unk2a0 = 0x1A8;
    }

    if (object->unk124c)
    {
        settings = object->unk280;

        if (settings->sealed_record.checksum == lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                     (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
        {
            settings->sealed_record.unk00 = 1 ^ LIB_RECORD_XOR_BYTE;
            settings->sealed_record.key = resident_next_random_word();
            settings->sealed_record.checksum = lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                    (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record);
        }

        record = &object->unk280->sealed_record;

        if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
        {
            record->unk02 = sealed ^ LIB_RECORD_XOR_HALFWORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
        }
    }

    seconds = resident_input_get_seconds(g_input_system);
    current = object->unk280;
    u16 checksum = current->checksum;
    size = (u8*)&current->checksum - &current->checksum_start;

    if (checksum == lib_compute_checksum(current->key, &current->checksum_start, size))
    {
        current->unk2C = seconds ^ LIB_RECORD_XOR_WORD;
        current->key = resident_next_random_word();
        current->checksum = lib_compute_checksum(current->key, &current->checksum_start, size);
    }

    memcpy_guess(cursor, object->unk280, object->unk2a0);
    cursor += object->unk2a0;

    for (s32 i = 0; i < 8; i++)
    {
        memcpy_guess(cursor, &object->unk284[i], 0xC4);
        cursor += 0xC4;
    }

    for (s32 i = 0; i < 8; i++)
    {
        memcpy_guess(cursor, (u8*)object->unk288 + i * 0x114, 0x114);
        cursor += 0x114;
    }

    memcpy_guess(cursor, (void*)object->unk28c, 0xDAE0);
    cursor += 0xDAE0;
    memcpy_guess(cursor, (void*)object->unk290, 0x17F0);
    cursor += 0x17F0;
    memcpy_guess(cursor, (void*)object->unk294, 0x5C);
    cursor += 0x5C;
    memcpy_guess(cursor, object->unk298, 0x117C4);
    cursor += 0x117C4;
    memcpy_guess(cursor, (void*)object->unk29c, 0xA0);
    cursor += 0xA0;
    s32 written = cursor - data;

    if (buffer)
    {
        delete[] buffer;
    }

    return written;
}

/**
 * @brief Fill the save header (signature, leader name, seed, slot, play time, party codes and file CRCs) and write
 * the save data after it.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written.
 */
s32 func_002F17F0(FieldClass15B9C0* object, u8* data)
{
    FieldDuration duration;
    duration.load_play_time();
    strcpy_guess(object->unk80.signature, (const char*)D_30ED80);
    strcpy_guess(object->unk80.name, object->get_character_name(1));
    object->unk80.header_crc = 0;
    object->unk80.data_crc = 0;
    object->unk80.unk30 = 0;
    u32 seed;
    u8 code;

    do
    {
        seed = resident_next_random_word();
    } while (seed == 0);

    object->unk280->unk188 = seed;
    object->unk80.unk58 = seed;
    object->unk80.unk34 = object->unk105e;
    object->unk1064 = object->unk80.unk34;
    object->unk80.unk38 = duration.get_seconds();
    object->unk80.unk3c = object->unk1068;

    if (!object->unk124c)
    {
        object->unk80.unk40 = g_field_context_ref->context->unk08->unkb8;

        for (s32 i = 0; i < 8; i++)
        {
            LibCharacterRecord* record = &object->unk284[i];
            s32 id = record->character_id;

            if (record->stat_limit_type == 0 && id != 0)
            {
                code = id;
            }
            else
            {
                code = 0;
            }

            if (code > 0 && (character_flags(record) & 5))
            {
                code += 0x10;
            }

            object->unk80.unk60[i] = code;
        }
    }
    else
    {
        object->unk80.unk40 = object->unk100.unk40;
        object->unk80.unk38 = object->unk100.unk38;
        memcpy_guess(object->unk80.name, object->unk100.name, sizeof(object->unk80.name));

        for (s32 i = 0; i < 8; i++)
        {
            object->unk80.unk60[i] = object->unk100.unk60[i];
        }
    }

    object->unk80.header_size = sizeof(object->unk80);
    u8* cursor = data;
    s32 size = func_002F11F0(object, cursor);
    object->unk80.unk30 = size;
    cursor += size;
    s32 written = cursor - data;

    if (!object->unk124c)
    {
        object->unk80.unk44 = save_crc32((u8*)object->unkF84, 0x3C4);
        object->unk80.unk48 = save_crc32((u8*)object->unk1120, object->unk1124);
    }

    return written;
}
}

/**
 * @brief Delete every entry of the object's pointer list and empty it.
 * @param object Object owning the list.
 */
static inline void delete_entries(FieldClass15B9C0* object)
{
    void* entry = 0;

    while (func_002F3290(&object->unk104c, &entry))
    {
        if (entry)
        {
            delete (FieldClass15B9C0Entry*)entry;
            entry = 0;
        }
    }

    func_002F31D0(&object->unk104c);
}

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR,
                                                                 &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum -
                                                                     (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.unk00 ^ LIB_RECORD_XOR_BYTE) != 0;
}

extern "C" void* D_001B64F8;
extern "C" const char D_31B5B0[];
extern "C" const char D_31B5A8[];
extern "C" char D_30EE80[];

/**
 * @brief Set up a one-segment write of the save header under the object's save name.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1B20(FieldClass15B9C0* object)
{
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk80;
    object->unkF88[0].size = sizeof(object->unk80);
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    return 1;
}

/**
 * @brief Pack the object's data for saving: header with CRCs, a header copy, the save name and the write segments.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1B60(FieldClass15B9C0* object)
{
    func_002F2340(object);
    object->unk1064++;
    object->unk1068++;
    memset_guess(&object->unk80, 0, sizeof(object->unk80));
    func_002F17F0(object, object->unk2ac);
    s32 size = func_002F0750(object, object->unk2ac, object->unk2a4, 1);
    object->unk80.data_size = size;
    object->unk80.unk50 = object->unk120c;
    object->unk80.unk7d = 1;
    object->unk80.data_crc = save_crc32(object->unk2ac, size);
    object->unk80.header_crc = save_crc32((u8*)&object->unk80, sizeof(object->unk80));
    memcpy_guess(&object->unk200, &object->unk80, sizeof(object->unk80));
    object->unk200.unk58 = 0;
    object->unk200.header_crc = 0;
    object->unk200.unk7d = 0;

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, D_31B5A8, object->unk105e);
    field_save_set_name(object, D_30ED40, (const char*)suffix);

    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk200;
    object->unkF88[0].size = sizeof(object->unk200);
    object->unkF88[0].offset = 0;

    if (size < object->unk2a4)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = size;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = 0;
        object->unkF88[2].size = object->unk2a4 - size;
        object->unkF88[2].offset = size + sizeof(object->unk200);
        object->unkF88[3].name = object->unk100b;
        object->unkF88[3].data = &object->unk80;
        object->unkF88[3].size = sizeof(object->unk80);
        object->unkF88[3].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 4;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
    }
    else
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = &object->unk80;
        object->unkF88[2].size = sizeof(object->unk80);
        object->unkF88[2].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 3;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
    }

    return 1;
}

/**
 * @brief Pack the object's data for saving with the field buffer and the 0x3C4-byte state as extra files.
 * @param object Field object to save.
 * @return Always 1.
 */
extern "C" u8 func_002F1E60(FieldClass15B9C0* object)
{
    object->unk1250 = 0;
    func_002F0EF0(object);
    memcpy_guess(object->unkF84, object->unkF80, 0x3C4);
    object->unk1120 = field_get_aligned_buffer_slot(D_001B643C->buffer_slots, 0);
    object->unk1124 = field_get_buffer_slot_size(D_001B643C->buffer_slots, 0);
    func_002F2340(object);
    object->unk1064++;
    object->unk1068++;
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    memset_guess(&object->unk80, 0, sizeof(object->unk80));
    func_002F17F0(object, object->unk2ac);
    s32 size = func_002F0750(object, object->unk2ac, object->unk2a4, 1);
    object->unk80.data_size = size;
    object->unk80.unk50 = object->unk120c;
    object->unk80.unk7d = settings_sealed_flag(object->unk280);
    object->unk80.data_crc = save_crc32(object->unk2ac, size);
    object->unk80.header_crc = save_crc32((u8*)&object->unk80, sizeof(object->unk80));
    memcpy_guess(object->unk180, &object->unk80, sizeof(object->unk80));

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, D_31B5A8, object->unk105e);
    field_save_set_name(object, D_30ED40, (const char*)suffix);

    memcpy_guess(&object->unk200, &object->unk80, sizeof(object->unk80));
    object->unk200.unk58 = 0;
    object->unk200.header_crc = 0;
    object->unk200.unk7d = 0;
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk200;
    object->unkF88[0].size = sizeof(object->unk200);
    object->unkF88[0].offset = 0;

    if (object->unk1244)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = const_cast<char*>(D_30EE40);
        object->unkF88[2].data = object->unk1120;
        object->unkF88[2].size = object->unk1124;
        object->unkF88[2].offset = 0;
        object->unkF88[3].name = D_30EE80;
        object->unkF88[3].data = object->unkF84;
        object->unkF88[3].size = 0x3C4;
        object->unkF88[3].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 4;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = object->unk2a4;
    }
    else if (size < object->unk2a4)
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = size;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = object->unk100b;
        object->unkF88[2].data = 0;
        object->unkF88[2].size = object->unk2a4 - size;
        object->unkF88[2].offset = size + sizeof(object->unk200);
        object->unkF88[3].name = const_cast<char*>(D_30EE40);
        object->unkF88[3].data = object->unk1120;
        object->unkF88[3].size = object->unk1124;
        object->unkF88[3].offset = 0;
        object->unkF88[4].name = D_30EE80;
        object->unkF88[4].data = object->unkF84;
        object->unkF88[4].size = 0x3C4;
        object->unkF88[4].offset = 0;
        object->unkF88[5].name = object->unk100b;
        object->unkF88[5].data = &object->unk80;
        object->unkF88[5].size = sizeof(object->unk80);
        object->unkF88[5].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 6;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = size;
    }
    else
    {
        object->unkF88[1].name = object->unk100b;
        object->unkF88[1].data = object->unk2ac;
        object->unkF88[1].size = object->unk2a4;
        object->unkF88[1].offset = sizeof(object->unk200);
        object->unkF88[2].name = const_cast<char*>(D_30EE40);
        object->unkF88[2].data = object->unk1120;
        object->unkF88[2].size = object->unk1124;
        object->unkF88[2].offset = 0;
        object->unkF88[3].name = D_30EE80;
        object->unkF88[3].data = object->unkF84;
        object->unkF88[3].size = 0x3C4;
        object->unkF88[3].offset = 0;
        object->unkF88[4].name = object->unk100b;
        object->unkF88[4].data = &object->unk80;
        object->unkF88[4].size = sizeof(object->unk80);
        object->unkF88[4].offset = 0;
        object->unkFF8.directory = object->unk100b;
        object->unkFF8.file_count = 5;
        object->unkFF8.unk08 = 0;
        object->unkFF8.files = object->unkF88;
        object->unk1250 = object->unk2a4;
    }

    object->unk1008 = 1;
    return 1;
}

/**
 * @brief Reset the list cursor and find the largest value at 0x3C among the list entries.
 * @param object Object owning the list.
 */
extern "C" void func_002F2340(FieldClass15B9C0* object)
{
    object->unk105c = -1;
    object->unk1064 = 0;
    object->unk1068 = 0;
    s32 count = object->unk104c.count;

    if (count)
    {
        for (s32 index = 0; index < count; index++)
        {
            FieldClass15B9C0Entry* entry = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, index);

            if (entry && entry->unk3c > object->unk1068)
            {
                object->unk1068 = entry->unk3c;
            }
        }
    }
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
extern "C" void func_002F23E0(FieldClass15B9C0* object, const char* name, const char* suffix)
{
    field_save_set_name(object, name, suffix);
}

/**
 * @brief Perform no work.
 * @param arg Unused.
 */
void FieldClass15B9C0::func_001DDB30(void* arg)
{
}

/**
 * @brief Size and allocate the object's buffers, empty its list and set its save name.
 * @param object Field object to set up.
 * @param mode Nonzero to also allocate the second data buffer.
 * @return One when the resident entries were found, otherwise zero.
 */
extern "C" u8 func_002F2470(FieldClass15B9C0* object, u8 mode)
{
    u8 found = func_002F2740(object);

    object->unk2a4 = 0;
    object->unk2a0 = 0;
    object->unk2a0 = 0x1A8;
    object->unk2a4 += object->unk2a0;
    object->unk2a4 += 0x620;
    object->unk2a4 += 0x8A0;
    object->unk2a4 += 0xDAE0;
    object->unk2a4 += 0x17F0;
    object->unk2a4 += 0x5C;
    object->unk2a4 += 0x117C4;
    object->unk2a4 += 0xA0;

    if (!found)
    {
        return 0;
    }

    object->unkF80 = new (0) LibIconSys;
    object->unkF84 = new (0) u8[0x3C4];
    object->unk2a8 = new (0) u8[object->unk2a4];
    object->unk180 = new (0) FieldClass15B9C0Record;

    if (mode)
    {
        object->unk124c = 1;
        object->unk2b4 = new (0) u8[object->unk2a4];
        memset_guess(object->unk2b4, 0, object->unk2a4);
        object->unk2b8 = object->unk2b4;
    }

    memset_guess(object->unkF80, 0, 0x3C4);
    memset_guess(object->unkF84, 0, 0x3C4);
    memset_guess(object->unk2a8, 0, object->unk2a4);
    object->unk2ac = object->unk2b0 = object->unk2a8;
    field_save_clear_files(object);
    delete_entries(object);
    field_save_set_name(object, D_30ED40, D_31B5B0);
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    return 1;
}

/**
 * @brief Look up the resident entries and game state the object works with.
 * @param object Field object receiving the entries.
 * @return One when every entry was found, otherwise zero.
 */
extern "C" s32 func_002F2740(FieldClass15B9C0* object)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());

    object->unk280 = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    object->unk284 = (LibCharacterRecord*)resident_find_entry(table, 2);
    object->unk288 = resident_find_entry(table, 3);
    object->unk28c = resident_find_entry(table, 4);
    object->unk290 = resident_find_entry(table, 6);
    object->unk294 = resident_find_entry(table, 0x9525090);
    object->unk298 = D_001B64F8;
    object->unk29c = resident_find_entry(resident_get_entry_table(resident_get_system()), 0x76505730);

    if (object->unk280 == 0 || object->unk284 == 0 || object->unk288 == 0 || object->unk28c == 0 ||
        object->unk290 == 0 || object->unk294 == 0 || object->unk298 == 0 || object->unk29c == 0)
    {
        return 0;
    }

    return 1;
}

extern "C" u8 func_002F2880(void* object)
{
    return D_001B643C->buffer_slots->unk140;
}

/**
 * @brief Delete every entry of the object's pointer list and empty it.
 * @param object Object owning the list.
 */
extern "C" void func_002F2890(FieldClass15B9C0* object)
{
    delete_entries(object);
}

/** @brief Free the buffers and the list entries. */
FieldClass15B9C0::~FieldClass15B9C0()
{
    if (unkF80)
    {
        if (unkF80)
        {
            delete unkF80;
            unkF80 = 0;
        }
    }

    if (unkF84)
    {
        if (unkF84)
        {
            delete[] unkF84;
            unkF84 = 0;
        }
    }

    if (unk2a8)
    {
        if (unk2a8)
        {
            delete[] unk2a8;
            unk2a8 = 0;
        }
    }

    if (unk2b4)
    {
        if (unk2b4)
        {
            delete[] unk2b4;
            unk2b4 = 0;
        }
    }

    delete_entries(this);

    if (unk10a4)
    {
        if (unk10a4)
        {
            delete[] unk10a4;
            unk10a4 = 0;
        }
    }

    if (unk1118)
    {
        if (unk1118)
        {
            delete[] unk1118;
            unk1118 = 0;
        }
    }

    if (unk111c)
    {
        if (unk111c)
        {
            delete[] unk111c;
            unk111c = 0;
        }
    }

    if (unk180)
    {
        if (unk180)
        {
            delete unk180;
            unk180 = 0;
        }
    }

    if (unk1220)
    {
        if (unk1220)
        {
            delete unk1220;
            unk1220 = 0;
        }
    }
}

/** @brief Clear the buffers and state, and allocate the 300-bit trophy flags. */
FieldClass15B9C0::FieldClass15B9C0()
{
    memset_guess(&unk80, 0, sizeof(unk80));
    unk280 = 0;
    unk284 = 0;
    unk288 = 0;
    unk28c = 0;
    unk290 = 0;
    unk294 = 0;
    unk298 = 0;
    unk2a0 = 0;
    unk2a4 = 0;
    unk2a8 = 0;
    unk2ac = 0;
    unk2b0 = 0;
    memset_guess(unk2bc, 0, sizeof(unk2bc));
    unkF7C = (u8*)(((u32)unk2bc + 0x3F) & ~0x3F);
    unkF80 = 0;
    unkF84 = 0;
    field_save_clear_files(this);

    unk1008 = 0;
    unk1009 = 0;
    unk100a = 0;
    memset_guess(unk100b, 0, sizeof(unk100b));
    unk1058 = -1;
    unk105a = 0;
    unk105c = -1;
    unk105e = -1;
    unk1064 = 0;
    unk1068 = 0;
    unk1070 = 0;
    *(unsigned __int128*)&unk1080 = 0;
    unk1090 = 0.0f;
    unk1094 = 0.0f;
    unk1098 = 0;
    unk1258[0] = 1;
    unk1258[1] = 2;
    unk1258[2] = 4;
    unk1258[3] = 8;
    unk1258[4] = 0x10;
    unk1258[5] = 0x20;
    unk1258[6] = 0x40;
    unk1258[7] = 0x80;
    unk10a0 = 0;
    unk10a4 = 0;
    memset_guess(unk10a8, 0, sizeof(unk10a8));
    unk1100 = 0;
    unk1104 = 0x40;
    unk1108 = 0x18;
    unk1100 = unk1104 + unk1108;
    unk110c = 0;
    unk1110 = 0;
    unk1114 = 0;
    unk1118 = 0;
    unk111c = 0;
    unk1120 = 0;
    unk1124 = 0;
    unk180 = 0;
    unk1210 = 0;
    unk1214 = 0;
    unk1218 = 0;
    memset_guess(&unk100, 0, sizeof(unk100));
    unk121e = 0;
    unk1220 = 0;
    unk1224.flags.resize(300);
    unk1224.flags.clear();
    lib_trophy_flags_update_checksum(&unk1224);
    unk1244 = 0;
    unk1248 = 0;
    unk124d = 1;
    memset_guess(&unk200, 0, sizeof(unk200));
    unk2b4 = 0;
    unk2b8 = 0;
    unk124c = 0;
    unk1250 = 0;
    unk1254 = 0;
}

/** @brief Allocate the head node and initialize the empty list. */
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

/** @brief Release the list nodes and head node storage. */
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

/**
 * @brief Unlink and delete the node at an index.
 * @param list List to remove from.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
extern "C" s32 func_002F3130(FieldCountedList* list, s32 index)
{
    FieldListNode* previous = list->head;
    FieldListNode* node = previous->next;

    if (node == 0)
    {
        return 0;
    }

    for (s32 i = 0; i < index; i++)
    {
        if (node->next == 0)
        {
            return 0;
        }

        previous = node;
        node = node->next;
    }

    previous->next = node->next;
    delete node;
    list->count--;
    return 1;
}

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
