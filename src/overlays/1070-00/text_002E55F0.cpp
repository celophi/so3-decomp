#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"

void func_494D80(void* object);

extern u8 D_179D40[];
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

extern FieldContextRef* D_001B64B0;

void func_001E30E0(void* object, float value, s32 first, s32 second);

extern u8 D_329170[];

void func_001FDB60(void);

void func_001FD9E0(void* object);

void func_462CF0(void);

void func_001EEA50(void* object);

void func_4EABF0(void);

void func_4D7EB0(void* object);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial receiver whose flag byte is at offset 0x28. */
typedef struct FieldSetFlag28
{
    u8 unk00[0x28];
    u8 unk28_0 : 1;
    u8 unk28_1_7 : 7;
} FieldSetFlag28;

/** Partial receiver whose flag byte is at offset 0x50. */
typedef struct FieldSetFlag50
{
    u8 unk00[0x50];
    u8 unk50_0 : 1;
    u8 unk50_1_7 : 7;
} FieldSetFlag50;

/** Partial target with two observed float fields and an update byte. */
typedef struct FieldFloatPairTarget24
{
    u8 unk00[0x24];
    float unk24;
    float unk28;
    u8 unk2c[0x14];
    u8 unk40;
} FieldFloatPairTarget24;

/** Partial receiver with an optional mutable target at offset 0x30. */
typedef struct FieldFloatPairOwner30
{
    u8 unk00[0x30];
    FieldFloatPairTarget24* unk30;
} FieldFloatPairOwner30;

/** Partial receiver with three zeroed words at offsets 0x3C0, 0x3C4, and 0x3C8. */
struct FieldZeroState3C0
{
    u8 unk00[0x3C0];
    u32 unk3c0;
    u32 unk3c4;
    u32 unk3c8;
};

/**
 * @brief Refresh the shared context's object at offset 0x44.
 * @return One after the update call.
 */
s32 func_002E55F0(void)
{
    func_001E30E0(*(void**)((u8*)D_001B64B0->context + 0x44), 0.0f, 8, 2);
    return 1;
}

void func_002E5630(void* object)
{
}

void func_002E5640(void* object)
{
}

void func_002E5650(void* object)
{
}

void func_002E5660(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5760);

s32 func_002E5890(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E58A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldClass15AD40Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E59D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5E70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E5ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E60E0);

void func_002E62E0(FieldFloatResetState* object, u8 first, u8 second, u16 third, u16 fourth)
{
    object->unk26 = first;
    object->unk27 = second;
    object->unk1a = third;
    object->unk1c = fourth;
    object->unk08 = object->unk34;
    object->unk0c = object->unk38;
    object->unk22 = 0;
    object->unk28 = 0;
    object->unk2c = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", set_state__16FieldClass15AE70FUcUs);

void func_002E63D0(FieldByteTargetOwner10* object, u8 value)
{
    FieldByteTargetCB* target = object->unk10;

    if (target != 0)
    {
        target->unkCB = value;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E63F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E67B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__16FieldClass15AE70Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldClass15AE70Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6BA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6F50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E6FF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7070);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E70F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E73A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7420);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E74A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E75C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E76E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E77E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7AA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7B20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7BC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7D60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7DE0);

s32 func_002E7E60(void* object)
{
    return 3;
}

void field_queue_window_removal(void* object, s32 enabled)
{
    if (enabled != 0)
    {
        func_001EEA50((u8*)object + 0x30);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7EA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E7FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E8910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E8E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9210);

s32 func_002E9550(void* object, u8 value, s32 flags)
{
    u8* state = (u8*)object;
    state[0x18] = value;

    if (flags != 0)
    {
        *(u16*)(state + 0x1A) = flags;
    }
    else
    {
        *(u16*)(state + 0x1A) = 0;
    }

    u16 low_flags = (u16)flags;

    if ((low_flags & 8) != 0)
    {
        state[0x88] = 0;
    }
    else
    {
        state[0x88] = 1;
    }

    return 1;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002E9590(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__16FieldMenuManagerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldMenuManagerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E99F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9A90);

void func_002E9AF0(void* object)
{
    func_001FD9E0(object);
    func_4D7EB0(object);
    ((FieldCallbackDispatch10Local*)object)->callback();
}

void func_002E9B30(void)
{
    func_001FDB60();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9D20);

void func_002E9E80(FieldWordState20* object)
{
    object->unk20 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002E9E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA090);

void func_002EA0E0(FieldFlagOwner4C* object)
{
    if (object->unk4c != 0)
    {
        object->unk4c->unk4d_4 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA1E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EA480);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB7D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EB8C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBA20);

s32 func_002EBA30(void* object)
{
    return 14;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002EBA40(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_002EBA70(void* object)
{
}

/**
 * @brief Read the size of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored buffer size.
 */
s32 FieldBufferSlots::field_get_buffer_slot_size(s32 index) const
{
    return buffer_sizes[index];
}

/**
 * @brief Read the aligned pointer of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored aligned buffer pointer.
 */
void* FieldBufferSlots::field_get_aligned_buffer_slot(s32 index) const
{
    return aligned_buffers[index];
}

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 FieldBufferSlots::field_attach_buffer_slot(void* allocation, s32 size, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > 2)
    {
        return 0;
    }

    if (size <= 0)
    {
        return 0;
    }

    if (buffer_allocations[index] != 0)
    {
        return 0;
    }

    void*& buffer = buffer_allocations[index];
    buffer_sizes[index] = size;
    buffer = allocation;
    aligned_buffers[index] = (void*)(((u32)buffer + 127) & ~0x7F);
    return 1;
}

/**
 * @brief Find an indexed record by following relative offsets in the aligned resource allocation.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The record header, or null if the allocation or indexed record is absent.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (object->block_chain_allocation == 0)
    {
        return 0;
    }

    FieldResourceRecord* record = (FieldResourceRecord*)(((u32)object->block_chain_allocation + 127) & ~0x7F);

    for (s32 position = 0; ; position++)
    {
        if (position == index)
        {
            return record;
        }

        record = record->next_offset == 0 ? 0 : (FieldResourceRecord*)((u8*)record + record->next_offset);

        if (record == 0)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Store a size and install the allocation if the size is positive and the slot is empty.
 * @param allocation Allocation to install.
 * @param size Allocation size to store.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::field_attach_resource_chain(void* allocation, s32 size)
{
    block_chain_size = size;

    if (block_chain_size <= 0)
    {
        return 0;
    }

    if (block_chain_allocation != 0)
    {
        return 0;
    }

    block_chain_allocation = allocation;
    return 1;
}

void* field_get_aligned_allocation(const FieldBufferSlots* object, u8 index)
{
    if (index >= 64)
    {
        return 0;
    }

    return (void*)(((u32)object->allocations[index] + 127) & ~0x7F);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBC20);

/**
 * @brief Install an allocation into an empty table entry.
 * @param allocation Non-null allocation to install.
 * @param index Table index, from 0 through 63.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::field_attach_allocation(void* allocation, u8 index)
{
    if (allocation == 0)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (index >= 64)
    {
        return 0;
    }

    if (allocations[index] != 0)
    {
        return 0;
    }

    allocations[index] = allocation;
    return 1;
}

void* func_002EBD10(void)
{
    return D_329170;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__16FieldBufferSlotsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldBufferSlotsFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBF60);

void func_002EBFC0(void* object)
{
    FieldZeroState3C0* state = (FieldZeroState3C0*)object;
    func_0026FEB0(object);
    state->unk3c0 = 0;
    state->unk3c8 = 0;
    state->unk3c4 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EBFF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC7B0);

/**
 * @brief Detach and dispose of every node's occluder.
 */
void FieldOccluder::func_002D4A30()
{
    FieldOccluder* current = this;

    for (;;)
    {
        current = current->get_next();

        if (this == current)
        {
            break;
        }

        if (current->occluder == 0)
        {
            continue;
        }

        lib_object_detach_owner(current->occluder);
        current->occluder->destroy();
        current->occluder = 0;
    }
}

/**
 * @brief Detach and release every node with the given id.
 * @param id Id to remove.
 */
void FieldOccluder::release_by_id(s32 id)
{
    FieldOccluder* node;
    FieldOccluder* current = get_next();

    for (;;)
    {
        node = current;

        if (current == 0 || this == current)
        {
            break;
        }

        current = current->get_next();

        if (id == node->unk44)
        {
            lib_object_detach_owner(node);
            node->release();
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EC9C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ECB30);

s32 func_002ECBD0(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002ECBE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ECC10);

void func_002ECF10(void* object)
{
    ((u8*)object)[0x28] = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ECF20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ED100);

void func_002ED110(const void* object, float first, float second)
{
    const FieldFloatPairOwner30* state = (const FieldFloatPairOwner30*)object;
    FieldFloatPairTarget24* target = state->unk30;

    if (target != 0)
    {
        target->unk24 = first;
        target->unk28 = second;
        target->unk40 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ED140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__16FieldClass15B200Fv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldClass15B200FP12LibContainerUc);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002ED960);

void func_002EDBA0(void* object)
{
    ((u8*)object)[0x40] = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EDBB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EDC60);

void func_002EE2B0(void* object)
{
    *(u8*)((u8*)object + 0x40) = 1;
    func_462CF0();
}

void func_002EE2D0(FieldResetStateCC* object)
{
    object->unkcc = 0;
    object->unkd0 = 0;
    object->unk108 = 0;
    object->unk10c = 0;
    object->unk10e = 0;
    object->unk110 = 0;
    object->unk111 = 0;
    object->unk112 = 0;
    object->unk113 = 0;
    object->unk114 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE4C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", update_transform_matrix__16FieldClass15B270Fv);

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param angles Angles in radians about x, y and z.
 */
void FieldClass15B270::func_002D68F0(const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(unk250, 3).x = 0.0f;
    matrix_row_vector(unk250, 3).y = 0.0f;
    matrix_row_vector(unk250, 3).z = 0.0f;
    matrix_row_vector(unk250, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&unk250);
    unk290_1 = 1;
    transform_dirty = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__16FieldClass176230Fv);

void func_002EE900(void* object)
{
}

void func_002EE910(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EE9B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEF80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EEFE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF360);

void* func_002EF540(void* object)
{
    func_494D80(object);
    *(void**)object = D_179D40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 3;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF8C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EF980);

void func_002EFA60(void* object)
{
}

s32 func_002EFA70(const FieldResourceSlots* object, s32 index, FieldResourceStateValues* output)
{
    if ((object->unk12ac & 0x1) == 0)
    {
        return 0;
    }

    u64 first = object->unk10a8[index].unk00;
    u64 second = object->unk10a8[index].unk08;
    output->unk04 = (first >> 14) & 0x3F;
    output->unk05 = (first >> 20) & 0x3F;
    output->unk06 = (first >> 26) & 0xF;
    output->unk07 = (first >> 30) & 0xF;
    output->unk00 = first & 0x3FFF;
    output->unk02 = (second >> 37) & 0x3FFF;
    return 1;
}

s32 func_002EFAF0(FieldResourceSlots* object, void* resource, void* target)
{
    for (s32 index = 0; index < 16; index++)
    {
        if (object->unk10a8[index].unk10 == 0)
        {
            object->unk10a8[index].unk10 = resource;
            object->unk10a8[index].unk14 = target;
            return index;
        }
    }

    return -1;
}

/** Partial receiver with a one-bit flag at offset 0x12AC. */
struct FieldFlagAt12AC
{
    u8 pad00[0x12AC];
    u8 unk12ac_0 : 1;
    u8 unk12ac_1_7 : 7;
};

/**
 * @brief Set the receiver flag at offset 0x12AC and notify func_4EABF0.
 * @param object Receiver whose flag is updated.
 */
void func_002EFB40(FieldFlagAt12AC* object)
{
    object->unk12ac_0 = 1;
    func_4EABF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EFB70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002EFC20);

void func_002F0080(void* object)
{
}

void func_002F0090(void* object)
{
}

float func_002F00A0(void* object)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F00B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F01E0);

s32 func_002F02C0(void* object)
{
    return 5;
}

void func_002F02D0(void* object)
{
    ((u8*)object)[0x60] = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F02E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F02F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0360);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03B0);

s32 func_002F03C0(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F03D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F04A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F0590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F17F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F1960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F19B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F1A50);

void func_002F2080(FieldByteFlags70* object)
{
    object->unk70_2 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F20A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F21D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F21E0);

s32 func_002F2280(void* object)
{
    return 9;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F2290(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F22C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __as__20FieldTransformMotionFRC20FieldTransformMotion);

void func_002F2FD0(void* object)
{
    FieldSetFlag28* state = (FieldSetFlag28*)object;

    state->unk28_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F2FF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F32C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F33F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3400);

s32 func_002F34A0(void* object)
{
    return 14;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F34B0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F34E0);

void func_002F3C90(void* object)
{
    FieldSetFlag50* state = (FieldSetFlag50*)object;

    state->unk50_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3D80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F3F50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4010);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __dt__16FieldMotionTrackFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4330);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002F43C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_002F43F0(FieldResetState40* object)
{
    object->unk48 = 0;
    object->unk4c = -1;
    object->unk40 = 0;
    object->unk4e = -1;
    object->unk50 = -1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4410);

void func_002F4550(FieldFloatSequenceState* object, FieldFloatPairEntry* values, s32 count, float first, float second)
{
    object->unk90 = first;
    object->unk98 = second / first;
    object->unk9c = 0.0f;
    object->unk94 = 0.0f;
    object->unka4 = count;
    object->unka0 = values;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F45D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F47C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4AD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F4EC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", __ct__18FieldMotionKeyNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F5300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002E55F0", func_002F5470);
