#include "include_asm.h"
#include "overlays/1067-00/text_0023D390.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/lib/counted_list.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"


/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D390(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3A0(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3B0(void* object)
{
}

/**
 * @brief Set bit zero of the receiver byte at offset 0x4B5.
 * @param object Receiver containing the flag byte.
 * @param value Value to assign to the bit.
 */
void func_0023D3C0(FieldFlags4B5* object, u8 value)
{
    object->bit0 = value;
}

/**
 * @brief Update bit five of the receiver byte when enabled.
 * @param object Receiver containing the flag byte.
 * @param value Bit is set when this value is zero.
 * @param enable Nonzero to update the bit.
 */
void func_0023D3E0(FieldFlags8C* object, u32 value, u32 enable)
{
    if (enable != 0)
    {
        object->bit5 = value ? 0 : 1;
    }
}

/**
 * @brief Copy a 128-bit value into the receiver when one is supplied.
 * @param object Receiver containing the destination slot.
 * @param value Optional aligned value to copy.
 */
void func_0023D420(FieldVectorSlot20* object, const unsigned __int128* value)
{
    if (value != 0)
    {
        object->value = *value;
    }
}

/** Shape side of a box test, as far as func_0023D440 reads it. */
struct FieldBoxShape23D440
{
    u8 unk00[4];
    LibTransform* transform;
};

/** Bounds side of a box test, with a pointer to its two corners. */
struct FieldBoxBounds23D440
{
    u8 unk00[0x18];
    FieldVec4A* corners;
};

/** 0xB0-byte box frame: a matrix, then the corner difference and sum moved by the shape's offset. */
struct FieldBoxFrame23D440
{
    LibMatrix44Value matrix;
    FieldVec4A extent;
    FieldVec4A centre;
    u8 unk60[0x50];
};

/**
 * @brief Add an offset's first three components to a vector, keeping its fourth.
 * @param vector Vector to move.
 * @param offset Offset to add.
 */
static inline void box_frame_move(FieldVec4A* vector, const LibVector4* offset)
{
    float x = vector->x;
    vector->x = x + offset->x;
    float y = vector->y;
    vector->y = y + offset->y;
    float z = vector->z;
    vector->z = z + offset->z;
    // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
    float w = vector->w;
    vector->w = w;
}

/**
 * @brief Fill a box frame from a shape's transform and a pair of corners.
 * @param frame Frame to fill.
 * @param shape Shape whose transform matrix goes through the VU0 microprogram at 0x2D0.
 * @param bounds Bounds with the two corners.
 * @param unused Not used.
 */
extern "C" void func_0023D440(FieldBoxFrame23D440* frame, FieldBoxShape23D440* shape, FieldBoxBounds23D440* bounds,
                              const FieldVec4A* unused)
{
    LibTransform* transform = shape->transform;
    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&frame->matrix);
    const FieldVec4A* high = &bounds->corners[1];
    const FieldVec4A* low = &bounds->corners[0];
    frame->extent.x = high->x - low->x;
    frame->extent.y = high->y - low->y;
    frame->extent.z = high->z - low->z;
    frame->extent.w = high->w;
    frame->centre.x = high->x + low->x;
    frame->centre.y = high->y + low->y;
    frame->centre.z = high->z + low->z;
    frame->centre.w = high->w;
    box_frame_move(&frame->extent, transform->get_offset_translation());
    box_frame_move(&frame->centre, transform->get_offset_translation());
}

/**
 * @brief Report whether a row holds at least two values of a reference triple before its first 0xFF.
 * @param object Receiver with the rows.
 * @param set Reference triple index.
 * @param row Row index.
 * @return One when at least two matches are found, otherwise zero.
 */
s32 func_0023D5D0(FieldRows66* object, s32 set, s32 row)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++)
    {
        s8 value = object->rows[row][i];

        if (value == 0xFF)
        {
            break;
        }

        if (value == D_3025B0[set][0])
        {
            count++;
        }

        if (value == D_3025B0[set][1])
        {
            count++;
        }

        if (value == D_3025B0[set][2])
        {
            count++;
        }

        if (count >= 2)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Report whether two rows together hold at least four values of a reference pair before their first 0xFF.
 * @param object Receiver with the rows.
 * @param rows Index of the pair of rows to search.
 * @param pair Index of the reference pair.
 * @return True when at least four matches are found.
 */
bool func_0023D680(FieldRows66* object, s32 rows, s32 pair)
{
    s8 count = 0;
    s8 first = D_302570[pair][0];
    s8 second = D_302570[pair][1];

    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 6; j++)
        {
            s8 value = object->rows[D_302570[rows][i]][j];

            if (value == 0xFF)
            {
                break;
            }

            if (first == value)
            {
                count++;
            }
            else if (second == value)
            {
                count++;
            }
        }
    }

    return count >= 4;
}

/**
 * @brief Set each corner flag whose three adjoining face flags are all set; clear flags are left as they are.
 * @param box Receiver holding the corner and face flags.
 */
void func_0023D750(FieldBoxFlags8A* box)
{
    if (box->faces[0])
    {
        if (box->faces[1])
        {
            if (box->faces[3])
            {
                box->corners[0] = 1;
            }

            if (box->faces[4])
            {
                box->corners[1] = 1;
            }
        }

        if (box->faces[2])
        {
            if (box->faces[3])
            {
                box->corners[4] = 1;
            }

            if (box->faces[4])
            {
                box->corners[5] = 1;
            }
        }
    }

    if (box->faces[5])
    {
        if (box->faces[1])
        {
            if (box->faces[3])
            {
                box->corners[2] = 1;
            }

            if (box->faces[4])
            {
                box->corners[3] = 1;
            }
        }

        if (box->faces[2])
        {
            if (box->faces[3])
            {
                box->corners[6] = 1;
            }

            if (box->faces[4])
            {
                box->corners[7] = 1;
            }
        }
    }
}

/**
 * @brief Draw a random offset in hundredths around zero.
 *
 * The difference stays unsigned when it is converted, so draws below 50 wrap to huge values instead of negative ones.
 * @return 0.01 times the random value modulo 100, minus 50.
 */
static inline float random_centered_hundredth()
{
    return 0.01f * (float)(field_random_spread(100) - 50);
}

/**
 * @brief Nudge a body by a small random push scaled by its rate, then refresh its transform and cached point.
 * @param object Body to nudge.
 */
extern "C" void func_0023D830(void* object)
{
    FieldClass153330* body = static_cast<FieldClass153330*>(object);

    body->func_0023D3C0(0);
    FieldVec4B push(random_centered_hundredth(), random_centered_hundredth(), random_centered_hundredth(), 1.0f);
    push *= body->unk4ac / 20000.0f;
    reinterpret_cast<FieldVec4B&>(body->unk310) += push;
    body->unk4b4 |= 0x20;
    static_cast<LibTransform*>(body->unk80)->update_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(body->unk4a0), &body->unk44c[4], body->unk44c + 0x14);
}

/**
 * @brief Report whether a list walk is back at the list's sentinel.
 * @param node Current node.
 * @param sentinel List sentinel.
 * @return True at the sentinel.
 */
static inline bool field_list_at_end(const LibListSentinel* node, const LibListSentinel* sentinel)
{
    if (sentinel == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
 *        each box shape, or the box around each sphere shape.
 * @param body Body owning the shapes.
 * @param min Receives the minimum corner.
 * @param max Receives the maximum corner.
 */
void func_0023DB10(FieldClass153330* body, FieldVec4A* min, FieldVec4A* max)
{
    FieldVec4A extent;
    const FieldVec4A& lowest = FieldVec4A(3.4028235e38f);
    *min = lowest;
    const FieldVec4A& highest = FieldVec4A(-3.4028235e38f);
    *max = highest;
    vu0_load_bounds_vf1_vf2(min, max);
    LibListSentinel* node = &body->unk3d0.sentinel;

    for (;;)
    {
        node = node->next;

        if (field_list_at_end(node, &body->unk3d0.sentinel))
        {
            break;
        }

        FieldClass150220* shape = reinterpret_cast<FieldClass150220*>(node);

        if (!shape->unk14[0])
        {
            FieldClass150250* box = static_cast<FieldClass150250*>(shape);
            box->func_001E73D0(*reinterpret_cast<const FieldMatrix44**>(body->unk4a0));

            for (s32 i = 0; i < 8; i++)
            {
                vu0_extend_bounds_vf1_vf2(&box->unkb0[i]);
            }
        }
        else
        {
            FieldClass1501F0* sphere = static_cast<FieldClass1501F0*>(shape);
            sphere->func_001E73D0(*reinterpret_cast<const FieldMatrix44**>(body->unk4a0));
            extent.x = sphere->unk1e0;
            extent.y = sphere->unk1e0;
            extent.z = sphere->unk1e0;
            vu0_extend_bounds_vf1_vf2_box(&sphere->unk1d0, &extent);
        }
    }

    vu0_store_bounds_vf1_vf2(min, max);
}
