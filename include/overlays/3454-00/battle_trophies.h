#ifndef SO3_OVERLAYS_3454_00_BATTLE_TROPHIES_H
#define SO3_OVERLAYS_3454_00_BATTLE_TROPHIES_H

#include "types.h"
#include "main/archive.h"
#include "main/utility.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/vector.h"

class BattleActor;
class BattleClass170CA0;
class BattlePlayerActor;

#define BATTLE_TROPHY_FIRST 0x3BD9

#define BATTLE_TROPHY_LIMIT 0x20

#define BATTLE_COUNT_LIMIT 100000000

/** Trophy record of a won battle trophy: a picture of 64 x 96 pixels in 32 shades, packed 5 bits each, under a clock and a key. */
struct BattleTrophyNotice
{
    u8 unk00[0x4];
    ResidentClock clock;
    s32 trophy_key;
    u8 shades[0xF00];
};

/** Waits some frames, then writes the captured picture into a trophy record. */
class BattleClass170C80 : public LibListObject
{
public:
    /**
     * @brief Set up the task; it starts one frame after the delay.
     * @param capture Object that captures the picture.
     * @param record Record to write.
     * @param trophy Number of the trophy.
     * @param delay Frames to wait.
     */
    BattleClass170C80(BattleClass170CA0* capture, BattleTrophyNotice* record, s32 trophy, s32 delay);

    virtual ~BattleClass170C80();

    /** @brief After the delay, write the clock, the trophy's key and the captured picture in grey into the record. */
    virtual void update();

    s32 delay;
    s32 trophy;
    BattleClass170CA0* capture;
    BattleTrophyNotice* record;
};

/** Conditions of the battle trophies: what has happened in this battle and which trophies it has awarded. */
struct BattleTrophies
{
    void* unk00;
    u8 unk04[0x10];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    s8 unk17;
    u8 unk18;
    u8 unk19[0x3];
    LibSystemSettings* settings;
    LibTrophyFlags* trophy_flags;
    BattleTrophyNotice* notices;
    s32 awarded_count;
    s32 awarded[BATTLE_TROPHY_LIMIT];
    float unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    s32 unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
};

/**
 * @brief Compute the checksum of the encoded values with the record's key.
 * @param record Encoded record.
 * @return Checksum.
 */
static inline u16 record_checksum(LibSealedRecord* record)
{
    return lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
}

/**
 * @brief Read an encoded counter.
 * @param record Encoded record.
 * @param counter Counter of the record.
 * @return Its value, or 0 when the checksum is wrong.
 */
static inline s32 checked_count(LibSealedRecord* record, const u32& counter)
{
    s32 checksum = record->checksum;

    s32 value;

    if (checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u32)&record->checksum - (u32)record))
    {
        value = 0;
    }
    else
    {
        value = counter ^ LIB_RECORD_XOR_WORD;
    }

    return value;
}

/**
 * @brief Store a counter and refresh the checksum when the record is valid.
 * @param record Encoded record.
 * @param counter Counter of the record.
 * @param value New value.
 */
static inline void set_checked_count(LibSealedRecord* record, u32& counter, s32 value)
{
    if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        counter = value ^ LIB_RECORD_XOR_WORD;
        record->key = resident_next_random_word();
        record->checksum = record_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the system settings after validating their checksum.
 * @param settings System settings.
 * @return Difficulty (LibDifficulty), or zero for a wrong checksum.
 */
static inline u8 checked_difficulty(const LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != (lib_compute_checksum(settings->key, &settings->checksum_start, (const u8*)&settings->checksum - &settings->checksum_start) & 0xFFFF))
    {
        return 0;
    }

    return settings->difficulty;
}

/**
 * @brief Check whether a trophy was already awarded or cannot be awarded now.
 * @param self Trophy conditions.
 * @param index Byte of the trophy in the trophy flags.
 * @param shift Bit of the trophy in that byte.
 * @return Whether to leave the trophy alone.
 */
static inline bool is_trophy_done(BattleTrophies* self, s32 index, s32 shift)
{
    if (self->unk14 != 0)
    {
        return true;
    }

    if (self->awarded_count >= BATTLE_TROPHY_LIMIT)
    {
        return true;
    }

    s32 byte = index;
    s32 bit = shift;
    return ((self->trophy_flags->flags.bytes[byte] >> bit) & 1) != 0;
}

/** Check a trophy by its message number. */
#define IS_TROPHY_DONE(self, trophy) is_trophy_done(self, ((trophy) - BATTLE_TROPHY_FIRST) / 8, ((trophy) - BATTLE_TROPHY_FIRST) % 8)

void func_002331C0(BattleTrophies* self, BattlePlayerActor* object);

void func_00233450(BattleTrophies* self, BattleActor* object);

void func_00233670(BattleTrophies* self, s32 value, BattleActor* object);

void func_00233810(BattleTrophies* self, BattleActor* object);

void func_00233A30(BattleTrophies* self, FieldVec4A* position);

void func_00233AB0(BattleTrophies* self);

void func_00233AD0(BattleTrophies* self, FieldVec4A* position);

void func_00233D70(BattleTrophies* self, void* object, BattleActor* object2);

void func_00233E10(BattleTrophies* self, s32 value, BattleActor* object);

void func_00234150(BattleTrophies* self, s32 value);

void func_00234420(BattleTrophies* self, s32 value);

void func_00234440(BattleTrophies* self, BattleActor* object, s32 value, s32 value2, s32 value3);

void func_00234610(BattleTrophies* self, s32 value, s32 value2, s32 value3, u32 value4, BattleActor* object, BattleActor* object2, FieldVec4A* position, u8 value5);

void func_00235830(BattleTrophies* self, BattleActor* object);

void func_00235B70(BattleTrophies* self, BattleActor* object);

void func_00235F20(BattleTrophies* self, s32 value, s32 value2, BattleActor* object);

void func_002362B0(BattleTrophies* self, BattleActor* object);

void func_002364F0(BattleTrophies* self);

void func_002368A0(BattleTrophies* self, BattleActor* object);

void func_00238ED0(BattleTrophies* self, BattleActor* object);

void func_0023B370(BattleTrophies* self, s32 value, BattleActor* target);

void func_0023B770(BattleTrophies* self, s32 item, s32 amount, s32 kinds);

void func_0023BF60(BattleTrophies* self, s32 value, FieldVec4A* position, s32 value2, s32 value3, s32 value4);

void func_0023C1B0(BattleTrophies* self, s32 value, s32 x, s32 y, s32 width, s32 height, s32 value6);

s32 func_0023C530(BattleTrophies* self, s32 value);

void func_0023CE70(BattleTrophies* self);

#endif
