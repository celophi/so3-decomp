#include "include_asm.h"
#include "overlays/1070-00/ReadItemGraphicData.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/entry_table.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/resource_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/ReadPackingData.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/character.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/vector.h"

extern const char g_read_item_graphic_data_cpp_name[];
extern const char g_root_text_3[];
extern const char g_decomp_end_rigd_text[];
extern const char g_read_file_data_h_name[];

static const float FULL_TURN = 6.2831855f;
static const float TURN_STEP = 0.024543693f;

/** Handle of a kind-10 scene entry: a transform owner with an image model. */
class FieldSceneImageEntry : public LibTransformOwner
{
public:
    u8 unk90[0x354];
    LibImageModel* image;
};

/** Field list object that owns an allocation until the next update. */
class FieldDelayedAllocationRelease : public FieldListObject
{
public:
    /** @brief Start without an allocation. */
    FieldDelayedAllocationRelease()
    {
        allocation = 0;
    }

    virtual ~FieldDelayedAllocationRelease();

    /** @brief Detach the object, then delete it through its virtual handler. */
    virtual void update();

    void* allocation;
};

/**
 * @brief Make a transform rebuild its matrix.
 * @param transform Transform.
 */
static inline void mark_transform_dirty(LibTransform* transform)
{
    transform->transform_dirty = 1;
    transform->matrix_ready = 0;
    transform->matrix_changed = 0;
}

/**
 * @brief Move the camera around the model and aim it at an offset point.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void FieldItemGraphicLoader::orbit_camera(float distance, float pitch, float yaw, float side, float height)
{
    pitch *= -1.0f;
    height *= -1.0f;
    float forward_x = lib_cosine(yaw) * lib_cosine(pitch);
    float forward_y = lib_sine(pitch);
    float forward_z = lib_sine(yaw) * lib_cosine(pitch);
    float lift = height * lib_sine(pitch);
    float offset_y = height * lib_cosine(pitch);
    float reach = side + lift;
    float offset_x = reach * lib_sine(yaw);
    float offset_z = reach * -lib_cosine(yaw);
    LibVector4 position;
    position.x = offset_x + (model_position.x + forward_x * distance);
    position.y = offset_y + (model_position.y + forward_y * distance);
    position.z = offset_z + (model_position.z + forward_z * distance);
    look_at->set_translation(offset_x, offset_y, offset_z);
    mark_transform_dirty(look_at);
    camera->set_translation_vector(&position);
}

/** @brief Move on to the next request that isn't loaded once the current read finishes. */
void FieldItemGraphicLoader::advance_requests()
{
    if (!static_cast<const FieldItemGraphicLoader*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        while (current_request < request_count)
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_ITEM_GRAPHIC_LOADED;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }
}

/** @brief Destroy the model and queue the loader for release. */
void FieldItemGraphicLoader::release()
{
    if (animation)
    {
        animation->destroy();
        animation = 0;
    }

    if (scene)
    {
        scene->destroy();
        scene = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Free the decoded blocks and destroy the display objects. */
FieldItemGraphicLoader::~FieldItemGraphicLoader()
{
    for (s32 i = 0; i < FIELD_ITEM_GRAPHIC_BLOCK_COUNT; i++)
    {
        delete block_data[i];
        block_data[i] = 0;
    }

    if (camera)
    {
        camera->destroy();
        camera = 0;
    }

    if (look_at)
    {
        look_at->destroy();
        look_at = 0;
    }

    if (display_list)
    {
        display_list->destroy();
        display_list = 0;
    }

    if (lights)
    {
        lights->destroy();
        lights = 0;
    }
}

/**
 * @brief Replace the requests with fresh ones.
 * @param count Number of requests.
 */
inline void FieldItemGraphicLoader::allocate_requests(s32 count)
{
    if (requests != 0)
    {
        delete[] requests;
    }

    requests = ::new FieldSceneResourceRequest[count];

    if (!requests)
    {
        debug_report_error(209, g_read_file_data_h_name, 0xA119, 0, 0, 0, 0);
        return;
    }

    request_capacity = count;
}

/**
 * @brief Set the light list's ambient colour to a grey.
 * @param list Light list.
 * @param level Level for all three channels.
 */
static inline void set_ambient_grey(LibLightList* list, float level)
{
    list->ambient.x = level;
    list->ambient.y = level;
    list->ambient.z = level;
}

#pragma push
#pragma inline_depth(8)
/** @brief Create the display list, lights and camera the model is shown with. */
FieldItemGraphicLoader::FieldItemGraphicLoader()
{
    block_data[0] = 0;
    block_data[1] = 0;
    display_list = 0;
    camera = 0;
    look_at = 0;
    scene = 0;
    animation = 0;
    cancelled = 1;
    hidden = 0;
    hidden_changed = 0;
    item_pending = 0;
    rotation = 0.0f;
    start_delay = 0.0f;
    block_index = 0;
    item_code = -1;
    resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    model_position = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    allocate_requests(1);
    display_list = new (248, g_read_item_graphic_data_cpp_name) LibUpdateListObject;
    g_update_list->append_node(static_cast<LibListObject*>(display_list), -1);
    lights = new (250, g_read_item_graphic_data_cpp_name) LibLightList;
    set_ambient_grey(lights, 1.0f);
    lights->manager = reinterpret_cast<LibDisplayManager*>(display_list);
    camera = new (254, g_read_item_graphic_data_cpp_name) LibCamera(g_display);
    look_at = new (255, g_read_item_graphic_data_cpp_name) LibTransform;
    camera->look_at_target = look_at;
    camera->set_translation_vector(reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, -100.0f, 450.0f, 1.0f)));
    camera->roll_angle = 0.0f;
    look_at->set_translation_vector(reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
    s32 half_height = g_display->display_area.height / 2;
    s32 half_width = g_display->display_area.width / 2;
    LibCamera* camera = this->camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 1.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 16777210.0f;
    camera->screen_max.w = 1.0f;
    this->camera->set_depth_range(15167210, 16767210);
    this->camera->horizontal_fov = 0.76794493f;
    this->camera->near_from_projection = 1;
    this->camera->set_centre(2048.0f, 2048.0f);
    this->camera->width_scale = 1.0f;
    this->camera->centre_depth_scale = 0.5f;
    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

    if (settings->widescreen)
    {
        this->camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                                    (float)g_display->display_area.width)) /
                                     1.3333334f;
    }
    else
    {
        this->camera->pixel_aspect =
            1.3333334f * (1.0714285f * (float)g_display->display_area.height) / (float)g_display->display_area.width;
    }

    display_list->append_node(this->camera, -1);
    display_list->current_display = this->camera;
}
#pragma pop

/**
 * @brief Drop the shown model and pick the next item.
 * @param code Item code, or a negative number for none.
 */
void FieldItemGraphicLoader::select_item(s32 code)
{
    for (s32 i = 0; i < FIELD_ITEM_GRAPHIC_BLOCK_COUNT; i++)
    {
        FieldDelayedAllocationRelease* release = new (211, g_read_item_graphic_data_cpp_name) FieldDelayedAllocationRelease;

        if (release)
        {
            release->allocation = block_data[i];
            g_update_list->append_node(release, -1);
        }
        else
        {
            resident_queue_allocation_release(g_resident_release_queues, block_data[i]);
        }

        block_data[i] = 0;
    }

    if (scene)
    {
        scene->destroy();
        scene = 0;
    }

    if (animation)
    {
        animation->destroy();
        animation = 0;
    }

    root = 0;
    poll_request_release();
    cancelled = 1;
    item_code = code;
    block_index = 0;

    if (code >= 0)
    {
        item_pending = 1;
    }
}

/**
 * @brief Test whether a number is an item code.
 * @param code Number to test.
 * @return True for a valid item code.
 */
static inline bool is_item_code(u16 code)
{
    return code > 0 && code <= ITEM_TYPE_COUNT;
}

/**
 * @brief Get an item type's record.
 * @param state Game state.
 * @param code One-based item code.
 * @return The record, or null for an invalid code.
 */
static inline ItemCreationCategoryRecord* item_type_record(LibGameState* state, u16 code)
{
    if (is_item_code(code))
    {
        return &state->item_types[code - 1];
    }

    return 0;
}

/**
 * @brief Find the block the loader is at in the item's file.
 * @param loader Loader.
 * @param source File.
 * @return The block, or null when the file has no more.
 */
static inline ResidentResourceHeader* find_item_block(const FieldItemGraphicLoader* loader, ResidentResourceHeader* source)
{
    s32 index = loader->block_index;
    return index < FIELD_ITEM_GRAPHIC_BLOCK_COUNT ? resident_find_resource_block(g_resident_resource_decoder, source, index) : 0;
}

/**
 * @brief Load, decode, build and turn the item's model.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldItemGraphicLoader::update_requests(s32 must_wait)
{
    if (cancelled)
    {
        must_wait = 1;
    }

    if (start_delay > 0.0f && request_state == FIELD_REQUEST_IDLE)
    {
        start_delay -= g_frame_ticks;
        return;
    }

    switch (request_state)
    {
    case FIELD_ITEM_GRAPHIC_PAUSED:
        if (must_wait == 1)
        {
            break;
        }
    case FIELD_ITEM_GRAPHIC_LOADED:
        if (!must_wait)
        {
            request_state = FIELD_ITEM_GRAPHIC_DECODE_NEXT;
        }
        else
        {
            request_state = FIELD_ITEM_GRAPHIC_PAUSED;
            break;
        }
    case FIELD_ITEM_GRAPHIC_DECODE_NEXT:
    {
        u8* source = reinterpret_cast<u8*>(requests->buffer_address());
        FlushCache(0);
        s32 index = block_index;

        if (lib_largest_free_block() < 0x100000)
        {
            field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
        }

        void* heap = resident_exchange_allocation_heap(0);
        u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), index, 1);
        resident_exchange_allocation_heap(heap);
        block_data[block_index] = buffer;

        if (!block_data[block_index])
        {
            return;
        }

        if (!resident_start_stream_decode(g_resident_resource_decoder, &decode_stream, reinterpret_cast<ResidentResourceHeader*>(source),
                                          (u8*)RESIDENT_ALIGN_RESOURCE(block_data[block_index]), block_index))
        {
            debug_report_error(45, g_read_item_graphic_data_cpp_name, 0xA087, requests->file_key, 0, 0, 0);
            return;
        }

        request_state = FIELD_ITEM_GRAPHIC_DECODING;
    }
    case FIELD_ITEM_GRAPHIC_DECODING:
        if (!resident_continue_stream_decode(g_resident_resource_decoder, &decode_stream, stream_decode_budget(g_field_context_ref)))
        {
            break;
        }

        switch (block_index)
        {
        case 0:
            if (scene)
            {
                scene->destroy();
                scene = 0;
            }

            scene = new (61, g_read_item_graphic_data_cpp_name) LibScene;
            lib_scene_use_data(scene, (u8*)RESIDENT_ALIGN_RESOURCE(block_data[0]));

            if (!lib_scene_build_objects(scene, g_display, g_update_list, lights, reinterpret_cast<LibDisplayManager*>(display_list),
                                         static_cast<LibRenderer*>(g_renderer), 1))
            {
                request_state = FIELD_REQUEST_COMPLETE;
                return;
            }

            scene->skip_static_model_updates(1);
            root = static_cast<LibTransformOwner*>(lib_find_transform_entry(scene, g_root_text_3));

            if (root)
            {
                FieldVec4A position(1000000.0f);
                root->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }

            {
                LibScene* scene = this->scene;
                s32 count = scene->header->count;

                for (s32 i = 0; i < count; i++)
                {
                    LibManagedEntry* entry = &scene->entries[i];

                    if (entry->holds_model_entry)
                    {
                        continue;
                    }

                    if (entry->metadata->kind == 1)
                    {
                        static_cast<LibTransformOwner*>(entry->handle)->display_manager = reinterpret_cast<LibDisplayManager*>(display_list);
                    }
                    else if (entry->metadata->kind == 10)
                    {
                        FieldSceneImageEntry* handle = static_cast<FieldSceneImageEntry*>(entry->handle);

                        if (handle && handle->image)
                        {
                            handle->image->display_manager = reinterpret_cast<LibDisplayManager*>(display_list);
                        }
                    }
                }
            }

            if (resident_find_resource_block(g_resident_resource_decoder, requests->resource_header(), 1))
            {
                request_state = FIELD_ITEM_GRAPHIC_DECODE_NEXT;
            }
            else
            {
                request_state = FIELD_REQUEST_COMPLETE;
            }

            break;
        case 1:
            if (animation)
            {
                animation->destroy();
                animation = 0;
            }

            animation = new (108, g_read_item_graphic_data_cpp_name) LibAnimation;

            if (animation)
            {
                animation->set_resource((void*)RESIDENT_ALIGN_RESOURCE(block_data[1]));
                lib_animation_bind_channels(animation, scene, 0);
            }

            break;
        }

        block_index++;

        if (!find_item_block(this, requests->resource_header()))
        {
            request_state = FIELD_REQUEST_COMPLETE;

            if (root)
            {
                FieldVec4A position(0.0f);
                root->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            }

            printf(g_decomp_end_rigd_text);
        }

        break;
    case FIELD_REQUEST_IDLE:
        if (item_pending)
        {
            if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
            {
                return;
            }

            requests->kind = FIELD_ITEM_GRAPHIC_REQUEST_KIND;
            ItemCreationCategoryRecord* record = item_type_record(g_game_state, item_code);

            if (record)
            {
                requests->file_key = g_item_catalog[record->catalog_index].model_index + FIELD_FIRST_ITEM_MODEL_FILE;
                s32 file_key = requests->file_key;

                if (file_key < FIELD_FIRST_ITEM_MODEL_FILE || file_key > FIELD_LAST_ITEM_MODEL_FILE)
                {
                    debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_ITEM_MODEL_OUT_OF_RANGE, item_code, file_key);
                    return;
                }

                requests->set_capacity(resident_get_resource_size(g_resource_archive, file_key));
                cancelled = 0;
            }

            item_pending = 0;
        }
        else if (item_code < 0)
        {
            return;
        }

        break;
    }

    FieldSceneResourceLoader::update_requests(must_wait);

    if (hidden_changed && scene)
    {
        lib_scene_set_hidden(scene, hidden);
        hidden_changed = 0;
    }

    if (scene && root)
    {
        FieldVec4A position(0.0f);
        root->set_translation_vector(reinterpret_cast<LibVector4*>(&position));

        if (animation)
        {
            animation_frame += g_frame_ticks;

            if (animation_frame > animation->length)
            {
                animation_frame = 0.0f;
            }

            lib_animation_apply_frame(animation, animation_frame, 0);
        }

        rotation += TURN_STEP;

        if (rotation >= FULL_TURN)
        {
            rotation -= FULL_TURN;
        }

        LibSystemSettings* settings =
            (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
        u8 widescreen = settings->widescreen;
        float height = widescreen ? 52.0f : 64.0f;
        orbit_camera(widescreen ? 575.0f : 490.0f, 0.0f, rotation, 96.0f, height);
    }
}
