#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/text_00257750.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/text_00273720.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/text_0028E530.h"
#include "main/archive.h"
#include "main/sound_stream.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_002CEAF0.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/field_class_1530A0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "main/entry_table.h"

/**
 * @brief Get the size of one of the movie player's heaps.
 * @param index Heap index.
 * @return Size in bytes, or zero for an index past the last heap.
 */
static inline u32 field_movie_heap_size(s32 index)
{
    if (index >= 6)
    {
        return 0;
    }

    {
        switch (index)
        {
            case 0:
                return 0xC300;
            case 1:
                return 0xA0000;
            case 2:
                return 0x13C76C;
            case 3:
                return 0x15E7C0;
            case 4:
            case 5:
                return 0x118000;
        }
    }

    return 0;
}

extern "C" s32 resident_random_range(s32 lower, s32 upper);

extern "C" s32 resident_sound_is_music_playing(ResidentSound* request, s32 key);

/** Partial request state used by the resource-count script handler. */
typedef struct ResidentRequestCountView
{
    u8 unk00[0x38];
    s32 unk38;
    u8 unk3c[0x334];
    u8 unk370;
    u8 unk371[0x4B];
    u32 unk3bc;
} ResidentRequestCountView;

void func_0027E520(FieldHeldObject20* object)
{
    object->unk250--;

    if (object->unk250 == 0)
    {
        if (object->unk20 != 0)
        {
            lib_object_detach_owner(object->unk20);
            object->unk20->destroy();
            object->unk20 = 0;
        }
    }
}

extern LibResidentUpdateList* D_001B6660;

/** Partial field context object at offset 0x14. */
struct FieldContextObject14
{
    u8 unk000[0x308];
    u32 unk308;
};

/**
 * @brief Create the held object's image on first use, then count one more user.
 * @param object Held object.
 */
void func_0027E580(FieldHeldObject20* object)
{
    if (object->unk250 == 0)
    {
        if (object->unk20 == 0)
        {
            object->unk20 = new (0) ResidentImageObject;
            object->unk20->unk218 = 100.0f;
            object->unk20->unk21c = 64.0f;
            object->unk20->hit_mask = 0x80000000;
            object->unk20->unk2be = 2;
            resident_image_object_set_animated(object->unk20, 0);
            object->unk20->hit_volume = &object->unk30;
            object->unk20->unk2c1 = 0;
            object->unk20->faces_target = 0;
            object->unk20->unk2c5 = 0;
            object->unk20->unk2c6 = 1;

            void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x50534946, 1, 0);

            if (data)
            {
                resident_image_object_attach(object->unk20, (u8*)(((u32)data + 0x7F) & ~0x7F));
            }
        }

        if (object->unk20)
        {
            resident_image_object_set_unk2b8(object->unk20, 1,
                                             static_cast<FieldContextObject14*>(g_field_context_ref->context->unk14)->unk308);
            D_001B6660->append_node(object->unk20, -1);
        }
    }

    object->unk250++;
}

void func_0027E7D0(FieldHeldObject20* object)
{
    if (object->unk20 != 0)
    {
        lib_object_detach_owner(object->unk20);
        object->unk20->destroy();
        object->unk20 = 0;
    }
}

/** Partial LibTransform with vtable D_155840 in main data. */
class FieldClass155840 : public LibTransform
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass155840()
    {
    }

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the extra vector, then the offset translation, rotation and scale, from another object.
     * @param source Object to copy from.
     */
    virtual void copy_offset_transform_state(const FieldClass155840* source);

    FieldVec4A unk210;
};

/** Field object with vtable D_155D60 in main data, holding an image object and a hit box transform. */
class FieldClass155D60 : public FieldClass1553B0
{
public:
    FieldClass155D60();

    virtual ~FieldClass155D60();

    ResidentImageObject* unk20;
    u8 unk24[0xC];
    FieldClass155840 unk30;
    s32 unk250;
};

/** @brief Start with no image object, offset 0x18 at 3 and box extents of 100000. */
FieldClass155D60::FieldClass155D60()
{
    unk18 = 3;
    unk250 = 0;
    unk20 = 0;
    unk30.unk210 = FieldVec4A(100000.0f, 100000.0f, 100000.0f, 1.0f);
}

/** @brief Release the image object and clear the held-object pointer if it refers to this object. */
FieldClass155D60::~FieldClass155D60()
{
    if (unk20)
    {
        lib_object_detach_owner(unk20);
        unk20->destroy();
        unk20 = 0;
    }

    if (D_001B645C == reinterpret_cast<FieldHeldObject20*>(this))
    {
        D_001B645C = 0;
    }
}

/** 0x80-byte particle cell: position, colour, size, floor height and velocity. */
struct FieldParticleCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    FieldGridFrameMotion motion;
    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** 0x70-byte particle cell: position, colour, floor height and size. */
struct FieldParticleCell70
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float floor;
    float size;
};

/**
 * @brief Point at a particle cell's colour.
 * @param cell Cell to read.
 * @return The cell's colour.
 */
static inline FieldVec4A* field_particle_colour(FieldParticleCell* cell)
{
    return &cell->colour;
}

/**
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, let them fall with a random sideways
 *        jitter and retire cells that drop below their floor.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldClass155D90::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldParticleCell70* cell = reinterpret_cast<FieldParticleCell70*>(base14 + unk28 * 112);
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        vu0_extend_bounds_vf1();
        // TODO: three pointers to one position look odd, but the jitter pair has to stay a register copy to match
        FieldVec4B* position = &cell->position;
        position->y -= 25.0f * g_frame_seconds;
        FieldVec4B* jitter = &cell->position;
        jitter->x += 0.1f * resident_random_range(-25, 25);
        FieldVec4B* drift = &cell->position;
        drift->z += 0.1f * resident_random_range(-25, 25);
        float floor = cell->floor;

        if (cell->position.y < floor)
        {
            unk1C->reset(unk28);
        }

        record += unk10;
        unk28++;
        processed += unk10;
    }

    return processed;
}

/**
 * @brief Claim up to count grid cells at a position and give each a random grey colour, the strength and a random
 * scale.
 * @param owner Owner of the grid.
 * @param position Position of the cells.
 * @param count Cells to claim.
 * @param strength Value stored on each claimed cell.
 */
void func_0027EB80(FieldClass154E20* owner, const LibVector4* position, s32 count, float strength)
{
    for (s32 i = 0; i < count; i++)
    {
        LibClass174228* cell;
        s32 index = 0;

        if (owner->unk18->claim_cell(position, &cell, &index) != -1)
        {
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->unk20) = FieldVec4A(shade, shade, shade, 24.0f);
            static_cast<LibClass174218*>(cell)->unk60 = strength;
            static_cast<LibClass174218*>(cell)->unk64 = 0.01f * resident_random_range(50, 100);
        }
    }
}

/** Partial FieldClass154E20 object with vtable D_155F30 in main data, tracked by g_field_class_155f30. */
class FieldClass155F30 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_155f30 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F30();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass155F30::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
 * @param target Linked image model.
 */
void FieldClass155F30::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 3);
    }
}

FieldClass155F30::~FieldClass155F30()
{
    if (g_field_class_155f30 == this)
    {
        g_field_class_155f30 = 0;
    }
}

/** Partial FieldClass154E20 object with vtable D_156C40 in main data. */
class FieldClass156C40 : public FieldClass154E20
{
public:
    virtual ~FieldClass156C40()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();
};

extern "C" void* D_001B6454;

/** Partial FieldClass156C40 with vtable D_155F70 in main data, tracked by D_001B6454. */
class FieldClass155F70 : public FieldClass156C40
{
public:
    /** @brief Clear D_001B6454 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F70();

    /** @brief Run the FieldClass156C40 update. */
    virtual void update();
};


/** @brief Run the FieldClass156C40 update. */
void FieldClass155F70::update()
{
    FieldClass156C40::update();
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float spark_length(const FieldVec4A* v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, v);
    return out.x;
}

/**
 * @brief Copy a colour into a particle.
 * @param destination Colour to write.
 * @param source Colour to copy.
 */
static inline void set_spark_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Set a particle's size.
 * @param cell Particle to change.
 * @param size New size.
 */
static inline void set_spark_size(FieldParticleCell* cell, float size)
{
    cell->size = size;
}

/**
 * @brief Claim up to 32 particle cells around a position, one per unit of the vector's length, and launch each with a
 *        random reddish colour, size and upward velocity that grows with the length.
 * @param object Effect owning the grid.
 * @param position Centre of the burst.
 * @param vector Vector whose length sets the cell count and launch speed.
 */
extern "C" void func_0027EE30(FieldClass155F70* object, const FieldVec4A* position, const FieldVec4A* vector)
{
    FieldVec4A origin = *position;
    float length = spark_length(vector);
    s32 count = length;

    if (count > 32)
    {
        count = 32;
    }

    FieldParticleCell* cell;
    s32 index = 0;

    for (s32 i = 0; i < count; i++)
    {
        cell = 0;
        FieldVec4A point = origin;
        point.x += 2.0f * resident_random_range(-8, 8);
        point.z += 2.0f * resident_random_range(-8, 8);

        if (object->unk18->claim_cell(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            FieldGridFrameMotion* motion = &cell->motion;
            float frame_seconds = 1.0f / 60.0f;
            FieldGridFrameState* frame = &motion->frame;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            FieldResourceRecord273720* records = object->unk18->image ? reinterpret_cast<FieldResourceRecord273720*>(object->unk18->image->pixels) : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;
            float red = resident_random_range(0x80, 0xFF);
            float alpha = resident_random_range(0x40, 0x80);
            set_spark_colour(&cell->colour, &FieldVec4A(red, 255.0f, 255.0f, alpha));
            set_spark_size(cell, 0.01f * resident_random_range(30, 200));
            point.x = resident_random_range(-100, 100);
            point.y = -((98.0665f + 12.0f * length) - field_random_spread(200));
            point.z = resident_random_range(-100, 100);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = point;
            cell->floor = 2.0f + position->y;
        }
    }
}

/** @brief Clear D_001B6454 if it refers to this object, then destroy the object. */
FieldClass155F70::~FieldClass155F70()
{
    if (D_001B6454 == this)
    {
        D_001B6454 = 0;
    }
}

/**
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move and grow them and retire cells
 *        once their colour fades out.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldClass156150::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldParticleCell* cell = reinterpret_cast<FieldParticleCell*>(base14 + unk28 * 128);
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        // TODO: Only a local updated in place keeps the sum in the loaded size's register; maybe this was a helper.
        float size = cell->size;
        size += 0.25f * g_frame_seconds;
        cell->size = size;
        field_particle_colour(cell)->w -= 40.0f * g_frame_seconds;

        if (field_particle_colour(cell)->w <= 0.0f)
        {
            unk1C->reset(unk28);
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

void func_0027F3D0(void* object)
{
}

/**
 * @brief Claim particle cells at a position and launch each with a random grey colour, a size and the direction
 *        scaled and jittered per axis.
 * @param object Effect owning the grid.
 * @param origin Position to claim the cells at.
 * @param direction Base launch velocity.
 * @param count Number of cells to claim.
 */
extern "C" void func_0027F3E0(FieldClass154E20* object, const FieldVec4B* origin, const FieldVec4B* direction,
                              s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        FieldParticleCell* cell;
        s32 index = 0;

        if (object->unk18->claim_cell(reinterpret_cast<const LibVector4*>(origin),
                                      reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            float shade = field_random() % 64 + 64;
            float alpha = field_random() % 48 + 64;
            set_spark_colour(&cell->colour, &FieldVec4A(shade, shade, shade, alpha));
            FieldVec4B velocity = *direction;
            velocity.x = velocity.x * (field_random_spread(25) + 15) + (field_random_spread(20) - 10);
            velocity.y = velocity.y * (field_random_spread(25) + 15) + (field_random_spread(20) - 10);
            velocity.z = velocity.z * (field_random_spread(25) + 15) + (field_random_spread(20) - 10);
            cell->velocity.set(velocity);
            cell->size = (field_random_spread(190) + 90) / 100.0f;
        }
    }
}

/** Partial FieldClass154E20 object with vtable D_1563C0 in main data, tracked by g_field_class_1563c0. */
class FieldClass1563C0 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1563C0();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass1563C0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldClass1563C0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
FieldClass1563C0::~FieldClass1563C0()
{
    if (g_field_class_1563c0 == this)
    {
        g_field_class_1563c0 = 0;
    }
}

/** 0x60-byte spark cell: position, colour, fade timer, size, height limit, velocity and a bright flag. */
struct FieldSparkCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    float timer;
    float size;
    float limit;
    u8 unk3c[4];
    FieldVec4B velocity;
    s8 bright;
    u8 unk51[0xF];
};

/**
 * @brief Get a spark's position.
 * @param cell Spark to read.
 * @return The spark's position.
 */
static inline FieldVec4B* field_spark_position(FieldSparkCell* cell)
{
    return &cell->position;
}

/**
 * @brief Get the height a spark's tail may reach before it is retired.
 * @param cell Spark to read.
 * @return The height limit.
 */
static inline float field_spark_limit(const FieldSparkCell* cell)
{
    return cell->limit;
}

/**
 * @brief Get whether a spark takes the brighter range of greys.
 * @param cell Spark to read.
 * @return Non-zero for the bright range.
 */
static inline s8 field_spark_bright(const FieldSparkCell* cell)
{
    return cell->bright;
}

// TODO: The tail point's operator chain needs one inline level more than the unit's default depth, so this
// function gets inline_depth(5).
#pragma push
#pragma inline_depth(5)
/**
 * @brief Emit each live spark as a head and a tail record, grow the vf26/vf27 bounds, move it under gravity with a
 *        new random grey, and retire it when its timer runs out or it climbs past its limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per spark.
 * @return Entries used.
 */
s32 FieldClass156400::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldSparkCell* cell = reinterpret_cast<FieldSparkCell*>(base14 + unk28 * 96);
        record[0].unk00.set(cell->position);
        vu0_load_vf1(&record[0].unk00);
        FieldVec4B* attributes = &cell->colour;
        record[0].unk10.set(*attributes);
        field_copy_vector(&record[0].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 0.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        record[1].unk00 = record[0].unk00 - *velocity * g_frame_seconds * 2.0f;
        FieldVec4B* colour = &cell->colour;
        record[1].unk10.set(*colour);
        record[1].unk10.w = 0.0f;
        field_copy_vector(&record[1].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 0.0f));
        *field_spark_position(cell) += *velocity * g_frame_seconds;
        velocity->y += 980.665f * g_frame_seconds;
        float shade;

        if (field_spark_bright(cell) == 0)
        {
            shade = resident_random_range(0x60, 0xE0);
        }
        else
        {
            shade = resident_random_range(0x90, 0xFF);
        }

        field_copy_vector(&cell->colour, FieldVec4B(shade, shade, shade, 128.0f));
        float timer = cell->timer - 60.0f * g_frame_seconds;

        if (timer <= 0.0f || record->unk00.y > field_spark_limit(cell))
        {
            unk1C->reset(unk28);
        }
        else
        {
            cell->timer = timer;
        }

        record += unk10;
        unk28++;
        processed += unk10;
    }

    return processed;
}
#pragma pop

/** Particle cell claimed by func_0027FF50. */
struct FieldDropCell
{
    u8 unk00[0x34];
    float scale;
    float ground;
    u8 unk3c[4];
    FieldVec4A velocity;
    bool bounces;
};

/**
 * @brief Claim count particle cells at a position, each resting on the ground below it with a random scale and a
 *        randomly scaled and shifted copy of a velocity.
 * @param object Effect owning the grid.
 * @param origin Position of the cells.
 * @param direction Velocity each cell starts from.
 * @param count Cells to claim.
 * @param bounces Flag stored on each cell.
 */
extern "C" void func_0027FF50(FieldClass154E20* object, const FieldVec4A* origin, const FieldVec4A* direction, s32 count,
                              s32 bounces)
{
    for (s32 i = 0; i < count; i++)
    {
        FieldDropCell* cell;
        s32 index = 0;

        if (object->unk18->claim_cell(reinterpret_cast<const LibVector4*>(origin), reinterpret_cast<LibClass174228**>(&cell),
                                      &index) != -1)
        {
            FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
            cell->ground = 10.0f + func_00259040(scene, origin);
            cell->scale = (field_random_spread(400) + 100) / 100.0f;
            FieldVec4A velocity = *direction;
            velocity.x = velocity.x * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.y = velocity.y * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.z = velocity.z * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            cell->velocity = velocity;
            cell->bounces = bounces ? true : false;
        }
    }
}

/** Partial FieldClass154E20 object with vtable D_1565A0 in main data, tracked by g_field_class_1565a0. */
class FieldClass1565A0 : public FieldClass154E20
{
public:
    /** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1565A0();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass1565A0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldClass1565A0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
FieldClass1565A0::~FieldClass1565A0()
{
    if (g_field_class_1565a0 == this)
    {
        g_field_class_1565a0 = 0;
    }
}

/**
 * @brief Copy the extra vector, then the offset translation, rotation and scale, from another object.
 * @param source Object to copy from.
 */
void FieldClass155840::copy_offset_transform_state(const FieldClass155840* source)
{
    unk210 = source->unk210;
    LibTransform::copy_offset_transform_state(source);
}

FieldClass1558D0::~FieldClass1558D0()
{
}

u32 func_00280620(FieldObject1559A0* object)
{
    return 3;
}

void func_00280630(FieldObject1559A0* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280640(FieldObject1559A0* object)
{
    return 2500.0f;
}

s32 func_00280660(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass155B40::~FieldClass155B40()
{
}

/** @brief Create the grid for this object. */
void FieldClass155B40::func_slot30()
{
    FieldClass1558D0* grid = new (0) FieldClass1558D0;

    if (grid)
    {
        grid->resize(30, 1);
        unk1c = grid;
    }
}

FieldClass155B80::~FieldClass155B80()
{
}

u32 func_002808F0(FieldObject155B80* object)
{
    return 3;
}

void func_00280900(FieldObject155B80* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280910(FieldObject155B80* object)
{
    return 2500.0f;
}

s32 func_00280930(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldClass155D20::~FieldClass155D20()
{
}

/** @brief Create the grid for this object. */
void FieldClass155D20::func_slot30()
{
    FieldClass155B80* grid = new (0) FieldClass155B80;

    if (grid)
    {
        grid->resize(200, 2);
        unk1c = grid;
    }
}

s32 func_00280AE0(void* object)
{
    return 4;
}

void func_00280AF0(FieldHeldObject20* object)
{
    if (object->unk20 != 0)
    {
        lib_object_detach_owner(object->unk20);
        object->unk20->destroy();
        object->unk20 = 0;
    }

    object->unk250 = 0;
}

FieldClass155D90::~FieldClass155D90()
{
}

u32 func_00280BC0(FieldObject155D90* object)
{
    return 3;
}

void func_00280BD0(FieldObject155D90* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280BE0(FieldObject155D90* object)
{
    return 2500.0f;
}

s32 func_00280C00(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldClass155F30::func_slot30()
{
    FieldClass155D90* grid = new (0) FieldClass155D90;

    if (grid)
    {
        grid->resize(400, 1);
        unk1c = grid;
    }
}

/** @brief Create the grid for this object. */
void FieldClass156C40::func_slot30()
{
    FieldClass156B70* grid = new (0) FieldClass156B70;
    grid->resize(300, 1);
    unk1c = grid;
}

/** @brief Do nothing. */
void FieldClass156C40::func_slot20()
{
}

FieldClass156150::~FieldClass156150()
{
}

u32 func_00280F70(FieldObject156150* object)
{
    return 3;
}

void func_00280F80(FieldObject156150* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00280F90(FieldObject156150* object)
{
    return 2500.0f;
}

s32 func_00280FB0(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldClass1563C0::func_slot30()
{
    FieldClass156150* grid = new (0) FieldClass156150;
    grid->resize(500, 1);
    unk1c = grid;
}

FieldClass156400::~FieldClass156400()
{
}

u32 func_002811D0(FieldObject156400* object)
{
    return 3;
}

void func_002811E0(FieldObject156400* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_002811F0(FieldObject156400* object)
{
    return 2500.0f;
}

s32 func_00281210(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldClass1565A0::func_slot30()
{
    FieldClass156400* grid = new (0) FieldClass156400;
    grid->resize(400, 2);
    unk1c = grid;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass155A70::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

/** Partial receiver holding a byte pointer, a word and a flag byte. */
struct FieldState281980
{
    u8 unk00[0x2C];
    const u8* unk2C;
    s32 unk30;
    u8 unk34;
};

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00281980(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass1562F0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00282000(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass155FB0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass1550E8*>(base14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (base20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(base20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<FieldClass1550E8*>(base14)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

/**
 * @brief Store the byte pointer and word, then record whether the pointed byte is one.
 * @param object Receiver.
 * @param bytes Byte pointer to store.
 * @param value Word to store.
 */
extern "C" void func_00282680(FieldState281980* object, const u8* bytes, s32 value)
{
    object->unk2C = bytes;
    object->unk30 = value;

    if (*object->unk2C == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_002826C0(void* object)
{
    return 0;
}

void func_002826D0(FieldObject1559A0* object)
{
}

float func_002826E0(FieldObject1559A0* object)
{
    return 100.0f;
}

void func_002826F0(void* object)
{
}

void func_00282700(FieldObject1559A0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
}

void func_00282710(void* object)
{
}

void func_00282720(void* object)
{
}

void func_00282730(void* object)
{
}

void func_00282740(void* object)
{
}

s32 func_00282750(FieldObject1559A0* object)
{
    return 0;
}

void func_00282760(void* object)
{
}

void func_00282770(void* object)
{
}

void func_00282780(void* object)
{
}

s32 func_00282790(FieldObject1559A0* object)
{
    return 0;
}

void func_002827A0(void* object)
{
}

void func_002827B0(void* object)
{
}

void func_002827C0(void* object)
{
}

void func_002827D0(void* object)
{
}

void func_002827E0(void* object)
{
}

s32 func_002827F0(void* object)
{
    return 0;
}

void func_00282800(void* object)
{
}

s32 func_00282810(void* object)
{
    return 0;
}

void func_00282820(FieldObject1559A0* object, float value)
{
}

float func_00282830(FieldObject1559A0* object)
{
    return 0.0f;
}

void func_00282840(void* object)
{
}

void func_00282850(void* object)
{
}

u8 func_00282860(FieldObject1559A0* object)
{
    return 0;
}

void func_00282870(void* object)
{
}

s32 func_00282880(void* object)
{
    return 0;
}

void func_00282890(void* object)
{
}

float func_002828A0(FieldObject1559A0* object)
{
    return 0.0f;
}

void func_002828B0(void* object)
{
}

s32 func_002828C0(void* object)
{
    return 0;
}

void func_002828D0(FieldObject155C50* object)
{

}

float func_002828E0(FieldObject155C50* object)
{
    return 100.0f;
}

void func_002828F0(void* object)
{
}

void func_00282900(FieldObject155C50* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282910(void* object)
{
}

void func_00282920(void* object)
{
}

void func_00282930(void* object)
{
}

void func_00282940(void* object)
{
}

s32 func_00282950(FieldObject155C50* object)
{
    return 0;
}

void func_00282960(void* object)
{
}

void func_00282970(void* object)
{
}

void func_00282980(void* object)
{
}

s32 func_00282990(FieldObject155C50* object)
{
    return 0;
}

void func_002829A0(void* object)
{
}

void func_002829B0(void* object)
{
}

void func_002829C0(void* object)
{
}

void func_002829D0(void* object)
{
}

void func_002829E0(void* object)
{
}

s32 func_002829F0(void* object)
{
    return 0;
}

void func_00282A00(void* object)
{
}

s32 func_00282A10(void* object)
{
    return 0;
}

void func_00282A20(FieldObject155C50* object, float value)
{

}

float func_00282A30(FieldObject155C50* object)
{
    return 0.0f;
}

void func_00282A40(void* object)
{
}

void func_00282A50(void* object)
{
}

u8 func_00282A60(FieldObject155C50* object)
{
    return 0;
}

void func_00282A70(void* object)
{
}

s32 func_00282A80(void* object)
{
    return 0;
}

void func_00282A90(void* object)
{
}

float func_00282AA0(FieldObject155C50* object)
{
    return 0.0f;
}

void func_00282AB0(void* object)
{
}

s32 func_00282AC0(void* object)
{
    return 0;
}

void func_00282AD0(FieldObject155E60* object)
{

}

float func_00282AE0(FieldObject155E60* object)
{
    return 100.0f;
}

void func_00282AF0(void* object)
{
}

void func_00282B00(FieldObject155E60* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282B10(void* object)
{
}

void func_00282B20(void* object)
{
}

void func_00282B30(void* object)
{
}

void func_00282B40(void* object)
{
}

s32 func_00282B50(FieldObject155E60* object)
{
    return 0;
}

void func_00282B60(void* object)
{
}

void func_00282B70(void* object)
{
}

void func_00282B80(void* object)
{
}

s32 func_00282B90(FieldObject155E60* object)
{
    return 0;
}

void func_00282BA0(void* object)
{
}

void func_00282BB0(void* object)
{
}

void func_00282BC0(void* object)
{
}

void func_00282BD0(void* object)
{
}

void func_00282BE0(void* object)
{
}

s32 func_00282BF0(void* object)
{
    return 0;
}

void func_00282C00(void* object)
{
}

s32 func_00282C10(void* object)
{
    return 0;
}

void func_00282C20(FieldObject155E60* object, float value)
{

}

float func_00282C30(FieldObject155E60* object)
{
    return 0.0f;
}

void func_00282C40(void* object)
{
}

void func_00282C50(void* object)
{
}

u8 func_00282C60(FieldObject155E60* object)
{
    return 0;
}

void func_00282C70(void* object)
{
}

s32 func_00282C80(void* object)
{
    return 0;
}

void func_00282C90(void* object)
{
}

float func_00282CA0(FieldObject155E60* object)
{
    return 0.0f;
}

void func_00282CB0(void* object)
{
}

s32 func_00282CC0(void* object)
{
    return 0;
}

void func_00282CD0(FieldObject156220* object)
{

}

float func_00282CE0(FieldObject156220* object)
{
    return 100.0f;
}

void func_00282CF0(void* object)
{
}

void func_00282D00(FieldObject156220* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282D10(void* object)
{
}

void func_00282D20(void* object)
{
}

void func_00282D30(void* object)
{
}

void func_00282D40(void* object)
{
}

s32 func_00282D50(FieldObject156220* object)
{
    return 0;
}

void func_00282D60(void* object)
{
}

void func_00282D70(void* object)
{
}

void func_00282D80(void* object)
{
}

s32 func_00282D90(FieldObject156220* object)
{
    return 0;
}

void func_00282DA0(void* object)
{
}

void func_00282DB0(void* object)
{
}

void func_00282DC0(void* object)
{
}

void func_00282DD0(void* object)
{
}

void func_00282DE0(void* object)
{
}

s32 func_00282DF0(void* object)
{
    return 0;
}

void func_00282E00(void* object)
{
}

s32 func_00282E10(void* object)
{
    return 0;
}

void func_00282E20(FieldObject156220* object, float value)
{

}

float func_00282E30(FieldObject156220* object)
{
    return 0.0f;
}

void func_00282E40(void* object)
{
}

void func_00282E50(void* object)
{
}

u8 func_00282E60(FieldObject156220* object)
{
    return 0;
}

void func_00282E70(void* object)
{
}

s32 func_00282E80(void* object)
{
    return 0;
}

void func_00282E90(void* object)
{
}

float func_00282EA0(FieldObject156220* object)
{
    return 0.0f;
}

void func_00282EB0(void* object)
{
}

s32 func_00282EC0(void* object)
{
    return 0;
}

void func_00282ED0(FieldObject1564D0* object)
{

}

float func_00282EE0(FieldObject1564D0* object)
{
    return 100.0f;
}

void func_00282EF0(void* object)
{
}

void func_00282F00(FieldObject1564D0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00282F10(void* object)
{
}

void func_00282F20(void* object)
{
}

void func_00282F30(void* object)
{
}

void func_00282F40(void* object)
{
}

s32 func_00282F50(FieldObject1564D0* object)
{
    return 0;
}

void func_00282F60(void* object)
{
}

void func_00282F70(void* object)
{
}

void func_00282F80(void* object)
{
}

s32 func_00282F90(FieldObject1564D0* object)
{
    return 0;
}

void func_00282FA0(void* object)
{
}

void func_00282FB0(void* object)
{
}

void func_00282FC0(void* object)
{
}

void func_00282FD0(void* object)
{
}

void func_00282FE0(void* object)
{
}

s32 func_00282FF0(void* object)
{
    return 0;
}

void func_00283000(void* object)
{
}

s32 func_00283010(void* object)
{
    return 0;
}

void func_00283020(FieldObject1564D0* object, float value)
{

}

float func_00283030(FieldObject1564D0* object)
{
    return 0.0f;
}

void func_00283040(void* object)
{
}

void func_00283050(void* object)
{
}

u8 func_00283060(FieldObject1564D0* object)
{
    return 0;
}

void func_00283070(void* object)
{
}

s32 func_00283080(void* object)
{
    return 0;
}

void func_00283090(void* object)
{
}

float func_002830A0(FieldObject1564D0* object)
{
    return 0.0f;
}

void func_002830B0(void* object)
{
}

s32 func_002830C0(void* object)
{
    return 0;
}

void func_002830D0(FieldObject156080* object)
{

}

float func_002830E0(FieldObject156080* object)
{
    return 100.0f;
}

void func_002830F0(void* object)
{
}

void func_00283100(FieldObject156080* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{

}

void func_00283110(void* object)
{
}

void func_00283120(void* object)
{
}

void func_00283130(void* object)
{
}

void func_00283140(void* object)
{
}

s32 func_00283150(FieldObject156080* object)
{
    return 0;
}

void func_00283160(void* object)
{
}

void func_00283170(void* object)
{
}

void func_00283180(void* object)
{
}

s32 func_00283190(FieldObject156080* object)
{
    return 0;
}

void func_002831A0(void* object)
{
}

void func_002831B0(void* object)
{
}

void func_002831C0(void* object)
{
}

void func_002831D0(void* object)
{
}

void func_002831E0(void* object)
{
}

s32 func_002831F0(void* object)
{
    return 0;
}

void func_00283200(void* object)
{
}

s32 func_00283210(void* object)
{
    return 0;
}

void func_00283220(FieldObject156080* object, float value)
{

}

float func_00283230(FieldObject156080* object)
{
    return 0.0f;
}

void func_00283240(void* object)
{
}

void func_00283250(void* object)
{
}

u8 func_00283260(FieldObject156080* object)
{
    return 0;
}

void func_00283270(void* object)
{
}

s32 func_00283280(void* object)
{
    return 0;
}

void func_00283290(void* object)
{
}

float func_002832A0(FieldObject156080* object)
{
    return 0.0f;
}

void func_002832B0(void* object)
{
}

FieldClass156A50::FieldClass156A50()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283320(FieldClass156A50* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_00283330(FieldClass156A50* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283350(FieldClass156A50* object)
{
    return object->unk1C;
}

s32 func_00283360(FieldClass156A50* object)
{
    return object->unk0C;
}

s32 func_00283370(FieldClass156A50* object)
{
    return object->unk10;
}

u32 func_00283380(FieldClass156A50* object)
{
    return 0x20;
}

s32 func_00283390(FieldClass156A50* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002833A0(FieldClass156A50* object, const FieldClass156A50* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156980::FieldClass156980()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283440(FieldClass156980* object, s32 index)
{
    return object->base14 + index * 80;
}

void* func_00283460(FieldClass156980* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283480(FieldClass156980* object)
{
    return object->unk1C;
}

s32 func_00283490(FieldClass156980* object)
{
    return object->unk0C;
}

s32 func_002834A0(FieldClass156980* object)
{
    return object->unk10;
}

u32 func_002834B0(FieldClass156980* object)
{
    return 1;
}

s32 func_002834C0(FieldClass156980* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002834D0(FieldClass156980* object, const FieldClass156980* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass1568B0::FieldClass1568B0()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_00283570(FieldClass1568B0* object, s32 index)
{
    return object->base14 + index * 112;
}

void* func_00283590(FieldClass1568B0* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002835B0(FieldClass1568B0* object)
{
    return object->unk1C;
}

s32 func_002835C0(FieldClass1568B0* object)
{
    return object->unk0C;
}

s32 func_002835D0(FieldClass1568B0* object)
{
    return object->unk10;
}

u32 func_002835E0(FieldClass1568B0* object)
{
    return 0x20;
}

s32 func_002835F0(FieldClass1568B0* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283600(FieldClass1568B0* object, const FieldClass1568B0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass1567E0::FieldClass1567E0()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002836A0(FieldClass1567E0* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_002836B0(FieldClass1567E0* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002836D0(FieldClass1567E0* object)
{
    return object->unk1C;
}

s32 func_002836E0(FieldClass1567E0* object)
{
    return object->unk0C;
}

s32 func_002836F0(FieldClass1567E0* object)
{
    return object->unk10;
}

u32 func_00283700(FieldClass1567E0* object)
{
    return 0x20;
}

s32 func_00283710(FieldClass1567E0* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283720(FieldClass1567E0* object, const FieldClass1567E0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156710::FieldClass156710()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002837C0(FieldClass156710* object, s32 index)
{
    return object->base14 + index * 96;
}

void* func_002837E0(FieldClass156710* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283800(FieldClass156710* object)
{
    return object->unk1C;
}

s32 func_00283810(FieldClass156710* object)
{
    return object->unk0C;
}

s32 func_00283820(FieldClass156710* object)
{
    return object->unk10;
}

u32 func_00283830(FieldClass156710* object)
{
    return 1;
}

s32 func_00283840(FieldClass156710* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283850(FieldClass156710* object, const FieldClass156710* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

FieldClass156640::FieldClass156640()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002838F0(FieldClass156640* object, s32 index)
{
    return object->base14 + index * 128;
}

void* func_00283900(FieldClass156640* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_00283920(FieldClass156640* object)
{
    return object->unk1C;
}

s32 func_00283930(FieldClass156640* object)
{
    return object->unk0C;
}

s32 func_00283940(FieldClass156640* object)
{
    return object->unk10;
}

u32 func_00283950(FieldClass156640* object)
{
    return 0x20;
}

s32 func_00283960(FieldClass156640* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283970(FieldClass156640* object, const FieldClass156640* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002839B0(FieldClass156640* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156630[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156630::FieldClass156630()
{
    unk60 = 1.0f;
    unk64 = 0;
}

FieldClass156630::~FieldClass156630()
{
}

FieldClass156640::~FieldClass156640()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002840B0(FieldClass156710* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156620[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156620::FieldClass156620()
{
    unk30 = resident_random_range(0x3C, 0x78);
    unk50 = 0;
    unk38 = 0;
}

FieldClass156620::~FieldClass156620()
{
}

FieldClass156710::~FieldClass156710()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002847F0(FieldClass1567E0* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156610[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156610::FieldClass156610()
{
    unk60 = 1.0f;
}

FieldClass156610::~FieldClass156610()
{
}

FieldClass1567E0::~FieldClass1567E0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00284EE0(FieldClass1568B0* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156600[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156600::FieldClass156600()
{
    unk60 = 0;
    unk64 = 1.0f;
}

FieldClass156600::~FieldClass156600()
{
}

FieldClass1568B0::~FieldClass1568B0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002855F0(FieldClass156980* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1565F0[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1565F0::FieldClass1565F0()
{
    unk40 = 64.0f;
    unk44_0 = 1;
}

FieldClass1565F0::~FieldClass1565F0()
{
}

FieldClass156980::~FieldClass156980()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00285D10(FieldClass156A50* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1565E0[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1565E0::FieldClass1565E0()
{
}

FieldClass1565E0::~FieldClass1565E0()
{
}

FieldClass156A50::~FieldClass156A50()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00286400(FieldClass156A50* object)
{
    return 1.0f;
}

float func_00286410(FieldClass156980* object)
{
    return 1.0f;
}

float func_00286420(FieldClass1568B0* object)
{
    return 1.0f;
}

float func_00286430(FieldClass1567E0* object)
{
    return 1.0f;
}

float func_00286440(FieldClass156710* object)
{
    return 1.0f;
}

float func_00286450(FieldClass156640* object)
{
    return 1.0f;
}

/**
 * @brief Apply two script words to the field-context state.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286460(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0027B3D0(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), *cursor, *object->unk548);
    return 1;
}

/** @brief Compare the resident resource count with the current script word. */
s32 func_002864A0(FieldScriptObject151D40* object)
{
    if (resident_sound_is_music_playing(g_sound, -1) != 0)
    {
        ResidentRequestCountView* request = (ResidentRequestCountView*)g_sound;
        u32 resource_count = request->unk370 != 0
                                 ? 1
                                 : (request->unk38 >= 0 ? request->unk3bc : 0);

        if (resource_count < *object->unk548)
        {
            object->unk14 = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Store the current script word in the field-context state.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286530(FieldScriptObject151D40* object, u32 count)
{
    func_0027B390(g_field_context_ref->context->unk58, *object->unk548, 0);
    return 1;
}

/**
 * @brief Release the current field-context attachment.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286570(FieldScriptObject151D40* object, u32 count)
{
    func_0027B740(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58));
    return 1;
}

/**
 * @brief Check the field-context attachment and set the receiver value on failure.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One when the attachment state matches, otherwise zero.
 */
s32 func_002865A0(FieldScriptObject151D40* object, u32 count)
{
    if (func_0027B710(g_field_context_ref->context->unk58) == 0)
    {
        object->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Apply the current script index to the field-context object.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002865F0(FieldScriptObject151D40* object, u32 count)
{
    func_0027B7D0(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), *object->unk548);
    return 1;
}

s32 func_00286620(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/**
 * @brief Consume one script word and invoke the matching node's release handler.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286630(FieldScriptObject151D40* object, u32 count)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0021F900(g_field_context_ref->context->unk34, *cursor, 3);
    return 1;
}

/**
 * @brief Wait while the keyed callback or a matching scene-resource loader is still busy.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return Zero while waiting, otherwise one.
 */
extern "C" s32 func_00286670(FieldScriptObject151D40* object, u32 count)
{
    u32 key = *object->unk548;
    u8 status = func_0021F960(g_field_context_ref->context->unk34, key, 3);

    switch (status)
    {
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager));

        while (true)
        {
            node = node->unk08;

            if (reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager)) == node)
            {
                break;
            }

            FieldClass152270* loader = static_cast<FieldClass152270*>(node);

            if (loader->get_load_kind() == 3 && key == loader->unk38)
            {
                object->unk14 = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        object->unk14 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create a scene-resource loader for the script's key and register it with the field's loaders.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286770(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1521C0* loader = new FieldClass1521C0;
    func_0021F530(loader, *object->unk548);
    FieldResourceLoaderList* manager = (FieldResourceLoaderList*)g_field_context_ref->context->unk30;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286810(FieldScriptObject151D40* object, u32 count)
{
    float target = *(const float*)object->unk548++;
    func_0027C180(g_field_context_ref->context->unk58, target, *object->unk548);
    return 1;
}

s32 func_00286880(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00286890(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002868A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

/**
 * @brief Read five script words and update the selected field-context entry.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_002868B0(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    s32 id = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 first = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 mode = *cursor;
    cursor = object->unk548;
    object->unk548 = cursor + 1;
    u32 second = *cursor;
    u32 third = *object->unk548;
    func_0027C0D0(g_field_context_ref->context->unk58, id, first, mode, second, third);
    return 1;
}

/**
 * @brief Read two script words and apply them to the field context.
 * @param object Script command receiver.
 * @return One to advance to the following command.
 */
s32 func_00286920(FieldScriptObject151D40* object)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    func_0027C130(g_field_context_ref->context->unk58, *cursor, *object->unk548);
    return 1;
}

// TODO: The game inlines the whole FieldClass156B20 constructor chain here, one level more than the unit's
// default depth, so this function gets inline_depth(5).
#pragma push
#pragma inline_depth(5)
/**
 * @brief Create a sound object from six script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286960(FieldScriptObject151D40* object, u32 count)
{
    u32 value14 = *object->unk548++;
    u32 value18 = *object->unk548++;
    u32 value28 = *object->unk548++;
    u32 value34 = *object->unk548++;
    u32 value2c = *object->unk548++;
    u32 value30 = *object->unk548;
    FieldClass156B20* sound = new FieldClass156B20;
    func_0027B2A0(reinterpret_cast<FieldState27B2A0*>(sound), value14, value18, value28, value34, value2c, value30);
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    return 1;
}
#pragma pop

// TODO: The game inlines the whole FieldClass1556C0 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Create a named sound object from five script words and the name that follows them, and add it to the
 * field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286B70(FieldScriptObject151D40* object, u32 count)
{
    u32 value14 = *object->unk548++;
    u32 value18 = *object->unk548++;
    u32 value28 = *object->unk548++;
    u32 value2c = *object->unk548++;
    u32 value30 = *object->unk548++;
    FieldClass1556C0* sound = new FieldClass1556C0;
    func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), value14, 0, object->unk548, value18, value28, value2c, value30);
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Create a sound object with two vectors from eleven script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00286DB0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1556F0* sound = new FieldClass1556F0;

    if (!sound)
    {
        return 1;
    }

    u32 value14 = *object->unk548++;
    u32 value18 = *object->unk548++;
    FieldVec4A first;
    first.x = (float)(s32)*object->unk548++;
    first.y = (float)(s32)*object->unk548++;
    first.z = (float)(s32)*object->unk548++;
    FieldVec4A second;
    second.x = (float)(s32)*object->unk548++;
    second.y = (float)(s32)*object->unk548++;
    second.z = (float)(s32)*object->unk548++;
    u32 value28 = *object->unk548++;
    u32 value2c = *object->unk548++;
    u32 value30 = *object->unk548++;
    func_0027A9A0(reinterpret_cast<FieldState27A9A0*>(sound), value14, reinterpret_cast<const FieldQword27A9A0*>(&first),
                  reinterpret_cast<const FieldQword27A9A0*>(&second), value18, value28, value2c, value30);
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    return 1;
}

// TODO: Out of line in text_002CABC0 but inlined here, so it is only inline in this unit.
/** @brief Point offset 0x50 at the embedded Lib object. */
inline FieldClass152740::FieldClass152740()
{
    unk50 = &unk60;
}

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Set state bit 5. */
inline FieldClass155720::FieldClass155720()
{
    unk4c_5 = 1;
}
#pragma pop

// TODO: The game inlines the whole FieldClass155720 constructor chain here, three levels more than the unit's
// default depth, so this function gets inline_depth(7).
#pragma push
#pragma inline_depth(7)
/**
 * @brief Create a positioned sound object from eight script words and add it to the field's sound list.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002870C0(FieldScriptObject151D40* object, u32 count)
{
    u32 value14 = *object->unk548++;
    u32 value18 = *object->unk548++;
    FieldVec4A position;
    position.x = (float)(s32)*object->unk548++;
    position.y = (float)(s32)*object->unk548++;
    position.z = (float)(s32)*object->unk548++;
    position.w = 1.0f;
    u32 value28 = *object->unk548++;
    u32 value2c = *object->unk548++;
    u32 value30 = *object->unk548;
    FieldClass155720* sound = new FieldClass155720;
    func_0027A9D0(sound, value14, &position, value18, value28, value2c, value30);
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287340(FieldScriptObject151D40* object, u32 count)
{
    u32 track = *object->unk548;
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    if (music->unk1b8 >= 0)
    {
        music->music_stopped = 0;
        music->unk1ea_2 = 1;
        music->unk1c4 = track;
    }
    else
    {
        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 60, 0);
    }

    return 1;
}

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_002873C0(FieldScriptObject151D40* object, u32 count)
{
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    if (music->unk1b4 >= 0)
    {
        resident_sound_flush_command_18(g_sound);
    }

    music->unk1b8 = music->unk1b4;
    return 1;
}

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287410(FieldScriptObject151D40* object, u32 count)
{
    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, (float)*object->unk548, 0);
    g_field_context_ref->context->unk58->unk1bc = -1;
    return 1;
}

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param object Script command receiver.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 func_00287490(FieldScriptObject151D40* object, u32 count)
{
    const u32* cursor = object->unk548;
    object->unk548 = cursor + 1;
    s32 track = *cursor;

    if (track == -1)
    {
        track = -2;
    }

    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), track, 0, (float)*object->unk548);
    return 1;
}

/** @brief Destroy the sound object. */
FieldClass156B20::~FieldClass156B20()
{
}

s32 func_00287600(void* object)
{
    return 3;
}

FieldClass156B50::~FieldClass156B50()
{
}

/**
 * @brief Destroy an attachment's container and widgets, release its resource slot and set its offset 0x30 to 15.
 * @param attachment Attachment to reset.
 */
static inline void release_attachment_widgets(FieldClass156B50& attachment)
{
    if (attachment.container)
    {
        if (attachment.container)
        {
            static_cast<LibCallbackTransform&>(*attachment.container).destroy();
            attachment.container = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            attachment.panels[i] = 0;
            attachment.lines[i] = 0;
        }
    }

    if (attachment.resource_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, attachment.resource_slot);
        attachment.resource_slot = -1;
    }

    attachment.unk34_4 = 0;
    attachment.unk34_3 = 0;
    attachment.unk30 = 15.0f;
}

/** @brief Destroy the container and its widgets, release the resource slot and set offset 0x30 to 15. */
void FieldClass156B50::release_widgets()
{
    release_attachment_widgets(*this);
}

/** @brief Release the widgets and resource slot, then detach and queue the object for release. */
void FieldClass156B50::func_001DD7B0()
{
    release_attachment_widgets(*this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Build an attachment's container (once), panel and a fresh text line.
 * @param attachment Attachment to build.
 * @param index Panel and line index, 0 or 1.
 * @return Nonzero when the line was created.
 */
extern "C" s32 func_00287830(FieldClass156B50* attachment, s32 index)
{
    if (attachment->resource_slot == -1)
    {
        return 0;
    }

    if (!attachment->container)
    {
        attachment->container = new (0) LibContainer(0, 0.0f, 0.0f, 10, D_001B6694, D_001B6694);
        lib_queue_display_object(g_field_runtime, attachment->container);
    }

    if (!attachment->panels[index])
    {
        attachment->panels[index] = new (0) LibPanel;

        if (!attachment->panels[index])
        {
            return 0;
        }

        switch (index)
        {
        case 0:
            if (!lib_panel_init_rectangle(attachment->panels[index], 0, 64.0f, 208.0f, 512.0f, 44.0f, 88.0f))
            {
                return 0;
            }

            break;
        case 1:
            if (!lib_panel_init_rectangle(attachment->panels[index], 0, 191.0f, 17.0f, 416.0f, 115.0f, 88.0f))
            {
                return 0;
            }

            break;
        }

        attachment->panels[index]->unk3d = 1;
        lib_container_attach_widget(attachment->container, attachment->panels[index]);
    }

    if (attachment->lines[index])
    {
        attachment->lines[index]->destroy();
        attachment->lines[index] = 0;
    }

    attachment->lines[index] = new (0) LibTextWidget;

    if (!attachment->lines[index])
    {
        return 0;
    }

    return 1;
}
#pragma pop

/**
 * @brief Get the archive's last read result while idle or reading.
 * @param archive Resource archive.
 * @return The read result, or zero.
 */
extern "C" s32 resident_archive_get_read_result(ResidentArchive* archive);

/**
 * @brief Make sure the attachment has a resource slot, loading the field's 'SYS' resource into a new one if not.
 * @param attachment Attachment to load for.
 * @return False when the field has no 'SYS' resource.
 */
static inline bool load_attachment_resource(FieldClass156B50& attachment)
{
    if (attachment.resource_slot == -1)
    {
        u32 size = func_00201E20(g_field_context_ref->context->unk2c, 0x535953, 0);

        if (!size)
        {
            return false;
        }

        attachment.resource_slot = lib_load_resource_slot(g_field_runtime, (void*)((size + 0x7F) & ~0x7F));
    }

    return true;
}

/**
 * @brief Destroy an attachment's first line and panel.
 * @param attachment Attachment to clear.
 */
static inline void destroy_first_line(FieldClass156B50& attachment)
{
    if (attachment.lines[0])
    {
        attachment.lines[0]->destroy();
        attachment.lines[0] = 0;
    }

    if (attachment.panels[0])
    {
        attachment.panels[0]->destroy();
        attachment.panels[0] = 0;
    }
}

/**
 * @brief Show or hide the attachment's notices: one while the archive read result is below 0x1E0, and one while the
 * archive's flag is set, pausing the field's time scale while either is up.
 * @param attachment Attachment to update.
 */
extern "C" void func_00287B00(FieldClass156B50* attachment)
{
    if (attachment->unk34_4)
    {
        release_attachment_widgets(*attachment);
        return;
    }

    if (g_field_context_ref->context->unk38 && g_field_context_ref->context->unk38->unk5cc)
    {
        return;
    }

    if (func_00291080(g_field_context_ref))
    {
        return;
    }

    if (g_field_context_ref->context->unkdd.unk5)
    {
        return;
    }

    if (!attachment->unk34_1)
    {
        if (attachment->unk34_0)
        {
            if (resident_archive_get_read_result(g_resource_archive) < 0x1E0)
            {
                destroy_first_line(*attachment);
                attachment->unk34_0 = 0;
                g_field_context_ref->context->time_scale = attachment->saved_time_scale;
                field_update_time_step(g_field_context_ref->context, 0.0f);

                if (attachment->resource_slot != -1)
                {
                    lib_release_resource_slot(g_field_runtime, attachment->resource_slot);
                    attachment->resource_slot = -1;
                }

                attachment->unk30 = 15.0f;
            }
        }
        else if (resident_archive_get_read_result(g_resource_archive) >= 0x1E0 && !attachment->unk34_5)
        {
            if (attachment->unk30 > 0.0f)
            {
                attachment->unk30 -= g_frame_ticks;
            }
            else
            {
                if (!load_attachment_resource(*attachment))
                {
                    return;
                }

                if (!func_00287830(attachment, 0))
                {
                    return;
                }

                if (!attachment->lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f,
                                                                   attachment->resource_slot, 2, 0))
                {
                    return;
                }

                lib_container_attach_widget(attachment->container, attachment->lines[0]);
                attachment->unk34_0 = 1;
                attachment->saved_time_scale = g_field_context_ref->context->time_scale;
                g_field_context_ref->context->time_scale = 0.0f;
                field_update_time_step(g_field_context_ref->context, 0.0f);
                return;
            }
        }
    }

    if (attachment->unk34_1)
    {
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            destroy_first_line(*attachment);
            attachment->unk34_1 = 0;
            g_field_context_ref->context->time_scale = attachment->saved_time_scale;
            field_update_time_step(g_field_context_ref->context, 0.0f);

            if (attachment->resource_slot != -1)
            {
                lib_release_resource_slot(g_field_runtime, attachment->resource_slot);
                attachment->resource_slot = -1;
            }

            attachment->unk30 = 15.0f;
        }

        return;
    }

    if (resident_archive_get_flag_cc(g_resource_archive) && !attachment->unk34_5)
    {
        if (attachment->unk30 > 0.0f)
        {
            attachment->unk30 -= g_frame_ticks;
        }
        else
        {
            if (!load_attachment_resource(*attachment))
            {
                return;
            }

            if (!func_00287830(attachment, 0))
            {
                return;
            }

            if (!attachment->lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f, attachment->resource_slot,
                                                               3, 0))
            {
                return;
            }

            lib_container_attach_widget(attachment->container, attachment->lines[0]);

            if (!attachment->unk34_0)
            {
                attachment->saved_time_scale = g_field_context_ref->context->time_scale;
            }

            g_field_context_ref->context->time_scale = 0.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            attachment->unk34_1 = 1;
            attachment->unk34_0 = 0;

            // TODO: This return is redundant, but only with it does the game's last branch to the exit come out.
            return;
        }
    }
}

/** @brief Start with no container, widgets or resource slot, clear state bits and set offset 0x30 to 15. */
FieldClass156B50::FieldClass156B50()
{
    container = 0;

    for (s32 i = 0; i < 2; i++)
    {
        panels[i] = 0;
        lines[i] = 0;
    }

    resource_slot = -1;
    unk34_0 = 0;
    unk34_1 = 0;
    unk34_2 = 0;
    unk34_3 = 0;
    unk34_4 = 0;
    unk34_5 = 0;
    unk30 = 15.0f;
}

FieldClass156B70::~FieldClass156B70()
{
}

u32 func_00288220(FieldObject156B70* object)
{
    return 3;
}

void func_00288230(FieldObject156B70* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00288240(FieldObject156B70* object)
{
    return 2500.0f;
}

s32 func_00288260(void* object)
{
    return 1;
}

/**
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move them by their velocity under
 *        gravity and retire cells that fall below their floor.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldClass156B70::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldParticleCell* cell = reinterpret_cast<FieldParticleCell*>(base14 + unk28 * 128);
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        velocity->y += 980.665f * g_frame_seconds;

        if (velocity->y > 0.0f)
        {
            float floor = cell->floor;

            if (position->y > floor)
            {
                unk1C->reset(unk28);
            }
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

void func_00288450(void* object)
{
}

/** @brief Run the base update, then slot 0x20 while bit 2 is set. */
void FieldClass156C40::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
 * @param target Linked image model.
 */
void FieldClass156C40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 2);
    }
}

FieldClass156C80::~FieldClass156C80()
{
}

u32 func_00288640(FieldObject156C80* object)
{
    return 3;
}

void func_00288650(FieldObject156C80* object, FieldFloatSourceAF0* actor)
{
    object->unk28 = 0;
}

float func_00288660(FieldObject156C80* object)
{
    return 2500.0f;
}

s32 func_00288680(FieldObject156C80* object)
{
    return 1;
}

/** 0x70-byte glow cell: position, colour, tail point, per-frame velocity, fade timer, size and flags. */
struct FieldGlowCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    FieldVec4B tail;
    FieldVec4B velocity;
    u8 unk50[0x10];
    float timer;
    float duration;
    float size;
    u8 trailing : 1;
    u8 floating : 1;
    u8 unk6c_2 : 6;
    u8 unk6d[3];
};

/**
 * @brief Get a glow's per-frame velocity.
 * @param cell Glow to read.
 * @return The glow's velocity.
 */
static inline FieldVec4B* field_glow_velocity(FieldGlowCell* cell)
{
    return &cell->velocity;
}

/**
 * @brief Move each live glow (and its tail) by its velocity, damping the velocity unless it floats; emit the glow and
 *        its tail, grow the vf26/vf27 bounds, fade it with its timer and retire it when the timer runs out.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per glow.
 * @return Entries used.
 */
s32 FieldClass156C80::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldGlowCell* cell = reinterpret_cast<FieldGlowCell*>(base14 + unk28 * 112);

        if (cell->trailing)
        {
            cell->tail += *field_glow_velocity(cell);

            if (!cell->floating)
            {
                *field_glow_velocity(cell) *= 0.85f;
            }
        }

        cell->position += *field_glow_velocity(cell);

        if (!cell->floating)
        {
            *field_glow_velocity(cell) *= 0.75f;
        }

        record[0].unk00.set(cell->position);
        vu0_load_vf1(&record[0].unk00);
        FieldVec4B* attributes = &cell->colour;
        record[0].unk10.set(*attributes);
        field_copy_vector(&record[0].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* tail = &cell->tail;
        record[1].unk00.set(*tail);
        field_copy_vector(&record[1].unk10, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record[1].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        FieldVec4B* colour = &cell->colour;
        float duration = cell->duration;
        colour->w = 128.0f * cell->timer / duration;
        float timer = cell->timer;
        cell->timer = timer - 60.0f * g_frame_seconds;

        if (cell->timer <= 0.0f)
        {
            unk1C->reset(unk28);
        }

        record += unk10;
        unk28++;
        processed += unk10;
    }

    return processed;
}

/**
 * @brief Scale a vector in place.
 * @param v Vector to scale.
 * @param scale Factor for all four components.
 * @return Copy of the scaled vector.
 */
static inline FieldVec4A scale_offset(FieldVec4A* v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
    return *v;
}

/**
 * @brief Burst glows from a position: a ring of 64 white glows spread around the rotation given by the target angles,
 *        then 32 floating orange sparks with random velocities.
 * @param grid Effect owning the grid.
 * @param position Centre of the burst.
 * @param target Euler angles orienting the ring.
 */
extern "C" void func_00288990(FieldClass154EF0* grid, FieldVec4A* position, FieldVec4A* target)
{
    FieldVec4A rotation;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &target->x);
    LibMatrix44Value matrix = func_004CE930(reinterpret_cast<const FieldVec4B&>(rotation));
    FieldGlowCell* cell = 0;
    s32 index = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (grid->unk18->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            func_00433730(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            func_00433730(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (grid->unk18->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            cell->timer = 20.0f;
            cell->duration = 20.0f;
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            offset.x = resident_random_range(-32, 32);
            offset.y = resident_random_range(-32, 32);
            offset.z = resident_random_range(-32, 32);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = offset;
            reinterpret_cast<FieldVec4A&>(cell->velocity) = scale_offset(&offset, 0.75f);
            float green = resident_random_range(0x40, 0x80);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(255.0f, 2.0f * green, green, 128.0f);
            cell->floating = 1;
            cell->size = 1.0f;
        }
    }
}

/** Partial FieldClass154E20 object with vtable D_156E20 in main data. */
class FieldClass156E20 : public FieldClass154E20
{
public:
    /** @brief Start with key 7. */
    FieldClass156E20()
    {
        key = 7;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass156E20();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldClass156E20::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldClass156E20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Release the object once the field exits; otherwise start the sound and fade, then follow the grid. */
void FieldClass156E60::update()
{
    if (g_field_context_ref->context->unkde_1)
    {
        func_001DD7B0();
        return;
    }

    switch (unk44)
    {
    case 0:
        unk44++;

        if (!unk45_1)
        {
            FieldClass152740* sound = new (0) FieldClass152740;

            if (!sound)
            {
                return;
            }

            func_0027A9D0(sound, -1, &unk20, 0x168, 0x7F, -0x180, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
        }

        func_0020F230(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38), 0, 0x20FFFFFF, 0xFFFFFF, 0, 0, 0, 20.0f, 0.0f, 0.0f);
        break;
    case 1:
        if (unk40 != 0 && static_cast<FieldClass154EF0*>(unk40)->unk20_2)
        {
            func_00288990(static_cast<FieldClass154EF0*>(unk40), &unk20, &unk30);
            unk44++;
        }

        break;
    case 2:
        if (unk45_0 && !static_cast<FieldClass154EF0*>(unk40)->has_set_bits())
        {
            func_001DD7B0();
        }

        break;
    }
}
#pragma pop

void FieldClass156E60::func_001DD7B0()
{
    if (unk40 != 0)
    {
        lib_object_detach_owner(unk40);
        unk40->func_001DD7B0();
        unk40 = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Create the child and add it to the context's object list. */
FieldClass156E60::FieldClass156E60()
{
    unk40 = new FieldClass156E20;

    if (unk40 == 0)
    {
        return;
    }

    static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(unk40, -1);
    unk44 = 0;
    unk45_0 = 1;
    unk45_1 = 0;
}


FieldClass156E20::~FieldClass156E20()
{
}

void func_002892C0(void* object)
{
}

/** @brief Create the grid for this object. */
void FieldClass156E20::func_slot30()
{
    FieldClass156C80* grid = new (0) FieldClass156C80;

    if (grid)
    {
        grid->resize(150, 2);
        unk1c = grid;
    }
}

FieldClass156E60::~FieldClass156E60()
{
}

s32 func_00289430(void* object)
{
    return 4;
}

s32 func_00289440(void* object)
{
    return 0;
}

void func_00289450(FieldObject156D50* object)
{

}

float func_00289460(FieldObject156D50* object)
{
    return 100.0f;
}

void func_00289470(FieldObject156D50* object)
{

}

void func_00289480(FieldObject156D50* object, FieldResourceHeader273720* resource, FieldResourceRecord273720* records)
{

}

void func_00289490(void* object)
{
}

void func_002894A0(void* object)
{
}

void func_002894B0(void* object)
{
}

void func_002894C0(void* object)
{
}

s32 func_002894D0(FieldObject156D50* object)
{
    return 0;
}

void func_002894E0(void* object)
{
}

void func_002894F0(void* object)
{
}

void func_00289500(void* object)
{
}

s32 func_00289510(FieldObject156D50* object)
{
    return 0;
}

void func_00289520(void* object)
{
}

void func_00289530(void* object)
{
}

void func_00289540(void* object)
{
}

void func_00289550(void* object)
{
}

void func_00289560(void* object)
{
}

s32 func_00289570(void* object)
{
    return 0;
}

void func_00289580(void* object)
{
}

s32 func_00289590(void* object)
{
    return 0;
}

void func_002895A0(FieldObject156D50* object, float value)
{

}

float func_002895B0(FieldObject156D50* object)
{
    return 0.0f;
}

void func_002895C0(void* object)
{
}

void func_002895D0(void* object)
{
}

u8 func_002895E0(FieldObject156D50* object)
{
    return 0;
}

void func_002895F0(void* object)
{
}

s32 func_00289600(void* object)
{
    return 0;
}

void func_00289610(void* object)
{
}

float func_00289620(FieldObject156D50* object)
{
    return 0.0f;
}

void func_00289630(void* object)
{
}

FieldClass156E90::FieldClass156E90()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* func_002896A0(FieldClass156E90* object, s32 index)
{
    return object->base14 + index * 112;
}

void* func_002896C0(FieldClass156E90* object, s32 row, s32 column)
{
    return object->base20 + (row * (object->unk10 - 1) + column) * 0x40;
}

FieldBitset154E80* func_002896E0(FieldClass156E90* object)
{
    return object->unk1C;
}

s32 func_002896F0(FieldClass156E90* object)
{
    return object->unk0C;
}

s32 func_00289700(FieldClass156E90* object)
{
    return object->unk10;
}

u32 func_00289710(FieldClass156E90* object)
{
    return 1;
}

s32 func_00289720(FieldClass156E90* object)
{
    return object->base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00289730(FieldClass156E90* object, const FieldClass156E90* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00289770(FieldClass156E90* object, s32 rows, s32 columns)
{
    object->base14 = 0;
    object->base20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass156E80[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->base14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->base20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass156E80::FieldClass156E80()
{
    unk60 = 15.0f;
    unk64 = 15.0f;
    unk6C_0 = 0;
    unk6C_1 = 0;
}

FieldClass156E80::~FieldClass156E80()
{
}

FieldClass156E90::~FieldClass156E90()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00289EB0(FieldClass156E90* object)
{
    return 1.0f;
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_00289EC0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Clear the state's key and start fading it out, or stop it at once when the time is zero.
 * @param object State to update.
 * @param value Word stored at offset 0xD8.
 * @param time Fade time; zero stops the state at once.
 */
void func_00289EF0(FieldFadeState289EF0* object, s32 value, float time)
{
    object->actor = 0;
    object->key = -1;
    object->unkd8 = value;

    if (time == 0.0f)
    {
        func_0028A030(object, object->unkbc, 0.0f, 1);
        object->state = 0;
    }
    else if (object->unke0 > 0.0f)
    {
        object->unke0 = 1.0f;
    }
    else
    {
        if (object->state == 9 || object->state == 0)
        {
            return;
        }

        object->state = 9;
        object->unkdc = time;
        object->unke8 = 30.0f;

        if (object->unke6 == 2)
        {
            func_0028A410(object);
        }
    }
}

/**
 * @brief Clear the state's key and stop it, or start fading it in over the given time.
 * @param object State to update.
 * @param value Word stored at offset 0xD4.
 * @param time Fade time; zero stops the state.
 */
void func_00289FB0(FieldFadeState289EF0* object, s32 value, float time)
{
    object->actor = 0;
    object->key = -1;
    object->unkd4 = value;

    if (time == 0.0f)
    {
        object->unke8 = 30.0f;
        object->state = 6;
        return;
    }

    object->unke0 = 2.0f;

    if (object->state == 8 || object->state == 6)
    {
        return;
    }

    object->state = 8;
    object->unkdc = time;
    object->unke8 = 0.0f;
    func_0028A6C0(object);
}

#include "overlays/lib/vector_inlines.h"

/**
 * @brief Point a motion list at its animation target, loop it, and rebind the current node's channel.
 * @param motion Motion list to update.
 * @param target Animation target.
 */
static inline void bind_motion_target(FieldClass1502E0* motion, u32 target)
{
    motion->unk8c = target;
    motion->unkb4 |= 0x100;

    FieldClass150280* node = motion->unk7c;

    if (node && motion->unk8c)
    {
        if (node->unk14 && motion->unk8c)
        {
            node->unk28 = lib_animation_find_channel(node->unk14, reinterpret_cast<const void*>(motion->unk8c), 10, 0);
        }
        else
        {
            node->unk28 = 0;
        }
    }
}

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

extern "C" const char D_31AD50[];

// TODO: The game inlines the whole FieldClass150D30 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6). At that depth it would also inline func_0028A030, which the
// game calls, so it's defined before that function.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Step a door's open state: face the actor to the door, play its open motion, wait for the grab frame, turn
 * the door while the hand follows the knob, then hand the actor back to its idle motion; states 8 and 9 swing the
 * door at the stored speed.
 * @param object Door state to step.
 */
extern "C" void func_0028A970(FieldFadeState289EF0* object)
{
    switch (object->state)
    {
    case 0:
    case 7:
        break;
    case 1:
    {
        if (static_cast<FieldClass152F00*>(object->actor)->unk5c4 == 3)
        {
            break;
        }

        FieldVec4B local;
        object->unkc8 = 0;

        if (object->unkc0 || object->unkc4)
        {
            if (!object->unkc0)
            {
                object->unkc8 = object->unkc4;
                local.set(object->unk60);
            }
            else if (!object->unkc4)
            {
                object->unkc8 = object->unkc0;
                local.set(object->unk50);
            }
            else if (!object->unke7_1)
            {
                object->unkc8 = object->unkc0;
                local.set(object->unk50);
            }
            else
            {
                object->unkc8 = object->unkc4;
                local.set(object->unk60);
            }
        }
        else
        {
            LibTransform* transform = reinterpret_cast<LibTransform*>(object->unkbc);
            local.x = transform->base_transform.m[0][3];
            local.y = transform->base_transform.m[1][3];
            local.z = transform->base_transform.m[2][3];
            local.w = 1.0f;
        }

        local -= reinterpret_cast<const FieldVec4B&>(object->actor->unk20);
        local.y = 0.0f;
        object->actor->unk1c0 = reinterpret_cast<const FieldVec4A&>(local);
        object->state = 2;
        break;
    }
    case 2:
    {
        if (object->unke8 > 0.0f)
        {
            object->unke8 -= g_frame_ticks;
            break;
        }

        object->unke8 = 0.0f;

        if (object->unke6 == 2)
        {
            break;
        }

        object->state = 3;
        FieldClass1502E0* motion = static_cast<FieldClass150EB0*>(object->actor)->unk3a0;
        bind_motion_target(motion, static_cast<FieldClass152F00*>(object->actor)->unk578);

        FieldClass150280* node = motion->unk7c;

        if (node)
        {
            node->unk40.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        }

        s32 key;

        if (object->unke6 == 0)
        {
            if (object->unke7_1)
            {
                key = 0x3E;
            }
            else
            {
                key = 0x3F;
            }
        }
        else
        {
            if (object->unke7_1)
            {
                key = 0x3D;
            }
            else
            {
                key = 0x3C;
            }
        }

        FieldClass150D30* command =
            new FieldClass150D30(key, static_cast<FieldClass150EB0*>(object->actor)->unk3ac, 1, 1.0f, 0.0f, -1.0f, 10.0f, 0);
        static_cast<FieldClass150EB0*>(object->actor)->unk384->append_node(command, -1);
        func_002004E0(static_cast<FieldClass150D50*>(static_cast<FieldClass150EB0*>(object->actor)->unk384), 2);
        static_cast<FieldClass150EB0*>(object->actor)->unk308 = 2;
        break;
    }
    case 3:
    {
        if (!object->channel)
        {
            object->state = 4;
            break;
        }

        FieldClass1502E0* motion = static_cast<FieldClass150EB0*>(object->actor)->unk3a0;
        float value = motion->unk7c ? motion->unk7c->func_001E7660() : 0.0f;

        if (value == 0.0f)
        {
            break;
        }

        float frame;

        if (motion->unk7c)
        {
            float length = motion->unk7c->unk14->unk64;
            frame = field_wrap(motion->unk7c->unk2c, length);
        }
        else
        {
            frame = 0.0f;
        }

        if (frame < 0.0f)
        {
            break;
        }

        object->unkcc = object->actor->unk7c ? reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibScene*>(object->actor->unk7c), D_31AD50)) : 0;
        object->state = 4;
        func_0028A6C0(object);
    }
    case 4:
    {
        object->unke8 += g_frame_ticks;
        float weight;

        if (object->channel)
        {
            object->channel->evaluate(object->unke8, &weight);
        }
        else
        {
            weight = 1.0f;
        }

        func_0028A030(object, object->unkbc, object->unke8, 1);

        if (weight < 1.0f)
        {
            if (object->unkcc && object->unke6 != 2)
            {
                LibTransform* knob = static_cast<LibTransform*>(object->unkc8);

                if (!knob->matrix_ready)
                {
                    knob->update_transform_matrix();
                }

                knob = static_cast<LibTransform*>(object->unkc8);
                FieldVec4A point;
                point.x = knob->base_transform.m[0][3];
                point.y = knob->base_transform.m[1][3];
                point.z = knob->base_transform.m[2][3];
                point.w = 1.0f;
                lib_solve_ik_chain(reinterpret_cast<LibTransform*>(object->unkcc), reinterpret_cast<const LibVector4*>(&point), 3, 4, 0, 0.34f);
            }
        }
        else
        {
            object->state = 5;
        }

        break;
    }
    case 5:
    {
        FieldClass1502E0* motion = static_cast<FieldClass150EB0*>(object->actor)->unk3a0;

        if (motion->unk7c && static_cast<u32>(motion->unk7c->unk54) >> 16 < 0x3C)
        {
            bind_motion_target(motion, static_cast<FieldClass150EB0*>(object->actor)->unk380);
            object->actor->unk204 &= ~0x10000;
            object->state = 6;
        }
    }
    case 6:
        func_0028A030(object, object->unkbc, object->unke8, 0);

        if (object->unke0 > 0.0f)
        {
            object->unke0 -= g_frame_ticks;
        }

        break;
    case 8:
        object->unke8 += object->unkdc * g_frame_ticks;

        if (!(object->unke8 < 30.0f))
        {
            object->unke8 = 30.0f;
            object->state = 6;
        }

        func_0028A030(object, object->unkbc, object->unke8, 1);

        if (object->unke0 > 0.0f)
        {
            object->unke0 -= g_frame_ticks;
        }

        break;
    case 9:
        object->unke8 += object->unkdc * g_frame_ticks;

        if (!(object->unke8 < 60.0f))
        {
            object->unke8 = 0.0f;
            object->state = 0;

            if (object->unke6 != 2)
            {
                func_0028A410(object);
            }
        }

        func_0028A030(object, object->unkbc, object->unke8, 1);
        break;
    }

    if (object->state != 6 && object->state != 8)
    {
        object->unke0 = 0.0f;
    }
}
#pragma pop

// TODO: The game inlines this recursion three times into itself before it calls itself, which only auto-inlining to
// depth three reproduces.
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object State holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void func_0028A030(FieldFadeState289EF0* object, u32 node, float time, s32 flag)
{
    func_004B46E0(object->animation, reinterpret_cast<LibAnimationTarget*>(node), time, flag);
    s32 index = lib_find_entry_index(object->entries, (void*)node);
    s32 count = lib_get_entry_child_count(object->entries, index);

    for (s32 i = 0; i < count; i++)
    {
        func_0028A030(object, (u32)lib_get_entry_child(object->entries, index, i), time, flag);
    }
}
#pragma pop

/**
 * @brief Attach the state to an actor and start it: unless the state is of kind 2, ease the actor's list to the
 * point on the side of the state the position lies on (or the other one, as the side's flag says) and keep the
 * side in bit 1 at offset 0xE7.
 * @param object State to start.
 * @param position Position to test, in the space of the state's matrix.
 * @param actor Actor to drive.
 * @param key Key stored with the state.
 * @param value Word stored at offset 0xD4.
 */
extern "C" void func_0028A260(FieldFadeState289EF0* object, const FieldVec4A* position, FieldClass152430* actor, s32 key, s32 value)
{
    object->actor = actor;
    object->key = key;
    object->unkd4 = value;
    object->unke0 = 0.0f;
    object->unke8 = 4.0f;

    if (object->unke6 != 2)
    {
        FieldVec4A local = func_004CF6C0(object->unk70, *position);
        object->unke7_1 = !(local.x < 0.0f);
        const FieldVec4B* target;

        if (!object->unke7_1)
        {
            if (object->unkc0)
            {
                target = &object->unk30;
            }
            else
            {
                target = &object->unk40;
            }
        }
        else
        {
            if (object->unkc4)
            {
                target = &object->unk40;
            }
            else
            {
                target = &object->unk30;
            }
        }

        local = reinterpret_cast<const FieldVec4A&>(*target);
        actor->unk204 |= 8;
        actor->unk204 &= ~0x6000;
        FieldClass15B950* list = actor->unk144;
        FieldVec4A one(1.0f);
        func_002DD990(list, &local, &one, &one, 2.0f);
        list->func_002DD870(&actor->unk20.x, 0);
        actor->func_002039B0(0, 0.0f);
        object->state = 1;
    }
    else
    {
        object->state = 4;
        func_0028A6C0(object);
    }

    actor->unk204 |= 0x10000;
}

// TODO: The game inlines the whole FieldClass1556C0 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the state's fade-out sound, unless its sound word is -1, and add it to the field's sound list.
 * @param object State whose sound to start.
 */
extern "C" void func_0028A410(FieldFadeState289EF0* object)
{
    if (object->unkd8 == -1)
    {
        return;
    }

    FieldClass1556C0* sound = new FieldClass1556C0;

    if (!sound)
    {
        return;
    }

    if (object->unkd8 == 0)
    {
        switch (object->unke6)
        {
        case 0:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000003, 0x7F, 0, 0);
            break;
        case 1:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000001, 0x7F, 0, 0);
            break;
        case 2:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000002, 0x7F, 0, 0);
            break;
        }
    }
    else
    {
        func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, object->unkd8, 0x7F, 0, 0);
    }

    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
}
#pragma pop

// TODO: The game inlines the whole FieldClass1556C0 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the state's fade-in sound, unless its sound word is -1, and add it to the field's sound list.
 * @param object State whose sound to start.
 */
extern "C" void func_0028A6C0(FieldFadeState289EF0* object)
{
    if (object->unkd4 == -1)
    {
        return;
    }

    FieldClass1556C0* sound = new FieldClass1556C0;

    if (!sound)
    {
        return;
    }

    if (object->unkd4 == 0)
    {
        switch (object->unke6)
        {
        case 0:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000000, 0x7F, 0, 0);
            break;
        case 1:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000001, 0x7F, 0, 0);
            break;
        case 2:
            func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, 0x1000002, 0x7F, 0, 0);
            break;
        }
    }
    else
    {
        func_0027A6F0(reinterpret_cast<FieldState2A550*>(sound), -1, object->unkbc, 0, object->unkd4, 0x7F, 0, 0);
    }

    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
}
#pragma pop


/**
 * @brief Read a transform's translation as a point.
 * @param transform Transform to read.
 * @param point Receives the translation with w = 1.
 */
static inline void read_translation(LibTransform* transform, FieldVec4B* point)
{
    point->x = transform->base_transform.m[0][3];
    point->y = transform->base_transform.m[1][3];
    point->z = transform->base_transform.m[2][3];
    point->w = 1.0f;
}

/**
 * @brief Point at one row of a transform's matrix.
 * @param transform Transform to read.
 * @param row Row index.
 * @return The row's four components.
 */
static inline const float* matrix_row(LibTransform* transform, s32 row)
{
    return transform->base_transform.m[row];
}

// TODO: The last two reads of func_0028B0E0 address each matrix row from the transform before reading its last
// component, which only going through a row accessor gives; the other reads use the plain form.
/**
 * @brief Read a transform's translation as a point, one matrix row at a time.
 * @param transform Transform to read.
 * @param point Receives the translation with w = 1.
 */
static inline void read_row_translation(LibTransform* transform, FieldVec4B* point)
{
    point->x = matrix_row(transform, 0)[3];
    point->y = matrix_row(transform, 1)[3];
    point->z = matrix_row(transform, 2)[3];
    point->w = 1.0f;
}

// TODO: func_0028B0E0 reads its (0, 0, 0, 1) temporaries back through their addresses, which only a copy through
// pointers gives.
/**
 * @brief Copy a vector through pointers.
 * @param output Destination.
 * @param value Vector to copy.
 */
static inline void copy_vector(FieldVec4B* output, const FieldVec4B* value)
{
    output->set(*value);
}

/**
 * @brief Set up a door once: its centre, the inverse of its facing matrix, and the two pairs of points an actor
 * stands at on either side of it (offsets 0x50/0x30 and 0x60/0x40); swaps the two knobs when the first one lies on
 * the door's positive x side.
 * @param object Door state to set up.
 */
void func_0028B0E0(FieldFadeState289EF0* object)
{
    if (object->unke7_0)
    {
        return;
    }

    object->unke7_0 = 1;
    LibTransform* door = reinterpret_cast<LibTransform*>(object->unkbc);

    if (!door->matrix_ready)
    {
        door->update_transform_matrix();
    }

    FieldVec4B point;
    door = reinterpret_cast<LibTransform*>(object->unkbc);
    FieldVec4B center;
    read_translation(door, &center);

    if (object->unkc0)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc0);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc0), &point);
        center = (center + point) * 0.5f;
    }

    object->unk20.set(center);

    if (!object->unkc0 && !object->unkc4)
    {
        return;
    }

    copy_vector(&center, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));

    if (object->unkc0)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc0);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc0), &center);
    }

    if (object->unkc4)
    {
        LibTransform* knob = static_cast<LibTransform*>(object->unkc4);

        if (!knob->matrix_ready)
        {
            knob->update_transform_matrix();
        }

        read_translation(static_cast<LibTransform*>(object->unkc4), &point);
        center += point;

        if (object->unkc0)
        {
            center *= 0.5f;
        }
    }

    read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
    center -= point;
    copy_vector(&point, &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
    center.y = 0.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibVector4*>(&center), 0.0f);
    FieldVec4B rotation;
    lib_quaternion_from_euler(&rotation, &point.x);
    LibMatrix44Value matrix = func_004CE930(rotation);
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&object->unk70);

    read_row_translation(reinterpret_cast<LibTransform*>(object->unkbc), &center);
    read_row_translation(static_cast<LibTransform*>(object->unkc0), &point);
    point -= center;
    point.y = 0.0f;
    point.w = 1.0f;
    FieldVec4B offset;
    func_00433730(&object->unk70, &point, &offset);

    if (object->unkc0 && object->unkc4 && !(point.x <= 0.0f))
    {
        void* knob = object->unkc4;
        object->unkc4 = object->unkc0;
        object->unkc0 = knob;
    }

    if (object->unke6 == 0)
    {
        center.set(offset);
        center.x -= 90.0f;
        object->unk50.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk30 = center + point;
        object->unk50.x += 90.0f;
        func_00433730(&matrix, &object->unk50, &object->unk50);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk50 += point;

        center.set(offset);
        center.x += 90.0f;
        object->unk60.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk40 = center + point;
        object->unk60.x -= 90.0f;
        func_00433730(&matrix, &object->unk60, &object->unk60);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk60 += point;
    }
    else
    {
        center.set(offset);
        center.x -= 30.0f;
        center.z -= 40.0f;
        object->unk50.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk30 = center + point;
        object->unk50.x += 70.0f;
        func_00433730(&matrix, &object->unk50, &object->unk50);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk50 += point;

        center.set(offset);
        center.x += 30.0f;
        center.z -= 50.0f;
        object->unk60.set(center);
        func_00433730(&matrix, &center, &center);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk40 = center + point;
        object->unk60.x -= 70.0f;
        func_00433730(&matrix, &object->unk60, &object->unk60);
        read_translation(reinterpret_cast<LibTransform*>(object->unkbc), &point);
        object->unk60 += point;
    }
}

extern "C" {
extern const char D_31AD88[];
extern const char D_31AD98[];
extern const char D_31ADA8[];
extern const char D_31ADB8[];
}

extern "C" s32 lib_compare_bounded_strings(const char* first, const char* second, s32 count);

/**
 * @brief Bind the state to a door node, read the door kind from its name and find its knobs.
 * @param object State to set up.
 * @param node Door node.
 * @param entries Entry manager that owns the node.
 * @param animation Animation driving the node.
 * @return One when the door is automatic or has a knob, otherwise zero.
 */
s32 func_0028BA70(FieldFadeState289EF0* object, void* node, LibEntryManager* entries, LibAnimation* animation)
{
    char name[32];

    if (animation == 0 || entries == 0 || node == 0)
    {
        return 0;
    }

    object->unkbc = reinterpret_cast<u32>(node);
    object->animation = animation;
    object->entries = entries;
    object->channel = lib_animation_find_channel(animation, reinterpret_cast<void*>(object->unkbc), 10, 0);
    lib_copy_handle_entry_name(entries, node, name);
    memcpy_guess(object->name, name, 16);
    object->name[16] = 0;

    if (lib_compare_bounded_strings(name, D_31AD88, 10) == 0)
    {
        object->unke6 = 0;
    }
    else if (lib_compare_bounded_strings(name, D_31AD98, 9) == 0)
    {
        object->unke6 = 1;
    }
    else if (lib_compare_bounded_strings(name, D_31ADA8, 8) == 0)
    {
        object->unke6 = 2;
    }

    s32 index = lib_find_entry_index(entries, node);
    s32 count = lib_get_entry_child_count(entries, index);

    for (s32 i = 0; i < count; i++)
    {
        void* child = lib_get_entry_child(entries, index, i);

        if (entries->entries[lib_find_entry_index(entries, child)].unk00 == 0)
        {
            lib_copy_handle_entry_name(entries, child, name);

            if (lib_compare_bounded_strings(name, D_31ADB8, 8) == 0)
            {
                if (object->unkc0 == 0)
                {
                    object->unkc0 = child;
                }
                else if (object->unkc4 == 0)
                {
                    object->unkc4 = child;
                }
            }
        }
    }

    if (object->unke6 != 2 && object->unkc0 == 0 && object->unkc4 == 0)
    {
        return 0;
    }

    return 1;
}

/** @brief Release the movie texture, then free the frame buffers. */
FieldClass156F80::~FieldClass156F80()
{
    g_texture_cache->release_texture(0x4D704567, 1);
}

extern "C" u64 D_4ED330[];

/** Movie decoder state as the field's frame builder uses it, with its packet buffer after Lib's fields. */
struct FieldMovieState : public LibMovieState
{
    u8 unk8100[0x40];
    u64 packet[2];
};

/**
 * @brief Pack a screen vertex's whole coordinates into an XYZ2 value.
 * @param vertex Vertex in GS units.
 * @return The XYZ2 register value.
 */
static inline u64 movie_vertex_xyz(const FieldVec4B& vertex)
{
    return (s64)(s32)vertex.z << 32 | ((s64)(s32)vertex.x | (s64)(s32)vertex.y << 16);
}

/**
 * @brief Upload the shown movie frame in 16-pixel strips and draw each one as a textured quad placed in the scene.
 * @param state Decoder state; its packet is built at offset 0x8140.
 * @param matrix Camera whose view and projection place the quads.
 * @param size Width and height of the picture.
 * @param placement Matrix that places the picture.
 * @param colour Quad colour; any alpha but 0x80 blends.
 * @return The packet's address, or zero when no frame is ready.
 */
extern "C" s32 func_0028BD20(LibMovieState* state, const void* matrix, const float* size, const LibMatrix44Value* placement, u32 colour)
{
    if (!state->ready_count)
    {
        return 0;
    }

    state->unk80BC -= (s32)g_frame_ticks;

    if (state->unk80BC <= 0)
    {
        s32 next = (state->unk80A8 + 1) % 2;

        if (state->frame_states[next] == 2)
        {
            state->frame_states[state->unk80A8] = 1;
            state->unk80A8 = next;

            if (state->unk80BC < 0)
            {
                state->unk80BC = state->unk80B8 - 1;
            }
            else
            {
                state->unk80BC = state->unk80B8;
            }

            state->current_frame++;
        }
    }

    if (state->frame_states[state->unk80A8] != 2)
    {
        return 0;
    }

    s32 strips = state->width / 16;
    u64* packet = reinterpret_cast<u64*>(reinterpret_cast<u32>(static_cast<FieldMovieState*>(state)->packet) | 0x20000000);
    LibTextureRequest request;
    request.width = 0x40;
    request.height = state->height;
    request.size = ((state->height + 63) & ~63) << 8;
    request.width_log2 = 6;
    request.height_log2 = 10;
    request.psm = 0;
    u32 address = g_texture_cache->find_texture(&request, 0x4D704567, 1, 0, 0, 1, 0);

    if (!address)
    {
        return 0;
    }

    FieldVec4B* vertices = new (0) FieldVec4B[strips * 4];
    s32 x = 0.5f * -size[0];
    s32 y = 0.5f * -size[1];
    s32 i;
    FieldVec4B* quad;
    float step = state->unk80C4 * (size[0] / strips);
    float height = state->unk80C8 * size[1];
    vu0_load_matrix(placement);

    for (i = 0; i < strips; i++)
    {
        quad = &vertices[i * 4];

        for (s32 j = 0; j < 4; j++)
        {
            copy_vector(&quad[j], &FieldVec4B(x, y, 0.0f, 1.0f));
        }

        quad[1].x = quad[3].x = x + step;
        quad[2].y = quad[3].y = y + height;

        for (s32 j = 0; j < 4; j++)
        {
            func_004336E0(&quad[j], &quad[j]);
        }

        if (i > 0)
        {
            FieldVec4B* previous = &vertices[(i - 1) * 4];
            quad[0].x = previous[1].x;
            quad[2].x = previous[3].x;
            quad[0].y = previous[1].y;
            quad[2].y = previous[3].y;
        }

        x = x + step;
    }

    LibMatrix44Value screen;
    screen = func_004CF7C0(static_cast<const LibCamera*>(matrix)->projection_matrix, static_cast<const LibCamera*>(matrix)->view_matrix);
    vu0_start_microprogram_1f0_vf5_vf8(&screen);
    u64 prim;
    u32 frame;
    s32 j;
    u64 buffer;
    u64 direction;
    u64 texture;

    if ((colour & 0xFF000000) == 0x80000000)
    {
        prim = 0x314;
    }
    else
    {
        prim = 0x354;
    }

    frame = reinterpret_cast<u32>(state->frames[state->unk80A8]);
    x = 0.5f * -size[0];

    for (i = 0; i < strips; i++)
    {
        quad = &vertices[i * 4];

        for (j = 0; j < 4; j++)
        {
            vu0_start_microprogram_vf5(&quad[j]);
            vu0_wait_microprogram();
            vu0_read_vf6(&quad[j]);
            quad[j].x *= 16.0f;
            quad[j].y *= 16.0f;
        }

        if (i > 0)
        {
            FieldVec4B* previous = &vertices[(i - 1) * 4];
            quad[0].x = previous[1].x;
            quad[2].x = previous[3].x;
            quad[0].y = previous[1].y;
            quad[2].y = previous[3].y;
        }

        *packet++ = DMA_TAG(8, DMA_TAG_ID_CNT, 0);
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(6);
        packet += 2;
        *packet++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
        *packet = 0;
        reinterpret_cast<GsGifTag*>(packet - 1)->fields.register0 = GIF_REGISTER_AD;
        packet++;
        buffer = (u64)(address >> 6) << 32 | (u64)1 << 48;
        *packet++ = buffer;
        *packet++ = GS_REGISTER_BITBLTBUF;
        *packet++ = 1;
        *packet++ = GS_REGISTER_TRXPOS;
        *packet++ = (u64)state->height << 32 | 16;
        *packet++ = GS_REGISTER_TRXREG;
        direction = 0;
        *packet++ = direction;
        *packet++ = GS_REGISTER_TRXDIR;
        *packet++ = (s64)(state->height * 64 / 16) | GIF_TAG_NREG(1) | GIF_TAG_FLG_IMAGE | GIF_TAG_EOP;
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(state->height * 64 / 16);
        packet += 2;
        *packet++ = DMA_TAG(state->height * 64 / 16, DMA_TAG_ID_REF, frame);
        packet++;
        x = x + step;
        *packet++ = DMA_TAG(12, DMA_TAG_ID_CNT, 0);
        packet++;
        *(unsigned __int128*)packet = 0;
        reinterpret_cast<u32*>(packet)[3] = VIF_DIRECTHL(11);
        packet += 2;
        *packet++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 5;
        *packet = 0;
        reinterpret_cast<GsGifTag*>(packet - 1)->fields.register0 = GIF_REGISTER_AD;
        packet++;
        *packet++ = 0;
        *packet++ = GS_REGISTER_TEXFLUSH;
        texture = (u64)(address >> 6) | 0x98004000 | (u64)2 << 32;
        *packet++ = texture;
        *packet++ = GS_REGISTER_TEX0_2;
        *packet++ = prim;
        *packet++ = GS_REGISTER_PRIM;
        *packet++ = D_4ED330[0];
        *packet++ = GS_REGISTER_ALPHA_2;
        *packet++ = colour;
        *packet++ = GS_REGISTER_RGBAQ;
        *packet++ = GIF_TAG_NREG(8) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        *packet = 0;
        GsGifTag* strip = reinterpret_cast<GsGifTag*>(packet - 1);
        strip->fields.register0 = GIF_REGISTER_UV;
        strip->fields.register1 = GIF_REGISTER_XYZ2;
        strip->fields.register2 = GIF_REGISTER_UV;
        strip->fields.register3 = GIF_REGISTER_XYZ2;
        strip->fields.register4 = GIF_REGISTER_UV;
        strip->fields.register5 = GIF_REGISTER_XYZ2;
        strip->fields.register6 = GIF_REGISTER_UV;
        strip->fields.register7 = GIF_REGISTER_XYZ2;
        packet++;
        *packet++ = 0x80008;
        *packet++ = movie_vertex_xyz(quad[0]);
        *packet++ = 0x800F8;
        *packet++ = movie_vertex_xyz(quad[1]);
        *packet++ = (s32)((((state->height - 16) * 16 - 8) << 16) | 8);
        *packet++ = movie_vertex_xyz(quad[2]);
        *packet++ = (s32)((((state->height - 16) * 16 - 8) << 16) | 0xF8);
        *packet++ = movie_vertex_xyz(quad[3]);
        frame += state->height * 64 / 8 * 8;
    }

    *packet = DMA_TAG_ID_END;
    delete[] vertices;
    return reinterpret_cast<s32>(static_cast<FieldMovieState*>(state)->packet);
}

/**
 * @brief Build the next frame's packet at the player's screen position, fading its colour in.
 * @param matrix Matrix passed on to the frame packet builder.
 * @param context Opaque caller context; unused.
 */
void FieldClass156F90::build_packet(const void* matrix, void* context)
{
    LibMovieState* state;
    // TODO: The game's copy has room for a third float it never sets; only x and y are read.
    float position[3];
    u32 colour;
    s32 packet;

    unk63 = 0;
    unk62 = 0;
    state = decoder.state;
    position[0] = this->position[0];
    position[1] = this->position[1];

    if (fade_time < fade_duration)
    {
        float time = fade_time + g_frame_ticks;

        fade_time = time;

        if (time < 0.0f)
        {
            time = 0.0f;
        }

        u32 alpha = (this->colour >> 24) * (time / fade_duration);

        colour = alpha << 24;
        colour |= this->colour & 0xFFFFFF;
    }
    else
    {
        colour = this->colour;
    }

    packet = func_0028BD20(state, matrix, position, &placement, colour);

    if (packet)
    {
        unk15E7A4 = packet;
        unk63 = 1;
    }
}

/** One movie of the field's movie table. */
struct FieldMovieEntry
{
    s32 movie;
    u8 stop_music;
    u8 unk05[3];
};

extern "C" FieldMovieEntry D_30CD20[];

/** Partial pad state with the skip buttons at offset 0x14. */
struct FieldMovieInput28CA60
{
    u8 unk00[0x14];
    u32 buttons;
};

/** @brief Start the queued movie once the music and resources allow it, and tear everything down after it ends. */
void FieldClass157020::update()
{
    if (unk24_3)
    {
        if (g_resource_archive->read_busy)
        {
            return;
        }

        delete heap;
        heap = 0;
        g_field_context_ref->context->unk38->unk5d0 = 0;
        func_001DD7B0();
        return;
    }

    if (!heap || !player)
    {
        return;
    }

    if (delay > 0)
    {
        delay--;
        return;
    }

    if (unk24_1 || unk24_4)
    {
        u8 playing = player->is_playing;

        if (!playing || unk24_4 || (playing && (reinterpret_cast<FieldMovieInput28CA60*>(g_field_context_ref->context->input)->buttons & 8)))
        {
            unk24_1 = 0;
            unk24_3 = 1;
            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }
        }
    }

    if (unk24_0)
    {
        if (resident_sound_is_music_playing(g_sound, -1))
        {
            func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, 0, 0);
            return;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        lib_movie_play(player, D_30CD20[movie].movie, 0);
        unk24_0 = 0;
        unk24_1 = 1;
        delay = 8;
        return;
    }
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
extern "C" void func_0028CCE0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

extern "C" void func_4164B0(LibMovieDecoder* decoder);

extern "C" void func_419330(LibMovieState* state, s32 width, s32 height);

extern "C" void func_416450(LibMovieDecoder* decoder, LibMovieState* state);

/**
 * @brief Set up a movie: make its heap, player and decoder state, place the player and add it to the renderer.
 * @param object Movie slot.
 * @param key Movie to play; nothing happens if it's already the slot's movie.
 * @param colour Colour the player fades in to.
 * @param fade_duration Fade-in time.
 * @param x Screen x.
 * @param y Screen y.
 * @param width Frame width.
 * @param height Frame height.
 * @param translation Aligned placement translation.
 * @param rotation Aligned placement rotation.
 */
extern "C" void func_0028CD10(FieldClass157020* object, s32 key, s32 colour, float fade_duration, float x, float y,
                              float width, float height, const FieldVec4A* translation, const FieldVec4A* rotation)
{
    if (object->movie == key)
    {
        return;
    }

    object->movie = key;
    object->unk24_0 = 1;
    object->unk24_2 = 0;
    object->unk24_3 = 0;
    object->heap = new (0) ResidentHeap;

    if (!object->heap)
    {
        object->unk24_4 = 1;
        return;
    }

    object->heap->alignment = 0x40;

    // TODO: Guessed split; the game adds these sizes one at a time without folding the constants.
    u32 base = (s32)width * (s32)height * 9 / 2 + 0x16976C;
    u32 frames = base + (s32)width * (s32)height * 8;
    u32 streams = frames + 0xA57C0;
    u32 padded = streams + 0x7FFF;

    if (!resident_heap_create_memory(object->heap, padded + 0x4141))
    {
        object->unk24_4 = 1;
        return;
    }

    void* previous = resident_exchange_allocation_heap(object->heap);
    object->player = new (0) FieldClass156F90((s32)width, (s32)height);
    FieldClass156F80* state = new (0) FieldClass156F80;
    FieldClass156F90* player = object->player;

    if (!player || !state)
    {
        delete object->player;
        object->player = 0;
        delete state;
        resident_exchange_allocation_heap(previous);
        return;
    }

    func_4164B0(&player->decoder);
    s32 frame_height = player->height;
    func_419330(state, player->width, frame_height);
    func_416450(&player->decoder, state);
    resident_exchange_allocation_heap(previous);
    FieldClass156F90* movie = object->player;
    movie->translation = *translation;
    movie->rotation = *rotation;
    vu0_load_rotation_vf5(&movie->rotation);
    vu0_load_translation_vf16(&movie->translation);
    vu0_start_microprogram_728();
    matrix_row_vector(movie->placement, 3).x = 0.0f;
    matrix_row_vector(movie->placement, 3).y = 0.0f;
    matrix_row_vector(movie->placement, 3).z = 0.0f;
    matrix_row_vector(movie->placement, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&movie->placement);
    movie->position[0] = x;
    movie->position[1] = y;
    movie->colour = colour;
    movie->fade_duration = fade_duration;
    movie->fade_time = -6.0f;
    object->player->decoder.state->set_scale(1.0f, 1.0f);
    object->player->decoder.state->set_words(0x800, 0x800, 0xF42400);
    lib_object_detach_owner(object->player);
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    void* self = renderer;
    renderer->insert_node_after(self, object->player, -1);
    resident_sound_do_nothing(object->heap);
}

/** @brief Destroy the movie player. */
FieldClass156F90::~FieldClass156F90()
{
}

/**
 * @brief Create the movie player's heaps, resuming after the last one made.
 * @param player Movie player.
 * @return 1 when every heap exists, 0 when the player has no heap or one can't be made.
 */
extern "C" u32 func_0028D350(FieldClass157040* player)
{
    ResidentHeap* heap = player->heap;

    if (!heap)
    {
        return 0;
    }

    void* previous = resident_exchange_allocation_heap(0);

    for (s32 i = player->heap_count; i < 6; i++)
    {
        u32 size = field_movie_heap_size(i) + 0x80;

        if (i == 0)
        {
            if (!resident_heap_create_memory(player->heap, size))
            {
                player->heap_count = i;
                resident_exchange_allocation_heap(previous);
                return 0;
            }
        }
        else if (!resident_heap_add_child(player->heap, size))
        {
            player->heap_count = i;
            resident_exchange_allocation_heap(previous);
            return 0;
        }
    }

    resident_exchange_allocation_heap(previous);
    return 1;
}

extern "C" void func_00226110(FieldClass152410* owner, s32 flag);

extern "C" void func_0027B6D0(FieldClass1557B0* object);

extern "C" void func_001FEDF0(FieldClass1516A0* owner);

extern "C" void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

/**
 * @brief Run the movie: stop the field and request the next scene, build the player once the resources are free, play
 *        the movie when the music has stopped, and release everything when it ends or is skipped.
 */
void FieldClass157040::update()
{
    if (unk30_4)
    {
        if (unk2c > 0.0f)
        {
            unk2c -= g_frame_ticks;
            return;
        }

        if (g_resource_archive->read_busy)
        {
            return;
        }

        delete heap;
        heap = 0;
        g_field_context_ref->context->unk38->unk5cc = 0;
        func_001DD7B0();
        func_002B0D80(g_field_context_ref->context, 0, 0x7F000000);
        return;
    }

    if (!unk30_2)
    {
        bool load_auxiliary = true;
        FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&list->sentinel);

        for (;;)
        {
            task = static_cast<FieldResourceLoadTask*>(task->unk08);

            if (static_cast<void*>(&list->sentinel) == task)
            {
                break;
            }

            if (task->get_load_kind() == 6)
            {
                unk24 = -1;
                load_auxiliary = false;
                g_field_context_ref->context->unkdd.unk2 = 1;
                break;
            }
        }

        FieldClass1530A0* change = new FieldClass1530A0(unk24, (load_auxiliary ? 4 : 0) | 2);

        if (!change)
        {
            return;
        }

        FieldContextResourceLoader* loader = change->loader;

        if (loader)
        {
            lib_object_detach_owner(loader);
            list->insert(loader);
            unk30_3 = loader->load_auxiliary;
        }
        else
        {
            unk30_3 = !load_auxiliary;
        }

        g_field_context_ref->context->unk4c->func_001DD730();
        func_001DEF00(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        func_001DEF70(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 1);
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
        change->unk18 = this;
        g_update_list->append_node(change, -1);
        func_00226110(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), 0);
        FieldClass1557B0* music = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
        func_0027B6D0(music);
        music->func_001DD730();
        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, 1);
        static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18)->func_00204370(0, 1);
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        func_001FEDF0(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
        static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->release_widgets();
        reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D1D70();

        if (g_field_context_ref->context->unk08->unke0)
        {
            func_0024E7C0(reinterpret_cast<FieldOwner24E860*>(g_field_context_ref->context->unk08->unke0));
        }

        u32 color = 0x7F000000;
        FieldClass152600* transition = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->effects.transitions[0];

        if (transition)
        {
            color = transition->color;
        }

        func_002B0D80(g_field_context_ref->context, 1, color);
        unk30_2 = true;

        if (D_30CD20[unk20].stop_music)
        {
            func_0027CB50(music, -1, 0, 0);
        }
        else if (music->music != -2)
        {
            func_0027CB50(music, -1, 0, 0);
        }

        return;
    }

    if (!unk30_7 && stop_requested)
    {
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue) || g_resource_queue->unk30)
        {
            return;
        }

        unk30_7 = true;
        s32 i;
        FieldClass150EB0* actor = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);

        if (unk30_3)
        {
            actor->func_00204E40(0);
        }

        actor->func_00228DD0();
        FieldClass1502E0* motion = actor->unk3a0;

        if (motion)
        {
            motion->unk7c = 0;

            for (i = 0; i < 2; i++)
            {
                if (motion->unk80[i])
                {
                    motion->unk80[i]->func_001DD7B0();
                    motion->unk80[i] = 0;
                }
            }
        }

        heap = new (0) ResidentHeap;

        if (!heap)
        {
            unk30_5 = true;
            return;
        }

        heap->alignment = 0x40;
        func_00433AA0();

        if (!func_0028D350(this))
        {
            FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
            FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&list->sentinel);

            for (;;)
            {
                task = static_cast<FieldResourceLoadTask*>(task->unk08);

                if (static_cast<void*>(&list->sentinel) == task)
                {
                    break;
                }

                if (task->get_load_kind() == 1 || task->get_load_kind() == 2)
                {
                    task->poll_request_release();
                }
            }

            if (!func_0028D350(this))
            {
                unk30_5 = true;
                return;
            }
        }

        void* previous = resident_exchange_allocation_heap(heap);
        player = new (0) LibMoviePlayer(0x280, 0x1C0);
        resident_exchange_allocation_heap(previous);

        if (!player)
        {
            unk30_5 = true;
            return;
        }

        LibSystemSettings* settings =
            reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
        player->decoder.state->widescreen = settings->widescreen;
        player->decoder.state->set_scale(1.0f, 1.0f);
        player->decoder.state->set_words(0x800, 0x800, 0xF42400);
        lib_object_detach_owner(player);
        LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
        void* self = renderer;
        renderer->insert_node_after(self, player, -1);
    }

    if (heap && player && unk30_0)
    {
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        if (g_field_context_ref->context->unk58->unk1b4 != -2)
        {
            if (resident_stream_query(g_sound->stream, 0, 0, 0, 1) || resident_sound_is_music_playing(g_sound, -1))
            {
                return;
            }
        }

        s32 movie = D_30CD20[unk20].movie;
        lib_movie_play(player, movie, movie != 0x23);
        unk30_0 = 0;
        unk30_1 = true;
        FieldClass1516A0* display = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

        for (s32 i = 0; i < 8; i++)
        {
            if (display->effects.objects[i])
            {
                display->effects.objects[i]->func_001DD7B0();
                display->effects.objects[i] = 0;
            }
        }

        if (display->unk5c4)
        {
            display->unk5c4->func_001DD7B0();
            display->unk5c4 = 0;
        }

        return;
    }

    if (unk30_1 || unk30_5)
    {
        u8 playing;

        if (unk30_5 || !player || !(playing = player->is_playing) ||
            (playing && (reinterpret_cast<FieldMovieInput28CA60*>(g_field_context_ref->context->input)->buttons & 8)))
        {
            unk30_1 = 0;
            unk30_4 = true;
            g_field_context_ref->context->unkdf_2 = true;
            func_00217D20(reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38));
            FlushCache(0);

            if (player)
            {
                player->destroy();
                player = 0;
            }

            unk2c = 2.0f;
            g_display->set_clear_color(0, 0, 0, 0x7F);
            func_004DD310(g_display, 0, 0, 0, 0, 0x7F);
            func_004DD310(g_display, 1, 0, 0, 0, 0x7F);
        }
    }
}

/**
 * @brief Set the object's key pair, unless the first key is already set, and mark it changed.
 * @param object Object to update.
 * @param first New first key.
 * @param second New second key.
 */
extern "C" void func_0028DF10(FieldClass157040* object, s32 first, u32 second)
{
    if (object->unk20 != first)
    {
        object->unk20 = first;
        object->unk24 = second;
        object->unk30_0 = 1;
        object->unk30_2 = 0;
    }
}

FieldClass157040::FieldClass157040()
{
    heap_count = 0;
    unk20 = -1;
    unk30_1 = 0;
    unk30_0 = 0;
    unk30_2 = 1;
    unk30_4 = 0;
    unk30_5 = 0;
    stop_requested = 0;
    unk30_7 = 0;
    heap = 0;
    player = 0;
}

s32 func_0028E090(void* object)
{
    return 4;
}

/** @brief Clear the words and state bits, and set state bit 2. */
FieldClass157020::FieldClass157020()
{
    movie = -1;
    unk24_1 = 0;
    unk24_0 = 0;
    unk24_2 = 1;
    unk24_3 = 0;
    unk24_4 = 0;
    heap = 0;
    player = 0;
    delay = 0;
}

FieldClass157020::~FieldClass157020()
{
}

s32 func_0028E130(FieldObject157020* object)
{
    return 4;
}

FieldClass157040::~FieldClass157040()
{
}

s32 FieldClass157040::get_default_list_kind()
{
    return 2;
}

void FieldClass157040::func_001DDB30(void* arg)
{
    stop_requested = 1;
}
