#include "include_asm.h"
#include "overlays/1070-00/text_002C55D0.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00244310.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial Lib receiver with primary vtable at 0x17C610. */
class LibClass17C610 : public LibReceiver4DD1F0
{
public:
    LibClass17C610();

    virtual ~LibClass17C610();

    u32 unk210;
    u32 unk214;
};

void func_002CFA20(void* object);

void func_002CE8E0(void* object);
#include "overlays/lib/vector.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/menu_runtime.h"

void func_4815A0(void);

void func_481620(void);

extern void* D_001B66A0;
extern void* D_001B6694;

void func_002D7D00(void* object);

void func_002D7EA0(void* context, void* object);

void func_002D70E0(void* object);

void func_002D7E50(void* context, void* object);

void func_137F40(void* object, s32 start, s32 size);

extern void* g_quaternion_curve_track_pool;

void func_4F4840(void* object);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C55D0);

/**
 * @brief Test two triangles for overlap by separating axes.
 * @param object Passed to the projections.
 * @param first The first triangle's three vertices.
 * @param second The second triangle's three vertices.
 * @return One when no axis separates the triangles, otherwise zero.
 */
s32 func_002C5650(void* object, const FieldVec4A* const* first, const FieldVec4A* const* second)
{
    float first_min;
    float first_max;
    float second_min;
    float second_max;
    FieldVec4A first_normal;
    FieldVec4A second_normal;
    FieldVec4A first_distance;
    FieldVec4A lengths;
    FieldVec4A second_distance;
    FieldVec4A edge_axis;
    FieldVec4A first_axis;
    FieldVec4A second_axis;

    vu0_triangle_a_setup(first);
    vu0_store_triangle_a_plane(&first_distance, &first_normal);
    project_triangle(object, &first_normal, second, &second_min, &second_max);

    if (first_distance.x < second_min || !(first_distance.x <= second_max))
    {
        return 0;
    }

    vu0_triangle_b_setup(second, &second_normal);
    vu0_store_vf30(&lengths);

    if (!(lengths.x < 1e-6f * lengths.y))
    {
        vu0_triangle_b_distance(&second_distance);
        project_triangle(object, &second_normal, first, &first_min, &first_max);

        if (second_distance.x < first_min || !(second_distance.x <= first_max))
        {
            return 0;
        }

        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_b_edge_vf28(i);

            for (s32 j = 0; j < 3; j++)
            {
                vu0_select_a_edge_vf30(j);
                vu0_store_edge_cross(&edge_axis);
                project_triangle(object, &edge_axis, first, &first_min, &first_max);
                project_triangle(object, &edge_axis, second, &second_min, &second_max);

                if (first_max < second_min || second_max < first_min)
                {
                    return 0;
                }
            }
        }
    }
    else
    {
        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_a_edge_vf30(i);
            vu0_store_a_normal_cross(&first_axis);
            project_triangle(object, &first_axis, first, &first_min, &first_max);
            project_triangle(object, &first_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }

        for (s32 i = 0; i < 3; i++)
        {
            vu0_select_b_edge_vf30(i);
            vu0_store_b_normal_cross(&second_axis);
            project_triangle(object, &second_axis, first, &first_min, &first_max);
            project_triangle(object, &second_axis, second, &second_min, &second_max);

            if (first_max < second_min || second_max < first_min)
            {
                return 0;
            }
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C5AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C6330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C6F30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C7250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C7460);

/**
 * @brief Push the body with a surface grid: the cell value at its position, scaled by half the sampled height over
 * the body's rate, applied at the position's offset from the body.
 * @param position Position to sample.
 * @param grid Surface grid.
 */
void FieldRigidBody::push_with_surface_grid(const FieldVec4A* position, LibClass174C20* grid)
{
    float depth;
    FieldVec4B value;
    FieldVec4B offset;
    FieldVec4B force;
    float height = func_00451E30(grid, reinterpret_cast<const LibVector4*>(position), &depth, &value);

    offset = *reinterpret_cast<const FieldVec4B*>(position) - reinterpret_cast<const FieldVec4B&>(unk44c[0x14]);
    force = value * (0.5f * height / unk4a4);

    apply_force(&force, &offset, &value, 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C7720);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C7E30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C7F60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C84A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C8560);

/**
 * @brief Compute the velocity of a point on the body, with w set to one.
 * @param point Aligned point.
 * @param velocity Aligned vector receiving the velocity.
 */
void FieldRigidBody246B50::point_velocity(const LibVector4* point, LibVector4* velocity) const
{
    vu0_point_velocity(velocity, point, &centre, &angular_velocity, &linear_velocity);
    velocity->w = 1.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C8790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C9540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C9980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002C9AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CA1E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CA8F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __dt__14FieldRigidBodyFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CACA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CAEA0);

s32 func_002CAF30(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CAF40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CAFA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", step_move_1__16FieldClass153D50Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", step_move_3__16FieldClass153D50Fv);

void func_002CB620(void* object)
{
    u8* bytes = (u8*)object;
    *(FieldVec4B*)(bytes + 0x8F0) = *(const FieldVec4A*)(bytes + 0x290);
    *(FieldVec4B*)(bytes + 0x900) = *(const FieldVec4A*)(bytes + 0x2A0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", look_at__16FieldClass153D50FPC10FieldVec4Bfi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB710);

/**
 * @brief Invoke the callback at offset 0x10 on the receiver's field at 0x4C.
 * @param object Receiver containing the callback interface at offset 0x4C.
 */
void func_002CB7A0(void* object)
{
    FieldCallbackDispatch10* callback = *(FieldCallbackDispatch10**)((u8*)object + 0x4C);
    callback->callback();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB7D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB840);

void func_002CB980(FieldLinkedState* object, void* receiver, u32 value)
{
    object->unk24 = receiver;
    object->unk28 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CB990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CBA50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CBED0);

/**
 * @brief Report whether the heap has room: one 4000 KiB block, two 2000 KiB blocks, or one 2000 KiB block and two
 * thirds of 2000 KiB twice. Every probe block is freed again.
 * @param owner Unused.
 * @return 1 when one of the layouts fits.
 */
s32 func_002CC000(void* owner)
{
    void* third;
    void* second;
    void* first;
    void* whole = malloc_guess(0x3E8000);

    if (whole)
    {
        free_guess(whole);
        return 1;
    }

    first = malloc_guess(0x1F4000);
    second = malloc_guess(0x1F4000);

    if (first && second)
    {
        free_guess(first);
        free_guess(second);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    first = malloc_guess(0x1F4000);
    second = malloc_guess(0x14D555);
    third = malloc_guess(0x14D555);

    if (first && second && third)
    {
        free_guess(first);
        free_guess(second);
        free_guess(third);
        return 1;
    }

    if (first)
    {
        free_guess(first);
    }

    if (second)
    {
        free_guess(second);
    }

    if (third)
    {
        free_guess(third);
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC1C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC300);

void func_002CC6B0(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

void func_002CC6D0(unsigned __int128* vector)
{
    *vector = 0;
}

void func_002CC6E0(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

FieldVector* func_002CC6F0(FieldVector* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC800);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CC850);

void func_002CCB50(FieldVectorBits* value)
{
    value->bits = 0;
    value->vector.w = 1.0f;
}

/** Construct the receiver and clear its two observed fields. */
LibClass17C610::LibClass17C610()
{
    unk210 = 0;
    unk214 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CCBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CCD30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CCE40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __dt__16FieldClass153D50Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __dt__16FieldMenuRuntimeFv);

/**
 * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
 * @return True when all four were created.
 */
u8 FieldMenuOwner::create_systems()
{
    if (create_request_handler() == false)
    {
        return false;
    }

    if (create_menu_manager() == false)
    {
        return false;
    }

    if (create_buffer_slots() == false)
    {
        return false;
    }

    if (create_runtime() == false)
    {
        return false;
    }

    request_handler->unk24 = (u32)menu_manager;
    request_handler->buffer_slots = buffers;
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD4E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD5C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD660);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__14FieldMenuOwnerFiUi);

s32 func_002CD940(void* object)
{
    return 2;
}

void func_002CD950(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD970(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD990(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

s32 func_002CD9B0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD9C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD9D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CD9E0);

s32 func_002CDA70(void* object)
{
    return 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDA80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDB10);

bool FieldStateTargetOwner::field_is_state_target_active()
{
    FieldStateTarget* target = this->target;

    if (target == 0)
    {
        return false;
    }

    return target->first || target->second;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDBA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CDD20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE4F0);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002CE640(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE6C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CE8E0);

void func_002CEEB0(void* object)
{
    func_002CFA20(object);
    func_002CE8E0(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CEEE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CF990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002CFA20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D1AB0);

void field_clear_flags_5000(void* object)
{
    func_137F40((u8*)object + 0x184, 0, 4);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D1BA0);

s32 func_002D1C40(void* object)
{
    return 14;
}

void func_002D1C50(void)
{
    func_4F4840(g_quaternion_curve_track_pool);
}

void func_002D1C70(FieldRecordQueue* object, u32 value, u8 kind, u8 flag)
{
    if (object->unk31 < object->unk24)
    {
        FieldRecord1C* record = &object->unk1c[object->unk31];
        record->unk0c = -1;
        record->unk04 = 0;
        record->unk10 = 0;
        record->unk16_0 = 0;
        record->unk16_1 = 1;
        record->unk08_0 = 0;
        record->unk16_2 = 0;
        record->unk14 = 0;
        record->unk15 = 0;
        record = &object->unk1c[object->unk31];
        record->unk04 = value;
        record->unk08_0 = 1;
        object->unk1c[object->unk31].unk16_1 = flag;
        object->unk1c[object->unk31].unk16_0 = 1;
        object->unk1c[object->unk31].unk14 = object->unk31;
        object->unk1c[object->unk31].unk15 = kind;
        object->unk31++;
    }
}

s32 func_002D1DE0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D1E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__22FieldPooledScalarTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D22F0);

s32 func_002D2490(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D24F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2800);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__22FieldPooledVectorTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D28E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2950);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D29B0);

s32 func_002D2B50(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2BB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2EB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__26FieldPooledQuaternionTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2F80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D2FE0);

s32 func_002D3180(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D31E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__23FieldPooledHermiteTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3550);

s32 func_002D36F0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3A60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", __ct__29FieldPooledHermiteVectorTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3B90);

s32 func_002D3D30(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D3D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4080);

extern u8 D_17BB30[];
extern u8 D_17ACD0[];
extern u8 D_179540[];

struct FieldPrimaryVTableState
{
    void* vtable;
};

void* func_002D40E0(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8130(object);
    state->vtable = D_17BB30;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4120);

s32 func_002D42B0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4610);

void* func_002D4670(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8B70(object);
    state->vtable = D_17ACD0;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D46B0);

s32 func_002D4850(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D48B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4BC0);

void* func_002D4C20(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D7EF0(object);
    state->vtable = D_179540;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4C60);

void func_002D4E00(void)
{
    func_4815A0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4E20);

/**
 * @brief Clear the receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4E80(void* object)
{
    func_002D7D00(object);
    func_002D7EA0(D_001B66A0, object);
}

void func_002D4EB0(void)
{
    func_481620();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4ED0);

/**
 * @brief Reset receiver state, then update it through the shared context.
 * @param object Receiver to update.
 */
void func_002D4F30(void* object)
{
    func_002D70E0(object);
    func_002D7E50(D_001B6694, object);
}

struct ResetVector90_002C55D0 { u8 pad[0x90]; FieldVec4B value; };

void func_002D4F60(void* object)
{
    ((ResetVector90_002C55D0*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D6D10((FieldSequenceState20*)object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D4FA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", get_end_delta__14LibVectorTrackCFPv);

void func_002D5500(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_002D5520(void* object)
{
    *(u32*)((u8*)object + 0x48) = 0;
    func_002D71E0((FieldSequenceState10*)object);
}

void func_002D5540(void* object, float* result)
{
    float* values = *(float**)((u8*)object + 4);

    if (values != 0)
    {
        s16 count = *(s16*)((u8*)object + 0x18);
        *result = values[count * 2 - 1] - values[1];
    }
}

void func_002D5570(const FieldFloat4C* object, float* result)
{
    *result = object->unk4c;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002C55D0", func_002D5580);
