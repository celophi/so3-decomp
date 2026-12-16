#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/scene.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/particle_effects.h"

/** Partial listed object with a signed use count at offset 0x4D5. */
struct FieldCountedObject4D5
{
    u8 unk00[0x4D5];
    s8 unk4d5;
};

/** @brief Destroy the object through its base chain. */
FieldClass155810::~FieldClass155810()
{
}

void FieldClass155810::func_slot20()
{
    FieldClass152740::func_slot20();
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass155810::func_001DD7B0()
{
    if (unk14 != 0)
    {
        FieldCountedObject4D5* found = reinterpret_cast<FieldCountedObject4D5*>(
            func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, unk270, 0x10000));

        if (found != 0 && found->unk4d5 > 0)
        {
            found->unk4d5--;
        }
    }

    delete this;
}

/** 0x80-byte particle cell: position, colour, velocity, fade delay and size. */
struct FieldParticleCellD570
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    FieldVec4B velocity;
    float delay;
    float size;
    u8 unk78[8];
};

/**
 * @brief Get a cell's colour.
 * @param cell Cell to read.
 * @return The cell's colour.
 */
static inline FieldVec4A* field_particle_colour(FieldParticleCellD570* cell)
{
    return &cell->colour;
}

/**
 * @brief Move the live cells, copy them into an output batch, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass1558D0::func_slot18(s32 capacity, void* output)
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

        FieldParticleCellD570* cell = reinterpret_cast<FieldParticleCellD570*>(base14 + unk28 * 128);
        // TODO: Nothing reads this copy, but the target keeps it and its stack slot.
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        field_copy_vector(&record->unk20, FieldVec4B(0.0f, cell->size, cell->size, 0.0f));
        vu0_extend_bounds_vf1();
        record++;
        float delay = cell->delay;
        delay -= 60.0f * g_frame_seconds;
        cell->delay = delay;

        if (delay <= 0.0f)
        {
            field_particle_colour(cell)->w -= 8.0f * (60.0f * g_frame_seconds);

            if (field_particle_colour(cell)->w <= 0.0f)
            {
                unk1C->reset(unk28);
            }
        }

        unk28++;
        processed += unk10;
    }

    return processed;
}

/**
 * @brief Copy a colour through a pointer to it.
 * @param destination Colour receiving the copy.
 * @param source Colour to copy.
 */
static inline void set_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Set a particle cell's size.
 * @param cell Cell to update.
 * @param size New size.
 */
static inline void set_size(FieldParticleCellD570* cell, float size)
{
    cell->size = size;
}

/**
 * @brief Set a particle cell's fade delay.
 * @param cell Cell to update.
 * @param delay New delay.
 */
static inline void set_delay(FieldParticleCellD570* cell, float delay)
{
    cell->delay = delay;
}

/** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
void FieldClass155B40::func_slot20()
{
    float ticks = g_frame_ticks;

    if (0.0f == ticks)
    {
        return;
    }

    for (s32 i = 0; i < unk44; i++)
    {
        FieldParticleCellD570* cell = 0;
        s32 index = 0;
        FieldVec4A velocity;
        velocity.x = (float)field_random_spread(1200) - 600.0f;
        velocity.y = (float)field_random_spread(1200) - 600.0f;
        velocity.z = (float)field_random_spread(1200) - 600.0f;
        FieldVec4B position(velocity);
        position.w = 1.0f;
        func_004CF640(&position.x);
        vu0_add_scaled_xyz(&position, &position, &unk30, unk40);

        if (unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &index) == -1)
        {
            continue;
        }

        if (!cell)
        {
            break;
        }

        reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
        set_colour(&cell->colour, &FieldVec4A(144.0f, 192.0f, 255.0f, resident_random_range(0x40, 0x80)));
        set_size(cell, 0.1f * resident_random_range(5, 20));
        set_delay(cell, 20.0f);
    }

    unk44 = 0;

    if (!has_set_bits())
    {
        func_001DD7B0();
    }
}

/** @brief Update the base, then place the target at this object's position. */
void FieldClass155B40::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        FieldVec4A position = unk30;
        position.w = 10000.0f;
        *reinterpret_cast<FieldVec4B*>(&unk18->bounding_sphere) = position;
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
 * @param target Linked image model.
 */
void FieldClass155B40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 7);
    }
}

/** 0x50-byte trail cell: position, colour, velocity, fade timer and a started flag. */
struct FieldTrailCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    FieldVec4B velocity;
    float timer;
    u8 started : 1;
    u8 unk44_1 : 7;
    u8 unk45[0xB];
};

/**
 * @brief Move the live cells and emit two records each, a head ahead of the cell and its previous position; jitter
 *        the velocity while emitting, else count the cells down and retire them.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per cell.
 * @return Entries used.
 */
s32 FieldClass155B80::func_slot18(s32 capacity, void* output)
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

        FieldTrailCell* cell = reinterpret_cast<FieldTrailCell*>(base14 + unk28 * 80);
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        FieldVec4B head;
        head = *position + *velocity * g_frame_seconds * 4.0f;
        record->unk00.set(head);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        field_copy_vector(&record->unk20, FieldVec4B(4.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        record++;
        record->unk00.set(previous);
        field_copy_vector(&record->unk10, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record->unk20, FieldVec4B(10.0f, 0.0f, 0.0f, 1.0f));
        record++;
        float alpha;

        if (!unk2c_0)
        {
            alpha = 128.0f;

            if (g_frame_seconds != 0.0f)
            {
                velocity->x += resident_random_range(-20, 20);
                velocity->y += resident_random_range(-20, 20);
                velocity->z += resident_random_range(-20, 20);
            }
        }
        else
        {
            if (!cell->started)
            {
                cell->started = 1;
            }

            float timer = cell->timer;
            timer -= 60.0f * g_frame_seconds;
            cell->timer = timer;

            if (timer <= 0.0f)
            {
                unk1C->reset(unk28);
            }

            alpha = 2.0f * timer;
        }

        cell->colour.w = alpha;
        unk28++;
        processed += unk10;
    }

    return processed;
}

/** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
void FieldClass155D20::func_slot20()
{
    if (0.0f == g_frame_ticks)
    {
        return;
    }

    if (unk40 > 0.0f)
    {
        FieldTrailCell* cell = 0;
        s32 index = 0;
        FieldVec4A position = unk30;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &index);

        if (!cell)
        {
            return;
        }

        unk40 -= 60.0f * g_frame_seconds;

        if (unk40 <= 0.0f)
        {
            static_cast<FieldClass155B80*>(unk1c)->unk2c_0 = 1;
        }

        reinterpret_cast<FieldVec4A&>(cell->velocity) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        cell->colour = FieldVec4A(255.0f, 255.0f, 255.0f, 128.0f);
        cell->timer = 64.0f;
        cell->started = 1;
    }
    else if (!has_set_bits())
    {
        func_001DD7B0();
    }
}

// TODO: Guessed shape. FieldVec4B's operator+ reads right.x first; the game reads the copy's x first.
/**
 * @brief Add the first three components of two vectors.
 * @param left First vector, whose fourth component the sum keeps.
 * @param right Second vector.
 * @return The sum.
 */
static inline FieldVec4B field_add_xyz(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4B result(left);
    float x = result.x;
    result.x = x + right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
}

/** @brief Place the effect at the field focus, then run the base update and finish when bit 2 is set. */
void FieldClass155D20::update()
{
    if (!unk20_2)
    {
        FieldClass150F90* focus = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18);
        FieldVec4B offset(0.0f, -150.0f, 30.0f, 1.0f);
        FieldVec4A rotation = focus->unk30;
        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
        func_00433730(&matrix, &offset, &offset);
        reinterpret_cast<FieldVec4B&>(unk30) = field_add_xyz(offset, focus->unk20);
    }

    FieldClass154EF0::update();

    if (unk20_2)
    {
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog on, flags.
 * @param target Linked image model.
 */
void FieldClass155D20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** Partial image object whose two drift values func_0027E350 randomises. */
struct FieldDriftImage27E350
{
    u8 unk00[0x50];
    u8 unk50;
    u8 unk51[0x1CF];
    float unk220;
    float unk224;
};

/** Object embedded at offset 0x30 of func_0027E350's receiver; only slot 0x20 is known. */
class FieldTracker27E350
{
public:
    virtual void func_slot08();

    virtual void func_slot0c();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1c();

    /**
     * @brief Follow a position.
     * @param position Position to follow.
     */
    virtual void follow(const FieldVec4A* position);
};

/** Partial receiver of func_0027E350. */
struct FieldDriftEffect27E350
{
    u8 unk00[0x20];
    FieldDriftImage27E350* image;
    u8 unk24[0xC];
    FieldTracker27E350 tracker;
    u8 unk34[0x21C];
    void* unk250;
};

/**
 * @brief Point the effect's image at the field camera, make its tracker follow the camera position, then give the
 *        image two new random drift values unless the frame is paused.
 * @param object Effect to update.
 */
extern "C" void func_0027E350(FieldDriftEffect27E350* object)
{
    if (!object->unk250 || !object->image)
    {
        return;
    }

    resident_image_object_set_unk2b8(object->image, 1,
        reinterpret_cast<u32>(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308));
    object->tracker.follow(&static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk10);

    if (field_frame_ticks() == 0.0f)
    {
        return;
    }

    u32 drift_x = field_random() % 100;
    u32 drift_y = field_random() % 100;
    FieldDriftImage27E350* image = object->image;
    image->unk220 = 0.01f * drift_x;
    image->unk224 = 0.01f * drift_y;
    image->unk50 = 1;
}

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

void func_0027E7D0(FieldHeldObject20* object)
{
    if (object->unk20 != 0)
    {
        lib_object_detach_owner(object->unk20);
        object->unk20->destroy();
        object->unk20 = 0;
    }
}

/** @brief Start with no image object, offset 0x18 at 3 and box extents of 100000. */
FieldClass155D60::FieldClass155D60()
{
    unk18 = 3;
    unk250 = 0;
    unk20 = 0;
    unk30.unk210 = FieldVec4A(100000.0f, 100000.0f, 100000.0f, 1.0f);
}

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

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
