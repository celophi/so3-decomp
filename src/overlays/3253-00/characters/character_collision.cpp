#include "overlays/3253-00/characters/character_collision.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/animation_kernel.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/interface/damage_draw.h"
#include "overlays/3253-00/effects/shape_lines.h"

/** @brief Advance the motion and place the model of the body; the debug options decide which shape lines are shown. */
void BattleActorBody::update()
{
    if (shape_lines != 0)
    {
        if (!g_battle->app->shows_movement_shapes && !g_battle->app->shows_attack_shapes)
        {
            shape_lines->visible = false;
        }
        else
        {
            shape_lines->visible = true;

            if (g_battle->app->shows_movement_shapes)
            {
                shape_lines->unkcc_4 = true;
                shape_lines->unkcc_3 = false;
            }
            else
            {
                shape_lines->unkcc_4 = false;
                shape_lines->unkcc_3 = false;
            }

            if (g_battle->app->shows_attack_shapes)
            {
                shape_lines->unkcc_2 = true;
            }
            else
            {
                shape_lines->unkcc_2 = false;
            }
        }
    }

    BattleEffectBody::update();
}
#pragma pop

/** @brief Release the lines around the shapes of the body. */
void BattleActorBody::release_effects()
{
    if (shape_lines != 0)
    {
        shape_lines->release();
        shape_lines = 0;
    }
}

#include "overlays/lib/shape.h"
#include "overlays/lib/vector_inlines.h"
/** Spheres of one body part. */
struct Battle26FB60Object
{
    u8 unk00[0x40];
    FieldVec4B unk40[3];
    s32 unk70;
    u8 unk74[0xC];
};

/** Built-in collision shape: header, one descriptor and its sphere records. */
struct Battle26FB60Object2
{
    FieldShapeAttributes unk00;
    FieldShapeDescriptor unk30;
    FieldShapeRecord unk50[3];
};

struct Battle26FB60Object7
{
    u8 unk00[0x5C];
    LibTransformOwner* unk58;
    u8 unk5c[0x260];
    Battle26FB60Object2 unk2c0;
    Battle26FB60Object2 unk370;
    Battle26FB60Object unk420[2];
};

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float get_length(const FieldVec4B& v)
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
static inline float get_radius(const FieldVec4B* sphere)
{
    return sphere->w;
}

/**
 * @brief Store the sphere around a shape's records.
 * @param shape Shape to update.
 * @param sphere Centre with the radius as w.
 */
static inline void set_bounding_sphere(FieldShapeDescriptor* shape, const FieldVec4B& sphere)
{
    reinterpret_cast<FieldVec4B&>(shape->bounding_sphere) = sphere;
}

/**
 * @brief Return a sphere of a body part.
 * @param part Body part.
 * @param index Sphere number.
 * @return Sphere.
 */
static inline FieldVec4B* get_sphere(Battle26FB60Object* part, s32 index)
{
    return &part->unk40[index];
}

/**
 * @brief Set the number of shapes.
 * @param attributes Attributes to change.
 * @param count Number of shapes.
 */
static inline void set_count(FieldShapeAttributes* attributes, s32 count)
{
    attributes->prefix.unk04 = count;
}

/**
 * @brief Set the transform a shape follows.
 * @param shape Shape to change.
 * @param transform Transform.
 */
static inline void set_transform(FieldShapeDescriptor* shape, LibTransformOwner* transform)
{
    shape->transform = transform;
}

/**
 * @brief Build the body shape and the ground shape of an actor from their spheres.
 * @param self Actor body.
 */
void build_body_shapes(Battle26FB60Object7* self)
{
    FieldShapeRecord* records;
    FieldShapeDescriptor* shape;
    FieldShapeAttributes* attributes;

    for (s32 i = 0; i < 2; i++)
    {
        if (i == 0)
        {
            attributes = &self->unk2c0.unk00;
            records = self->unk2c0.unk50;
            shape = &self->unk2c0.unk30;
        }
        else
        {
            attributes = &self->unk370.unk00;
            records = self->unk370.unk50;
            shape = &self->unk370.unk30;
        }

        Battle26FB60Object* part = &self->unk420[i];
        set_count(attributes, part->unk70);
        set_transform(shape, self->unk58);
        FieldVec4B centre;
        clear_vector((LibVector4*)&centre);
        s32 count = part->unk70;

        for (s32 j = 0; j < count; j++)
        {
            const FieldVec4B* sphere = &part->unk40[j];
            centre.x += sphere->x;
            centre.y += sphere->y;
            centre.z += sphere->z;
            records[j].centre = reinterpret_cast<const FieldVec4A&>(*sphere);
            FieldShapeRecordInfo* info = &records[j].info;
            FieldVec4A size;
            size.x = size.y = size.z = sphere->w;
            records[j].half_x = size.x;
            records[j].half_y = size.y;
            records[j].half_z = size.z;
            info->shape_type = 1;
            info->every_third_frame = 0;
            info->is_last = j == count - 1 ? 1 : 0;
            info->unk00_6 = 0;
            info->unk00_7_15 = 0;
            info->id = j;
        }

        float inverse_count = 1.0f / count;
        centre.x *= inverse_count;
        centre.y *= inverse_count;
        centre.z *= inverse_count;
        float extent = 0.0f;

        for (s32 j = 0; j < count; j++)
        {
            FieldVec4B* sphere = &part->unk40[j];
            FieldVec4B difference(*sphere);
            difference.x -= centre.x;
            difference.y -= centre.y;
            difference.z -= centre.z;
            // TODO: This measures the centre, not the difference.
            float reach = get_length(centre);
            reach += get_radius(get_sphere(part, j));

            if (extent < reach)
            {
                extent = reach;
            }
        }

        centre.w = extent;
        set_bounding_sphere(shape, centre);
    }
}

/** Box with the sphere around it and its half size. */
struct BattleBoxBounds
{
    void set_box(const FieldVec4A* min, const FieldVec4A* max);

    FieldVec4B min;
    FieldVec4B max;
    FieldVec4B sphere;
    FieldVec4B half_size;
};

struct Battle26FE50Object3
{
    FieldVec4B unk00[4];
    FieldVec4B unk40[3];
    u8 unk70[0x10];
};

struct Battle26FE50Object2
{
    u8 unk00[0x50];
    LibScene* unk50;
    u8 unk54[0x8];
    LibTransform* unk5c;
    u8 unk60[0x230];
    Battle26FE50Object* unk290;
    u8 unk294[0x60];
    LibTransform* unk2f4;
    u8 unk2f8[0xAC];
    LibTransform* unk3a4;
    u8 unk3a8[0x78];
    Battle26FE50Object3 unk420[2];
    u8 unk520[0x8];
    void* unk528;
    u8 unk52c[0x8];
    BattleShapeLines* shape_lines;
};

struct Battle26FE50ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle26FE50Object : public Battle26FE50ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

void set_body_spheres(void* object0, void* object1, s32 value2);

/**
 * @brief Give an actor its loaded collision shape and build the simple shapes and the debug lines around it.
 * @param self Actor body.
 * @param shape_data Loaded shape data, or null to keep the current shape.
 * @param buffer Memory that holds the data and is freed with the shape, or 0.
 */
void set_up_body_shapes(Battle26FE50Object2* self, void* shape_data, s32 buffer)
{
    if (shape_data != 0)
    {
        load_collision_shape(self, shape_data, buffer);
        s32 bounds = self->unk290->unk00;

        for (s32 i = 0; i < 2; i++)
        {
            func_002774E0((void*)(s32)&self->unk420[i], (void*)(bounds + 0x10), (void*)(bounds + 0x20));
            set_body_spheres(&self->unk420[i], self, i);
        }

        build_body_shapes((Battle26FB60Object7*)self);

        if (self->shape_lines != 0)
        {
            self->shape_lines->release();
            self->shape_lines = 0;
        }

        self->shape_lines = new (183, D_3E15C0) BattleShapeLines((FieldShapeResource*)self->unk290);

        for (s32 i = 0; i < 3; i++)
        {
            self->shape_lines->func_003F95E0(get_sphere((Battle26FB60Object*)&self->unk420[0], i), self->unk5c);
        }

        self->shape_lines->func_003F96A0(self->unk420[0].unk00, self->unk5c);
        self->shape_lines->unkcc_2 = false;
        self->shape_lines->unkcc_4 = true;
        self->shape_lines->unkcc_3 = false;
        battle_show_shape_lines(self->shape_lines);
    }
}

struct Battle250170Object;
class Battle2700B0Object;
class Battle2703A0Object;

extern u8 D_15F5C0[];
extern u8 D_15F9B0[];

/**
 * @brief Set a box's sphere: the scaled sum of its corners, with the length of the scaled half diagonal as w.
 * @param bounds Box whose corners are set.
 * @param scale Scale for the sum and difference of the corners.
 */
static inline void set_box_sphere(BattleBoxBounds* bounds, float scale)
{
    FieldVec4A scale_vector;
    scale_vector.x = scale;
    bounds->sphere.x = scale * (bounds->min.x + bounds->max.x);
    bounds->sphere.y = scale * (bounds->min.y + bounds->max.y);
    bounds->sphere.z = scale * (bounds->min.z + bounds->max.z);
    vu0_bounds_sphere(&bounds->sphere, &bounds->min, &bounds->max, &scale_vector);
}

/**
 * @brief Set the corners of a box, then derive the sphere around it and its half size.
 * @param min Smallest corner.
 * @param max Largest corner.
 */
void BattleBoxBounds::set_box(const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(this->min) = *min;
    reinterpret_cast<FieldVec4B&>(this->max) = *max;
    set_box_sphere(this, 0.5f);
    half_size.x = 0.5f * (this->max.x - this->min.x);
    half_size.y = 0.5f * (this->max.y - this->min.y);
    half_size.z = 0.5f * (this->max.z - this->min.z);
    half_size.w = 1.0f;
}

/**
 * @brief Give an actor its loaded collision shape in place of the old one.
 * @param self Actor body.
 * @param shape_data Loaded shape data, or null to keep the current shape.
 * @param buffer Memory that holds the data and is freed with the shape, or 0.
 */
void load_collision_shape(Battle26FE50Object2* self, void* shape_data, s32 buffer)
{
    if (shape_data != 0)
    {
        if (self->unk290 != 0)
        {
            operator delete(self->unk528);
            self->unk528 = 0;
            Battle26FE50Object* old_shape = self->unk290;

            if (old_shape != 0)
            {
                old_shape->func_slot08(1);
            }

            self->unk290 = 0;
        }

        self->unk290 = (Battle26FE50Object*)new (138, D_3E15C0) FieldShapeResource;
        u8 is_bound = bind_shape_resource((FieldShapeResource*)self->unk290, shape_data);
        u8* attributes = (u8*)self->unk290->unk00;

        if (!is_bound)
        {
            func_115C20(148, D_3E15C0, 0x186A8, 0, 0, 0, 0);
            func_001158F0(g_display);
        }

        if (*attributes != 2)
        {
            func_115C20(154, D_3E15C0, 0x186AB, 0, 0, 0, 0);
            func_001158F0(g_display);
        }

        bind_shape_transforms((FieldShapeResource*)self->unk290, self->unk50);

        if (buffer != 0)
        {
            self->unk528 = (void*)buffer;
        }

        self->unk2f4 = self->unk5c;
        self->unk3a4 = self->unk5c;
    }
}

struct Battle2700B0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    Battle2700B0Object* unk290;
    u8 unk294[4];
    void* unk298;
    u8 unk29c;
    u8 unk29d[0x3];
    s32 unk2a0;
    u8 unk2a4[4];
    void* unk2a8;
    u8 unk2ac;
    u8 unk2ad[0x3];
    s32 unk2b0;
    u8 unk2b4[0x274];
    void* unk528;
};

struct Battle2700B0ObjectBase
{
    u8 unk00[0xC];
};

class Battle2700B0Object : public Battle2700B0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Free the shapes, the motions and the model of an actor body, then destroy it.
 * @param self Actor body, or null.
 * @param should_free Positive to free the object as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_actor_body(Battle2700B0Object2* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F5C0;
        operator delete(self->unk528);
        self->unk528 = 0;
        Battle2700B0Object* shape = self->unk290;

        if (shape != 0)
        {
            shape->func_slot08(1);
        }

        self->unk290 = 0;

        if (self->unk2a4 != 0)
        {
            self->unk2b0 = (s32)D_15A5A0;

            if (self->unk2ac == 0)
            {
                operator delete(self->unk2a8);
            }
        }

        if (self->unk294 != 0)
        {
            self->unk2a0 = (s32)D_15A5A0;

            if (self->unk29c == 0)
            {
                operator delete(self->unk298);
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F9B0;
            func_00146E80(self->unkd0, (void*)destroy_motion);
            self->unkd0 = 0;
            FlushCache(0);

            if (self != 0)
            {
                self->unk00 = (s32)D_15F5F0;
                release_battle_model((BattleModelObject*)self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15EEF0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_157610;
                        lib_object_detach_owner(self);

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_157600;

                            if (self != 0)
                            {
                                self->unk00 = (s32)D_1575F0;
                            }
                        }
                    }
                }
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Construct an actor body with two empty shapes that follow its model. */
BattleActorBody::BattleActorBody()
{
    FieldVec4A body_sphere_copy;
    FieldVec4A body_sphere;
    FieldVec4A ground_sphere_copy;
    FieldVec4A ground_sphere;
    void* sphere_set = shape_spheres;
    body_spheres.descriptor.shape_masks[0] = 3;
    body_spheres.descriptor.kind = 0;
    body_spheres.descriptor.entry_index = 0;
    body_spheres.descriptor.record_index = -1;
    body_sphere.x = 0.0f;
    body_sphere.y = 0.0f;
    body_sphere.z = 0.0f;
    body_sphere.w = 0.0f;
    body_sphere_copy = body_spheres.descriptor.bounding_sphere = body_sphere;
    ground_spheres.descriptor.shape_masks[0] = 3;
    ground_spheres.descriptor.kind = 0;
    ground_spheres.descriptor.entry_index = 0;
    ground_spheres.descriptor.record_index = -1;
    ground_sphere.x = 0.0f;
    ground_sphere.y = 0.0f;
    ground_sphere.z = 0.0f;
    ground_sphere.w = 0.0f;
    ground_sphere_copy = ground_spheres.descriptor.bounding_sphere = ground_sphere;

    do
    {
        clear_body_spheres((Battle250170Object*)sphere_set);
        sphere_set = (u8*)sphere_set + 0x80;
    } while (sphere_set != &radius);

    ground_shape.data = &body_spheres.data;
    body_spheres.data.prefix.unk00 = 2;
    body_spheres.data.prefix.flags = 0;
    body_spheres.data.prefix.shape_count = 1;
    body_spheres.data.prefix.records = body_spheres.records;
    body_spheres.descriptor.children = 0;
    body_spheres.descriptor.transform = 0;
    body_spheres.descriptor.shape_masks[1] = body_spheres.descriptor.shape_masks[0];
    body_spheres.descriptor.flags = 0x20;
    body_spheres.descriptor.record_index = 0;
    unk2a4.data = &ground_spheres.data;
    ground_spheres.data.prefix.unk00 = 2;
    ground_spheres.data.prefix.flags = 0;
    ground_spheres.data.prefix.shape_count = 1;
    ground_spheres.data.prefix.records = ground_spheres.records;
    ground_spheres.descriptor.children = 0;
    ground_spheres.descriptor.transform = 0;
    ground_spheres.descriptor.shape_masks[1] = ground_spheres.descriptor.shape_masks[0];
    ground_spheres.descriptor.flags = 0x20;
    ground_spheres.descriptor.record_index = 0;
    shape_data = 0;
    aura_shape = 0;
    is_on_ground = 0;
    is_blocked = 0;
    is_falling = 1;
    is_flying = 0;
    collision_flags = 0xF;
    body_shape = 0;
    shape_lines = 0;
}
