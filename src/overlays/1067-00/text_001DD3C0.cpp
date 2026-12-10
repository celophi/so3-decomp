#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/field_delta.h"
#include "vu0.h"


/** @brief Report whether node is the list head, ending a circular walk. */
static inline bool is_list_head(const void* head, const void* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Report whether area equals the item's area word, or the context default when it is -1. */
static inline bool same_area(s32 area, const FieldClass152FE0* item)
{
    s32 item_area = item->unk694 == -1 ? g_field_context_ref->context->unkaa : item->unk694;
    return item_area == area;
}

/** @brief Report whether kind equals the item's kind byte at offset 0x69C. */
static inline bool same_kind(u8 kind, const FieldClass152FE0* item)
{
    return item->unk69c == kind;
}

void FieldClass1DD400::func_001DD400()
{
}

/** @brief Default handler that performs no work. */
void FieldListObject::func_001DD410()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass14FE30::get_default_list_kind()
{
    return 4;
}

FieldClass14FE30::~FieldClass14FE30()
{
    lib_object_detach_owner(&unkA0);
}

void func_001DD570(FieldFlaggedListObject* list)
{
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if (node->unk78 & 8)
        {
            func_002379A0(reinterpret_cast<FieldClass152F00*>(node), 1);
        }
    }
}

void func_001DD5E0(FieldClass150060* list)
{
    void* entries[0x20];
    FieldClass150060* link = list;

    for (;;)
    {
        link = link->unk08;

        if (!link || list == link)
        {
            break;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(link);

        if ((object->unk78 & 0x8) && object->func_00204420())
        {
            LibEntryManager* table = (LibEntryManager*)object->unk7c;

            if (table)
            {
                s32 count = 0;
                void* entry = lib_find_renderable_entry(table, 0);

                while (entry && count < 0x20)
                {
                    entries[count++] = entry;
                    entry = lib_find_next_renderable_entry(table, entry);
                }

                if (count > 0)
                {
                    func_004D4010(g_renderer, count, entries);
                }
            }
        }
    }
}

void func_001DD6E0(FieldFlaggedListObject* list)
{
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if (node->unk78 & 2)
        {
            node->unk208 = 0;
        }
    }
}

void FieldClass1502A0::func_001DD730()
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
    FieldClass150060* current;
    FieldClass150060* node = list->unk08;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->unk08;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}

/** @brief Delete the node through its virtual destructor. */
void FieldListObject::func_001DD7B0()
{
    delete this;
}

void func_001DD860(FieldClass150060* list)
{
    FieldClass150F90* current;
    FieldClass150060* node = list->unk08;

    for (;;)
    {
        current = static_cast<FieldClass150F90*>(node);

        if (!node || list == node)
        {
            break;
        }

        node = node->unk08;

        if (current->unk78 & 0x400)
        {
            static_cast<FieldClass153330*>(current)->func_0023DE90(1);
        }
        else if (current->unk78 & 0x20000)
        {
            lib_object_detach_owner(current);
            current->func_001DD7B0();
        }
        else if (current->unk78 & 0x20)
        {
            FieldClass152FE0* actor = static_cast<FieldClass152FE0*>(current);

            if (!actor->test_unk148())
            {
                actor->func_00205710(reinterpret_cast<const FieldVec4A*>(&actor->unk670));
            }
        }
    }

    FieldHeldObject20* holder = D_001B645C;

    if (holder)
    {
        func_0027E7D0(holder);
        holder->unk250 = 0;
    }
}

void FieldClass152F00::func_00205710(const FieldVec4A* value)
{
    FieldClass150EB0::func_00205710(value);
    unk530 = *value;
}

void func_001DD9A0(FieldClass150060* list, s8 mode, s32 arg)
{
    FieldClass150060* link = list;

    if (mode >= 2)
    {
        for (;;)
        {
            link = link->unk08;

            if (list == link)
            {
                break;
            }

            FieldClass150F90* object = static_cast<FieldClass150F90*>(link);

            if ((object->unk78 & 0x20002) && !object->test_unk70(0x80000000))
            {
                object->func_00204370(!object->unk8c_5, 0);
                object->func_002042A0(!object->unk8c_6);

                if (object->unk78 & 0x10)
                {
                    FieldClass152350* actor = static_cast<FieldClass152350*>(object);
                    func_00220150(actor, actor->unk6d2_4);
                }
            }
        }
    }
    else
    {
        for (;;)
        {
            link = link->unk08;

            if (!link || list == link)
            {
                break;
            }

            FieldClass150F90* object = static_cast<FieldClass150F90*>(link);

            if ((object->unk78 & 0x20002) && !object->test_unk70(0x80000000))
            {
                object->func_00204370(mode, arg);
            }
        }
    }
}

void FieldClass14FE30::func_001DDB30(void* arg)
{
    FieldFlaggedListObject* list = reinterpret_cast<FieldFlaggedListObject*>(this);
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if (node->unk78 & 2)
        {
            func_00227130(node);
        }
    }
}

/**
 * @brief Test the listed type-0x1 objects other than self with func_0045BD20.
 *
 * Objects with type bit 0x10000 but not 0x200, failing func_00204420, with bit 3
 * at offset 0x204 set, or without an object at offset 0xA8 are skipped.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param self Object to skip; nothing is tested when bit 22 at its offset 0x204 is set.
 * @param arg0 First argument passed to func_0045BD20.
 * @param arg1 Second argument passed to func_0045BD20.
 * @return 1 when a test succeeds, otherwise 0.
 */
s32 func_001DDBA0(FieldClass150060* list, FieldClass152430* self, void* arg0, void* arg1)
{
    if (self->test_unk204(0x400000))
    {
        return 0;
    }

    FieldClass150060* link = list;
    FieldClass150060* skip = self;

    for (;;)
    {
        link = link->unk08;

        if (!link || list == link)
        {
            break;
        }

        if (link == skip)
        {
            continue;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(link);
        u32 flags = object->unk78;

        if (!(flags & 0x1))
        {
            continue;
        }

        if ((flags & 0x10000) && !(flags & 0x200))
        {
            continue;
        }

        FieldClass152430* body = static_cast<FieldClass152430*>(object);

        if (!body->func_00204420())
        {
            continue;
        }

        if (body->test_unk204(0x8))
        {
            continue;
        }

        FieldClass154D20* shape = body->unkA8;

        if (shape && func_0045BD20(shape->func_001DDCD0(), arg0, arg1))
        {
            return 1;
        }
    }

    return 0;
}

FieldClass1515D0* FieldClass154D20::func_001DDCD0()
{
    return this;
}

/**
 * @brief Test the actor gate and require its disable flag to be clear.
 * @return Whether the actor passes both tests.
 */
bool FieldClass152430::func_00204420()
{
    if (!FieldClass150F90::func_00204420())
    {
        return false;
    }

    return unk8c_5 ? false : true;
}

/**
 * @brief Find the first listed type-0x1 object whose shape passes func_0045F5A0 against the target's shape.
 *
 * Objects equal to the target, with type bit 0x10000 but not 0x200, type-0x10
 * objects with a positive float at offset 0x638, objects failing
 * func_00204420, with bit 3 at offset 0x204 set, or without an object at offset
 * 0xA8 are skipped. When the target is a type-0x20 object with bit 0 at offset
 * 0x69F set, type-0x10 objects are skipped; type-0x20 objects are skipped when
 * their own bit 0 at offset 0x69F is set or the target is a type-0x10 object
 * with a positive float at offset 0x638.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param target In: object whose shape is tested; nothing is tested when bit 22 at its offset 0x204 is set. Out: the object found.
 * @return True when an object is found; it is also stored at the list's offset 0x94.
 */
bool func_001DDD30(FieldListOwner94* list, FieldClass152430** target)
{
    if ((*target)->test_unk204(0x400000))
    {
        return false;
    }

    bool active = false;

    if (((*target)->unk78 & 0x10) && static_cast<FieldClass152350*>(*target)->unk638 > 0.0f)
    {
        active = true;
    }

    FieldClass150060* link = list;
    FieldClass154D20* own = (*target)->unkA8;

    for (;;)
    {
        link = link->unk08;

        if (!link || list == link)
        {
            break;
        }

        if (link == *target)
        {
            continue;
        }

        FieldClass150F90* object = static_cast<FieldClass150F90*>(link);
        u32 flags = object->unk78;

        if (!(flags & 0x1))
        {
            continue;
        }

        if ((flags & 0x10000) && !(flags & 0x200))
        {
            continue;
        }

        if ((flags & 0x10) && static_cast<FieldClass152350*>(object)->unk638 > 0.0f)
        {
            continue;
        }

        FieldClass152430* body = static_cast<FieldClass152430*>(object);

        if (!body->func_00204420())
        {
            continue;
        }

        if (body->test_unk204(0x8))
        {
            continue;
        }

        if (((*target)->unk78 & 0x20) && static_cast<FieldClass152FE0*>(*target)->unk69f_0 && (body->unk78 & 0x10))
        {
            continue;
        }

        if ((body->unk78 & 0x20) && (static_cast<FieldClass152FE0*>(body)->unk69f_0 || active))
        {
            continue;
        }

        FieldClass154D20* shape = body->unkA8;

        if (shape && func_0045F5A0(shape->func_001DDCD0(), own->func_001DDCD0()))
        {
            list->unk94 = body;
            *target = body;
            return true;
        }
    }

    return false;
}

FieldClass1515D0* FieldClass153570::func_001DDCD0()
{
    return &unk80;
}

FieldFlaggedListObject* func_001DDF50(FieldFlaggedListObject* list, s32 key)
{
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if (!node->unk8c_2 && key == node->unk74 && node->unk7c != 0)
        {
            return node;
        }
    }

    return 0;
}

/**
 * @brief Sort field nodes by height and run their update handlers.
 *
 * Keep snapshot entry zero in place. Skip detached nodes and nodes whose
 * 0x80000000 flag is set, then release the snapshot after all passes.
 */
void FieldClass14FE30::update_nodes()
{
    if (g_field_context_ref->context->unkdd.unk7)
    {
        return;
    }

    active_node_count = node_count;
    active_node_buffer = new(0) void*[active_node_count];
    lib_list_collect_nodes_by_kind(this, active_node_buffer);

    for (bool swapped = true; swapped;)
    {
        swapped = false;

        for (s32 i = 1; i < active_node_count - 1; i++)
        {
            FieldClass150F90* first = static_cast<FieldClass150F90*>(active_node_buffer[i]);
            FieldClass150F90* second = static_cast<FieldClass150F90*>(active_node_buffer[i + 1]);
            float first_key = (first->unk78 & 0x400) ? static_cast<FieldClass153330*>(first)->unk464 : first->unk20.y;
            float second_key = (second->unk78 & 0x400) ? static_cast<FieldClass153330*>(second)->unk464 : second->unk20.y;

            if (first_key > second_key)
            {
                active_node_buffer[i] = second;
                swapped = true;
                active_node_buffer[i + 1] = first;
            }
        }
    }

    s32 count = active_node_count;
    FieldClass150F90* focus = g_field_context_ref->context->unk08->current_object;

    if (!focus || (focus && focus->unk90 <= 0.0f))
    {
        for (active_node_index = 0; active_node_index < active_node_count; active_node_index++)
        {
            FieldClass150F90* object = static_cast<FieldClass150F90*>(active_node_buffer[active_node_index]);

            if (object && object->is_listed && !object->test_unk70(0x80000000))
            {
                lib_update_list_update_node(this, object);
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldClass150F90* object = static_cast<FieldClass150F90*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->test_unk70(0x80000000) && (object->unk78 & 0x2))
            {
                static_cast<FieldClass152430*>(object)->func_001DE3D0();
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldClass150F90* object = static_cast<FieldClass150F90*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->test_unk70(0x80000000) && (object->unk78 & 0x2)
                && object->func_00204420())
            {
                static_cast<FieldClass152430*>(object)->func_00227CC0();
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldClass150F90* object = static_cast<FieldClass150F90*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->test_unk70(0x80000000) && (object->unk78 & 0x2)
                && object->func_00204420())
            {
                static_cast<FieldClass152430*>(object)->func_001DE3C0();
            }
        }
    }

    for (s32 j = 0; j < count; j++)
    {
        FieldClass150F90* object = static_cast<FieldClass150F90*>(active_node_buffer[j]);

        if (object && object->is_listed && !object->test_unk70(0x80000000))
        {
            object->func_001DE3B0();
        }
    }

    delete[] active_node_buffer;
    active_node_buffer = 0;
}

/** @brief Perform the default actor handler. */
void FieldClass150F90::func_001DE3B0()
{
}

/** @brief Perform the default actor handler. */
void FieldClass152430::func_001DE3C0()
{
}

/** @brief Keep the current position as the previous one and clear the velocity. */
void FieldClass152430::func_001DE3D0()
{
    begin_motion_frame();
}

void func_001DE400(FieldFlaggedListObject* list, s32 flag)
{
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if (node->unk7c)
        {
            func_004728A0((LibEntryManager*)node->unk7c, flag != 0, 0);
        }
    }
}

void func_001DE470(FieldFlaggedListObject* list, s32 only_keyed)
{
    FieldFlaggedListObject* node = list->next;

    for (;;)
    {
        FieldFlaggedListObject* current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;

        if (!only_keyed || current->unk70)
        {
            func_0024CE10(g_field_context_ref->context->unk40, current);
        }
    }
}

/**
 * @brief Point the context's FieldBattleResourcePreloader at the nearest live type-0x20 list item.
 *
 * Skipped while context flags or the focus object block it. Otherwise runs
 * the per-frame list handler, then finds the type-0x20 item nearest to the
 * context object at offset 0x18 among those with a valid word at offset
 * 0x690. The context's FieldBattleResourcePreloader, created on first use, is updated
 * through set_resource_selection when its settings differ from that item's.
 */
void FieldClass14FE30::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->unkdd.unk4 || func_002B0BC0((FieldFlagOwner2B0BC0*)ctx) || g_field_context_ref->context->unkde_1
        || g_field_context_ref->context->unkdd.unk5 || !g_field_context_ref->context->unk08->current_object)
    {
        return;
    }

    if (g_field_context_ref->context->unkdd.unk6)
    {
        return;
    }

    update_nodes();
    FieldClass150F90* focus = g_field_context_ref->context->unk08->current_object;

    if (!focus)
    {
        return;
    }

    if (!focus->func_00204420())
    {
        return;
    }

    if (g_field_context_ref->context->unk38->unk4c8_0)
    {
        return;
    }

    if (g_field_context_ref->context->unk08->unkf5_3)
    {
        return;
    }

    const FieldVec4A* center = &static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18)->unk20;
    FieldClass152FE0* nearest = 0;
    float best = 3.4028235e38f;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(this);

    for (;;)
    {
        node = node->unk08;

        if (!node || is_list_head(this, node))
        {
            break;
        }

        FieldClass152FE0* item = static_cast<FieldClass152FE0*>(node);

        if (!(item->unk78 & 0x20) || item->test_unk70(0x80000000) || item->unk690 == -1)
        {
            continue;
        }

        FieldDelta delta;
        delta = field_delta(item->unk20, *center);
        float distance = field_length(delta);

        if (distance < best)
        {
            best = distance;
            nearest = item;
        }
    }

    if (!nearest)
    {
        return;
    }

    FieldBattleResourcePreloader* preloader = static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);

    if (!preloader)
    {
        preloader = new(0) FieldBattleResourcePreloader;
        g_field_context_ref->context->unk1c = preloader;
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(preloader);
    }

    s32 current_id = preloader->unk7c8;

    if (nearest->unk690 != current_id || !same_area(preloader->unk7cc, nearest) || !same_kind(preloader->unk7d4, nearest))
    {
        s32 id = nearest->unk690;
        u8 kind = nearest->unk69c;
        preloader->set_resource_selection(id, (nearest->unk694 == -1 ? g_field_context_ref->context->unkaa : nearest->unk694), kind, -1, 1);
    }
}

void FieldResourcePreloader::allocate_requests(s32 count)
{
    if (unk30_0)
    {
        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldPreloadRequest[count];
    }
    else
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldPreloadRequest[count];
        resident_exchange_allocation_heap(heap);
    }

    request_capacity = count;
}

FieldPreloadRequest::FieldPreloadRequest()
{
    read_complete = 0;
    cancel_pending = 0;
}

void FieldResourcePreloader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    unk20 = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
}

FieldResourcePreloader::FieldResourcePreloader()
{
    unk2c = 0x80;
    request_capacity = 0;
    request_priority = 0x34BC0;
    requests = 0;
    callback_ready = 0;
    unk30_0 = 0;
    reset_requests();
}
