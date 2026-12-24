#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/lib/camera_context.h"
#include "main/archive.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/named_actor_inlines.h"

extern const char D_335160[];
extern const char D_335118[];
extern const char D_335128[];
extern const char D_3350F8[];
extern const char D_335108[];
extern const char D_335140[];
extern const char D_3350E8[];
extern const char D_3350D8[];
extern const char D_3350C8[];
extern const char D_3350B0[];

extern const char D_3350A0[];

/** Observed 28-byte record containing the advancement flag. */
struct FieldAdvanceRecord1C
{
    u8 unk00[0x16];
    u8 unk16_0 : 1;
    u8 unk16_1_7 : 7;
    u8 unk17[5];
};

/** Observed queue prefix containing the update flag, state, limit and index. */
struct FieldAdvanceQueue34
{
    u8 unk00[0x15];
    u8 unk15;
    u8 unk16[6];
    FieldAdvanceRecord1C* unk1c;
    u8 unk20[0x11];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    union
    {
        u8 raw;
        struct
        {
            u8 bit0 : 1;
            u8 bits1_7 : 7;
        } bits;
    } unk34;
};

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

/**
 * @brief Copy a colour through a pointer to it.
 * @param destination Colour receiving the copy.
 * @param source Colour to copy.
 */
static inline void set_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
void FieldActorBurstEffect::emit_step()
{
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

/** @brief Emit a trail cell near the effect until its timer runs out, then finish once empty. */
void FieldPlayerTrailEffect::emit_step()
{
    if (emit_time > 0.0f)
    {
        FieldTrailParticle* cell = 0;
        s32 index = 0;
        FieldVec4A position = emit_position;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        cell = 0;
        image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibCommonGridCell**>(&cell), &index);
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
            image = new (386, D_3350A0) ResidentImageObject;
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
    FieldBurstParticles* grid = new (388, D_3350C8) FieldBurstParticles;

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
    FieldTrailParticles* grid = new (322, D_3350D8) FieldTrailParticles;

    if (grid)
    {
        grid->resize(200, 2);
        particle_grid = grid;
    }
}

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
    FieldDustParticles* grid = new (216, D_3350E8) FieldDustParticles;

    if (grid)
    {
        grid->resize(400, 1);
        particle_grid = grid;
    }
}

/** @brief Create the grid for this object, reporting an error when there is no room for it. */
void FieldSparkEffectBase::create_grid()
{
    FieldSparkParticles* grid = new (66, D_335160) FieldSparkParticles;

    if (grid == 0)
    {
        func_115C20(69, D_335140, 0xA11C, 0, 0, 0, 0);
        return;
    }

    grid->resize(500, 1);
    particle_grid = grid;
}

void func_00267DF0(void* object)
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

/** @brief Create the grid for this object, reporting an error when there is no room for it. */
void FieldSmokeEffect::create_grid()
{
    FieldSmokeParticles* grid = new (135, D_335108) FieldSmokeParticles;

    if (grid == 0)
    {
        func_115C20(138, D_3350F8, 0xA116, 0, 0, 0, 0);
        return;
    }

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

/** @brief Create the grid for this object, reporting an error when there is no room for it. */
void FieldDebrisEffect::create_grid()
{
    FieldDebrisParticles* grid = new (73, D_335128) FieldDebrisParticles;

    if (grid == 0)
    {
        func_115C20(76, D_335118, 0xA115, 0, 0, 0, 0);
        return;
    }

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

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldSparkParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldSparkParticle>(this, rows, columns, D_3350B0);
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
    resize_particle_grid<FieldDebrisParticle>(this, rows, columns, D_3350B0);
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
    resize_particle_grid<FieldSmokeParticle>(this, rows, columns, D_3350B0);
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
    resize_particle_grid<FieldDustParticle>(this, rows, columns, D_3350B0);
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
    resize_particle_grid<FieldTrailParticle>(this, rows, columns, D_3350B0);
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
    resize_particle_grid<FieldBurstParticle>(this, rows, columns, D_3350B0);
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
