#ifndef SO3_OVERLAYS_1067_00_PATH_MOTION_H
#define SO3_OVERLAYS_1067_00_PATH_MOTION_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/curve.h"
#include "overlays/1067-00/curve_tracks.h"

#ifdef __cplusplus
class FieldClass15B900;
class FieldClass15B950;
struct FieldFloatPair8;
struct FieldFloatState2DCCF0;
struct FieldReset2DCA70;
struct FieldReset2DCA90;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass15B900 FieldClass15B900;
typedef struct FieldClass15B950 FieldClass15B950;
typedef struct FieldFloatPair8 FieldFloatPair8;
typedef struct FieldFloatState2DCCF0 FieldFloatState2DCCF0;
typedef struct FieldReset2DCA70 FieldReset2DCA70;
typedef struct FieldReset2DCA90 FieldReset2DCA90;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Compute coefficients for the owner's component curve.
 * @param object Component-curve owner.
 */
void func_002723E0(FieldClass1514F8* object);

/**
 * @brief Append a pair of components to the owner's vector array.
 * @param object Component-curve owner.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended pair.
 */
s32 func_00272950(FieldClass1514F8* object, float first, float second);

/**
 * @brief Evaluate the curve at a floating-point position.
 * @param curve Curve records and count.
 * @param position Input position.
 * @return Interpolated value, or zero when the curve has fewer than two points.
 */
float func_00272820(FieldClass1514F8* curve, float position);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Append a keyed node holding three vectors to the list.
 * @param list List to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
extern "C" void func_002DD990(FieldClass15B950* list, const FieldVec4A* first, const FieldVec4A* second,
                              const FieldVec4A* third, float key);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Detach the object and append it to the resident object queue.
 * @param object Object to detach and queue.
 */
void func_002DCA40(FieldListObject* object);

/**
 * @brief Clear the state at offsets 0x40 through 0x50.
 * @param object State to reset.
 */
void func_002DCA70(FieldReset2DCA70* object);

/**
 * @brief Clear the state at offsets 0x18 through 0x28.
 * @param object State to reset.
 */
void func_002DCA90(FieldReset2DCA90* object);

/**
 * @brief Store a float divisor and ratio, then clear two state words.
 * @param object State to update.
 * @param value_a0 Pointer stored at offset 0xA0.
 * @param value_a4 Value stored at offset 0xA4.
 * @param value_90 Divisor stored at offset 0x90.
 * @param value_98 Numerator used to derive the value at offset 0x98.
 */
void func_002DCCF0(FieldFloatState2DCCF0* object, void* value_a0, s32 value_a4, float value_90, float value_98);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Pair of components in the optional allocation owned by FieldClass15B900. */
struct FieldFloatPair8
{
    float unk00;
    float unk04;
};

/** One saved key of FieldClass15B890's vector and scalar tracks. */
class FieldClass15B890Key
{
public:
    FieldClass15B890Key()
    {
    }

    FieldVec4B value;
    FieldVec4B first;
    FieldVec4B second;
    float key;
    float scalar;
    u8 unk38[8];
};

/** Partial list owner with vtable D_15B950 in main data and three track handlers. */
class FieldClass15B950 : public FieldClass1502A0
{
public:
    /** @brief Clear the owned track and set the component count. */
    FieldClass15B950()
    {
        unk78 = 0;
        unk88 = 4;
    }

    /** @brief Release the owned track, then destroy the list. */
    virtual ~FieldClass15B950();

    /**
     * @brief Append the listed vectors to the track and release their nodes.
     * @param key Running sort value updated for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Replace the track using the supplied initial component.
     * @param first Initial first component.
     * @param reuse Nonzero allows derived handlers to reuse existing track data.
     */
    virtual void func_002DD870(const float* first, s32 reuse);

    /** @brief Clear the listed nodes and release the owned track. */
    virtual void func_002DDA70();

    /**
     * @brief Advance the track time by one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return One when there is no track or a one-shot track finished, otherwise zero.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 unused);

    FieldClass1595D0* unk78;
    float unk7c;
    float unk80;
    u32 unk84;
    u8 unk88;
    u8 unk89_0 : 1;
    u8 unk89_1_7 : 7;
    u8 unk8a[2];
};

/** List owner with table D_15B900 and optional interpolation storage. */
class FieldClass15B900 : public FieldClass15B950
{
public:
    FieldClass15B900()
    {
        unk8c = 0;
        unkA0 = 0;
    }

    FieldClass1514F8* unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldFloatPair8* unkA0;
    s32 unkA4;
    float unkA8;
    float unkAC;

    /** @brief Release interpolation storage, then destroy the inherited list. */
    virtual ~FieldClass15B900();

    /**
     * @brief Build interpolation storage and append the listed vectors.
     * @param key Running sort value updated for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Replace the track, then split the distance from the first key to the start into steps.
     * @param first Start position.
     * @param reuse Unused.
     */
    virtual void func_002DD870(const float* first, s32 reuse);

    /**
     * @brief Advance by one step or one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return True when the motion finished.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 unused);

    /** @brief Clear the inherited list and release interpolation storage. */
    virtual void func_002DDA70();

    /** @brief Release the owned vector array and component allocation. */
    void func_002DCD20();

    /**
     * @brief Sample the track at a position along it.
     * @param position Position along the track.
     * @return Sampled vector, or zero without a track.
     */
    FieldVec4A func_002DCEF0(float position);
};

/** Partial 0xA0-byte list owner with a scalar track and table D_15B890. */
class FieldClass15B890 : public FieldClass15B950
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Rebuild both tracks from the saved keys, then free the saved keys. */
    void func_002DBC50();

    /**
     * @brief Save both tracks' keys, then release both tracks.
     * @param position Owner position; unused.
     */
    void func_002DBDC0(const FieldVec4A* position);

    /** @brief Clear the scalar track and record array and set the default scale. */
    FieldClass15B890()
    {
        unk90 = 0;
        unk94 = 1.0f;
        unk9e_0 = 0;
        unk98 = 0;
    }

    u8 unk8c[4];
    FieldClass177C70* unk90;
    float unk94;
    FieldClass15B890Key* unk98;
    s16 unk9c;
    u8 unk9e_0 : 1;
    u8 unk9e_1_7 : 7;
    u8 unk9f;

    /** @brief Release the scalar track and record array, then destroy the list. */
    virtual ~FieldClass15B890();

    /** @brief Clear the listed nodes and release both owned tracks. */
    virtual void func_002DDA70();

    /**
     * @brief Build the scalar track and append the listed vectors.
     * @param key Running sort value, advanced by 100 for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Replace the track, keeping the keys still ahead of the track time when asked to.
     * @param first Start position.
     * @param reuse Nonzero to carry the keys after the current time over to the new track.
     */
    virtual void func_002DD870(const float* first, s32 reuse);

    /**
     * @brief Step the output toward the track position, advancing the track time while the target is in reach.
     * @param output Current position; replaced by the step to take.
     * @param keep_height Zero to ignore the height difference.
     * @return True when a one-shot track finished.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 keep_height);
};
#endif

#endif
