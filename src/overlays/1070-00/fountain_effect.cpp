#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/vector.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"

extern const char D_336288[];
extern const char D_336270[];

/** The fields FieldFountainParticles's pass reads from each 160-byte FieldFountainParticle cell. */
struct FieldFountainCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float growth;
    float delay;
    float alpha;
    float fade;
    u8 unk74[0xC];
    FieldVec4B velocity;
    FieldVec4B acceleration;
};

extern void* __vt__7LibLink;

extern u8 D_16CF78[];

extern u8 D_16D0B0[];

extern u8 D_1755D0[];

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
FieldFountainParticles::~FieldFountainParticles()
{
}

s32 func_002DB010(void* object)
{
    return 3;
}

void func_002DB020(FieldWordAt28* object)
{
    object->unk28 = 0;
}

float func_002DB030(void* object)
{
    return 2500.0f;
}

s32 func_002DB050(void* object)
{
    return 1;
}

/**
 * @brief Count a cell's delay down, then fade it out.
 * @param cell Cell to advance.
 * @return True once the cell is fully transparent.
 */
static inline bool fade_cell(FieldFountainCell* cell)
{
    bool retire = false;

    if (cell->delay > 0.0f)
    {
        float ticks = g_frame_ticks;
        cell->delay -= ticks;
    }
    else
    {
        float ticks = g_frame_ticks;
        cell->alpha -= cell->fade * ticks;

        if (cell->alpha <= 0.0f)
        {
            cell->alpha = 0.0f;
            retire = true;
        }

        cell->colour.w = cell->alpha;
    }

    return retire;
}

/**
 * @brief Move and grow the live cells, copy them into the output, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFountainParticles::fill_batch(s32 capacity, void* output)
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

        FieldFountainCell* cell = reinterpret_cast<FieldFountainCell*>(cells + cursor * sizeof(FieldFountainCell));
        vu0_add_scaled_xyz(&cell->velocity, &cell->acceleration, &cell->velocity, g_frame_seconds);
        FieldVec4B* origin = &cell->position;
        vu0_add_scaled_xyz(&cell->position, &cell->velocity, origin, g_frame_seconds);
        float ticks = g_frame_ticks;
        cell->size += cell->growth * ticks;
        bool retire = fade_cell(cell);
        FieldVec4B* position = &cell->position;
        record->position.set(*position);
        vu0_load_vf1(&record->position);
        FieldVec4A* colour = &cell->colour;
        record->colour.set(*colour);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        vu0_extend_bounds_vf1();

        if (retire)
        {
            live_cells->reset(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void func_002DB250(void* object)
{
}

/**
 * @brief Start a claimed cell moving and fading.
 * @param cell Claimed cell.
 * @param velocity Starting velocity.
 * @param acceleration Acceleration.
 * @param size Starting size.
 * @param growth Size added per tick.
 * @param delay Ticks before the fade starts.
 * @param alpha Starting alpha.
 * @param fade Alpha removed per tick.
 */
static inline void start_fading_cell(FieldFountainCell* cell, const FieldVec4A& velocity, const FieldVec4A& acceleration,
                                     float size, float growth, float delay, float alpha, float fade)
{
    reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
    reinterpret_cast<FieldVec4A&>(cell->acceleration) = acceleration;
    cell->size = size;
    cell->growth = growth;
    cell->delay = delay;
    cell->alpha = alpha;
    cell->fade = fade;
    cell->colour.w = cell->alpha;
}

/** @brief Update the base; until the lifetime runs out, claim a cell per interval and send it off in a random direction. */
void FieldFountainEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        if (settings.lifetime <= 0.0f)
        {
            if (!has_set_bits())
            {
                release();
            }

            return;
        }

        settings.lifetime -= g_frame_ticks;
        emit_timer += g_frame_ticks;

        if (emit_timer < settings.emit_interval)
        {
            return;
        }

        u32 color = settings.color;
        FieldVec4A colour(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 128.0f);

        while (emit_timer > 0.0f)
        {
            LibCommonGridCell* claimed;
            s32 index = 0;

            if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), &claimed, &index) != -1)
            {
                reinterpret_cast<FieldFountainCell*>(claimed)->colour = colour;
                float alpha = ((u32)settings.color >> 24) * random_hundredths(90, 110);
                float fade = alpha / settings.fade_time;
                FieldVec4A direction(0.0f, 0.0f, 0.0f, 1.0f);
                float angle = random_angle();
                direction.x = lib_cosine_degree9(angle);
                direction.y = 0.01f * (field_random_spread(20) + 90);
                direction.z = lib_sine_degree9(angle);
                lib_transform_vector(&rotation_row0, &direction, &direction);
                lib_normalize4(&direction.x);
                FieldVec4A velocity;
                velocity.x = direction.x * settings.speed;
                velocity.y = direction.y * settings.rise_speed;
                velocity.z = direction.z * settings.speed;
                FieldVec4A acceleration;
                acceleration.x = direction.x * settings.acceleration;
                acceleration.y = direction.y * settings.rise_acceleration;
                acceleration.z = direction.z * settings.acceleration;
                start_fading_cell(reinterpret_cast<FieldFountainCell*>(claimed), velocity, acceleration, settings.size,
                                  settings.growth, settings.fade_delay, alpha, fade);
            }

            emit_timer -= settings.emit_interval;
        }
    }
}

/**
 * @brief Set up the image model: primitive, fog off, flags, and the FISP image the settings select.
 * @param target The image model.
 */
void FieldFountainEffect::setup_model(LibImageModel* target)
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
        u32 image;

        switch ((u8)settings.image_kind)
        {
        case 0:
            image = 1;
            break;
        case 1:
            image = 5;
            break;
        default:
            image = 4;
            break;
        }

        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), image);
    }
}

/** @brief Destroy the object. */
FieldFountainEffect::~FieldFountainEffect()
{
}

/** @brief Create a grid big enough for every cell alive at once, capped at 500 cells. */
void FieldFountainEffect::create_grid()
{
    FieldFountainParticles* grid = new (85, D_336288) FieldFountainParticles;

    if (grid)
    {
        s32 count = (settings.fade_delay + settings.fade_time) / settings.emit_interval;

        if (count > 500)
        {
            count = 500;
        }

        grid->resize(count, 1);
        particle_grid = grid;
    }
}

void func_002DB9D0(FieldPointerValueState2C* object, const u8* source, u32 value)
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

s32 func_002DBA10(void* object)
{
    return 0;
}

void func_002DBA20(void* object)
{
}

float func_002DBA30(void* object)
{
    return 100.0f;
}

void func_002DBA40(void* object)
{
}

void func_002DBA50(void* object)
{
}

void func_002DBA60(void* object)
{
}

void func_002DBA70(void* object)
{
}

void func_002DBA80(void* object)
{
}

void func_002DBA90(void* object)
{
}

s32 func_002DBAA0(void* object)
{
    return 0;
}

void func_002DBAB0(void* object)
{
}

void func_002DBAC0(void* object)
{
}

void func_002DBAD0(void* object)
{
}

s32 func_002DBAE0(void* object)
{
    return 0;
}

void func_002DBAF0(void* object)
{
}

void func_002DBB00(void* object)
{
}

void func_002DBB10(void* object)
{
}

void func_002DBB20(void* object)
{
}

void func_002DBB30(void* object)
{
}

s32 func_002DBB40(void* object)
{
    return 0;
}

void func_002DBB50(void* object)
{
}

s32 func_002DBB60(void* object)
{
    return 0;
}

void func_002DBB70(void* object)
{
}

float func_002DBB80(void* object)
{
    return 0.0f;
}

void func_002DBB90(void* object)
{
}

void func_002DBBA0(void* object)
{
}

s32 func_002DBBB0(void* object)
{
    return 0;
}

void func_002DBBC0(void* object)
{
}

s32 func_002DBBD0(void* object)
{
    return 0;
}

void func_002DBBE0(void* object)
{
}

float func_002DBBF0(void* object)
{
    return 0.0f;
}

void func_002DBC00(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldFountainParticleArray::FieldFountainParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

FieldEntryA0* func_002DBC70(const FieldEntryArray14* object, s32 index)
{
    return &object->entries[index];
}

u8* func_002DBC90(const FieldIndexedStorageAt20* object, s32 row, s32 column)
{
    s32 index = row * (object->count - 1) + column;
    return object->data + (index << 6);
}

u32 func_002DBCB0(const FieldWordsAt0C10and1C* object)
{
    return object->unk1c;
}

u32 func_002DBCC0(const FieldWordsAt0C10and1C* object)
{
    return object->unk0c;
}

u32 func_002DBCD0(const FieldWordsAt0C10and1C* object)
{
    return object->unk10;
}

s32 func_002DBCE0(void* object)
{
    return 32;
}

s32 func_002DBCF0(const FieldWordAt14* object)
{
    return object->unk14 != 0;
}

void func_002DBD00(void* object, const void* source)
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
void FieldFountainParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldFountainParticle>(this, rows, columns, D_336270);
}

FieldFountainParticle::FieldFountainParticle()
{
}

/** @brief Destroy the object. */
FieldFountainParticle::~FieldFountainParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldFountainParticleArray::~FieldFountainParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFountainParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFountainParticle>(this, capacity, output, preserve_row_vector);
}

float func_002DCAD0(void* object)
{
    return 1.0f;
}
