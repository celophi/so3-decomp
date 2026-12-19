#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"

void func_4EABF0(void);

void func_003189D0(void);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00315E30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003160A0);

s32 func_00316440(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316450);

/**
 * @brief Detach and release every occupied object slot.
 */
void FieldObjectSlotOwner::field_clear_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

/**
 * @brief Register every occupied object slot with the Lib object list.
 */
void FieldObjectSlotOwner::field_register_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(objects[i], LibUpdateList::DEFAULT_NODE_KIND);
        }
    }
}

/**
 * @brief Detach every occupied object slot from its current list.
 *
 * Keep the stored pointers and removal flags for later registration.
 */
void FieldObjectSlotOwner::field_detach_object_slots()
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] != 0)
        {
            lib_object_detach_owner(objects[i]);
        }
    }
}

void field_request_object_slot_removal(FieldMarkedObjectSlots* object, void* target)
{
    for (s32 index = 0; index < 32; index++)
    {
        if (object->unk18[index] == target)
        {
            object->unk98[index] = 1;
            return;
        }
    }
}

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool FieldObjectSlotOwner::field_add_object_slot(LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (objects[i] == 0)
        {
            objects[i] = object;
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
            pending_removal[i] = 0;
            return true;
        }
    }

    return false;
}

/** @brief Detach and release occupied slots marked for removal. */
void FieldObjectSlotOwner::update()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        if (pending_removal[i] != 0 && objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", __dt__20FieldObjectSlotOwnerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", __ct__20FieldObjectSlotOwnerFv);

void func_003169A0(FieldByteState60* object)
{
    object->draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

void func_00316A00(void)
{
    func_4EABF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316A50);

/**
 * @brief Invoke the receiver's callback while its fourth mark byte is clear.
 * @param object Receiver containing the mark bytes and callback vtable.
 */
void func_00316BF0(FieldMarkedObjectSlots* object)
{
    if (*(u32*)((u8*)object + 0x9C) == 0)
    {
        ((FieldCallbackDispatch10*)object)->callback();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316C30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316CF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00316E70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003171A0);

void shop_clear_purchases(FieldHalfwordBuckets* object)
{
    for (s32 index = 0; index < 750; index++)
    {
        object->unk2f0c[index] = 0;
    }

    object->unk2f04 = 0;
    object->unk2f08 = 0;
    object->unk2f0a = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317460);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317570);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003177E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317A30);

u16 shop_get_category_item(const FieldHalfwordBuckets* object, u8 category, u16 index)
{
    u16 value = 0;

    if (category < 8)
    {
        const FieldHalfwordBucket* bucket = object->buckets + category;

        if (index < bucket->count)
        {
            value = bucket->values[index];
        }
    }

    return value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317D20);

void func_00317FB0(void)
{
    func_003189D0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00317FD0);

/**
 * @brief Advance the category-one development target by one step.
 * @return One when the step produced an item, otherwise zero.
 */
s32 FieldNewItemTarget::advance_step()
{
    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        s32 roll = resident_random_below(100);
        s32 chance = talent - difficulty;

        if (roll < chance)
        {
            made_count++;
            result = 1;
        }

        reduce_remaining_amounts();
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318100);

u8 func_003186B0(const FieldLineTargets* object, u8 key)
{
    const u8 count = object->inventor_count;
    u8 result = 0;
    const FieldLineInventor* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (key == entry->column)
        {
            result = entry->state;
            break;
        }
    }

    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003187F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003189D0);

void func_00318A30(FieldLineTargets* object)
{
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++)
    {
        entry->inventor->work_state = 2;
        entry++;
    }
}

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param value Value to store.
 */
void FieldLineTargets::set_value_and_cost(u32 value)
{
    this->value = value;
    u32 base;
    s32 total;
    total = cost_percent;
    base = this->value;
    s32 percent = total + (resident_random_below(11) + 95);
    s32 cost = 0.5f + base * (float)percent / 100.0f;
    this->cost = cost > 0 ? cost : 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318B40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00318C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319060);

void func_00319150(void)
{
    func_003189D0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319170);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003192B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003194A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_003198C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319A10);

void func_00319B60(void)
{
    func_003189D0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319B80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319CD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_00319DE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A4C0);

void func_0031A5F0(FieldFloatPairState20* object, float first, float second)
{
    object->first = first;
    object->second = second;
    object->initialized = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A610);

void func_0031A6D0(FieldByteState45* object, void* unused, u8 value)
{
    object->unk45 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A6E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A770);

void func_0031A780(void* object, float first, float second, float third, float fourth, float fifth)
{
    u8* bytes = (u8*)object;
    bytes[0x5C] = 1;
    *(float*)(bytes + 0x64) = first;
    *(float*)(bytes + 0x68) = second;
    *(float*)(bytes + 0x6C) = third;
    *(float*)(bytes + 0x70) = fourth;
    *(float*)(bytes + 0x74) = fifth;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A7A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031A7F0);

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void func_0031A8C0(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height)
{
    if (object->display)
    {
        pitch *= -1.0f;
        height *= -1.0f;
        float forward_x = lib_cosine(yaw) * lib_cosine(pitch);
        float forward_y = lib_sine(pitch);
        float forward_z = lib_sine(yaw) * lib_cosine(pitch);
        float lift = height * lib_sine(pitch);
        float offset_y = height * lib_cosine(pitch);
        float offset_x = side * lib_sine(yaw) - lift * lib_cosine(yaw);
        float offset_z = side * -lib_cosine(yaw) - lift * lib_sine(yaw);
        LibVector4 position;
        position.x = offset_x + (object->model_position.x + forward_x * distance);
        position.y = offset_y + (object->model_position.y + forward_y * distance);
        position.z = offset_z + (object->model_position.z + forward_z * distance);
        object->look_at_target.set_translation(offset_x, offset_y, offset_z);
        object->look_at_target.transform_dirty = 1;
        object->look_at_target.matrix_ready = 0;
        object->look_at_target.unk51 = 0;
        ((LibCamera*)object->display)->set_translation_vector(&position);
    }
}

s32 func_0031AA60(const FieldSignedHalfAt14* object)
{
    return object->unk14 == 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031AA70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031AC20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031ADE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031AEF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B1B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031B6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031BA70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", func_0031BD50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", __dt__22FieldStatusModelWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00315E30", __ct__22FieldStatusModelWindowFv);
