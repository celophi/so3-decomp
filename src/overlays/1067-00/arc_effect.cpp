#include "include_asm.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"

struct FieldFloat2C
{
    u8 pad[0x2C];
    float value;
};

struct FieldEntry50
{
    u8 data[0x50];
};

struct FieldCollection50
{
    u8 pad[0x14];
    FieldEntry50* entries;
};

/** @brief Destroy the object. */
FieldClass15A040::~FieldClass15A040()
{
}

extern "C" int func_002C0550(void* object)
{
    return 3;
}

extern "C" void func_002C0560(FieldWord28* self)
{
    self->value = 0;
}

extern "C" float func_002C0570(const FieldFloat2C* self)
{
    return self->value;
}

extern "C" int func_002C0580(void* object)
{
    return 1;
}

extern "C" FieldCell40* func_002C0590(FieldGrid40* self, s32 row, s32 column)
{
    return &self->cells[row * (self->width - 1) + column];
}

extern "C" FieldEntry50* func_002C05B0(FieldCollection50* self, s32 index)
{
    return &self->entries[index];
}

/** Partial grid cell moved by func_002C0AF0: position at 0x10 and velocity at 0x30. */
struct FieldDriftCell
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};

/** Partial FieldClass15A040 row cell: position, colour, brightness, distance travelled, speed, size and a flag. */
struct FieldDriftParticle
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A colour;
    float brightness;
    float distance;
    float speed;
    float size;
    u8 unk40_0 : 1;
};

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldDriftParticle* particle)
{
    return &particle->colour;
}

// TODO: The no-op float casts and the separate colour pointer per channel are the only shapes I found that give the
// target's load order and registers; I think the original went through small helpers here.
/**
 * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
 *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
 *        retire the dark ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A040::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float step = g_frame_seconds * unk38;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldDriftParticle* particle = static_cast<FieldDriftParticle*>(row_at(unk28));
        FieldDriftCell* cell = static_cast<FieldDriftCell*>(cell_at(unk28, 0));
        reinterpret_cast<FieldVec4B&>(particle->position) += reinterpret_cast<const FieldVec4B&>(cell->velocity) * step;
        FieldVec4A trail = particle->position;
        trail.x += unk34 * static_cast<float>(particle->size);
        trail.z += unk30 * static_cast<float>(particle->size);
        cell->position = trail;
        record->unk00.set(particle->position);
        vu0_load_vf1(&record->unk00);
        record->unk10.set(*drift_colour(particle));
        field_copy_vector(&record->unk20, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].unk00, reinterpret_cast<const FieldVec4B&>(cell->position));
        record[1].unk10.set(*drift_colour(particle));
        field_copy_vector(&record[1].unk20, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));

        if (!particle->unk40_0)
        {
            bool full = true;
            FieldVec4A* red = &particle->colour;
            float limit = unk40 * static_cast<float>(particle->brightness);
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
            limit = unk44 * static_cast<float>(particle->brightness);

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
            limit = unk48 * static_cast<float>(particle->brightness);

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
                particle->unk40_0 = 1;
            }
        }

        if (unk50_0)
        {
            float size = 3200.0f * g_frame_seconds + static_cast<float>(particle->size);

            if (size <= 3000.0f)
            {
                particle->size = size;
            }
        }

        if (!(particle->size <= 6.0f) && !unk50_0)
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

        if (!(travelled < unk2c))
        {
            particle->unk40_0 = 1;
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
                unk1C->reset(unk28);
            }
        }

        record += unk10;
        unk28++;
        processed += unk10;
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
 * @brief Set a particle's colour to black with the given alpha.
 * @param particle Particle to update.
 * @param alpha Alpha component.
 */
static inline void set_drift_alpha(FieldDriftParticle* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldDriftParticle* particle, float brightness)
{
    particle->brightness = brightness;
}

/**
 * @brief Spawn the object's particles on a random arc around its position.
 *
 * Stops early when the grid has no free cell.
 * @param object Emitter.
 */
extern "C" void func_002C0AF0(FieldClass15A1E0* object)
{
    FieldDriftParticle* particle = 0;
    s32 index = 0;
    s32 count = static_cast<FieldClass15A040*>(object->unk1c)->unk38;

    for (s32 i = 0; i < count;)
    {
        FieldVec4B position;
        copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
        float half_width;
        float angle = 0.01f * resident_random_range(-314, 314);
        half_width = 0.5f * -object->unk80;
        float radius = object->unk84 * lib_cosine_degree9(angle);
        position.x = object->unk9c * half_width + object->unk98 * radius;
        position.y = object->unk84 * lib_sine_degree9(angle);
        position.z = object->unk98 * half_width - object->unk9c * radius;
        position += object->unk30;
        s32 slot = object->unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                                reinterpret_cast<LibClass174228**>(&particle), &index);

        if (slot == -1)
        {
            return;
        }

        FieldDriftCell* cell = static_cast<FieldDriftCell*>(object->unk1c->cell_at(slot, 0));
        cell->position = reinterpret_cast<const FieldVec4A&>(position);
        float scale = 0.01f * resident_random_range(80, 120);
        half_width = scale * object->unk88;
        position.x = object->unk9c * half_width;
        position.y = 0.0f;
        position.z = object->unk98 * half_width;
        cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
        particle->speed = drift_distance(position);
        set_drift_brightness(particle, resident_random_range(196, 255));
        FieldDriftParticle* claimed = particle;
        claimed->distance = 0.0f;
        claimed->size = 6.0f;
        claimed->unk40_0 = 0;
        set_drift_alpha(claimed, 128.0f);
        i++;
    }
}

/** @brief Update the base; spawn the first particles once, then on a timer, and fade the grid in or out. */
void FieldClass15A1E0::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        if (!(unka4 & 2))
        {
            unka4 |= 2;
            FieldVec4B position;
            position.w = 1.0f;
            FieldDriftParticle* particle = 0;
            s32 index = 0;
            float step = unk90 * (unk88 * g_frame_seconds);

            for (float offset = 0.0f; offset < unk80; offset += step)
            {
                copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                float angle = 0.01f * resident_random_range(-314, 314);
                float along = 0.5f * -unk80 + offset;
                float radius = unk84 * lib_cosine_degree9(angle);
                position.x = unk9c * along + unk98 * radius;
                position.y = unk84 * lib_sine_degree9(angle);
                position.z = unk98 * along - unk9c * radius;
                position += unk30;
                s32 slot = unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                             reinterpret_cast<LibClass174228**>(&particle), &index);

                if (slot == -1)
                {
                    break;
                }

                FieldDriftCell* cell = static_cast<FieldDriftCell*>(unk1c->cell_at(slot, 0));
                cell->position = reinterpret_cast<const FieldVec4A&>(position);
                float scale = 0.01f * resident_random_range(80, 120);
                along = scale * unk88;
                position.x = unk9c * along;
                position.y = 0.0f;
                position.z = unk98 * along;
                cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
                particle->speed = drift_distance(position);
                set_drift_brightness(particle, resident_random_range(196, 255));
                FieldDriftParticle* claimed = particle;
                claimed->distance = 0.0f;
                claimed->size = 6.0f;
                claimed->unk40_0 = 0;
                set_drift_alpha(claimed, 128.0f);
            }
        }

        float ticks = g_frame_ticks;
        unk94 -= ticks;

        if (unk94 <= 0.0f)
        {
            unk94 = unk90;
            func_002C0AF0(this);
        }

        ResidentContextObject38* context = g_field_context_ref->context->unk38;
        FieldClass15A040* grid = static_cast<FieldClass15A040*>(unk1c);

        if (!(unka4 & 1) && context->unk44c)
        {
            unka4 |= 1;
            grid->unk50_0 = 1;
        }

        if ((unka4 & 1) && !context->unk44c)
        {
            unka4 &= ~1;
            grid->unk50_0 = 0;
        }

        float scale = grid->unk38;

        if (unka4 & 1)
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

        grid->unk38 = scale;
    }
}

/**
 * @brief Set up the object's placement, count, angle and colour.
 * @param object Object to set up.
 * @param x Value stored at 0x80.
 * @param y Value stored at 0x84.
 * @param count Count stored as a float at 0x90.
 * @param z Value stored at 0x88.
 * @param position Position copied to 0x30.
 * @param angle Angle in radians; its negated cosine and sine are stored too.
 * @param color Packed colour, one byte per channel.
 */
extern "C" void func_002C1190(FieldClass15A1E0* object, float x, float y, u32 count, float z, const FieldVec4A* position, float angle, u32 color)
{
    object->unk80 = x;
    object->unk84 = y;
    object->unk90 = count;
    object->unk88 = z;
    object->unk30 = *position;
    object->unk8c = angle;
    object->unka0 = color;
    object->unk98 = -lib_cosine_degree9(angle);
    object->unk9c = lib_sine_degree9(angle);
}

/**
 * @brief Set the linked model to primitive kind 2 without blending, and turn its fog off.
 * @param target Linked model.
 */
void FieldClass15A1E0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Destroy the object. */
FieldClass15A1E0::~FieldClass15A1E0()
{
}

extern "C" void func_002C1370(void* object)
{
}

/**
 * @brief Store a grid's scale and placement.
 * @param grid Grid to set up.
 * @param scale Value stored at 0x2C.
 * @param x Value stored at 0x30.
 * @param y Value stored at 0x34.
 */
static inline void set_grid_placement(FieldClass15A040* grid, float scale, float x, float y)
{
    grid->unk2c = scale;
    grid->unk30 = x;
    grid->unk34 = y;
}

/** @brief Create a 3000-cell grid in the resident heap, with the placement and colour from this object. */
void FieldClass15A1E0::func_slot30()
{
    FieldClass15A040* grid = new (0) FieldClass15A040;

    if (grid)
    {
        void* heap = resident_exchange_allocation_heap(0);
        grid->resize(3000, 2);
        resident_exchange_allocation_heap(heap);

        u32 color = unka0;

        set_grid_placement(grid, unk80, unk98, unk9c);
        grid->unk40 = (float)(color & 0xFF) / 256.0f;
        grid->unk44 = (float)((color >> 8) & 0xFF) / 256.0f;
        grid->unk48 = (float)((color >> 16) & 0xFF) / 256.0f;
        unk1c = grid;
    }
}

extern "C" int func_002C1580(void* object)
{
    return 0;
}

extern "C" void func_002C1590(void* object)
{
}

extern "C" float func_002C15A0(void* object)
{
    return 100.0f;
}

extern "C" void func_002C15B0(void* object)
{
}

extern "C" void func_002C15C0(void* object)
{
}

extern "C" void func_002C15D0(void* object)
{
}

extern "C" void func_002C15E0(void* object)
{
}

extern "C" void func_002C15F0(void* object)
{
}

extern "C" void func_002C1600(void* object)
{
}

extern "C" int func_002C1610(void* object)
{
    return 0;
}

extern "C" void func_002C1620(void* object)
{
}

extern "C" void func_002C1630(void* object)
{
}

extern "C" void func_002C1640(void* object)
{
}

extern "C" int func_002C1650(void* object)
{
    return 0;
}

extern "C" void func_002C1660(void* object)
{
}

extern "C" void func_002C1670(void* object)
{
}

extern "C" void func_002C1680(void* object)
{
}

extern "C" void func_002C1690(void* object)
{
}

extern "C" void func_002C16A0(void* object)
{
}

extern "C" int func_002C16B0(void* object)
{
    return 0;
}

extern "C" void func_002C16C0(void* object)
{
}

extern "C" int func_002C16D0(void* object)
{
    return 0;
}

extern "C" void func_002C16E0(void* object)
{
}

extern "C" float func_002C16F0(void* object)
{
    return 0.0f;
}

extern "C" void func_002C1700(void* object)
{
}

extern "C" void func_002C1710(void* object)
{
}

extern "C" int func_002C1720(void* object)
{
    return 0;
}

extern "C" void func_002C1730(void* object)
{
}

extern "C" int func_002C1740(void* object)
{
    return 0;
}

extern "C" void func_002C1750(void* object)
{
}

extern "C" float func_002C1760(void* object)
{
    return 0.0f;
}

extern "C" void func_002C1770(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15A230::FieldClass15A230()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" u32 func_002C17E0(const FieldWord1C* object)
{
    return object->value;
}

extern "C" u32 func_002C17F0(const FieldWord0C* object)
{
    return object->value;
}

extern "C" u32 func_002C1800(const FieldWord10* object)
{
    return object->value;
}

extern "C" int func_002C1810(void* object)
{
    return 1;
}

extern "C" bool func_002C1820(const FieldWord14* object)
{
    return object->value != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002C1830(FieldClass15A230* object, const FieldClass15A230* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
extern "C" void func_002C1870(FieldClass15A230* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass15A220[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

/** @brief Construct the empty base. */
FieldClass15A220::FieldClass15A220()
{
}

/** @brief Destroy the object. */
FieldClass15A220::~FieldClass15A220()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15A230::~FieldClass15A230()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

extern "C" float func_002C1F70(void* object)
{
    return 1.0f;
}
