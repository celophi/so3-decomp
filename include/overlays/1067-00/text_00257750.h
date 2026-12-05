#ifndef SO3_OVERLAYS_1067_00_TEXT_00257750_H
#define SO3_OVERLAYS_1067_00_TEXT_00257750_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Process a value on the field context with two option words.
 * @param context Field context receiver.
 * @param value Value to process.
 * @param option_a First option word.
 * @param option_b Second option word.
 * @return The created object.
 */
void* func_00258C90(void* context, u32 value, u32 option_a, u32 option_b);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "main/thread.h"
#include "overlays/1067-00/field_semaphore.h"
#include "overlays/1067-00/text_001DD3C0.h"

/** Time-sliced worker thread owned by FieldClass153CD0, with vtable D_153A80 in main data. */
class FieldClass153A80 : public ResidentTimeSlicedThread
{
public:
    virtual ~FieldClass153A80();

    virtual void run();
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

    u8 unk1c[0x30];
    u8* unk4c;
    u8 unk50[8];
    FieldClass153A80* unk58;
    u8 unk5c[0x54];
    FieldSemaphore semaphore;
    u8 unkb8[0x48];
};

extern "C" {

/**
 * @brief Release or hand over the loader's attached resource buffers.
 * @param loader Loader to update.
 * @param option_a First option word.
 * @param option_b Second option word.
 */
void func_00258860(FieldClass153CD0* loader, s32 option_a, s32 option_b);

}

/** Partial listed field object with vtable D_153CB0 in main data. */
class FieldClass153CB0 : public FieldListObject
{
public:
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
};
#endif

#endif
