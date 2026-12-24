#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/boot/title_menu.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/menu_screen.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/skill_status.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "main/heap.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/menu_manager.h"

extern const char D_335A08[];
extern const char D_3359F0[];

/** A stream cell's secondary element: the far end of its line and the cell's velocity. */
struct FieldStreamTrail
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};

extern void* __vt__7LibLink;

extern u8 D_16CF78[];

extern u8 D_16D0B0[];

extern u8 D_174660[];

/** Partial callback interface with a method at offset 0x58. */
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

/** @brief Destroy the object. */
FieldStreamParticles::~FieldStreamParticles()
{
}

s32 func_002B91D0(void* object)
{
    return 3;
}

void func_002B91E0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_002B91F0(void* object)
{
    return *(float*)((u8*)object + 0x2C);
}

s32 func_002B9200(void* object)
{
    return 1;
}

u8* func_002B9210(const FieldIndexedStorage20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

FieldEntry50* func_002B9230(const FieldEntryArray50At14* object, s32 index)
{
    return &object->entries[index];
}

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldStreamParticle* particle)
{
    return &particle->colour;
}

/**
 * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
 *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
 *        retire the dark ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldStreamParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float step = g_frame_seconds * speed_scale;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldStreamParticle* particle = static_cast<FieldStreamParticle*>(row_at(cursor));
        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(cell_at(cursor, 0));
        reinterpret_cast<FieldVec4B&>(particle->position) += reinterpret_cast<const FieldVec4B&>(cell->velocity) * step;
        FieldVec4A trail = particle->position;
        trail.x += direction_x * static_cast<float>(particle->size);
        trail.z += direction_z * static_cast<float>(particle->size);
        cell->position = trail;
        record->position.set(particle->position);
        vu0_load_vf1(&record->position);
        record->colour.set(*drift_colour(particle));
        field_copy_vector(&record->size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].position, reinterpret_cast<const FieldVec4B&>(cell->position));
        record[1].colour.set(*drift_colour(particle));
        field_copy_vector(&record[1].size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));

        if (!particle->lit)
        {
            bool full = true;
            FieldVec4A* red = &particle->colour;
            float limit = red_scale * static_cast<float>(particle->brightness);
            float rise = 240.0f * g_frame_seconds;
            red->x += rise;

            if (!(red->x < limit))
            {
                red->x = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.y += rise;
            limit = green_scale * static_cast<float>(particle->brightness);

            FieldVec4A* green = &particle->colour;

            if (!(green->y < limit))
            {
                green->y = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.z += rise;
            limit = blue_scale * static_cast<float>(particle->brightness);

            FieldVec4A* blue = &particle->colour;

            if (!(blue->z < limit))
            {
                blue->z = limit;
            }
            else
            {
                full = false;
            }

            if (full)
            {
                particle->lit = 1;
            }
        }

        if (boosted)
        {
            float size = 3200.0f * g_frame_seconds + static_cast<float>(particle->size);

            if (size <= 3000.0f)
            {
                particle->size = size;
            }
        }

        if (!(particle->size <= 6.0f) && !boosted)
        {
            float size = particle->size - 1600.0f * g_frame_seconds;

            if (size < 6.0f)
            {
                size = 6.0f;
            }

            particle->size = size;
        }

        float travelled = particle->distance + step * particle->speed;
        particle->distance = travelled;

        if (!(travelled < length))
        {
            particle->lit = 1;
            bool dark = true;
            float fall = 240.0f * g_frame_seconds;
            FieldVec4A* red = &particle->colour;
            particle->colour.x -= fall;

            if (particle->colour.x <= 0.0f)
            {
                red->x = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* green = &particle->colour;
            particle->colour.y -= fall;

            if (particle->colour.y <= 0.0f)
            {
                green->y = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* blue = &particle->colour;
            particle->colour.z -= fall;

            if (particle->colour.z <= 0.0f)
            {
                blue->z = 0.0f;
            }
            else
            {
                dark = false;
            }

            if (dark)
            {
                live_cells->reset(cursor);
            }
        }

        record += columns;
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
static inline void set_drift_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Set a particle's colour to black with the given alpha.
 * @param particle Particle to update.
 * @param alpha Alpha component.
 */
static inline void set_drift_alpha(FieldStreamParticle* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldStreamParticle* particle, float brightness)
{
    particle->brightness = brightness;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_distance(const FieldVec4B& v)
{
    return drift_length(v);
}

/**
 * @brief Start a batch of cells on random points of the ring at the tube's entry, one per unit of the grid's speed
 *        scale.
 *
 * Stops early when the grid has no free cell.
 */
void FieldStreamEffect::spawn_particles_on_arc()
{
    FieldStreamParticle* particle = 0;
    s32 index = 0;
    s32 count = static_cast<FieldStreamParticles*>(particle_grid)->speed_scale;

    for (s32 i = 0; i < count;)
    {
        FieldVec4B position;
        copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
        float along;
        float angle = random_angle();
        along = 0.5f * -length;
        float radius = this->radius * lib_cosine_degree9(angle);
        position.x = direction_x * along + direction_z * radius;
        position.y = this->radius * lib_sine_degree9(angle);
        position.z = direction_z * along - direction_x * radius;
        position += centre;
        s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                                reinterpret_cast<LibCommonGridCell**>(&particle), &index);

        if (slot == -1)
        {
            return;
        }

        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
        cell->position = reinterpret_cast<const FieldVec4A&>(position);
        float scale = random_hundredths(80, 120);
        along = scale * speed;
        position.x = direction_x * along;
        position.y = 0.0f;
        position.z = direction_z * along;
        cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
        particle->speed = drift_distance(position);
        set_drift_brightness(particle, resident_random_range(196, 255));
        FieldStreamParticle* claimed = particle;
        claimed->distance = 0.0f;
        claimed->size = 6.0f;
        claimed->lit = 0;
        set_drift_alpha(claimed, 128.0f);
        i++;
    }
}

enum
{
    FIELD_STREAM_BOOSTED = 1 << 0,
    FIELD_STREAM_FILLED = 1 << 1
};

/**
 * @brief Update the base; fill the whole tube with cells once, then start new cells at its entry on a timer, and
 *        boost or calm the grid as the script's grid effect flag changes.
 */
void FieldStreamEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        if (!(flags & FIELD_STREAM_FILLED))
        {
            flags |= FIELD_STREAM_FILLED;
            FieldVec4B position;
            position.w = 1.0f;
            FieldStreamParticle* particle = 0;
            s32 index = 0;
            float step = spawn_interval * (this->speed * g_frame_seconds);

            for (float offset = 0.0f; offset < length; offset += step)
            {
                copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                float angle = random_angle();
                float along = 0.5f * -length + offset;
                float radius = this->radius * lib_cosine_degree9(angle);
                position.x = direction_x * along + direction_z * radius;
                position.y = this->radius * lib_sine_degree9(angle);
                position.z = direction_z * along - direction_x * radius;
                position += centre;
                s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                             reinterpret_cast<LibCommonGridCell**>(&particle), &index);

                if (slot == -1)
                {
                    break;
                }

                FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
                cell->position = reinterpret_cast<const FieldVec4A&>(position);
                float scale = random_hundredths(80, 120);
                along = scale * speed;
                position.x = direction_x * along;
                position.y = 0.0f;
                position.z = direction_z * along;
                cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
                particle->speed = drift_distance(position);
                set_drift_brightness(particle, resident_random_range(196, 255));
                FieldStreamParticle* claimed = particle;
                claimed->distance = 0.0f;
                claimed->size = 6.0f;
                claimed->lit = 0;
                set_drift_alpha(claimed, 128.0f);
            }
        }

        float ticks = g_frame_ticks;
        spawn_timer -= ticks;

        if (spawn_timer <= 0.0f)
        {
            spawn_timer = spawn_interval;
            spawn_particles_on_arc();
        }

        FieldDisplayScript* context = g_field_context_ref->context->script;
        FieldStreamParticles* grid = static_cast<FieldStreamParticles*>(particle_grid);

        if (!(flags & FIELD_STREAM_BOOSTED) && context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags |= FIELD_STREAM_BOOSTED;
            grid->boosted = 1;
        }

        if ((flags & FIELD_STREAM_BOOSTED) && !context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags &= ~FIELD_STREAM_BOOSTED;
            grid->boosted = 0;
        }

        float scale = grid->speed_scale;

        if (flags & FIELD_STREAM_BOOSTED)
        {
            if (scale < 12.0f)
            {
                scale += 0.25f;
            }
        }
        else if (!(scale <= 1.0f))
        {
            scale -= 0.1f;

            if (scale < 1.0f)
            {
                scale = 1.0f;
            }
        }

        grid->speed_scale = scale;
    }
}

/**
 * @brief Set up the object's placement, count, angle and colour.
 * @param x Value stored at 0x80.
 * @param y Value stored at 0x84.
 * @param count Count stored as a float at 0x90.
 * @param z Value stored at 0x88.
 * @param position Position copied to 0x30.
 * @param angle Angle in radians; its negated cosine and sine are stored too.
 * @param color Packed colour, one byte per channel.
 */
void FieldStreamEffect::setup_placement(float x, float y, u32 count, float z, const FieldVec4A* position, float angle, u32 color)
{
    length = x;
    radius = y;
    spawn_interval = count;
    speed = z;
    centre = *position;
    this->angle = angle;
    this->color = color;
    direction_z = -lib_cosine_degree9(angle);
    direction_x = lib_sine_degree9(angle);
}

/**
 * @brief Set the image model to primitive kind 2 without blending, and turn its fog off.
 * @param target The image model.
 */
void FieldStreamEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
}

/** @brief Destroy the object. */
FieldStreamEffect::~FieldStreamEffect()
{
}

void func_002B9FF0(void* object)
{
}

/**
 * @brief Store how far a grid's cells travel and the direction they flow in.
 * @param grid Grid to set up.
 * @param length Distance a cell travels before it fades.
 * @param direction_z Flow direction's z component.
 * @param direction_x Flow direction's x component.
 */
static inline void set_grid_placement(FieldStreamParticles* grid, float length, float direction_z, float direction_x)
{
    grid->length = length;
    grid->direction_z = direction_z;
    grid->direction_x = direction_x;
}

/** @brief Create a 3000-cell, two-column grid in the resident heap with the stream's length, direction and colour. */
void FieldStreamEffect::create_grid()
{
    FieldStreamParticles* grid = new (120, D_335A08) FieldStreamParticles;

    if (grid)
    {
        void* heap = resident_exchange_allocation_heap(0);
        grid->resize(3000, 2);
        resident_exchange_allocation_heap(heap);

        u32 color = this->color;

        set_grid_placement(grid, length, direction_z, direction_x);
        grid->red_scale = (float)(color & 0xFF) / 256.0f;
        grid->green_scale = (float)((color >> 8) & 0xFF) / 256.0f;
        grid->blue_scale = (float)((color >> 16) & 0xFF) / 256.0f;
        particle_grid = grid;
    }
}

s32 func_002BA1F0(void* object)
{
    return 0;
}

void func_002BA200(void* object)
{
}

float func_002BA210(void* object)
{
    return 100.0f;
}

void func_002BA220(void* object)
{
}

void func_002BA230(void* object)
{
}

void func_002BA240(void* object)
{
}

void func_002BA250(void* object)
{
}

void func_002BA260(void* object)
{
}

void func_002BA270(void* object)
{
}

s32 func_002BA280(void* object)
{
    return 0;
}

void func_002BA290(void* object)
{
}

void func_002BA2A0(void* object)
{
}

void func_002BA2B0(void* object)
{
}

s32 func_002BA2C0(void* object)
{
    return 0;
}

void func_002BA2D0(void* object)
{
}

void func_002BA2E0(void* object)
{
}

void func_002BA2F0(void* object)
{
}

void func_002BA300(void* object)
{
}

void func_002BA310(void* object)
{
}

s32 func_002BA320(void* object)
{
    return 0;
}

void func_002BA330(void* object)
{
}

s32 func_002BA340(void* object)
{
    return 0;
}

void func_002BA350(void* object)
{
}

float func_002BA360(void* object)
{
    return 0.0f;
}

void func_002BA370(void* object)
{
}

void func_002BA380(void* object)
{
}

s32 func_002BA390(void* object)
{
    return 0;
}

void func_002BA3A0(void* object)
{
}

s32 func_002BA3B0(void* object)
{
    return 0;
}

void func_002BA3C0(void* object)
{
}

float func_002BA3D0(void* object)
{
    return 0.0f;
}

void func_002BA3E0(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldStreamParticleArray::FieldStreamParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

u32 func_002BA450(void* object)
{
    return *(u32*)((u8*)object + 0x1C);
}

u32 func_002BA460(void* object)
{
    return *(u32*)((u8*)object + 0xC);
}

u32 func_002BA470(void* object)
{
    return *(u32*)((u8*)object + 0x10);
}

s32 func_002BA480(void* object)
{
    return 1;
}

s32 func_002BA490(void* object)
{
    return *(u32*)((u8*)object + 0x14) != 0;
}

void func_002BA4A0(void* object, const void* source)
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
void FieldStreamParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldStreamParticle>(this, rows, columns, D_3359F0);
}

FieldStreamParticle::FieldStreamParticle()
{
}

/** @brief Destroy the object. */
FieldStreamParticle::~FieldStreamParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldStreamParticleArray::~FieldStreamParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002BABF0(void* object)
{
    return 1.0f;
}
