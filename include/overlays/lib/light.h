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

class LibLight;

/**
 * @brief Compute degree-nine VU0 sine and cosine approximations.
 * @param angle Angle in radians.
 * @param output Aligned vector receiving cosine in z and sine in w; x and y retain shared polynomial coefficients.
 */
void lib_compute_sine_cosine_pair_degree9(float angle, LibVector4* output);

/**
 * @brief Cache the spotlight's cone falloff terms from the cosines of its two half-angles.
 * @param light Spotlight to update.
 */
void lib_light_update_cone(LibLight* light);

struct LibVector4;

/** Partial light, kept in g_light_list, with vtable 0x1789E0 in main data. */
class LibLight : public LibLookAtTransform
{
public:
    /** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
    inline LibLight();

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

    /** @brief Recompute the attenuation at the cutoff distance from the range and the falloff. */
    inline void update_attenuation();

    /**
     * @brief Choose how the light fades with distance.
     * @param new_falloff 0 or 1 to fade with the distance, 2 with its square.
     */
    inline void set_falloff(u8 new_falloff);

    /**
     * @brief Set how far the light reaches.
     * @param new_range Range.
     */
    inline void set_range(float new_range);

    /**
     * @brief Set the distance at which the light ends.
     * @param distance Distance.
     */
    inline void set_cutoff_distance(float distance);

    /**
     * @brief Read a spotlight's position, direction, and the cosine and sine of its cone angle.
     * @param frame Receives the position (w 1), the direction, and the cosine and sine in x and y.
     */
    void lib_spot_light_get_frame(LibVector4* frame);

    /**
     * @brief Return how strongly a spotlight lights a point: zero behind it, rising to one inside its inner cone.
     * @param point Point to light.
     * @return Falloff from zero to one.
     */
    float func_004C9D80(const LibVector4* point);

    /**
     * @brief Return the direction a light shines on a point: from the light's position for point and spot kinds when
     *        it has one, otherwise its own direction.
     * @param out Receives the unit direction.
     * @param point Point being lit.
     */
    void func_004C9E80(LibVector4* out, const LibVector4* point);

    LibVectorEntry color;
    LibVectorEntry tinted_color;
    LibVectorEntry position;
    LibVectorEntry direction;
    float cone_angle;
    float packed_intensity;
    float range;
    float unk26c;
    float unk270;
    float unk274;
    float outer_cone_angle;
    float cutoff_distance;
    float cutoff_attenuation;
    float unk284;
    u8 unk288;
    u8 unk289;
    u8 unk28a;
    u8 falloff;
    u8 unk28c;
    u8 has_cutoff;
    u8 unk28e;
    u8 enabled;
    u8 unk290;
    u8 unk291;
    s32 kind;
    u32 mask;
};

inline void LibLight::update_attenuation()
{
    switch (falloff)
    {
    case 0:
    case 1:
        cutoff_attenuation = range / cutoff_distance;
        break;
    case 2:
        cutoff_attenuation = (range * range) / (cutoff_distance * cutoff_distance);
        break;
    }
}

inline void LibLight::set_falloff(u8 new_falloff)
{
    falloff = new_falloff;
    update_attenuation();
}

inline void LibLight::set_range(float new_range)
{
    range = new_range;
    update_attenuation();
}

inline void LibLight::set_cutoff_distance(float distance)
{
    cutoff_distance = distance;
    update_attenuation();
}

#endif
