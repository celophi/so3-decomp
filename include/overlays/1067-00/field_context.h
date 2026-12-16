#ifndef SO3_OVERLAYS_1067_00_FIELD_CONTEXT_H
#define SO3_OVERLAYS_1067_00_FIELD_CONTEXT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/eased_value.h"
#include "overlays/1067-00/field_runtime.h"

#ifdef __cplusplus
class FieldClass152410;
class FieldClass159010;
struct FieldMotionF0;
struct FieldState2D9F80;
struct FieldState544;
struct ResidentCheckedRecord;
struct ResidentContext;
struct ResidentContextObject64;
#else
typedef struct FieldClass152410 FieldClass152410;
typedef struct FieldClass159010 FieldClass159010;
typedef struct FieldMotionF0 FieldMotionF0;
typedef struct FieldState2D9F80 FieldState2D9F80;
typedef struct FieldState544 FieldState544;
typedef struct ResidentCheckedRecord ResidentCheckedRecord;
typedef struct ResidentContext ResidentContext;
typedef struct ResidentContextObject64 ResidentContextObject64;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Delete the motion's eased-value object and clear its curve flag.
 * @param motion Motion state.
 */
void func_00209640(FieldMotionF0* motion);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
    /**
     * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view
     *        and show the camera.
     * @param owner Camera controller.
     */
    void func_002263B0(FieldClass152410* owner);

    u32 func_00291B80();

}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
void field_set_checked_fol(struct ResidentCheckedRecord* record, s32 fol);

/**
 * @brief Clear the 32 runtime flags addressed by script keys starting at 0x5000.
 * @param values Runtime resource section containing the flags.
 */
void field_clear_flags_5000(struct FieldRuntimeValues* values);

/**
 * @brief Run field rendering and object updates until an exit is requested.
 * @param context Field context retaining update, display, and timing state.
 */
void field_run_update_loop(struct ResidentContext* context);

/**
 * @brief Initialize the field context and load its field state.
 * @param context Field context to initialize.
 */
void field_initialize_context(struct ResidentContext* context);

/**
 * @brief Run the selected field shutdown stage.
 * @param context Field context.
 * @param stage Shutdown stage.
 */
void field_run_shutdown_stage(struct ResidentContext* context, s32 stage);

/**
 * @brief Adjust the update interval after an overrun and retain it briefly.
 * @param context Field context and timing state.
 * @param overrun Positive overrun measure; nonpositive values advance or release the hold.
 */
void field_adjust_time_step(struct ResidentContext* context, s32 overrun);

/**
 * @brief Initialize the field context and run its update loop.
 * @param context Field context to initialize and run.
 */
void field_initialize_and_run(struct ResidentContext* context);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {
    void func_002B0D80(ResidentContext* context, s32 flag, u32 address);

    /**
     * @brief Append an already loaded resource when a request slot remains.
     * @param loader Resource loader.
     * @param buffer_address Address of the existing resource buffer.
     * @param kind Resource kind stored in the request.
     * @param release_buffer Low bit selects whether to free the buffer when releasing the request.
     */
    void field_append_loaded_resource(FieldContextResourceLoader* loader, u32 buffer_address, u8 kind, u32 release_buffer);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear this object's active state and attached resources.
 * @param object Receiver to clear.
 */
void func_002D9730(FieldListObject* object);

/**
 * @brief Set state flag 2 on the object.
 * @param object Receiver whose flags are updated.
 */
void func_002D9F80(FieldState2D9F80* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Partial motion state supplying the target and rate fields. */
struct FieldMotionF0
{
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x1C];
    class FieldObject1573D0* unk90;
    u8 pad94[0x1C];
    float unkb0;
    u8 padb4[0x2C];
    float start;
    float target;
    float duration;
    float step;
    u8 padf0[0x120];
    u8 unk210_0_3 : 4;
    u8 curve_active : 1;
};

/** Retained field list whose native allocation is 0x7C bytes. */
class FieldClass159010 : public FieldClass1502A0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    FieldClass159010()
    {
    }

    /** @brief Release the listed objects and destroy the inherited list. */
    virtual ~FieldClass159010();

    u8 unk78[4];
};

/**
 * @brief Keep the display drawing commands updated while alpha blending is enabled.
 *
 * Removal is deferred through the resident release queue. Destruction disables
 * blending and restores the display alpha to one half.
 */
class FieldDisplayBlendNode : public FieldListObject
{
public:
    /** @brief Initialize the retained alpha to three quarters. */
    FieldDisplayBlendNode() : alpha(0.75f)
    {
    }

    /** @brief Disable display blending and restore the default alpha. */
    virtual ~FieldDisplayBlendNode();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the node and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Rebuild the display drawing commands. */
    virtual void update();

    u8 unk14[4];
    float alpha;
};
#endif

/** Partial 0x74-byte receiver whose byte at offset 0x70 contains state flags. */
struct FieldState2D9F80
{
    u8 unk00[0x70];
    u8 unk70_0_1 : 2;
    u8 unk70_2 : 1;
    u8 unk70_3_7 : 5;
};

#endif
