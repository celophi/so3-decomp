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

extern const char D_3359C8[];
extern const char D_3359B0[];

extern void* __vt__7LibLink;

extern u8 D_16CF78[];

extern u8 D_16D0B0[];

extern u8 D_174280[];

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Its xyz length.
 */
static inline float field_vector_length(const FieldVec4A* v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, v);
    return out.x;
}

/**
 * @brief Test whether an actor is in a state that raises no dust.
 * @param actor Actor to test.
 * @return Nonzero when one of the blocking actor flags is set.
 */
static inline s32 field_actor_dust_blocked(const FieldCharacterActor* actor)
{
    if (actor->actor_flags & (ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_FOOT_EFFECTS))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Test whether a list walk has come back to its head.
 * @param head List head.
 * @param current Current entry.
 * @return True at the head.
 */
static inline bool field_list_at_head(const FieldListLinks* head, const FieldListLinks* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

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

/** Partial receiver whose state flag is bit zero of the byte at offset 0x1C. */
struct FieldFlagByte1C
{
    u8 unk00[0x1C];
    u8 unk1c_0 : 1;
    u8 unk1c_1_7 : 7;
};

FieldFootstepDustParticles::~FieldFootstepDustParticles()
{
}

s32 func_002B6DE0(void* object)
{
    return 3;
}

void func_002B6DF0(void* object)
{
    *(u32*)((u8*)object + 0x28) = 0;
}

float func_002B6E00(void* object)
{
    return 2500.0f;
}

s32 func_002B6E20(void* object)
{
    return 1;
}

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFootstepDustParticles::fill_batch(s32 capacity, void* output)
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

        FieldFootstepDustParticle* cell = reinterpret_cast<FieldFootstepDustParticle*>(cells + cursor * sizeof(FieldFootstepDustParticle));
        record->position.set(cell->position);
        record->colour.set(cell->color);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        // TODO: Nothing loads vf1 first, so the bounds grow by whatever vf1 last held; I think the game dropped the load.
        vu0_extend_bounds_vf1();
        float alpha;

        if (cell->fading)
        {
            alpha = cell->alpha - 50.0f * g_frame_seconds;

            if (alpha <= 0.0f)
            {
                alpha = 0.0f;
                live_cells->reset(cursor);
            }
        }
        else
        {
            float current = cell->alpha;
            float limit = cell->alpha_limit;
            alpha = 400.0f * g_frame_seconds + current;

            if (!(alpha < limit))
            {
                cell->fading = 1;
                alpha = limit;
            }
        }

        cell->alpha = alpha;
        record->colour.w = alpha;
        // TODO: The game adds through FieldVec4B's operator, so I think the cell's position really is a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(cell->position) += cell->velocity * g_frame_seconds;
        float size = cell->size;
        size += 0.1f * g_frame_seconds;
        cell->size = size;
        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_002B7070(void* object)
{
}

/** The fields spawn_grey_cells fills in on each claimed 0x90-byte FieldFootstepDustParticle cell. */
struct FieldGreyDriftCell
{
    u8 unk00[0x20];
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4A velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/**
 * @brief Give a claimed cell its colour, a full size and a random peak alpha, and start it fading in from transparent.
 * @param cell Claimed cell.
 * @param colour Cell colour.
 */
static inline void fill_drift_cell(FieldGreyDriftCell* cell, const FieldVec4A& colour)
{
    cell->colour = colour;
    cell->size = 1.0f;
    cell->alpha_limit = resident_random_range(64, 128);
    cell->alpha = 0.0f;
    cell->fading = false;
}

/**
 * @brief Start a cell that a grid claim handed back.
 * @param claimed Claimed cell.
 * @param colour Cell colour.
 */
static inline void start_drift_cell(LibCommonGridCell* claimed, const FieldVec4A& colour)
{
    fill_drift_cell(reinterpret_cast<FieldGreyDriftCell*>(claimed), colour);
}

/**
 * @brief Spawn drifting grey cells at a point.
 * @param position Spawn point.
 * @param direction Base drift direction; x and z are scaled randomly and y is replaced.
 * @param count Number of cells to try to claim.
 */
void FieldEffect::spawn_grey_cells(const FieldVec4A* position, const FieldVec4A* direction, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        LibCommonGridCell* claimed;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(position), &claimed, &index) == -1)
        {
            continue;
        }

        FieldVec4A velocity;
        float shade = resident_random_range(0xAC, 0xFF);
        FieldVec4A colour(shade, shade, shade, 0.0f);
        start_drift_cell(claimed, colour);
        velocity = *direction;
        velocity.x *= resident_random_range(3, 12);
        velocity.y = resident_random_range(0, 20) / 10.0f;
        velocity.z *= resident_random_range(3, 12);
        reinterpret_cast<FieldGreyDriftCell*>(claimed)->velocity = velocity;
        reinterpret_cast<FieldGreyDriftCell*>(claimed)->size = resident_random_range(10, 60) / 100.0f;
    }
}

/**
 * @brief Run the effect update, then kick up dust behind the moving actors' feet: every 32 ticks of an actor's timer
 *        while it moves or is airborne, every 256 ticks while it stands.
 */
void FieldEffect::kick_up_dust()
{
    this->FieldEffect::update();

    if (!model_created)
    {
        return;
    }

    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (field_list_at_head(head, current))
        {
            break;
        }

        FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(current);

        if (!(actor->type_flags & FIELD_TYPE_CHARACTER))
        {
            continue;
        }

        LibTransformOwner* attachment =
            reinterpret_cast<LibTransformOwner*>(get_look_at_head(actor));

        u8 blocked = field_actor_dust_blocked(actor);

        if (blocked || !attachment || !actor->is_active())
        {
            continue;
        }

        s32 timer = (s32)actor->idle_time;
        float speed = field_vector_length(&actor->displacement);

        if (!(speed <= 208.33334f * g_frame_seconds && actor->blink_timer <= 0.0f))
        {
            if (timer & 0x1F)
            {
                continue;
            }
        }
        else if (timer & 0xFF)
        {
            continue;
        }

        FieldVec4A direction(resident_random_range(-50, 50) / 100.0f, 0.0f, resident_random_range(50, 100) / 100.0f, 1.0f);

        if (!attachment->matrix_ready)
        {
            attachment->update_transform_matrix();
        }

        LibMatrix44Value matrix;
        matrix.set(*attachment->get_transform_matrix());
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        lib_transform_vector(&matrix, &direction, &direction);
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        FieldVec4B position;
        const FieldVec4B& offset = FieldVec4B(3.0f, 0.0f, 13.0f, 1.0f);
        position.set(offset);
        matrix.set(*attachment->get_transform_matrix());
        lib_transform_vector(&matrix, &position, &position);
        spawn_grey_cells(reinterpret_cast<const FieldVec4A*>(&position), &direction, 2);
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

/**
 * @brief Update the controller: on the first update, create the footstep dust effect and add it to the field's
 *        effect list; if the allocation fails, try again next update.
 */
void FieldFootstepDustController::update()
{
    if (started)
    {
        return;
    }

    FieldFootstepDustEffect* effect = new FieldFootstepDustEffect;

    if (effect == 0)
    {
        return;
    }

    g_field_context_ref->context->effects->append_node(effect, -1);
    started = 1;
}

/** @brief Destroy the object. */
FieldFootstepDustEffect::~FieldFootstepDustEffect()
{
}

/** @brief Create a grid of 200 single-column cells. */
void FieldFootstepDustEffect::create_grid()
{
    FieldFootstepDustParticles* grid = new (84, D_3359C8) FieldFootstepDustParticles;

    if (grid)
    {
        grid->resize(200, 1);
        particle_grid = grid;
    }
}

FieldFootstepDustController::~FieldFootstepDustController()
{
}

void func_002B79A0(void* receiver)
{
    FieldFlagByte1C* object = (FieldFlagByte1C*)receiver;
    object->unk1c_0 = 0;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFootstepDustParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFootstepDustParticle>(this, capacity, output, preserve_row_vector);
}

void func_002B8040(FieldPointerValueState2C* object, const u8* source, u32 value)
{
    object->unk2c = source;
    object->unk30 = value;

    if (*object->unk2c == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_002B8080(void* object)
{
    return 0;
}

void func_002B8090(void* object)
{
}

float func_002B80A0(void* object)
{
    return 100.0f;
}

void func_002B80B0(void* object)
{
}

void func_002B80C0(void* object)
{
}

void func_002B80D0(void* object)
{
}

void func_002B80E0(void* object)
{
}

void func_002B80F0(void* object)
{
}

void func_002B8100(void* object)
{
}

s32 func_002B8110(void* object)
{
    return 0;
}

void func_002B8120(void* object)
{
}

void func_002B8130(void* object)
{
}

void func_002B8140(void* object)
{
}

s32 func_002B8150(void* object)
{
    return 0;
}

void func_002B8160(void* object)
{
}

void func_002B8170(void* object)
{
}

void func_002B8180(void* object)
{
}

void func_002B8190(void* object)
{
}

void func_002B81A0(void* object)
{
}

s32 func_002B81B0(void* object)
{
    return 0;
}

void func_002B81C0(void* object)
{
}

s32 func_002B81D0(void* object)
{
    return 0;
}

void func_002B81E0(void* object)
{
}

float func_002B81F0(void* object)
{
    return 0.0f;
}

void func_002B8200(void* object)
{
}

void func_002B8210(void* object)
{
}

s32 func_002B8220(void* object)
{
    return 0;
}

void func_002B8230(void* object)
{
}

s32 func_002B8240(void* object)
{
    return 0;
}

void func_002B8250(void* object)
{
}

float func_002B8260(void* object)
{
    return 0.0f;
}

void func_002B8270(void* object)
{
}

FieldFootstepDustParticleArray::FieldFootstepDustParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

FieldEntry90* func_002B82E0(const FieldEntryArray90At14* object, s32 index)
{
    return &object->entries[index];
}

u8* func_002B8300(const FieldIndexedStorage20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

u32 func_002B8320(void* object)
{
    return *(u32*)((u8*)object + 0x1C);
}

u32 func_002B8330(void* object)
{
    return *(u32*)((u8*)object + 0xC);
}

u32 func_002B8340(void* object)
{
    return *(u32*)((u8*)object + 0x10);
}

s32 func_002B8350(void* object)
{
    return 32;
}

s32 func_002B8360(void* object)
{
    return *(u32*)((u8*)object + 0x14) != 0;
}

void func_002B8370(void* object, const void* source)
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
void FieldFootstepDustParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldFootstepDustParticle>(this, rows, columns, D_3359B0);
}

FieldFootstepDustParticle::FieldFootstepDustParticle()
{
}

FieldFootstepDustParticle::~FieldFootstepDustParticle()
{
}

FieldFootstepDustParticleArray::~FieldFootstepDustParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float func_002B8AC0(void* object)
{
    return 1.0f;
}
