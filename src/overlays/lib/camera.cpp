#include "angle.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

static inline void lib_get_transform_translation(FieldVec4B& result, const LibTransform& object);

static inline float lib_vector_length(const FieldVec4B& vector);

/**
 * @brief Compute the xyz vector length.
 * @param vector Vector to measure.
 * @return Vector length.
 */
static inline float lib_vector_length(const FieldVec4B& vector)
{
    FieldVec4A result;
    vu0_length_xyz(&result, &vector);
    return result.x;
}

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

/** @brief Clear the manager camera reference, then detach and queue the transform. */
void LibCamera::destroy()
{
    LibDisplayManager* manager = static_cast<LibDisplayManager*>(owner);

    if (manager != 0 && manager->current_display == this)
    {
        manager->current_display = 0;
    }

    LibTransformOwner::destroy();
}

/**
 * @brief Initialize viewport bounds and default projection settings.
 * @param context Resident viewport context.
 */
void LibCamera::initialize_projection(const LibCameraContext* context)
{
    horizontal_fov = 0.7853982f;
    s32 half_height = context->display_area.height / 2;
    s32 half_width = context->display_area.width / 2;
    screen_min.x = GS_COORDINATE_CENTRE - half_width;
    screen_min.y = GS_COORDINATE_CENTRE - half_height;
    screen_min.z = 100.0f;
    screen_min.w = 1.0f;
    screen_max.x = GS_COORDINATE_CENTRE + half_width;
    screen_max.y = GS_COORDINATE_CENTRE + half_height;
    screen_max.z = 16770000.0f;
    screen_max.w = 1.0f;
    unk3c8 = 10;
    unk3cc = 16770000;
    unk3d2 = 1;
    centre_x = 2048.0f;
    centre_y = 2048.0f;
    pixel_aspect = (1.3333334f * (1.0714285f * context->display_area.height)) / context->display_area.width;
    width_scale = 1.0f;
    unk270 = 1.0f;
}

/** @brief Upload the camera's clip geometry into VU0 data memory. */
void LibCamera::upload_clip_geometry() const
{
    vu0_upload_clip_geometry(clip_points, clip_normals);
}

/**
 * @brief Load the camera's transform into VU0 (microprogram 0x1F0) and build its screen clip data.
 * @param camera Camera to upload.
 */
extern "C" void func_004E1670(LibCamera* camera)
{
    vu0_start_microprogram_1f0_vf5_vf8(&camera->transform);
    FieldVec4B points[10];
    float inverse_aspect = 1.0f / camera->pixel_aspect;
    float half_width = 0.5f * (camera->screen_max.x - camera->screen_min.x);
    float half_height = inverse_aspect * (0.5f * (camera->screen_max.y - camera->screen_min.y));
    float edge = 2040.0f * inverse_aspect;

    points[0].x = -half_width;
    points[0].y = -half_height;
    points[0].z = camera->projection_distance;
    points[1].x = half_width;
    points[1].y = -half_height;
    points[1].z = camera->projection_distance;
    points[2].x = half_width;
    points[2].y = half_height;
    points[2].z = camera->projection_distance;
    points[3].x = -half_width;
    points[3].y = half_height;
    points[3].z = camera->projection_distance;
    points[4].set(points[0]);
    points[4].z = camera->screen_min.z;
    points[5].x = 0.0f;
    points[5].y = 0.0f;
    points[5].z = camera->screen_max.z;
    points[6].x = -2040.0f;
    points[6].y = -edge;
    points[6].z = camera->projection_distance;
    points[7].x = 2040.0f;
    points[7].y = -edge;
    points[7].z = camera->projection_distance;
    points[8].x = 2040.0f;
    points[8].y = edge;
    points[8].z = camera->projection_distance;
    points[9].x = -2040.0f;
    points[9].y = edge;
    points[9].z = camera->projection_distance;
    vu0_transform_clip_points(points);
    vu0_store_clip_points(camera->clip_points);
    vu0_build_side_clip_normals(camera->clip_normals);
    vu0_build_end_clip_normals(camera->clip_normals);
}

/**
 * @brief Build the local perspective volume for visibility tests.
 * @param volume Destination volume.
 */
void LibCamera::build_projection_volume(LibProjectionVolume* volume) const
{
    FieldVec4A transverse_axis;
    FieldVec4A depth_axis;
    volume->origin = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    transverse_axis.x = -1.0f;
    transverse_axis.y = 0.0f;
    transverse_axis.z = 0.0f;
    transverse_axis.w = 1.0f;
    volume->near_half_width = (screen_min.z * (0.5f * (screen_max.x - screen_min.x))) / projection_distance;
    volume->x_axis = transverse_axis;
    float inverse_aspect = 1.0f / pixel_aspect;
    transverse_axis.x = 0.0f;
    transverse_axis.y = -1.0f;
    transverse_axis.z = 0.0f;
    transverse_axis.w = 1.0f;
    volume->near_half_height = (screen_min.z * (inverse_aspect * (0.5f * (screen_max.y - screen_min.y)))) /
                             projection_distance;
    volume->y_axis = transverse_axis;
    depth_axis.x = 0.0f;
    depth_axis.y = 0.0f;
    depth_axis.z = 1.0f;
    depth_axis.w = 1.0f;
    volume->z_axis = depth_axis;
    volume->near_distance = screen_min.z;
    volume->far_distance = screen_max.z;
    volume->update_coefficients();
}

/**
 * @brief Read the configured far and near fog factors.
 * @param far_factor Receives the far fog factor.
 * @param near_factor Receives the near fog factor.
 */
void LibCamera::get_fog_factors(float* far_factor, float* near_factor) const
{
    *far_factor = far_fog_factor;
    *near_factor = near_fog_factor;
}

/** @brief Update the transform and extract its rotation components. */
void LibCamera::update_transform_matrix()
{
    LibLookAtTransform::update_transform_matrix();
    func_004CEBA0(rotation_angles, get_transform_matrix());
}

/** @brief Update camera state and its attached-transform distance. */
void LibCamera::update()
{
    unk63 = 0;
    LibTransform::update();
    transform_dirty = 1;

    if (static_cast<LibDisplayManager*>(owner)->current_display == this)
    {
        update_projection();
    }

    if (look_at_target != 0 && unk3d3 != 0)
    {
        FieldVec4B attached_position;
        FieldVec4B difference;
        lib_get_transform_translation(attached_position, *look_at_target);
        lib_get_transform_translation(difference, *this);
        difference -= attached_position;
        unk244 = lib_vector_length(difference);
    }
}

/**
 * @brief Set the perspective fog mapping coefficients directly.
 * @param offset Constant fog coefficient.
 * @param reciprocal_scale Reciprocal-distance fog coefficient.
 */
void LibCamera::set_fog_coefficients(float offset, float reciprocal_scale)
{
    fog_offset = offset;
    fog_reciprocal_scale = reciprocal_scale;
}

/**
 * @brief Read the perspective fog mapping coefficients.
 * @param offset Receives the constant fog coefficient.
 * @param reciprocal_scale Receives the reciprocal-distance fog coefficient.
 */
void LibCamera::get_fog_coefficients(float* offset, float* reciprocal_scale) const
{
    *offset = fog_offset;
    *reciprocal_scale = fog_reciprocal_scale;
}

/**
 * @brief Set the near fog-distance fraction and recompute fog coefficients.
 * @param fraction Fraction of the configured distance range.
 */
void LibCamera::set_near_fog_fraction(float fraction)
{
    near_fog_fraction = fraction;
    update_fog_coefficients(far_fog_factor, near_fog_factor);
}

/**
 * @brief Set the far fog-distance fraction and recompute fog coefficients.
 * @param fraction Fraction of the configured distance range.
 */
void LibCamera::set_far_fog_fraction(float fraction)
{
    far_fog_fraction = fraction;
    update_fog_coefficients(far_fog_factor, near_fog_factor);
}

/**
 * @brief Set the fog color, factors and distance range, then recompute the perspective coefficients.
 * @param color Packed RGB fog color.
 * @param far_factor Fog factor at the far distance.
 * @param near_factor Fog factor at the near distance.
 * @param near_distance Near fog distance.
 * @param far_distance Far fog distance.
 */
void LibCamera::set_fog(u32 color, float far_factor, float near_factor, float near_distance, float far_distance)
{
    fog_color = color;
    far_fog_factor = far_factor;
    near_fog_factor = near_factor;
    far_fog_distance = far_distance;
    near_fog_distance = near_distance;
    update_fog_coefficients(far_factor, near_factor);
}

/** @brief Store unk530 in the packet at unk558 and queue the packet at unk860 for VIF1 DMA. */
void LibCamera::func_004E1E70()
{
    *reinterpret_cast<u64*>(unk558 + 0x90) = fog_color;
    ee_sync();
    resident_dma_queue_push(g_vif1_dma_queue, unk860);
}

/**
 * @brief Copy camera settings, the attached transform and inherited transform state.
 * @param source Camera to copy.
 */
void LibCamera::copy_camera(const LibCamera* source)
{
    copy_view_and_fog(source);
    look_at_target = source->look_at_target;
    LibTransform::copy_offset_transform_state(source);
}

/**
 * @brief Copy the camera's view and fog settings.
 * @param source Camera to copy.
 */
void LibCamera::copy_view_and_fog(const LibCamera* source)
{
    unk3c8 = source->unk3c8;
    unk3cc = source->unk3cc;
    pixel_aspect = source->pixel_aspect;
    screen_min = source->screen_min;
    screen_max = source->screen_max;
    centre_x = source->centre_x;
    centre_y = source->centre_y;
    unk3d2 = source->unk3d2;
    width_scale = source->width_scale;
    unk254 = source->unk254;
    unk270 = source->unk270;
    unk3d1 = source->unk3d1;
    horizontal_fov = source->horizontal_fov;
    unk3d3 = source->unk3d3;
    unk244 = source->unk244;
    unk24c = source->unk24c;
    mode = source->mode;
    anchor = source->anchor;
    unk260 = source->unk260;
    unk264 = source->unk264;
    unk268 = source->unk268;
    unk26c = source->unk26c;
    fog_color = source->fog_color;
    float near_factor = source->near_fog_factor;
    float far_factor = source->far_fog_factor;
    far_fog_factor = far_factor;
    near_fog_factor = near_factor;
    near_fog_distance = source->near_fog_distance;
    far_fog_distance = source->far_fog_distance;
    near_fog_fraction = source->near_fog_fraction;
    update_fog_coefficients(far_fog_factor, near_fog_factor);
    far_fog_fraction = source->far_fog_fraction;
    update_fog_coefficients(far_fog_factor, near_fog_factor);
    fog_enabled = source->fog_enabled;
}

/**
 * @brief Submit the camera's DMA chain.
 * @param channel DMA channel number.
 */
void LibCamera::submit_dma(u32 channel)
{
    DmaChannel* dma = sceDmaGetChan(channel);
    dma->chcr.tag_transfer_enable = 0;
    sceDmaSend(dma, &dma_chain);
}

/**
 * @brief Complete the camera transfer.
 * @param channel DMA channel number; unused.
 */
void LibCamera::complete_dma(u32 channel)
{
}

/**
 * @brief Queue the camera for VIF1 DMA.
 * @return 1 on success, 0 when the queue is full.
 */
s32 LibCamera::enqueue_submission()
{
    return resident_dma_queue_push(g_vif1_dma_queue, this);
}

/** @brief Write the camera's matrices into its uncached packet. */
void LibCamera::func_004E2120()
{
    LibVector4 angles;
    LibCameraPacket5C0* packet = (LibCameraPacket5C0*)((u32)&unk5c0 | UNCACHED_SEGMENT);

    ((unsigned __int128*)&packet->view)[0] = ((const unsigned __int128*)&view_matrix)[0];
    ((unsigned __int128*)&packet->view)[1] = ((const unsigned __int128*)&view_matrix)[1];
    ((unsigned __int128*)&packet->view)[2] = ((const unsigned __int128*)&view_matrix)[2];
    ((unsigned __int128*)&packet->view)[3] = ((const unsigned __int128*)&view_matrix)[3];
    ee_transpose_matrix(&packet->unk090, &unk340);
    ee_transpose_matrix(&packet->projection, &projection_matrix);
    packet->distance = projection_distance;
    packet->scaled_distance = 1.4142135f * projection_distance;
    packet->centre_depth = centre_depth;
    ((unsigned __int128*)&packet->unk0e0)[0] = ((const unsigned __int128*)&unk380)[0];
    ((unsigned __int128*)&packet->unk0e0)[1] = ((const unsigned __int128*)&unk380)[1];
    ((unsigned __int128*)&packet->unk0e0)[2] = ((const unsigned __int128*)&unk380)[2];
    ((unsigned __int128*)&packet->unk0e0)[3] = ((const unsigned __int128*)&unk380)[3];
    const LibVector4* rotation = &orientation;
    func_004CDA40(&angles, rotation);
    float z = -angles.z;
    packet->roll = z;
    roll = z;
    packet->fog_offset = fog_offset;
    packet->fog_scale = fog_reciprocal_scale;

    if (!unk3d1)
    {
        *reinterpret_cast<u64*>(unk558 + 0x90) = fog_color;
        ee_sync();
        resident_dma_queue_push(g_vif1_dma_queue, unk860);
    }
}

/**
 * @brief Build the projection and clip matrices for a screen grown by a step, keeping its aspect, and write the
 * camera's projection and clip matrices into its uncached step packet.
 * @param camera Camera.
 * @param step Pixels added to the screen width.
 * @param projection Receives the stepped projection matrix, converted by func_004CECD0.
 * @param clip Receives the stepped clip matrix, converted by func_004CECD0.
 */
extern "C" void func_004E22B0(LibCamera* camera, s32 step, LibMatrix44Value* projection, LibMatrix44Value* clip)
{
    s32 width = camera->unk3c8 + step;
    s32 height = (s64)camera->unk3cc * width / camera->unk3c8;
    LibMatrix44Value matrix;
    func_004CFD80(&matrix, camera->projection_distance, camera->pixel_aspect, camera->centre_x - camera->unk3e0,
                  camera->centre_y - camera->unk3e4, width, height, camera->screen_min.z, camera->screen_max.z);
    *projection = func_004CECD0(matrix);
    func_004CFA30(&matrix, reinterpret_cast<const FieldVec4A*>(&camera->screen_min),
                  reinterpret_cast<const FieldVec4A*>(&camera->screen_max), camera->projection_distance,
                  camera->pixel_aspect, camera->centre_x - camera->unk3e0, camera->centre_y - camera->unk3e4, width, height);
    *clip = func_004CECD0(matrix);
    LibCameraStepPacket* packet = (LibCameraStepPacket*)((u32)&camera->unk5c0.step | EE_UNCACHED_ACCELERATED);
    ee_transpose_matrix(&packet->projection, &camera->projection_matrix);
    ((unsigned __int128*)&packet->clip)[0] = ((const unsigned __int128*)&camera->unk380)[0];
    ((unsigned __int128*)&packet->clip)[1] = ((const unsigned __int128*)&camera->unk380)[1];
    ((unsigned __int128*)&packet->clip)[2] = ((const unsigned __int128*)&camera->unk380)[2];
    ((unsigned __int128*)&packet->clip)[3] = ((const unsigned __int128*)&camera->unk380)[3];
}

#define LIB_FACE_CAMERA_FOV 1.5707964f

/** @brief Rebuild the view and projection matrices and upload the projection to VU0. */
void LibCamera::update_projection()
{
    switch (mode)
    {
    case LIB_CAMERA_MODE_FACE_CURRENT_CAMERA:
        horizontal_fov = LIB_FACE_CAMERA_FOV;
        set_translation_vector(&anchor->translation);
        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera == 0)
        {
            return;
        }

        if (!camera->matrix_ready)
        {
            camera->update_projection();
        }

        update_transform_matrix();
        LibMatrix44Value look;
        FieldVec4B target;
        FieldVec4B position;
        FieldVec4B rotation;
        lib_get_transform_translation(position, *this);
        lib_get_transform_translation(target, *camera);
        target = lib_vector_difference(target, position);
        lib_matrix_look_at(&look, &position, &target, 0.0f);
        lib_matrix_to_quaternion(&rotation, &look);
        set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
        break;
    }

    update_transform_matrix();
    view_matrix = func_004CF0B0(*get_transform_matrix());
    float half_width = (unk254 * width_scale) * (screen_max.x - screen_min.x) / 2.0f;
    projection_distance = half_width / func_00141EC0(horizontal_fov / 2.0f);

    if (unk3d2)
    {
        screen_min.z = projection_distance / 16.0f;
    }

    func_004CFD80(&projection_matrix, projection_distance, pixel_aspect, centre_x - unk3e0, centre_y - unk3e4, unk3c8, unk3cc, screen_min.z,
                  screen_max.z);
    vu0_start_microprogram_1f0_vf5_vf8(&projection_matrix);
    FieldVec4A centre(0.0f, 0.0f, projection_distance * unk270, 1.0f);
    vu0_start_microprogram_vf5(&centre);
    FieldVec4A low(screen_min.x, screen_min.y, screen_min.z, 1.0f);
    FieldVec4A high(screen_max.x, screen_max.y, screen_max.z, 1.0f);
    func_004CF930(&unk340, &low, &high, projection_distance, pixel_aspect);
    vu0_wait_microprogram();
    vu0_read_vf6(&centre);
    centre_depth = centre.z;
    LibMatrix44Value clip;
    func_004CFA30(&clip, &low, &high, projection_distance, pixel_aspect, centre_x - unk3e0, centre_y - unk3e4, unk3c8, unk3cc);
    unk380 = func_004CECD0(clip);
    func_004E1670(this);
}

/**
 * @brief Calculate the scaled screen-plane distance from the horizontal field of view.
 * @return Perspective projection distance.
 */
float LibCamera::compute_projection_distance() const
{
    float half_width = (unk254 * width_scale) * (screen_max.x - screen_min.x) / 2.0f;
    return half_width / func_00141EC0(horizontal_fov / 2.0f);
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/** @brief Delete the camera's VIF1 packet, then destroy the transform base. */
LibCamera::~LibCamera()
{
    delete unk860;
}

/** Camera packet that resets the context-1 drawing state, sent on VIF1. */
struct LibCameraSetupPacket
{
    u64 dma_tag;
    union
    {
        u64 vif;
        u32 vif_codes[2];
    };
    GsGifTag tag;
    GsRegisterValue registers[9];
};

/**
 * @brief Initialize the camera from the resident context.
 * @param context Resident context.
 */
LibCamera::LibCamera(void* context)
{
    const LibCameraContext* display = static_cast<const LibCameraContext*>(context);
    LibCameraSetupPacket* packet;

    centre_y = 0.0f;
    centre_x = 0.0f;
    set_type_id(4);
    unk248 = 1.0f;
    unk24c = 11.0f;
    unk240 = 64.0f;
    unk244 = 1000.0f;
    unk270 = 1.0f;
    unk3d3 = 1;
    unk3d2 = 0;
    unk260 = 1.0f;
    unk264 = 1.0f;
    unk268 = 1.0f;
    unk26c = 1.0f;
    far_fog_fraction = 1.0f;
    near_fog_fraction = 0.0f;
    far_fog_distance = 10000.0f;
    near_fog_distance = 1000.0f;
    near_fog_factor = 255.0f;
    near_fog_distance = 255.0f;
    roll = 0.0f;
    unk3d1 = 0;
    width_scale = 1.0f;
    unk254 = 1.0f;
    unk270 = 1.0f;
    set_centre(2048.0f, 2048.0f);
    unk5c0.unk090.set_identity();
    unk5c0.unk120 = *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer);
    unk5c0.unk124 = 0;
    unk5c0.unk128 = GS_REGISTER_ZBUF_1;
    unk5c0.unk12c = 0;
    unk5c0.unk130 = *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer);
    unk5c0.unk134 = 1;
    unk5c0.unk138 = GS_REGISTER_ZBUF_1;
    unk5c0.unk13c = 0;
    unk5c0.vif[0] = VIF_FLUSH;
    unk5c0.vif[1] = 0;
    unk5c0.vif[2] = 0;
    unk5c0.vif[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 0x1B, 0x30);
    unk5c0.unk140.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    unk5c0.unk140.registers = GIF_REGISTER_AD;
    unk5c0.unk160.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 2;
    unk5c0.unk160.registers = GIF_REGISTER_AD;
    unk5c0.unk170.data = 0xFFFFFFF0ULL;
    unk5c0.unk170.address = GS_REGISTER_CLAMP_1;
    unk5c0.unk180.data = 0xFFFFFFFF5ULL;
    unk5c0.unk180.address = GS_REGISTER_CLAMP_1;
    dma_chain.control = (u64)(u32)&unk5c0 << 32 | 0x1C;
    unk5c0.step.projection_vif[0] = VIF_FLUSH;
    unk5c0.step.projection_vif[1] = 0;
    unk5c0.step.projection_vif[2] = 0;
    unk5c0.step.projection_vif[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x34);
    unk5c0.step.clip_vif[0] = VIF_FLUSH;
    unk5c0.step.clip_vif[1] = 0;
    unk5c0.step.clip_vif[2] = 0;
    unk5c0.step.clip_vif[3] = VIF_UNPACK(VIF_UNPACK_V4_32, 4, 0x3D);
    test = 0x5000D;
    unk3e0 = 0.0f;
    unk3e4 = 0.0f;
    *reinterpret_cast<u32*>(&unk3e8[0]) = 0;
    *reinterpret_cast<u32*>(&unk3e8[4]) = 0;
    fog_color = 0;
    fog_enabled = 0;
    mode = 0;
    anchor = 0;

    unk860 = new (0) LibClass179130;
    resident_packet_rewind(unk860->packet);
    packet = reinterpret_cast<LibCameraSetupPacket*>(resident_packet_reserve(unk860->packet, 0));
    packet->dma_tag = 0;
    packet->vif = 0;
    unk558 = reinterpret_cast<u8*>(&packet->tag);
    packet->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 9;
    packet->tag.registers = 0;
    packet->tag.fields.register0 = GIF_REGISTER_AD;
    packet->registers[0].data = 4;
    packet->registers[0].address = GS_REGISTER_TEXCLUT;
    packet->registers[1].data = 0x61;
    packet->registers[1].address = GS_REGISTER_TEX1_1;
    packet->registers[2].data = GS_ALPHA_NORMAL;
    packet->registers[2].address = GS_REGISTER_ALPHA_1;
    packet->registers[3].data = test;
    packet->registers[3].address = GS_REGISTER_TEST_1;
    packet->registers[4].data = 0;
    packet->registers[4].address = GS_REGISTER_PABE;
    packet->registers[5].data = 1;
    packet->registers[5].address = GS_REGISTER_PRMODECONT;
    packet->registers[6].data = 0x8000008080ULL;
    packet->registers[6].address = GS_REGISTER_TEXA;
    packet->registers[7].data = 0xFFFFFFF0ULL;
    packet->registers[7].address = GS_REGISTER_CLAMP_1;
    packet->registers[8].address = GS_REGISTER_FOGCOL;
    resident_packet_align_cursor(unk860->packet, reinterpret_cast<u8*>(packet + 1));
    unk860->qwc = resident_packet_end(unk860->packet);
    packet->vif_codes[1] = VIF_DIRECTHL(unk860->qwc - 1);
}

/**
 * @brief Send the packet on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass179130::submit_dma(u32 channel)
{
    *D1_QWC = qwc;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Do nothing when the transfer ends.
 * @param channel DMA channel; unused.
 */
void LibClass179130::complete_dma(u32 channel)
{
}

/** @brief Delete the packet. */
LibClass179130::~LibClass179130()
{
    delete packet;
}
