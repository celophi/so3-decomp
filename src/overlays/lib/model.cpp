#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/skin_vu0.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
#include "main/resident_data.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "ee.h"
#include "clamp.h"
#include "gs.h"
#include "vu0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/morph_vu0.h"
#include "overlays/lib/bounding_sphere_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "main/object_list.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/particle_step_vu0.h"

/** ABE as it sits in the upper word of a GIF tag's first doubleword. */
#define GIF_TAG_HIGH_PRIM_ABE ((u32)(GIF_TAG_PRIM(GS_PRIM_ABE) >> 32))

/**
 * @brief Return a part record through the uncached accelerated segment.
 * @param parts Part table.
 * @param index Part index.
 * @return The part.
 */
static inline LibModelPart* lib_model_uncached_part(void* parts, s32 index)
{
    return reinterpret_cast<LibModelPart*>(
        reinterpret_cast<u32>(static_cast<u8*>(parts) + index * LIB_MODEL_PART_SIZE) | EE_UNCACHED_ACCELERATED);
}

#define LIB_MODEL_UNSCALED_MIN 0.999f
#define LIB_MODEL_UNSCALED_MAX 1.001f

#define LIB_MODEL_PACKET_HEADER_SIZE 0x40
#define LIB_MODEL_PACKET_FIXED_QWORDS 19
#define LIB_MODEL_PART_QWORDS 5
#define LIB_MODEL_BASE_FIXED_QWORDS 32
#define LIB_MODEL_BASE_QWORDS_PER_ITEM 10
#define LIB_MODEL_EXTRA_BLOCK_QWORDS 9
#define LIB_MODEL_TABLE_HEADER_QWORDS 8

/** Heap model packets come from when set; otherwise they're malloc'd. */
extern "C" void* D_001B659C;

/**
 * @brief Fill the model's part table from its mesh.
 * @param model Model whose parts table to fill.
 */
extern "C" void func_004A7C20(LibModel* model);

float func_004A22B0(void* object)
{
    return 1.0f;
}

/**
 * @brief Set bit 0 of the model's object kind, unless its mesh has flag 0x1 or 0x2, it's a clone, or it follows
 *        or faces the camera or has draw flag 0x20.
 * @param model Model.
 */
extern "C" void func_004A22C0(LibModelBase* model)
{
    if (model->resource)
    {
        u16 flags = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource))->unk54;

        if (flags & 0x1)
        {
            return;
        }

        if (flags & 0x2)
        {
            return;
        }
    }

    if (model->original)
    {
        return;
    }

    u16 draw_flags = model->draw_flags;

    if (draw_flags & LIB_DRAW_FLAG_0020)
    {
        return;
    }

    if (draw_flags & LIB_DRAW_FOLLOW_CAMERA)
    {
        return;
    }

    if (draw_flags & (LIB_DRAW_FACE_CAMERA_X | LIB_DRAW_FACE_CAMERA_Y | LIB_DRAW_FACE_CAMERA_Z))
    {
        return;
    }

    model->object_kind |= 1;
}

/**
 * @brief Clear the first of a part record's four marker slots that holds 0x2E, through the uncached segment.
 * @param record Part record.
 */
static inline void lib_clear_part_marker(void* record)
{
    LibMeshPartRecord* uncached = reinterpret_cast<LibMeshPartRecord*>(reinterpret_cast<u32>(record) | UNCACHED_SEGMENT);

    for (s32 i = 0; i < 4; i++)
    {
        if (uncached->unk2c[i] == 0x2E)
        {
            uncached->unk2c[i] = 0;
            break;
        }
    }
}

/**
 * @brief Clear the 0x2E part markers of a model flagged for it, in every payload it draws, and reset its state.
 * @param object Model.
 */
void func_004A2370(void* object)
{
    LibModel* model = static_cast<LibModel*>(object);

    if (!model->unk797_7)
    {
        return;
    }

    if (model->uses_payload_override && !model->children.has_payload())
    {
        return;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));

    if (mesh->unk56 < 4)
    {
        s32 count = mesh->part_count;

        if (model->unk768 != 0)
        {
            void*** table = reinterpret_cast<void***>(static_cast<u8*>(model->unk768) + count * 12);

            for (s32 i = 0; i < count; i++)
            {
                lib_clear_part_marker(*table[i]);
            }
        }

        if (model->uses_payload_override)
        {
            func_004D5BB0(model->resource);

            for (s32 i = 0; i < count; i++)
            {
                lib_clear_part_marker(func_004D5A90(model->resource));
            }

            s32 set = model->children.select_payload_set(0);
            func_004D5C10(model->resource);

            for (s32 i = 0; i < count; i++)
            {
                lib_clear_part_marker(func_004D5AC0(model->resource));
            }

            reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 &= ~2;

            if (model->children.select_payload_set(1) >= 0)
            {
                func_004D5C10(model->resource);

                for (s32 i = 0; i < count; i++)
                {
                    lib_clear_part_marker(func_004D5AC0(model->resource));
                }

                reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 &= ~2;
            }

            model->children.select_payload_set(set);
        }
        else
        {
            func_004D5C10(model->resource);

            for (s32 i = 0; i < count; i++)
            {
                lib_clear_part_marker(func_004D5AC0(model->resource));
            }
        }

        model->resource->unk01 |= 1;
        model->unk780 = 0;
        reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource))->unk54 &= ~2;
        model->unk797_7 = 0;
        model->unk796 = 0;
        model->unk59d_0 = 1;
        model->object_kind &= ~1;
    }
}

/**
 * @brief Test whether any part of the mesh blends with an ALPHA setting weighted by destination alpha.
 *
 * As I read them, 0x54, 0x58 and 0x52 are ALPHA register values with C = Ad: plain, additive and subtractive
 * blending.
 * @return Nonzero when one does.
 */
s32 LibModel::func_004A2870()
{
    if (resource == 0)
    {
        return 0;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));
    s32 count = mesh->part_count;
    func_004D5C10(resource);

    for (s32 index = 0; index < count; index++)
    {
        LibMeshPartRecord* record =
            reinterpret_cast<LibMeshPartRecord*>(reinterpret_cast<u32>(func_004D5AC0(resource)) | UNCACHED_SEGMENT);

        if (record->unk14 & 1)
        {
            LibModelPart* part = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(&record->part) | UNCACHED_SEGMENT);

            if (part->unk20 == 0x54 || part->unk20 == 0x58 || part->unk20 == 0x52)
            {
                return 1;
            }

            if (part->unk9c != 0 && (part->unk90 == 0x54 || part->unk90 == 0x58 || part->unk90 == 0x52))
            {
                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Write 0x2E into the first empty one of a part record's four marker slots, through the uncached segment.
 * @param record Part record.
 */
static inline void lib_set_part_marker(void* record)
{
    LibMeshPartRecord* uncached = reinterpret_cast<LibMeshPartRecord*>(reinterpret_cast<u32>(record) | UNCACHED_SEGMENT);

    for (s32 i = 0; i < 4; i++)
    {
        if (uncached->unk2c[i] == 0)
        {
            uncached->unk2c[i] = 0x2E;
            break;
        }
    }
}

/**
 * @brief Write the 0x2E part markers of a model that doesn't have them yet, in every payload it draws, and flag it.
 * @param object Model.
 * @return One when the markers were written, zero when the model was skipped.
 */
s32 func_004A29D0(void* object)
{
    LibModel* model = static_cast<LibModel*>(object);

    if (model->unk797_7)
    {
        return 0;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));

    if (mesh->unk54 & 2)
    {
        return 0;
    }

    if (mesh->unk56 >= 4)
    {
        return 0;
    }

    if (model->uses_payload_override && !model->children.has_payload())
    {
        return 0;
    }

    s32 count = mesh->part_count;

    if (model->unk768 != 0)
    {
        void*** table = reinterpret_cast<void***>(static_cast<u8*>(model->unk768) + count * 12);

        for (s32 i = 0; i < count; i++)
        {
            lib_set_part_marker(*table[i]);
        }
    }

    if (model->uses_payload_override)
    {
        func_004D5BB0(model->resource);

        for (s32 i = 0; i < count; i++)
        {
            lib_set_part_marker(func_004D5A90(model->resource));
        }

        s32 set = model->children.select_payload_set(0);
        func_004D5C10(model->resource);

        for (s32 i = 0; i < count; i++)
        {
            lib_set_part_marker(func_004D5AC0(model->resource));
        }

        reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 |= 2;

        if (model->children.select_payload_set(1) >= 0)
        {
            func_004D5C10(model->resource);

            for (s32 i = 0; i < count; i++)
            {
                lib_set_part_marker(func_004D5AC0(model->resource));
            }

            reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 |= 2;
        }

        model->children.select_payload_set(set);
    }
    else
    {
        func_004D5C10(model->resource);

        for (s32 i = 0; i < count; i++)
        {
            lib_set_part_marker(func_004D5AC0(model->resource));
        }
    }

    reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource))->unk54 |= 2;
    model->unk797_7 = 1;
    model->unk780 = 0;
    model->unk796 = 0;
    model->unk59d_0 = 1;
    model->object_kind &= ~1;
    return 1;
}

/**
 * @brief Queue the uploads of a resident image object's texture and palette when the model has marked them dirty.
 * @param model Model whose upload flags and transfer packets are used.
 * @param source Resident image object; shared images are skipped.
 * @param cursor DMA chain position to write REF tags at.
 * @return The cursor after the written tags.
 */
extern "C" u64* func_004A2EF0(LibModel* model, ResidentImageObject* source, u64* cursor)
{
    if (source->shared_image)
    {
        return cursor;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(model->payload);
    ResidentRenderDataRecord* binding = static_cast<ResidentRenderDataRecord*>(source->get_record());
    s32 index = mesh->unk40;
    LibImageHeader* image = reinterpret_cast<LibImageHeader*>(binding->data);

    if (model->unk728[index] & 1)
    {
        model->unk728[index] &= ~1;
        s32 offset = (index * 2 + 1) * sizeof(LibTextureUpload);
        LibImageInfo* info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(image) + image->image_offset);
        LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(image) + info->pixel_offset);
        LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(
            reinterpret_cast<u32>(reinterpret_cast<u8*>(model->texture_uploads) + offset) | EE_UNCACHED_ACCELERATED);

        if (!(model->unk728[index] & 2))
        {
            unsigned __int128 bitbltbuf;
            unsigned __int128 trxreg;
            unsigned __int128 image_tag;
            u64 unk68;

            bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
            trxreg = *(unsigned __int128*)&packet->trxreg;
            unk68 = *(u64*)&packet->unk64[4];
            image_tag = *(unsigned __int128*)&packet->unk64[0xC];
            *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
            *(unsigned __int128*)&upload->trxreg = trxreg;
            *(u64*)&upload->unk64[4] = unk68;
            *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
            model->unk728[index] |= 2;
        }

        upload->bitbltbuf.data = binding->unk10[0];
        s32 quadwords = (s32)(info->data_size + 15) / 16;
        cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, reinterpret_cast<u8*>(model->texture_uploads) + offset);
        cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
        cursor += 4;
    }

    if (model->unk728[index] & 4)
    {
        model->unk728[index] &= ~4;
        LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(image) + image->palette_offset);
        s32 offset = (index * 2 + 2) * sizeof(LibTextureUpload);
        LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(
            reinterpret_cast<u32>(reinterpret_cast<u8*>(model->texture_uploads) + offset) | EE_UNCACHED_ACCELERATED);

        if (!(model->unk728[index] & 8))
        {
            unsigned __int128 bitbltbuf;
            unsigned __int128 trxreg;
            unsigned __int128 image_tag;
            u64 unk68;

            bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
            trxreg = *(unsigned __int128*)&packet->trxreg;
            unk68 = *(u64*)&packet->unk64[4];
            image_tag = *(unsigned __int128*)&packet->unk64[0xC];
            *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
            *(unsigned __int128*)&upload->trxreg = trxreg;
            *(u64*)&upload->unk64[4] = unk68;
            *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
            model->unk728[index] |= 8;
        }

        upload->bitbltbuf.data = binding->unk10[1];
        s32 quadwords = (image->palette_size + 15) / 16;
        cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, reinterpret_cast<u8*>(model->texture_uploads) + offset);
        cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
        cursor += 4;
    }

    return cursor;
}

/**
 * @brief Bind a resident image object's texture to the model: claim a shared image slot or load the image and its
 *        palette into the texture cache, then point the draw packet at slot 0x1F's texture.
 * @param model Model whose draw packet and upload flags are updated.
 * @param source Resident image object holding the image record or shared image number.
 * @return One when the texture cache has no room yet, otherwise zero.
 */
extern "C" s32 func_004A3140(LibModel* model, ResidentImageObject* source)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(model->payload);
    ResidentRenderDataRecord* record = static_cast<ResidentRenderDataRecord*>(source->get_record());
    u32 shared = source->shared_image;

    if (record != 0 || shared != 0)
    {
        if (source->animated && source->channel != 0)
        {
            reinterpret_cast<LibRenderChannel*>(source->channel)->update();
        }

        if (shared)
        {
            g_texture_cache->find_texture(0, LIB_TEXTURE_TAG_MLPS, (u8)shared, 0x1F, 0, 0, 0);
            u32 bit = 1 << ((u8)shared - 1);
            u32 stale = *reinterpret_cast<u32*>(model->unk784) & ~bit;

            if (stale)
            {
                *reinterpret_cast<u32*>(model->unk784) = ~stale;
                u32 previous = D_001B65BC;
                model->unk8c &= ~stale;
                D_001B65BC &= ~stale;

                if (previous != D_001B65BC)
                {
                    D_001B65C0 = 1;
                }
            }

            if (!(bit & model->unk8c))
            {
                *reinterpret_cast<u32*>(model->unk784) |= bit;
                u32 previous = D_001B65BC;
                model->unk8c |= bit;
                D_001B65BC |= bit;

                if (previous != D_001B65BC)
                {
                    D_001B65C0 = 1;
                }
            }
        }
        else
        {
            s32 index = mesh->unk40;
            LibImageHeader* image = reinterpret_cast<LibImageHeader*>(record->data);
            LibImageInfo* info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(image) + image->image_offset);
            u32 address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(info), *reinterpret_cast<u32*>(image->name),
                                                        image->id, 0x1F, image->flags, 0, reinterpret_cast<LibTextureUser*>(record));

            if (address != 0)
            {
                if (address == 1)
                {
                    return 1;
                }

                u64 bitbltbuf = *reinterpret_cast<u64*>(reinterpret_cast<u8*>(image) + info->pixel_offset + 0x20);
                record->unk10[0] = (bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)address >> 6) << 32);
                model->unk728[index] |= 1;
                model->unk728[index] &= ~2;
            }

            if (image->unk02)
            {
                u8* palette = reinterpret_cast<u8*>(image) + image->palette_offset;
                u32 clut = g_texture_cache->func_004A6EA0(image, 0x1F, 0);

                if (clut != 0)
                {
                    record->unk10[1] = (*reinterpret_cast<u64*>(palette + 0x20) & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32);
                    model->unk728[index] |= 4;
                    model->unk728[index] &= ~8;
                }
            }
        }

        LibModelPacket* packet = reinterpret_cast<LibModelPacket*>(reinterpret_cast<u32>(&model->draw_packet) | EE_UNCACHED_ACCELERATED);
        func_004D5C10(model->resource);
        u8* part = static_cast<u8*>(func_004D5AC0(model->resource)) + 0x40;
        u32* uncached = reinterpret_cast<u32*>(reinterpret_cast<u32>(part) | UNCACHED_SEGMENT);
        *reinterpret_cast<u32*>(&packet->unkf4[0x1C]) = D_004ED320[source->unk2be];
        *reinterpret_cast<u32*>(&packet->unkf4[0x20]) = uncached[0x64 / 4] | 0x80000 | (source->unk2be ? 0x200000 : 0);
        *reinterpret_cast<float*>(&packet->unk250[0xC]) = source->unk21c;
        u64 tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[0x1F]].tex0 | (4ULL << 32);

        switch ((s32)((g_texture_cache->entries[g_texture_cache->slot_entries[0x1F]].tex0 >> 20) & 0x3F))
        {
        case GS_PSMT4:
            *reinterpret_cast<u64*>(&packet->unk290[0x10]) = tex0 | (g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0x1F]].tex0 | (u64)source->unk2c1 << 56);
            *reinterpret_cast<u64*>(&packet->unk290[0]) = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0x1F]].tex0 | 0x4000000621300000ULL;
            break;
        case GS_PSMT8:
            *reinterpret_cast<u64*>(&packet->unk290[0x10]) = tex0 | g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0x1F]].tex0;
            *reinterpret_cast<u64*>(&packet->unk290[0]) = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[0x1F]].tex0 | 0x4000000621300000ULL;
            break;
        default:
            *reinterpret_cast<u64*>(&packet->unk290[0]) = tex0;
            *reinterpret_cast<u64*>(&packet->unk290[0x10]) = tex0;
            break;
        }
    }

    return 0;
}

/**
 * @brief Turn fogging on or off, in the model's part packets too.
 * @param enabled Nonzero for fog.
 */
void LibModel::set_fog_enabled(u8 enabled)
{
    if (fog_enabled != enabled && parts != 0 && resource != 0)
    {
        u8* mesh = lib_resource_payload(resource);
        s32 count = *reinterpret_cast<s32*>(mesh + reinterpret_cast<LibMeshHeader*>(mesh)->unk38);

        if (enabled)
        {
            for (s32 index = 0; index < count; index++)
            {
                LibModelPart* part = lib_model_uncached_part(parts, index);
                part->first_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                part->second_tag_high |= GIF_TAG_HIGH_PRIM_FGE;

                if (part->unk84 != 0)
                {
                    part->third_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                    part->fourth_tag_high |= GIF_TAG_HIGH_PRIM_FGE;
                }
            }
        }
        else
        {
            for (s32 index = 0; index < count; index++)
            {
                LibModelPart* part = lib_model_uncached_part(parts, index);
                part->first_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                part->second_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;

                if (part->unk84 != 0)
                {
                    part->third_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                    part->fourth_tag_high &= ~GIF_TAG_HIGH_PRIM_FGE;
                }
            }
        }
    }

    LibModelBase::set_fog_enabled(enabled);
}

/**
 * @brief Make a copy of the model built from this one and linked to it.
 * @return The copy, or null when it couldn't be built.
 */
LibTransformOwner* LibModel::clone()
{
    LibModel* copy = new (0) LibModel;

    if (copy == 0)
    {
        return 0;
    }

    if (!copy->build_from(0, this))
    {
        delete copy;
        return 0;
    }

    add_clone(copy);
    lib_object_set_list_kind(this, LIB_LIST_KIND_LATE_MODEL);
    return copy;
}

/**
 * @brief Add draw flags and move the model to the late list.
 * @param model Model to update.
 * @param flags Flags to add.
 */
static inline void lib_model_add_draw_flags(LibTransformOwner* model, u16 flags)
{
    model->draw_flags |= flags;
    lib_object_set_list_kind(model, LIB_LIST_KIND_LATE_MODEL);
}

/**
 * @brief Build this model from another model.
 * @param links Display list the model draws through, or null.
 * @param source Model to copy.
 * @return Nonzero on success.
 */
s32 LibModel::build_from(LibUpdateList* links, LibModel* source)
{
    u8 listed;
    LibClass177A20* list = &source->children;
    listed = list->has_listed_entry();

    if (listed && !list->has_payload())
    {
        return 0;
    }

    set_resource(source->resource);
    unk638 = source->unk638;

    if (links != 0)
    {
        links->append_node(this, LibUpdateList::DEFAULT_NODE_KIND);

        if (source->draw_flags & LIB_DRAW_FOLLOW_CAMERA)
        {
            lib_model_add_draw_flags(this, LIB_DRAW_FOLLOW_CAMERA);
        }

        if (source->draw_flags & LIB_DRAW_FACE_CAMERA_X)
        {
            lib_model_add_draw_flags(this, LIB_DRAW_FACE_CAMERA_X);
        }

        if (source->draw_flags & LIB_DRAW_FACE_CAMERA_Y)
        {
            lib_model_add_draw_flags(this, LIB_DRAW_FACE_CAMERA_Y);
        }

        if (source->draw_flags & LIB_DRAW_FACE_CAMERA_Z)
        {
            lib_model_add_draw_flags(this, LIB_DRAW_FACE_CAMERA_Z);
        }
    }

    unk797_5 = source->unk797_5;
    LibColorModel::copy_color_state(source);

    if (static_cast<s32>(list->node_count) > 0 && listed)
    {
        build_packets();

        if (packet != 0)
        {
            list->apply_payload(this);
            this->source = source;
        }
        else
        {
            return 0;
        }
    }

    return 1;
}

/** Image sequence channel description in a mesh. */
struct LibImageSequenceEntry
{
    u8 unk00[8];
    s32 texture;
    u32 unk0c;
};

/** Texture scroll channel description in a mesh. */
struct LibTextureScrollEntry
{
    u8 unk00[8];
    s32 texture;
    u32 unk0c;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 mode;
    u32 unk28;
    float scale;
};

/** Palette blend channel description in a mesh, followed by its colours and palette indices. */
struct LibPaletteBlendEntry
{
    u8 unk00[8];
    s32 texture;
    u32 unk0c;
    float blend;
    s32 entry_count;
    u32 colors_offset;
    u32 size;
};

/** Count-prefixed list of channel descriptions in a mesh. */
struct LibMeshChannelTable
{
    s32 count;
    u8 entries[1];
};

/**
 * @brief Return a model's mesh header.
 * @param model Model.
 * @return The resource's payload as a mesh header, or null when the resource has no data.
 */
static inline LibMeshHeader* lib_model_mesh(LibModel* model)
{
    return reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));
}

/**
 * @brief Clear the per-texture channel flags and create the mesh's image sequence, texture scroll and palette blend
 *        channels, stopping at the first one that can't be allocated.
 */
void LibModel::create_render_channels()
{
    if (resource == 0)
    {
        return;
    }

    s32 i;

    for (i = 0; i < 0x20; i++)
    {
        unk748[i] = 0;
    }

    LibMeshHeader* mesh = lib_model_mesh(this);

    if (mesh->image_sequences_offset != 0)
    {
        LibMeshChannelTable* table = reinterpret_cast<LibMeshChannelTable*>(reinterpret_cast<u8*>(mesh) + mesh->image_sequences_offset);
        LibImageSequenceEntry* entry = reinterpret_cast<LibImageSequenceEntry*>(table->entries);

        for (s32 i = 0; i < table->count; i++, entry++)
        {
            LibImageSequenceChannel* channel = new (0) LibImageSequenceChannel;

            if (channel == 0)
            {
                return;
            }

            channel->resource = resource;
            channel->unk38 = entry->texture;

            if (channel->load_resource())
            {
                channel->unk3c = entry->unk0c;
                render_channels.append(channel);
            }
            else
            {
                delete channel;
            }
        }
    }

    if (mesh->texture_scrolls_offset != 0)
    {
        LibMeshChannelTable* table = reinterpret_cast<LibMeshChannelTable*>(reinterpret_cast<u8*>(mesh) + mesh->texture_scrolls_offset);
        LibTextureScrollEntry* entry = reinterpret_cast<LibTextureScrollEntry*>(table->entries);

        for (s32 i = 0; i < table->count; i++, entry++)
        {
            LibTextureScrollChannel* channel = new (0) LibTextureScrollChannel;

            if (channel == 0)
            {
                return;
            }

            unk748[entry->texture] = 1;
            channel->unk41 = i + 1;
            channel->unk38 = entry->texture;
            channel->set_rect(entry->unk0c, entry->unk10, entry->unk14, entry->unk18);
            channel->set_point(entry->unk1c, entry->unk20);
            channel->unk3c = entry->unk28;
            channel->mode = entry->mode;
            channel->scale = entry->scale;
            render_channels.append(channel);
        }
    }

    if (mesh->palette_blends_offset != 0)
    {
        LibMeshChannelTable* table = reinterpret_cast<LibMeshChannelTable*>(reinterpret_cast<u8*>(mesh) + mesh->palette_blends_offset);
        LibPaletteBlendEntry* entry = reinterpret_cast<LibPaletteBlendEntry*>(table->entries);

        for (s32 i = 0; i < table->count; i++)
        {
            LibPaletteBlendChannel* channel = new (0) LibPaletteBlendChannel;

            if (channel == 0)
            {
                return;
            }

            unk748[entry->texture] |= 2;
            channel->unk41 = i + 1;
            channel->unk38 = entry->texture;
            channel->unk3c = entry->unk0c;
            channel->resource = resource;
            channel->blend = entry->blend;

            if (channel->load_resource(this))
            {
                const LibVector4* colors = reinterpret_cast<const LibVector4*>(reinterpret_cast<u8*>(entry) + entry->colors_offset);
                s32 count = entry->entry_count;
                channel->entry_count = count;
                const LibVector4* end = colors + count;
                channel->palette_indices = reinterpret_cast<const u8*>(end + count);
                channel->start_colors = colors;
                channel->end_colors = end;
                render_channels.append(channel);
            }
            else
            {
                delete channel;
            }

            entry = reinterpret_cast<LibPaletteBlendEntry*>(reinterpret_cast<u8*>(entry) + entry->size);
        }
    }
}

/** @brief Destroy the channel; its palette, source colors and indices are borrowed. */
LibPaletteBlendChannel::~LibPaletteBlendChannel()
{
}

/** @brief Go back to the resource's own payload and release the override packets. */
void LibModel::clear_payload()
{
    LibModelBase::clear_payload();
    uses_payload_override = 0;

    for (s32 index = 0; index < LIB_MODEL_PACKET_SET_COUNT; index++)
    {
        resident_queue_allocation_release(g_resident_release_queues, override_packets[index]);
        override_packets[index] = 0;
    }
}

/**
 * @brief Switch to a payload override, or back to the resource's own with a set of two or more.
 * @param payload Payload to draw instead of the resource's own.
 * @param set Packet set to draw.
 */
void LibModel::select_payload(void* payload, u8 set)
{
    if (set > LIB_MODEL_PACKET_SET_COUNT - 1)
    {
        uses_payload_override = 0;
        LibModelBase::clear_payload();
    }
    else
    {
        uses_payload_override = 1;
        LibModelBase::select_payload(payload, set);
        packet_set = set;
    }
}

/**
 * @brief Draw a payload override with a packet set, building that set's override packet the first time.
 * @param payload Payload to draw instead of the resource's own.
 * @param set Packet set to draw.
 */
void LibModel::load_payload(void* payload, u8 set)
{
    uses_payload_override = 1;
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));
    s32 part_count = mesh->part_count;

    if (override_packets[set] == 0)
    {
        s32 size = part_count * LIB_MODEL_PART_QWORDS + LIB_MODEL_PACKET_FIXED_QWORDS;
        delete override_packets[set];

        if (D_001B659C != 0)
        {
            override_packets[set] = resident_heap_allocate(D_001B659C, size * 16);
        }
        else
        {
            override_packets[set] = malloc_guess(size * 16);
        }

        u64* call_tag = &packet_chains[set].tags[1][0];

        if (override_packets[set] == 0)
        {
            return;
        }

        *call_tag = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(override_packets[set]) + LIB_MODEL_PACKET_HEADER_SIZE);
        FlushCache(0);

        if (unk793 < 4)
        {
            unk793 += 2;
        }

        unk795 = 1;
    }

    LibModelBase::load_payload(payload, set);
}

/**
 * @brief Give the centre for Lib's oriented-box visibility test, from the mesh, when the model is unscaled.
 * @param output Receives the box's centre and half extents in local space.
 * @return Nonzero when a centre was written.
 */
s32 LibModel::get_box_cull_center(void* output)
{
    LibVector4 extent;
    LibVector4 scale;

    if (resource == 0)
    {
        return 0;
    }

    if (!box_cull_enabled)
    {
        return 0;
    }

    vu0_start_microprogram_7f0_rows(&transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scale);

    float x = scale.x;
    float y = scale.y;
    float z = scale.z;

    if (!(x >= LIB_MODEL_UNSCALED_MIN && x <= LIB_MODEL_UNSCALED_MAX && y >= LIB_MODEL_UNSCALED_MIN &&
          y <= LIB_MODEL_UNSCALED_MAX && z >= LIB_MODEL_UNSCALED_MIN && z <= LIB_MODEL_UNSCALED_MAX))
    {
        return 0;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));
    LibCullBox* box = static_cast<LibCullBox*>(output);
    extent.x = 0.5f * (mesh->box_max[0] - mesh->box_min[0]);
    extent.y = 0.5f * (mesh->box_max[1] - mesh->box_min[1]);
    extent.z = 0.5f * (mesh->box_max[2] - mesh->box_min[2]);
    extent.w = 1.0f;
    copy_vector(&box->half_extents, &extent);
    extent.x += mesh->box_min[0];
    extent.y += mesh->box_min[1];
    extent.z += mesh->box_min[2];
    copy_vector(&box->center, &extent);
    return 1;
}

/**
 * @brief Return the mesh's bounding sphere moved by the transform, its radius scaled by the transform's x row
 *        length, or the default sphere without a resource or payload.
 * @return Bounding sphere.
 */
const LibVector4* LibModel::get_bounding_sphere()
{
    if (resource == 0)
    {
        return &g_default_bounding_sphere;
    }

    vu0_start_row_scale(&transform);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(payload);

    if (mesh == 0)
    {
        // TODO: The game evaluates the resource payload here and drops it; only its branches are left.
        lib_model_mesh(this);
        return &g_default_bounding_sphere;
    }

    ee_transpose_matrix_to_registers(&transform);
    LibVector4 sphere;
    LibVector4 scale;
    float radius = mesh->sphere_radius;
    vu0_wait_microprogram();
    vu0_store_vf6(&scale);
    sphere.w = radius * scale.x;
    // TODO: The centre is copied as words (lw/sw) in the game; float assignments go through the FPU.
    u32 x = reinterpret_cast<const u32*>(mesh->sphere_center)[0];
    u32 y = reinterpret_cast<const u32*>(mesh->sphere_center)[1];
    u32 z = reinterpret_cast<const u32*>(mesh->sphere_center)[2];
    reinterpret_cast<u32*>(&sphere)[0] = x;
    reinterpret_cast<u32*>(&sphere)[1] = y;
    reinterpret_cast<u32*>(&sphere)[2] = z;
    vu0_transform_by_transposed(&sphere, &bounding_sphere);
    return &bounding_sphere;
}

/** @brief Pick the draw bucket from the draw flags, blend mode and mesh. */
void LibModel::set_default_draw_bucket()
{
    if (draw_flags & 0x1000)
    {
        draw_bucket = draw_bucket_choice = 7;
        return;
    }

    if (color_dirty)
    {
        draw_bucket_choice = 0;

        if (blend_mode)
        {
            draw_bucket_choice = 2;
        }

        LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource));

        if (mesh != 0)
        {
            color_dirty = 0;

            if (mesh->unk54 & 1)
            {
                draw_bucket_choice = 8;
            }
            else if (mesh->unk04 != 0)
            {
                draw_bucket_choice = 2;

                u8 kind = mesh->unk3c;

                if (kind == 2)
                {
                    draw_bucket_choice = 1;
                }
                else if (kind == 4)
                {
                    draw_bucket_choice = 6;
                }
                else if (kind == 3)
                {
                    draw_bucket_choice = 3;
                }
                else if (kind == 5)
                {
                    draw_bucket_choice = 8;
                }
                else if (kind == 6)
                {
                    draw_bucket_choice = 9;
                }
            }
        }
    }

    draw_bucket = draw_bucket_choice;
}

void func_004A4510(void* receiver)
{
    u8* object = (u8*)receiver;
    *(u8*)(object + 0x64) = 1;
    *(volatile u32*)0x10009020 = 0;
    *(volatile u32*)0x10009030 = *(u32*)(object + 0x710);
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x105;
}

/**
 * @brief Finish the model's packet once its DMA is done.
 * @param channel DMA channel; unused.
 */
void LibModel::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the model's DMA submission on the VIF1 queue. */
void LibModel::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/** @brief Write the pending part settings into the part records' GIF tags, then free them. */
void LibModel::apply_part_settings()
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));
    s32 part_count = mesh->part_count;
    u8** table;

    if (unk768 != 0)
    {
        table = reinterpret_cast<u8**>(static_cast<u8*>(unk768) + part_count * 12);
    }
    else
    {
        table = reinterpret_cast<u8**>(static_cast<u8*>(unk76c) + part_count * 12);
    }

    s32 count = unk774;

    for (s32 index = 0; index < count; index++)
    {
        LibModelPartSetting* setting = &unk770[index];
        LibModelPart* part = reinterpret_cast<LibModelPart*>(
            reinterpret_cast<u32>(reinterpret_cast<u8**>(table[index + unk778])[1]) | EE_UNCACHED_ACCELERATED);

        if (setting->flags & 1)
        {
            part->unk20 = setting->first_value;
            part->first_tag_high &= ~GIF_TAG_HIGH_PRIM_ABE;
            part->second_tag_high &= ~GIF_TAG_HIGH_PRIM_ABE;
        }

        if (setting->flags & 2)
        {
            part->unk90 = setting->second_value;
            part->third_tag_high &= ~GIF_TAG_HIGH_PRIM_ABE;
            part->fourth_tag_high &= ~GIF_TAG_HIGH_PRIM_ABE;
        }
    }

    delete unk770;
    unk770 = 0;
}

/** Entry of a model's part table: a mesh part record, the part it draws, and its view depth. */
struct LibModelPartEntry
{
    u8* record;
    LibModelPart* part;
    float depth;
};

/** Centre of the mesh part being sorted, as the microprogram reads it. */
extern "C" s32 D_004ED2F0[4];

/**
 * @brief Fill the model's part table: each mesh part record, the part it draws and its view depth, with opaque parts
 *        first and blended ones (or every part while the model blends) at the end; on the first pass the blended
 *        ones are sorted by depth. While the model blends, switch the blended parts to its ALPHA setting and keep
 *        their old values for apply_part_settings.
 * @param model Model.
 * @param matrix Camera the model is drawn with.
 * @param first Nonzero for the pass of a mesh without unk3c.
 * @return Zero when a table couldn't be allocated.
 */
extern "C" s32 func_004A4710(LibModel* model, const void* matrix, s32 first)
{
    const LibCamera* camera = static_cast<const LibCamera*>(matrix);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));
    s32 part_count = mesh->part_count;
    s32 front = 0;
    s32 back = part_count;
    LibModelPartEntry** sorted;

    if (first)
    {
        s32 size = part_count * 16;

        if (model->unk77c != part_count || model->unk768 == 0)
        {
            delete model->unk768;

            if (D_001B659C != 0)
            {
                model->unk768 = resident_heap_allocate(D_001B659C, size);
            }
            else
            {
                model->unk768 = malloc_guess(size);
            }
        }

        if (model->unk768 == 0)
        {
            return 0;
        }

        func_004D5C10(model->resource);
        LibModelPart* part = 0;
        const LibMatrix44Value* parent = lib_get_parent_matrix(model);
        LibMatrix44Value view;

        if (parent == 0)
        {
            *(unsigned __int128*)&view.m[0] = *(const unsigned __int128*)&camera->view_matrix.m[0];
            *(unsigned __int128*)&view.m[1] = *(const unsigned __int128*)&camera->view_matrix.m[1];
            *(unsigned __int128*)&view.m[2] = *(const unsigned __int128*)&camera->view_matrix.m[2];
            *(unsigned __int128*)&view.m[3] = *(const unsigned __int128*)&camera->view_matrix.m[3];
        }
        else
        {
            LibMatrix44Value* out = &view;
            vu0_multiply_matrix(out, &camera->view_matrix, parent);
        }

        vu0_start_microprogram_1f0_vf5_vf8(&view);
        LibModelPartEntry* entries = static_cast<LibModelPartEntry*>(model->unk768);
        sorted = reinterpret_cast<LibModelPartEntry**>(static_cast<u8*>(model->unk768) + part_count * 12);

        for (s32 i = 0; i < part_count; i++)
        {
            LibVector4 depth;
            u8* record = static_cast<u8*>(func_004D5AC0(model->resource));
            D_004ED2F0[0] = *reinterpret_cast<s16*>(record + 0xC);
            D_004ED2F0[1] = *reinterpret_cast<s16*>(record + 0xE);
            D_004ED2F0[2] = *reinterpret_cast<s16*>(record + 0x10);
            vu0_start_microprogram_188_vf5(D_004ED2F0);
            entries[i].record = record;

            if (*reinterpret_cast<u16*>(record + 0x14) & 1)
            {
                part = reinterpret_cast<LibModelPart*>(record + 0x40);
                u32 slot = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(part) | UNCACHED_SEGMENT)->slot;

                if (slot != 0)
                {
                    part = reinterpret_cast<LibModelPart*>(static_cast<u8*>(model->parts) + (slot - 1) * LIB_MODEL_PART_SIZE);
                }
            }

            entries[i].part = part;

            if ((reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(part) | UNCACHED_SEGMENT)->first_tag_high & GIF_TAG_HIGH_PRIM_ABE) ||
                model->blend_mode)
            {
                sorted[--back] = &entries[i];
            }
            else
            {
                sorted[front++] = &entries[i];
            }

            vu0_wait_microprogram();
            vu0_read_vf6(&depth);
            entries[i].depth = depth.z;
        }

        s32 j;
        s32 k;
        LibModelPartEntry* key;

        for (k = front; k < part_count; k++)
        {
            key = sorted[k];
            float depth = key->depth;
            j = k - 1;

            while (j >= front && sorted[k]->depth < depth)
            {
                sorted[j + 1] = sorted[j];
                j--;
            }

            sorted[j + 1] = key;
        }
    }
    else
    {
        s32 size = part_count * 16;

        if (model->unk77c != part_count || model->unk76c == 0)
        {
            delete model->unk76c;

            if (D_001B659C != 0)
            {
                model->unk76c = resident_heap_allocate(D_001B659C, size);
            }
            else
            {
                model->unk76c = malloc_guess(size);
            }

            if (model->unk76c == 0)
            {
                return 0;
            }

            func_004D5C10(model->resource);
            LibModelPart* part = 0;
            LibModelPartEntry* entries = static_cast<LibModelPartEntry*>(model->unk76c);
            sorted = reinterpret_cast<LibModelPartEntry**>(static_cast<u8*>(model->unk76c) + part_count * 12);

            for (s32 i = 0; i < part_count; i++)
            {
                u8* record = static_cast<u8*>(func_004D5AC0(model->resource));
                entries[i].record = record;

                if (*reinterpret_cast<u16*>(record + 0x14) & 1)
                {
                    part = reinterpret_cast<LibModelPart*>(record + 0x40);
                    u32 slot = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(part) | UNCACHED_SEGMENT)->slot;

                    if (slot != 0)
                    {
                        part = reinterpret_cast<LibModelPart*>(static_cast<u8*>(model->parts) + (slot - 1) * LIB_MODEL_PART_SIZE);
                    }
                }

                entries[i].part = part;

                if ((reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(part) | UNCACHED_SEGMENT)->first_tag_high & GIF_TAG_HIGH_PRIM_ABE) ||
                    model->blend_mode)
                {
                    sorted[--back] = &entries[i];
                }
                else
                {
                    sorted[front++] = &entries[i];
                }
            }
        }
        else
        {
            sorted = reinterpret_cast<LibModelPartEntry**>(static_cast<u8*>(model->unk76c) + part_count * 12);
        }
    }

    if (model->blend_mode && model->unk211 != model->blend_mode && front < part_count)
    {
        if (model->unk770 != 0 && model->unk211 != 0)
        {
            model->apply_part_settings();
        }

        model->unk774 = part_count - front;
        model->unk778 = front;
        delete model->unk770;

        if (D_001B659C != 0)
        {
            model->unk770 = static_cast<LibModelPartSetting*>(resident_heap_allocate(D_001B659C, model->unk774 * 12));
        }
        else
        {
            model->unk770 = static_cast<LibModelPartSetting*>(malloc_guess(model->unk774 * 12));
        }

        if (model->unk770 == 0)
        {
            delete model->unk768;
            model->unk768 = 0;
            delete model->unk76c;
            model->unk76c = 0;
            return 0;
        }

        model->unk211 = model->blend_mode;
        u32 alpha = D_004ED320[model->blend_mode];

        for (s32 k = front; k < part_count; k++)
        {
            LibModelPartSetting* setting = &model->unk770[k - front];
            LibModelPart* part = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(sorted[k]->part) | EE_UNCACHED_ACCELERATED);
            setting->flags = 0;

            if (!(part->first_tag_high & GIF_TAG_HIGH_PRIM_ABE))
            {
                setting->first_value = part->unk20;
                part->unk20 = alpha;
                part->first_tag_high |= GIF_TAG_HIGH_PRIM_ABE;
                part->second_tag_high |= GIF_TAG_HIGH_PRIM_ABE;
                setting->flags = 1;
            }

            if (part->unk84 != 0 && !(part->third_tag_high & GIF_TAG_HIGH_PRIM_ABE))
            {
                setting->second_value = part->unk90;
                part->unk90 = alpha;
                part->third_tag_high |= GIF_TAG_HIGH_PRIM_ABE;
                part->fourth_tag_high |= GIF_TAG_HIGH_PRIM_ABE;
                setting->flags |= 2;
            }
        }
    }

    return 1;
}

extern "C" u8 D_770[];
extern "C" u8 D_880[];

/**
 * @brief Virtual slot 0xF0: write the model's DMA chain: the microprogram, the texture and palette uploads its records
 *        mark dirty, the render channels' packets, the before/after blocks, and the part calls.
 * @param count Image object func_004A76D0 found for the mesh, or zero.
 * @param matrix Camera the model is drawn with.
 */
void LibModel::func_slotF0(s32 count, const void* matrix)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(payload);
    u64* tail;

    if (uses_payload_override)
    {
        unk710 = reinterpret_cast<u32>(&packet_chains[packet_set]);
        tail = reinterpret_cast<u64*>((reinterpret_cast<u32>(override_packets[packet_set]) + 0x40) | EE_UNCACHED_ACCELERATED);
    }
    else
    {
        unk710 = reinterpret_cast<u32>(chain);
        tail = reinterpret_cast<u64*>((reinterpret_cast<u32>(packet) + 0x40) | EE_UNCACHED_ACCELERATED);
    }

    u64* cursor = reinterpret_cast<u64*>((reinterpret_cast<u32>(base_packet) + 0x40) | EE_UNCACHED_ACCELERATED);
    s32 part_count = mesh->part_count;
    s32 program;
    u32 first_call;
    u32 next_call;
    u32 part_call;

    // TODO: The game recomputes the three microprogram addresses in every branch; maybe they came from a macro.
    if (unk66)
    {
        if (mesh->unk3d[2])
        {
            program = 1;
            first_call = reinterpret_cast<u32>(D_6E0) >> 3;
            next_call = reinterpret_cast<u32>(D_880) >> 3;
            part_call = reinterpret_cast<u32>(D_770) >> 3;
        }
        else
        {
            program = 2;
            first_call = reinterpret_cast<u32>(D_6E0) >> 3;
            next_call = reinterpret_cast<u32>(D_880) >> 3;
            part_call = reinterpret_cast<u32>(D_770) >> 3;
        }
    }
    else
    {
        program = 0;
        first_call = reinterpret_cast<u32>(D_6E0) >> 3;
        next_call = reinterpret_cast<u32>(D_880) >> 3;
        part_call = reinterpret_cast<u32>(D_770) >> 3;
    }

    if (g_microcode_loader->select_program(program))
    {
        *cursor = g_microcode_loader->get_program_tag(program);
        cursor += 2;
    }

    if (mesh->unk08 != 0 || count != 0)
    {
        ResidentRenderDataRecord* record = reinterpret_cast<ResidentRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + mesh->unk08);
        cursor[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
        *(unsigned __int128*)(cursor + 2) = 0;
        reinterpret_cast<u32*>(cursor)[7] = 0x06008000;
        cursor += 4;

        for (s32 i = 0; i < mesh->unk40; i++)
        {
            s16 kind = record->storage_kind;
            ResidentRenderDataRecord* source = record;
            s32 index;

            // TODO: Only reading the index in both arms matched; maybe this was an inline that resolves the record.
            if (kind == 1)
            {
                source = reinterpret_cast<ResidentRenderDataRecord*>(record->resolved_data);
                index = record->index;

                if (source != 0)
                {
                    kind = 0;
                }
            }
            else
            {
                index = record->index;
            }

            if (kind == 0 || kind == 5)
            {
                LibImageHeader* image = source->data != 0 ? reinterpret_cast<LibImageHeader*>(source->data)
                                                          : reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(source) + 0x40);

                if (unk728[i] & 1)
                {
                    unk728[i] &= ~1;
                    LibImageInfo* info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(image) + image->image_offset);
                    LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(image) + info->pixel_offset);
                    LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(
                        reinterpret_cast<u32>(reinterpret_cast<u8*>(texture_uploads) + (i * 2 + 1) * sizeof(LibTextureUpload)) | EE_UNCACHED_ACCELERATED);

                    if (!(unk728[i] & 2))
                    {
                        unsigned __int128 bitbltbuf;
                        unsigned __int128 trxreg;
                        unsigned __int128 image_tag;
                        u64 unk68;

                        bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
                        trxreg = *(unsigned __int128*)&packet->trxreg;
                        unk68 = *(u64*)&packet->unk64[4];
                        image_tag = *(unsigned __int128*)&packet->unk64[0xC];
                        *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
                        *(unsigned __int128*)&upload->trxreg = trxreg;
                        *(u64*)&upload->unk64[4] = unk68;
                        *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
                        unk728[i] |= 2;
                    }

                    upload->bitbltbuf.data = record->unk10[0];
                    s32 quadwords = (s32)(info->data_size + 15) / 16;
                    cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, reinterpret_cast<u8*>(texture_uploads) + (i * 2 + 1) * sizeof(LibTextureUpload));
                    cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
                    cursor += 4;
                }

                if (unk728[i] & 4)
                {
                    unk728[i] &= ~4;

                    if (unk798_0)
                    {
                        LibImageHeader* replacement = reinterpret_cast<LibImageHeader*>(replace_texture(image, index));

                        if (replacement != 0)
                        {
                            image = replacement;
                        }
                    }

                    LibTextureUpload* packet = reinterpret_cast<LibTextureUpload*>(reinterpret_cast<u8*>(image) + image->palette_offset);
                    s32 offset = (i * 2 + 2) * sizeof(LibTextureUpload);
                    LibTextureUpload* upload = reinterpret_cast<LibTextureUpload*>(
                        reinterpret_cast<u32>(reinterpret_cast<u8*>(texture_uploads) + offset) | EE_UNCACHED_ACCELERATED);

                    if (!(unk728[i] & 8))
                    {
                        unsigned __int128 bitbltbuf;
                        unsigned __int128 trxreg;
                        unsigned __int128 image_tag;
                        u64 unk68;

                        bitbltbuf = *(unsigned __int128*)&packet->bitbltbuf;
                        trxreg = *(unsigned __int128*)&packet->trxreg;
                        unk68 = *(u64*)&packet->unk64[4];
                        image_tag = *(unsigned __int128*)&packet->unk64[0xC];
                        *(unsigned __int128*)&upload->bitbltbuf = bitbltbuf;
                        *(unsigned __int128*)&upload->trxreg = trxreg;
                        *(u64*)&upload->unk64[4] = unk68;
                        *(unsigned __int128*)&upload->unk64[0xC] = image_tag;
                        unk728[i] |= 8;
                    }

                    upload->bitbltbuf.data = record->unk10[1];
                    s32 quadwords = (image->palette_size + 15) / 16;
                    cursor[0] = DMA_TAG(8, DMA_TAG_ID_REF, reinterpret_cast<u8*>(texture_uploads) + offset);
                    cursor[2] = DMA_TAG(quadwords, DMA_TAG_ID_REF, reinterpret_cast<u8*>(packet) + sizeof(LibTextureUpload));
                    cursor += 4;
                }
            }

            record = reinterpret_cast<ResidentRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + record->next_offset);
        }

        if (render_channels.node_count != 0)
        {
            LibListSentinel* node = &render_channels.sentinel;

            for (;;)
            {
                node = node->next;

                if (&render_channels.sentinel == node)
                {
                    break;
                }

                cursor = static_cast<u64*>(static_cast<LibRenderChannel*>(node)->append_packets(cursor));
            }
        }

        if (count != 0)
        {
            cursor = func_004A2EF0(this, reinterpret_cast<ResidentImageObject*>(count), cursor);
        }
    }

    if (before_packet_size)
    {
        u64* end = reinterpret_cast<u64*>(build_before_packet(
            (reinterpret_cast<u32>(before_packet) + 0x40) | EE_UNCACHED_ACCELERATED, reinterpret_cast<s32>(matrix)));
        *end = DMA_TAG_ID_RET;
    }

    if (after_packet_size)
    {
        u64* end = reinterpret_cast<u64*>(build_after_packet(
            (reinterpret_cast<u32>(after_packet) + 0x40) | EE_UNCACHED_ACCELERATED, reinterpret_cast<s32>(matrix)));
        *end = DMA_TAG_ID_RET;
    }

    if (unk791)
    {
        cursor[0] = DMA_TAG_ID_RET;
        tail[0] = DMA_TAG(4, DMA_TAG_ID_RET, 0);
        *(unsigned __int128*)(tail + 2) = 0;
        reinterpret_cast<u32*>(tail)[7] = VIF_DIRECTHL(2);
        tail[4] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
        tail[5] = GIF_REGISTER_AD;
        tail[6] = 0;
        tail[7] = GS_REGISTER_TEXFLUSH;
        *(unsigned __int128*)(tail + 8) = 0;
        reinterpret_cast<u32*>(tail)[19] = 0x06000000;
        unk791--;
        return;
    }

    if (unk638 != 0)
    {
        cursor[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
        s32 quadwords = reinterpret_cast<LibModelMatrixSource*>(unk638)->unk34[1] * 4;
        *(unsigned __int128*)(cursor + 2) = 0;
        reinterpret_cast<u32*>(cursor)[7] = VIF_UNPACK(VIF_UNPACK_V4_32, quadwords, 0x290);
        LibModelMatrixSource* matrices = reinterpret_cast<LibModelMatrixSource*>(unk638);
        cursor[4] = DMA_TAG(quadwords, DMA_TAG_ID_REF,
                            matrices->unk4c + ((matrices->unk34[1] * matrices->unk50) << 6) + 0x40);
        cursor += 6;
    }

    *cursor = DMA_TAG_ID_RET;

    if (unk793 != 0 || (uses_payload_override && packet_set == 1 && unk795 != 0))
    {
        tail[0] = DMA_TAG(0x31, DMA_TAG_ID_REF, &draw_packet);
        tail[2] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        *(unsigned __int128*)(tail + 4) = 0;
        reinterpret_cast<u32*>(tail)[11] = VIF_DIRECTHL(3);
        tail[6] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 2;
        tail[7] = GIF_REGISTER_AD;
        tail[8] = 0;
        tail[9] = GS_REGISTER_TEXFLUSH;
        u32 vu_offset = unk638 ? 0x98 : 0xE0;

        if (unk796 != 2 && (unk796 != 0 || unk797_5 || (mesh->unk54 & 1)))
        {
            tail[10] = 0xFFFFFFFF5ULL;
            tail[11] = GS_REGISTER_CLAMP_1;
            tail += 12;
        }
        else
        {
            tail[10] = 0xFFFFFFFF0ULL;
            tail[11] = GS_REGISTER_CLAMP_1;
            tail += 12;
        }

        *(unsigned __int128*)tail = 0;
        reinterpret_cast<u32*>(tail)[3] = 0x02000000 | vu_offset;
        *(unsigned __int128*)(tail + 2) = 0;
        reinterpret_cast<u32*>(tail)[7] = 0x06008000;
        tail += 4;
        func_004D5C10(resource);
        u8* previous = 0;

        if (draw_bucket_choice && unk768 != 0)
        {
            LibModelPartEntry** sorted = reinterpret_cast<LibModelPartEntry**>(static_cast<u8*>(unk768) + part_count * 0xC);

            for (s32 i = 0; i < part_count; i++)
            {
                tail[0] = DMA_TAG(*reinterpret_cast<s16*>(sorted[0]->record + 4) / 16, DMA_TAG_ID_REF, sorted[0]->record);
                tail[2] = DMA_TAG(0xF, DMA_TAG_ID_REF, sorted[0]->part);
                tail[4] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);

                if (i == 0)
                {
                    *(unsigned __int128*)(tail + 6) = 0;
                    reinterpret_cast<u32*>(tail)[15] = VIF_MSCALF(first_call);
                    tail += 8;
                }
                else
                {
                    *(unsigned __int128*)(tail + 6) = 0;
                    reinterpret_cast<u32*>(tail)[15] = VIF_MSCAL(part_call);
                    tail += 8;
                }

                sorted++;
            }
        }
        else
        {
            s32 pending = 0;

            for (s32 i = 0; i < part_count; i++)
            {
                u8* part = static_cast<u8*>(func_004D5AC0(resource));
                tail[0] = DMA_TAG(*reinterpret_cast<s16*>(part + 4) / 16, DMA_TAG_ID_REF, part);
                tail += 2;
                u16 flags = *reinterpret_cast<u16*>(part + 0x14);

                if (!(flags & 1))
                {
                    if ((flags & 8) || count != 0)
                    {
                        tail[0] = DMA_TAG(0xF, DMA_TAG_ID_REF, previous);
                        tail[2] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
                        *(unsigned __int128*)(tail + 4) = 0;
                        reinterpret_cast<u32*>(tail)[11] = VIF_MSCAL(part_call);
                        tail += 6;
                    }
                    else
                    {
                        if (pending)
                        {
                            pending = 0;
                            tail[0] = DMA_TAG(0xF, DMA_TAG_ID_REF, previous);
                            tail += 2;
                        }

                        tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);
                        *(unsigned __int128*)(tail + 2) = 0;
                        reinterpret_cast<u32*>(tail)[7] = VIF_MSCAL(next_call);
                        tail += 4;
                    }
                }
                else
                {
                    previous = part + 0x40;
                    u32 slot = reinterpret_cast<LibModelPart*>(reinterpret_cast<u32>(previous) | UNCACHED_SEGMENT)->slot;

                    if (slot != 0)
                    {
                        previous = static_cast<u8*>(parts) + (slot - 1) * LIB_MODEL_PART_SIZE;
                        tail[0] = DMA_TAG(0xF, DMA_TAG_ID_REF, previous);
                        tail += 2;
                    }

                    pending = 1;
                    tail[0] = DMA_TAG(1, DMA_TAG_ID_CNT, 0);

                    if (i == 0)
                    {
                        *(unsigned __int128*)(tail + 2) = 0;
                        reinterpret_cast<u32*>(tail)[7] = VIF_MSCALF(first_call);
                        tail += 4;
                    }
                    else
                    {
                        *(unsigned __int128*)(tail + 2) = 0;
                        reinterpret_cast<u32*>(tail)[7] = VIF_MSCAL(part_call);
                        tail += 4;
                    }
                }
            }
        }

        tail[0] = DMA_TAG(1, DMA_TAG_ID_RET, 0);
        tail[2] = 0;
        reinterpret_cast<u32*>(tail)[6] = VIF_FLUSH;
        reinterpret_cast<u32*>(tail)[7] = 0x06000000;

        if (packet_set == 1)
        {
            unk795 = 0;
            return;
        }

        if (unk793 != 0)
        {
            unk793--;
        }
    }
}

/**
 * @brief Append the channel's packets to a packet chain.
 * @param packet Current packet cursor.
 * @return The packet cursor, unchanged by the base channel.
 */
void* LibRenderChannel::append_packets(void* packet)
{
    return packet;
}

/**
 * @brief Light the model for this frame: its colour times the light list's, the directional and local lights from the
 *        list (filling the model's shadow light list when unk790 is set), and the white-colour flag, all written into
 *        the draw packet.
 * @param model Model.
 * @param context Light list, or null for none.
 */
extern "C" void func_004A59D0(LibModel* model, void* context)
{
    LibLightList* lights = static_cast<LibLightList*>(context);
    LibModelPacketHeader* packet = (LibModelPacketHeader*)((u32)&model->draw_packet | EE_UNCACHED_ACCELERATED);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));
    LibVector4 color;

    if (!(model->draw_flags & 0x10))
    {
        model->unk797_2 = 1;
    }

    model->shadow_lights.count = 0;

    if (lights != 0)
    {
        vu0_multiply_xyzw_right_first(&color, &model->combined_color_factor, &lights->unk340);

        if (mesh->unk3d[1] || lights->has_local_lights)
        {
            FieldVec4B position;
            position.x = model->transform.m[0][3];
            position.y = model->transform.m[1][3];
            position.z = model->transform.m[2][3];
            position.w = 1.0f;
            lights->unk374 = 0;
            lights->unk381 = 0;

            if (mesh->unk3d[1])
            {
                LibVector4 ambient;

                if (model->unk790)
                {
                    func_004E8510(lights, &color, &position, model->light_mask, &model->shadow_lights);
                }
                else
                {
                    func_004E8510(lights, &color, &position, model->light_mask, 0);
                }

                const unsigned __int128* matrix = reinterpret_cast<const unsigned __int128*>(&lights->unk90);
                packet->light_matrix[0] = matrix[0];
                packet->light_matrix[1] = matrix[1];
                packet->light_matrix[2] = matrix[2];
                packet->light_matrix[3] = matrix[3];
                vu0_multiply_xyzw_vf1(&ambient, &lights->unk310, &color);
                packet->ambient = *reinterpret_cast<unsigned __int128*>(&ambient);
                ee_transpose_matrix_input_first(&packet->light_transposed, &lights->unk1d0);
            }

            if (lights->has_local_lights)
            {
                if (model->unk790)
                {
                    func_004E7AA0(lights, &model->bounding_sphere, &color, &position, model->light_mask,
                                  &model->shadow_lights);
                }
                else
                {
                    func_004E7AA0(lights, &model->bounding_sphere, &color, &position, model->light_mask, 0);
                }

                s32 any = 0;

                if (lights->unk37c)
                {
                    packet->unkf4 = 1;
                    const unsigned __int128* rows = reinterpret_cast<const unsigned __int128*>(lights->unk210);
                    packet->unk150[0] = rows[0];
                    packet->unk150[1] = rows[1];
                    packet->unk150[2] = rows[2];
                    ee_transpose_matrix_input_first(&packet->unk180, &lights->unk240);
                    const unsigned __int128* vector = reinterpret_cast<const unsigned __int128*>(&lights->unk280);
                    packet->unk1c0 = *vector;
                    any = 1;
                }
                else
                {
                    packet->unkf4 = 0;
                }

                s32 count = lights->unk37d;

                if (count)
                {
                    packet->unkf8 = count;
                    packet->unk1d0[0] = lights->unk2b0[0];
                    packet->unk1d0[2] = lights->unk290[0];
                    packet->unk1d0[4] = lights->unk2d0[0];
                    packet->unk1d0[6] = lights->unk2f0[0];

                    if (count == 2)
                    {
                        packet->unk1d0[1] = lights->unk2b0[1];
                        packet->unk1d0[3] = lights->unk290[1];
                        packet->unk1d0[5] = lights->unk2d0[1];
                        packet->unk1d0[7] = lights->unk2f0[1];
                    }

                    any = 1;
                }
                else
                {
                    packet->unkf8 = 0;
                }

                if (any && !mesh->unk3d[1])
                {
                    packet->light_mode = 2;
                }
                else
                {
                    packet->light_mode = 1;
                }
            }
            else
            {
                packet->light_mode = 0;
            }

            if (lights->unk381)
            {
                packet->unk260 = lights->unk350;
                packet->unk29c = lights->unk380;
            }
        }
        else
        {
            packet->light_mode = 0;
        }
    }
    else
    {
        packet->light_mode = 0;
        vu0_multiply_xyzw_right_first(&color, &model->combined_color_factor, &lights->unk340);
    }

    if (D_001B6550 && !model->unk59d_1 && !(color.w <= 0.993f))
    {
        color.w = 0.993f;
    }

    packet->color = *reinterpret_cast<unsigned __int128*>(&color);

    if (color.w == 1.0f && color.x == 1.0f && color.y == 1.0f && color.z == 1.0f)
    {
        packet->white = 1;
    }
    else
    {
        packet->white = 0;
    }
}

/**
 * @brief Count what a mesh with unk54 set adds to the packet.
 * @param model Model.
 * @return The count build_packet passes on to func_004A62D0.
 */
extern "C" s32 func_004A76D0(LibModel* model);

/**
 * @brief Copy the mesh's parts into the model's part table.
 * @param model Model whose resource holds the mesh.
 */
extern "C" void func_004A7D50(LibModel* model);

/**
 * @brief Write the packet data for a mesh with unk38 set or with a count from func_004A76D0.
 * @param model Model.
 * @param count Value func_004A76D0 returned for the mesh, or zero.
 */
extern "C" void func_004A62D0(LibModel* model, s32 count);

/**
 * @brief Build the model's packet: rebuild the packets when the mesh changed, refresh the packet header from the
 *        model's state, then write the parts.
 * @param matrix Camera the model is drawn with.
 * @param context Opaque caller context.
 */
void LibModel::build_packet(const void* matrix, void* context)
{
    if (resource == 0)
    {
        return;
    }

    if (source != 0)
    {
        void* payload_override = resource->payload_override;
        select_payload(payload_override, source->get_packet_set());
    }

    LibModelPacketHeader* header = (LibModelPacketHeader*)((u32)&draw_packet | EE_UNCACHED_ACCELERATED);
    const unsigned __int128* from = reinterpret_cast<const unsigned __int128*>(&transform);

    if (unk5a1)
    {
        unk5a1 = 0;
    }
    else
    {
        unsigned __int128* to = header->transform;

        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
        *to++ = *from++;
    }

    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(resource));

    // TODO: The game keeps a jump at the end of this arm for something set here and never read; the flag is a guess.
    bool rebuilt = false;

    if (packet == 0)
    {
        build_packets();
        unk791 = 1;

        if (packet == 0)
        {
            unk63 = 0;
            return;
        }

        rebuilt = true;
    }
    else
    {
        s32 parts = mesh->part_count;

        if (unk77c != parts)
        {
            build_packets();

            if (packet == 0)
            {
                unk63 = 0;
                return;
            }
        }
    }

    payload = reinterpret_cast<u8*>(mesh);

    if (!unk797_2)
    {
        func_004A59D0(this, context);
    }

    unk797_2 = 0;

    if (unk59d_0)
    {
        func_004A7AC0(this, static_cast<const LibCamera*>(matrix));
    }

    s32 count = 0;

    if (mesh->unk54 != 0)
    {
        count = func_004A76D0(this);
    }

    u8 fogged = fog_enabled ? (u8)(unk67 ? true : false) : 0;
    header->unk10c = fogged;
    u8 blended = blend_mode ? true : false;
    header->unk2a8 = blended;
    u8 depth_blended = (mesh->unk3d[0] || (draw_flags & 0x800)) ? 0 : (u8)(blend_mode ? true : false);
    header->unk104 = depth_blended;

    if (unk797_1)
    {
        func_004A7D50(this);
        unk797_1 = 0;
    }

    if (mesh->unk38 != 0 || count != 0)
    {
        func_004A62D0(this, count);
    }

    if (draw_bucket_choice)
    {
        if (mesh->unk3c == 0)
        {
            if (unk793 < 4)
            {
                unk793++;
                unk795 = 1;
            }

            if (!func_004A4710(this, matrix, 1))
            {
                delete packet;
                packet = 0;
                delete base_packet;
                base_packet = 0;
                lib_finish_packet(this);
                return;
            }
        }
        else if (blend_mode && !func_004A4710(this, matrix, 0))
        {
            delete packet;
            packet = 0;
            delete base_packet;
            base_packet = 0;
            lib_finish_packet(this);
            return;
        }
    }

    if (unk211 && !blend_mode)
    {
        unk211 = 0;

        if (unk770)
        {
            apply_part_settings();
        }

        delete unk768;
        unk768 = 0;
        delete unk76c;
        unk76c = 0;
    }

    func_slotF0(count, matrix);
    ee_sync();
    unk63 = 1;
}

extern "C" s32 D_001B6290;

/** Partial view of a model part's texture registers, written through the uncached segment. */
struct LibPartTextures
{
    u8 unk00[0x30];
    u64 clut_tex0;
    u8 unk38[8];
    u64 tex0;
    u8 unk48[0x3C];
    u32 has_second;
    u64 ref;
    u8 unk90[0x10];
    u64 second_clut_tex0;
    u8 unka8[8];
    u64 second_tex0;
    u8 unkb8[0x30];
    u64 second_ref;
};

/**
 * @brief Find the record a by-key texture record refers to, looking it up again when it is missing or its inline
 *        image no longer carries the record's keys.
 * @param model Model whose resource is skipped in the lookup.
 * @param record By-key record.
 * @param header Receives the image header when it is already known, otherwise null.
 * @return The record holding the image, or null.
 */
static inline ResidentRenderDataRecord* lib_model_resolve_record(LibModel* model, ResidentRenderDataRecord* record, LibImageHeader*& header)
{
    ResidentRenderDataRecord* source = reinterpret_cast<ResidentRenderDataRecord*>(record->resolved_data);

    if (source == 0)
    {
        source = static_cast<ResidentRenderDataRecord*>(func_004D6230(model, record->key08, record->key0c));
        record->resolved_data = reinterpret_cast<u32>(source);
        return source;
    }

    header = reinterpret_cast<LibImageHeader*>(source->data);

    if (header != 0)
    {
        return source;
    }

    header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(source) + 0x40);

    if ((u32)header->id != record->key0c || *reinterpret_cast<u32*>(header->name) != record->key08)
    {
        source = static_cast<ResidentRenderDataRecord*>(func_004D6230(model, record->key08, record->key0c));
        header = 0;
        record->resolved_data = reinterpret_cast<u32>(source);
    }

    return source;
}

/**
 * @brief Read the TEX0 of the texture loaded for a slot.
 * @param cache Texture cache.
 * @param slot Texture slot.
 * @return TEX0 value.
 */
static inline u64 lib_slot_tex0(const LibTextureCache* cache, s32 slot)
{
    return cache->entries[cache->slot_entries[slot]].tex0;
}

/**
 * @brief Clear the cache's stamp, the stamp of every block stamped 1, and the CLUT use flags.
 * @param cache Texture cache.
 */
static inline void lib_texture_cache_clear_stamps(LibTextureCache* cache)
{
    cache->stamp = 0;

    for (u32 index = cache->blocks[0].next_block; index != 0; index = cache->blocks[index].next_block)
    {
        if (cache->blocks[index].stamp == 1)
        {
            cache->blocks[index].stamp = 0;
        }
    }

    unsigned __int128* flags = reinterpret_cast<unsigned __int128*>(cache->clut_used);
    s32 count = cache->clut_count / 16;

    for (s32 index = 0; index < count; index++)
    {
        *flags++ = 0;
    }
}

/**
 * @brief Write the packet data for a mesh with unk38 set or with a count from func_004A76D0.
 * @param model Model.
 * @param count Value func_004A76D0 returned for the mesh, or zero.
 */
extern "C" void func_004A62D0(LibModel* model, s32 count)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(model->payload);

    if (mesh->unk08 != 0 || count != 0)
    {
        LibListSentinel* node = &model->render_channels.sentinel;

        for (;;)
        {
            node = node->next;

            if (&model->render_channels.sentinel == node)
            {
                break;
            }

            static_cast<LibRenderChannel*>(node)->update();
        }

        u8 first = 1;

        for (;;)
        {
            u8 failed = 0;
            g_texture_cache->stamp = 1;
            ResidentRenderDataRecord* record = reinterpret_cast<ResidentRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + mesh->unk08);

            for (s32 i = 0; i < mesh->unk40; i++)
            {
                s16 storage = record->storage_kind;
                ResidentRenderDataRecord* source = record;
                LibImageHeader* header = 0;
                s16 index;

                if (storage == 1)
                {
                    index = record->index;
                    source = lib_model_resolve_record(model, record, header);

                    if (source != 0)
                    {
                        storage = source->storage_kind;
                    }
                    else
                    {
                        source = record;
                    }
                }
                else
                {
                    if (storage == 4)
                    {
                        storage = 5;
                        record->storage_kind = 5;
                        record->data = reinterpret_cast<u8*>(record) + reinterpret_cast<u32>(record->data);
                        record->resolved_data = reinterpret_cast<u32>(record->data);
                    }

                    index = record->index;
                }

                if (storage == 0 || storage == 5)
                {
                    if (header == 0)
                    {
                        LibImageHeader* data = reinterpret_cast<LibImageHeader*>(source->data);

                        if (data != 0)
                        {
                            header = data;
                        }
                        else
                        {
                            header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(source) + 0x40);
                        }
                    }

                    LibImageInfo* info = 0;

                    if (header->image_offset)
                    {
                        info = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
                    }

                    s32 slot = index;
                    u8* flags = &model->unk748[slot];

                    if (*flags & 1)
                    {
                        u32 address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(info), *reinterpret_cast<u32*>(header->name),
                                                                    header->id, slot, header->flags, 0, reinterpret_cast<LibTextureUser*>(source));

                        if (address == 1)
                        {
                            failed = 1;
                            break;
                        }

                        address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(info), 0x54655873, D_001B6290, slot + 0x80, header->flags,
                                                                0, reinterpret_cast<LibTextureUser*>(source));

                        if (address != 0)
                        {
                            if (address == 1)
                            {
                                failed = 1;
                                break;
                            }

                            u64 bitbltbuf = *reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + info->pixel_offset + 0x20);
                            record->unk10[0] = (bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)address >> 6) << 32);
                            model->unk728[i] |= 1;
                        }

                        if (++D_001B6290 == 0)
                        {
                            D_001B6290 = 1;
                        }
                    }
                    else if (g_texture_cache->func_004A6D20(header, slot, reinterpret_cast<LibTextureUser*>(source)) && info)
                    {
                        u32 address = func_004A7100(g_texture_cache, reinterpret_cast<LibTextureRequest*>(info), *reinterpret_cast<u32*>(header->name),
                                                    header->id, slot, header->flags, reinterpret_cast<LibTextureUser*>(source));

                        if (address == 1)
                        {
                            failed = 1;
                            break;
                        }

                        u64 bitbltbuf = *reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + info->pixel_offset + 0x20);
                        record->unk10[0] = (bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)address >> 6) << 32);
                        model->unk728[i] |= 1;
                    }

                    if (model->unk798_0)
                    {
                        void* palette = reinterpret_cast<u8*>(header) + header->palette_offset;
                        s32 address = model->place_texture(header, index, &palette);

                        if (address != 0)
                        {
                            record->unk10[1] =
                                (*reinterpret_cast<u64*>(static_cast<u8*>(palette) + 0x20) & ~(0x3FFFULL << 32)) | (((u64)(u32)address >> 6) << 32);
                            model->unk728[i] |= 4;
                            model->unk728[i] &= ~8;
                        }
                    }
                    else if (header->unk02)
                    {
                        u8* palette = reinterpret_cast<u8*>(header) + header->palette_offset;
                        u32 clut;

                        if (*flags & 2)
                        {
                            clut = g_texture_cache->func_004A6EA0(header, slot, 1);
                        }
                        else
                        {
                            clut = g_texture_cache->func_004A6EA0(header, slot, 0);
                        }

                        if (clut != 0)
                        {
                            record->unk10[1] = (*reinterpret_cast<u64*>(palette + 0x20) & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32);
                            model->unk728[i] |= 4;
                        }
                    }
                }

                record = reinterpret_cast<ResidentRenderDataRecord*>(reinterpret_cast<u8*>(mesh) + record->next_offset);
            }

            if (count != 0 && func_004A3140(model, reinterpret_cast<ResidentImageObject*>(count)))
            {
                failed = 1;
            }

            if (!failed || !first)
            {
                break;
            }

            lib_texture_cache_clear_stamps(g_texture_cache);
            g_texture_cache->release_unstamped();
            first = 0;
        }

        lib_texture_cache_clear_stamps(g_texture_cache);
    }

    if (mesh->unk38 != 0)
    {
        s32 part_count = *reinterpret_cast<s32*>(reinterpret_cast<u8*>(mesh) + mesh->unk38);

        for (s32 k = 0; k < part_count; k++)
        {
            LibPartTextures* part = reinterpret_cast<LibPartTextures*>((reinterpret_cast<u32>(model->parts) + k * LIB_MODEL_PART_SIZE) | UNCACHED_SEGMENT);
            u64 ref = part->ref;
            u64 tex0 = (part->tex0 & 0x0000001C00000000ULL) | g_texture_cache->entries[g_texture_cache->slot_entries[(s32)ref]].tex0;

            // TODO: The CLUT reads cast the slot through s32 and s16 like an s16 parameter; find the original form.
            switch ((s32)((g_texture_cache->entries[g_texture_cache->slot_entries[(s32)ref]].tex0 >> 20) & 0x3F))
            {
            case GS_PSMT4:
                part->tex0 = tex0 | (g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)ref]].tex0 | (u64)(u32)(s32)(ref >> 32) << 56);
                part->clut_tex0 = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)ref]].tex0 | 0x4000000621300000ULL;
                break;
            case GS_PSMT8:
                part->tex0 = tex0 | g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)ref]].tex0;
                part->clut_tex0 = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)ref]].tex0 | 0x4000000621300000ULL;
                break;
            default:
                part->clut_tex0 = tex0;
                part->tex0 = tex0;
                break;
            }

            if (part->has_second)
            {
                u64 second = part->second_ref;
                u64 second_tex0 = (part->second_tex0 & 0x0000001C00000000ULL) | g_texture_cache->entries[g_texture_cache->slot_entries[(s32)second]].tex0;

                switch ((s32)((g_texture_cache->entries[g_texture_cache->slot_entries[(s32)second]].tex0 >> 20) & 0x3F))
                {
                case GS_PSMT4:
                    part->second_tex0 =
                        second_tex0 | (g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)second]].tex0 | (u64)(u32)(s32)(second >> 32) << 56);
                    part->second_clut_tex0 = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)second]].tex0 | 0x4000000621300000ULL;
                    break;
                case GS_PSMT8:
                    part->second_tex0 = second_tex0 | g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)second]].tex0;
                    part->second_clut_tex0 = g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)(s32)second]].tex0 | 0x4000000621300000ULL;
                    break;
                default:
                    part->second_clut_tex0 = second_tex0;
                    part->second_tex0 = second_tex0;
                    break;
                }
            }
        }

        LibListSentinel* channel = &model->render_channels.sentinel;
        u32 program = reinterpret_cast<u32>(D_678) >> 3;

        for (;;)
        {
            channel = channel->next;

            if (&model->render_channels.sentinel == channel)
            {
                break;
            }

            LibRenderChannel* render = static_cast<LibRenderChannel*>(channel);
            render->source_tex0 = lib_slot_tex0(g_texture_cache, render->unk38 + 0x80);
            render->destination_tex0 = lib_slot_tex0(g_texture_cache, render->unk38);
            render->prepare_packets(model, program);
        }
    }
}

/**
 * @brief Default packet preparation that performs no work.
 * @param owner Rendering object that owns the channel.
 * @param program_address VU program entry point stored in the transfer commands.
 */
void LibRenderChannel::prepare_packets(LibTransform* owner, u32 program_address)
{
}

/** @brief Default channel update that performs no work. */
void LibRenderChannel::update()
{
}

/**
 * @brief Look up an image's texture and record a hit for a slot, raising a user-owned texture's priority.
 * @param image Image header whose name and ID identify the texture.
 * @param slot Slot whose last hit is recorded.
 * @param user Object that would own the texture; unused.
 * @return Zero on a hit or for an 'MlPs' image, one when the texture still has to be loaded.
 */
s32 LibTextureCache::func_004A6D20(const LibImageHeader* image, s32 slot, LibTextureUser* user)
{
    u32 index = next[0];
    u32 id = image->id;
    u32 tag = *reinterpret_cast<const u32*>(image->name);

    while (index != 0)
    {
        if (blocks[index].id == id && entries[index].tag == tag)
        {
            blocks[index].stamp = stamp;

            if (entries[index].user == 0)
            {
                if (next[0] != index)
                {
                    move_to_front(index);
                }

                slot_entries[slot] = index;
                return 0;
            }
            else
            {
                s32 priority = entries[index].user->priority;

                if (next[0] != index && priority >= LIB_TEXTURE_PRIORITY_KEEP)
                {
                    move_to_front(index);
                }

                slot_entries[slot] = index;
                priority++;
                priority = clamp_high(priority, LIB_TEXTURE_PRIORITY_MAX);
                entries[index].user->priority = priority;
                return 0;
            }
        }

        index = next[index];
    }

    if (tag == LIB_TEXTURE_TAG_MLPS)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Find an image's CLUT and record a hit for a slot; on a miss, claim the next free CLUT for it.
 * @param image Image header whose name and ID identify the CLUT.
 * @param slot Slot whose CLUT is recorded.
 * @param want_address Nonzero to return the CLUT's VRAM address on a hit.
 * @return The CLUT's VRAM word address (always on a miss), or 0 on a hit without want_address or when every CLUT
 *         is in use.
 */
u32 LibTextureCache::func_004A6EA0(const LibImageHeader* image, s32 slot, u8 want_address)
{
    s32 count = clut_count;
    u32 tag = *reinterpret_cast<const u32*>(image->name);
    u32 id = image->id;
    LibTextureClut* table = cluts;
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (id == table[i].id && tag == table[i].tag)
        {
            clut_used[i] = stamp;
            clut_slot_entries[slot] = i;
            return want_address == 0 ? 0 : clut_address + i * 0x100;
        }
    }

    for (i = 0; i < count; i++)
    {
        if (!clut_used[next_clut])
        {
            break;
        }

        next_clut = (next_clut + 1) & (clut_count - 1);
    }

    if (i == clut_count)
    {
        return 0;
    }

    u32 address = clut_address + next_clut * 0x100;
    table[next_clut].id = id;
    table[next_clut].tag = tag;
    table[next_clut].tex0 = (((u64)address & ~0x3F) << 31) | ((u64)image->palette_format << 51);
    clut_used[next_clut] = stamp;
    clut_slot_entries[slot] = next_clut;
    next_clut = (next_clut + 1) & (clut_count - 1);
    return address;
}

/** @brief Clear the cache's stamp, the stamp of every block stamped 1, and the CLUT use flags. */
void LibTextureCache::clear_stamps()
{
    stamp = 0;

    for (u32 index = blocks[0].next_block; index != 0; index = blocks[index].next_block)
    {
        if (blocks[index].stamp == 1)
        {
            blocks[index].stamp = 0;
        }
    }

    unsigned __int128* flags = reinterpret_cast<unsigned __int128*>(clut_used);
    s32 count = clut_count / 16;

    for (s32 index = 0; index < count; index++)
    {
        *flags++ = 0;
    }
}

/**
 * @brief Get the buffer width to record for a texture; with LIB_TEXTURE_FLAG_DOUBLE_WIDTH, 8-bit and 4-bit textures
 * get twice their width.
 * @param request Texture being loaded.
 * @param flags Loader flags.
 * @return Buffer width in pixels.
 */
static inline s32 lib_texture_buffer_width(const LibTextureRequest* request, u16 flags)
{
    s32 width = request->width;

    if (flags & LIB_TEXTURE_FLAG_DOUBLE_WIDTH)
    {
        switch (request->psm)
        {
        case GS_PSMT4:
            return width * 2;

        case GS_PSMT8:
            return width * 2;

        case GS_PSMCT16:
        case GS_PSMCT16S:
        default:
            return width;
        }
    }

    return width;
}

/**
 * @brief Load a texture the cache missed: claim a free block large enough for it, releasing unstamped textures from
 * the least recently used end when there is none, and record the texture in it.
 * @param cache Cache to add the texture to.
 * @param request Texture to load.
 * @param tag Request tag.
 * @param id Texture ID.
 * @param slot Slot whose last hit is recorded.
 * @param flags Loader flags (LIB_TEXTURE_FLAG_*).
 * @param user Object that owns the texture, or null.
 * @return VRAM word address of the texture, 0 when no spare block record is left, or 1 when no block is large
 *         enough.
 */
extern "C" u32 func_004A7100(LibTextureCache* cache, LibTextureRequest* request, u32 tag, s32 id, s32 slot, u16 flags, LibTextureUser* user)
{
    u32 index;
    s32 need;

    if (request->psm == GS_PSMCT24)
    {
        need = (request->size / 3 + GS_VRAM_PAGE_WORDS - 1) & ~(GS_VRAM_PAGE_WORDS - 1);
    }
    else
    {
        need = (request->size / 4 + GS_VRAM_PAGE_WORDS - 1) & ~(GS_VRAM_PAGE_WORDS - 1);
    }

    u32 found = 0;

    for (index = cache->blocks[0].next_block; index != 0; index = cache->blocks[index].next_block)
    {
        if (cache->blocks[index].state == LIB_TEXTURE_BLOCK_FREE && cache->blocks[index].size >= need)
        {
            found = index;
            break;
        }
    }

    if (found == 0)
    {
        for (index = cache->previous[0]; index != 0;)
        {
            u32 older = cache->previous[index];

            if (cache->blocks[index].stamp == 0)
            {
                s32 size = cache->blocks[index].size;
                cache->previous[cache->next[index]] = older;
                cache->next[cache->previous[index]] = cache->next[index];
                u32 before = cache->blocks[index].previous_block;
                u32 after = cache->blocks[index].next_block;

                if (cache->blocks[before].state == LIB_TEXTURE_BLOCK_FREE)
                {
                    cache->blocks[index].state = LIB_TEXTURE_BLOCK_UNUSED;
                    size += cache->blocks[before].size;
                    cache->blocks[before].size = size;
                    cache->blocks[after].previous_block = before;
                    cache->blocks[before].next_block = after;
                    index = before;
                }

                if (cache->blocks[after].state == LIB_TEXTURE_BLOCK_FREE)
                {
                    cache->blocks[after].state = LIB_TEXTURE_BLOCK_UNUSED;
                    size += cache->blocks[after].size;
                    cache->blocks[index].size = size;
                    cache->blocks[index].next_block = cache->blocks[after].next_block;
                    cache->blocks[cache->blocks[after].next_block].previous_block = index;
                }

                cache->blocks[index].state = LIB_TEXTURE_BLOCK_FREE;

                if (size >= need)
                {
                    found = index;
                    break;
                }
            }

            index = older;
        }
    }

    u32 address;

    if (found != 0)
    {
        address = cache->blocks[found].address;

        if (cache->blocks[found].size - need != 0)
        {
            s32 tries;

            for (tries = 0; tries < LIB_TEXTURE_CACHE_ENTRY_COUNT; tries++)
            {
                if (cache->blocks[cache->unk04].state == LIB_TEXTURE_BLOCK_UNUSED)
                {
                    break;
                }

                cache->unk04 = (cache->unk04 + 1) & 0xFF;
            }

            if (tries == LIB_TEXTURE_CACHE_ENTRY_COUNT)
            {
                return 0;
            }

            u32 spare = cache->unk04;
            cache->unk04 = (spare + 1) & 0xFF;
            cache->blocks[spare].address = cache->blocks[found].address + need;
            cache->blocks[spare].size = cache->blocks[found].size - need;
            cache->blocks[spare].state = LIB_TEXTURE_BLOCK_FREE;
            cache->blocks[found].size = need;
            cache->blocks[cache->blocks[found].next_block].previous_block = spare;
            cache->blocks[spare].next_block = cache->blocks[found].next_block;
            cache->blocks[found].next_block = spare;
            cache->blocks[spare].previous_block = found;
        }

        cache->blocks[found].state = LIB_TEXTURE_BLOCK_USED;
        cache->blocks[found].stamp = cache->stamp;
        cache->blocks[found].id = id;

        if (user != 0 && user->priority >= LIB_TEXTURE_PRIORITY_RECENT)
        {
            cache->next[found] = cache->next[0];
            cache->previous[found] = 0;
            cache->previous[cache->next[0]] = found;
            cache->next[0] = found;
        }
        else
        {
            cache->next[found] = 0;
            cache->previous[found] = cache->previous[0];
            cache->next[cache->previous[0]] = found;
            cache->previous[0] = found;
        }
    }
    else
    {
        return 1;
    }

    s32 width = lib_texture_buffer_width(request, flags);

    cache->entries[found].tag = tag;
    cache->entries[found].tex0 = (u32)((address / GS_VRAM_BLOCK_WORDS) | ((width & ~(GS_BUFFER_WIDTH_PIXELS - 1)) << 8)
                                       | (request->psm << 20))
        | GS_TEX0_TW(request->width_log2) | GS_TEX0_TH(request->height_log2);
    cache->entries[found].user = user;

    if (user != 0)
    {
        s32 priority = user->priority;
        priority -= 2;
        priority = clamp_low(priority, LIB_TEXTURE_PRIORITY_MIN);
        user->priority = priority;
    }

    cache->slot_entries[slot] = found;
    return address;
}

/**
 * @brief Release a texture's block back to the free area, merging it with free neighbours.
 * @param index Cache index of the texture.
 */
void LibTextureCache::release_block(u32 index)
{
    u32 size = blocks[index].size;
    previous[next[index]] = previous[index];
    next[previous[index]] = next[index];
    u32 before = blocks[index].previous_block;
    u32 after = blocks[index].next_block;

    if (blocks[before].state == LIB_TEXTURE_BLOCK_FREE)
    {
        blocks[index].state = LIB_TEXTURE_BLOCK_UNUSED;
        size += blocks[before].size;
        blocks[before].size = size;
        blocks[after].previous_block = before;
        blocks[before].next_block = after;
        index = before;
    }

    if (blocks[after].state == LIB_TEXTURE_BLOCK_FREE)
    {
        blocks[after].state = LIB_TEXTURE_BLOCK_UNUSED;
        blocks[index].size = size + blocks[after].size;
        blocks[index].next_block = blocks[after].next_block;
        blocks[blocks[after].next_block].previous_block = index;
    }

    blocks[index].state = LIB_TEXTURE_BLOCK_FREE;
}

/** @brief Update each render channel when the mesh asks for it. */
void LibModel::update_render_channels()
{
    if (payload != 0 && reinterpret_cast<LibMeshHeader*>(payload)->unk08 != 0)
    {
        LibListSentinel* node = &render_channels.sentinel;

        for (;;)
        {
            node = node->next;

            if (&render_channels.sentinel == node)
            {
                break;
            }

            static_cast<LibRenderChannel*>(node)->update();
        }
    }
}

/** @brief Advance the model; while the resource's first state bit is set, count unk793 up to four and set unk795. */
void LibModel::update()
{
    if (g_hit_test_restart & 1)
    {
        unk780 = 0;
    }

    if (resource != 0 && (resource->unk01 & 1) && unk793 < 4)
    {
        unk793++;
        unk795 = 1;
    }

    LibModelBase::update();
}

extern "C" void* D_001B6660;

/**
 * @brief Return a row of a resident matrix.
 * @param matrix Matrix to read.
 * @param row Row index.
 * @return The row.
 */
static inline const ResidentVector4* resident_matrix_row(const ResidentMatrix* matrix, s32 row)
{
    return &matrix->rows[row];
}

/**
 * @brief Read an image object's unk2c7 flag.
 * @param object Image object.
 * @return The flag byte.
 */
static inline u8 image_object_unk2c7(const ResidentImageObject* object)
{
    // TODO: Read through a u8 accessor for the game's extra andi before the test.
    return object->unk2c7;
}

/**
 * @brief Update the model's packet for its mesh flags: scale and offset the texture coordinates (bit 0), follow the
 *        image object the model's bounding sphere hits (bit 1: its transform relative to the model, the hit object's
 *        position in model space, and the blend state), and copy the second coordinate pair (bit 2).
 * @param model Model.
 * @return The image object hit, or null.
 */
extern "C" s32 func_004A76D0(LibModel* model)
{
    LibModelPacket* packet;
    u16 flags;
    ResidentImageObject* hit;
    flags = reinterpret_cast<LibMeshHeader*>(model->payload)->unk54;
    packet = reinterpret_cast<LibModelPacket*>(reinterpret_cast<u32>(&model->draw_packet) | EE_UNCACHED_ACCELERATED);
    hit = 0;

    if (flags & 1)
    {
        const LibVector4* scale = D_00508210;
        const LibVector4* offset = D_00508220;
        LibVector4 value;
        *(unsigned __int128*)&value = *(const unsigned __int128*)scale;
        value.x *= model->unk7c0;
        value.y *= model->unk7c4;
        *(unsigned __int128*)&packet->unk270 = *(unsigned __int128*)&value;
        *(unsigned __int128*)&value = *(const unsigned __int128*)offset;
        value.x += *(float*)&model->unk7c8[0];
        value.y += *(float*)&model->unk7c8[1];
        *(unsigned __int128*)&packet->unk280 = *(unsigned __int128*)&value;
    }

    if (flags & 2)
    {
        model->unk780 = reinterpret_cast<u32>(hit = resident_update_list_hit_test(static_cast<ResidentUpdateList*>(D_001B6660), model->light_mask,
                                            reinterpret_cast<const ResidentVector4*>(&model->bounding_sphere),
                                            reinterpret_cast<ResidentImageObject*>(model->unk780)));

        if (hit != 0)
        {
            LibMatrix44Value view;
            LibVector4 position;
            vu0_multiply_matrix(&view, &hit->unk270, &model->transform);
            ee_transpose_matrix(&packet->unk2c0, &view);
            position.x = resident_matrix_row(&hit->transform, 0)->w;
            position.y = resident_matrix_row(&hit->transform, 1)->w;
            position.z = resident_matrix_row(&hit->transform, 2)->w;
            position.w = 1.0f;
            const LibMatrix44Value& transform = model->transform;
            view = func_004CF0B0(transform);
            vu0_dot_matrix_rows(&view, &position, &packet->unk2b0);
            *(u32*)&packet->unk290[8] = image_object_unk2c7(hit) ? 0 : 0x20;

            if (!hit->unk2c6)
            {
                model->unk796 = 1;
            }
            else
            {
                model->unk796 = 2;
            }

            if (!model->unk797_6)
            {
                *(u32*)&packet->unk250[8] = 1;
                model->unk797_6 = 1;

                if (model->unk793 < 4)
                {
                    model->unk793++;
                    model->unk795 = 1;
                }
            }
        }
        else
        {
            if (model->unk797_6)
            {
                *(u32*)&packet->unk250[8] = 0;
                model->unk796 = 0;
                model->unk797_6 = 0;

                if (model->unk793 < 4)
                {
                    model->unk793++;
                    model->unk795 = 1;
                }
            }

            if (*(u32*)model->unk784)
            {
                model->unk88 &= ~*(u32*)model->unk784;
                *(u32*)model->unk784 = 0;
            }
        }
    }

    if (flags & 4)
    {
        ((float*)&packet->unk270)[2] = *(float*)&model->unk7c8[2];
        ((float*)&packet->unk270)[3] = *(float*)&model->unk7c8[3];
        ((float*)&packet->unk280)[2] = *(float*)&model->unk7c8[4];
        ((float*)&packet->unk280)[3] = *(float*)&model->unk7c8[5];
    }

    return reinterpret_cast<s32>(hit);
}

/**
 * @brief Refresh the model's packet header from its flags and the camera's TEST register.
 * @param model Model.
 * @param camera Camera.
 */
extern "C" void func_004A7AC0(LibModel* model, const LibCamera* camera)
{
    LibModelPacketHeader* header = (LibModelPacketHeader*)((u32)&model->draw_packet | EE_UNCACHED_ACCELERATED);

    model->unk59d_0 = 0;

    if (model->unk797_0)
    {
        header->unk118 = -1.0f;
        header->unk11c = 1;
    }
    else
    {
        header->unk118 = 1.0f;
        header->unk11c = 0;
    }

    header->unk120 = model->unk59d_1;

    if (model->unk798_2)
    {
        header->test = (lib_model_test_register(model, camera) & ~0x60000) | 0x20000;
    }
    else
    {
        header->test = lib_model_test_register(model, camera);
    }

    if (model->unk638)
    {
        header->unk250 = 0x190;
        header->unk254 = 0x210;
    }
    else
    {
        header->unk250 = 0x220;
        header->unk254 = 0x2D0;
    }
}

/**
 * @brief Number the mesh's parts in their uncached view and copy each into the model's part table.
 * @param model Model whose resource holds the mesh.
 */
extern "C" void func_004A7C20(LibModel* model)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));
    s32* items = reinterpret_cast<s32*>(reinterpret_cast<u8*>(mesh) + mesh->unk38);
    s32 count;
    s32* offsets = items + 1;

    if (mesh->unk38 == 0)
    {
        return;
    }

    count = *items;

    for (s32 i = 0; i < count; i++)
    {
        LibModelPart* source = reinterpret_cast<LibModelPart*>((u32)(reinterpret_cast<u8*>(mesh) + *offsets * 16) | UNCACHED_SEGMENT);
        source->slot = i + 1;
        unsigned __int128* to = reinterpret_cast<unsigned __int128*>(static_cast<LibModelPart*>(model->parts) + i);
        unsigned __int128* from = reinterpret_cast<unsigned __int128*>(source);

        for (s32 j = 0; j < sizeof(LibModelPart) / 16; j++)
        {
            *to++ = *from++;
        }

        offsets++;
    }
}

/**
 * @brief Number the mesh's parts in their uncached view and copy each into the model's part table through its uncached
 * view.
 * @param model Model whose resource holds the mesh.
 */
extern "C" void func_004A7D50(LibModel* model)
{
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_payload(model->resource));
    s32* items = reinterpret_cast<s32*>(reinterpret_cast<u8*>(mesh) + mesh->unk38);
    s32 count;
    s32* offsets = items + 1;

    if (mesh->unk38 == 0)
    {
        return;
    }

    count = *items;

    for (s32 i = 0; i < count; i++)
    {
        LibModelPart* source = reinterpret_cast<LibModelPart*>((u32)(reinterpret_cast<u8*>(mesh) + *offsets * 16) | UNCACHED_SEGMENT);
        source->slot = i + 1;
        unsigned __int128* to = reinterpret_cast<unsigned __int128*>((u32)(static_cast<LibModelPart*>(model->parts) + i) | UNCACHED_SEGMENT);
        unsigned __int128* from = reinterpret_cast<unsigned __int128*>(source);

        for (s32 j = 0; j < sizeof(LibModelPart) / 16; j++)
        {
            *to++ = *from++;
        }

        offsets++;
    }
}

/** @brief Allocate and fill the model's packets from its mesh. */
void LibModel::build_packets()
{
    if (resource == 0)
    {
        return;
    }

    u8* data = payload = lib_resource_payload(resource);
    LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(data);
    s32 part_count = mesh->part_count;

    if (uses_payload_override && packet != 0)
    {
        return;
    }

    if (unk793 < 4)
    {
        unk793++;
    }

    delete packet;
    s32 size = part_count * LIB_MODEL_PART_QWORDS + LIB_MODEL_PACKET_FIXED_QWORDS + get_extra_packet_size();

    if (D_001B659C != 0)
    {
        packet = resident_heap_allocate(D_001B659C, size * 16);
    }
    else
    {
        packet = malloc_guess(size * 16);
    }

    if (packet == 0)
    {
        return;
    }

    s32 item_count;
    s32 base_size;

    s32* items = reinterpret_cast<s32*>(data + mesh->unk38);

    if (mesh->unk38 != 0)
    {
        item_count = *items;
        base_size = item_count * LIB_MODEL_BASE_QWORDS_PER_ITEM + LIB_MODEL_BASE_FIXED_QWORDS;
    }
    else
    {
        base_size = LIB_MODEL_BASE_FIXED_QWORDS;
    }

    delete base_packet;

    if (D_001B659C != 0)
    {
        base_packet = resident_heap_allocate(D_001B659C, base_size * 16);
    }
    else
    {
        base_packet = malloc_guess(base_size * 16);
    }

    if (base_packet != 0)
    {
        packet_chains[0].tags[0][0] = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(base_packet) + LIB_MODEL_PACKET_HEADER_SIZE);
        packet_chains[1].tags[0][0] = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(base_packet) + LIB_MODEL_PACKET_HEADER_SIZE);

        if (mesh->unk38 != 0)
        {
            delete unk720;

            if (D_001B659C != 0)
            {
                unk720 = resident_heap_allocate(D_001B659C,
                    (static_cast<u32>(item_count * LIB_MODEL_PART_SIZE) / 16 + LIB_MODEL_TABLE_HEADER_QWORDS) * 16);
            }
            else
            {
                unk720 = malloc_guess((static_cast<u32>(item_count * LIB_MODEL_PART_SIZE) / 16 + LIB_MODEL_TABLE_HEADER_QWORDS) * 16);
            }

            if (unk720 == 0)
            {
                goto failed;
            }

            parts = static_cast<u8*>(unk720) + LIB_MODEL_PACKET_HEADER_SIZE;
            func_004A7C20(this);
        }

        delete texture_uploads;

        if (D_001B659C != 0)
        {
            texture_uploads = static_cast<LibTextureUpload*>(
                resident_heap_allocate(D_001B659C, (mesh->unk40 * 2 + 8) * sizeof(LibTextureUpload)));
        }
        else
        {
            texture_uploads = static_cast<LibTextureUpload*>(malloc_guess((mesh->unk40 * 2 + 8) * sizeof(LibTextureUpload)));
        }

        if (texture_uploads != 0)
        {
            for (s32 texture = 0; texture < mesh->unk40 + 1; texture++)
            {
                for (s32 slot = 1; slot <= 2; slot++)
                {
                    s32 index = texture * 2 + slot;
                    *reinterpret_cast<unsigned __int128*>(&texture_uploads[index]) = 0;
                    *reinterpret_cast<unsigned __int128*>(&texture_uploads[index].mscal) = 0;
                    texture_uploads[index].unpack = VIF_UNPACK(VIF_UNPACK_V4_32, 5, 0x60);
                    texture_uploads[index].mscal = VIF_MSCALF(reinterpret_cast<u32>(D_678) >> 3);
                    texture_uploads[index].gif_tag = 4 | GIF_TAG_EOP | GIF_TAG_NREG(1);
                    texture_uploads[index].gif_registers = GIF_REGISTER_AD;
                    texture_uploads[index].trxpos.data = 0;
                    texture_uploads[index].trxpos.address = GS_REGISTER_TRXPOS;
                    texture_uploads[index].trxdir.data = 0;
                    texture_uploads[index].trxdir.address = GS_REGISTER_TRXDIR;
                }
            }

            for (s32 index = 0; index < 0x20; index++)
            {
                unk728[index] = 0;
            }

            s32 count = 0;
            *reinterpret_cast<u64*>(&chain[count]) = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(base_packet) + LIB_MODEL_PACKET_HEADER_SIZE);
            count++;
            before_packet_size = get_before_packet_size();

            if (before_packet_size != 0)
            {
                delete before_packet;

                if (D_001B659C != 0)
                {
                    before_packet = resident_heap_allocate(D_001B659C, (before_packet_size + LIB_MODEL_EXTRA_BLOCK_QWORDS) * 16);
                }
                else
                {
                    before_packet = malloc_guess((before_packet_size + LIB_MODEL_EXTRA_BLOCK_QWORDS) * 16);
                }

                if (before_packet == 0)
                {
                    goto failed;
                }

                *reinterpret_cast<u64*>(&chain[count]) = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(before_packet) + LIB_MODEL_PACKET_HEADER_SIZE);
                count++;
            }

            *reinterpret_cast<u64*>(&chain[count]) = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(packet) + LIB_MODEL_PACKET_HEADER_SIZE);
            count++;
            after_packet_size = get_after_packet_size();

            if (after_packet_size != 0)
            {
                delete after_packet;

                if (D_001B659C != 0)
                {
                    after_packet = resident_heap_allocate(D_001B659C, (after_packet_size + LIB_MODEL_EXTRA_BLOCK_QWORDS) * 16);
                }
                else
                {
                    after_packet = malloc_guess((after_packet_size + LIB_MODEL_EXTRA_BLOCK_QWORDS) * 16);
                }

                if (after_packet == 0)
                {
                    goto failed;
                }

                *reinterpret_cast<u64*>(&chain[count]) = DMA_TAG(0, DMA_TAG_ID_CALL, static_cast<u8*>(after_packet) + LIB_MODEL_PACKET_HEADER_SIZE);
                count++;
            }

            *reinterpret_cast<u64*>(&chain[count]) = DMA_TAG_ID_END;
            FlushCache(0);
            unk77c = part_count;
            return;
        }
    }

failed:
    delete packet;
    packet = 0;
    delete base_packet;
    base_packet = 0;
    delete unk720;
    unk720 = 0;
    delete unk720;
    unk720 = 0;
    delete before_packet;
    before_packet = 0;
    delete after_packet;
    after_packet = 0;
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Release the channels and packets, then destroy the model. */
LibModel::~LibModel()
{
    LibListSentinel* next = render_channels.sentinel.next;

    for (;;)
    {
        if (&render_channels.sentinel == next)
        {
            break;
        }

        LibRenderChannel* channel = static_cast<LibRenderChannel*>(next);
        next = next->next;
        render_channels.unlink(channel);
        delete channel;
    }

    delete packet;
    delete override_packets[0];
    delete override_packets[1];
    delete base_packet;
    delete texture_uploads;
    delete unk768;
    delete unk76c;
    delete unk770;
    delete unk720;
    delete before_packet;
    delete after_packet;
}

/** @brief Construct an empty model. */
LibModel::LibModel()
    : base_packet(0), packet(0), texture_uploads(0), unk720(0), parts(0), unk768(0), unk76c(0), unk770(0), unk77c(0),
      unk780(0), payload(0), unk790(0), unk791(0), draw_bucket_choice(0), unk793(0), packet_set(0), unk795(0),
      unk796(0), unk797_0(0), unk797_1(0), unk797_2(0), uses_payload_override(0), unk797_5(0), unk797_6(0),
      unk797_7(0), unk798_0(0), unk798_2(0)
{
    source = 0;
    set_type_id(0x100);
    unk5a1 = 0;
    packet_chains[0].tags[2][0] = DMA_TAG_ID_END;
    packet_chains[1].tags[2][0] = DMA_TAG_ID_END;
    override_packets[0] = 0;
    override_packets[1] = 0;
    unk7c0 = 1.0f;
    unk7c4 = 1.0f;
    unk7c8[0] = 0;
    unk7c8[1] = 0;
    unk7c8[2] = 0;
    unk7c8[3] = 0;
    unk7c8[4] = 0;
    unk7c8[5] = 0;

    for (s32 index = 0; index < 0x20; index++)
    {
        unk748[index] = 0;
    }

    shadow_lights.count = 0;
    before_packet = 0;
    after_packet = 0;
    box_cull_enabled = 0;
    FlushCache(0);
}

/**
 * @brief Report the base channel's empty entry set.
 * @return Zero.
 */
s32 LibRenderChannel::get_entry_count()
{
    return 0;
}

/**
 * @brief Provide the base channel's empty entry lookup.
 * @param index Entry index; unused in the base channel.
 * @return Null.
 */
void* LibRenderChannel::get_entry(s32 index)
{
    return 0;
}
