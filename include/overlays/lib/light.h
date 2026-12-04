#ifndef SO3_OVERLAYS_LIB_LIGHT_H
#define SO3_OVERLAYS_LIB_LIGHT_H

#include "types.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/look_at_transform.h"

#ifdef __cplusplus
class LibLight;
#else
typedef struct LibLight LibLight;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Compute degree-nine VU0 sine and cosine approximations.
 * @param output Aligned vector receiving cosine in z and sine in w; x and y retain shared polynomial coefficients.
 * @param angle Angle in radians.
 */
void lib_compute_sine_cosine_pair_degree9(LibVector4* output, float angle);

}
#endif

#ifdef __cplusplus

/**
 * @brief Read a spotlight's position, direction, and the cosine and sine of its cone angle.
 * @param light Spotlight; its transform matrix is updated first if it isn't ready.
 * @param frame Receives the position (w 1), the direction, and the cosine and sine in x and y.
 */
extern "C" void lib_spot_light_get_frame(LibLight* light, LibVector4* frame);

/**
 * @brief Read a light's direction (its transform's y axis) from its current transform matrix.
 * @param out Receives the direction, w one.
 * @param light Light.
 */
extern "C" void lib_light_get_direction(LibVector4* out, LibLight* light);

/**
 * @brief Return how strongly a spotlight lights a point: zero behind it, rising to one inside its inner cone.
 * @param light Spotlight.
 * @param point Point to light.
 * @return Falloff from zero to one.
 */
extern "C" float func_004C9D80(LibLight* light, const LibVector4* point);

/**
 * @brief Return the direction a light shines on a point: from the light's position for point and spot kinds when
 *        it has one, otherwise its own direction.
 * @param light Light.
 * @param out Receives the unit direction.
 * @param point Point being lit.
 */
extern "C" void func_004C9E80(LibLight* light, LibVector4* out, const LibVector4* point);

/**
 * @brief Cache the spotlight's cone falloff terms from the cosines of its two half-angles.
 * @param light Spotlight to update.
 */
extern "C" void func_004C9BA0(LibLight* light);

/** Partial light, kept in g_light_list, with vtable 0x1789E0 in main data. */
class LibLight : public LibLookAtTransform
{
public:
    /** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
    LibLight() : color(1.0f)
    {
        cone_angle = 40.0f;
        packed_intensity = 0.0f;
        unk268 = 480.0f;
        unk274 = 0.0f;
        unk278 = 44.0f;
        unk27c = 1.0f;
        unk288 = 0;
        unk289 = 0;
        unk28a = 0;
        unk28b = 0;
        unk28c = 0;
        unk28d = 0;
        unk28e = 0;
        enabled = 0;
        unk290 = 0;
        unk291 = 0;
        kind = 0;
        mask = 7;
        set_light_type(3);
        direction.set_identity();
    }

    virtual ~LibLight();

    /** @brief Face the look-at target, if any, by turning the light's orientation towards it, then update the matrix. */
    virtual void update_transform_matrix();

    /**
     * @brief Copy another light's colour, frame, cone and flags.
     * @param source Light to copy.
     */
    virtual void copy_light_state(const LibLight* source);

    /** @brief Update the transform matrix if it isn't ready, then cache the position and direction from it. */
    void update_frame();

    inline void set_light_type(u32 type);

    LibClass173490Entry color;
    LibClass173490Entry tinted_color;
    LibClass173490Entry position;
    LibClass173490Entry direction;
    float cone_angle;
    float packed_intensity;
    float unk268;
    float unk26c;
    float unk270;
    float unk274;
    float unk278;
    float unk27c;
    float unk280;
    float unk284;
    u8 unk288;
    u8 unk289;
    u8 unk28a;
    u8 unk28b;
    u8 unk28c;
    u8 unk28d;
    u8 unk28e;
    u8 enabled;
    u8 unk290;
    u8 unk291;
    s32 kind;
    u32 mask;
};
#endif

#endif
