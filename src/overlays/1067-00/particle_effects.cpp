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

/** @brief Destroy the object through its base chain. */
FieldImpactSound::~FieldImpactSound()
{
}

/** @brief Run the base handler, detach the object and delete it. */
void FieldImpactSound::stop_or_suspend()
{
    FieldPlacedSound::stop_or_suspend();
    lib_object_detach_owner(this);
    release();
}

/** @brief Drop the owner actor's playing hit sound count, then delete this object. */
void FieldImpactSound::release()
{
    if (id != 0)
    {
        FieldNamedActorBase* found = static_cast<FieldNamedActorBase*>(
            static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(owner_id, 0x10000));

        if (found != 0 && found->hit_sound_count > 0)
        {
            found->hit_sound_count--;
        }
    }

    delete this;
}

/** 0x80-byte burst cell: position, colour, velocity, fade delay and size. */
struct FieldBurstCell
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
static inline FieldVec4A* field_particle_colour(FieldBurstCell* cell)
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
s32 FieldBurstParticles::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldBurstCell* cell = reinterpret_cast<FieldBurstCell*>(cells + cursor * sizeof(FieldBurstCell));
        // TODO: Nothing reads this copy, but the target keeps it and its stack slot.
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        field_copy_vector(&record->size, FieldVec4B(0.0f, cell->size, cell->size, 0.0f));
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
                live_cells->reset(cursor);
            }
        }

        cursor++;
        processed += columns;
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
static inline void set_size(FieldBurstCell* cell, float size)
{
    cell->size = size;
}

/**
 * @brief Set a particle cell's fade delay.
 * @param cell Cell to update.
 * @param delay New delay.
 */
static inline void set_delay(FieldBurstCell* cell, float delay)
{
    cell->delay = delay;
}

/** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
void FieldActorBurstEffect::emit_step()
{
    float ticks = g_frame_ticks;

    if (0.0f == ticks)
    {
        return;
    }

    for (s32 i = 0; i < pending_cells; i++)
    {
        FieldBurstCell* cell = 0;
        s32 index = 0;
        FieldVec4A velocity;
        velocity.x = (float)field_random_spread(1200) - 600.0f;
        velocity.y = (float)field_random_spread(1200) - 600.0f;
        velocity.z = (float)field_random_spread(1200) - 600.0f;
        FieldVec4B position(velocity);
        position.w = 1.0f;
        func_004CF640(&position.x);
        vu0_add_scaled_xyz(&position, &position, &centre, radius);

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &index) == -1)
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

    pending_cells = 0;

    if (!has_set_bits())
    {
        release();
    }
}

/** @brief Run the base update, then centre the image model's bounds on the burst and spawn the queued cells. */
void FieldActorBurstEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        FieldVec4A position = centre;
        position.w = 10000.0f;
        *reinterpret_cast<FieldVec4B*>(&image_model->bounding_sphere) = position;
        emit_step();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
 * @param target Linked image model.
 */
void FieldActorBurstEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(3, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>(RESIDENT_ALIGN_RESOURCE(data)), 7);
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
s32 FieldTrailParticles::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldTrailCell* cell = reinterpret_cast<FieldTrailCell*>(cells + cursor * sizeof(FieldTrailCell));
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        FieldVec4B head;
        head = *position + *velocity * g_frame_seconds * 4.0f;
        record->position.set(head);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        field_copy_vector(&record->size, FieldVec4B(4.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        record++;
        record->position.set(previous);
        field_copy_vector(&record->colour, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record->size, FieldVec4B(10.0f, 0.0f, 0.0f, 1.0f));
        record++;
        float alpha;

        if (!fading)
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
                live_cells->reset(cursor);
            }

            alpha = 2.0f * timer;
        }

        cell->colour.w = alpha;
        cursor++;
        processed += columns;
    }

    return processed;
}

/** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
void FieldPlayerTrailEffect::emit_step()
{
    if (0.0f == g_frame_ticks)
    {
        return;
    }

    if (emit_time > 0.0f)
    {
        FieldTrailCell* cell = 0;
        s32 index = 0;
        FieldVec4A position = emit_position;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &index);

        if (!cell)
        {
            return;
        }

        emit_time -= 60.0f * g_frame_seconds;

        if (emit_time <= 0.0f)
        {
            static_cast<FieldTrailParticles*>(particle_grid)->fading = 1;
        }

        reinterpret_cast<FieldVec4A&>(cell->velocity) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        cell->colour = FieldVec4A(255.0f, 255.0f, 255.0f, 128.0f);
        cell->timer = 64.0f;
        cell->started = 1;
    }
    else if (!has_set_bits())
    {
        release();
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

/** @brief Move the emit point above and ahead of the player, then run the base update and emit while live. */
void FieldPlayerTrailEffect::update()
{
    if (!model_created)
    {
        FieldObject* focus = static_cast<FieldObject*>(g_field_context_ref->context->player);
        FieldVec4B offset(0.0f, -150.0f, 30.0f, 1.0f);
        FieldVec4A rotation = focus->rotation;
        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
        func_00433730(&matrix, &offset, &offset);
        reinterpret_cast<FieldVec4B&>(emit_position) = field_add_xyz(offset, focus->position);
    }

    FieldEffect::update();

    if (model_created)
    {
        emit_step();
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog on, flags.
 * @param target Linked image model.
 */
void FieldPlayerTrailEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** Partial view of the shared camera image, with the two drift values follow_camera randomises. */
struct FieldDriftImage
{
    u8 unk00[0x50];
    u8 transform_dirty;
    u8 unk51[0x1CF];
    float drift_x;
    float drift_y;
};

/** View of the shared camera image's hit box transform; only slot 0x20 is known. */
class FieldDriftTracker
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

/** Partial view of FieldSharedCameraImage for follow_camera. */
struct FieldSharedCameraImageDrift
{
    /**
     * @brief Point the effect's image at the field camera, make its tracker follow the camera position, then give the
     *        image two new random drift values unless the frame is paused.
     */
    void follow_camera();

    u8 unk00[0x20];
    FieldDriftImage* image;
    u8 unk24[0xC];
    FieldDriftTracker tracker;
    u8 unk34[0x21C];
    void* users;
};

/**
 * @brief Point the effect's image at the field camera, make its tracker follow the camera position, then give the
 *        image two new random drift values unless the frame is paused.
 */
void FieldSharedCameraImageDrift::follow_camera()
{
    if (!users || !this->image)
    {
        return;
    }

    resident_image_object_set_unk2b8(this->image, 1,
        reinterpret_cast<u32>(static_cast<FieldCamera*>(g_field_context_ref->context->camera)->active_camera));
    tracker.follow(&static_cast<FieldCamera*>(g_field_context_ref->context->camera)->focus.current_position);

    if (field_frame_ticks() == 0.0f)
    {
        return;
    }

    u32 drift_x = field_random() % 100;
    u32 drift_y = field_random() % 100;
    FieldDriftImage* image = this->image;
    image->drift_x = 0.01f * drift_x;
    image->drift_y = 0.01f * drift_y;
    image->transform_dirty = 1;
}

void FieldSharedCameraImageRef::release_reference()
{
    users--;

    if (users == 0)
    {
        if (image != 0)
        {
            lib_object_detach_owner(image);
            image->destroy();
            image = 0;
        }
    }
}

extern LibResidentUpdateList* D_001B6660;

/**
 * @brief Create the held object's image on first use, then count one more user.
 */
void FieldSharedCameraImageRef::acquire_image_reference()
{
    if (users == 0)
    {
        if (image == 0)
        {
            image = new (0) ResidentImageObject;
            image->unk218 = 100.0f;
            image->unk21c = 64.0f;
            image->hit_mask = 0x80000000;
            image->unk2be = 2;
            resident_image_object_set_animated(image, 0);
            image->hit_volume = &hit_box;
            image->unk2c1 = 0;
            image->faces_target = 0;
            image->unk2c5 = 0;
            image->unk2c6 = 1;

            void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 1, 0);

            if (data)
            {
                resident_image_object_attach(image, (u8*)RESIDENT_ALIGN_RESOURCE(data));
            }
        }

        if (image)
        {
            resident_image_object_set_unk2b8(image, 1,
                reinterpret_cast<u32>(static_cast<FieldCamera*>(g_field_context_ref->context->camera)->active_camera));
            D_001B6660->append_node(image, -1);
        }
    }

    users++;
}

/** Hit box of the shared camera image: a LibTransform with box extents (vtable D_155840 in main data). */
class FieldHitBoxTransform : public LibTransform
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldHitBoxTransform()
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
     * @brief Copy the extents, then the offset translation, rotation and scale, from another hit box.
     * @param source Hit box to copy from.
     */
    virtual void copy_offset_transform_state(const FieldHitBoxTransform* source);

    FieldVec4A extents;
};

/**
 * Shared camera image (the field's FISP image 1) with its hit box, counted by the actors using it; D_001B645C holds
 * the one instance (vtable D_155D60 in main data).
 */
class FieldSharedCameraImage : public FieldController
{
public:
    FieldSharedCameraImage();

    virtual ~FieldSharedCameraImage();

    ResidentImageObject* image;
    u8 unk24[0xC];
    FieldHitBoxTransform hit_box;
    s32 users;
};

/** @brief Release the image object and clear the held-object pointer if it refers to this object. */
FieldSharedCameraImage::~FieldSharedCameraImage()
{
    if (image)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }

    if (D_001B645C == reinterpret_cast<FieldSharedCameraImageRef*>(this))
    {
        D_001B645C = 0;
    }
}

void FieldSharedCameraImageRef::field_held_object_release()
{
    if (image != 0)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }
}

/** @brief Start with no image object, offset 0x18 at 3 and box extents of 100000. */
FieldSharedCameraImage::FieldSharedCameraImage()
{
    unk18 = 3;
    users = 0;
    image = 0;
    hit_box.extents = FieldVec4A(100000.0f, 100000.0f, 100000.0f, 1.0f);
}

/** 0x70-byte falling dust cell: position, colour, floor height and size. */
struct FieldDustCell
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
s32 FieldDustParticles::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldDustCell* cell = reinterpret_cast<FieldDustCell*>(cells + cursor * sizeof(FieldDustCell));
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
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
            live_cells->reset(cursor);
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}

/**
 * @brief Claim up to count grid cells at a position and give each a random grey colour, the strength and a random
 * scale.
 * @param position Position of the cells.
 * @param count Cells to claim.
 * @param strength Value stored on each claimed cell.
 */
void FieldParticleEffect::claim_grey_cells(const LibVector4* position, s32 count, float strength)
{
    for (s32 i = 0; i < count; i++)
    {
        LibClass174228* cell;
        s32 index = 0;

        if (image_model->claim_cell(position, &cell, &index) != -1)
        {
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->unk20) = FieldVec4A(shade, shade, shade, 24.0f);
            static_cast<LibClass174218*>(cell)->unk60 = strength;
            static_cast<LibClass174218*>(cell)->unk64 = random_hundredths(50, 100);
        }
    }
}

/** Faint grey dust that sinks with a sideways jitter (vtable D_155F30 in main data); g_field_class_155f30 holds it. */
class FieldFallingDustEffect : public FieldParticleEffect
{
public:
    /** @brief Clear g_field_class_155f30 if it refers to this object, then destroy the object. */
    virtual ~FieldFallingDustEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldFallingDustEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
 * @param target Linked image model.
 */
void FieldFallingDustEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>(RESIDENT_ALIGN_RESOURCE(data)), 3);
    }
}

FieldFallingDustEffect::~FieldFallingDustEffect()
{
    if (g_field_class_155f30 == this)
    {
        g_field_class_155f30 = 0;
    }
}

/** @brief Run the FieldSparkEffectBase update. */
void FieldSparkEffect::update()
{
    FieldSparkEffectBase::update();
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
 * @brief Claim up to 32 particle cells around a position, one per unit of the vector's length, and launch each
 *        with a random pale cyan colour, size and upward velocity that grows with the length.
 * @param position Centre of the burst.
 * @param vector Vector whose length sets the cell count and launch speed.
 */
void FieldSparkEffect::burst(const FieldVec4A* position, const FieldVec4A* vector)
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

        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            FieldGridFrameMotion* motion = &cell->motion;
            float frame_seconds = 1.0f / 60.0f;
            FieldGridFrameState* frame = &motion->frame;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            FieldGridFrameRecord* records = image_model->image ? reinterpret_cast<FieldGridFrameRecord*>(image_model->image->pixels) : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;
            float red = resident_random_range(0x80, 0xFF);
            float alpha = resident_random_range(0x40, 0x80);
            set_spark_colour(&cell->colour, &FieldVec4A(red, 255.0f, 255.0f, alpha));
            set_spark_size(cell, random_hundredths(30, 200));
            point.x = resident_random_range(-100, 100);
            point.y = -((98.0665f + 12.0f * length) - field_random_spread(200));
            point.z = resident_random_range(-100, 100);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = point;
            cell->floor = 2.0f + position->y;
        }
    }
}

/** @brief Clear g_spark_effect if it refers to this object, then destroy the object. */
FieldSparkEffect::~FieldSparkEffect()
{
    if (g_spark_effect == this)
    {
        g_spark_effect = 0;
    }
}

/**
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move and grow them and retire cells
 *        once their colour fades out.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldSmokeParticles::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldParticleCell* cell = reinterpret_cast<FieldParticleCell*>(cells + cursor * sizeof(FieldParticleCell));
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* attributes = &cell->colour;
        record->colour.set(*attributes);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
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
            live_cells->reset(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void smoke_skip_second_stream(void* object)
{
}

/**
 * @brief Claim particle cells at a position and launch each with a random grey colour, a size and the direction
 *        scaled and jittered per axis.
 * @param origin Position to claim the cells at.
 * @param direction Base launch velocity.
 * @param count Number of cells to claim.
 */
void FieldParticleEffect::launch_cells(const FieldVec4B* origin, const FieldVec4B* direction, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        FieldParticleCell* cell;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin),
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

/** Grey smoke puffs that grow and fade (vtable D_1563C0 in main data); g_field_class_1563c0 holds it. */
class FieldSmokeEffect : public FieldParticleEffect
{
public:
    /** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
    virtual ~FieldSmokeEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldSmokeEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldSmokeEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>(RESIDENT_ALIGN_RESOURCE(data)), 1);
    }
}

/** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
FieldSmokeEffect::~FieldSmokeEffect()
{
    if (g_field_class_1563c0 == this)
    {
        g_field_class_1563c0 = 0;
    }
}

/** 0x60-byte debris cell: position, colour, fade timer, size, ground height, velocity and a bright flag. */
struct FieldDebrisCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    float timer;
    float size;
    float ground;
    u8 unk3c[4];
    FieldVec4B velocity;
    s8 bright;
    u8 unk51[0xF];
};

/**
 * @brief Get a debris cell's position.
 * @param cell Cell to read.
 * @return The cell's position.
 */
static inline FieldVec4B* field_debris_position(FieldDebrisCell* cell)
{
    return &cell->position;
}

/**
 * @brief Get the ground height a debris cell is retired at.
 * @param cell Cell to read.
 * @return The ground height.
 */
static inline float field_debris_ground(const FieldDebrisCell* cell)
{
    return cell->ground;
}

/**
 * @brief Get whether a debris cell takes the brighter range of greys.
 * @param cell Cell to read.
 * @return Non-zero for the bright range.
 */
static inline s8 field_debris_bright(const FieldDebrisCell* cell)
{
    return cell->bright;
}

// TODO: The tail point's operator chain needs one inline level more than the unit's default depth, so this
// function gets inline_depth(5).
#pragma push
#pragma inline_depth(5)
/**
 * @brief Emit each live debris cell as a head and a tail record, grow the vf26/vf27 bounds, move it under gravity
 *        with a new random grey, and retire it when its timer runs out or it falls below its ground height.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per cell.
 * @return Entries used.
 */
s32 FieldDebrisParticles::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldDebrisCell* cell = reinterpret_cast<FieldDebrisCell*>(cells + cursor * sizeof(FieldDebrisCell));
        record[0].position.set(cell->position);
        vu0_load_vf1(&record[0].position);
        FieldVec4B* attributes = &cell->colour;
        record[0].colour.set(*attributes);
        field_copy_vector(&record[0].size, FieldVec4B(cell->size, 0.0f, 0.0f, 0.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        record[1].position = record[0].position - *velocity * g_frame_seconds * 2.0f;
        FieldVec4B* colour = &cell->colour;
        record[1].colour.set(*colour);
        record[1].colour.w = 0.0f;
        field_copy_vector(&record[1].size, FieldVec4B(cell->size, 0.0f, 0.0f, 0.0f));
        *field_debris_position(cell) += *velocity * g_frame_seconds;
        velocity->y += 980.665f * g_frame_seconds;
        float shade;

        if (field_debris_bright(cell) == 0)
        {
            shade = resident_random_range(0x60, 0xE0);
        }
        else
        {
            shade = resident_random_range(0x90, 0xFF);
        }

        field_copy_vector(&cell->colour, FieldVec4B(shade, shade, shade, 128.0f));
        float timer = cell->timer - 60.0f * g_frame_seconds;

        if (timer <= 0.0f || record->position.y > field_debris_ground(cell))
        {
            live_cells->reset(cursor);
        }
        else
        {
            cell->timer = timer;
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}
#pragma pop

/**
 * @brief Throw count debris cells from a position, each with a random size, a randomly scaled and shifted copy of a
 *        velocity, and a ground height just below the nearest ground under the position.
 * @param origin Position of the cells.
 * @param direction Velocity each cell starts from.
 * @param count Cells to claim.
 * @param bright Nonzero to flicker the cells in the brighter range of greys.
 */
void FieldParticleEffect::scatter_cells(const FieldVec4A* origin, const FieldVec4A* direction, s32 count, u8 bright)
{
    for (s32 i = 0; i < count; i++)
    {
        FieldDebrisCell* cell;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin), reinterpret_cast<LibClass174228**>(&cell),
                                      &index) != -1)
        {
            FieldLoader* scene = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);
            cell->ground = 10.0f + scene->nearest_ground_height(origin);
            cell->size = (field_random_spread(400) + 100) / 100.0f;
            FieldVec4A velocity = *direction;
            velocity.x = velocity.x * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.y = velocity.y * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.z = velocity.z * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
            cell->bright = bright ? true : false;
        }
    }
}

/** Grey debris thrown from hits that falls to the ground (vtable D_1565A0); g_field_class_1565a0 holds it. */
class FieldDebrisEffect : public FieldParticleEffect
{
public:
    /** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
    virtual ~FieldDebrisEffect();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldDebrisEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldDebrisEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
FieldDebrisEffect::~FieldDebrisEffect()
{
    if (g_field_class_1565a0 == this)
    {
        g_field_class_1565a0 = 0;
    }
}

/**
 * @brief Copy the extents, then the offset translation, rotation and scale, from another hit box.
 * @param source Hit box to copy from.
 */
void FieldHitBoxTransform::copy_offset_transform_state(const FieldHitBoxTransform* source)
{
    extents = source->extents;
    LibTransform::copy_offset_transform_state(source);
}

FieldBurstParticles::~FieldBurstParticles()
{
}

u32 FieldBurstParticleBatchView::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldBurstParticleBatchView::reset_cursor(FieldScaledImageModelView* model)
{
    cursor = 0;
}

float FieldBurstParticleBatchView::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

s32 burst_cells_changed(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldActorBurstEffect::~FieldActorBurstEffect()
{
}

/** @brief Create the grid for this object. */
void FieldActorBurstEffect::create_grid()
{
    FieldBurstParticles* grid = new (0) FieldBurstParticles;

    if (grid)
    {
        grid->resize(30, 1);
        particle_grid = grid;
    }
}

FieldTrailParticles::~FieldTrailParticles()
{
}

u32 FieldTrailParticlesView::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldTrailParticlesView::reset_cursor(FieldScaledImageModelView* model)
{
    cursor = 0;
}

float FieldTrailParticlesView::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

s32 trail_cells_changed(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}

/** @brief Create the grid for this object. */
void FieldPlayerTrailEffect::create_grid()
{
    FieldTrailParticles* grid = new (0) FieldTrailParticles;

    if (grid)
    {
        grid->resize(200, 2);
        particle_grid = grid;
    }
}

s32 func_00280AE0(void* object)
{
    return 4;
}

void FieldSharedCameraImageRef::reset_image()
{
    if (image != 0)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }

    users = 0;
}

FieldDustParticles::~FieldDustParticles()
{
}

u32 FieldDustParticlesView::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldDustParticlesView::reset_cursor(FieldScaledImageModelView* model)
{
    cursor = 0;
}

float FieldDustParticlesView::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

s32 dust_cells_changed(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldFallingDustEffect::create_grid()
{
    FieldDustParticles* grid = new (0) FieldDustParticles;

    if (grid)
    {
        grid->resize(400, 1);
        particle_grid = grid;
    }
}

/** @brief Create the grid for this object. */
void FieldSparkEffectBase::create_grid()
{
    FieldSparkParticles* grid = new (0) FieldSparkParticles;
    grid->resize(300, 1);
    particle_grid = grid;
}

/** @brief Do nothing. */
void FieldSparkEffectBase::emit_step()
{
}

FieldSmokeParticles::~FieldSmokeParticles()
{
}

u32 FieldSmokeParticlesView::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldSmokeParticlesView::reset_cursor(FieldScaledImageModelView* model)
{
    cursor = 0;
}

float FieldSmokeParticlesView::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

s32 smoke_cells_changed(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldSmokeEffect::create_grid()
{
    FieldSmokeParticles* grid = new (0) FieldSmokeParticles;
    grid->resize(500, 1);
    particle_grid = grid;
}

FieldDebrisParticles::~FieldDebrisParticles()
{
}

u32 FieldDebrisParticlesView::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldDebrisParticlesView::reset_cursor(FieldScaledImageModelView* model)
{
    cursor = 0;
}

float FieldDebrisParticlesView::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

s32 debris_cells_changed(void* object)
{
    return 1;
}

/** @brief Create the grid for this object. */
void FieldDebrisEffect::create_grid()
{
    FieldDebrisParticles* grid = new (0) FieldDebrisParticles;
    grid->resize(400, 2);
    particle_grid = grid;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedBurstParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldPrecipitationCell>(this, capacity, output, preserve_row_vector);
}

/** Frame binding view shared by the animated particle batches. */
struct FieldAnimatedParticleBatchView
{
    /**
     * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
     * @param header Frame header to bind.
     * @param records Frame records to bind.
     */
    void bind_burst_frames(const u8* header, s32 records);

    /**
     * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
     * @param header Frame header to bind.
     * @param records Frame records to bind.
     */
    void bind_smoke_frames(const u8* header, s32 records);

    /**
     * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
     * @param header Frame header to bind.
     * @param records Frame records to bind.
     */
    void bind_spark_frames(const u8* header, s32 records);

    u8 unk00[0x2C];
    const u8* frame_header;
    s32 frame_records;
    u8 skip_frame_playback;
};

/**
 * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedParticleBatchView::bind_burst_frames(const u8* header, s32 records)
{
    frame_header = header;
    frame_records = records;

    if (*frame_header == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedSmokeParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldPrecipitationCell>(this, capacity, output, preserve_row_vector);
}

/**
 * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedParticleBatchView::bind_smoke_frames(const u8* header, s32 records)
{
    frame_header = header;
    frame_records = records;

    if (*frame_header == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedSparkParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldPrecipitationCell>(this, capacity, output, preserve_row_vector);
}

/**
 * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedParticleBatchView::bind_spark_frames(const u8* header, s32 records)
{
    frame_header = header;
    frame_records = records;

    if (*frame_header == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

s32 burst_cell_value(void* object)
{
    return 0;
}

void FieldBurstParticleBatchView::finish_pass()
{
}

float FieldBurstParticleBatchView::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002826F0(void* object)
{
}

void FieldBurstParticleBatchView::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 FieldBurstParticleBatchView::func_00282750()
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

s32 FieldBurstParticleBatchView::func_00282790()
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

void FieldBurstParticleBatchView::func_00282820(float value)
{
}

float FieldBurstParticleBatchView::func_00282830()
{
    return 0.0f;
}

void func_00282840(void* object)
{
}

void func_00282850(void* object)
{
}

u8 FieldBurstParticleBatchView::func_00282860()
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

float FieldBurstParticleBatchView::func_002828A0()
{
    return 0.0f;
}

void burst_on_image_cleared(void* object)
{
}

s32 trail_cell_value(void* object)
{
    return 0;
}

void trail_finish_pass(FieldTrailParticleBatchView* object)
{

}

float trail_batch_bounds_padding(FieldTrailParticleBatchView* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002828F0(void* object)
{
}

void trail_ignore_frames(FieldTrailParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 func_00282950(FieldTrailParticleBatchView* object)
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

s32 func_00282990(FieldTrailParticleBatchView* object)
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

void func_00282A20(FieldTrailParticleBatchView* object, float value)
{

}

float func_00282A30(FieldTrailParticleBatchView* object)
{
    return 0.0f;
}

void func_00282A40(void* object)
{
}

void func_00282A50(void* object)
{
}

u8 func_00282A60(FieldTrailParticleBatchView* object)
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

float func_00282AA0(FieldTrailParticleBatchView* object)
{
    return 0.0f;
}

void trail_on_image_cleared(void* object)
{
}

s32 dust_cell_value(void* object)
{
    return 0;
}

void dust_finish_pass(FieldDustParticleBatchView* object)
{

}

float dust_batch_bounds_padding(FieldDustParticleBatchView* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_00282AF0(void* object)
{
}

void dust_ignore_frames(FieldDustParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 func_00282B50(FieldDustParticleBatchView* object)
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

s32 func_00282B90(FieldDustParticleBatchView* object)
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

void func_00282C20(FieldDustParticleBatchView* object, float value)
{

}

float func_00282C30(FieldDustParticleBatchView* object)
{
    return 0.0f;
}

void func_00282C40(void* object)
{
}

void func_00282C50(void* object)
{
}

u8 func_00282C60(FieldDustParticleBatchView* object)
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

float func_00282CA0(FieldDustParticleBatchView* object)
{
    return 0.0f;
}

void dust_on_image_cleared(void* object)
{
}

s32 smoke_cell_value(void* object)
{
    return 0;
}

void smoke_finish_pass(FieldSmokeParticleBatchView* object)
{

}

float smoke_batch_bounds_padding(FieldSmokeParticleBatchView* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_00282CF0(void* object)
{
}

void smoke_ignore_frames(FieldSmokeParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 func_00282D50(FieldSmokeParticleBatchView* object)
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

s32 func_00282D90(FieldSmokeParticleBatchView* object)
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

void func_00282E20(FieldSmokeParticleBatchView* object, float value)
{

}

float func_00282E30(FieldSmokeParticleBatchView* object)
{
    return 0.0f;
}

void func_00282E40(void* object)
{
}

void func_00282E50(void* object)
{
}

u8 func_00282E60(FieldSmokeParticleBatchView* object)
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

float func_00282EA0(FieldSmokeParticleBatchView* object)
{
    return 0.0f;
}

void smoke_on_image_cleared(void* object)
{
}

s32 debris_cell_value(void* object)
{
    return 0;
}

void debris_finish_pass(FieldDebrisParticleBatchView* object)
{

}

float debris_batch_bounds_padding(FieldDebrisParticleBatchView* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_00282EF0(void* object)
{
}

void debris_ignore_frames(FieldDebrisParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 func_00282F50(FieldDebrisParticleBatchView* object)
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

s32 func_00282F90(FieldDebrisParticleBatchView* object)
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

void func_00283020(FieldDebrisParticleBatchView* object, float value)
{

}

float func_00283030(FieldDebrisParticleBatchView* object)
{
    return 0.0f;
}

void func_00283040(void* object)
{
}

void func_00283050(void* object)
{
}

u8 func_00283060(FieldDebrisParticleBatchView* object)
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

float func_002830A0(FieldDebrisParticleBatchView* object)
{
    return 0.0f;
}

void debris_on_image_cleared(void* object)
{
}

s32 spark_cell_value(void* object)
{
    return 0;
}

void spark_finish_pass(FieldSparkParticleBatchView* object)
{

}

float spark_batch_bounds_padding(FieldSparkParticleBatchView* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002830F0(void* object)
{
}

void spark_ignore_frames(FieldSparkParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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

s32 func_00283150(FieldSparkParticleBatchView* object)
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

s32 func_00283190(FieldSparkParticleBatchView* object)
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

void func_00283220(FieldSparkParticleBatchView* object, float value)
{

}

float func_00283230(FieldSparkParticleBatchView* object)
{
    return 0.0f;
}

void func_00283240(void* object)
{
}

void func_00283250(void* object)
{
}

u8 func_00283260(FieldSparkParticleBatchView* object)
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

float func_002832A0(FieldSparkParticleBatchView* object)
{
    return 0.0f;
}

void spark_on_image_cleared(void* object)
{
}

FieldBurstParticleArray::FieldBurstParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldBurstParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldBurstParticle);
}

void* FieldBurstParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldBurstParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldBurstParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldBurstParticleArray::get_columns()
{
    return columns;
}

u32 FieldBurstParticleArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldBurstParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldBurstParticleArray::copy_settings(const FieldBurstParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

FieldTrailParticleArray::FieldTrailParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldTrailParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldTrailParticle);
}

void* FieldTrailParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldTrailParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldTrailParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldTrailParticleArray::get_columns()
{
    return columns;
}

u32 FieldTrailParticleArray::feature_mask()
{
    return 1;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldTrailParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldTrailParticleArray::copy_settings(const FieldTrailParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

FieldDustParticleArray::FieldDustParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldDustParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldDustParticle);
}

void* FieldDustParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldDustParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldDustParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldDustParticleArray::get_columns()
{
    return columns;
}

u32 FieldDustParticleArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldDustParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldDustParticleArray::copy_settings(const FieldDustParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

FieldSmokeParticleArray::FieldSmokeParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldSmokeParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldSmokeParticle);
}

void* FieldSmokeParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldSmokeParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldSmokeParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldSmokeParticleArray::get_columns()
{
    return columns;
}

u32 FieldSmokeParticleArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldSmokeParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldSmokeParticleArray::copy_settings(const FieldSmokeParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

FieldDebrisParticleArray::FieldDebrisParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldDebrisParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldDebrisParticle);
}

void* FieldDebrisParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldDebrisParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldDebrisParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldDebrisParticleArray::get_columns()
{
    return columns;
}

u32 FieldDebrisParticleArray::feature_mask()
{
    return 1;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldDebrisParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldDebrisParticleArray::copy_settings(const FieldDebrisParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

FieldSparkParticleArray::FieldSparkParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldSparkParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldSparkParticle);
}

void* FieldSparkParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldSparkParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldSparkParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldSparkParticleArray::get_columns()
{
    return columns;
}

u32 FieldSparkParticleArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldSparkParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldSparkParticleArray::copy_settings(const FieldSparkParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldSparkParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldSparkParticle>(this, rows, columns);
}

FieldSparkParticle::FieldSparkParticle()
{
    size = 1.0f;
    floor = 0;
}

FieldSparkParticle::~FieldSparkParticle()
{
}

FieldSparkParticleArray::~FieldSparkParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldDebrisParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldDebrisParticle>(this, rows, columns);
}

FieldDebrisParticle::FieldDebrisParticle()
{
    timer = resident_random_range(60, 120);
    bright = 0;
    ground = 0;
}

FieldDebrisParticle::~FieldDebrisParticle()
{
}

FieldDebrisParticleArray::~FieldDebrisParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldSmokeParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldSmokeParticle>(this, rows, columns);
}

FieldSmokeParticle::FieldSmokeParticle()
{
    size = 1.0f;
}

FieldSmokeParticle::~FieldSmokeParticle()
{
}

FieldSmokeParticleArray::~FieldSmokeParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldDustParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldDustParticle>(this, rows, columns);
}

FieldDustParticle::FieldDustParticle()
{
    floor = 0;
    size = 1.0f;
}

FieldDustParticle::~FieldDustParticle()
{
}

FieldDustParticleArray::~FieldDustParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldTrailParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldTrailParticle>(this, rows, columns);
}

FieldTrailParticle::FieldTrailParticle()
{
    timer = 64.0f;
    started = 1;
}

FieldTrailParticle::~FieldTrailParticle()
{
}

FieldTrailParticleArray::~FieldTrailParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldBurstParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldBurstParticle>(this, rows, columns);
}

FieldBurstParticle::FieldBurstParticle()
{
}

FieldBurstParticle::~FieldBurstParticle()
{
}

FieldBurstParticleArray::~FieldBurstParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float FieldBurstParticleArray::bounds_padding()
{
    return 1.0f;
}

float FieldTrailParticleArray::bounds_padding()
{
    return 1.0f;
}

float FieldDustParticleArray::bounds_padding()
{
    return 1.0f;
}

float FieldSmokeParticleArray::bounds_padding()
{
    return 1.0f;
}

float FieldDebrisParticleArray::bounds_padding()
{
    return 1.0f;
}

float FieldSparkParticleArray::bounds_padding()
{
    return 1.0f;
}

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
