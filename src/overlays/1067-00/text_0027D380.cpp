#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0027E520.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/text_00202240.h"

/** Partial listed object with a signed use count at offset 0x4D5. */
struct FieldCountedObject4D5
{
    u8 unk00[0x4D5];
    s8 unk4d5;
};


// TODO: Out of line in other units but inlined here, so it is only inline in this unit.
inline FieldClass152740::~FieldClass152740()
{
}

/** @brief Destroy the object through its base chain. */
FieldClass155810::~FieldClass155810()
{
}

void FieldClass155810::func_slot20()
{
    FieldClass152740::func_slot20();
    lib_object_detach_owner(this);
    func_001DD7B0();
}

void FieldClass155810::func_001DD7B0()
{
    if (unk14 != 0)
    {
        FieldCountedObject4D5* found = reinterpret_cast<FieldCountedObject4D5*>(
            func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, unk270, 0x10000));

        if (found != 0 && found->unk4d5 > 0)
        {
            found->unk4d5--;
        }
    }

    delete this;
}

/** 0x80-byte particle cell: position, colour, velocity, fade delay and size. */
struct FieldParticleCellD570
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
static inline FieldVec4A* field_particle_colour(FieldParticleCellD570* cell)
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
s32 FieldClass1558D0::func_slot18(s32 capacity, void* output)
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

        FieldParticleCellD570* cell = reinterpret_cast<FieldParticleCellD570*>(base14 + unk28 * 128);
        // TODO: Nothing reads this copy, but the target keeps it and its stack slot.
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        record->unk00.set(cell->position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        field_copy_vector(&record->unk20, FieldVec4B(0.0f, cell->size, cell->size, 0.0f));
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
                unk1C->reset(unk28);
            }
        }

        unk28++;
        processed += unk10;
    }

    return processed;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027D760);

/** @brief Update the base, then place the target at this object's position. */
void FieldClass155B40::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        FieldVec4A position = unk30;
        position.w = 10000.0f;
        *reinterpret_cast<FieldVec4B*>(&unk18->bounding_sphere) = position;
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
 * @param target Linked image model.
 */
void FieldClass155B40::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 0, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 7);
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
s32 FieldClass155B80::func_slot18(s32 capacity, void* output)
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

        FieldTrailCell* cell = reinterpret_cast<FieldTrailCell*>(base14 + unk28 * 80);
        FieldVec4B previous = cell->position;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* position = &cell->position;
        *position += *velocity * g_frame_seconds;
        FieldVec4B head;
        head = *position + *velocity * g_frame_seconds * 4.0f;
        record->unk00.set(head);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* attributes = &cell->colour;
        record->unk10.set(*attributes);
        field_copy_vector(&record->unk20, FieldVec4B(4.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        record++;
        record->unk00.set(previous);
        field_copy_vector(&record->unk10, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record->unk20, FieldVec4B(10.0f, 0.0f, 0.0f, 1.0f));
        record++;
        float alpha;

        if (!unk2c_0)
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
                unk1C->reset(unk28);
            }

            alpha = 2.0f * timer;
        }

        cell->colour.w = alpha;
        unk28++;
        processed += unk10;
    }

    return processed;
}

/** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
void FieldClass155D20::func_slot20()
{
    if (0.0f == g_frame_ticks)
    {
        return;
    }

    if (unk40 > 0.0f)
    {
        FieldTrailCell* cell = 0;
        s32 index = 0;
        FieldVec4A position = unk30;
        position.x += resident_random_range(-20, 20);
        position.y += resident_random_range(-20, 20);
        position.z += resident_random_range(-20, 20);
        unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &index);

        if (!cell)
        {
            return;
        }

        unk40 -= 60.0f * g_frame_seconds;

        if (unk40 <= 0.0f)
        {
            static_cast<FieldClass155B80*>(unk1c)->unk2c_0 = 1;
        }

        reinterpret_cast<FieldVec4A&>(cell->velocity) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        cell->colour = FieldVec4A(255.0f, 255.0f, 255.0f, 128.0f);
        cell->timer = 64.0f;
        cell->started = 1;
    }
    else if (!has_set_bits())
    {
        func_001DD7B0();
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

/** @brief Place the effect at the field focus, then run the base update and finish when bit 2 is set. */
void FieldClass155D20::update()
{
    if (!unk20_2)
    {
        FieldClass150F90* focus = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18);
        FieldVec4B offset(0.0f, -150.0f, 30.0f, 1.0f);
        FieldVec4A rotation = focus->unk30;
        LibMatrix44Value matrix;
        vu0_start_microprogram_720_vf5(&rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
        func_00433730(&matrix, &offset, &offset);
        reinterpret_cast<FieldVec4B&>(unk30) = field_add_xyz(offset, focus->unk20);
    }

    FieldClass154EF0::update();

    if (unk20_2)
    {
        func_slot20();
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog on, flags.
 * @param target Linked image model.
 */
void FieldClass155D20::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0027D380", func_0027E350);
