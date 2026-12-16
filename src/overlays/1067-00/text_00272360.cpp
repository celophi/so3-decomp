#include "include_asm.h"
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/field_class_154EF0.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"


/** @brief Destroy the derived shape storage and release its owned base buffer. */
FieldClass154D20::~FieldClass154D20()
{
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Compute the curve's natural cubic spline coefficients into each point's z.
 *
 * The system is tridiagonal, so one forward pass eliminates the lower diagonal and one backward pass solves it.
 * @param object Curve owner with at least three points.
 */
void func_002723E0(FieldClass1514F8* object)
{
    s32 count = object->unk00;
    float* widths = new (0) float[count * 2];
    float* diagonal = widths + count;

    object->unk04[0].z = 0.0f;
    object->unk04[count - 1].z = 0.0f;

    for (s32 i = 0; i < count - 1; i++)
    {
        widths[i] = object->unk04[i + 1].x - object->unk04[i].x;
        diagonal[i + 1] = (object->unk04[i + 1].y - object->unk04[i].y) / widths[i];
    }

    object->unk04[1].z = diagonal[2] - diagonal[1] - widths[0] * object->unk04[0].z;
    diagonal[1] = 2.0f * (object->unk04[2].x - object->unk04[0].x);

    for (s32 i = 1; i < count - 2; i++)
    {
        float ratio = widths[i] / diagonal[i];
        object->unk04[i + 1].z = diagonal[i + 2] - diagonal[i + 1] - object->unk04[i].z * ratio;
        diagonal[i + 1] = 2.0f * (object->unk04[i + 2].x - object->unk04[i].x) - widths[i] * ratio;
    }

    object->unk04[count - 2].z -= widths[count - 2] * object->unk04[count - 1].z;

    for (s32 i = count - 2; i > 0; i--)
    {
        object->unk04[i].z = (object->unk04[i].z - widths[i] * object->unk04[i + 1].z) / diagonal[i];
    }

    delete widths;
}
#pragma pop

/**
 * @brief Evaluate the cubic curve using its neighboring stored points.
 * @param curve Curve owner containing the points and coefficients.
 * @param position Input position.
 * @return Curve value, or zero when fewer than two points are stored.
 */
extern "C" float func_00272820(FieldClass1514F8* curve, float position)
{
    s32 count = curve->unk00;

    if (count < 2)
    {
        return 0.0f;
    }

    s32 lower = 0;
    s32 upper = count - 1;

    while (lower < upper)
    {
        s32 middle = (s32)((float)(lower + upper) / 2.0f);

        if (curve->unk04[middle].x < position)
        {
            lower = middle + 1;
        }
        else
        {
            upper = middle;
        }
    }

    if (lower > 0)
    {
        lower--;
    }

    FieldVec4B* point = &curve->unk04[lower];
    float delta = position - point->x;
    float width = point[1].x - point->x;
    return point->y + delta * ((point[1].y - point->y) / width - width * (2.0f * point->z + point[1].z) +
                              delta * (3.0f * point->z + delta * (point[1].z - point->z) / width));
}

/**
 * @brief Append a component pair to the preallocated curve array.
 * @param object Curve owner with space for another point.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended point.
 */
extern "C" s32 func_00272950(FieldClass1514F8* object, float first, float second)
{
    object->unk04[object->unk00] = FieldVec4A(first, second, 0.0f, 1.0f);
    object->unk00++;
    return object->unk00 - 1;
}

void FieldClass154D50::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
}

void FieldClass154D50::func_002729B0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass154EF0::get_default_list_kind()
{
    return 4;
}

void FieldClass154EF0::func_001DD7B0()
{
    lib_object_detach_owner(this);

    if (!unk20_3)
    {
        func_slot28();
        resident_enqueue_object(g_resident_release_queues, this);
        unk20_3 = 1;
    }
}

s32 FieldClass154EF0::func_slot24()
{
    return 300;
}

void FieldClass154EF0::func_slot28()
{
    if (unk18 != 0)
    {
        func_0046B3F0(unk18);

        if (unk18 != 0)
        {
            unk18->destroy();
            unk18 = 0;
        }
    }

    if (unk1c != 0 && unk1c->unk08 == 0)
    {
        delete unk1c;
        unk1c = 0;
    }
}

// TODO: The game keeps its own copy of the Lib model's destroy here, next to the first field model handlers.
void LibObject1751A0::destroy()
{
    release_textures();
    LibColorModel::destroy();
}

void FieldClass154EF0::func_slot2c()
{
    unk20_2 = 0;
    unk20_0 = unk20_1;
}

void FieldClass154EF0::func_slot38()
{
    if (unk1c != 0)
    {
        unk1c->func_slot30()->clear();
    }
}

void FieldClass154EF0::func_slot3c(s32 enabled)
{
    if (unk18 != 0)
    {
        if (enabled)
        {
            unk18->draw_flags |= 1;
        }
        else
        {
            unk18->draw_flags = unk18->draw_flags & ~1;
        }
    }
}


s32 FieldClass154D50::func_00272D60()
{
    return -1;
}

/** @brief Destroy the object. */
FieldClass154E20::~FieldClass154E20()
{
}

void FieldClass154EF0::func_slot1c(LibObject1751A0* target)
{
}

void FieldClass154EF0::func_slot20()
{
}

FieldClass154E60::FieldClass154E60()
{
}


FieldClass154E60::~FieldClass154E60()
{
}

FieldBitset154E80::~FieldBitset154E80()
{
    if (!unk0C)
    {
        delete[] unk08;
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass154E90::get_default_list_kind()
{
    return 4;
}

/** @brief Release the listed objects, detach this node and queue it for release. */
void FieldClass154E90::func_001DD7B0()
{
    func_001DD730();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the field node and its secondary list. */
FieldClass154E90::~FieldClass154E90()
{
}

/** @brief Run every listed object's slot 0x2C handler. */
void FieldClass154E90::reset_objects()
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldClass154EF0*>(node)->func_slot2c();
    }
}

/** @brief Run every listed object's slot 0x38 handler. */
void FieldClass154E90::clear_objects()
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldClass154EF0*>(node)->func_slot38();
    }
}

/** @brief Release every listed object: flagged ones through slot 0x28, the rest through their release handler. */
void FieldClass154E90::release_objects()
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel)->unk08;

    for (;;)
    {
        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        FieldClass154EF0* object = static_cast<FieldClass154EF0*>(node);
        node = node->unk08;

        if (object->unk20_4)
        {
            object->func_slot28();
        }
        else
        {
            object->func_001DD7B0();
        }
    }
}

/**
 * @brief Pass a flag to every listed object's slot 0x3C handler.
 * @param enabled Flag to pass.
 */
void FieldClass154E90::enable_objects(s32 enabled)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldClass154EF0*>(node)->func_slot3c(enabled);
    }
}

/**
 * @brief Find the next listed object with a key.
 * @param key Key to look for.
 * @param after Object to continue after, or null to search from the start.
 * @return The object found, or null.
 */
FieldClass154EF0* FieldClass154E90::find_object(u32 key, FieldClass154EF0* after)
{
    FieldClass150060* node;

    if (after == 0)
    {
        node = reinterpret_cast<FieldClass150060*>(&sentinel);
    }
    else
    {
        node = after;
    }

    for (;;)
    {
        node = node->unk08;

        if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
        {
            break;
        }

        if (key == static_cast<FieldClass154EF0*>(node)->key)
        {
            return static_cast<FieldClass154EF0*>(node);
        }
    }

    return 0;
}

/** @brief Update the listed objects while a field object is current and the context isn't paused. */
void FieldClass154E90::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->unk08->current_object == 0 || context->unkdd.unk6 || context->unkdd.unk4)
    {
        return;
    }

    update_nodes();
}

/**
 * @brief Report whether any bit of the attached shape's bitset is set.
 * @return One when a bit is set, otherwise zero.
 */
s32 FieldClass154EF0::has_set_bits()
{
    if (unk1c != 0)
    {
        FieldBitset154E80* bits = unk1c->func_slot30();
        s32 words = bits->unk04;
        u64* word = bits->unk08;

        for (s32 i = 0; i < words; i++, word++)
        {
            if (!*word)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/** @brief Create the linked object once the field has a current object, then run the queued steps. */
void FieldClass154EF0::update()
{
    if (!unk20_2)
    {
        if (!g_field_context_ref->context->unk08->current_object)
        {
            return;
        }

        func_slot34();
        unk20_2 = 1;
    }

    if (unk20_0)
    {
        for (s32 i = 0; i < func_slot24(); i++)
        {
            func_slot20();

            if (unk18 != 0)
            {
                unk18->update();
            }
        }

        unk20_0 = 0;
    }
}

/**
 * @brief Create the grid, then a Lib image model on it, add the model to the renderer and set it up.
 * @return The linked object.
 */
LibObject1751A0* FieldClass154EF0::func_slot34()
{
    func_slot30();
    unk18 = new (0) LibObject1751A0;
    func_0046B480(unk18, reinterpret_cast<LibGridBase*>(unk1c));
    static_cast<LibRenderer*>(g_renderer)->append_node(unk18, -1);
    func_slot1c(unk18);
    return unk18;
}

FieldClass154EF0::~FieldClass154EF0()
{
    func_slot28();
}

/** @brief Start with no target or owner and every state bit clear. */
FieldClass154EF0::FieldClass154EF0()
{
    unk18 = 0;
    unk1c = 0;
    unk20_0 = 0;
    unk20_1 = 0;
    unk20_2 = 0;
    unk20_3 = 0;
    unk20_4 = 0;
}
