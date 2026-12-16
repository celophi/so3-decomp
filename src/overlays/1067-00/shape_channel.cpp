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
static inline void field_copy_volume(FieldClass153570* channel, const FieldClass153570* source)
{
    channel->volume = source->volume;
}

extern "C" {

/** @brief Destroy the object. */
FieldClass153570::~FieldClass153570()
{
}

/** @brief Do nothing. */
void FieldClass153570::func_0020BDA0()
{
}

// TODO: Only an inline depth of two keeps the sphere copies out of line while every other vector copy stays inline.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Copy the source channel.
 * @param other Source channel.
 */
void FieldClass153570::func_0020BD00(FieldClass154D20* other)
{
    FieldClass153570* source = static_cast<FieldClass153570*>(other);
    field_copy_volume(this, source);
    unk90.prefix.unk00 = source->unk90.prefix.unk00;
    unk90.prefix.flags = source->unk90.prefix.flags;
    unk90.prefix.shape_count = source->unk90.prefix.shape_count;
    unk90.prefix.unk04 = source->unk90.prefix.unk04;
    unk90.prefix.unk08 = source->unk90.prefix.unk08;
    unk90.prefix.unk0c = source->unk90.prefix.unk0c;
    unk90.min = source->unk90.min;
    unk90.max = source->unk90.max;
    unkC0 = source->unkC0;
    unkC4 = source->unkC4;
    unkC8 = source->unkC8;
    unkC9 = source->unkC9;
    unkCA = source->unkCA;
    unkCB = source->unkCB;
    unkCC = source->unkCC;
    unkCE = source->unkCE;
    reinterpret_cast<FieldVec4B&>(unkD0) = reinterpret_cast<const FieldVec4B&>(source->unkD0);

    for (s32 i = 0; i < 3; i++)
    {
        reinterpret_cast<FieldVec4B&>(unke0[i]) = reinterpret_cast<const FieldVec4B&>(source->unke0[i]);
        reinterpret_cast<FieldVec4B&>(unke0[i].unk10) = reinterpret_cast<const FieldVec4B&>(source->unke0[i].unk10);
    }
}
#pragma pop

/**
 * @brief Copy the corners, the sphere and the half size.
 * @param other Box to copy.
 * @return This box.
 */
FieldBounds40& FieldBounds40::operator=(const FieldBounds40& other)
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
static inline void field_store_sphere(FieldClass153570* channel, const FieldVec4B& sphere)
{
    reinterpret_cast<FieldVec4B&>(channel->unkD0) = sphere;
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
void func_0024C6E0(FieldClass153570* channel)
{
    FieldShapeData30* shape = channel->unk00;
    func_0024CA20(&channel->volume.bounds, reinterpret_cast<const FieldVec4A*>(&shape->min),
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
        FieldShapeRecord20* record = &channel->unke0[i];
        FieldShapeRecordInfo* info = &channel->unke0[i].unk0c;
        record->unk10 = reinterpret_cast<const FieldVec4A&>(*sphere);
        FieldVec4A size;
        size.x = size.y = size.z = sphere->w;
        record->unk00 = size.x;
        record->unk04 = size.y;
        record->unk08 = size.z;
        info->unk00_0_3 = 1;
        info->unk00_4 = 0;
        info->unk00_5 = i == 2 ? 1 : 0;
        info->unk00_6 = 0;
        info->unk00_7_15 = 0;
        info->unk02 = i;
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
static inline void field_set_bounds_sphere(FieldBounds40* bounds, float scale)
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
 * @param bounds Box to set.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
void func_0024CA20(FieldBounds40* bounds, const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(bounds->min) = *min;
    reinterpret_cast<FieldVec4B&>(bounds->max) = *max;
    field_set_bounds_sphere(bounds, 0.5f);
    bounds->half_size.x = 0.5f * (bounds->max.x - bounds->min.x);
    bounds->half_size.y = 0.5f * (bounds->max.y - bounds->min.y);
    bounds->half_size.z = 0.5f * (bounds->max.z - bounds->min.z);
    bounds->half_size.w = 1.0f;
}

/** @brief Set up the embedded single-shape data. */
FieldClass153570::FieldClass153570()
{
    unkC8 = 3;
    unkCB = 0;
    unkCC = 0;
    unkCE = -1;
    reinterpret_cast<FieldVec4B&>(unkD0) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
    unk80.unk00 = &unk90;
    unk90.prefix.unk00 = 2;
    unk90.prefix.flags = 0x80;
    unk90.prefix.shape_count = 1;
    unk90.prefix.unk04 = 3;
    unk90.prefix.unk0c = unke0;
    unkC0 = 0;
    unkC4 = 0;
    unkC9 = unkC8;
    unkCA = 0x20;
    unkCE = 0;
}
}
