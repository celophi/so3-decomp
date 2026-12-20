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
            g_field_context_ref->context->object_manager->find_object_by_id(owner_id, 0x10000));

        if (found != 0 && found->hit_sound_count > 0)
        {
            found->hit_sound_count--;
        }
    }

    delete this;
}

/**
 * @brief Get a cell's colour.
 * @param cell Cell to read.
 * @return The cell's colour.
 */
static inline FieldVec4A* field_particle_colour(FieldBurstParticle* cell)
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
s32 FieldBurstParticles::fill_batch(s32 capacity, void* output)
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

        FieldBurstParticle* cell = reinterpret_cast<FieldBurstParticle*>(cells + cursor * sizeof(FieldBurstParticle));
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
static inline void set_size(FieldBurstParticle* cell, float size)
{
    cell->size = size;
}

/**
 * @brief Set a particle cell's fade delay.
 * @param cell Cell to update.
 * @param delay New delay.
 */
static inline void set_delay(FieldBurstParticle* cell, float delay)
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
        FieldBurstParticle* cell = 0;
        s32 index = 0;
        FieldVec4A velocity;
        velocity.x = (float)field_random_spread(1200) - 600.0f;
        velocity.y = (float)field_random_spread(1200) - 600.0f;
        velocity.z = (float)field_random_spread(1200) - 600.0f;
        FieldVec4B position(velocity);
        position.w = 1.0f;
        lib_normalize4(&position.x);
        vu0_add_scaled_xyz(&position, &position, &centre, radius);

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) == -1)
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
void FieldActorBurstEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>(RESIDENT_ALIGN_RESOURCE(data)), 7);
    }
}

/**
 * @brief Move the live cells and emit two records each, a head ahead of the cell and its previous position; jitter
 *        the velocity while emitting, else count the cells down and retire them.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per cell.
 * @return Entries used.
 */
s32 FieldTrailParticles::fill_batch(s32 capacity, void* output)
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

        FieldTrailParticle* cell = reinterpret_cast<FieldTrailParticle*>(cells + cursor * sizeof(FieldTrailParticle));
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
        FieldTrailParticle* cell = 0;
        s32 index = 0;
        FieldVec4A position = emit_position;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibCommonGridCell**>(&cell), &index);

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
        FieldObject* focus = g_field_context_ref->context->player;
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
        lib_transform_vector(&matrix, &offset, &offset);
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
void FieldPlayerTrailEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(1);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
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
        reinterpret_cast<u32>(g_field_context_ref->context->camera->active_camera));
    tracker.follow(&g_field_context_ref->context->camera->focus.current_position);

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

/** @brief Drop one user and destroy the image object when none remain. */
void FieldSharedCameraImage::release_reference()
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

extern LibResidentUpdateList* g_lib_update_list;

/**
 * @brief Create the held object's image on first use, then count one more user.
 */
void FieldSharedCameraImage::acquire_image_reference()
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
            image->hit_volume = reinterpret_cast<ResidentHitBox*>(&hit_box);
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
                reinterpret_cast<u32>(g_field_context_ref->context->camera->active_camera));
            g_lib_update_list->append_node(image, -1);
        }
    }

    users++;
}

/** @brief Release the image object and clear the held-object pointer if it refers to this object. */
FieldSharedCameraImage::~FieldSharedCameraImage()
{
    if (image)
    {
        lib_object_detach_owner(image);
        image->destroy();
        image = 0;
    }

    if (g_shared_camera_image == this)
    {
        g_shared_camera_image = 0;
    }
}

/** @brief Detach and destroy the image object, then clear the pointer. */
void FieldSharedCameraImage::release_held_object()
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

/**
 * @brief Point at a particle cell's colour.
 * @param cell Cell to read.
 * @return The cell's colour.
 */
static inline FieldVec4A* field_particle_colour(FieldSmokeParticle* cell)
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
s32 FieldDustParticles::fill_batch(s32 capacity, void* output)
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

        FieldDustParticle* cell = reinterpret_cast<FieldDustParticle*>(cells + cursor * sizeof(FieldDustParticle));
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
        LibCommonGridCell* cell;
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
void FieldFallingDustEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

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
static inline void set_spark_size(FieldSparkParticle* cell, float size)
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

    FieldSparkParticle* cell;
    s32 index = 0;

    for (s32 i = 0; i < count; i++)
    {
        cell = 0;
        FieldVec4A point = origin;
        point.x += 2.0f * resident_random_range(-8, 8);
        point.z += 2.0f * resident_random_range(-8, 8);

        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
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
s32 FieldSmokeParticles::fill_batch(s32 capacity, void* output)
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

        FieldSmokeParticle* cell = reinterpret_cast<FieldSmokeParticle*>(cells + cursor * sizeof(FieldSmokeParticle));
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

/**
 * @brief Do nothing in place of writing the batch's second stream.
 */
void FieldSmokeParticleBatch::skip_second_stream()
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
        FieldSmokeParticle* cell;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin),
                                      reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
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
void FieldSmokeEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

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

/**
 * @brief Get a debris cell's position.
 * @param cell Cell to read.
 * @return The cell's position.
 */
static inline FieldVec4B* field_debris_position(FieldDebrisParticle* cell)
{
    return &cell->position;
}

/**
 * @brief Get the ground height a debris cell is retired at.
 * @param cell Cell to read.
 * @return The ground height.
 */
static inline float field_debris_ground(const FieldDebrisParticle* cell)
{
    return cell->ground;
}

/**
 * @brief Get whether a debris cell takes the brighter range of greys.
 * @param cell Cell to read.
 * @return Non-zero for the bright range.
 */
static inline s8 field_debris_bright(const FieldDebrisParticle* cell)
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
s32 FieldDebrisParticles::fill_batch(s32 capacity, void* output)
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

        FieldDebrisParticle* cell = reinterpret_cast<FieldDebrisParticle*>(cells + cursor * sizeof(FieldDebrisParticle));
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
        FieldDebrisParticle* cell;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin), reinterpret_cast<LibCommonGridCell**>(&cell),
                                      &index) != -1)
        {
            FieldLoader* scene = g_field_context_ref->context->loader;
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
void FieldDebrisEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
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

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldBurstParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldBurstParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldBurstParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldBurstParticleBatch::cells_changed()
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

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldTrailParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldTrailParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldTrailParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldTrailParticleBatch::cells_changed()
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

/**
 * @brief Report this image's default list kind.
 * @return Always 4.
 */
s32 FieldSharedCameraImage::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the image object and clear the user count. */
void FieldSharedCameraImage::reset_image()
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

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldDustParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldDustParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldDustParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldDustParticleBatch::cells_changed()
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

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldSmokeParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldSmokeParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldSmokeParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldSmokeParticleBatch::cells_changed()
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

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldDebrisParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldDebrisParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldDebrisParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldDebrisParticleBatch::cells_changed()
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

/**
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedBurstParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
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
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedSmokeParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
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
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedSparkParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldBurstParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldBurstParticleBatch::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldBurstParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldBurstParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header.
 * @param records Frame records.
 */
void FieldBurstParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldBurstParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldBurstParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldBurstParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldBurstParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldBurstParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldBurstParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldBurstParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldBurstParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldBurstParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldBurstParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldBurstParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldBurstParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldBurstParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldBurstParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldBurstParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldBurstParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldBurstParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldBurstParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldBurstParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldBurstParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                     const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                     const FieldVector4* axis_radii, const FieldVector4* angle_step,
                                                     const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldBurstParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldBurstParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldBurstParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldBurstParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldBurstParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldBurstParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldBurstParticleBatch::on_image_cleared()
{
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldTrailParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldTrailParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldTrailParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldTrailParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldTrailParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldTrailParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldTrailParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldTrailParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldTrailParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldTrailParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldTrailParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldTrailParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldTrailParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldTrailParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldTrailParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldTrailParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldTrailParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldTrailParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldTrailParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldTrailParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldTrailParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldTrailParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldTrailParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldTrailParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldTrailParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                     const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                     const FieldVector4* axis_radii, const FieldVector4* angle_step,
                                                     const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldTrailParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldTrailParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldTrailParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldTrailParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldTrailParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldTrailParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldTrailParticleBatch::on_image_cleared()
{
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldDustParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldDustParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldDustParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldDustParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldDustParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldDustParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldDustParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldDustParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldDustParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldDustParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldDustParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldDustParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldDustParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldDustParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldDustParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldDustParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldDustParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldDustParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldDustParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldDustParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldDustParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldDustParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldDustParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldDustParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldDustParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                    const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                    const FieldVector4* axis_radii, const FieldVector4* angle_step,
                                                    const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldDustParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldDustParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldDustParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldDustParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldDustParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldDustParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldDustParticleBatch::on_image_cleared()
{
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldSmokeParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldSmokeParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldSmokeParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldSmokeParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldSmokeParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldSmokeParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldSmokeParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldSmokeParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldSmokeParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldSmokeParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldSmokeParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldSmokeParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldSmokeParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldSmokeParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldSmokeParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldSmokeParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldSmokeParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldSmokeParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldSmokeParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldSmokeParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldSmokeParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldSmokeParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldSmokeParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldSmokeParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldSmokeParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                     const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                     const FieldVector4* axis_radii, const FieldVector4* angle_step,
                                                     const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldSmokeParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldSmokeParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldSmokeParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldSmokeParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldSmokeParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldSmokeParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldSmokeParticleBatch::on_image_cleared()
{
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldDebrisParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldDebrisParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldDebrisParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldDebrisParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldDebrisParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldDebrisParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldDebrisParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldDebrisParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldDebrisParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldDebrisParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldDebrisParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldDebrisParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldDebrisParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldDebrisParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldDebrisParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldDebrisParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldDebrisParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldDebrisParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldDebrisParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldDebrisParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldDebrisParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldDebrisParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldDebrisParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldDebrisParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldDebrisParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                      const FieldVector4* position_step,
                                                      const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                                      const FieldVector4* angle_step, const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldDebrisParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldDebrisParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldDebrisParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldDebrisParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldDebrisParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldDebrisParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldDebrisParticleBatch::on_image_cleared()
{
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldSparkParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldSparkParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldSparkParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldSparkParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldSparkParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldSparkParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldSparkParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldSparkParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldSparkParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldSparkParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldSparkParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldSparkParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldSparkParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldSparkParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldSparkParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldSparkParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldSparkParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldSparkParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldSparkParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldSparkParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldSparkParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldSparkParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldSparkParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldSparkParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldSparkParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                     const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                     const FieldVector4* axis_radii, const FieldVector4* angle_step,
                                                     const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldSparkParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldSparkParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldSparkParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldSparkParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldSparkParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldSparkParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldSparkParticleBatch::on_image_cleared()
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
