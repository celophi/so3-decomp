#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/glow_effects.h"

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).

FieldClass156C80::~FieldClass156C80()
{
}

u32 FieldObject156C80::func_00288640()
{
    return 3;
}

void FieldObject156C80::func_00288650(FieldFloatSourceAF0* actor)
{
    unk28 = 0;
}

float FieldObject156C80::func_00288660()
{
    return 2500.0f;
}

s32 FieldObject156C80::func_00288680()
{
    return 1;
}

/** 0x70-byte glow cell: position, colour, tail point, per-frame velocity, fade timer, size and flags. */
struct FieldGlowCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4B colour;
    FieldVec4B tail;
    FieldVec4B velocity;
    u8 unk50[0x10];
    float timer;
    float duration;
    float size;
    u8 trailing : 1;
    u8 floating : 1;
    u8 unk6c_2 : 6;
    u8 unk6d[3];
};

/**
 * @brief Get a glow's per-frame velocity.
 * @param cell Glow to read.
 * @return The glow's velocity.
 */
static inline FieldVec4B* field_glow_velocity(FieldGlowCell* cell)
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
s32 FieldClass156C80::func_slot18(s32 capacity, void* output)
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

        FieldGlowCell* cell = reinterpret_cast<FieldGlowCell*>(base14 + unk28 * 112);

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

        record[0].unk00.set(cell->position);
        vu0_load_vf1(&record[0].unk00);
        FieldVec4B* attributes = &cell->colour;
        record[0].unk10.set(*attributes);
        field_copy_vector(&record[0].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* tail = &cell->tail;
        record[1].unk00.set(*tail);
        field_copy_vector(&record[1].unk10, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record[1].unk20, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        FieldVec4B* colour = &cell->colour;
        float duration = cell->duration;
        colour->w = 128.0f * cell->timer / duration;
        float timer = cell->timer;
        cell->timer = timer - 60.0f * g_frame_seconds;

        if (cell->timer <= 0.0f)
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
    LibMatrix44Value matrix = func_004CE930(reinterpret_cast<const FieldVec4B&>(rotation));
    FieldGlowCell* cell = 0;
    s32 index = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (unk18->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
        {
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            func_00433730(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            func_00433730(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (unk18->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibClass174228**>(&cell), &index) != -1)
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

/** Partial FieldParticleEffect object with vtable D_156E20 in main data. */
class FieldClass156E20 : public FieldParticleEffect
{
public:
    /** @brief Start with key 7. */
    FieldClass156E20()
    {
        key = 7;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass156E20();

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
void FieldClass156E20::update()
{
    FieldEffect::update();

    if (unk20_2)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldClass156E20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

// TODO: The game inlines the whole FieldClass152740 constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/** @brief Release the object once the field exits; otherwise start the sound and fade, then follow the grid. */
void FieldClass156E60::update()
{
    if (g_field_context_ref->context->is_suspended)
    {
        release();
        return;
    }

    switch (unk44)
    {
    case 0:
        unk44++;

        if (!unk45_1)
        {
            FieldClass152740* sound = new (0) FieldClass152740;

            if (!sound)
            {
                return;
            }

            sound->place_sound(-1, &unk20, 0x168, 0x7F, -0x180, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
        }

        func_0020F230(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0x20FFFFFF, 0xFFFFFF, 0, 0, 0, 20.0f, 0.0f, 0.0f);
        break;
    case 1:
        if (unk40 != 0 && static_cast<FieldEffect*>(unk40)->unk20_2)
        {
            static_cast<FieldEffect*>(unk40)->burst_glows(&unk20, &unk30);
            unk44++;
        }

        break;
    case 2:
        if (unk45_0 && !static_cast<FieldEffect*>(unk40)->has_set_bits())
        {
            release();
        }

        break;
    }
}
#pragma pop

void FieldClass156E60::release()
{
    if (unk40 != 0)
    {
        lib_object_detach_owner(unk40);
        unk40->release();
        unk40 = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Create the child and add it to the context's object list. */
FieldClass156E60::FieldClass156E60()
{
    unk40 = new FieldClass156E20;

    if (unk40 == 0)
    {
        return;
    }

    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(unk40, -1);
    unk44 = 0;
    unk45_0 = 1;
    unk45_1 = 0;
}

FieldClass156E20::~FieldClass156E20()
{
}

void func_002892C0(void* object)
{
}

/** @brief Create the grid for this object. */
void FieldClass156E20::func_slot30()
{
    FieldClass156C80* grid = new (0) FieldClass156C80;

    if (grid)
    {
        grid->resize(150, 2);
        unk1c = grid;
    }
}

FieldClass156E60::~FieldClass156E60()
{
}

s32 func_00289430(void* object)
{
    return 4;
}

s32 func_00289440(void* object)
{
    return 0;
}

void func_00289450(FieldObject156D50* object)
{

}

float func_00289460(FieldObject156D50* object)
{
    return 100.0f;
}

void func_00289470(FieldObject156D50* object)
{

}

void func_00289480(FieldObject156D50* object, FieldGridFrameHeader* resource, FieldGridFrameRecord* records)
{

}

void func_00289490(void* object)
{
}

void func_002894A0(void* object)
{
}

void func_002894B0(void* object)
{
}

void func_002894C0(void* object)
{
}

s32 func_002894D0(FieldObject156D50* object)
{
    return 0;
}

void func_002894E0(void* object)
{
}

void func_002894F0(void* object)
{
}

void func_00289500(void* object)
{
}

s32 func_00289510(FieldObject156D50* object)
{
    return 0;
}

void func_00289520(void* object)
{
}

void func_00289530(void* object)
{
}

void func_00289540(void* object)
{
}

void func_00289550(void* object)
{
}

void func_00289560(void* object)
{
}

s32 func_00289570(void* object)
{
    return 0;
}

void func_00289580(void* object)
{
}

s32 func_00289590(void* object)
{
    return 0;
}

void func_002895A0(FieldObject156D50* object, float value)
{

}

float func_002895B0(FieldObject156D50* object)
{
    return 0.0f;
}

void func_002895C0(void* object)
{
}

void func_002895D0(void* object)
{
}

u8 func_002895E0(FieldObject156D50* object)
{
    return 0;
}

void func_002895F0(void* object)
{
}

s32 func_00289600(void* object)
{
    return 0;
}

void func_00289610(void* object)
{
}

float func_00289620(FieldObject156D50* object)
{
    return 0.0f;
}

void func_00289630(void* object)
{
}

FieldClass156E90::FieldClass156E90()
{
    unk04 = 0;
    base14 = 0;
    unk18 = 0;
    unk1C = 0;
    base20 = 0;
    unk24 = 0;
}

void* FieldClass156E90::row_at(s32 index)
{
    return base14 + index * 112;
}

void* FieldClass156E90::cell_at(s32 row, s32 column)
{
    return base20 + (row * (unk10 - 1) + column) * 0x40;
}

FieldGridBitset* FieldClass156E90::func_002896E0()
{
    return unk1C;
}

s32 FieldClass156E90::func_002896F0()
{
    return unk0C;
}

s32 FieldClass156E90::func_00289700()
{
    return unk10;
}

u32 FieldClass156E90::func_00289710()
{
    return 1;
}

s32 FieldClass156E90::func_00289720()
{
    return base14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldClass156E90::copy_settings(const FieldClass156E90* other)
{
    unk0C = other->unk0C;
    unk10 = other->unk10;
    resize(unk0C, unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldClass156E90::resize(s32 rows, s32 columns)
{
    base14 = 0;
    base20 = 0;
    delete[] unk18;
    unk18 = new (0) FieldClass156E80[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1C = new (0) FieldGridBitset(rows);

        if (unk1C == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1C->unk08 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1C = new (0) FieldGridBitset(rows);

        if (unk1C == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1C->unk08 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) FieldGridSubElement[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1C;
            unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        base14 = (u8*)(unk18 + 1);
    }

    if (unk24 != 0)
    {
        base20 = (u8*)(unk24 + 1);
    }

    unk0C = rows;
    unk10 = columns;
    unk1C->clear();
}

FieldClass156E80::FieldClass156E80()
{
    unk60 = 15.0f;
    unk64 = 15.0f;
    unk6C_0 = 0;
    unk6C_1 = 0;
}

FieldClass156E80::~FieldClass156E80()
{
}

FieldClass156E90::~FieldClass156E90()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float FieldClass156E90::func_00289EB0()
{
    return 1.0f;
}

/**
 * @brief Detach the object and add it to the resident release queue.
 * @param object Object to release.
 */
void func_00289EC0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}
