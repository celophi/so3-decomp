#include "include_asm.h"
#include "types.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"

// TODO: The game calls FieldVec4B's assignment out of line for the spheres only, which needs the volume's assignment
// one inline level below this helper; I don't know what the original wrapper was.
/**
 * @brief Copy a channel's volume.
 * @param channel Channel receiving the copy.
 * @param source Channel to copy.
 */
static inline void field_copy_volume(FieldBoundShapeChannel* channel, const FieldBoundShapeChannel* source)
{
    channel->volume = source->volume;
}

/** @brief Destroy the object. */
FieldBoundShapeChannel::~FieldBoundShapeChannel()
{
}

/** @brief Do nothing. */
void FieldBoundShapeChannel::update_channel()
{
}

// TODO: Only an inline depth of two keeps the sphere copies out of line while every other vector copy stays inline.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Copy the source channel.
 * @param other Source channel.
 */
void FieldBoundShapeChannel::copy_channel(FieldShapeChannel* other)
{
    FieldBoundShapeChannel* source = static_cast<FieldBoundShapeChannel*>(other);
    field_copy_volume(this, source);
    body_data.prefix.unk00 = source->body_data.prefix.unk00;
    body_data.prefix.flags = source->body_data.prefix.flags;
    body_data.prefix.shape_count = source->body_data.prefix.shape_count;
    body_data.prefix.unk04 = source->body_data.prefix.unk04;
    body_data.prefix.entries = source->body_data.prefix.entries;
    body_data.prefix.records = source->body_data.prefix.records;
    body_data.min = source->body_data.min;
    body_data.max = source->body_data.max;
    body_descriptor.children = source->body_descriptor.children;
    body_descriptor.transform = source->body_descriptor.transform;
    body_descriptor.shape_masks[0] = source->body_descriptor.shape_masks[0];
    body_descriptor.shape_masks[1] = source->body_descriptor.shape_masks[1];
    body_descriptor.flags = source->body_descriptor.flags;
    body_descriptor.kind = source->body_descriptor.kind;
    body_descriptor.entry_index = source->body_descriptor.entry_index;
    body_descriptor.record_index = source->body_descriptor.record_index;
    reinterpret_cast<FieldVec4B&>(body_descriptor.bounding_sphere) = reinterpret_cast<const FieldVec4B&>(source->body_descriptor.bounding_sphere);

    for (s32 i = 0; i < 3; i++)
    {
        reinterpret_cast<FieldVec4B&>(body_records[i]) = reinterpret_cast<const FieldVec4B&>(source->body_records[i]);
        reinterpret_cast<FieldVec4B&>(body_records[i].centre) = reinterpret_cast<const FieldVec4B&>(source->body_records[i].centre);
    }
}
#pragma pop

/**
 * @brief Copy the corners, the sphere and the half size.
 * @param other Box to copy.
 * @return This box.
 */
FieldBoxBounds& FieldBoxBounds::operator=(const FieldBoxBounds& other)
{
    min = other.min;
    max = other.max;
    sphere = other.sphere;
    half_size = other.half_size;
    return *this;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Read a sphere's radius.
 * @param sphere Sphere with the radius as w.
 * @return The radius.
 */
static inline float field_sphere_radius(const FieldVec4B* sphere)
{
    return sphere->w;
}

/**
 * @brief Find one of a channel's spheres.
 * @param spheres First sphere.
 * @param index Sphere index.
 * @return The sphere.
 */
static inline FieldVec4B* field_sphere_at(FieldVec4B* spheres, s32 index)
{
    return &spheres[index];
}

/**
 * @brief Store the sphere around a channel's three spheres.
 * @param channel Channel to update.
 * @param sphere Centre with the radius as w.
 */
static inline void field_store_sphere(FieldBoundShapeChannel* channel, const FieldVec4B& sphere)
{
    reinterpret_cast<FieldVec4B&>(channel->body_descriptor.bounding_sphere) = sphere;
}

/**
 * @brief Put three spheres of one radius at the origin.
 * @param spheres First of the three spheres.
 * @param radius Radius for each.
 */
static inline void field_reset_spheres(FieldVec4B* spheres, float radius)
{
    for (s32 i = 0; i < 3; i++)
    {
        spheres[i] = FieldVec4B(0.0f, 0.0f, 0.0f, radius);
    }
}

/**
 * @brief Fit three spheres along the channel shape's box, describe them as shape records, then store the sphere
 *        around all three.
 * @param channel Channel to update.
 */
void fit_channel_spheres(FieldBoundShapeChannel* channel)
{
    FieldShapeAttributes* shape = channel->data;
    channel->volume.bounds.set_box(reinterpret_cast<const FieldVec4A*>(&shape->min),
                  reinterpret_cast<const FieldVec4A*>(&shape->max));

    float radius = channel->volume.bounds.half_size.x > channel->volume.bounds.half_size.z ? channel->volume.bounds.half_size.x
                                                                               : channel->volume.bounds.half_size.z;

    field_reset_spheres(channel->volume.spheres, radius);

    channel->volume.spheres[0].y = channel->volume.bounds.sphere.y - 0.5f * channel->volume.bounds.half_size.y;
    channel->volume.spheres[1].y = channel->volume.bounds.sphere.y;
    channel->volume.spheres[2].y = 1.6f * -radius;

    FieldVec4B centre(0.0f, 0.0f, 0.0f, 1.0f);

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        centre += *sphere;
        FieldShapeRecord* record = &channel->body_records[i];
        FieldShapeRecordInfo* info = &channel->body_records[i].info;
        record->centre = reinterpret_cast<const FieldVec4A&>(*sphere);
        FieldVec4A size;
        size.x = size.y = size.z = sphere->w;
        record->half_x = size.x;
        record->half_y = size.y;
        record->half_z = size.z;
        info->shape_type = 1;
        info->every_third_frame = 0;
        info->is_last = i == 2 ? 1 : 0;
        info->unk00_6 = 0;
        info->unk00_7_15 = 0;
        info->id = i;
    }

    centre *= 1.0f / 3.0f;
    float extent = 0.0f;

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        FieldVec4B difference;
        difference = *sphere - centre;
        float reach = field_length(difference) + field_sphere_radius(sphere);

        if (extent < reach)
        {
            extent = reach;
        }
    }

    centre.w = extent;
    field_store_sphere(channel, centre);
}

/**
 * @brief Set a box's sphere: the scaled sum of its corners, with the length of the scaled half diagonal as w.
 * @param bounds Box whose corners are set.
 * @param scale Scale for the sum and difference of the corners.
 */
static inline void field_set_bounds_sphere(FieldBoxBounds* bounds, float scale)
{
    FieldVec4A scale_vector;
    scale_vector.x = scale;
    bounds->sphere.x = scale * (bounds->min.x + bounds->max.x);
    bounds->sphere.y = scale * (bounds->min.y + bounds->max.y);
    bounds->sphere.z = scale * (bounds->min.z + bounds->max.z);
    vu0_bounds_sphere(&bounds->sphere, &bounds->min, &bounds->max, &scale_vector);
}

/**
 * @brief Set a box's corners, then derive the sphere around it and its half size.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
void FieldBoxBounds::set_box(const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(this->min) = *min;
    reinterpret_cast<FieldVec4B&>(this->max) = *max;
    field_set_bounds_sphere(this, 0.5f);
    half_size.x = 0.5f * (this->max.x - this->min.x);
    half_size.y = 0.5f * (this->max.y - this->min.y);
    half_size.z = 0.5f * (this->max.z - this->min.z);
    half_size.w = 1.0f;
}

/** @brief Point the built-in shape at its data: one descriptor with three sphere records. */
FieldBoundShapeChannel::FieldBoundShapeChannel()
{
    body_descriptor.shape_masks[0] = 3;
    body_descriptor.kind = 0;
    body_descriptor.entry_index = 0;
    body_descriptor.record_index = -1;
    reinterpret_cast<FieldVec4B&>(body_descriptor.bounding_sphere) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
    body_shape.data = &body_data;
    body_data.prefix.unk00 = 2;
    body_data.prefix.flags = 0x80;
    body_data.prefix.shape_count = 1;
    body_data.prefix.unk04 = 3;
    body_data.prefix.records = body_records;
    body_descriptor.children = 0;
    body_descriptor.transform = 0;
    body_descriptor.shape_masks[1] = body_descriptor.shape_masks[0];
    body_descriptor.flags = 0x20;
    body_descriptor.record_index = 0;
}
