#ifndef SO3_OVERLAYS_LIB_CAMERA_H
#define SO3_OVERLAYS_LIB_CAMERA_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/matrix.h"

class LibCamera;

#define LIB_CAMERA_MODE_FACE_CURRENT_CAMERA 1

/** A packet sent on VIF1 through the VIF1 DMA queue, with vtable D_179130 in main data. */
class LibVif1Packet : public DmaSubmission
{
public:
    /** @brief Allocate the 22-quadword packet. */
    LibVif1Packet()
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
    virtual ~LibVif1Packet();

    LibPacketBuffer* packet;
    u32 qwc;
};

/** Whether the display manager builds the current camera's stepped matrices each frame, for the shadow models. */
extern u8 g_screen_step_enabled;

/** Z-buffer units the stepped camera matrices add to the far-plane depth value; field scripts set it. */
extern s32 g_screen_step;

/** Part of a camera's uncached packet that build_stepped_matrices fills: the projection and the clip matrix. */
struct LibCameraStepPacket
{
    u32 projection_vif[4];
    LibMatrix44Value projection;
    u32 clip_vif[4];
    LibMatrix44Value clip;
    u8 unka0[0x40];
};

/**
 * VU packet the camera keeps at 0x5C0 and writes through the uncached segment: its matrices, screen terms and two A+D
 * entries that set ZBUF_1 to the depth buffer, with depth writes on and with them masked.
 */
struct LibCameraVuPacket
{
    u32 vif[4];
    LibMatrix44Value view;
    LibMatrix44Value projection;
    LibMatrix44Value unk090;
    float distance;
    float scaled_distance;
    u8 unk0d8[4];
    float centre_depth;
    LibMatrix44Value clip;
    u32 zbuf;
    u32 zbuf_mask;
    u32 zbuf_register;
    u32 zbuf_register_high;
    u32 masked_zbuf;
    u32 masked_zbuf_mask;
    u32 masked_zbuf_register;
    u32 masked_zbuf_register_high;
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

class LibMatrix44Value;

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
    void initialize_projection(const LibDisplay* context);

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

    /** @brief Write the fog colour into the state packet's FOGCOL entry and queue the packet on VIF1. */
    void send_state_packet();

    /**
     * @brief Write the camera's matrices, roll and fog terms into its uncached VU packet, then send the state packet
     * with the fog colour unless skip_state_packet is set.
     */
    void write_vu_packet();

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
     * @brief Set the Z-buffer values the projection maps the far and near planes to. The GS tests depth GEQUAL, so the
     * near value is the larger one.
     * @param far_z Z-buffer value at the far plane.
     * @param near_z Z-buffer value at the near plane.
     */
    void set_depth_range(s32 far_z, s32 near_z)
    {
        far_plane_z = far_z;
        near_plane_z = near_z;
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
     * @brief Set the box of GS coordinates and distances that the camera draws in.
     * @param left Smallest X.
     * @param top Smallest Y.
     * @param near_distance Smallest distance.
     * @param right Largest X.
     * @param bottom Largest Y.
     * @param far_distance Largest distance.
     */
    void set_screen_bounds(float left, float top, float near_distance, float right, float bottom, float far_distance)
    {
        screen_min.x = left;
        screen_min.y = top;
        screen_min.z = near_distance;
        screen_min.w = 1.0f;
        screen_max.x = right;
        screen_max.y = bottom;
        screen_max.z = far_distance;
        screen_max.w = 1.0f;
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

    /**
     * @brief Load the camera's transform into VU0 (microprogram 0x1F0) and build its screen clip data.
     */
    void build_clip_geometry();

    /**
     * @brief Build projection and clip matrices whose depth range is stretched by a step (the far-plane value grows by
     * the step and the near-plane value in proportion), and write the camera's own projection and clip matrices into
     * its uncached step packet.
     * @param step Z-buffer units added to the far-plane value.
     * @param projection Receives the stepped projection matrix, converted by lib_transpose_matrix.
     * @param clip Receives the stepped clip matrix, converted by lib_transpose_matrix.
     */
    void build_stepped_matrices(s32 step, LibMatrix44Value* projection, LibMatrix44Value* clip);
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
    float focus_distance;
    float unk248;
    float aperture;
    float width_scale;
    float unk254;
#ifndef SO3_FIELD_1070
    u32 unk258;
#endif
    float horizontal_fov;
    float light_tint_red;
    float light_tint_green;
    float light_tint_blue;
    float unk26c;
    float centre_depth_scale;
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
    LibMatrix44Value clip_matrix;
    u32 test;
    float centre_depth;
    s32 far_plane_z;
    s32 near_plane_z;
    u8 mode;
    u8 skip_state_packet;
    u8 near_from_projection;
    u8 track_focus_distance;
    LibTransform* anchor;
    u8 unk3d8[8];
    float screen_shift_x;
    float screen_shift_y;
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
    u8* state_tag;
    u8 unk55c[4];
    float rotation_angles[3];
    u8 unk56c[0x54];
    LibCameraVuPacket vu_packet;
    LibVif1Packet* state_packet;
    u8 unk864[0x1C];
};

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
