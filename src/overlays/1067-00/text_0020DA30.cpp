#include "include_asm.h"
#include "overlays/1067-00/text_0020DA30.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"

// This overlay only has an untyped view of the Lib entry tables these take.

/**
 * @brief Test the descriptor terminal flag.
 * @param shape Descriptor to test.
 * @return Whether the array ends here.
 */
static inline bool field_owner_is_last(const FieldShapeOwner18* shape)
{
    if (shape->unk0a & 0x20)
    {
        return true;
    }

    return false;
}


/**
 * @brief Create range-kind nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated descriptor array.
 */
extern "C" void func_0020DA30(FieldClass151640* object, FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if (shape->unk0b >= 0x40 && shape->unk0b < 0x7F && shape->unk04 && index != -1)
        {
            FieldClass151590* node = new (0) FieldClass151590;
            node->func_0020DBC0(shape, (FieldShapeData10*)object->FieldClass1515D0::unk00, index);
            object->unk178.append_node(node, -1);

            for (;; index++)
            {
                records[index].unk0c.unk00_4 = 1;

                if (records[index].unk0c.unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            func_0020DA30(object, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Bind the descriptor, shape data and starting record index.
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldClass1515B0::func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
}

/**
 * @brief Create a node for every record of each kind 0x80/0x81 descriptor's range that no node in the second list
 * covers yet, marking those records, then recurse into child descriptors.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated descriptor array.
 */
extern "C" void func_0020DBD0(FieldClass151640* object, FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if ((shape->unk0b == 0x80 || shape->unk0b == 0x81) && shape->unk04 && index != -1)
        {
            for (;; index++)
            {
                u8 missing = 1;
                FieldClass1515B0* node = (FieldClass1515B0*)&object->unk100;
                FieldShapeRecordInfo* info = &records[index].unk0c;

                for (;;)
                {
                    node = (FieldClass1515B0*)node->unk08;

                    if (!node || (FieldClass1515B0*)&object->unk100 == node)
                    {
                        break;
                    }

                    if (info->unk02 == node->unk14->unk0c[node->unk1c].unk0c.unk02)
                    {
                        missing = 0;
                        break;
                    }
                }

                if (missing)
                {
                    FieldClass151600* created = new (0) FieldClass151600;
                    created->func_0020DBC0(shape, (FieldShapeData10*)object->FieldClass1515D0::unk00, index);
                    object->unk100.append_node(created, -1);
                    info->unk00_4 = 1;
                }

                if (info->unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            func_0020DBD0(object, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Create each kind of shape node and optional animation attachments.
 * @param object Shape resource and destination lists.
 * @param context Optional context supplying the animation manager.
 */
extern "C" void func_0020DDD0(FieldClass151640* object, FieldContext26FF70* context)
{
    if (object->FieldClass1515D0::unk00)
    {
        func_0020DBD0(object, (FieldShapeOwner18*)((FieldShapeData30*)object->FieldClass1515D0::unk00 + 1));
        func_0020DA30(object, (FieldShapeOwner18*)((FieldShapeData30*)object->FieldClass1515D0::unk00 + 1));
        func_0020D810(object, (FieldShapeOwner18*)((FieldShapeData30*)object->FieldClass1515D0::unk00 + 1));

        if (context)
        {
            func_0020D5E0(object, context->unk8c, (FieldShapeOwner18*)((FieldShapeData30*)object->FieldClass1515D0::unk00 + 1));
        }
    }
}

/** @brief Update the attached shape-node list. */
void FieldClass151640::func_0020BDA0()
{
    unk88.update_nodes();
}

/**
 * @brief Refresh the named transforms of the receiver's attached shape entries.
 * @param object Shape resource containing the entries.
 */
extern "C" void func_0020DE80(FieldClass151640* object)
{
    FieldClass151620* node = reinterpret_cast<FieldClass151620*>(&object->FieldClass1502A0::sentinel);

    for (;;)
    {
        node = static_cast<FieldClass151620*>(node->unk08);

        if (reinterpret_cast<FieldClass151620*>(&object->FieldClass1502A0::sentinel) == node)
        {
            break;
        }

        memcpy_guess(node->unk84, node->unk84, 0x11);
        node->shape.unk04 = (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), node->unk84);
    }
}

/**
 * @brief Transfer every node from the source list into the shape resource's inherited list.
 * @param object Shape resource receiving the nodes.
 * @param source List supplying the nodes.
 */
extern "C" void func_0020DEF0(FieldClass151640* object, LibUpdateList* source)
{
    FieldClass150060* current;
    FieldClass150060* node = ((FieldClass150060*)source)->unk08;

    for (;;)
    {
        current = node;

        if (!node || (FieldClass150060*)source == node)
        {
            break;
        }

        node = node->unk08;
        lib_object_detach_owner(current);
        object->append_node(current, -1);
    }
}

/**
 * @brief Transfer every node from the shape resource's inherited list into another list.
 * @param object Shape resource supplying the nodes.
 * @param destination List receiving the nodes.
 */
extern "C" void func_0020DF80(FieldClass151640* object, LibUpdateList* destination)
{
    FieldClass150060* current;
    FieldClass150060* node = (reinterpret_cast<FieldClass150060*>(&object->FieldClass1502A0::sentinel))->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&object->FieldClass1502A0::sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        lib_object_detach_owner(current);
        destination->append_node(current, -1);
    }
}

/** @brief Detach and delete the nodes in the inherited shape list. */
void FieldClass151640::func_001DD730()
{
    FieldClass150060* current;
    FieldClass150060* node = (reinterpret_cast<FieldClass150060*>(&this->FieldClass1502A0::sentinel))->unk08;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldClass150060*>(&this->FieldClass1502A0::sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}

/**
 * @brief Detach and delete the optional shape node.
 * @param object Shape resource receiving the request.
 * @param node Node to remove, or null.
 */
extern "C" void func_0020E090(FieldClass151640* object, FieldListObject* node)
{
    if (node)
    {
        lib_object_detach_owner(node);
        node->func_001DD7B0();
    }
}

/**
 * @brief Append the shape entry and bind its optional animation attachment.
 * @param object Shape resource receiving the entry.
 * @param entry Entry supplying the descriptor and attachment back-pointer.
 * @return Created attachment, or null.
 */
extern "C" FieldClass151570* func_0020E0D0(FieldClass151640* object, FieldClass151620* entry)
{
    object->append_node(entry, -1);
    FieldClass151570* attachment = func_0020D5E0(object,
        ((FieldRoot26FF70*)g_field_context_ref->context->unk08->current_object)->unkD8->unk8c, &entry->shape);

    if (attachment)
    {
        attachment->unk20 = entry;
        entry->unk80 = attachment;
    }

    return attachment;
}

/** @brief Destroy the range-kind shape node and its inherited list state. */
FieldClass151590::~FieldClass151590()
{
}

/** @brief Destroy the specialized node and its inherited list state. */
FieldClass1515E0::~FieldClass1515E0()
{
}

/** @brief Destroy the matrix and plane shape node and its inherited list state. */
FieldClass151600::~FieldClass151600()
{
}

/** @brief Destroy all shape lists and the inherited resource storage. */
FieldClass151640::~FieldClass151640()
{
    func_001DD730();
    unk88.func_001DD730();
    unk100.func_001DD730();
    unk178.func_001DD730();
    unk1f0.func_001DD730();
}
