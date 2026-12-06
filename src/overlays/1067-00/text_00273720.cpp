#include "overlays/1067-00/text_00273720.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"

extern "C" void func_004D1320(LibRenderer* renderer);

FieldClass154F30::~FieldClass154F30()
{
}

u32 func_002737A0(void* object)
{
    return 0x3;
}

void func_002737B0(FieldClass154F30* object, const FieldFloatSourceAF0* source)
{
    object->unk28 = 0;
    object->unkE4 = source->unkAF0;
}

float func_002737C0(void* object)
{
    return 2500.0f;
}

bool func_002737E0(void* object)
{
    return true;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_002737F0);

FieldClass1550E8::FieldClass1550E8()
{
    unk70 = 0.0f;
    unk60 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldClass1550E8::~FieldClass1550E8()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00273C40);

void func_00273F20(void* object, s32 count, void* buffer, bool flag)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00273F30);

/** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
void FieldClass1552A0::update()
{
    if (!unk20_2)
    {
        if (g_field_context_ref->context->unk08->current_object)
        {
            func_slot34();
            unk20_2 = 1;
        }
    }
    else
    {
        if (unk20_0)
        {
            if (unk30.z > 0.0f)
            {
                unk30.z -= g_frame_ticks;
                return;
            }

            if (unk18 != 0)
            {
                unk18->update_transform_matrix();
            }

            for (s32 i = 0; i < 2; i++)
            {
                if (unk60[i] != 0)
                {
                    unk60[i]->update_transform_matrix();
                }
            }

            func_004D1320(static_cast<LibRenderer*>(g_renderer));

            for (s32 step = 0; step < func_slot24(); step++)
            {
                func_slot20();

                if (unk18 != 0 && !(unk18->draw_flags & 0x10))
                {
                    unk18->update();
                }

                for (s32 j = 0; j < 2; j++)
                {
                    if (unk60[j] != 0 && !(unk60[j]->draw_flags & 0x10))
                    {
                        unk60[j]->update();
                    }
                }
            }

            unk20_0 = 0;
        }

        func_slot20();
    }
}

/**
 * @brief Report the fixed value.
 * @return Always 240.
 */
s32 FieldClass1552A0::func_slot24()
{
    return 240;
}

/**
 * @brief Set up the linked image model: primitive valued by the sign of unk2c, fog on, flags, and FISP image 0.
 * @param target Linked image model.
 */
void FieldClass1552A0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, !(unk2c < 0.0f), 1, unk2c);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 0);
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00274CA0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00274F60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00275150);

s32 func_002751E0(void* object)
{
    return 7;
}

s32 func_002751F0(void* object)
{
    return 0;
}

s32 func_00275200(void* object)
{
    return 0;
}

extern "C" u8* func_00275210(FieldEmbeddedBuffer75210* object)
{
    if (object->unk618 != 0)
    {
        return &object->unk620;
    }

    return 0;
}

/** @brief Release both extra image models, then destroy the object. */
FieldClass1552A0::~FieldClass1552A0()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            func_0046B3F0(unk60[i]);

            if (unk60[i] != 0)
            {
                lib_object_detach_owner(unk60[i]);
                unk60[i]->destroy();
                unk60[i] = 0;
            }
        }
    }
}

/** @brief Release both extra image models, the linked image model and any unborrowed grid. */
void FieldClass1552A0::func_slot28()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            func_0046B3F0(unk60[i]);
        }

        if (unk60[i] != 0)
        {
            unk60[i]->destroy();
            unk60[i] = 0;
        }
    }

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

/**
 * @brief Set or clear bit 0 of the draw flags of every linked image model.
 * @param enabled Nonzero to set the flag.
 */
void FieldClass1552A0::func_slot3c(s32 enabled)
{
    s32 i;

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

    for (i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            if (enabled)
            {
                unk60[i]->draw_flags |= 1;
            }
            else
            {
                unk60[i]->draw_flags = unk60[i]->draw_flags & ~1;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00275490);

void func_00275AD0(FieldResourceOwner273720* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
    object->unk2C = header;
    object->unk30 = records;

    if (object->unk2C->frame_count == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_00275B10(void* object)
{
    return 0;
}

void func_00275B20(FieldClass1552E0* object)
{
}

float func_00275B30(FieldClass1552E0* object)
{
    return 100.0f;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B40(FieldClass1552E0* object, float value)
{
}

void func_00275B50(void* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B60(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B70(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B80(FieldClass1552E0* object, float value)
{
}

void func_00275B90(void* object)
{
}

s32 func_00275BA0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BB0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BC0(FieldClass1552E0* object, u8 value)
{
}

void func_00275BD0(void* object)
{
}

s32 func_00275BE0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BF0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C00(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C10(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C20(FieldClass1552E0* object, u8 value)
{
}

void func_00275C30(void* object)
{
}

s32 func_00275C40(void* object)
{
    return 0;
}

void func_00275C50(void* object)
{
}

s32 func_00275C60(void* object)
{
    return 0;
}

void func_00275C70(void* object, float value)
{
}

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275C80(FieldClass1552E0* object)
{
    return 0.0f;
}

void func_00275C90(void* object)
{
}

void func_00275CA0(void* object)
{
}

u8 func_00275CB0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CC0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Report the default byte value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00275CD0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CE0(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275CF0(FieldClass1552E0* object)
{
    return 0.0f;
}

void func_00275D00(void* object)
{
}

FieldClass1552E0::FieldClass1552E0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

FieldClass1550E8* func_00275D70(FieldClass1552E0* object, s32 index)
{
    return &object->unk14[index];
}

FieldObject154E60* func_00275D80(FieldClass1552E0* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

FieldBitset154E80* func_00275DA0(FieldClass1552E0* object)
{
    return object->unk1C;
}

s32 func_00275DB0(FieldClass1552E0* object)
{
    return object->unk0C;
}

s32 func_00275DC0(FieldClass1552E0* object)
{
    return object->unk10;
}

u32 func_00275DD0(FieldClass1552E0* object)
{
    return 0x20;
}

bool func_00275DE0(FieldClass1552E0* object)
{
    return object->unk14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00275DF0(FieldClass1552E0* object, const FieldClass1552E0* other)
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
void func_00275E30(FieldClass1552E0* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1550E8[rows + 2];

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
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1552E0::~FieldClass1552E0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00276460(FieldClass1552E0* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00276470);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00276480);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_00276490);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_002764A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_002764B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00273720", func_002764C0);
