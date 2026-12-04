#ifndef SO3_OVERLAYS_LIB_CAMERA_H
#define SO3_OVERLAYS_LIB_CAMERA_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "angle.h"
#include "include_asm.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/matrix.h"

#ifdef __cplusplus
class LibCamera;
#else
typedef struct LibCamera LibCamera;
#endif

#ifdef __cplusplus

#define LIB_CAMERA_MODE_FACE_CURRENT_CAMERA 1

/**
 * @brief Build the projection and clip matrices for a screen grown by a step, keeping its aspect, and write the
 * camera's projection and clip matrices into its uncached step packet.
 * @param camera Camera.
 * @param step Pixels added to the screen width.
 * @param projection Receives the stepped projection matrix, converted by func_004CECD0.
 * @param clip Receives the stepped clip matrix, converted by func_004CECD0.
 */
extern "C" void func_004E22B0(class LibCamera* camera, s32 step, LibMatrix44Value* projection, LibMatrix44Value* clip);

/**
 * @brief Load the camera's transform into VU0 (microprogram 0x1F0) and build its screen clip data.
 * @param camera Camera to upload.
 */
extern "C" void func_004E1670(LibCamera* camera);

/** A packet sent on VIF1 through the VIF1 DMA queue, with vtable D_179130 in main data. */
class LibClass179130 : public DmaSubmission
{
public:
    /** @brief Allocate the 22-quadword packet. */
    LibClass179130()
    {
        packet = new (0) LibPacketBuffer(0x16);

        if (!packet)
        {
            return;
        }

        FlushCache(0);
    }

    /**
     * @brief Send the packet on VIF1 in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Do nothing when the transfer ends.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /** @brief Delete the packet. */
    virtual ~LibClass179130();

    LibPacketBuffer* packet;
    u32 qwc;
};

/** Part of a camera's uncached packet that func_004E22B0 fills: the projection and the clip matrix. */
struct LibCameraStepPacket
{
    u32 projection_vif[4];
    LibMatrix44Value projection;
    u32 clip_vif[4];
    LibMatrix44Value clip;
    u8 unka0[0x40];
};

/**
 * VU packet the camera keeps at 0x5C0 and writes through the uncached segment: its matrices and screen terms. The
 * word at 0x120 is what LibClass178FC0 writes to register 0x4F.
 */
struct LibCameraPacket5C0
{
    u32 vif[4];
    LibMatrix44Value view;
    LibMatrix44Value projection;
    LibMatrix44Value unk090;
    float distance;
    float scaled_distance;
    u8 unk0d8[4];
    float centre_depth;
    LibMatrix44Value unk0e0;
    u32 unk120;
    u32 unk124;
    u32 unk128;
    u32 unk12c;
    u32 unk130;
    u32 unk134;
    u32 unk138;
    u32 unk13c;
    GsGifTag unk140;
    u8 unk150[4];
    float roll;
    float fog_offset;
    float fog_scale;
    GsGifTag unk160;
    GsRegisterValue unk170;
    GsRegisterValue unk180;
    u8 unk190[0x30];
    LibCameraStepPacket step;
};

/** Scene and model-preview camera, with its submission callback interface at 0x220. */
class LibCamera : public LibLookAtTransform, public DmaSubmission
{
public:
    /**
     * @brief Initialize the camera from the resident context.
     * @param context Resident context.
     */
    LibCamera(void* context);

    /** @brief Release camera resources and its transform base. */
    virtual ~LibCamera();

    /** @brief Clear the manager camera reference, then detach and queue the transform. */
    virtual void destroy();

    /**
     * @brief Initialize viewport bounds and default projection settings.
     * @param context Resident viewport context.
     */
    void initialize_projection(const LibCameraContext* context);

    /**
     * @brief Build the local perspective volume for visibility tests.
     * @param volume Destination volume.
     */
    void build_projection_volume(LibProjectionVolume* volume) const;

    /** @brief Upload the camera's clip geometry into VU0 data memory. */
    void upload_clip_geometry() const;

    /** @brief Update the transform and extract its rotation components. */
    virtual void update_transform_matrix();

    /** @brief Update camera state and its attached-transform distance. */
    virtual void update();

    /** @brief Rebuild the view and projection matrices and upload the projection to VU0. */
    void update_projection();

    /**
     * @brief Submit the camera's DMA chain.
     * @param channel DMA channel number.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Complete the camera transfer.
     * @param channel DMA channel number.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Queue the camera for VIF1 DMA.
     * @return 1 on success, 0 when the queue is full.
     */
    s32 enqueue_submission();

    /** @brief Store unk530 in the packet at unk558 and queue the packet at unk860 for VIF1 DMA. */
    void func_004E1E70();

    /** @brief Write the camera's matrices into its uncached packet. */
    void func_004E2120();

    /**
     * @brief Copy view and projection state from another camera.
     * @param source Camera source.
     */
    virtual void copy_camera(const LibCamera* source);

    /**
     * @brief Copy the camera's view and fog settings.
     * @param source Camera to copy.
     */
    void copy_view_and_fog(const LibCamera* source);

    /**
     * @brief Set the integer depth range.
     * @param near_depth Depth at the near end.
     * @param far_depth Depth at the far end.
     */
    void set_depth_range(s32 near_depth, s32 far_depth)
    {
        unk3c8 = near_depth;
        unk3cc = far_depth;
    }

    /**
     * @brief Set the screen centre in GS coordinates.
     * @param x Centre x.
     * @param y Centre y.
     */
    void set_centre(float x, float y)
    {
        centre_x = x;
        centre_y = y;
    }

    /**
     * @brief Read the configured far and near fog factors.
     * @param far_factor Receives the far fog factor.
     * @param near_factor Receives the near fog factor.
     */
    void get_fog_factors(float* far_factor, float* near_factor) const;

    /**
     * @brief Set the perspective fog mapping coefficients directly.
     * @param offset Constant fog coefficient.
     * @param reciprocal_scale Reciprocal-distance fog coefficient.
     */
    void set_fog_coefficients(float offset, float reciprocal_scale);

    /**
     * @brief Read the perspective fog mapping coefficients.
     * @param offset Receives the constant fog coefficient.
     * @param reciprocal_scale Receives the reciprocal-distance fog coefficient.
     */
    void get_fog_coefficients(float* offset, float* reciprocal_scale) const;

    /**
     * @brief Set the near fog-distance fraction and recompute fog coefficients.
     * @param fraction Fraction of the configured distance range.
     */
    void set_near_fog_fraction(float fraction);

    /**
     * @brief Set the far fog-distance fraction and recompute fog coefficients.
     * @param fraction Fraction of the configured distance range.
     */
    void set_far_fog_fraction(float fraction);

    /**
     * @brief Set the fog color, factors and distance range, then recompute the perspective coefficients.
     * @param color Packed RGB fog color.
     * @param far_factor Fog factor at the far distance.
     * @param near_factor Fog factor at the near distance.
     * @param near_distance Near fog distance.
     * @param far_distance Far fog distance.
     */
    void set_fog(u32 color, float far_factor, float near_factor, float near_distance, float far_distance);

    /**
     * @brief Calculate the scaled screen-plane distance from the horizontal field of view.
     * @return Perspective projection distance.
     */
    float compute_projection_distance() const;
private:
    /**
     * @brief Recompute the perspective fog mapping.
     * @param far_factor Far fog factor.
     * @param near_factor Near fog factor.
     */
    void update_fog_coefficients(float far_factor, float near_factor)
    {
        float distance_span = far_fog_distance - near_fog_distance;
        lib_compute_perspective_fog_coefficients(&fog_offset, &fog_reciprocal_scale, far_factor, near_factor,
                                               near_fog_distance + near_fog_fraction * distance_span,
                                               near_fog_distance + far_fog_fraction * distance_span);
    }
public:
    u8 unk224[0xC];
    DmaSourceTag dma_chain;
    float unk240;
    float unk244;
    float unk248;
    float unk24c;
    float width_scale;
    float unk254;
    u32 unk258;
    float horizontal_fov;
    float unk260;
    float unk264;
    float unk268;
    float unk26c;
    float unk270;
    float projection_distance;
    float pixel_aspect;
    float roll;
    float centre_x;
    float centre_y;
    u8 unk288[8];
    FieldVec4B screen_min;
    FieldVec4B screen_max;
    u8 unk2b0[0x10];
    LibMatrix44Value view_matrix;
    LibMatrix44Value projection_matrix;
    LibMatrix44Value unk340;
    LibMatrix44Value unk380;
    u32 test;
    float centre_depth;
    s32 unk3c8;
    s32 unk3cc;
    u8 mode;
    u8 unk3d1;
    u8 unk3d2;
    u8 unk3d3;
    LibTransform* anchor;
    u8 unk3d8[8];
    float unk3e0;
    float unk3e4;
    u8 unk3e8[8];
    FieldVec4A clip_points[10];
    FieldVec4A clip_normals[10];
    u32 fog_color;
    u8 fog_enabled;
    u8 unk535[3];
    float fog_offset;
    float fog_reciprocal_scale;
    float far_fog_fraction;
    float near_fog_fraction;
    float far_fog_distance;
    float near_fog_distance;
    float near_fog_factor;
    float far_fog_factor;
    u8* unk558;
    u8 unk55c[4];
    float rotation_angles[3];
    u8 unk56c[0x54];
    LibCameraPacket5C0 unk5c0;
    LibClass179130* unk860;
    u8 unk864[0x1C];
};
#endif

/**
 * @brief Read the matrix translation into a position vector.
 * @param result Destination vector.
 * @param object Transform source.
 */
static inline void lib_get_transform_translation(FieldVec4B& result, const LibTransform& object)
{
    result.x = object.transform.m[0][3];
    result.y = object.transform.m[1][3];
    result.z = object.transform.m[2][3];
    result.w = 1.0f;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's w.
 */
static inline FieldVec4B lib_vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    return value.subtract(right);
}

#endif
