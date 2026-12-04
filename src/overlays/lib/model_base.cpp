#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"

struct LibFieldPointer634
{
    u8 unk00[0x634];
    void* unk634;
};
LibMatrix44Value func_004CF7C0(const LibMatrix44Value& left, const LibMatrix44Value& right);
void func_004D0260(LibImageRegistry* registry, LibRenderResource* resource);
s32 func_004D02E0(LibImageRegistry* registry, LibRenderResource* resource);

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

/**
 * @brief Hand the camera's view-projection matrix to the VU0 microprogram at 0x1F0.
 * @param camera Camera whose matrices are used.
 */
extern "C" void lib_load_camera_screen_matrix(const LibCamera* camera)
{
    LibMatrix44Value matrix = func_004CF7C0(camera->projection_matrix, camera->view_matrix);
    vu0_start_microprogram_1f0_vf5_vf8(&matrix);
}

/** @brief Initialize the transform subclass. */
LibClass172000::LibClass172000()
{
    unk65 = 1;
}

/** @brief Start at the origin. */
LibPositionTransform::LibPositionTransform()
{
    clear_vector(&translation);
    translation.w = 1.0f;
}

/**
 * @brief Find an indexed entry across the linked child channels.
 *
 * Only positive child counts consume part of the index.
 * @param index Entry index across the children; negative values reach the first nonempty child.
 * @return Entry pointer, or null when no child supplies the index.
 */
void* LibResourceBuffer::find_child_data(s32 index)
{
    if (children == 0)
    {
        return 0;
    }

    for (LibListSentinel* node = children->next; ; node = node->next)
    {
        if (children == node)
        {
            break;
        }

        LibRenderChannel* child = static_cast<LibRenderChannel*>(node);
        s32 count = child->get_entry_count();

        if (count > 0)
        {
            if (index < count)
            {
                return child->get_entry(index);
            }

            index -= count;
        }
    }

    return 0;
}

extern "C" LibImageRegistry* g_image_registry;

/** Header shared by a resource's part records: each one gives its own size. */
struct LibResourceRecord
{
    u8 unk00[4];
    s16 size;
};

/**
 * @brief Borrow data for a resource and register it with the image registry.
 * @param resource Resource to fill.
 * @param data Data the resource doesn't own.
 */
extern "C" void func_004D5A50(LibResourceBuffer* resource, void* data)
{
    resource->data = data;
    resource->external_data = 1;
    func_004D02E0(g_image_registry, resource);
    resource->registered = 1;
}

/**
 * @brief Return the record at a resource's second cursor and move that cursor to the next one.
 * @param resource Resource to read.
 * @return The record, or null at the end.
 */
extern "C" void* func_004D5A90(LibResourceBuffer* resource)
{
    LibResourceRecord* record = static_cast<LibResourceRecord*>(resource->unk10);

    if (record->size == 0)
    {
        return 0;
    }

    resource->unk10 = reinterpret_cast<u8*>(record) + record->size;
    return record;
}

/**
 * @brief Return the record at a resource's cursor and move the cursor to the next one.
 * @param resource Resource to read.
 * @return The record, or null at the end.
 */
extern "C" void* func_004D5AC0(LibResourceBuffer* resource)
{
    LibResourceRecord* record = static_cast<LibResourceRecord*>(resource->record_cursor);

    if (record->size == 0)
    {
        return 0;
    }

    resource->record_cursor = reinterpret_cast<u8*>(record) + record->size;
    return record;
}

/**
 * @brief Return the payload size from a resource's chunk header.
 * @param resource Resource to measure.
 * @return Size in bytes, or zero without storage.
 */
extern "C" u32 func_004D5AF0(LibResourceBuffer* resource)
{
    LibResourceChunkHeader* chunk;

    if (resource->external_data)
    {
        chunk = static_cast<LibResourceChunkHeader*>(resource->data);
    }
    else
    {
        chunk = resource->data != 0 ? reinterpret_cast<LibResourceChunkHeader*>(RESIDENT_ALIGN_RESOURCE(resource->data)) : 0;
    }

    if (chunk == 0)
    {
        return 0;
    }

    return chunk->payload_size;
}

/**
 * @brief Return a resource's own payload, after the chunk header.
 * @param resource Resource to read.
 * @return Payload pointer, or null without storage.
 */
extern "C" u8* func_004D5B50(LibResourceBuffer* resource)
{
    if (resource->external_data)
    {
        return resource->data != 0 ? static_cast<u8*>(resource->data) + sizeof(LibResourceChunkHeader) : 0;
    }

    return resource->data != 0 ? reinterpret_cast<u8*>(RESIDENT_ALIGN_RESOURCE(resource->data)) + sizeof(LibResourceChunkHeader) : 0;
}

/**
 * @brief Point a resource's second cursor at its first record, 0x70 bytes into its storage.
 * @param resource Resource to rewind.
 */
extern "C" void func_004D5BB0(LibResourceBuffer* resource)
{
    if (resource->external_data)
    {
        resource->unk10 = resource->data != 0 ? static_cast<u8*>(resource->data) + 0x70 : 0;
    }
    else
    {
        resource->unk10 = resource->data != 0 ? reinterpret_cast<u8*>(RESIDENT_ALIGN_RESOURCE(resource->data)) + 0x70 : 0;
    }
}

/**
 * @brief Point a resource's record cursor at its first part record.
 *
 * The records start 0x60 bytes into the payload, taken from the override when one is set.
 * @param resource Resource to rewind.
 */
extern "C" void func_004D5C10(LibResourceBuffer* resource)
{
    if (resource->payload_override != 0)
    {
        resource->record_cursor = static_cast<u8*>(resource->payload_override) + 0x60;
    }
    else if (resource->external_data)
    {
        resource->record_cursor = resource->data != 0 ? static_cast<u8*>(resource->data) + 0x70 : 0;
    }
    else
    {
        resource->record_cursor = resource->data != 0 ? reinterpret_cast<u8*>(RESIDENT_ALIGN_RESOURCE(resource->data)) + 0x70 : 0;
    }
}

/** @brief Unregister the resource from the resource manager if it is registered. */
void LibResourceBuffer::unregister()
{
    if (registered)
    {
        registered = 0;
        release_textures();
        func_004D0260(g_image_registry, this);
    }
}

/** @brief Unregister the resource and release owned data. */
LibResourceBuffer::~LibResourceBuffer()
{
    if (registered)
    {
        release_textures();
        func_004D0260(g_image_registry, this);
    }

    if (!external_data)
    {
        ::operator delete(data);
    }
}

/**
 * @brief Return the list of the model's render channels; the base has none.
 * @return Null.
 */
LibListReceiver* LibModelBase::get_render_channels()
{
    return 0;
}

/** @brief Flag the owning renderer's first pass for a mesh with bit 0 of unk54 set, then update the color model. */
void LibModelBase::update()
{
    if (resource != 0)
    {
        LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource));

        if (mesh->unk54 & 1)
        {
            static_cast<LibRenderer*>(owner)->unk4458->unk9c = 1;
        }
    }

    LibColorModel::update();
}

/**
 * @brief Read a mesh's render-data record count.
 * @param mesh Mesh header.
 * @return Number of records.
 */
static inline s32 mesh_record_count(const LibMeshHeader& mesh)
{
    return mesh.unk40;
}

/**
 * @brief Find the model's render-data record for an index and report its image's two keys, resolving an offset
 * record to a pointer on the way.
 * @param model Model whose mesh holds the records.
 * @param index Record index.
 * @param first_key Receives the image's first key.
 * @param second_key Receives the image's second key.
 */
extern "C" void func_004D5E10(LibModel* model, s32 index, u32* first_key, u32* second_key)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));

    if (mesh->unk38 == 0)
    {
        return;
    }

    if (mesh->unk08 == 0)
    {
        return;
    }

    LibRenderDataRecord* record = reinterpret_cast<LibRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + mesh->unk08);

    for (s32 i = 0; i < mesh_record_count(*mesh); i++)
    {
        s16 kind = record->storage_kind;

        if (record->index == index)
        {
            if (kind == RENDER_DATA_OFFSET)
            {
                kind = RENDER_DATA_RESOLVED;
                record->storage_kind = kind;
                record->data = reinterpret_cast<u8*>(record) + record->data_offset;
                record->resolved_data = record->data;
            }

            if (kind == RENDER_DATA_SHARED)
            {
                *first_key = record->key08;
                *second_key = record->key0c;
            }
            else if (kind == RENDER_DATA_INLINE)
            {
                LibImageDataHeader* image = reinterpret_cast<LibImageDataHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
                *first_key = image->first_key;
                *second_key = image->second_key;
            }
            else if (kind == RENDER_DATA_RESOLVED)
            {
                LibImageDataHeader* image = static_cast<LibImageDataHeader*>(record->resolved_data);
                *first_key = image->first_key;
                *second_key = image->second_key;
            }

            return;
        }

        record = reinterpret_cast<LibRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + record->next_offset);
    }
}

/**
 * @brief Return the size of a model's mesh payload: the size its header gives, or the chunk's payload size.
 * @param model Model to measure.
 * @return Size in bytes, or zero without a resource.
 */
extern "C" u32 func_004D5F50(LibModelBase* model)
{
    LibResourceBuffer* resource = model->resource;

    if (!resource)
    {
        return 0;
    }

    u32 size = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource))->unk38;

    if (size)
    {
        return size;
    }

    return func_004D5AF0(resource);
}

/**
 * @brief Swap the object's bits in the resident flag word for a mesh's, and note when the word changed.
 * @param object Object whose bits change.
 * @param mesh Mesh whose resident mask the object takes.
 */
static inline void lib_model_take_resident_mask(LibTransformOwner* object, const LibMeshHeader* mesh)
{
    u32 mask = mesh->resident_mask;
    u32 previous = D_001B65BC;
    D_001B65BC &= ~object->unk8c;
    object->unk8c = mask;
    D_001B65BC |= mask;

    if (previous != D_001B65BC)
    {
        D_001B65C0 = 1;
    }
}

/** @brief Go back to the resource's own payload. */
void LibModelBase::clear_payload()
{
    if (resource != 0)
    {
        resource->payload_override = 0;
    }
}

/**
 * @brief Switch to a payload override.
 * @param payload Payload to draw instead of the resource's own.
 * @param set Packet set the payload goes in; unused here.
 */
void LibModelBase::select_payload(void* payload, u8 set)
{
    if (resource != 0)
    {
        resource->payload_override = payload;
    }
}

/**
 * @brief Draw the resource with a payload override.
 * @param payload Payload to draw instead of the resource's own.
 * @param set Packet set the payload goes in; unused here.
 */
void LibModelBase::load_payload(void* payload, u8 set)
{
    if (resource != 0)
    {
        resource->payload_override = payload;
    }
}

/**
 * @brief Turn fogging on or off, in the resource's primitives too: the FGE bit of every flagged part's primitive
 *        tags, written through the uncached segment.
 * @param enabled Nonzero for fog.
 */
void LibModelBase::set_fog_enabled(u8 enabled)
{
    if (fog_enabled != enabled && resource != 0)
    {
        LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource));
        func_004D5C10(resource);
        s32 count = mesh->part_count;

        if (enabled)
        {
            for (s32 i = 0; i < count; i++)
            {
                LibMeshPartRecord* record = static_cast<LibMeshPartRecord*>(func_004D5AC0(resource));

                if (record->unk14 & 1)
                {
                    LibModelPart* part = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(&record->part) | EE_UNCACHED_ACCELERATED);
                    part->first_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                    part->second_tag_high |= GIF_TAG_HIGH_PRIM_FGE;

                    if (part->unk84)
                    {
                        part->third_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                        part->fourth_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                    }
                }
            }
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                LibMeshPartRecord* record = static_cast<LibMeshPartRecord*>(func_004D5AC0(resource));

                if (record->unk14 & 1)
                {
                    LibModelPart* part = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(&record->part) | EE_UNCACHED_ACCELERATED);
                    part->first_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                    part->second_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;

                    if (part->unk84)
                    {
                        part->third_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                        part->fourth_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                    }
                }
            }
        }

        fog_enabled = enabled;
        unk59d_0 = 1;
    }
}

extern "C" void* func_004D6230(void* receiver, u32 arg1, u32 arg2)
{
    LibFieldPointer634* object = (LibFieldPointer634*)receiver;
    return func_00448A10(object->unk634, arg1, arg2);
}

/** @brief Delete the resource when the model owns it, then forget it. */
void LibModelBase::release_resource()
{
    if (owns_resource)
    {
        delete resource;
    }

    resource = 0;
}

/**
 * @brief Borrow mesh data into the model's resource, give it the render channels and take its resident mask.
 * @param data Mesh data.
 * @return Always one.
 */
s32 LibModelBase::borrow_mesh(void* data)
{
    func_004D5A50(resource, data);
    resource->children = &get_render_channels()->sentinel;
    LibMeshHeader* header = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));

    if (header != 0)
    {
        lib_model_take_resident_mask(this, header);
    }

    return 1;
}

/**
 * @brief Draw a mesh resource the model doesn't own, and take its resident mask.
 * @param mesh Mesh resource.
 * @return Always one.
 */
s32 LibModelBase::set_resource(LibResourceBuffer* mesh)
{
    owns_resource = 0;
    resource = mesh;
    LibMeshHeader* header = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));

    if (header != 0)
    {
        lib_model_take_resident_mask(this, header);
    }

    return 1;
}

/**
 * @brief Own a draw buffer, give it the model's render channels and take its resident mask.
 * @param buffer Draw buffer to attach.
 * @return Always one.
 */
s32 LibModelBase::attach_draw_buffer(LibDrawBuffer* buffer)
{
    owns_resource = 1;
    resource = buffer;
    resource->children = &get_render_channels()->sentinel;
    LibMeshHeader* header = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));

    if (header != 0)
    {
        lib_model_take_resident_mask(this, header);
    }

    return 1;
}

/** @brief Release the resource when owned, then destroy the model. */
LibModelBase::~LibModelBase()
{
    if (resource)
    {
        if (owns_resource)
        {
            delete resource;
        }

        resource = 0;
    }
}

// TODO: The target unrolls the recursion eight calls deep and calls the node count getter's out-of-line copy (kept
// in text_0046AE20) at the last level, so the getter is inline in this unit and auto inlining runs at depth eight.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}
#pragma pop

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
