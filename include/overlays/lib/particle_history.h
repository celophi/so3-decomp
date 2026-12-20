#ifndef SO3_OVERLAYS_LIB_PARTICLE_HISTORY_H
#define SO3_OVERLAYS_LIB_PARTICLE_HISTORY_H

#include "types.h"

/** Aligned vector with floating-point and raw-word views. */
typedef union LibQuad128
{
    unsigned __int128 raw;
    float value[4];
    u32 word[4];

    /**
     * @brief Access the vector's four floating-point components.
     * @return The components.
     */
    float* data()
    {
        return value;
    }

    /**
     * @brief Access the vector's four floating-point components.
     * @return The components.
     */
    const float* data() const
    {
        return value;
    }

    /**
     * @brief Copy all four words at once.
     * @param other Vector to copy.
     * @return This vector.
     */
    LibQuad128& operator=(const LibQuad128& other)
    {
        raw = other.raw;
        return *this;
    }
} LibQuad128;

/** Bit mask selecting which groups a history receiver copies. */
typedef struct LibHistoryMask
{
    u8 unk00[8];
    const u64* bits;
} LibHistoryMask;

/** History record with position, attributes, and control words. */
typedef struct LibHistoryRecord40
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    LibQuad128 control;
} LibHistoryRecord40;

/** Three-vector output record. */
typedef struct LibHistoryOutput30
{
    LibQuad128 position;
    LibQuad128 attributes;
    LibQuad128 control;
} LibHistoryOutput30;

/** Source record of size 0x170 with position and attribute vectors. */
typedef struct LibHistorySource170
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0x140];
} LibHistorySource170;

/** Source record of size 0x120 with position and attribute vectors. */
typedef struct LibHistorySource120
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0xF0];
} LibHistorySource120;

/** Source record of size 0xB0 with position and attribute vectors. */
typedef struct LibHistorySourceB0
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0x80];
} LibHistorySourceB0;

/** Source record of size 0x140 with position and attribute vectors. */
typedef struct LibHistorySource140
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0x110];
} LibHistorySource140;

/** Source record of size 0xF0 with position and attribute vectors. */
typedef struct LibHistorySourceF0
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0xC0];
} LibHistorySourceF0;

/** Source record of size 0x60 with position and attribute vectors. */
typedef struct LibHistorySource60
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0x30];
} LibHistorySource60;

/** Source record of size 0x80 with position and attribute vectors. */
typedef struct LibHistorySource80
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
    u8 unk30[0x50];
} LibHistorySource80;

/** Receiver prefix the history copier at 0x4984C0 reads; its sources are 0x140-byte records. */
typedef struct LibHistoryReceiver4984C0
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_004984C0(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySource140* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver4984C0;

/** Receiver prefix the history copier at 0x492010 reads; its sources are 0xF0-byte records. */
typedef struct LibHistoryReceiver492010
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_00492010(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySourceF0* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver492010;

/** Receiver prefix the history copier at 0x48BAB0 reads; its sources are 0x80-byte records. */
typedef struct LibHistoryReceiver48BAB0
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_0048BAB0(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySource80* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver48BAB0;

/** Source record of size 0x30 with position and attribute vectors. */
typedef struct LibHistorySource30
{
    LibQuad128 unk00;
    LibQuad128 position;
    LibQuad128 attributes;
} LibHistorySource30;

/** Receiver prefix the history copier at 0x43EA10 reads; its sources are 0x30-byte records. */
typedef struct LibHistoryReceiver43EA10
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_0043EA10(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    /**
     * @brief Copy the active 0x30-byte sources' position and attributes into an output batch, growing the vf26/vf27 bounds.
     * @param capacity Output budget, counted in steps of the receiver's sample count.
     * @param output Output records, one per sample.
     * @return Entries used.
     */
    s32 func_0049AF90(s32 capacity, LibHistoryOutput30* output);

    /**
     * @brief Copy the active 0x60-byte sources' position and attributes into an output batch, growing the vf26/vf27 bounds.
     * @param capacity Output budget, counted in steps of the receiver's sample count.
     * @param output Output records, one per sample.
     * @return Entries used.
     */
    s32 func_0049B060(s32 capacity, LibHistoryOutput30* output);

    /**
     * @brief Copy the active 0x30-byte sources' position and attributes, with the receiver's unk28 as the control w, into an output batch.
     * @param capacity Output budget, counted in steps of the receiver's sample count.
     * @param output Output records, one per sample.
     * @return Entries used.
     */
    s32 func_0049B130(s32 capacity, LibHistoryOutput30* output);

    /**
     * @brief Copy the active 0x60-byte sources' position and attributes, with the receiver's unk28 as the control w, into an output batch.
     * @param capacity Output budget, counted in steps of the receiver's sample count.
     * @param output Output records, one per sample.
     * @return Entries used.
     */
    s32 func_0049B200(s32 capacity, LibHistoryOutput30* output);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySource30* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver43EA10;

/** Receiver prefix the history copier at 0x441C40 reads; its sources are 0x170-byte records. */
typedef struct LibHistoryReceiver441C40
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_00441C40(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySource170* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver441C40;

/** Receiver prefix the history copier at 0x48ECB0 reads; its sources are 0xB0-byte records. */
typedef struct LibHistoryReceiver48ECB0
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_0048ECB0(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySourceB0* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver48ECB0;

/** Receiver prefix the history copier at 0x4952D0 reads; its sources are 0x120-byte records. */
typedef struct LibHistoryReceiver4952D0
{
    /**
     * @brief Copy selected group histories and extend the caller's VU0 bounds.
     * @param capacity Output-record count at which processing stops before the next group.
     * @param output Destination array of three-vector records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    void func_004952D0(s32 capacity, LibHistoryOutput30* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    LibHistorySource120* source;
    u32 unk18;
    LibHistoryMask* mask;
    LibHistoryRecord40* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} LibHistoryReceiver4952D0;

/**
 * @brief Test a history source's bit.
 * @param mask Active-source mask.
 * @param index Source index.
 * @return The bit.
 */
static inline u64 history_source_active(const LibHistoryMask* mask, u32 index)
{
    u32 bit = index & 63;
    return (mask->bits[index >> 6] >> bit) & 1;
}

/** Aligned vector with floating-point and raw-word views. */
union HistoryQuad
{
    unsigned __int128 raw;
    float value[4];
    u32 word[4];

    /**
     * @brief Get the vector's four floating-point components.
     * @return The first component.
     */
    float* data()
    {
        return value;
    }

    /**
     * @brief Get the vector's four floating-point components.
     * @return The first component.
     */
    const float* data() const
    {
        return value;
    }

    /**
     * @brief Copy a vector as one 128-bit value.
     * @param other Vector to copy.
     * @return This vector.
     */
    HistoryQuad& operator=(const HistoryQuad& other)
    {
        raw = other.raw;
        return *this;
    }
};

/** History record with position, attributes, and control words. */
struct HistoryRecord
{
    HistoryQuad unk00;
    HistoryQuad position;
    HistoryQuad attributes;
    HistoryQuad control;
};

/** Three-vector output record. */
typedef struct HistoryOutput
{
    HistoryQuad position;
    HistoryQuad attributes;
    HistoryQuad control;
} HistoryOutput;

typedef struct HistoryMask
{
    u8 unk00[8];
    const u64* unk08;
} HistoryMask;

/** Source record of size 0x60 with position and attribute vectors. */
typedef struct HistorySource60
{
    HistoryQuad unk00;
    HistoryQuad position;
    HistoryQuad attributes;
    u8 unk30[0x30];
} HistorySource60;

/** Observed receiver prefix for selected-group history output. */
typedef struct HistoryReceiver60
{
    /**
     * @brief Write the history samples of each selected group into consecutive output records.
     * @param capacity Output-record budget.
     * @param output First output record.
     * @param stamp Nonzero to stamp each group's control word with the receiver's value at offset 0x28.
     */
    void func_004822B0(s32 capacity, HistoryOutput* output, u32 stamp);

    /**
     * @brief Write the history samples of each selected group into consecutive output records.
     * @param capacity Output-record budget.
     * @param output First output record.
     * @param stamp Nonzero to stamp each group's control word with the receiver's value at offset 0x28.
     */
    void func_00485570(s32 capacity, HistoryOutput* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    HistorySource60* source;
    u32 unk18;
    HistoryMask* mask;
    HistoryRecord* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} HistoryReceiver60;

/** Source record of size 0x90 with position and attribute vectors. */
typedef struct HistorySource90
{
    HistoryQuad unk00;
    HistoryQuad position;
    HistoryQuad attributes;
    u8 unk30[0x60];
} HistorySource90;

/** Observed receiver prefix for selected-group history output. */
typedef struct HistoryReceiver90
{
    /**
     * @brief Write the history samples of each selected group into consecutive output records.
     * @param capacity Output-record budget.
     * @param output First output record.
     * @param stamp Nonzero to stamp each group's control word with the receiver's value at offset 0x28.
     */
    void func_00488830(s32 capacity, HistoryOutput* output, u32 stamp);

    u8 unk00[0xC];
    s32 limit;
    s32 samples;
    HistorySource90* source;
    u32 unk18;
    HistoryMask* mask;
    HistoryRecord* history;
    u32 unk24;
    union
    {
        float value;
        u32 bits;
    } particle_size;
    s32 index;
    float unk30;
    float decrement;
    u8 unk38[0xC];
    float scale;
    u8 unk48[5];
    u8 mode;
    u8 unk4e[8];
    u8 policy;
} HistoryReceiver90;

#endif
