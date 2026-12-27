// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name_2[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name_2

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
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_particle_water_drop_h_name_2[];
extern const char g_block_effect_h_name_6[];
extern const char g_block_effect_h_name_7[];
extern const char g_block_effect_h_name_4[];
extern const char g_block_effect_h_name_5[];
extern const char g_particle_water_drop_h_name[];
extern const char g_block_effect_h_name_3[];
extern const char g_block_effect_h_name_2[];
extern const char g_block_effect_h_name[];
extern const char g_block_effect_cpp_name[];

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
 * @brief Move the live cells, copy them into an output batch, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldBurstParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldBurstParticle* cell = &cells[cursor];
        // TODO: Nothing reads this copy, but the target keeps it and its stack slot.
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
        field_copy_vector(&record->size, FieldVec4B(0.0f, cell->size, cell->size, 0.0f));
        vu0_extend_bounds_vf1();
        record++;
        float delay = cell->delay;
        delay -= 60.0f * g_frame_seconds;
        cell->delay = delay;

        if (delay <= 0.0f)
        {
            cell->get_color().w -= 8.0f * (60.0f * g_frame_seconds);

            if (cell->get_color().w <= 0.0f)
            {
                live_cells->clear_bit(cursor);
            }
        }

        cursor++;
        processed += columns;
    }

    return processed;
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

/**
 * @brief Set a particle cell's size.
 * @param cell Cell to update.
 * @param size New size.
 */
static inline void set_size(FieldBurstParticle* cell, float size)
{
    cell->size = size;
}

/** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
void FieldActorBurstEffect::emit_step()
{
    for (s32 i = 0; i < pending_cells; i++)
    {
        FieldBurstParticle* cell = 0;
        LibSpriteMotion* motion = 0;
        FieldVec4A velocity;
        velocity.x = (float)field_random_spread(1200) - 600.0f;
        velocity.y = (float)field_random_spread(1200) - 600.0f;
        velocity.z = (float)field_random_spread(1200) - 600.0f;
        FieldVec4B position(velocity);
        position.w = 1.0f;
        lib_normalize4(&position.x);
        vu0_add_scaled_xyz(&position, &position, &centre, radius);

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibParticleCell**>(&cell), &motion) == -1)
        {
            continue;
        }

        cell->velocity.set(velocity);
        cell->color.set(&FieldVec4A(144.0f, 192.0f, 255.0f, resident_random_range(0x40, 0x80)));
        set_size(cell, 0.1f * resident_random_range(5, 20));
        set_delay(cell, 20.0f);
    }

    pending_cells = 0;

    if (!has_set_bits())
    {
        release();
    }
}

/** @brief Update the base, then place the target at this object's position. */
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
s32 FieldTrailParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldTrailParticle* cell = &cells[cursor];
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        FieldVec4B head;
        head = *position + *velocity * g_frame_seconds * 4.0f;
        record->position.set(head);
        vu0_load_vf1(&record->position);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
        field_copy_vector(&record->size, FieldVec4B(4.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        record++;
        record->position.set(previous);
        field_copy_vector(&record->color, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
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
                live_cells->clear_bit(cursor);
            }

            alpha = 2.0f * timer;
        }

        cell->color.w = alpha;
        cursor++;
        processed += columns;
    }

    return processed;
}

/** @brief Emit a trail cell near the effect until its timer runs out, then finish once empty. */
void FieldPlayerTrailEffect::emit_step()
{
    if (emit_time > 0.0f)
    {
        FieldTrailParticle* cell = 0;
        LibSpriteMotion* motion = 0;
        FieldVec4A position = emit_position;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        cell = 0;
        image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibParticleCell**>(&cell), &motion);

        emit_time -= 60.0f * g_frame_seconds;

        if (emit_time <= 0.0f)
        {
            static_cast<FieldTrailParticles*>(particle_grid)->fading = 1;
        }

        cell->velocity.set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        cell->color = FieldVec4A(255.0f, 255.0f, 255.0f, 128.0f);
        cell->timer = 64.0f;
        cell->started = 1;
    }
    else if (!has_set_bits())
    {
        release();
    }
}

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

/** Partial view of the shared camera image, with the two drift values follow_camera randomises. */
struct FieldDriftImage
{
    u8 unk00[0x50];
    u8 transform_dirty;
    u8 unk51[0x1CF];
    float drift_x;
    float drift_y;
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
            image = new (386, g_block_effect_cpp_name) ResidentImageObject;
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
 * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, let them fall with a random sideways
 *        jitter and retire cells that drop below their floor.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldDustParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldDustParticle* cell = &cells[cursor];
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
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
            live_cells->clear_bit(cursor);
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}

/**
 * @brief Claim up to count dust cells at a position and give each a random grey colour, the floor height and a random
 * size.
 * @param position Position of the cells.
 * @param count Cells to claim.
 * @param floor Height below which the cells are dropped.
 */
void FieldParticleEffect::claim_grey_cells(const LibVector4* position, s32 count, float floor)
{
    for (s32 i = 0; i < count; i++)
    {
        FieldDustParticle* cell;
        LibSpriteMotion* motion = 0;

        if (image_model->claim_cell(position, reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            float shade = resident_random_range(0x80, 0xFF);
            cell->color = FieldVec4A(shade, shade, shade, 24.0f);
            cell->floor = floor;
            cell->size = random_hundredths(50, 100);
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
    if (g_falling_dust_effect == this)
    {
        g_falling_dust_effect = 0;
    }
}

/** @brief Run the FieldSparkEffectBase update. */
void FieldSparkEffect::update()
{
    FieldSparkEffectBase::update();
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
    LibSpriteMotion* motion = 0;

    for (s32 i = 0; i < count; i++)
    {
        cell = 0;
        FieldVec4A point = origin;
        point.x += 2.0f * resident_random_range(-8, 8);
        point.z += 2.0f * resident_random_range(-8, 8);

        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&point), reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            float frame_seconds = 1.0f / 60.0f;
            LibSpriteMotion& sprite = cell->get_sprite();
            LibSpritePlayback* frame = &sprite.playback;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            LibSpriteFrame* records = image_model->image ? image_model->image->frames : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;
            float red = resident_random_range(0x80, 0xFF);
            float alpha = resident_random_range(0x40, 0x80);
            cell->color.set(&FieldVec4A(red, 255.0f, 255.0f, alpha));
            set_spark_size(cell, random_hundredths(30, 200));
            point.x = resident_random_range(-100, 100);
            point.y = -((98.0665f + 12.0f * length) - field_random_spread(200));
            point.z = resident_random_range(-100, 100);
            cell->velocity.set(point);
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
s32 FieldSmokeParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldSmokeParticle* cell = &cells[cursor];
        record->position.set(cell->position);
        vu0_load_vf1(&record->position);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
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
        cell->get_color().w -= 40.0f * g_frame_seconds;

        if (cell->get_color().w <= 0.0f)
        {
            live_cells->clear_bit(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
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
        LibSpriteMotion* motion = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin),
                                      reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            float shade = field_random() % 64 + 64;
            float alpha = field_random() % 48 + 64;
            cell->color.set(&FieldVec4A(shade, shade, shade, alpha));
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
void FieldFootstepDustEffect::setup_model(LibImageModel* target)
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
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/** @brief Clear g_smoke_effect if it refers to this object, then destroy the object. */
FieldSmokeEffect::~FieldSmokeEffect()
{
    if (g_smoke_effect == this)
    {
        g_smoke_effect = 0;
    }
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

/**
 * @brief Get a debris cell's position.
 * @param cell Cell to read.
 * @return The cell's position.
 */
static inline FieldVec4B* field_debris_position(FieldDebrisParticle* cell)
{
    return &cell->position;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
/**
 * @brief Emit each live debris cell as a head and a tail record, grow the vf26/vf27 bounds, move it under gravity
 *        with a new random grey, and retire it when its timer runs out or it falls below its ground height.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per cell.
 * @return Entries used.
 */
s32 FieldDebrisParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldDebrisParticle* cell = &cells[cursor];
        record[0].position.set(cell->position);
        vu0_load_vf1(&record[0].position);
        FieldVec4A* color = &cell->color;
        record[0].color.set(*color);
        field_copy_vector(&record[0].size, FieldVec4B(cell->size, 0.0f, 0.0f, 0.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* velocity = &cell->velocity;
        record[1].position = record[0].position - *velocity * g_frame_seconds * 2.0f;
        FieldVec4A* tail_color = &cell->color;
        record[1].color.set(*tail_color);
        record[1].color.w = 0.0f;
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

        cell->color.set(&FieldVec4A(shade, shade, shade, 128.0f));
        float timer = cell->timer - 60.0f * g_frame_seconds;

        if (timer <= 0.0f || record->position.y > field_debris_ground(cell))
        {
            live_cells->clear_bit(cursor);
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
        LibSpriteMotion* motion = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(origin), reinterpret_cast<LibParticleCell**>(&cell),
                                      &motion) != -1)
        {
            FieldLoader* scene = g_field_context_ref->context->loader;
            cell->ground = 10.0f + scene->nearest_ground_height(origin);
            cell->size = (field_random_spread(400) + 100) / 100.0f;
            FieldVec4A velocity = *direction;
            velocity.x = velocity.x * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.y = velocity.y * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            velocity.z = velocity.z * (field_random_spread(350) + 50) + (field_random_spread(100) - 50);
            cell->velocity.set(velocity);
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

/** @brief Clear g_debris_effect if it refers to this object, then destroy the object. */
FieldDebrisEffect::~FieldDebrisEffect()
{
    if (g_debris_effect == this)
    {
        g_debris_effect = 0;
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

/** @brief Destroy the object. */
FieldActorBurstEffect::~FieldActorBurstEffect()
{
}

/** @brief Create the grid for this object. */
void FieldActorBurstEffect::create_grid()
{
    FieldBurstParticles* grid = new (388, g_block_effect_h_name) FieldBurstParticles;

    if (grid)
    {
        grid->resize(30, 1);
        particle_grid = grid;
    }
}

FieldTrailParticles::~FieldTrailParticles()
{
}

/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}

/** @brief Create the grid for this object. */
void FieldPlayerTrailEffect::create_grid()
{
    FieldTrailParticles* grid = new (322, g_block_effect_h_name_2) FieldTrailParticles;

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

/** @brief Create the grid for this object. */
void FieldFallingDustEffect::create_grid()
{
    FieldDustParticles* grid = new (216, g_block_effect_h_name_3) FieldDustParticles;

    if (grid)
    {
        grid->resize(400, 1);
        particle_grid = grid;
    }
}

/** @brief Create the grid for this object, reporting an error when there is no room for it. */
void FieldSparkEffectBase::create_grid()
{
    FieldSparkParticles* grid = new (66, g_particle_water_drop_h_name_2) FieldSparkParticles;

    if (grid == 0)
    {
        debug_report_error(69, g_particle_water_drop_h_name, 0xA11C, 0, 0, 0, 0);
        return;
    }

    grid->resize(500, 1);
    particle_grid = grid;
}

/** @brief Do nothing. */
void FieldSparkEffectBase::emit_step()
{
}

FieldSmokeParticles::~FieldSmokeParticles()
{
}

/** @brief Create the grid for this object, reporting an error when there is no room for it. */

void FieldSmokeEffect::create_grid()
{
    FieldSmokeParticles* grid = new (135, g_block_effect_h_name_5) FieldSmokeParticles;

    if (grid == 0)
    {
        debug_report_error(138, g_block_effect_h_name_4, 0xA116, 0, 0, 0, 0);
        return;
    }

    grid->resize(500, 1);
    particle_grid = grid;
}

FieldDebrisParticles::~FieldDebrisParticles()
{
}

/** @brief Create the grid for this object, reporting an error when there is no room for it. */

void FieldDebrisEffect::create_grid()
{
    FieldDebrisParticles* grid = new (73, g_block_effect_h_name_7) FieldDebrisParticles;

    if (grid == 0)
    {
        debug_report_error(76, g_block_effect_h_name_6, 0xA115, 0, 0, 0, 0);
        return;
    }

    grid->resize(400, 2);
    particle_grid = grid;
}
