#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"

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

bool FieldClass154C10::func_00204420()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->unk08->unkf5_5 || context->unkdd.unk7 || context->unkde_1)
    {
        return false;
    }

    return FieldClass150F90::func_00204420();
}

/**
 * @brief Detach the field object, then invoke its removal handler.
 * @param list Unused interface argument.
 * @param object Field object to detach and remove.
 */
void func_001DEDF0(void* list, void* object)
{
    lib_object_detach_owner(object);
    static_cast<FieldListObject*>(object)->func_001DD7B0();
}

FieldFlaggedListObject* func_001DEE30(FieldFlaggedListObject* list, s32 key, u32 mask)
{
    FieldFlaggedListObject* node = list;

    for (;;)
    {
        node = node->next;

        if (!node || list == node)
        {
            break;
        }

        if ((mask & node->unk78) && key == node->unk70)
        {
            return node;
        }
    }

    return 0;
}

void func_001DEE90(FieldFlaggedListObject* list)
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
            func_00234000(node);
        }
    }
}

void func_001DEF00(FieldFlaggedListObject* list)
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
            func_00233620(node);
        }
    }
}

/**
 * @brief Release listed objects, optionally preserving the focus object and clearing its track.
 * @param list Circular list sentinel; traversal also stops at a null link.
 * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
 */
void func_001DEF70(FieldClass150060* list, s32 preserve_focus)
{
    FieldClass150060* node = list->unk08;
    FieldClass152430* focus = static_cast<FieldClass152430*>(g_field_context_ref->context->unk18);

    for (;;)
    {
        FieldClass150060* current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->unk08;

        if (!preserve_focus || focus != current)
        {
            lib_object_detach_owner(current);
            static_cast<FieldListObject*>(current)->func_001DD7B0();
        }
        else if (focus->unk144)
        {
            focus->unk144->func_002DDA70();
        }
    }
}

/** @brief Clear the listed nodes and release both owned tracks. */
void FieldClass15B890::func_002DDA70()
{
    FieldClass15B950::func_002DDA70();

    if (unk90)
    {
        unk90->func_001DF230();
        unk90 = 0;
    }
}

/** @brief Destroy the keyframe object. */
FieldClass177C70::~FieldClass177C70()
{
}

/** @brief Build the bases, flag the list object and register the transform with the update list. */
FieldClass14FE30::FieldClass14FE30() : unk94(0)
{
    unk0f |= 4;
    g_update_list->append_node(&unkA0, -1);
}

void FieldClass150090::func_001DF220()
{
}

/** @brief Delete the object through its virtual destructor. */
void FieldClass150090::func_001DF230()
{
    delete this;
}

s32 func_001DF2B0(const void* object)
{
    return 0;
}

s32 func_001DF2C0(const void* object)
{
    return 0;
}

s32 func_001DF2D0(const void* object)
{
    return 0;
}

s32 FieldClass150090::func_001DF2E0(s32 index, float* key, float* x, float* y, float* z) const
{
    return 0;
}

void func_001DF2F0(void* object)
{
}

void FieldClass150090::func_001DF300()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldResourceLoadTask::get_default_list_kind()
{
    return 3;
}

void FieldResourceLoadTask::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

u8 FieldResourceLoadTask::get_load_kind()
{
    return load_kind;
}

/** @brief Default update handler that performs no work. */
void FieldListObject::update()
{
}

void FieldClass1DD400::func_001DDB30(void* arg)
{
}

s32 FieldPreloadRequest::release_buffer()
{
    read_complete = 0;
    cancel_pending = 0;
    return FieldResourceRequest::release_buffer();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldListObject::get_default_list_kind()
{
    return 3;
}

void FieldResourcePreloader::start_current_read()
{
    FieldPreloadRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, request_priority, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

FieldResourcePreloader::~FieldResourcePreloader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

s32 FieldResourcePreloader::request_removal()
{
    switch (request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }
    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        func_001DD7B0();
        return 1;
    }

    return 0;
}

void FieldResourcePreloader::release_requests()
{
    s32 i;

    for (i = 0; i < request_capacity; i++)
    {
        FieldPreloadRequest* record = &requests[i];
        record->release_buffer();
    }
}

void FieldResourcePreloader::func_001DDB30(void* arg)
{
    if (!callback_ready)
    {
        FlushCache(0);
        callback_ready = 1;
    }
}

void FieldClass14FEB0::func_001DFAE0()
{
    unk4c = 0.0f;
    FieldClass150090::func_001DFAE0();
}

s32 FieldClass14FEB0::func_001E1470(const float* x, const float* y, const float* z, float key)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return func_001E02C0(x, y, z, key);
}

s32 FieldClass14FEB0::func_001E14A0(s32 index, float key, const float* x, const float* y, const float* z)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return func_001E0220(index, key, x, y, z);
}

s32 FieldClass14FEB0::func_001E14D0(s32 index, float key, const float* x, const float* y, const float* z)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return func_001E0100(index, key, x, y, z);
}

void FieldClass14FEB0::func_001E1500(const float* x, const float* y, const float* z, float key)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    func_001E0080(x, y, z, key);
}

void FieldClass14FEB0::func_001DF300()
{
    float zero = 0.0f;
    func_001E1500(&zero, &zero, &zero, 0.0f);
}

void FieldClass14FEB0::func_001DFA30(float* out) const
{
    *out = unk50;
}

void FieldClass14FEB0::func_001DFA40(float* out) const
{
    FieldArrayEntry10* entries = unk04;

    if (entries)
    {
        *out = entries[unk20 - 1].unk04 - entries[0].unk04;
    }
}

FieldClass150090::~FieldClass150090()
{
    func_001DFD90();
}

void FieldClass150090::func_001DFAE0()
{
    unk04 = 0;
    unk2a_0_3 = 1;
    unk2a_4_7 = 1;
    unk22 = 0;
    unk20 = 0;
    unk24 = -1;
    unk18 = 0;
    unk26 = -1;
    unk28 = -1;
    unk2b_0 = 0;
    unk2b_1 = 0;
}

/**
 * @brief Replace the owned entry array and record its capacity, or zero capacity on failure.
 * @param count Number of entries to allocate.
 */
void FieldClass150090::func_001DFB70(s32 count)
{
    unk2b_1 = 0;
    delete[] unk04;
    unk04 = new(0) FieldArrayEntry10[count];
    unk22 = count;

    if (!unk04)
    {
        unk22 = 0;
    }
}

void FieldClass150090::func_001DFC10(s32 value)
{
    unk2a_0_3 = value;
    unk2b_0 = unk2a_0_3 == 4 || unk2a_4_7 == 4;
}

void FieldClass150090::func_001DFC70(s32 value)
{
    unk2a_4_7 = value;
    unk2b_0 = unk2a_0_3 == 4 || unk2a_4_7 == 4;
}

s32 FieldClass150090::func_001DFCD0() const
{
    return unk18;
}

s16 FieldClass150090::func_001DFCE0() const
{
    return unk20;
}

s16 FieldClass150090::func_001DFCF0() const
{
    return unk22;
}

s32 FieldClass150090::func_001DFD00(const float* x, const float* y, const float* z, float key)
{
    return 0;
}

s32 FieldClass150090::func_001DFD10(s32 index, float key, const float* x, const float* y, const float* z)
{
    return 0;
}

s32 FieldClass150090::func_001DFD20(s32 index, float key, const float* x, const float* y, const float* z)
{
    return 0;
}

void FieldClass150090::func_001DFD30(const float* x, const float* y, const float* z, float key)
{
}

float FieldClass150090::func_001DFD40() const
{
    return 0.0f;
}

void FieldClass150090::func_001DFD50(float key, float* out)
{
    *out = func_001E0380(key);
}

FieldArrayEntry10* FieldClass150090::func_001DFD80() const
{
    return unk04;
}

void FieldClass150090::func_001DFD90()
{
    if (!unk2b_1)
    {
        delete[] unk04;
    }

    unk04 = 0;
}

float FieldClass150090::func_001DFDE0(float value) const
{
    FieldArrayEntry10* entries = unk04;
    s32 last = unk20 - 1;
    float first = entries[0].unk00;
    float span = entries[last].unk00 - first;
    float cycles = (value - first) / span;
    s32 count;

    if (cycles < 0.0f)
    {
        cycles -= 1.0f;
    }

    count = cycles;

    if (count != 0)
    {
        return value - count * span;
    }

    return value;
}

/**
 * @brief Find the first entry with the requested sort value.
 * @param key Sort value to find.
 * @return The entry's first component, or zero when no entry matches.
 */
float FieldClass150090::func_001DFE70(float key)
{
    for (s32 index = 0; index < unk20; index++)
    {
        if (unk04[index].unk00 == key)
        {
            FieldArrayEntry10* entry = unk04 + index;
            return entry->unk04;
        }
    }

    return 0.0f;
}

float FieldClass150090::func_001DFED0() const
{
    s32 last;

    if (unk20 < 2)
    {
        return 0.0f;
    }

    last = unk20 - 1;
    return unk04[last].unk00 - unk04[0].unk00;
}

s32 FieldClass150090::func_001DFF20(float key) const
{
    s16 count = unk20;
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (key == unk04[i].unk00)
        {
            return 1;
        }
    }

    return 0;
}

void FieldClass150090::func_001DFF70(s32 count, FieldArrayEntry10* entries)
{
    s32 last = count - 1;
    unk2b_1 = 1;
    unk04 = entries;
    unk22 = count;
    unk20 = count;
    unk1c = unk04[last].unk00 - unk04[0].unk00;
}

s32 FieldClass14FEB0::func_001DF2E0(s32 index, float* key, float* x, float* y, float* z) const
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= unk22)
    {
        return 0;
    }

    if (key)
    {
        *key = unk04[index].unk00;
    }

    if (x)
    {
        *x = unk04[index].unk04;
    }

    if (y)
    {
        *y = unk04[index].unk08;
    }

    if (z)
    {
        *z = unk04[index].unk0c;
    }

    return 1;
}

void FieldClass14FEB0::func_001E0080(const float* x, const float* y, const float* z, float key)
{
    func_001DFC10(6);
    unk08.unk04 = *x;
    unk08.unk08 = *y;
    unk08.unk0c = *z;
    unk08.unk00 = key;
}

s32 FieldClass14FEB0::func_001E0100(s32 index, float key, const float* x, const float* y, const float* z)
{
    s16 count;
    s32 i;

    if (unk04 == 0)
    {
        return 0;
    }

    count = unk20;

    if (index >= count)
    {
        return 0;
    }

    if (count >= unk22)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        unk04[i] = unk04[i - 1];
    }

    unk04[index].unk04 = *x;
    unk04[index].unk08 = *y;
    unk04[index].unk0c = *z;
    unk04[index].unk00 = key;

    if (index == unk20 - 1)
    {
        unk1c = key - unk04[0].unk00;
    }

    unk20++;
    return 1;
}

s32 FieldClass14FEB0::func_001E0220(s32 index, float key, const float* x, const float* y, const float* z)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (index >= unk22)
    {
        return 0;
    }

    unk04[index].unk04 = *x;
    unk04[index].unk08 = *y;
    unk04[index].unk0c = *z;
    unk04[index].unk00 = key;

    if (index == unk20 - 1)
    {
        unk1c = key - unk04[0].unk00;
    }

    return 1;
}

s32 FieldClass14FEB0::func_001E02C0(const float* x, const float* y, const float* z, float key)
{
    if (unk04 == 0)
    {
        return 0;
    }

    if (unk20 >= unk22)
    {
        return 0;
    }

    unk04[unk20].unk04 = *x;
    unk04[unk20].unk08 = *y;
    unk04[unk20].unk0c = *z;
    unk04[unk20].unk00 = key;
    unk1c = key - unk04[0].unk00;
    unk20++;
    return 1;
}

/**
 * @brief Evaluate the track with cached interpolation, wrapping and endpoint extrapolation.
 * @param key Sort value.
 * @return Evaluated value; updates the cached value and its scaled change.
 */
float FieldClass14FEB0::func_001E0380(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    float result;

    if (!unk04 || !unk20)
    {
        return 0.0f;
    }

    if (unk24 >= unk22)
    {
        unk24 = 0;
    }

    if (unk20 == 1 && (!(key < unk04[0].unk00) || unk2a_0_3 != 6))
    {
        return unk04[0].unk04;
    }

    extrapolate = 0;

    if (key < unk04[0].unk00 && unk2a_0_3 == 6)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = func_001E1230(reinterpret_cast<FieldEntryArrayObject*>(this), key);

        if (unk18)
        {
            if (unk2a_0_3 == 0 && unk18 < 0)
            {
                return unk04[0].unk04;
            }

            if (unk2a_4_7 == 0 && unk18 > 0)
            {
                return unk04[unk20 - 1].unk04;
            }
        }

        extrapolate = func_001E1310(reinterpret_cast<FieldEntryArrayObject*>(this), wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (unk26 != lower || unk28 != upper)
        {
            unk26 = lower;
            unk28 = upper;
            FieldArrayEntry10* first = lower >= 0 ? unk04 + lower : &unk08;
            s32 last = unk20 - 1;

            if (upper == last && ((!(key < unk04[0].unk00) && unk2a_4_7 == 2) ||
                                (key < unk04[0].unk00 && unk2a_0_3 == 2)))
            {
                FieldArrayEntry10* entries = unk04;
                unk2c.func_001E11E0(&first->unk04, &first->unk0c, &entries[0].unk04, &entries[0].unk08,
                                   first->unk00, entries[upper].unk00);
            }
            else if (lower < upper)
            {
                FieldArrayEntry10* second = unk04 + upper;
                unk2c.func_001E11E0(&first->unk04, &first->unk0c, &second->unk04, &second->unk08, first->unk00, second->unk00);
            }
            else
            {
                FieldArrayEntry10* second = unk04 + last;
                unk2c.func_001E11E0(&first->unk04, &first->unk0c, &second->unk04, &second->unk08, first->unk00, second->unk00);
            }
        }

        result = func_4B16C0(&unk2c, wrapped_key);

        if (unk18 && ((unk2a_0_3 == 5 && unk18 < 0) || (unk2a_4_7 == 5 && unk18 > 0)))
        {
            float delta = unk04[unk20 - 1].unk04 - unk04[0].unk04;
            result += delta * unk18;
        }
    }
    else if (wrapped_key < key)
    {
        s32 count = unk20;
        FieldArrayEntry10* entries = unk04;
        FieldArrayEntry10* last_entry = entries + (count - 1);
        FieldArrayEntry10* previous_entry = entries + (count - 2);
        float last_key = last_entry->unk00;
        float previous_key = previous_entry->unk00;
        float slope = entries[count - 1].unk08 / (last_key - previous_key);
        result = entries[count - 1].unk04 + slope * (key - last_key);
    }
    else
    {
        FieldArrayEntry10* entries = unk04;
        float first_key = entries[0].unk00;
        result = entries[0].unk04 + (entries[0].unk0c / (entries[1].unk00 - first_key)) * (key - first_key);
    }

    unk50 = g_inverse_frame_ticks * (result - unk4c);
    unk4c = result;
    return result;
}

/**
 * @brief Finish or cancel pending record requests and report their remaining state.
 * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
 */
s32 FieldResourcePreloader::poll_request_release()
{
    s32 result = 0;
    FieldPreloadRequest* records = requests;

    switch (request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->unk08_0)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 10;
        break;
    }
    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

void FieldResourcePreloader::update_requests(s32 flag)
{
    switch (request_state)
    {
    case 0:
        if (!flag && requests)
        {
            FlushCache(0);
            FieldPreloadRequest* record = &requests[current_request];
            void* buffer = field_allocate_preload_buffer(this, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (flag == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldPreloadRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldPreloadRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                func_001DDB30(0);
            }
        }

        break;
    case 9:
        if (!flag)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldPreloadRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = 0;
        }

        break;
    }
    case 7:
    {
        bool done = true;
        FieldPreloadRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            func_001DD7B0();
        }

        break;
    }
    }

    advance_requests();
}

void FieldResourcePreloader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count;)
        {
            current_request++;

            if (!requests[current_request].unk16_0)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* field_allocate_preload_buffer(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}

void FieldClass159960::func_001E11E0(const float* a, const float* b, const float* c, const float* d, float start, float end)
{
    unk00 = *a;
    unk10 = start;
    unk08 = *b;
    unk04 = *c;
    unk14 = end;
    unk0c = *d;
    unk18 = end - start;

    if (unk18 == 0.0f)
    {
        unk18 = 1.0f;
    }
}

float func_001E1230(FieldEntryArrayObject* object, float key)
{
    float first = object->unk04[0].unk00;
    float cycles = (key - first) / object->unk1c;

    if (key < first)
    {
        cycles -= 1.0f;
    }

    object->unk18 = cycles;

    if (object->unk18 != 0)
    {
        float result = key - object->unk18 * object->unk1c;

        if ((object->unk2a_0_3 == 3 && object->unk18 < 0) || (object->unk2a_4_7 == 3 && object->unk18 > 0))
        {
            s32 index = object->unk20 - 1;
            float last = object->unk04[index].unk00;

            if (object->unk18 & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the segment containing a key, or select endpoint extrapolation.
 * @param object Keyframe track.
 * @param key Sort value.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return Nonzero when the key requires endpoint extrapolation.
 */
u8 func_001E1310(FieldEntryArrayObject* object, float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (object->unk2b_0)
    {
        if (object->unk2a_0_3 == 4 && object->unk18 < 0)
        {
            *lower = 0;
            *upper = 1;
            object->unk24 = 0;
            return 1;
        }

        if (object->unk2a_4_7 == 4 && object->unk18 > 0)
        {
            *lower = object->unk20 - 2;
            *upper = object->unk20 - 1;
            object->unk24 = object->unk20 - 2;
            return 1;
        }
    }

    index = object->unk24;
    count = object->unk20;

    while (index > 0 && key < object->unk04[index].unk00)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < object->unk04[next].unk00))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    object->unk24 = index;
    return 0;
}

s32 FieldClass150090::func_001E1470(const float* x, const float* y, const float* z, float key)
{
    return func_001DFD00(x, y, z, key);
}

s32 FieldClass150090::func_001E14A0(s32 index, float key, const float* x, const float* y, const float* z)
{
    return func_001DFD10(index, key, x, y, z);
}

s32 FieldClass150090::func_001E14D0(s32 index, float key, const float* x, const float* y, const float* z)
{
    return func_001DFD20(index, key, x, y, z);
}

void FieldClass150090::func_001E1500(const float* x, const float* y, const float* z, float key)
{
    func_001DFD30(x, y, z, key);
}
