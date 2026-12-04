#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"

// TODO: The retained-set transforms' destructors inline these two ordinary functions, and LibMoviePlayer::destroy
// inlines lib_movie_stop the same way, so I think the original unit was built with auto-inlining. Until the flags are
// settled, this scoped pragma stands in for it here (they have to be defined before the destructors that use them).
#pragma push
#pragma auto_inline on

/**
 * @brief Take an object out of the first retained set, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void func_00428C80(LibListObject* object)
{
    s32 i;

    for (i = 0; i < D_001B650C; i++)
    {
        if (D_00507CD0[i] == object)
        {
            D_00507CD0[i] = 0;

            if (i == D_001B650C - 1)
            {
                while (D_001B650C > 0)
                {
                    if (D_00507CD0[D_001B650C - 1] != 0)
                    {
                        break;
                    }

                    D_001B650C--;
                }
            }

            return;
        }
    }
}

/**
 * @brief Take an object out of the second retained set, trimming the set when it was the last one.
 * @param object Object to remove.
 */
void func_004289B0(LibListObject* object)
{
    s32 i;

    for (i = 0; i < D_001B6514; i++)
    {
        if (D_00507E50[i] == object)
        {
            D_00507E50[i] = 0;

            if (i == D_001B6514 - 1)
            {
                while (D_001B6514 > 0)
                {
                    if (D_00507E50[D_001B6514 - 1] != 0)
                    {
                        break;
                    }

                    D_001B6514--;
                }
            }

            return;
        }
    }
}
#pragma pop

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Always 4.
 */
s32 LibClass172A20::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Copy a matrix as four 128-bit rows.
 * @param destination Matrix receiving the copy.
 * @param source Matrix to copy.
 */
static inline void copy_matrix(LibMatrix44Value* destination, const LibMatrix44Value* source)
{
    ((unsigned __int128*)destination)[0] = ((const unsigned __int128*)source)[0];
    ((unsigned __int128*)destination)[1] = ((const unsigned __int128*)source)[1];
    ((unsigned __int128*)destination)[2] = ((const unsigned __int128*)source)[2];
    ((unsigned __int128*)destination)[3] = ((const unsigned __int128*)source)[3];
}

/** @brief Update the matrix and the world position. */
void LibClass172B40::update()
{
    update_transform_matrix();
    position.x = transform.m[0][3];
    position.y = transform.m[1][3];
    position.z = transform.m[2][3];
    position.w = 1.0f;
}

/** @brief Update the matrices, the inverse copy and the world down axis. */
void LibClass172C60::update()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        func_004D9E70(this);
        vu0_transform_emission_direction(&transposed_transform, &D_00507F70, &down);
        const LibMatrix44Value* source = &inverse_transform;
        copy_matrix(&inverse, source);
    }
}

/** @brief Update the matrix and the world down axis. */
void LibClass172CF0::update()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        vu0_transform_emission_direction(&transposed_transform, &D_00507F70, &down);
    }
}

/** @brief Update the matrices, the world position and the world down axis. */
void LibClass172D80::update()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        func_004D9E70(this);
        vu0_apply_matrix(&transposed_transform, &D_00507F60, &position);
        vu0_transform_emission_direction(&transposed_transform, &D_00507F70, &down);
    }
}

/** @brief Update the matrices. */
void LibClass172E10::update()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        func_004D9E70(this);
    }
}

/** @brief Update the matrix, the world position and the world down axis. */
void LibClass172EA0::update()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        vu0_apply_matrix(&transposed_transform, &D_00507F60, &position);
        vu0_transform_emission_direction(&transposed_transform, &D_00507F70, &down);
    }
}

/** @brief Update the world-space shape. */
void LibClass172AB0::update()
{
    func_00425280();
}

/** @brief Bring the world-space shape up to date; the base shape has none. */
void LibClass172AB0::func_00425280()
{
}

/** @brief Update the matrix and move the local point and axis into world space. */
void LibClass172FC0::func_00425280()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        copy_vector(&point, &local_point);
        copy_vector(&axis, &local_axis);
        vu0_transform_point_and_direction(&transposed_transform, &point, &axis);
    }
}

/** @brief Update the matrix and the world position. */
void LibClass172F30::func_00425280()
{
    update_transform_matrix();

    if (!transpose_is_current(this))
    {
        transpose_transform(this);
        vu0_apply_matrix(&transposed_transform, &D_00507F60, &position);
    }
}

/** Partial particle a field acts on: the masks of the fields that skip it. */
struct LibFieldTarget
{
    u8 unk00[0x1C];
    u32 skip_mask;
};

/**
 * @brief Push a particle away from the field's centre (round it in x/z when unk228 is negative) by a random amount
 *        between unk220 and unk220 + unk224, falling off with distance past unk228, unless the particle's mask skips
 *        this field.
 * @param position Particle position.
 * @param unk Unused.
 * @param output Receives the push.
 * @param source Particle.
 */
void LibClass172B40::func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
{
    u32 skip = static_cast<const LibFieldTarget*>(source)->skip_mask;

    if (field_mask & skip)
    {
        *(unsigned __int128*)output = 0;
        return;
    }

    float falloff = unk228;
    bool swirl;

    if (falloff < 0.0f)
    {
        swirl = true;
        falloff = -falloff;
    }
    else
    {
        swirl = false;
    }

    vu0_field_load_points(position, &this->position);
    vu0_set_vf12(falloff);

    if (swirl)
    {
        vu0_field_swirl_start();
        vu0_field_swirl_finish();
    }
    else
    {
        vu0_field_offset();
    }

    vu0_field_falloff();
    vu0_set_vf13_x(unk220 + unk224 * lib_light_random_fraction());
    vu0_field_store_push(output);
}

/**
 * @brief Push a particle along the field's direction by a random amount between unk270 and unk270 + unk274,
 *        falling off with its squared distance from the field (unk27c squared halves it), while it is within unk278
 *        of the field's axis, unless the particle's mask skips this field.
 * @param position Particle position.
 * @param unk Unused.
 * @param output Receives the push.
 * @param source Particle.
 */
void LibClass172C60::func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
{
    u32 skip = static_cast<const LibFieldTarget*>(source)->skip_mask;

    if (field_mask & skip)
    {
        *(unsigned __int128*)output = 0;
        return;
    }

    LibVector4 local;
    LibVector4 flat;
    LibVector4 radial;
    LibVector4 distance;

    vu0_field_to_local(position, &inverse, &local);
    copy_vector(&flat, &local);
    flat.y = 0.0f;
    vu0_field_length_squared(&flat, &radial);

    float radial_squared = radial.x;

    if (!(radial_squared <= unk278 * unk278))
    {
        *(unsigned __int128*)output = 0;
        return;
    }

    vu0_field_length_squared(&local, &distance);
    float distance_squared = distance.x;
    float spread = unk27c * unk27c;
    float falloff = spread / (spread + distance_squared);
    float amount = falloff * (unk270 + unk274 * lib_light_random_fraction());
    output->x = down.x * amount;
    output->y = down.y * amount;
    output->z = down.z * amount;
}

/**
 * @brief Push along the field's direction by a random amount between unk220 and unk220 + unk224, unless the
 * particle's mask skips this field.
 * @param position Particle position; unused.
 * @param unk Unused.
 * @param output Receives the push.
 * @param source Particle.
 */
void LibClass172CF0::func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
{
    u32 skip = static_cast<const LibFieldTarget*>(source)->skip_mask;

    if (field_mask & skip)
    {
        *(unsigned __int128*)output = 0;
        return;
    }

    float scale = unk220 + unk224 * lib_light_random_fraction();
    output->x = down.x * scale;
    output->y = down.y * scale;
    output->z = down.z * scale;
}

/**
 * @brief Keep a sphere above the shape's plane while it is over the shape's rectangle.
 * @param centre Sphere centre, in world space.
 * @param output Receives the corrected centre.
 * @param radius Sphere radius.
 * @return Whether the sphere touches the plane inside the rectangle; the centre is moved out of the plane either way.
 */
bool LibClass172D80::func_00425870(const LibVector4* centre, LibVector4* output, float radius)
{
    LibVector4 distance;
    LibVector4 local;

    vu0_shape_load_plane(centre, &position, &down);
    vu0_shape_set_radius(radius);
    vu0_shape_plane_distance(&distance);

    if (distance.x <= 0.0f)
    {
        vu0_shape_push_out(output);
        vu0_apply_matrix(&inverse_transform, centre, &local);

        if (!(local.x - radius < -extent_x) && local.x + radius <= extent_x && !(local.z - radius < -extent_z) &&
            local.z + radius <= extent_z)
        {
            return true;
        }
    }

    return false;
}

/**
 * @brief Keep a sphere on the outside of the box, worked out in the box's local space.
 * @param centre Sphere centre, in world space.
 * @param output Receives the corrected centre.
 * @param radius Sphere radius.
 * @return Whether the centre was moved.
 */
bool LibClass172E10::func_00425870(const LibVector4* centre, LibVector4* output, float radius)
{
    LibVector4 local;

    vu0_apply_matrix(&inverse_transform, centre, &local);
    copy_vector(output, &local);
    bool moved = false;

    if (local.x - radius < -extent.x)
    {
        output->x = -extent.x + radius;
        moved = true;
    }
    else if (!(local.x + radius <= extent.x))
    {
        output->x = extent.x - radius;
        moved = true;
    }

    if (local.y - radius < -extent.y)
    {
        output->y = -extent.y + radius;
        moved = true;
    }
    else if (!(local.y + radius <= extent.y))
    {
        output->y = extent.y - radius;
        moved = true;
    }

    if (local.z - radius < -extent.z)
    {
        output->z = -extent.z + radius;
        moved = true;
    }
    else if (!(local.z + radius <= extent.z))
    {
        output->z = extent.z - radius;
        moved = true;
    }

    if (moved)
    {
        vu0_apply_matrix(&transposed_transform, output, output);
    }

    return moved;
}

/**
 * @brief Keep a sphere on the outside of the shape's plane.
 * @param centre Sphere centre, in world space.
 * @param output Receives the corrected centre.
 * @param radius Sphere radius.
 * @return Whether the centre was moved.
 */
bool LibClass172EA0::func_00425870(const LibVector4* centre, LibVector4* output, float radius)
{
    LibVector4 distance;

    vu0_shape_load_plane(centre, &position, &down);
    vu0_shape_set_radius(radius);
    vu0_shape_plane_distance(&distance);

    if (distance.x <= 0.0f)
    {
        vu0_shape_push_out(output);
        return true;
    }

    return false;
}

/**
 * @brief Pull a link's two nodes together along a direction, splitting the move by weight unless one end is fixed.
 * @param node First node.
 * @param link Link from the first node to the second.
 * @param direction Aligned correction direction.
 * @param weight Share of the move the second node takes.
 * @param amount Length of the correction.
 */
extern "C" void func_00425B40(LibClass173070* node, LibClass173070Link* link, const LibVector4* direction, float weight,
                              float amount)
{
    vu0_load_vf2(&D_00507F50);
    vu0_shape_set_parameter(amount);
    vu0_set_vf7(weight);
    vu0_load_vf1(direction);
    LibClass173070* target = link->target;
    vu0_link_scale_vf3();

    if (node->fixed == 1 && target->fixed == 1)
    {
        return;
    }

    vu0_link_correction();

    if (node->fixed == 0 && target->fixed == 0)
    {
        LibVector4* first = &node->position;
        LibVector4* second = &target->position;
        vu0_link_move_pair(first, second);
        vu0_store_vf6(second);
        return;
    }

    if (node->fixed == 1)
    {
        vu0_load_vf5(&target->position);

        if (weight < 0.01f)
        {
            vu0_link_accumulate_vf5();
            vu0_link_add_scaled_z();
        }
        else
        {
            vu0_link_start_reciprocal();
            vu0_link_accumulate_vf5();
            vu0_link_add_divided();
        }

        vu0_store_vf5(&target->position);
    }
    else
    {
        vu0_load_vf5(&node->position);

        if (!(weight <= 0.99f))
        {
            vu0_link_accumulate_vf5();
            vu0_link_add_scaled_z();
        }
        else
        {
            vu0_link_start_reciprocal();
            vu0_link_accumulate_vf5();
            vu0_link_add_divided();
        }

        vu0_store_vf5(&node->position);
    }
}

/**
 * @brief Find the squared distance from a point to a segment and the fraction along it of the closest point.
 * @param segment Aligned segment: start, then axis.
 * @param point Aligned point.
 * @param fraction Receives the fraction along the axis.
 * @return The squared distance.
 */
extern "C" float func_004CA180(const LibVector4* segment, const LibVector4* point, float* fraction);

/**
 * @brief Find the squared distance between two segments and the fractions along them of the closest points.
 * @param first Aligned first segment: start, then axis.
 * @param second Aligned second segment: start, then axis.
 * @param first_fraction Receives the fraction along the first segment.
 * @param second_fraction Receives the fraction along the second segment.
 * @return The squared distance.
 */
extern "C" float func_004CA270(const LibVector4* first, const LibVector4* second, float* first_fraction,
                               float* second_fraction);

/**
 * @brief Test this sphere against a scaled capsule whose matrix the caller has loaded into vf24-vf27: bring the centre
 *        into the capsule's space, rescale it per axis for the capsule's scale, then test as with an unscaled one.
 * @param other Capsule (a LibClass172FC0).
 * @param scale Capsule's per-axis scale.
 * @param direction Receives the unit direction from this sphere to the capsule's closest point.
 * @param first Receives the fraction along the capsule's axis.
 * @param second Receives the overlap depth.
 * @return Nonzero when they touch.
 */
s32 LibClass172F30::func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                                  float* second)
{
    LibVector4 centre;
    float fraction;
    vu0_point_through_vf24(&position);
    vu0_scale_by_radii(static_cast<LibClass172FC0*>(other)->unk220, unk220, scale);
    vu0_store_vf1(&centre);
    float distance_squared = func_004CA180(&static_cast<LibClass172FC0*>(other)->local_point, &centre, &fraction);
    float other_radius = static_cast<LibClass172FC0*>(other)->unk220;
    float reach = unk220 + other_radius;

    if (distance_squared <= reach * reach)
    {
        const LibVector4* segment = &static_cast<LibClass172FC0*>(other)->local_point;
        const LibVector4* start = &static_cast<LibClass172FC0*>(other)->local_point;
        const LibVector4* point = &centre;
        vu0_segment_point_offset(start, segment + 1, fraction, point);
        *first = fraction;
        *second = reach - __sqrt(distance_squared, distance_squared);
        vu0_store_unit_offset(direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Test this capsule against a scaled one whose matrix the caller has loaded into vf24-vf27: bring this
 *        capsule's segment into the other's space, rescale its start per axis for the other's scale, then test as
 *        with an unscaled one.
 * @param other Other capsule (a LibClass172FC0).
 * @param scale Other capsule's per-axis scale.
 * @param direction Receives the unit direction from this capsule's closest point to the other's.
 * @param first Receives the fraction along the other capsule's axis.
 * @param second Receives the overlap depth.
 * @return Nonzero when they touch.
 */
s32 LibClass172FC0::func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                                  float* second)
{
    LibVector4 segment[2];
    float own_fraction;
    float other_fraction;
    vu0_segment_through_vf24(&point);
    vu0_scale_by_radii(static_cast<LibClass172FC0*>(other)->unk220, unk220, scale);
    vu0_store_segment(segment);
    const LibVector4* other_capsule = &static_cast<LibClass172FC0*>(other)->local_point;
    float distance_squared = func_004CA270(segment, other_capsule, &own_fraction, &other_fraction);
    float other_radius = static_cast<LibClass172FC0*>(other)->unk220;
    float reach = unk220 + other_radius;

    if (distance_squared <= reach * reach)
    {
        const LibVector4* start = &segment[0];
        const LibVector4* direction_axis = &segment[1];
        const LibVector4* other_segment = &static_cast<LibClass172FC0*>(other)->local_point;
        const LibVector4* other_start = &static_cast<LibClass172FC0*>(other)->local_point;
        float fraction = own_fraction;
        vu0_segment_segment_offset(start, direction_axis, fraction, other_start, other_segment + 1, other_fraction);
        *first = other_fraction;
        *second = reach - __sqrt(distance_squared, distance_squared);
        vu0_store_unit_segment_offset(direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Test this sphere against a capsule.
 * @param other Capsule (a LibClass172FC0).
 * @param direction Receives the unit direction from this sphere to the capsule's closest point.
 * @param first Receives the fraction along the capsule's axis.
 * @param second Receives the overlap depth.
 * @return Nonzero when they touch.
 */
s32 LibClass172F30::func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second)
{
    float fraction;
    float distance_squared = func_004CA180(&static_cast<LibClass172FC0*>(other)->local_point, &position, &fraction);
    float other_radius = static_cast<LibClass172FC0*>(other)->unk220;
    float reach = unk220 + other_radius;

    if (distance_squared <= reach * reach)
    {
        const LibVector4* segment = &static_cast<LibClass172FC0*>(other)->local_point;
        const LibVector4* point = &position;
        vu0_segment_point_offset(segment, segment + 1, fraction, point);
        *first = fraction;
        *second = reach - __sqrt(distance_squared, distance_squared);
        vu0_store_unit_offset(direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Test this capsule against another.
 * @param other Other capsule (a LibClass172FC0).
 * @param direction Receives the unit direction from this capsule's closest point to the other's.
 * @param first Receives the fraction along the other capsule's axis.
 * @param second Receives the overlap depth.
 * @return Nonzero when they touch.
 */
s32 LibClass172FC0::func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second)
{
    float reach;
    float own_fraction;
    float other_fraction;
    float distance_squared;
    const LibVector4* other_segment = &static_cast<LibClass172FC0*>(other)->local_point;
    const LibVector4* own_segment = &point;
    distance_squared = func_004CA270(own_segment, other_segment, &own_fraction, &other_fraction);
    float other_radius = static_cast<LibClass172FC0*>(other)->unk220;
    reach = unk220 + other_radius;

    if (distance_squared <= reach * reach)
    {
        const LibVector4* start = &point;
        const LibVector4* direction_axis = &axis;
        const LibVector4* segment = &static_cast<LibClass172FC0*>(other)->local_point;
        float fraction = own_fraction;
        vu0_segment_segment_offset(start, direction_axis, fraction, segment, segment + 1, other_fraction);
        *first = other_fraction;
        *second = reach - __sqrt(distance_squared, distance_squared);
        vu0_store_unit_segment_offset(direction);
        return 1;
    }

    return 0;
}

/**
 * @brief Pull two linked nodes towards the link's rest length, a stiffness times the step of the way, sharing the
 *        move by the nodes' weights (all of it to the free one when the other is fixed).
 * @param node First node.
 * @param link Link between them.
 * @param other Second node.
 * @param step Time step.
 */
extern "C" void func_004261E0(LibClass173070* node, LibClass173070Link* link, LibClass173070* other, float step)
{
    LibVector4 length;

    vu0_link_load_ends(&other->position, &node->position);

    if (other->fixed == 1 && node->fixed == 1)
    {
        return;
    }

    vu0_link_span_vf20();
    vu0_link_ones_vf31();
    float weight = node->weight;
    vu0_link_square_vf20();
    float other_weight = other->weight;
    vu0_link_sum_start_vf21();
    vu0_link_sum_finish_vf21();

    if (node->fixed == 1)
    {
        other_weight = 0.0f;
        weight = 1.0f;
    }
    else if (other->fixed == 1)
    {
        weight = 0.0f;
        other_weight = 1.0f;
    }

    vu0_link_sqrt_vf22();
    bool weightless = weight == 0.0f && other_weight == 0.0f;
    vu0_link_length_vf24();
    vu0_store_vf24(&length);
    vu0_link_reciprocal_vf24();
    float current = length.x;
    float stretch = (current - link->rest_length) * (link->stiffness * step);
    vu0_link_wait_q();
    vu0_link_unit_vf24();

    if (weightless)
    {
        LibVector4* first = &node->position;
        LibVector4* second = &other->position;
        vu0_set_vf22(0.5f * stretch);
        vu0_link_accumulate_vf10();
        vu0_link_push_vf10_vf22();
        vu0_link_accumulate_vf11();
        vu0_link_pull_vf11_vf22();
        vu0_store_vf10(first);
        vu0_store_vf11(second);
    }
    else
    {
        LibVector4* first = &node->position;
        LibVector4* second = &other->position;
        float share = stretch / (weight + other_weight);
        float second_share = other_weight * share;
        float first_share = weight * share;
        vu0_set_vf22(second_share);
        vu0_set_vf23(first_share);
        vu0_link_accumulate_vf10();
        vu0_link_push_vf10_vf22();
        vu0_link_accumulate_vf11();
        vu0_link_pull_vf11_vf23();
        vu0_store_vf10(first);
        vu0_store_vf11(second);
    }
}

/**
 * @brief Pull two linked nodes all the way to the link's rest length, sharing the move by the nodes' weights (all of
 *        it to the free one when the other is fixed).
 * @param node First node.
 * @param link Link between them.
 * @param other Second node.
 * @param step Unused; the solver passes it to both link functions.
 */
extern "C" void func_00426370(LibClass173070* node, LibClass173070Link* link, LibClass173070* other, float step)
{
    LibVector4 length;

    vu0_link_load_ends(&other->position, &node->position);

    if (other->fixed == 1 && node->fixed == 1)
    {
        return;
    }

    vu0_link_span_vf23();
    float weight = node->weight;
    vu0_link_square_vf23();
    vu0_link_ones_vf25();
    vu0_link_sum_start_vf24();
    vu0_link_sum_finish_vf24();
    float other_weight = other->weight;
    vu0_link_sqrt_vf24();

    if (node->fixed == 1)
    {
        other_weight = 0.0f;
        weight = 1.0f;
    }
    else if (other->fixed == 1)
    {
        weight = 0.0f;
        other_weight = 1.0f;
    }

    vu0_link_length_vf24();
    vu0_store_vf24(&length);
    vu0_link_reciprocal_vf24();
    bool weightless = weight == 0.0f && other_weight == 0.0f;
    float current = length.x;
    float stretch = current - link->rest_length;
    vu0_link_wait_q();
    vu0_link_unit_vf23();

    if (weightless)
    {
        LibVector4* first = &node->position;
        LibVector4* second = &other->position;
        vu0_set_vf13(0.5f * stretch);
        vu0_link_accumulate_vf10();
        vu0_link_push_vf10_vf13();
        vu0_link_accumulate_vf11();
        vu0_link_pull_vf11_vf13();
        vu0_store_vf10(first);
        vu0_store_vf11(second);
    }
    else
    {
        LibVector4* first = &node->position;
        LibVector4* second = &other->position;
        float share = stretch / (weight + other_weight);
        float second_share = other_weight * share;
        float first_share = weight * share;
        vu0_set_vf13(second_share);
        vu0_set_vf14(first_share);
        vu0_link_accumulate_vf10();
        vu0_link_push_vf10_vf13();
        vu0_link_accumulate_vf11();
        vu0_link_pull_vf11_vf14();
        vu0_store_vf10(first);
        vu0_store_vf11(second);
    }
}

/**
 * @brief Step a node: a fixed node follows its transform, a free one moves by its velocity plus gravity and a force
 *        and minus damping, as its flags ask.
 * @param node Node.
 * @param force Aligned force for LIB_LINK_NODE_FORCE.
 * @param step Time step.
 */
extern "C" void func_004264F0(LibClass173070* node, const LibVector4* force, float step)
{
    if (node->fixed == 1)
    {
        copy_vector(&node->previous_position, &node->position);
        node->transform->set_orientation(&node->orientation);
        LibTransform* transform = node->transform;
        transform->transform_dirty = 1;
        transform->matrix_ready = 0;
        transform->unk51 = 0;
        transform->update_transform_matrix();
        node->position.x = transform->base_transform.m[0][3];
        node->position.y = transform->base_transform.m[1][3];
        node->position.z = transform->base_transform.m[2][3];
        node->position.w = 1.0f;
        transform->transform_dirty = 1;
        transform->matrix_ready = 0;
        transform->unk51 = 0;
        return;
    }

    copy_vector(&node->previous_position, &node->position);
    vu0_link_step_start(&node->position, step, &D_00507F50, &node->velocity);

    if (node->flags & LIB_LINK_NODE_GRAVITY)
    {
        vu0_link_step_gravity();
    }

    if (node->flags & LIB_LINK_NODE_FORCE)
    {
        vu0_link_step_force(force);
    }

    if (node->flags & LIB_LINK_NODE_DAMPING)
    {
        vu0_link_step_damping(node->damping);
    }

    vu0_link_step_finish();
    node->transform->set_orientation(&node->orientation);
    vu0_store_vf16(&node->position);
}

/**
 * @brief Turn each linked parent so its child's position points at the linked node, ease the nodes' orientations
 *        toward their stored targets, move every free node's transform to its simulated position, then read the
 *        positions back from the updated transforms.
 * @param owner Link system.
 * @param rate Rate the orientation easing is scaled by.
 */
extern "C" void func_00426650(LibClass173050* owner, float rate)
{
    LibVector4 position;
    LibMatrix44Value inverse;
    LibVector4 dot;
    FieldVec4B rotation;
    FieldVec4B eased;
    FieldVec4B swung;

    vu0_set_vf29(0.5f);
    s32 count = owner->node_count;
    LibClass173070* nodes = owner->unk24;

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &nodes[i];
        s32 links = node->link_count;

        for (s32 j = 0; j < links; j++)
        {
            LibClass173070Link* link = &node->links[j];

            if (link->blocked)
            {
                continue;
            }

            LibTransform* parent = node->transform;
            LibTransform* child = link->target->transform;

            if (parent != child->parent_transform)
            {
                continue;
            }

            if (node->flags & 0x20)
            {
                parent->set_orientation((const LibVector4*)&node->unk70[0]);
            }

            child->update_transform_matrix();
            func_004CEFD0(lib_get_parent_matrix(child), &inverse);
            position.x = matrix_row(&child->base_transform, 0)->w;
            position.y = matrix_row(&child->base_transform, 1)->w;
            position.z = matrix_row(&child->base_transform, 2)->w;
            position.w = 1.0f;
            ee_transpose_matrix(&inverse, &inverse);
            vu0_direction_pair_begin(&inverse, &position, &link->target->position);
            float limit = 0.99999988f;
            vu0_direction_pair_dot_cross_half();
            vu0_direction_pair_store_dot_half(&dot);

            if (dot.x < limit)
            {
                vu0_direction_pair_start_half_angle();
                vu0_direction_pair_store_rotation(&rotation);
                vu0_quaternion_premultiply_assign(&rotation, (const FieldVec4B*)&parent->orientation);
                parent->copy_orientation((const LibVector4*)&rotation);
            }

            if (node->flags & 0x4)
            {
                LibTransform* transform = node->transform;
                float amount = node->unk10 * rate;
                amount = ee_min(amount, 1.0f);
                const FieldVec4B* from = (const FieldVec4B*)&transform->orientation;
                lib_quaternion_slerp_async(&eased, from, (const FieldVec4B*)&node->unk70[0], amount);
                transform->set_orientation((const LibVector4*)&eased);
            }

            if (!(owner->unk20 <= 1e-6f))
            {
                float amount = owner->unk20 * node->unk20;

                if (!(amount <= 1e-6f))
                {
                    LibTransform* transform = node->transform;
                    float fraction = amount * rate;
                    fraction = ee_min(fraction, 1.0f);
                    const FieldVec4B* from = (const FieldVec4B*)&transform->orientation;
                    lib_quaternion_slerp_async(&swung, from, (const FieldVec4B*)&node->unk70[0x10], fraction);
                    transform->set_orientation((const LibVector4*)&swung);
                }
            }

            parent->transform_dirty = 1;
            parent->matrix_ready = 0;
            parent->unk51 = 0;
            child->transform_dirty = 1;
            child->matrix_ready = 0;
            child->unk51 = 0;
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &nodes[i];

        if (node->unk03 || node->fixed)
        {
            continue;
        }

        if (node->transform->parent_transform)
        {
            LibMatrix44Value world_inverse;
            LibVector4 local;
            func_004CEFD0(node->transform->parent_transform->get_transform_matrix(), &world_inverse);
            vu0_dot_matrix_rows(&world_inverse, &node->position, &local);
            node->transform->set_translation_vector(&local);
        }
        else
        {
            node->transform->set_translation_vector(&node->position);
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &nodes[i];
        node->unk1c = 0;

        if (node->fixed)
        {
            continue;
        }

        LibTransform* transform = node->transform;
        transform->update_transform_matrix();
        node->position.x = transform->base_transform.m[0][3];
        node->position.y = transform->base_transform.m[1][3];
        node->position.z = transform->base_transform.m[2][3];
        node->position.w = 1.0f;
    }
}

/** Ground the link system tests free nodes against; first virtual is the test. */
class LibLinkGround
{
public:
    /**
     * @brief Test a point against the ground.
     * @param point Point to test.
     * @param height Receives the ground height.
     * @param depth Receives the push depth.
     * @return Nonzero when the point is below the ground.
     */
    virtual s32 test(const LibVector4* point, float* height, float* depth);
};

extern "C" LibLinkGround* D_001B61B4;
extern "C" u8 D_001B6518;

// TODO: The accessors below are only here for instruction order. The game forms the segment's address
// before loading the value it copies there, and the transposed matrix's address before the moved flag is set.
/**
 * @brief Get a capsule's segment: its point followed by its axis.
 * @param capsule Capsule.
 * @return The two vectors.
 */
static inline LibVector4* lib_capsule_segment(LibClass172FC0* capsule)
{
    return &capsule->local_point;
}

/**
 * @brief Copy a vector into one half of a capsule's segment.
 * @param segment Segment from lib_capsule_segment.
 * @param index Zero for the point, one for the axis.
 * @param value Vector to copy.
 */
static inline void lib_capsule_set_segment(LibVector4* segment, s32 index, const LibVector4* value)
{
    copy_vector(&segment[index], value);
}

/**
 * @brief Get a transform's transposed matrix.
 * @param transform Transform.
 * @return The transposed matrix.
 */
static inline const LibMatrix44Value* lib_transform_transposed(LibTransform* transform)
{
    return &transform->transposed_transform;
}

/**
 * @brief Test whether a transform's transposed matrix holds its base matrix.
 * @param transform Transform.
 * @return Nonzero when it does.
 */
static inline s32 lib_base_transpose_is_current(const LibTransform* transform)
{
    return transform->unk20e_2;
}

/**
 * @brief Note a collision: half the shape's bounce goes to each end of the link, and both groups are marked moved.
 * @param owner Link system.
 * @param node First node.
 * @param link Link to the second node.
 * @param shape Shape that was hit.
 */
static inline void lib_link_note_hit(LibClass173050* owner, LibClass173070* node, LibClass173070Link* link,
                                     LibClass172AB0* shape)
{
    float radius = shape->unk214;
    float half = 0.5f * radius;
    node->unk1c += half;
    link->target->unk1c += half;

    if (node->group < 0xFF)
    {
        owner->unk2c[node->group] = 1;
    }

    if (link->target->group < 0xFF)
    {
        owner->unk2c[link->target->group] = 1;
    }
}

/** @brief Step the link system: integrate the nodes, apply force fields and links, collide, then aim the transforms. */
void LibClass173050::update()
{
    float step = g_frame_seconds;
    s32 count = node_count;
    LibClass173070* nodes = unk24;

    if (step == 0.0f)
    {
        return;
    }

    float inverse_step = 1.0f / step;

    if (unk30 && (static_cast<LibTransformOwner*>(unk30)->draw_flags & 0x59))
    {
        for (s32 i = 0; i < count; i++)
        {
            LibClass173070* node = &unk24[i];
            LibTransform* transform = node->transform;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            transform->update_transform_matrix();
            node->position.x = transform->base_transform.m[0][3];
            node->position.y = transform->base_transform.m[1][3];
            node->position.z = transform->base_transform.m[2][3];
            node->position.w = 1.0f;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            copy_vector(&node->orientation, &node->transform->orientation);
        }

        return;
    }

    if (!(unk20 < 0.9999f) || (unk30 && (static_cast<LibTransformOwner*>(unk30)->draw_flags & 0x59)))
    {
        for (s32 i = 0; i < count; i++)
        {
            LibClass173070* node = &unk24[i];
            LibTransform* transform = node->transform;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            transform->update_transform_matrix();
            node->position.x = transform->base_transform.m[0][3];
            node->position.y = transform->base_transform.m[1][3];
            node->position.z = transform->base_transform.m[2][3];
            node->position.w = 1.0f;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            node->velocity.x = inverse_step * (node->position.x - node->previous_position.x);
            node->velocity.y = inverse_step * (node->position.y - node->previous_position.y);
            node->velocity.z = inverse_step * (node->position.z - node->previous_position.z);
            copy_vector(&node->orientation, &node->transform->orientation);
        }

        return;
    }

    s32 substeps;

    if (D_001B6518)
    {
        substeps = g_frame_ticks;

        if (substeps <= 0)
        {
            substeps = 1;
        }

        step /= substeps;
        inverse_step = 1.0f / step;
    }
    else
    {
        substeps = 1;
    }

    for (s32 substep = 0; substep < substeps; substep++)
    {
        if (!(unk20 <= 0.0f))
        {
            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];

                if (node->unk20 <= 1e-6f)
                {
                    continue;
                }

                LibTransform* transform = node->transform;
                const LibVector4* orientation = &transform->orientation;

                if (orientation->w != node->orientation.w || orientation->y != node->orientation.y ||
                    orientation->z != node->orientation.z || orientation->x != node->orientation.x)
                {
                    copy_vector(reinterpret_cast<LibVector4*>(&node->unk70[0x10]), orientation);
                }
            }
        }

        if (at_list_end(&D_507C40.sentinel, D_507C40.sentinel.next))
        {
            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];
                node->unk03 = 0;
                func_004264F0(node, reinterpret_cast<LibVector4*>(&unk40), step);
            }
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];
                node->unk03 = 0;
                func_004264F0(node, reinterpret_cast<LibVector4*>(&unk40), step);

                for (LibListSentinel* field = D_507C40.sentinel.next; !at_list_end(&D_507C40.sentinel, field); field = field->next)
                {
                    LibVector4 push;
                    static_cast<LibClass172BD0*>(field)->func_00428500(&node->position, &node->velocity, &push, this);

                    if (!(node->weight <= 0.0f))
                    {
                        float scale = step / node->weight;
                        node->position.x += push.x * scale;
                        node->position.y += push.y * scale;
                        node->position.z += push.z * scale;
                    }
                    else
                    {
                        node->position.x += push.x * step;
                        node->position.y += push.y * step;
                        node->position.z += push.z * step;
                    }
                }
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            LibClass173070* node = &nodes[i];
            s32 links = node->link_count;

            for (s32 j = 0; j < links; j++)
            {
                LibClass173070Link* link = &node->links[j];
                link->target->unk03 = 1;

                switch (link->blocked)
                {
                case 0:
                    func_00426370(node, link, link->target, step);
                    break;
                case 1:
                    func_004261E0(node, link, link->target, step);
                    break;
                }
            }
        }

        u8 moved;

        if (!unk1a)
        {
            func_00426650(this, step);
            s32 groups = group_count;
            moved = 0;

            for (s32 i = 0; i < groups; i++)
            {
                unk2c[i] = 0;
            }
        }
        else
        {
            moved = 1;
        }

        s32 shape_count;

        if (unk1b)
        {
            shape_count = unk16 + D_001B650C;
        }
        else
        {
            shape_count = unk16;
        }

        if (shape_count)
        {
            LibClass172FC0 capsule;
            LibVector4* segment = &capsule.local_point;
            LibVector4 axis;
            LibVector4 direction;
            float first;
            float second;
            axis.w = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];
                s32 links = node->link_count;

                for (s32 j = 0; j < links; j++)
                {
                    LibClass173070Link* link = &node->links[j];

                    if (!(link->flags & 1))
                    {
                        continue;
                    }

                    capsule.unk220 = link->unk24;

                    if (link->flags & 8)
                    {
                        LibTransform* transform = node->transform;

                        if (!lib_base_transpose_is_current(transform))
                        {
                            transform->unk20e_1 = 1;
                            transform->unk20e_0 = 0;
                            ee_transpose_matrix(&transform->transposed_transform, &transform->base_transform);
                            func_004D9E70(node->transform);
                        }

                        for (s32 k = 0; k < shape_count; k++)
                        {
                            LibClass172AB0* shape;

                            if (k >= unk16)
                            {
                                shape = static_cast<LibClass172AB0*>(D_00507CD0[k - unk16]);
                            }
                            else
                            {
                                shape = unk28[k];
                            }

                            vu0_load_vf1(&link->target->position);
                            vu0_link_point_through_inverse(&node->transform->transposed_transform,
                                                           &node->transform->inverse_transform);

                            if (link->flags & 4)
                            {
                                vu0_link_add_offset_vf1(&link->unk00);
                                vu0_store_vf6(&capsule.local_point);
                            }
                            else
                            {
                                vu0_store_vf0(&capsule.local_point);
                            }

                            vu0_store_vf1(&axis);
                            lib_capsule_set_segment(lib_capsule_segment(&capsule), 1, &axis);

                            if (link->flags & 2)
                            {
                                float trim = 1.0f - (link->unk30 + link->unk34);
                                vu0_link_set_vf4_vf3(link->unk30, trim);
                                vu0_link_split_vf1(&capsule.local_point, &capsule.local_axis);

                                if (shape->func_004284F0(&capsule, &link->unk10, &direction, &first, &second))
                                {
                                    moved = 1;
                                    first = link->unk30 + first * (1.0f - trim);
                                    vu0_link_load_direction(&direction, &node->transform->transposed_transform);
                                    vu0_link_rotate_direction(&direction);
                                    func_00425B40(node, link, &direction, first, second);
                                    lib_link_note_hit(this, node, link, shape);
                                }
                            }
                            else
                            {

                                if (shape->func_004284F0(&capsule, &link->unk10, &direction, &first, &second))
                                {
                                    moved = 1;
                                    vu0_link_load_direction(&direction, lib_transform_transposed(node->transform));
                                    vu0_link_rotate_direction(&direction);
                                    func_00425B40(node, link, &direction, first, second);
                                    lib_link_note_hit(this, node, link, shape);
                                }
                            }
                        }
                    }
                    else
                    {
                        if ((link->flags & 4) && !transpose_is_current(node->transform))
                        {
                            LibTransform* transform = node->transform;
                            transform->unk20e_1 = 1;
                            transform->unk20e_0 = 0;
                            ee_transpose_matrix(&transform->transposed_transform, &transform->base_transform);
                        }

                        for (s32 k = 0; k < shape_count; k++)
                        {
                            LibClass172AB0* shape;

                            if (k >= unk16)
                            {
                                shape = static_cast<LibClass172AB0*>(D_00507CD0[k - unk16]);
                            }
                            else
                            {
                                shape = unk28[k];
                            }

                            vu0_link_load_segment(&link->target->position, &node->position);

                            if (link->flags & 4)
                            {
                                vu0_link_rotated_offset(&link->unk00, &node->transform->transposed_transform);
                            }

                            vu0_store_vf2(&capsule.local_point);
                            vu0_link_subtract_start();
                            vu0_store_vf1(&axis);
                            lib_capsule_set_segment(lib_capsule_segment(&capsule), 1, &axis);

                            if (link->flags & 2)
                            {
                                float trim = link->unk30 + link->unk34;
                                LibVector4 start;
                                LibVector4 trimmed;
                                vu0_link_load_trim(&axis, link->unk30, trim);
                                vu0_link_trim_segment(&start, &trimmed);
                                lib_capsule_set_segment(lib_capsule_segment(&capsule), 0, &start);
                                lib_capsule_set_segment(lib_capsule_segment(&capsule), 1, &trimmed);

                                if (shape->func_004284E0(&capsule, &direction, &first, &second))
                                {
                                    moved = 1;
                                    first = link->unk30 + first * (1.0f - trim);
                                    func_00425B40(node, link, &direction, first, second);
                                    lib_link_note_hit(this, node, link, shape);
                                }
                            }
                            else
                            {

                                if (shape->func_004284E0(&capsule, &direction, &first, &second))
                                {
                                    moved = 1;
                                    func_00425B40(node, link, &direction, first, second);
                                    lib_link_note_hit(this, node, link, shape);
                                }
                            }
                        }
                    }
                }
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            LibClass173070* node = &nodes[i];
            LibVector4 pushed;

            if (node->flags & 8)
            {
                LibClass172A20* obstacle = node->unk08;

                if (obstacle && !node->fixed)
                {
                    if (obstacle->func_00425870(&node->position, &pushed, node->unk18))
                    {
                        copy_vector(&node->position, &pushed);
                        node->unk1c += node->unk08->unk214;
                        moved = 1;

                        if (node->group < 0xFF)
                        {
                            unk2c[node->group] = 1;
                        }
                    }
                }
            }

            if (unk1b && !node->fixed)
            {
                s32 retained = D_001B6514;

                for (s32 k = 0; k < retained; k++)
                {
                    if (static_cast<LibClass172A20*>(D_00507E50[k])->func_00425870(&node->position, &pushed, node->unk18))
                    {
                        copy_vector(&node->position, &pushed);
                        node->unk1c += static_cast<LibClass172A20*>(D_00507E50[k])->unk214;
                        moved = 1;

                        if (node->group < 0xFF)
                        {
                            unk2c[node->group] = 1;
                        }
                    }
                }
            }

            if ((node->flags & 0x10) && D_001B61B4 && !node->fixed)
            {
                LibVector4 point;
                float height;
                float depth;
                set_vector(&point, node->position.x, node->position.y + node->unk18, node->position.z, 1.0f);

                if (D_001B61B4->test(&point, &height, &depth))
                {
                    node->position.y = height - node->unk18;
                    node->unk1c += depth;
                    moved = 1;

                    if (node->group < 0xFF)
                    {
                        unk2c[node->group] = 1;
                    }
                }
            }
        }

        if (unk1a)
        {
            func_00426650(this, step);
        }
        else if (moved)
        {
            LibVector4 position;
            LibMatrix44Value inverse;
            LibVector4 dot;
            FieldVec4B rotation;
            vu0_set_vf29_word(0x3F000000);

            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];
                s32 links = node->link_count;

                for (s32 j = 0; j < links; j++)
                {
                    LibClass173070Link* link = &node->links[j];
                    LibClass173070* other = link->target;
                    LibTransform* parent;
                    LibTransform* child = other->transform;
                    parent = node->transform;

                    if (link->blocked)
                    {
                        continue;
                    }

                    if (!unk2c[node->group] && !unk2c[other->group])
                    {
                        continue;
                    }

                    if (parent != child->parent_transform)
                    {
                        continue;
                    }

                    child->transform_dirty = 1;
                    child->matrix_ready = 0;
                    child->unk51 = 0;
                    parent->transform_dirty = 1;
                    parent->matrix_ready = 0;
                    parent->unk51 = 0;
                    child->update_transform_matrix();
                    func_004CEFD0(lib_get_parent_matrix(child), &inverse);
                    position.x = matrix_row(&child->base_transform, 0)->w;
                    position.y = matrix_row(&child->base_transform, 1)->w;
                    position.z = matrix_row(&child->base_transform, 2)->w;
                    position.w = 1.0f;
                    ee_transpose_matrix(&inverse, &inverse);
                    vu0_direction_pair_begin(&inverse, &position, &link->target->position);
                    float limit = 0.99999988f;
                    vu0_direction_pair_dot_cross_half();
                    vu0_direction_pair_store_dot_half(&dot);

                    if (dot.x < limit)
                    {
                        vu0_direction_pair_start_half_angle();
                        vu0_direction_pair_store_rotation(&rotation);
                        vu0_quaternion_premultiply_assign(&rotation, (const FieldVec4B*)&parent->orientation);
                        parent->copy_orientation((const LibVector4*)&rotation);
                    }

                    child->transform_dirty = 1;
                    child->matrix_ready = 0;
                    child->unk51 = 0;
                    parent->transform_dirty = 1;
                    parent->matrix_ready = 0;
                    parent->unk51 = 0;
                }
            }

            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];

                if (node->unk03 || node->fixed)
                {
                    continue;
                }

                if (node->transform->parent_transform)
                {
                    LibMatrix44Value world_inverse;
                    LibVector4 local;
                    func_004CEFD0(node->transform->parent_transform->get_transform_matrix(), &world_inverse);
                    vu0_dot_matrix_rows(&world_inverse, &node->position, &local);
                    node->transform->set_translation_vector(&local);
                }
                else
                {
                    node->transform->set_translation_vector(&node->position);
                }
            }

            for (s32 i = 0; i < count; i++)
            {
                LibClass173070* node = &nodes[i];

                if (node->fixed)
                {
                    continue;
                }

                LibTransform* transform = node->transform;
                transform->update_transform_matrix();
                node->position.x = transform->base_transform.m[0][3];
                node->position.y = transform->base_transform.m[1][3];
                node->position.z = transform->base_transform.m[2][3];
                node->position.w = 1.0f;
            }
        }

        vu0_link_velocity_start(inverse_step);
        // TODO: The game numbers these three constants before everything else in the loop, which only locals do.
        float zero = 0.0f;
        float one = 1.0f;
        float limit = 1.9f;

        for (s32 i = 0; i < count; i++)
        {
            LibClass173070* node = &nodes[i];
            vu0_link_velocity(&node->position, &node->previous_position);

            if (!(node->unk1c <= zero))
            {
                vu0_link_scale_velocity(one - ee_min(limit, node->unk1c));
            }

            vu0_store_vf2(&node->velocity);
            copy_vector(&node->orientation, &node->transform->orientation);
        }
    }
}

struct SmallConditionalInput04
{
    u8 unk00[4];
    float unk04;
};

/**
 * @brief Set the output values when the input float is positive.
 * @param value Input record; its float at 0x4 is tested.
 * @param zero_output Receives zero.
 * @param small_output Receives 0.05.
 * @return 1 when the outputs were set, otherwise 0.
 */
s32 LibClass1730D8::func_004284A0(const void* value, float* zero_output, float* small_output)
{
    const SmallConditionalInput04* state = (const SmallConditionalInput04*)value;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return 1;
    }

    return 0;
}

/**
 * @brief Test against another shape; the base shape never touches anything.
 * @param other Other shape; unused.
 * @param direction Unused.
 * @param first Unused.
 * @param second Unused.
 * @return Always 0.
 */
s32 LibClass172AB0::func_004284E0(LibClass172AB0* other, LibVector4* direction, float* first, float* second)
{
    return 0;
}

/**
 * @brief Test against another shape with a scale; the base shape never touches anything.
 * @param other Other shape; unused.
 * @param scale Unused.
 * @param direction Unused.
 * @param first Unused.
 * @param second Unused.
 * @return Always 0.
 */
s32 LibClass172AB0::func_004284F0(LibClass172AB0* other, const LibVector4* scale, LibVector4* direction, float* first,
                                  float* second)
{
    return 0;
}

/**
 * @brief Work out the effect at a position; the base adds nothing.
 * @param position Unused.
 * @param unk Unused.
 * @param output Unused.
 * @param source Unused.
 */
void LibClass172BD0::func_00428500(const LibVector4* position, const void* unk, LibVector4* output, const void* source)
{
}

// TODO: Like LibClass173380::update, the game enters this list loop with a jump to its test instead of a guard, which
// I've only got with loop rotation off.
#pragma push
#pragma opt_rotateloops off

/** @brief Update every node in the list, in order. */
void LibClass173080::update()
{
    LibListSentinel* end = &sentinel;
    LibListSentinel* node = end->next;

    while (end != node)
    {
        static_cast<LibListObject*>(node)->update();
        node = node->next;
    }
}
#pragma pop

/**
 * @brief Give a group number to every node reachable over unblocked links whose target's transform hangs off the
 * node's own transform, stopping at a link between two nodes that are both grouped already.
 * @param owner Node owner, passed on.
 * @param node Node to spread from.
 * @param group Group number.
 * @return Whether any node was grouped.
 */
extern "C" bool func_00428570(LibClass173050* owner, LibClass173070* node, s32 group)
{
    bool grouped = false;
    s32 count = node->link_count;

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070Link* link = &node->links[i];

        if (node->group != 0xFF && link->target->group != 0xFF)
        {
            return grouped;
        }

        if (link->target->transform->parent_transform == node->transform && !link->blocked)
        {
            node->group = group;
            link->target->group = group;
            func_00428570(owner, link->target, group);
            grouped = true;
        }
    }

    return grouped;
}

/**
 * @brief Set the links up from the nodes' current transforms: each node starts at its transform's position at rest
 *        with its orientation copied, each link's rest length becomes the current distance, the nodes are grouped
 *        along their links, and the group buffer is reallocated for the group count.
 * @param owner Link system.
 */
extern "C" void func_00428670(LibClass173050* owner)
{
    s32 count = owner->node_count;

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &owner->unk24[i];
        LibTransform* transform = node->transform;

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        node->position.x = transform->base_transform.m[0][3];
        node->position.y = transform->base_transform.m[1][3];
        node->position.z = transform->base_transform.m[2][3];
        node->position.w = 1.0f;
        copy_vector(&node->previous_position, &node->position);
        copy_vector(&node->orientation, &transform->orientation);
        copy_vector((LibVector4*)&node->unk70[0], &transform->orientation);
        copy_vector((LibVector4*)&node->unk70[0x10], &transform->orientation);
        *(unsigned __int128*)&node->velocity = 0;
        owner->unk24[i].group = 0xFF;
    }

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &owner->unk24[i];
        s32 links = node->link_count;

        for (s32 j = 0; j < links; j++)
        {
            LibClass173070Link* link = &node->links[j];
            LibVector4 distance;
            vu0_link_distance(&node->position, &link->target->position, &distance);
            link->rest_length = distance.x;
        }
    }

    s32 groups = 0;

    for (s32 i = 0; i < count; i++)
    {
        if (func_00428570(owner, &owner->unk24[i], groups))
        {
            groups++;
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        LibClass173070* node = &owner->unk24[i];

        if (node->group == 0xFF)
        {
            node->group = 0;
        }
    }

    delete[] owner->unk2c;
    owner->group_count = groups;
    owner->unk2c = new (0) u8[owner->group_count];
}

/**
 * @brief Detach and destroy every object in the second retained set that was added with a tag, then trim the set.
 * @param tag Tag to release.
 */
void func_004288C0(u8 tag)
{
    s32 i;

    for (i = 0; i < D_001B6514; i++)
    {
        if (D_00507E50[i] != 0 && D_00507E10[i] == tag)
        {
            lib_object_detach_owner(D_00507E50[i]);
            D_00507E50[i]->destroy();
            D_00507E50[i] = 0;
        }
    }

    while (D_001B6514 > 0)
    {
        if (D_00507E50[D_001B6514 - 1] != 0)
        {
            break;
        }

        D_001B6514--;
    }
}

/**
 * @brief Add an object to the second retained set, reusing a free slot first.
 * @param object Object to retain.
 * @param kind Kind byte stored with it.
 */
extern "C" void func_00428A50(LibListObject* object, u8 kind)
{
    s32 i;

    for (i = 0; i < D_001B6514; i++)
    {
        if (D_00507E50[i] == 0)
        {
            D_00507E50[i] = object;
            D_00507E10[i] = kind;
            return;
        }
    }

    if (D_001B6514 < 64)
    {
        D_00507E10[D_001B6514] = kind;
        D_00507E50[D_001B6514] = object;
        D_001B6514++;
    }
}

/**
 * @brief Count the objects in the second retained set.
 * @return Number of occupied slots.
 */
s32 func_00428AF0(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < D_001B6514; i++)
    {
        if (D_00507E50[i] != 0)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Count the objects in the first retained set.
 * @return Number of occupied slots.
 */
s32 func_00428B40(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < D_001B650C; i++)
    {
        if (D_00507CD0[i] != 0)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Detach and destroy every object in the first retained set that was added with a tag, then trim the set.
 * @param tag Tag to release.
 */
void func_00428B90(u8 tag)
{
    s32 i;

    for (i = 0; i < D_001B650C; i++)
    {
        if (D_00507CD0[i] != 0 && D_00507DD0[i] == tag)
        {
            lib_object_detach_owner(D_00507CD0[i]);
            D_00507CD0[i]->destroy();
            D_00507CD0[i] = 0;
        }
    }

    while (D_001B650C > 0)
    {
        if (D_00507CD0[D_001B650C - 1] != 0)
        {
            break;
        }

        D_001B650C--;
    }
}

/**
 * @brief Add an object to the first retained set, reusing a free slot first.
 * @param object Object to retain.
 * @param kind Kind byte stored with it.
 */
extern "C" void func_00428D20(LibListObject* object, u8 kind)
{
    s32 i;

    for (i = 0; i < D_001B650C; i++)
    {
        if (D_00507CD0[i] == 0)
        {
            D_00507CD0[i] = object;
            D_00507DD0[i] = kind;
            return;
        }
    }

    if (D_001B650C < 64)
    {
        D_00507DD0[D_001B650C] = kind;
        D_00507CD0[D_001B650C] = object;
        D_001B650C++;
    }
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Always 4.
 */
s32 LibClass172AB0::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the transform. */
LibClass172B40::~LibClass172B40()
{
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Always 4.
 */
s32 LibClass172B40::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the transform. */
LibClass172C60::~LibClass172C60()
{
}

/** @brief Destroy the transform. */
LibClass172CF0::~LibClass172CF0()
{
}

/** @brief Destroy the transform. */
LibClass172D80::~LibClass172D80()
{
}

/** @brief Destroy the transform. */
LibClass172E10::~LibClass172E10()
{
}

/** @brief Destroy the transform. */
LibClass172EA0::~LibClass172EA0()
{
}

/** @brief Destroy the transform. */
LibClass172F30::~LibClass172F30()
{
}

/** @brief Destroy the array and release both buffers. */
LibClass173050::~LibClass173050()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/** @brief Release the buffer's allocation. */
LibClass173070::~LibClass173070()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

/**
 * @brief Return the list kind.
 * @return Five.
 */
s32 LibClass173050::get_default_list_kind()
{
    return 5;
}

/** @brief Destroy the list. */
LibClass173080::~LibClass173080()
{
}
