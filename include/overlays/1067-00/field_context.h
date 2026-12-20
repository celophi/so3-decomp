#ifndef SO3_OVERLAYS_1067_00_FIELD_CONTEXT_H
#define SO3_OVERLAYS_1067_00_FIELD_CONTEXT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/eased_value.h"
#include "overlays/1067-00/field_runtime.h"

class FieldCamera;
class FieldOccluderList;
struct ResidentCheckedRecord;
struct ResidentContext;

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
void install_default_camera(FieldCamera* owner);

u32 create_field_block_entry();

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
void field_set_checked_fol(struct ResidentCheckedRecord* record, s32 fol);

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

/**
 * @brief Rebuild the field display at 640x224, then the texture cache, the field runtime and the scene camera's
 *        screen bounds, and fill the VRAM.
 * @param context Resident context that keeps the display.
 * @param full_scale Nonzero for the full-height scale, the given clear colour and a smaller texture cache.
 * @param clear_color Clear colour as 0xAABBGGRR; its low byte also fills the VRAM.
 */
void rebuild_field_display(ResidentContext* context, s32 full_scale, u32 clear_color);

/** Retained field list whose native allocation is 0x7C bytes. */
class FieldOccluderList : public FieldUpdateList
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
        lib_free(object);
    }

    FieldOccluderList()
    {
    }

    /** @brief Release the listed objects and destroy the inherited list. */
    virtual ~FieldOccluderList();

    /** @brief Rebuild every listed occluder's renderer occluder from its remembered placement. */
    void rebuild_occluders();

    /** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
    void release_occluders();

    /**
     * @brief Detach and release every listed occluder with the given id.
     * @param id Id to remove.
     */
    void release_by_id(s32 id);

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
    virtual void release();

    /** @brief Rebuild the display drawing commands. */
    virtual void update();

    u8 unk14[4];
    float alpha;
};

#endif
