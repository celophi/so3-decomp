#ifndef SO3_OVERLAYS_3454_00_BATTLE_TROPHIES_H
#define SO3_OVERLAYS_3454_00_BATTLE_TROPHIES_H

#include "types.h"
#include "main/archive.h"
#include "main/utility.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/vector.h"

class BattleActor;
class BattleScreenCapture;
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
class BattleTrophyRecorder : public LibListObject
{
public:
    /**
     * @brief Set up the task; it starts one frame after the delay.
     * @param capture Object that captures the picture.
     * @param record Record to write.
     * @param trophy Number of the trophy.
     * @param delay Frames to wait.
     */
    BattleTrophyRecorder(BattleScreenCapture* capture, BattleTrophyNotice* record, s32 trophy, s32 delay);

    virtual ~BattleTrophyRecorder();

    /** @brief After the delay, write the clock, the trophy's key and the captured picture in grey into the record. */
    virtual void update();

    s32 delay;
    s32 trophy;
    BattleScreenCapture* capture;
    BattleTrophyNotice* record;
};

/** Conditions of the battle trophies: what has happened in this battle and which trophies it has awarded. */
struct BattleTrophies
{
    void* unk00;
    u8 unk04[0x10];
    u8 is_disabled;
    u8 unk15;
    u8 unk16;
    s8 has_member_fallen;
#ifndef SO3_BATTLE_3253
    u8 has_come_close;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk19[0x3];
#endif
    LibSystemSettings* settings;
    LibTrophyFlags* trophy_flags;
    BattleTrophyNotice* notices;
    s32 awarded_count;
    s32 awarded[BATTLE_TROPHY_LIMIT];
    float battle_seconds;
    float unpaused_seconds;
    float idle_seconds;
#ifndef SO3_BATTLE_3253
    float second_fraction;
#endif
    s32 unkbc;
    s32 most_standing_members;
#ifndef SO3_BATTLE_3253
    s32 consecutive_defeats;
#endif
#ifndef SO3_BATTLE_3253
    s32 frames_since_defeat;
#endif
#ifndef SO3_BATTLE_3253
    s32 fury_survival_count;
#endif
    s32 unkd0;
    s32 hp_damage_taken;
    s32 mp_damage_taken;
    s32 battle_id;
    s32 unke0;
    s32 taunt_count;
    s32 symbology_hit_count;
    s32 minor_attack_hit_count;
    s32 major_attack_hit_count;
    s32 charge_hit_count;
    s32 other_attack_hit_count;
    s32 battle_skill_hit_count;
    s32 aura_hit_count;
    s32 item_hit_count;
    s32 non_item_hit_count;
    s32 consecutive_guards;
    s32 blocked_hits_in_row;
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
    if (self->is_disabled != 0)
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

void count_cancel_bonus(BattleTrophies* self, BattlePlayerActor* object);

void count_lucky_star(BattleTrophies* self, BattleActor* object);

void check_recovery_trophies(BattleTrophies* self, s32 value, BattleActor* object);

void count_fury_survival(BattleTrophies* self, BattleActor* object);

void award_battle_sphere_trophy(BattleTrophies* self, FieldVec4A* position);

void mark_command_used(BattleTrophies* self);

void count_avoided_fire_bolt(BattleTrophies* self, FieldVec4A* position);

void check_aura_trophy(BattleTrophies* self, void* object, BattleActor* object2);

void count_guard(BattleTrophies* self, s32 value, BattleActor* object);

void count_received_items(BattleTrophies* self, s32 value);

void func_00234420(BattleTrophies* self, s32 value);

#ifdef SO3_BATTLE_3253
void count_damage_taken(BattleTrophies* self, BattleActor* object, s32 value, s32 value2);
#else
void count_damage_taken(BattleTrophies* self, BattleActor* object, s32 value, s32 value2, s32 value3);
#endif

void check_damage_trophies(BattleTrophies* self, s32 value, s32 value2, s32 value3, u32 value4, BattleActor* object, BattleActor* object2, FieldVec4A* position, u8 value5);

void count_anger(BattleTrophies* self, BattleActor* object);

void count_guard_break(BattleTrophies* self, BattleActor* object);

void check_level_trophies(BattleTrophies* self, s32 value, s32 value2, BattleActor* object);

void count_incapacitation(BattleTrophies* self, BattleActor* object);

void count_escape(BattleTrophies* self);

void check_win_trophies(BattleTrophies* self, BattleActor* object);

void count_defeated_enemy(BattleTrophies* self, BattleActor* object);

void check_hit_trophies(BattleTrophies* self, s32 value, BattleActor* target);

void start_battle_trophies(BattleTrophies* self, s32 item, s32 amount, s32 kinds);

void award_trophy_at(BattleTrophies* self, s32 value, FieldVec4A* position, s32 value2, s32 value3, s32 value4);

void award_trophy_in_area(BattleTrophies* self, s32 value, s32 x, s32 y, s32 width, s32 height, s32 value6);

s32 is_trophy_unavailable(BattleTrophies* self, s32 value);

void update_battle_trophies(BattleTrophies* self);

#endif
