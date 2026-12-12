#ifndef SO3_OVERLAYS_1067_00_TEXT_00257750_H
#define SO3_OVERLAYS_1067_00_TEXT_00257750_H

#include "types.h"

struct ResidentContext08;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param manager Field manager whose transition flag and timer are set.
 * @param value Resource index.
 * @param option_a Nonzero makes the manager the loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* func_00258C90(struct ResidentContext08* manager, u32 value, u32 option_a, u8 policy);

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void func_00258170(struct ResidentContext08* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "main/thread.h"
#include "overlays/1067-00/field_semaphore.h"
#include "overlays/1067-00/text_001DD3C0.h"

class FieldClass150F90;
class FieldClass153730;
class FieldSceneResourceLoader;
class FieldSceneResourceRequest;

/** Time-sliced worker thread owned by FieldClass153CD0, with vtable D_153A80 in main data. */
class FieldClass153A80 : public ResidentTimeSlicedThread
{
public:
    virtual ~FieldClass153A80();

    virtual void run();

    s8 mode;
};

/** Link-system ground test with vtable D_153A98 in main data; the default reports ground below any raised point. */
class FieldLinkGround
{
public:
    /**
     * @brief Test a point against the ground.
     * @param point Point to test.
     * @param height Receives the ground height.
     * @param depth Receives the push depth.
     * @return One when the point is above the ground, otherwise zero.
     */
    virtual s32 test(const FieldVec4A* point, float* height, float* depth);
};

/** Ground test against the current field object's collision entries, with vtable D_153CA0 in main data. */
class FieldClass153CA0 : public FieldLinkGround
{
public:
    /**
     * @brief Test a point against the current field object's collision entries.
     * @param point Point to test.
     * @param height Receives the ground height.
     * @param depth Receives the push depth.
     * @return One when an entry's ground lies below the point, otherwise zero.
     */
    virtual s32 test(const FieldVec4A* point, float* height, float* depth);

    float unk44;
    u32 unk48;
};

/** Query the resource loader using a position and optional transform receiver. */
class FieldClass153AA8
{
public:
    virtual float func_00259270(const FieldVec4B* position, LibClass172000* object) = 0;
};

/** Field resource loader with a position query and context callback. */
class FieldClass153CD0 : public FieldListObject, public FieldClass153AA8, public FieldClass1DD400
{
public:
    FieldClass153CD0();

    /** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
    virtual ~FieldClass153CD0();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Update the registered field context. */
    virtual void update();

    virtual void func_001DDB30(void* request);

    virtual s32 func_00259700(void* resource, u32 unused, u8 flag, void* argument);

    virtual float func_00259270(const FieldVec4B* position, LibClass172000* object);

    char name[0x10];
    u8 unk2c[4];
    FieldVec4A unk30;
    FieldClass153CA0 ground;
    u8** unk4c;
    float unk50;
    float unk54;
    FieldClass153A80* unk58;
    s32 unk5c;
    u8 unk60_0 : 1;
    u8 unk60_1 : 1;
    u8 unk60_2 : 1;
    u8 unk60_3 : 1;
    u8 unk60_4_7 : 4;
    u8 unk61[0xF];
    FieldVec4B unk70;
    FieldVec4B unk80;
    FieldVec4B unk90;
    FieldVec4B unka0;
    FieldSemaphore semaphore;
    u32 unkb8;
    float unkbc;
    u32 unkc0;
    FieldSceneResourceLoader* unkc4;
    s32 unkc8;
    FieldListObject* unkcc[4];
    FieldClass150F90* current_object;
    FieldClass153730* unke0;
    u32 unke4;
    u8* unke8;
    u8* unkec;
    u8 unkf0;
    u8 unkf1;
    s8 unkf2;
    u8 unkf3;
    u8 unkf4;
    u8 unkf5_0 : 1;
    u8 unkf5_1 : 1;
    u8 unkf5_2 : 1;
    u8 unkf5_3 : 1;
    u8 unkf5_4 : 1;
    u8 unkf5_5 : 1;
    u8 unkf5_6_7 : 2;
    u8 unkf6[0xA];
};

extern "C" {

/**
 * @brief Set the target position, or start moving towards it over a duration.
 * @param loader Loader holding the position.
 * @param duration Time to reach the target; zero jumps there.
 * @param target Target position.
 */
void func_00258680(FieldClass153CD0* loader, float duration, const FieldVec4B* target);

/**
 * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
 * @param loader Loader holding the current field object.
 * @param visible Nonzero shows the scene and clears the flag.
 */
void func_00258750(FieldClass153CD0* loader, s32 visible);

/**
 * @brief Release or hand over the loader's attached resource buffers.
 * @param loader Loader to update.
 * @param option_a First option word.
 * @param option_b Second option word.
 */
void func_00258860(FieldClass153CD0* loader, s32 option_a, s32 option_b);

/**
 * @brief Return the lowest ground height the current field object reports under a point.
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @return The lowest height, the point's own height when none is reported, or zero without a current object.
 */
float func_00258F80(FieldClass153CD0* loader, const FieldVec4A* position);

/**
 * @brief Return the ground height nearest a point's height, falling back to the lowest one.
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @return The nearest height, the point's own height when none is reported, or zero without a current object.
 */
float func_00259040(FieldClass153CD0* loader, const FieldVec4A* position);

}

/** Partial listed field object with vtable D_153CB0 in main data. */
class FieldClass153CB0 : public FieldListObject
{
public:
    FieldClass153CB0();

    virtual ~FieldClass153CB0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 16.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void func_001DD7B0();

    /** @brief Advance the object. */
    virtual void update();

    float unk14;
    s32 unk18;
    u8 unk1c_0 : 1;
    u8 unk1c_1 : 1;
    u8 unk1c_2 : 1;
    u8 unk1c_3_7 : 5;
};
#endif

#endif
