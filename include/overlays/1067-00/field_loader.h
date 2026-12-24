#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_H

#include "types.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/field_semaphore.h"
#include "overlays/1067-00/status_damage.h"

class FieldLoader;
struct FieldVec4A;
struct FieldVec4B;

/** FieldLoader::load_options bits. */
enum
{
    LOAD_OPTION_START_AT_CAMERA = 0x4000,
    LOAD_OPTION_KEEP_STATE = 0x8000,
#ifdef SO3_FIELD_1070
    LOAD_OPTION_RESTORED = 0x40000
#else
    LOAD_OPTION_RESTORED = 0x4000000
#endif
};

/**
 * @brief Deactivate the object and release its batch entry.
 * @param object Object to deactivate.
 */
void deactivate_and_release(FieldStatusPanel* object);

/** Time-sliced worker thread owned by FieldLoader, with vtable D_153A80 in main data. */
class FieldLoaderThread : public ResidentTimeSlicedThread
{
public:
    virtual ~FieldLoaderThread();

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
class FieldMapGroundTest : public FieldLinkGround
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

    float sync_load_ticks;
    u32 map_image;
};

/** Ground height query the field loader answers for actors. */
class FieldGroundQuery
{
public:
    virtual float ground_height_at(const FieldVec4B* position, LibSecondPassTransform* object) = 0;
};

class FieldContextResourceLoader;
class FieldSceneResourceRequest;

/** Field resource loader with a position query and context callback. */
class FieldLoader : public FieldListObject, public FieldGroundQuery, public FieldCallback
{
public:
    FieldLoader();

    /** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
    virtual ~FieldLoader();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident release queue. */
    virtual void release();

    /** @brief Run the loader: preload the map behind the nearest map-exit shape, and fade the light colour. */
    virtual void update();

    /**
     * @brief Start the scene of a completed context loader and mark the request complete.
     * @param request Completed context resource loader.
     */
    virtual void on_notify(void* request);

    /**
     * @brief Copy or decode every block of a loaded archive into the buffers set aside for it, and hand the blocks over.
     * @param resource Loaded archive.
     * @param unused Unused.
     * @param flag Zero copies 'ATRC' blocks packed, to be decoded later.
     * @param flags Scene load flags passed on with each map.
     * @return One, or zero when a block could not be decoded.
     */
    virtual s32 install_archive_blocks(void* resource, u32 unused, u8 flag, u32 flags);

    /**
     * @brief Return the ground height under a position, snapping toward a model's attachment point when one is given.
     * @param position Point to test.
     * @param object Model whose attachment decides the search, or null.
     * @return The chosen height, or zero without a current object.
     */
    virtual float ground_height_at(const FieldVec4B* position, LibSecondPassTransform* object);

    /**
     * @brief Delete the loader's worker thread.
     */
    void delete_worker_thread();

    /**
     * @brief Test whether the map window only shows the cells the player has explored.
     * @return One when there is a map window and its map image shows only explored cells.
     */
    s32 map_window_shows_explored_cells();

    /**
     * @brief Load the base file record and store the result code.
     */
    void load_base_file();

    /**
     * @brief Load the map file record and store the result code.
     */
    void load_map_file();

    /**
     * @brief Load the auxiliary file record and store the result code.
     */
    void load_auxiliary_file();

    /**
     * @brief Replace the loader's packet batch with a new one drawing from an image file and register it for rendering.
     * @param buffer Image file to draw from, or null to keep the current batch.
     */
    void replace_packet_batch(void* buffer);

    /**
     * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
     * @param visible Nonzero shows the scene and clears the flag.
     */
    void set_scene_visible(s32 visible);

    /**
     * @brief Return the lowest ground height the current field object reports under a point.
     * @param position Point to test.
     * @return The lowest height, the point's own height when none is reported, or zero without a current object.
     */
    float lowest_ground_height(const FieldVec4A* position);

    /**
     * @brief Return the ground height nearest a point's height, falling back to the lowest one.
     * @param position Point to test.
     * @return The nearest height, the point's own height when none is reported, or zero without a current object.
     */
    float nearest_ground_height(const FieldVec4A* position);

    /**
     * @brief Find the lowest ground height under a point within one frame's step of the point's height.
     * @param position Point to test.
     * @param height Receives the height when one is found.
     * @return Nonzero when a height was found.
     */
    bool ground_height_within_step(const FieldVec4A* position, float* height);

    /**
     * @brief Add every listed 'MAA' resource to the current map object's animations, under its key.
     */
    void register_aam_resources();

    /**
     * @brief Allocate a buffer or block loader for every block of a loaded archive, in archive order.
     *
     * Blocks that are already listed, or that belong to another character, get an empty entry.
     * @param record Request that holds the archive.
     * @param first True for the first archive of a scene; its blocks are kept when the scene changes.
     * @return One, or zero when an allocation failed.
     */
    s32 allocate_block_loaders(FieldSceneResourceRequest* record, bool first);

    /**
     * @brief Read the loader's buffers through its record handler, then free the buffer table.
     * @param record Request whose buffer is read.
     * @param unused Second argument for install_archive_blocks.
     * @param flag Flag argument for install_archive_blocks.
     */
    void read_buffers(FieldSceneResourceRequest* record, u32 unused, u8 flag);

    /**
     * @brief Replace the loader's worker thread with a new one for a load mode and start it.
     * @param mode Load mode for the thread.
     */
    void restart_worker_thread(s8 mode);

    /**
     * @brief Allocate the loader's buffer table and read a record's buffers into it.
     * @param record Request to read, or null.
     * @param mode Load mode; zero selects the first read form.
     * @param sync Nonzero to return without starting the worker thread.
     * @return One when the record was read, otherwise zero.
     */
    s32 read_record_buffers(FieldSceneResourceRequest* record, s8 mode, s32 sync);

    /**
     * @brief Step the scene load: load each record in turn on the worker thread, build the scene objects, then restore the
     *        saved field state or start the scene fresh and hand control back.
     */
    void step_scene_load();

    /**
     * @brief Keep the context loader that already loads a resource with a policy, asking every other context loader to
     * stop, or start a new one.
     * @param resource_index Resource the context loader must load.
     * @param policy Auxiliary policy the context loader must use.
     * @return The kept or new context loader.
     */
    FieldContextResourceLoader* acquire_context_loader(s32 resource_index, u8 policy);

    /**
     * @brief Start loading a scene: reset or restore the field context's state for it, stop sounds, flush the release
     *        queues and record the request, start position and camera name.
     * @param request Context resource loader for the scene.
     * @param position Start position, or null for the player's.
     * @param name Camera name, or null for the default.
     * @param heading Start heading.
     */
    void start_scene(FieldContextResourceLoader* request, const FieldVec4A* position, const char* name, float heading);

    char camera_name[0x10];
    u8 unk2c[4];
    FieldVec4A start_position;
    FieldMapGroundTest ground;
    u8** buffers;
    float start_heading;
    float preload_pause_time;
    FieldLoaderThread* thread;
    // The older Field build (1070-00) keeps the id of its load stage watch here instead.
#ifdef SO3_FIELD_1070
    s32 debug_watch;
#else
    s32 load_frames;
#endif
    u8 is_loading : 1;
    u8 fades_in : 1;
    u8 request_complete : 1;
    u8 thread_active : 1;
    u8 unk60_4_7 : 4;
    u8 unk61[0xF];
    FieldVec4B light_scale;
    FieldVec4B base_light_scale;
    FieldVec4B light_scale_rate;
    FieldVec4B light_scale_target;
    FieldSemaphore semaphore;
    u32 map_index;
    float light_scale_time;
    u32 load_options;
    FieldSceneResourceLoader* resource_loader;
    s32 buffer_count;
    FieldListObject* map_objects[4];
    FieldObject* current_object;
    FieldMapWindow* map_window;
    u32 map_variant_row;
    u8* taken_script_data;
#ifndef SO3_FIELD_1070
    u8* taken_script_messages;
#endif
    u8 map_object_index;
    s8 map_object_count;
    s8 load_stage;
    u8 step_ground_kind;
    u8 step_sound_bank;
    u8 unkf5_0 : 1;
    u8 preload_paused : 1;
    u8 has_scripts : 1;
    u8 shapes_hold_objects : 1;
    u8 uses_scene_clear_color : 1;
    u8 map_ready : 1;
    u8 unkf5_6_7 : 2;
    u8 unkf6[0xA];
};

/**
 * Hold object appended after a scene load, with vtable D_153CB0 in main data: it waits, warms up the scene animation,
 * then fades in and restores the script's event flag.
 */
class FieldLoaderStart : public FieldListObject
{
public:
    FieldLoaderStart();

    virtual ~FieldLoaderStart();

    /**
     * @brief Report this object's default list kind.
     * @return Always 16.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void release();

    /** @brief Advance the object. */
    virtual void update();

    float delay;
    s32 warmup_frame;
    u8 saved_event_active : 1;
    u8 fade_in : 1;
    u8 warmup_done : 1;
    u8 unk1c_3_7 : 5;
};

#endif
