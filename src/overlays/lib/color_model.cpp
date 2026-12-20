#include "include_asm.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/frame_capture.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/particle_step_vu0.h"

#define LIB_BLEND_MODE_FADE 2

/**
 * @brief Turn fogging on or off.
 * @param enabled Nonzero for fog.
 */
void LibColorModel::set_fog_enabled(u8 enabled)
{
    fog_enabled = enabled;
}

/** @brief Set the inherited state byte to two when blending is enabled. */
void LibBlendTransform::set_default_draw_bucket()
{
    draw_bucket = blend_mode ? 2 : 0;
}

/**
 * @brief Fade the model near the camera. Below one it blends with the value as alpha, otherwise opaque.
 * @param value Distance in front of the camera over the fade range, clamped to one.
 * @param mode Two from Lib's caller; unused here.
 * @return Whether the value is negative.
 */
s32 LibColorModel::set_fade_alpha(float value, float mode)
{
    LibVector4 modulation;

    if (value < 0.0f)
    {
        return 1;
    }

    if (value < 1.0f)
    {
        set_blend_mode(LIB_BLEND_MODE_FADE);
        copy_vector(&modulation, &color_modulation);
        modulation.w = value;
        copy_vector(&color_modulation, &modulation);
        update_combined_color_factor();
    }
    else
    {
        set_blend_mode(0);
        copy_vector(&modulation, &color_modulation);
        modulation.w = 1.0f;
        copy_vector(&color_modulation, &modulation);
        update_combined_color_factor();
    }

    return 0;
}

/** @brief Unlink this copy from its original's copies and queue it for release. */
void LibColorModel::release_clone()
{
    LibColorModel* node = original;

    if (node == 0)
    {
        return;
    }

    LibColorModel* previous = 0;

    for (;;)
    {
        LibColorModel* next = node->next_clone;

        if (next == 0)
        {
            break;
        }

        if (next == this)
        {
            previous = node;
            break;
        }

        node = next;
    }

    if (previous != 0)
    {
        previous->next_clone = next_clone;
    }

    original = 0;
    next_clone = 0;
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Link a copy to this model as the last of its clones.
 * @param copy Copy to link.
 */
void LibColorModel::add_clone(LibColorModel* copy)
{
    copy->original = this;
    LibColorModel* node = this;

    for (;;)
    {
        LibColorModel* next = node->next_clone;

        if (next == 0)
        {
            node->next_clone = copy;
            break;
        }

        node = next;
    }
}

/**
 * @brief Update the transform. A clone takes its original's color state and its layer's display manager, and a
 * model with LIB_DRAW_FOLLOW_CAMERA follows the camera across the ground.
 */
void LibColorModel::update()
{
    LibTransform::update();
    LibColorModel* source = original;

    if (source != 0)
    {
        light_mask = source->light_mask;
        set_fog_enabled(source->fog_enabled);
        sets_alpha_bit = source->sets_alpha_bit;
        dest_alpha_test = source->dest_alpha_test;
        header_dirty = 1;
        copy_vector(&base_color_factor, &source->base_color_factor);
        copy_vector(&color_modulation, &source->color_modulation);
        copy_vector(&combined_color_factor, &source->combined_color_factor);
        set_blend_mode(source->blend_mode);
        LibTransform::copy_offset_transform_state(source);
        display_manager = reinterpret_cast<LibSceneLayerTable*>(owner)->get_display_manager(layer);
    }

    if (draw_flags & LIB_DRAW_FLAG_0020)
    {
        if (func_004DA0F0() >= 0.5f)
        {
            draw_flags &= ~LIB_DRAW_FLAG_0040;
        }
        else
        {
            draw_flags |= LIB_DRAW_FLAG_0040;
        }
    }

    if (draw_flags & LIB_DRAW_FOLLOW_CAMERA)
    {
        LibCamera* camera;

        if (display_manager != 0)
        {
            camera = static_cast<LibCamera*>(display_manager->current_display);
        }
        else
        {
            camera = static_cast<LibCamera*>(g_display_manager->current_display);
        }

        if (camera != 0)
        {
            if (camera->matrix_ready == 0)
            {
                camera->update_transform_matrix();
            }

            const LibMatrix44Value* matrix = camera->get_transform_matrix();
            set_translation(matrix->m[0][3], translation.y, matrix->m[2][3]);
        }
    }
}

/**
 * @brief Copy another model's color state, blend mode and offset transform.
 * @param source Model to copy.
 */
void LibColorModel::copy_color_state(const LibColorModel* source)
{
    light_mask = source->light_mask;
    set_fog_enabled(source->fog_enabled);
    sets_alpha_bit = source->sets_alpha_bit;
    dest_alpha_test = source->dest_alpha_test;
    header_dirty = 1;
    copy_vector(&base_color_factor, &source->base_color_factor);
    copy_vector(&color_modulation, &source->color_modulation);
    copy_vector(&combined_color_factor, &source->combined_color_factor);
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

/** @brief Detach and destroy the model's clones, then detach and queue the model. */
void LibColorModel::destroy()
{
    if (next_clone != 0)
    {
        lib_object_detach_owner(next_clone);
        next_clone->destroy();
        next_clone = 0;
    }

    LibTransformOwner::destroy();
}

/** @brief Detach and delete the model's clones. */
LibColorModel::~LibColorModel()
{
    if (next_clone != 0)
    {
        lib_object_detach_owner(next_clone);
        delete next_clone;
        next_clone = 0;
    }
}

/** @brief Initialize the color state and clear the draw packet. */
LibColorModel::LibColorModel()
{
    LibModelPacket* packet = reinterpret_cast<LibModelPacket*>(reinterpret_cast<u32>(&draw_packet) & 0x0FFFFFFF);

    memset_guess(packet, 0, sizeof(LibModelPacket));
    set_vector(reinterpret_cast<LibVector4*>(&packet->unk10), 255.0f, 255.0f, 255.0f, 255.0f);
    set_vector(reinterpret_cast<LibVector4*>(&packet->unke0), 1.0f, 1.0f, 1.0f, 1.0f);
    build_pass = 0;
    packet->unk00[0] = 0;
    packet->unk00[1] = 0;
    packet->unk00[2] = 0;
    packet->unpack = VIF_UNPACK(VIF_UNPACK_V4_32, 0x2F, 0);
    packet->mscal = VIF_MSCAL(reinterpret_cast<u32>(D_238) >> 3);
    packet->unk304[0] = 0;
    packet->unk304[1] = 0;
    packet->unk304[2] = 0;
    packet->frame_alpha = 0;
    packet->frame_alpha_address = GS_REGISTER_FBA_1;
    packet->unkf0 = 0;
    packet->test = *reinterpret_cast<u32*>(&g_display->buffers[0].environment.context1.test) & ~0xC000;
    packet->test_address = GS_REGISTER_TEST_1;
    func_004CFF80(reinterpret_cast<LibMatrix44Value*>(&packet->unka0));
    set_vector(&base_color_factor, 1.0f, 1.0f, 1.0f, 1.0f);
    set_vector(&combined_color_factor, 1.0f, 1.0f, 1.0f, 1.0f);
    set_vector(&color_modulation, 1.0f, 1.0f, 1.0f, 1.0f);
    header_dirty = 1;
    color_dirty = 1;
    fog_enabled = 0;
    light_mask = 0;
    dest_alpha_test = 0;
    sets_alpha_bit = g_renderer_extra_enabled;
    original = 0;
    next_clone = 0;
}

/** @brief Leave the matrix uninitialized. */
inline LibModelPacketMatrix::LibModelPacketMatrix()
{
}

extern LibImageRegistry* g_image_registry;

/** @brief Let go of the textures of every image the resource holds. */
void LibRenderResource::release_textures()
{
    bool reset = false;

    if (unk00)
    {
        LibRenderDataRecord* record = static_cast<LibRenderDataRecord*>(get_data());

        do
        {
            if (record->storage_kind != RENDER_DATA_SHARED && record->storage_kind != RENDER_DATA_OFFSET)
            {
                LibImageDataHeader* image;

                if (record->data)
                {
                    image = static_cast<LibImageDataHeader*>(record->data);
                }
                else
                {
                    image = reinterpret_cast<LibImageDataHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
                }

                g_image_registry->cursor = g_image_registry->count - 1;
                u32 first_key = image->first_key;
                u32 second_key = image->second_key;
                LibRenderResource* resource;

                reset = true;

                while ((resource = g_image_registry->next_entry()) != 0)
                {
                    for (LibRenderDataRecord* other = static_cast<LibRenderDataRecord*>(resource->get_data()); other != 0;
                         other = static_cast<LibRenderDataRecord*>(resource->resolve_offset(&other->next_offset)))
                    {
                        if (other->storage_kind == RENDER_DATA_SHARED || other->storage_kind == RENDER_DATA_OFFSET)
                        {
                            continue;
                        }

                        if (other->key0c == second_key && other->key08 == first_key)
                        {
                            other->resolved_data = 0;
                        }
                    }
                }
            }

            record = static_cast<LibRenderDataRecord*>(resolve_offset(&record->next_offset));
        } while (record != 0);
    }

    if (reset)
    {
        g_texture_cache->reset();
        return;
    }

    for (LibRenderDataRecord* record = static_cast<LibRenderDataRecord*>(get_data()); record != 0;
         record = static_cast<LibRenderDataRecord*>(resolve_offset(&record->next_offset)))
    {
        if (record->storage_kind == RENDER_DATA_SHARED || record->storage_kind == RENDER_DATA_OFFSET)
        {
            continue;
        }

        LibImageDataHeader* image;

        if (record->data)
        {
            image = static_cast<LibImageDataHeader*>(record->data);
        }
        else
        {
            image = reinterpret_cast<LibImageDataHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
        }

        g_texture_cache->detach_user(image->first_key, image->second_key);
    }

    for (s32 i = 0;; i++)
    {
        LibImageDataHeader* image = static_cast<LibImageDataHeader*>(find_child_data(i));

        if (image == 0)
        {
            break;
        }

        g_texture_cache->detach_user(image->first_key, image->second_key);
    }
}

/**
 * @brief Find a registered image record by its image's two keys, searching the newest resources first, and mark its
 * resource as used.
 * @param first_key First key of the image.
 * @param second_key Second key of the image.
 * @return The record, or null when no resource holds the image.
 */
LibRenderDataRecord* func_00448910(u32 first_key, u32 second_key)
{
    LibRenderResource* resource;

    g_image_registry->cursor = g_image_registry->count - 1;

    while ((resource = g_image_registry->next_entry()) != 0)
    {
        for (LibRenderDataRecord* record = static_cast<LibRenderDataRecord*>(resource->get_data()); record != 0;
             record = static_cast<LibRenderDataRecord*>(resource->resolve_offset(&record->next_offset)))
        {
            if (record->storage_kind == RENDER_DATA_SHARED || record->storage_kind == RENDER_DATA_OFFSET)
            {
                continue;
            }

            LibImageDataHeader* image;

            if (record->data)
            {
                image = static_cast<LibImageDataHeader*>(record->data);
            }
            else
            {
                image = reinterpret_cast<LibImageDataHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
            }

            if (image->second_key == second_key && image->first_key == first_key)
            {
                resource->unk00 = 1;
                return record;
            }
        }
    }

    return 0;
}

/**
 * @brief Find an image by its two keys, skipping one resource: MLPS images are layer render targets, LATF the
 * renderer's first pass target, and the rest are searched in the registered resources, newest first.
 * @param skip Resource not to search.
 * @param first_key First key of the image (its tag).
 * @param second_key Second key of the image (the layer for MLPS).
 * @return The image header for MLPS and LATF, otherwise the record holding the image, or null.
 */
void* func_00448A10(void* skip, u32 first_key, u32 second_key)
{
    if (first_key == LIB_TEXTURE_TAG_MLPS)
    {
        return &static_cast<LibRenderer*>(g_renderer)->layers[second_key - 1].unk08;
    }

    if (first_key == LIB_TEXTURE_TAG_LATF)
    {
        return reinterpret_cast<u8*>(static_cast<LibRenderer*>(g_renderer)->unk4458) + 0xA8;
    }

    LibRenderResource* resource;

    g_image_registry->cursor = g_image_registry->count - 1;

    while ((resource = g_image_registry->next_entry()) != 0)
    {
        if (resource == skip)
        {
            continue;
        }

        for (LibRenderDataRecord* record = static_cast<LibRenderDataRecord*>(resource->get_data()); record != 0;
             record = static_cast<LibRenderDataRecord*>(resource->resolve_offset(&record->next_offset)))
        {
            if (record->storage_kind == RENDER_DATA_SHARED || record->storage_kind == RENDER_DATA_OFFSET)
            {
                continue;
            }

            LibImageDataHeader* image;

            if (record->data)
            {
                image = static_cast<LibImageDataHeader*>(record->data);
            }
            else
            {
                image = reinterpret_cast<LibImageDataHeader*>(reinterpret_cast<u8*>(record) + sizeof(LibRenderDataRecord) + sizeof(LibResourceChunkHeader));
            }

            if (image->second_key == second_key && image->first_key == first_key)
            {
                resource->unk00 = 1;
                return record;
            }
        }
    }

    return 0;
}
