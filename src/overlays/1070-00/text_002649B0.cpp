#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"

/**
 * @brief Give the light back its saved look-at target and destroy the follow transform.
 * @param actor Actor holding the follow transform.
 */
static inline void field_release_attached_transform(FieldLightActor* actor)
{
    if (actor->follow_transform)
    {
        if (actor->bound_node)
        {
            static_cast<LibLight*>(actor->bound_node)->look_at_target = actor->saved_look_at_target;
        }

        if (actor->follow_transform)
        {
            actor->follow_transform->destroy();
            actor->follow_transform = 0;
        }

        actor->saved_look_at_target = 0;
    }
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

extern void* __vt__7LibLink;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_1708B0[];

void func_4DC5C0(void);

extern FieldContextRef* D_001B64B0;

void func_00209330(void* object);

void func_002093C0(void* context, u32 value);

void func_00207050(void* object);

void func_00208F60(void* context, u32 value, u32 flags);

void func_00208FC0(void* context, u32 first, u32 second);

void func_0020A000(void* context, u32 first, u32 second);

void func_00205840(void* context, u32 value, u32 flags);

/** Partial callback interface with a method at offset 0x20. */
class FieldCallbackDispatch20
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void callback(void* value);
};

/** Partial receiver callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

/** Partial receiver with a word cursor at offset 0x540. */
struct FieldWordCursor540
{
    u8 unk00[0x540];
    u32* cursor;
};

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

#pragma push
#pragma inline_depth(6)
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
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00264EF0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00265470);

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
            reinterpret_cast<FieldVec4A&>(cell->color) = FieldVec4A(shade, shade, shade, 24.0f);
            static_cast<LibGridFadingCell*>(cell)->unk60 = strength;
            static_cast<LibGridFadingCell*>(cell)->unk64 = 0.01f * resident_random_range(50, 100);
        }
    }
}

void func_00265B90(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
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

void func_00265D00(void* object)
{
    func_0026F6A0(object);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", fill_batch__19FieldSmokeParticlesFiPv);

void func_002662C0(void* object)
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

void func_002668D0(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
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

void func_00267340(FieldFlagAt20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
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

void func_00267470(void* destination, const void* source)
{
    *(unsigned __int128*)((u8*)destination + 0x210) =
        *(const unsigned __int128*)((const u8*)source + 0x210);
    func_4DC5C0();
}

FieldBurstParticles::~FieldBurstParticles()
{
}

s32 func_00267510(void* object)
{
    return 3;
}

void func_00267520(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267530(void* object)
{
    return 2500.0f;
}

s32 func_00267550(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267560);

/** @brief Destroy the object. */
FieldActorBurstEffect::~FieldActorBurstEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267690);

FieldTrailParticles::~FieldTrailParticles()
{
}

s32 func_002677E0(void* object)
{
    return 3;
}

void func_002677F0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267800(void* object)
{
    return 2500.0f;
}

s32 func_00267820(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267830);

/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002678F0);

s32 func_002679D0(void* object)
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

s32 func_00267AB0(void* object)
{
    return 3;
}

void func_00267AC0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267AD0(void* object)
{
    return 2500.0f;
}

s32 func_00267AF0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267B60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267D90);

void func_00267DF0(void* object)
{
}

FieldSmokeParticles::~FieldSmokeParticles()
{
}

s32 func_00267E80(void* object)
{
    return 3;
}

void func_00267E90(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00267EA0(void* object)
{
    return 2500.0f;
}

s32 func_00267EC0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00267FA0);

FieldDebrisParticles::~FieldDebrisParticles()
{
}

s32 func_00268110(void* object)
{
    return 3;
}

void func_00268120(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00268130(void* object)
{
    return 2500.0f;
}

s32 func_00268150(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00268160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002681C0);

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

void func_002688F0(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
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
void FieldAnimatedSmokeParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldPrecipitationCell>(this, capacity, output, preserve_row_vector);
}

void func_00268F70(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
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
void FieldAnimatedSparkParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldPrecipitationCell>(this, capacity, output, preserve_row_vector);
}

void func_002695F0(FieldSourceFlag34* object, const u8* source, u32 value)
{
    object->source = source;
    object->unk30 = value;

    if (*object->source == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_00269630(void* object)
{
    return 0;
}

void func_00269640(void* object)
{
}

float func_00269650(void* object)
{
    return 100.0f;
}

void func_00269660(void* object)
{
}

void func_00269670(void* object)
{
}

void func_00269680(void* object)
{
}

void func_00269690(void* object)
{
}

void func_002696A0(void* object)
{
}

void func_002696B0(void* object)
{
}

s32 func_002696C0(void* object)
{
    return 0;
}

void func_002696D0(void* object)
{
}

void func_002696E0(void* object)
{
}

void func_002696F0(void* object)
{
}

s32 func_00269700(void* object)
{
    return 0;
}

void func_00269710(void* object)
{
}

void func_00269720(void* object)
{
}

void func_00269730(void* object)
{
}

void func_00269740(void* object)
{
}

void func_00269750(void* object)
{
}

s32 func_00269760(void* object)
{
    return 0;
}

void func_00269770(void* object)
{
}

s32 func_00269780(void* object)
{
    return 0;
}

void func_00269790(void* object)
{
}

float func_002697A0(void* object)
{
    return 0.0f;
}

void func_002697B0(void* object)
{
}

void func_002697C0(void* object)
{
}

s32 func_002697D0(void* object)
{
    return 0;
}

void func_002697E0(void* object)
{
}

s32 func_002697F0(void* object)
{
    return 0;
}

void func_00269800(void* object)
{
}

float func_00269810(void* object)
{
    return 0.0f;
}

void func_00269820(void* object)
{
}

s32 func_00269830(void* object)
{
    return 0;
}

void func_00269840(void* object)
{
}

float func_00269850(void* object)
{
    return 100.0f;
}

void func_00269860(void* object)
{
}

void func_00269870(void* object)
{
}

void func_00269880(void* object)
{
}

void func_00269890(void* object)
{
}

void func_002698A0(void* object)
{
}

void func_002698B0(void* object)
{
}

s32 func_002698C0(void* object)
{
    return 0;
}

void func_002698D0(void* object)
{
}

void func_002698E0(void* object)
{
}

void func_002698F0(void* object)
{
}

s32 func_00269900(void* object)
{
    return 0;
}

void func_00269910(void* object)
{
}

void func_00269920(void* object)
{
}

void func_00269930(void* object)
{
}

void func_00269940(void* object)
{
}

void func_00269950(void* object)
{
}

s32 func_00269960(void* object)
{
    return 0;
}

void func_00269970(void* object)
{
}

s32 func_00269980(void* object)
{
    return 0;
}

void func_00269990(void* object)
{
}

float func_002699A0(void* object)
{
    return 0.0f;
}

void func_002699B0(void* object)
{
}

void func_002699C0(void* object)
{
}

s32 func_002699D0(void* object)
{
    return 0;
}

void func_002699E0(void* object)
{
}

s32 func_002699F0(void* object)
{
    return 0;
}

void func_00269A00(void* object)
{
}

float func_00269A10(void* object)
{
    return 0.0f;
}

void func_00269A20(void* object)
{
}

s32 func_00269A30(void* object)
{
    return 0;
}

void func_00269A40(void* object)
{
}

float func_00269A50(void* object)
{
    return 100.0f;
}

void func_00269A60(void* object)
{
}

void func_00269A70(void* object)
{
}

void func_00269A80(void* object)
{
}

void func_00269A90(void* object)
{
}

void func_00269AA0(void* object)
{
}

void func_00269AB0(void* object)
{
}

s32 func_00269AC0(void* object)
{
    return 0;
}

void func_00269AD0(void* object)
{
}

void func_00269AE0(void* object)
{
}

void func_00269AF0(void* object)
{
}

s32 func_00269B00(void* object)
{
    return 0;
}

void func_00269B10(void* object)
{
}

void func_00269B20(void* object)
{
}

void func_00269B30(void* object)
{
}

void func_00269B40(void* object)
{
}

void func_00269B50(void* object)
{
}

s32 func_00269B60(void* object)
{
    return 0;
}

void func_00269B70(void* object)
{
}

s32 func_00269B80(void* object)
{
    return 0;
}

void func_00269B90(void* object)
{
}

float func_00269BA0(void* object)
{
    return 0.0f;
}

void func_00269BB0(void* object)
{
}

void func_00269BC0(void* object)
{
}

s32 func_00269BD0(void* object)
{
    return 0;
}

void func_00269BE0(void* object)
{
}

s32 func_00269BF0(void* object)
{
    return 0;
}

void func_00269C00(void* object)
{
}

float func_00269C10(void* object)
{
    return 0.0f;
}

void func_00269C20(void* object)
{
}

s32 func_00269C30(void* object)
{
    return 0;
}

void func_00269C40(void* object)
{
}

float func_00269C50(void* object)
{
    return 100.0f;
}

void func_00269C60(void* object)
{
}

void func_00269C70(void* object)
{
}

void func_00269C80(void* object)
{
}

void func_00269C90(void* object)
{
}

void func_00269CA0(void* object)
{
}

void func_00269CB0(void* object)
{
}

s32 func_00269CC0(void* object)
{
    return 0;
}

void func_00269CD0(void* object)
{
}

void func_00269CE0(void* object)
{
}

void func_00269CF0(void* object)
{
}

s32 func_00269D00(void* object)
{
    return 0;
}

void func_00269D10(void* object)
{
}

void func_00269D20(void* object)
{
}

void func_00269D30(void* object)
{
}

void func_00269D40(void* object)
{
}

void func_00269D50(void* object)
{
}

s32 func_00269D60(void* object)
{
    return 0;
}

void func_00269D70(void* object)
{
}

s32 func_00269D80(void* object)
{
    return 0;
}

void func_00269D90(void* object)
{
}

float func_00269DA0(void* object)
{
    return 0.0f;
}

void func_00269DB0(void* object)
{
}

void func_00269DC0(void* object)
{
}

s32 func_00269DD0(void* object)
{
    return 0;
}

void func_00269DE0(void* object)
{
}

s32 func_00269DF0(void* object)
{
    return 0;
}

void func_00269E00(void* object)
{
}

float func_00269E10(void* object)
{
    return 0.0f;
}

void func_00269E20(void* object)
{
}

s32 func_00269E30(void* object)
{
    return 0;
}

void func_00269E40(void* object)
{
}

float func_00269E50(void* object)
{
    return 100.0f;
}

void func_00269E60(void* object)
{
}

void func_00269E70(void* object)
{
}

void func_00269E80(void* object)
{
}

void func_00269E90(void* object)
{
}

void func_00269EA0(void* object)
{
}

void func_00269EB0(void* object)
{
}

s32 func_00269EC0(void* object)
{
    return 0;
}

void func_00269ED0(void* object)
{
}

void func_00269EE0(void* object)
{
}

void func_00269EF0(void* object)
{
}

s32 func_00269F00(void* object)
{
    return 0;
}

void func_00269F10(void* object)
{
}

void func_00269F20(void* object)
{
}

void func_00269F30(void* object)
{
}

void func_00269F40(void* object)
{
}

void func_00269F50(void* object)
{
}

s32 func_00269F60(void* object)
{
    return 0;
}

void func_00269F70(void* object)
{
}

s32 func_00269F80(void* object)
{
    return 0;
}

void func_00269F90(void* object)
{
}

float func_00269FA0(void* object)
{
    return 0.0f;
}

void func_00269FB0(void* object)
{
}

void func_00269FC0(void* object)
{
}

s32 func_00269FD0(void* object)
{
    return 0;
}

void func_00269FE0(void* object)
{
}

s32 func_00269FF0(void* object)
{
    return 0;
}

void func_0026A000(void* object)
{
}

float func_0026A010(void* object)
{
    return 0.0f;
}

void func_0026A020(void* object)
{
}

s32 func_0026A030(void* object)
{
    return 0;
}

void func_0026A040(void* object)
{
}

float func_0026A050(void* object)
{
    return 100.0f;
}

void func_0026A060(void* object)
{
}

void func_0026A070(void* object)
{
}

void func_0026A080(void* object)
{
}

void func_0026A090(void* object)
{
}

void func_0026A0A0(void* object)
{
}

void func_0026A0B0(void* object)
{
}

s32 func_0026A0C0(void* object)
{
    return 0;
}

void func_0026A0D0(void* object)
{
}

void func_0026A0E0(void* object)
{
}

void func_0026A0F0(void* object)
{
}

s32 func_0026A100(void* object)
{
    return 0;
}

void func_0026A110(void* object)
{
}

void func_0026A120(void* object)
{
}

void func_0026A130(void* object)
{
}

void func_0026A140(void* object)
{
}

void func_0026A150(void* object)
{
}

s32 func_0026A160(void* object)
{
    return 0;
}

void func_0026A170(void* object)
{
}

s32 func_0026A180(void* object)
{
    return 0;
}

void func_0026A190(void* object)
{
}

float func_0026A1A0(void* object)
{
    return 0.0f;
}

void func_0026A1B0(void* object)
{
}

void func_0026A1C0(void* object)
{
}

s32 func_0026A1D0(void* object)
{
    return 0;
}

void func_0026A1E0(void* object)
{
}

s32 func_0026A1F0(void* object)
{
    return 0;
}

void func_0026A200(void* object)
{
}

float func_0026A210(void* object)
{
    return 0.0f;
}

void func_0026A220(void* object)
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

void* func_0026A290(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A2A0(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A2C0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A2D0(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A2E0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A2F0(void* object)
{
    return 32;
}

s32 func_0026A300(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

/**
 * @brief Copy two words to the receiver, then pass them to its callback.
 * @param object Receiver with words at offsets 0x0C and 0x10.
 * @param source Source of the words to copy.
 */
void func_0026A310(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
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

void* func_0026A3B0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 5 << 4));
}

FieldTableEntry40* func_0026A3D0(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A3F0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A400(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A410(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A420(void* object)
{
    return 1;
}

s32 func_0026A430(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A440(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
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

void* func_0026A4E0(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 7 << 4));
}

FieldTableEntry40* func_0026A500(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A520(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A530(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A540(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A550(void* object)
{
    return 32;
}

s32 func_0026A560(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A570(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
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

void* func_0026A610(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A620(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A640(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A650(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A660(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A670(void* object)
{
    return 32;
}

s32 func_0026A680(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A690(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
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

void* func_0026A730(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index * 3 << 5));
}

FieldTableEntry40* func_0026A750(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A770(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A780(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A790(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A7A0(void* object)
{
    return 1;
}

s32 func_0026A7B0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A7C0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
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

void* func_0026A860(const void* object, u32 index)
{
    const u32* table = (const u32*)((const u8*)object + 0x14);
    return (void*)(*table + (index << 7));
}

FieldTableEntry40* func_0026A870(const FieldIndexedRows40* object, s32 index, s32 entry_index)
{
    return &object->table[index * (object->unk10 - 1) + entry_index];
}

u32 func_0026A890(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_0026A8A0(const void* object)
{
    return *(const u32*)((const u8*)object + 0xC);
}

u32 func_0026A8B0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_0026A8C0(void* object)
{
    return 32;
}

s32 func_0026A8D0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_0026A8E0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026A920);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B030);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026B780);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026BE80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026C5A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026CCD0);

void* func_0026D230(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_1708B0;
    return receiver;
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

float func_0026D3D0(void* object)
{
    return 1.0f;
}

float func_0026D3E0(void* object)
{
    return 1.0f;
}

float func_0026D3F0(void* object)
{
    return 1.0f;
}

float func_0026D400(void* object)
{
    return 1.0f;
}

float func_0026D410(void* object)
{
    return 1.0f;
}

float func_0026D420(void* object)
{
    return 1.0f;
}

/**
 * @brief Advance the receiver's word cursor and pass two values to the helper.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D430(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_00208FC0(D_001B64B0->context->unk58, first, second);
    return 1;
}

/**
 * @brief Wait while music plays and its position is below the next word.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_music_position(u32 count)
{
    if (resident_sound_is_music_playing(g_sound, -1) != 0)
    {
        u32 progress = music_position(g_sound);

        if (progress < *current)
        {
            delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Pass the receiver's source word and shared context to its helper.
 * @param object Receiver with a pointer to the source word at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D500(void* object)
{
    u32 value = **(u32**)((u8*)object + 0x540);
    func_00208F60(D_001B64B0->context->unk58, value, 0);
    return 1;
}

s32 func_0026D540(void)
{
    func_00209330(D_001B64B0->context->unk58);
    return 1;
}

/**
 * @brief Wait until the field's music loader has finished loading.
 * @param count Number of command operand words; unused.
 * @return Zero while loading, otherwise one.
 */
s32 FieldDisplayScript::wait_for_music_load(u32 count)
{
    if (is_music_loaded(g_field_context_ref->context->sounds) == 0)
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Pass the receiver's first source word and shared context to the helper.
 * @param object Receiver with the source pointer at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D5C0(void* object)
{
    const u32* values = ((FieldWordSource540*)object)->unk540;
    func_002093C0(D_001B64B0->context->unk58, values[0]);
    return 1;
}

s32 func_0026D5F0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and pass its value to shared state.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D600(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    FieldContextRef* contextRef = D_001B64B0;
    u32 value = cursor[0];
    FieldContext* context = contextRef->context;
    void* target = *(void**)((u8*)context + 0x34);
    func_00205840(target, value, 3);
    return 1;
}

/**
 * @brief Wait while the keyed callback or a matching scene-resource loader is still busy.
 * @param count Number of command operand words; unused.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_loader(u32 count)
{
    u32 key = *current;
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, 3);

    switch (status)
    {
    case 5:
        return 1;
    case 0xFF:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

            if (loader->get_load_kind() == 3 && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        delay = 1.0f;
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D740);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026D820);

/**
 * @brief Read a target level and a duration from the script and start moving the music level.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::move_music_level(u32 count)
{
    float target = *(const float*)current++;
    move_level(g_field_context_ref->context->sounds, target, *current);
    return 1;
}

s32 func_0026D9B0(void* object)
{
    return 1;
}

s32 func_0026D9C0(void* object)
{
    return 1;
}

s32 func_0026D9D0(void* object)
{
    return 1;
}

/**
 * @brief Advance the receiver cursor four times and pass five words to shared state.
 * @param object Receiver containing the word cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026D9E0(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 key = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value38 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value44 = cursor[0];
    cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 value3c = cursor[0];
    func_00209FA0(D_001B64B0->context->unk58, key, value38, value44, value3c,
                  state->cursor[0]);
    return 1;
}

/**
 * @brief Advance the receiver's word cursor and update shared context.
 * @param object Receiver containing the cursor at offset 0x540.
 * @return One after the helper call.
 */
s32 func_0026DA50(void* object)
{
    FieldWordCursor540* state = (FieldWordCursor540*)object;
    u32* cursor = state->cursor;
    state->cursor = cursor + 1;
    u32 first = cursor[0];
    u32 second = state->cursor[0];
    func_0020A000(D_001B64B0->context->unk58, first, second);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026DA90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026DCD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", create_sound_object_with_vectors__18FieldDisplayScriptFUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E0B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E200);

/**
 * @brief Queue the script's music track after the playing one, or start the default track when none plays.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::queue_music_track(u32 count)
{
    u32 track = *current;
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->pending_music >= 0)
    {
        music->music_stopped = 0;
        music->fade_queued = 1;
        music->music_start_value = track;
    }
    else
    {
        switch_music_track(music, -1, 60, 0);
    }

    return 1;
}

/**
 * @brief Flush the sound queue when a track is selected, then remember the selected track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::select_music_track(u32 count)
{
    FieldSoundList* music = g_field_context_ref->context->sounds;

    if (music->music >= 0)
    {
        resident_sound_flush_command_18(g_sound);
    }

    music->pending_music = music->music;
    return 1;
}

/**
 * @brief Read the script's music fade time and start the default track with it.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::start_default_track(u32 count)
{
    switch_music_track(g_field_context_ref->context->sounds, -1, (float)*current, 0);
    g_field_context_ref->context->sounds->previous_music = -1;
    return 1;
}

/**
 * @brief Read a music track and a fade time from the script and switch to the track.
 * @param count Number of command operand words; unused.
 * @return One to advance to the following command.
 */
s32 FieldDisplayScript::switch_music(u32 count)
{
    const u32* cursor = current;
    current = cursor + 1;
    s32 track = *cursor;

    if (track == -1)
    {
        track = -2;
    }

    switch_music_track(g_field_context_ref->context->sounds, track, 0, (float)*current);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E690);

s32 func_0026E770(void* object)
{
    return 3;
}

FieldDiscNotice::~FieldDiscNotice()
{
}

/**
 * @brief Destroy an attachment's container and widgets, release its resource slot and reset its show delay to 15.
 * @param attachment Attachment to reset.
 */
static inline void release_attachment_widgets(FieldDiscNotice& attachment)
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

    attachment.hidden = 0;
    attachment.unk34_3 = 0;
    attachment.show_delay = 15.0f;
}

/** @brief Release the widgets and resource slot, then detach and queue the object for release. */
void FieldDiscNotice::release()
{
    release_attachment_widgets(*this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026E8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026EBF0);

/** @brief Start with no container, widgets or resource slot, clear state bits and reset the show delay to 15. */
FieldDiscNotice::FieldDiscNotice()
{
    container = 0;

    for (s32 i = 0; i < 2; i++)
    {
        panels[i] = 0;
        lines[i] = 0;
    }

    resource_slot = -1;
    read_notice_shown = 0;
    flag_notice_shown = 0;
    unk34_2 = 0;
    unk34_3 = 0;
    hidden = 0;
    suppressed = 0;
    show_delay = 15.0f;
}

FieldSparkParticles::~FieldSparkParticles()
{
}

s32 func_0026F460(void* object)
{
    return 3;
}

void func_0026F470(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_0026F480(void* object)
{
    return 2500.0f;
}

s32 func_0026F4A0(void* object)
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
s32 FieldSparkParticles::fill_batch(s32 capacity, void* output)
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

        FieldSparkParticle* cell = reinterpret_cast<FieldSparkParticle*>(cells + cursor * sizeof(FieldSparkParticle));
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
        velocity->y += 980.665f * g_frame_seconds;

        if (velocity->y > 0.0f)
        {
            float floor = cell->floor;

            if (position->y > floor)
            {
                live_cells->reset(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_0026F690(void* object)
{
}

#pragma push
#pragma optimization_level 4
/** @brief Run the base update, then slot 0x20 while bit 2 is set. */
void FieldSparkEffectBase::update()
{
    FieldEffect::update();

    if (model_created)
    {
        emit_step();
    }
}
#pragma pop

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
 * @param target Linked image model.
 */
void FieldSparkEffectBase::setup_model(LibImageModel* target)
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
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 2);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F7A0);

/**
 * @brief Combine the actor's motion set with the halfword and word key fragments.
 * @return The combined packed key.
 */
u32 FieldMotionKeyCallback::animation_key()
{
    return (move_state << 19) | (((u32)*next_table << 16) | actor->motion_set);
}

/**
 * @brief Start the actor's keyed animation from an optional start time, then store the key's parts on the actor.
 * @param arg Start time, or null for zero.
 */
void FieldMotionKeyCallback::on_notify(void* arg)
{
    const float* start = static_cast<const float*>(arg);
    float time = 0.0f;

    if (start)
    {
        time = *start;
    }

    actor->motion_list->set_parameters((move_state << 19) | (((u32)*next_table << 16) | actor->motion_set), 4,
                                         0.0f, time, blend_time, 1.0f, -1.0f);
    actor->key_table = next_table;
    actor->set_move_state(move_state);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026F8E0);

void func_0026FB50(FieldKeyedFloatOwner3A0* object)
{
    object->unk3a4 = 0.0f;

    if (object->unk3a0 != 0)
    {
        u32 flags = object->unk3bb_2 ? 0x20 : 0;
        func_00263B20(object->unk3a0, object->unk3ac | (flags << 16), 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        FieldKeyedFloatState98* state = object->unk3a0;
        state->unk94 = -1;
        state->unk88 = 0;
        object->unk3a0->unkb4 |= 0x100;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_0026FBF0);

#pragma push
#pragma inline_depth(1)
/**
 * @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists.
 * @param value Release mode; the release ring passes zero.
 */
void FieldAnimatedActor::unload(s32 value)
{
    FieldActor::unload(value);

    if (motion_list)
    {
        saved_motion_flags = motion_list->flags;
        FieldMotionNode* node = motion_list->current;

        if (node)
        {
            saved_motion = *node;
            saved_motion.clear_animation();
        }
        else
        {
            saved_motion.key = -1;
        }
    }

    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
    root_entry = 0;
}
#pragma pop

FieldCopyValue14* func_00270000(FieldCopyValue14* destination, const FieldCopyValue14* source)
{
    destination->unk04 = source->unk04;
    destination->unk08 = source->unk08;
    destination->unk0c = source->unk0c;
    destination->unk0e = source->unk0e;
    destination->unk0f = source->unk0f;
    destination->unk10 = source->unk10;
    return destination;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270040);

/** @brief Stop the actor through FieldActor, then reset the facing and velocity and zero both speeds. */
void FieldAnimatedActor::stop_motion()
{
    FieldActor::stop_motion();
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    coast_speed = 0;
    speed = 0;
}

/** Entry of an actor's key table: a key, its value and the table it leads to. */
struct FieldKeyTableEntry
{
    u16 key;
    u16 value;
    void* next;
};


/**
 * @brief Look a key up in the actor's current key table.
 * @param key Key to find.
 * @param value Receives the entry's value.
 * @param unused Unused.
 * @param fallback Nonzero to use the table's first entry when the key is missing.
 * @return The table the entry leads to, or null when it is missing or leads back to the current table.
 */
void* FieldAnimatedActor::find_key(s32 key, u16* value, s32 unused, s32 fallback)
{
    FieldKeyTableEntry* table = static_cast<FieldKeyTableEntry*>(key_table);
    s32 i;

    for (i = 1; table[i].key != 0xFFFF; i++)
    {
        if (key == table[i].key)
        {
            break;
        }
    }

    if (table[i].key == 0xFFFF)
    {
        if (fallback)
        {
            i = 0;
        }
        else
        {
            return 0;
        }
    }

    void* next = table[i].next;
    *value = table[i].value;

    if (key_table == next)
    {
        return 0;
    }

    return next;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270400);

/**
 * @brief Restart the animation node kept by unload once its 'ANIM' resource is loaded.
 * @param actor Actor to update.
 * @param key Key of the kept animation.
 */
static inline void resume_saved_motion(FieldAnimatedActor* actor, s32 key)
{
    void* resource = g_field_context_ref->context->archives->find_entry_data('ANIM', key, 0);
    u16 flags = actor->saved_motion_flags & ~0xC;
    flags |= (u16)((actor->saved_motion.flags.repeat ? 4 : 0) | (actor->saved_motion.flags.bit4 ? 8 : 0));

    if (resource)
    {
        actor->saved_motion.key = -1;
        actor->motion_list->set_parameters(key, flags, actor->saved_motion.start_frame, actor->saved_motion.frame, 0.0f,
                                           actor->saved_motion.speed, actor->saved_motion.end_frame);

        if (!actor->saved_motion.callback)
        {
            FieldMotionList* list = actor->motion_list;
            list->loop_count = actor->saved_motion.loop_count;
            list->callback = 0;
        }
    }
}

/** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
void FieldAnimatedActor::update()
{
    FieldActor::update();

    if (idle_commands)
    {
        idle_commands->update_nodes();
    }

    if (motion_list)
    {
        motion_list->select_animation();
    }

    s32 key = saved_motion.key;

    if (key != -1)
    {
        resume_saved_motion(this, key);
    }
}

FieldAnimatedActor::~FieldAnimatedActor()
{
    delete idle_commands;
    idle_commands = 0;
    delete motion_list;
    motion_list = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00270F50);

/**
 * @brief Run the base reload, then mark the actor started with its reload state cleared.
 * @return Zero when the base reload fails, otherwise one.
 */
s32 FieldAnimatedActor::reload()
{
    if (!FieldActor::reload())
    {
        return 0;
    }

    motions_pending = 1;
    next_load_index = 0;
    return 1;
}

/** @brief Detach the actor and every actor attached to it, then run the base handler. */
void FieldActor::release()
{
    attach_to_parent(0, 0, 0, false);
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldActor* actor = static_cast<FieldActor*>(current);

        if (actor->type_flags & FIELD_TYPE_ACTOR)
        {
            if (actor->has_parent() && this == actor->parent)
            {
                actor->attach_to_parent(0, 0, 0, false);
            }
        }
    }

    FieldObject::release();
}

/**
 * @brief Put a scene entry's model and every descendant's model in a draw layer.
 * @param object Receiver, passed down unchanged.
 * @param bits Remaining flag bits, passed down unchanged.
 * @param layer Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param scene Scene with the entries.
 */
void set_entry_draw_layer(void* object, u32 bits, u8 layer, s32 index, void* scene)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(scene);
    LibManagedEntry* entry = &manager->entries[index];

    if (entry->unk00)
    {
        return;
    }

    if (entry->metadata->kind == 1)
    {
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entry->handle);

        if (((u32)model->type_id >> 8) == 1)
        {
            model->layer = layer;

            if (layer)
            {
                model->display_manager = reinterpret_cast<LibSceneLayerTable*>(g_renderer)->get_display_manager(layer);
            }
            else
            {
                model->display_manager = 0;
            }
        }
    }

    s32 count = lib_get_entry_child_count(manager, index);

    for (s32 i = 0; i < count; i++)
    {
        set_entry_draw_layer(object, bits, layer, lib_get_entry_child_index(manager, index, i), scene);
    }
}

void set_entry_draw_layer(void* object, u32 bits, u8 layer, s32 index, void* scene);

/**
 * @brief Put a scene entry's model and every descendant's model in the draw layer that a flag word selects.
 * @param object Receiver.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 * @param index Entry index.
 * @param scene Scene with the entries.
 */
void set_entry_draw_layers(void* object, u32 flags, s32 index, void* scene)
{
    if (flags & 1)
    {
        set_entry_draw_layer(object, 0, 0, index, scene);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 layer;

    for (layer = 1; layer <= 32; layer++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    set_entry_draw_layer(object, flags >> 1, layer, index, scene);
}

/**
 * @brief Put the actor's scene entry and its descendants in a draw layer.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 */
void FieldActor::set_draw_layers(u32 flags)
{
    void* entries = scene;
    s32 index = lib_find_entry_index(static_cast<LibEntryManager*>(entries), transform);

    if (flags & 1)
    {
        set_entry_draw_layer(this, 0, 0, index, entries);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 layer;

    for (layer = 1; layer <= 32; layer++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    set_entry_draw_layer(this, flags >> 1, layer, index, entries);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271550);

/** Partial callback interface with a two-argument method at vtable offset 0x64. */
class FieldCallbackDispatch64TwoArgs
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void dispatch(void* object, u32 value);
};

/** Partial shared context containing this callback at offset 0x38. */
struct FieldCallbackContext38TwoArgs
{
    u8 unk00[0x38];
    FieldCallbackDispatch64TwoArgs* callback;
};

/** Receiver values forwarded by func_00271940. */
struct FieldCallbackInput71940
{
    u8 unk00[0x70];
    u32 index;
    u8 unk74[0x18C];
    void* object;
};

/**
 * @brief Dispatch receiver fields through the shared callback.
 * @param object Receiver containing the callback arguments.
 */
void func_00271940(const FieldCallbackInput71940* object)
{
    FieldCallbackContext38TwoArgs* context =
        (FieldCallbackContext38TwoArgs*)D_001B64B0->context;
    context->callback->dispatch(object->object,
                                (object->index << 16) | 0x204);
}

/** @brief Run the actor's talk script, then set the in-event flag. */
void FieldActor::run_event_script()
{
    g_field_context_ref->context->script
        ->select_packet(talk_script, (object_id << 16) | 0x203);
    actor_flags |= ACTOR_FLAG_IN_EVENT;
}

/**
 * @brief Pass the receiver's value at offset 0x74 to its callback at 0x20.
 * @param object Receiver with the callback value at offset 0x74.
 */
void func_002719E0(void* object)
{
    ((FieldCallbackDispatch20*)object)->callback(*(void**)((u8*)object + 0x74));
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271A10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00271C90);

/**
 * @brief Return the receiver's heading.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float FieldActor::get_heading()
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    return atan2f(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldActor::set_position(const FieldVec4A* value)
{
    if (value)
    {
        position = *value;
    }

    if (!has_actor_flags(0x202))
    {
        position.y = query_ground_height();
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param rotation New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void set_rotation_and_facing(void* object, const FieldVector2624* rotation, float duration)
{
    FieldActor* actor = static_cast<FieldActor*>(object);
    LibMatrix44Value matrix;

    actor->turn_target = *reinterpret_cast<const FieldVec4A*>(rotation);
    vu0_start_microprogram_720_vf5(&actor->turn_target);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    actor->facing = reinterpret_cast<const FieldVec4A&>(forward);

    if (duration == 0.0f)
    {
        actor->turn_duration = 0.0f;
        actor->rotation = actor->turn_target;
        set_physics_delay(actor, 2.0f);
    }
    else
    {
        actor->turn_start = actor->rotation;
        actor->turn_duration = duration * actor->turn_duration_scale;
        actor->turn_time = 0.0f;
    }
}

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void update_heading(FieldActor* actor, float heading, float duration)
{
    FieldVec4A direction;
    FieldVec4A angles;
    direction.x = -lib_sine(heading);
    direction.y = 0.0f;
    direction.z = lib_cosine(heading);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->turn_target), &angles.x);
    actor->facing = direction;

    if (duration == 0.0f)
    {
        actor->turn_duration = 0.0f;
        actor->rotation = actor->turn_target;
        set_physics_delay(actor, 2.0f);
    }
    else
    {
        actor->turn_start = actor->rotation;
        actor->turn_duration = duration * actor->turn_duration_scale;
        actor->turn_time = 0.0f;
    }
}

/**
 * @brief Build the rotation that faces a direction.
 * @param object Unused.
 * @param direction Direction to face.
 * @param rotation Receives the rotation quaternion.
 * @param z_angle Roll around the direction.
 */
void rotation_facing_direction(void* object, const void* direction, float* rotation, float z_angle)
{
    float angles[4];
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = 0.0f;
    angles[3] = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(angles), static_cast<const LibVector4*>(direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(rotation), angles);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void FieldActor::face_direction(const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (has_actor_flags(0x2) && has_actor_flags(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&turn_target), &angles.x);
    facing = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        turn_duration = 0.0f;
        rotation = turn_target;
        set_physics_delay(this, 2.0f);
    }
    else
    {
        turn_start = rotation;
        turn_duration = duration * turn_duration_scale;
        turn_time = 0.0f;
    }
}

/**
 * @brief Select the shape layer for the actor's kind and query the scene's ground height at the actor's position.
 * @return Ground height.
 */
float FieldActor::query_ground_height()
{
    FieldLoader* scene = g_field_context_ref->context->loader;
    g_shape_test_mask = actor_kind == 0 ? 2 : 1;
    g_second_shape_test_mask = 0xFF;
    FieldVec4B probe = reinterpret_cast<const FieldVec4B&>(position);
    probe.w = 1.0f;

    if (has_actor_flags(ACTOR_FLAG_AIRBORNE))
    {
        probe.y += 25.0f;
        return scene->ground_height_at(&probe, 0);
    }
    else
    {
        return scene->ground_height_at(&probe, 0);
    }
}

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_carrier_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Measure the vector's squared xyz length.
 * @param v Vector to measure.
 * @return Squared length of the xyz components.
 */
static inline float field_length_squared(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_squared_xyz(&v, &out);
    return out.x;
}

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldActor::apply_motion()
{
    FieldVec4B step = reinterpret_cast<const FieldVec4B&>(displacement) + reinterpret_cast<const FieldVec4B&>(correction);
    reinterpret_cast<FieldVec4B&>(position) += step;

    if (!parent)
    {
        if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_RIGID_BODY))
        {
            float ground;

            if (!field_motion_flag(this, 0x8000000) &&
                (field_length_squared(step) || field_motion_flag(this, ACTOR_FLAG_AIRBORNE | ACTOR_FLAG_SNAP_TO_GROUND) || !actor_kind))
            {
                ground = query_ground_height();
                actor_flags &= ~ACTOR_FLAG_SNAP_TO_GROUND;
            }
            else
            {
                ground = position.y;
            }

            if (field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                if (ground < position.y)
                {
                    position.y = ground;
                }
            }
            else
            {
                if (field_motion_flag(this, ACTOR_FLAG_AIRBORNE))
                {
                    fall_speed += 0.05f * (980.665f * g_frame_seconds);
                    fall_speed -= 0.01f * fall_speed * field_ticks();
                    float height = previous_position.y + fall_speed * field_ticks();

                    if (height < ground || field_motion_flag(this, ACTOR_FLAG_FALL_THROUGH))
                    {
                        ground = height;
                    }
                    else
                    {
                        fall_speed = -(fall_speed / 32.0f);

                        if (fall_speed < 1.0f)
                        {
                            actor_flags &= ~ACTOR_FLAG_AIRBORNE;
                            fall_speed = 0.0f;
                        }
                    }
                }
                else
                {
                    fall_speed = 0.0f;
                }

                position.y = ground;
            }
        }
    }
    else if (parent_stored_only)
    {
        FieldObject* carrier = parent;
        const LibTransform* transform = static_cast<const LibTransform*>(carrier->transform);
        FieldVec4B carrier_position;

        if ((carrier->type_flags & (FIELD_TYPE_PROXY | FIELD_TYPE_TRACK)) || !transform)
        {
            carrier_position.set(parent->position);
        }
        else
        {
            field_carrier_position(transform, &carrier_position);
        }

        reinterpret_cast<FieldVec4B&>(position).set(carrier_position);
    }

    push_transform();
    reinterpret_cast<FieldVec4B&>(displacement) =
        reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(previous_position);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00272630);

/** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
void FieldActor::update()
{
    FieldShapedObject::update();
    reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();

    if (turn_duration == 0.0f)
    {
        return;
    }

    turn_time += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&turn_start),
                               reinterpret_cast<FieldVec4B*>(&turn_target), turn_time / turn_duration);

    if (!(turn_time < turn_duration))
    {
        turn_duration = 0.0f;
        rotation = turn_target;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002736C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", __dt__10FieldActorFv);

/** @brief Start with no motion, unit turn scale, no parent, the command list owned by this actor, and the actor type set. */
FieldActor::FieldActor()
{
    commands.actor = this;
    stop_motion();
    actor_flags = 0;
    motion_track = 0;
    talk_script = 0;
    touch_script = 0;
    fall_speed = 0.0f;
    forward_speed = 0;
    actor_kind = 0;
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    tint_flags = 0;
    parent = 0;
    saved_parent_transform = 0;
    parent_stored_only = 0;
    turn_duration_scale = 1.0f;
    shape_data = 0;
    owns_shape_resource = 0;
    memset(&ground_contact, 0, sizeof(ground_contact));
    memset(parent_entry_name, 0, 0x11);
    type_flags |= FIELD_TYPE_ACTOR;
}

inline FieldActorCommandList::~FieldActorCommandList()
{
}

FieldLightActor::~FieldLightActor()
{
}

/** @brief Release through the base, give the light back its look-at target, then destroy the follow transform and the light. */
void FieldLightActor::release()
{
    FieldProxyActor::release();
    field_release_attached_transform(this);

    if (light)
    {
        light->destroy();
        light = 0;
    }
}

/**
 * @brief Restore the light actor's first position, rotation, intensity or colour.
 * @param mask Bit 0 restores the position, bit 1 the rotation, bit 2 the intensity and bit 3 the colour.
 */
void FieldActor::restore_saved_transform(u8 mask)
{
    FieldLightActor* light_actor = static_cast<FieldLightActor*>(this);

    if (mask & 1)
    {
        light_actor->position = light_actor->initial_position;
    }

    if (mask & 2)
    {
        light_actor->rotation = light_actor->initial_rotation;
    }

    if (mask & 4)
    {
        light_actor->intensity = light_actor->intensity_target = light_actor->initial_intensity;
    }

    if (mask & 8)
    {
        light_actor->color = reinterpret_cast<const FieldVec4A&>(light_actor->initial_red);
        light_actor->apply_blend_mode(0);
    }
}

/**
 * @brief Reattach the light when flagged, run the base handler, then follow the followed object again.
 * @return Zero when the base handler fails, otherwise one.
 */
s32 FieldLightActor::reload()
{
    LibTransform* current_light = light;

    if (current_light)
    {
        if (light_detached)
        {
            g_light_list->append_node(current_light, -1);
            light = current_light;
            bind_transform(current_light);
            light_detached = 0;
        }

        if (!FieldActor::reload())
        {
            return 0;
        }
    }
    else if (!FieldProxyActor::reload())
    {
        return 0;
    }

    if (followed_object)
    {
        light_look_at_object(this, followed_object, &follow_offset);
    }

    return 1;
}


/**
 * @brief Run the base handler, detach the light, release the follow transform and flag the light for reattaching.
 * @param value Release mode; the release ring passes zero.
 */
void FieldLightActor::unload(s32 value)
{
    FieldProxyActor::unload(value);

    if (light)
    {
        lib_object_detach_owner(light);
        light->parent_transform = 0;
    }

    field_release_attached_transform(this);
    light_detached = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273D20);

void func_00273E80(FieldVectorAssignmentState300* object)
{
    object->target->value = object->value;
}

void func_00273EA0(FieldFloatTransition330* object, float value, float duration)
{
    if (duration == 0.0f)
    {
        object->unk330 = value;
    }
    else
    {
        object->unk33c = value;
        object->unk338 = duration;
        object->unk334 = (value - object->unk330) / duration;
    }
}

/** @brief Run the base update, keep the follow transform on the followed object and step the intensity fade. */
void FieldLightActor::update()
{
    FieldProxyActor::update();

    if (!node_scene)
    {
        reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
    }

    if (follow_transform)
    {
        follow_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&followed_object->position));
        follow_transform->update_transform_matrix();
    }

    if (intensity_time > 0.0f)
    {
        intensity_time -= g_frame_ticks;

        if (intensity_time <= 0.0f)
        {
            intensity_time = 0.0f;
            intensity = intensity_target;
        }
        else
        {
            intensity += intensity_step * g_frame_ticks;
        }
    }
}

/**
 * @brief Copy the receiver's float into its optional vector target and refresh it.
 * @param object Receiver with a target pointer at offset 0x300 and a float at 0x330.
 */
void func_00273FB0(void* object)
{
    FieldVectorAssignmentState300* state = (FieldVectorAssignmentState300*)object;

    if (state->target != 0)
    {
        *(float*)((u8*)state->target + 0x22C) = *(float*)((u8*)object + 0x330);
    }

    func_00207050(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_00273FF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002649B0", func_002740D0);

FieldGlowParticles::~FieldGlowParticles()
{
}

s32 func_00274720(void* object)
{
    return 3;
}

void func_00274730(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_00274740(void* object)
{
    return 2500.0f;
}

s32 func_00274760(void* object)
{
    return 1;
}

/**
 * @brief Get a glow's per-frame velocity.
 * @param cell Glow to read.
 * @return The glow's velocity.
 */
static inline FieldVec4B* field_glow_velocity(FieldGlowParticle* cell)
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
s32 FieldGlowParticles::fill_batch(s32 capacity, void* output)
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

        FieldGlowParticle* cell = reinterpret_cast<FieldGlowParticle*>(cells + cursor * sizeof(FieldGlowParticle));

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

        record[0].position.set(cell->position);
        vu0_load_vf1(&record[0].position);
        FieldVec4B* attributes = &cell->colour;
        record[0].colour.set(*attributes);
        field_copy_vector(&record[0].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* tail = &cell->tail;
        record[1].position.set(*tail);
        field_copy_vector(&record[1].colour, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record[1].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        FieldVec4B* colour = &cell->colour;
        float duration = cell->duration;
        colour->w = 128.0f * cell->timer / duration;
        float timer = cell->timer;
        cell->timer = timer - 60.0f * g_frame_seconds;

        if (cell->timer <= 0.0f)
        {
            live_cells->reset(cursor);
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}
