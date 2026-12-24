#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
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
#include "overlays/1070-00/text_00274A70.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"

extern const char D_335200[];
extern const char D_335238[];
extern const char D_335220[];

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

struct FieldIndexedTable75780
{
    u8 unk00[0x10];
    s32 count;
    u8 unk14[0x0C];
    void* table;
};

struct FieldIndexedList75760
{
    u8 unk00[0x14];
    void* table;
};

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58Local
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
 * @param position Centre of the burst.
 * @param target Euler angles orienting the ring.
 */
void FieldEffect::burst_glows(FieldVec4A* position, FieldVec4A* target)
{
    FieldVec4A rotation;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &target->x);
    LibMatrix44Value matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(rotation));
    FieldGlowParticle* cell = 0;
    s32 index = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
        {
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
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

void func_00237FF0(void* object);

void func_00274DB0(FieldUpdateComplete20* object)
{
    func_00237FF0(object);

    if (object->unk20_2)
    {
        return;
    }
}

#pragma push
#pragma inline_depth(6)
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
#pragma pop

#pragma push
#pragma inline_depth(6)
/**
 * @brief Release the object once the field is suspended; otherwise start the sound and fade, burst the glows once the
 *        child is live, and release the object when its glows are gone.
 */
void FieldGlowBurst::update()
{
    if (g_field_context_ref->context->is_suspended)
    {
        release();
        return;
    }

    switch (step)
    {
    case 0:
        step++;

        if (!silent)
        {
            FieldPlacedSound* sound = new (41, D_335200) FieldPlacedSound;

            if (!sound)
            {
                return;
            }

            sound->place_sound(-1, &position, 0x136, 0x7F, -0x180, 0);
            g_field_context_ref->context->sounds->append_node(sound, -1);
        }

        start_screen_transition(g_field_context_ref->context->script, 0, 0x20FFFFFF, 0xFFFFFF, 0, 0, 0, 20.0f, 0.0f, 0.0f);
        break;
    case 1:
        if (glow_effect != 0 && static_cast<FieldEffect*>(glow_effect)->model_created)
        {
            static_cast<FieldEffect*>(glow_effect)->burst_glows(&position, &angles);
            step++;
        }

        break;
    case 2:
        if (release_when_done && !static_cast<FieldEffect*>(glow_effect)->has_set_bits())
        {
            release();
        }

        break;
    }
}
#pragma pop

void FieldGlowBurst::release()
{
    if (glow_effect != 0)
    {
        lib_object_detach_owner(glow_effect);
        glow_effect->release();
        glow_effect = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** Effect whose 150-cell FieldGlowParticles grid holds the glows burst_glows throws (vtable D_156E20 in main data). */
class FieldGlowEffect : public FieldParticleEffect
{
public:
    /** @brief Start with key 7. */
    FieldGlowEffect()
    {
        key = 7;
    }

    /** @brief Destroy the object. */
    virtual ~FieldGlowEffect();

    /**
     * @brief Run one emission step; nothing to do here.
     */
    virtual void emit_step();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Create the glow effect child and add it to the context's effect list. */
FieldGlowBurst::FieldGlowBurst()
{
    glow_effect = new FieldGlowEffect;

    if (glow_effect == 0)
    {
        return;
    }

    g_field_context_ref->context->effects->append_node(glow_effect, -1);
    step = 0;
    release_when_done = 1;
    silent = 0;
}

FieldGlowEffect::~FieldGlowEffect()
{
}

void func_00275390(void* object)
{
}

/** @brief Create the grid for this object. */
void FieldGlowEffect::create_grid()
{
    FieldGlowParticles* grid = new (78, D_335238) FieldGlowParticles;

    if (grid)
    {
        grid->resize(150, 2);
        particle_grid = grid;
    }
}

FieldGlowBurst::~FieldGlowBurst()
{
}

s32 func_002754F0(void* object)
{
    return 4;
}

s32 func_00275500(void* object)
{
    return 0;
}

void func_00275510(void* object)
{
}

float func_00275520(void* object)
{
    return 100.0f;
}

void func_00275530(void* object)
{
}

void func_00275540(void* object)
{
}

void func_00275550(void* object)
{
}

void func_00275560(void* object)
{
}

void func_00275570(void* object)
{
}

void func_00275580(void* object)
{
}

s32 func_00275590(void* object)
{
    return 0;
}

void func_002755A0(void* object)
{
}

void func_002755B0(void* object)
{
}

void func_002755C0(void* object)
{
}

s32 func_002755D0(void* object)
{
    return 0;
}

void func_002755E0(void* object)
{
}

void func_002755F0(void* object)
{
}

void func_00275600(void* object)
{
}

void func_00275610(void* object)
{
}

void func_00275620(void* object)
{
}

s32 func_00275630(void* object)
{
    return 0;
}

void func_00275640(void* object)
{
}

s32 func_00275650(void* object)
{
    return 0;
}

void func_00275660(void* object)
{
}

float func_00275670(void* object)
{
    return 0.0f;
}

void func_00275680(void* object)
{
}

void func_00275690(void* object)
{
}

s32 func_002756A0(void* object)
{
    return 0;
}

void func_002756B0(void* object)
{
}

s32 func_002756C0(void* object)
{
    return 0;
}

void func_002756D0(void* object)
{
}

float func_002756E0(void* object)
{
    return 0.0f;
}

void func_002756F0(void* object)
{
}

FieldGlowParticleArray::FieldGlowParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* func_00275760(const void* object, s32 index)
{
    const FieldIndexedList75760* list = (const FieldIndexedList75760*)object;
    return (u8*)list->table + (index * 7 << 4);
}

void* func_00275780(const void* object, s32 index, s32 row)
{
    const FieldIndexedTable75780* table = (const FieldIndexedTable75780*)object;
    s32 offset = index * (table->count - 1) + row;
    return (u8*)table->table + (offset << 6);
}

u32 func_002757A0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x1C);
}

u32 func_002757B0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x0C);
}

u32 func_002757C0(const void* object)
{
    return *(const u32*)((const u8*)object + 0x10);
}

s32 func_002757D0(void* object)
{
    return 1;
}

s32 func_002757E0(const void* object)
{
    const u32* value = (const u32*)((const u8*)object + 0x14);
    return *value != 0;
}

void func_002757F0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58Local*)object)->callback(destinationWords[3], destinationWords[4]);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldGlowParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldGlowParticle>(this, rows, columns, D_335220);
}

FieldGlowParticle::FieldGlowParticle()
{
    timer = 15.0f;
    duration = 15.0f;
    trailing = 0;
    floating = 0;
}

FieldGlowParticle::~FieldGlowParticle()
{
}

FieldGlowParticleArray::~FieldGlowParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_00275F80(void* object)
{
    return 1.0f;
}
