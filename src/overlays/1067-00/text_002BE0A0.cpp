#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002BE0A0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002BEB60.h"
#include "overlays/1067-00/text_00200710.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/vector_inlines.h"


/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
extern "C" void func_002BE0A0(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
}

FieldClass159B60::~FieldClass159B60()
{
}

s32 func_002BE180(const FieldObject159B60* object)
{
    return 3;
}

void func_002BE190(FieldObject159B60* object)
{
    object->current = 0;
}

float func_002BE1A0(const FieldObject159B60* object)
{
    return 2500.0f;
}

u8 func_002BE1C0(const FieldObject159B60* object)
{
    return 1;
}

/** Drifting cell that FieldClass159B60's slot 0x18 advances. */
struct FieldDriftCell159B60
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4B velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass159B60::func_slot18(s32 capacity, void* output)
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

        FieldDriftCell159B60* cell = reinterpret_cast<FieldDriftCell159B60*>(unk14 + unk28 * 0x90);
        record->unk00.set(cell->position);
        record->unk10.set(cell->colour);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        // TODO: Nothing loads vf1 first, so the bounds grow by whatever vf1 last held; I think the game dropped the load.
        vu0_extend_bounds_vf1();
        float alpha;

        if (cell->fading)
        {
            alpha = cell->alpha - 50.0f * g_frame_seconds;

            if (alpha <= 0.0f)
            {
                alpha = 0.0f;
                unk1C->reset(unk28);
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
        record->unk10.w = alpha;
        cell->position += cell->velocity * g_frame_seconds;
        float size = cell->size;
        size += 0.1f * g_frame_seconds;
        cell->size = size;
        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

void func_002BE410(FieldObject159B60* object)
{
}

/** Grid cell fields func_002BE420 fills in. */
struct FieldDriftCell2BE420
{
    u8 unk00[0x20];
    FieldVec4A colour;
    u8 unk30[0x30];
    float unk60;
    s32 unk64;
    float unk68;
    u8 unk6c[4];
    FieldVec4A velocity;
    u8 unk80_0 : 1;
    u8 unk80_1_7 : 7;
};

/**
 * @brief Give a claimed cell its colour, a full scale and a random life.
 * @param cell Claimed cell.
 * @param colour Cell colour.
 */
static inline void fill_drift_cell(FieldDriftCell2BE420* cell, const FieldVec4A& colour)
{
    cell->colour = colour;
    cell->unk60 = 1.0f;
    cell->unk68 = resident_random_range(0x40, 0x80);
    cell->unk64 = 0;
    cell->unk80_0 = false;
}

// TODO: The cast only matches one inline level down (the cell pointer has to be numbered after the hoisted vector
// addresses), so I think the original went through two helpers here.
/**
 * @brief Start a cell that a grid claim handed back.
 * @param claimed Claimed cell.
 * @param colour Cell colour.
 */
static inline void start_drift_cell(LibClass174228* claimed, const FieldVec4A& colour)
{
    fill_drift_cell(reinterpret_cast<FieldDriftCell2BE420*>(claimed), colour);
}

/**
 * @brief Spawn drifting grey cells at a point.
 * @param object Field effect that owns the cell grid.
 * @param position Spawn point.
 * @param direction Base drift direction; x and z are scaled randomly and y is replaced.
 * @param count Number of cells to try to claim.
 */
extern "C" void func_002BE420(FieldClass154EF0* object, const FieldVec4A* position, const FieldVec4A* direction,
                              s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        LibClass174228* claimed;
        s32 value = 0;

        if (object->unk18->claim_cell(reinterpret_cast<const LibVector4*>(position), &claimed, &value) == -1)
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
        reinterpret_cast<FieldDriftCell2BE420*>(claimed)->velocity = velocity;
        reinterpret_cast<FieldDriftCell2BE420*>(claimed)->unk60 = resident_random_range(10, 60) / 100.0f;
    }
}

/**
 * @brief Test whether a list walk has come back to its head.
 * @param head List head.
 * @param current Current entry.
 * @return True at the head.
 */
static inline bool field_list_at_head(const FieldClass150060* head, const FieldClass150060* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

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
 * @return Nonzero when one of the blocking bits at offset 0x204 is set.
 */
static inline s32 field_actor_dust_blocked(const FieldClass152F00* actor)
{
    if (actor->unk204 & 0x80004)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Run the effect update, then kick up dust behind the moving actors' feet: every 32 ticks of an actor's timer
 *        while it moves or is airborne, every 256 ticks while it stands.
 * @param object Dust effect.
 */
extern "C" void func_002BE600(FieldClass154EF0* object)
{
    object->FieldClass154EF0::update();

    if (!object->unk20_2)
    {
        return;
    }

    FieldClass150060* head = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (field_list_at_head(head, current))
        {
            break;
        }

        FieldClass152F00* actor = static_cast<FieldClass152F00*>(current);

        if (!(actor->unk78 & 0x8))
        {
            continue;
        }

        LibTransformOwner* attachment =
            reinterpret_cast<LibTransformOwner*>(func_00232710(reinterpret_cast<FieldObject32710*>(actor)));

        u8 blocked = field_actor_dust_blocked(actor);

        if (blocked || !attachment || !actor->func_00204420())
        {
            continue;
        }

        s32 timer = (s32)actor->unk544;
        float speed = field_vector_length(&actor->unk180);

        if (!(speed <= 208.33334f * g_frame_seconds && actor->unk478 <= 0.0f))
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
        func_00433730(&matrix, &direction, &direction);
        direction.w = 1.0f;
        func_004CF640(&direction.x);
        FieldVec4B position;
        const FieldVec4B& offset = FieldVec4B(3.0f, 0.0f, 13.0f, 1.0f);
        position.set(offset);
        matrix.set(*attachment->get_transform_matrix());
        func_00433730(&matrix, &position, &position);
        func_002BE420(object, reinterpret_cast<const FieldVec4A*>(&position), &direction, 2);
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldClass159DD0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/**
 * @brief Update the controller: on the first update, create its grid object and add it to the field's list;
 * if the allocation fails, try again next update.
 */
void FieldClass159E10::update()
{
    if (unk1C_0)
    {
        return;
    }

    if (unk20 == 0)
    {
        unk20 = new FieldClass159DD0;

        if (unk20 == 0)
        {
            return;
        }

        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(unk20, -1);
    }

    unk1C_0 = 1;
}
