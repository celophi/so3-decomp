#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/string_label.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"

/** Partial runtime queue links carried by each transform receiver. */
typedef struct LibRuntimeListNode
{
    u8 pad00[0x94];
    FieldRuntime* owner;
    struct LibRuntimeListNode* previous;
    struct LibRuntimeListNode* next;
} LibRuntimeListNode;
/** Partial runtime display queue with its head, tail, and count. */
typedef struct LibRuntimeListState
{
    u8 pad00[0x55C];
    LibRuntimeListNode* first;
    LibRuntimeListNode* last;
    s32 count;
} LibRuntimeListState;

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

/**
 * @brief Return the list kind the runtime is queued under.
 * @return Three.
 */
s32 FieldRuntime::get_default_list_kind()
{
    return 3;
}

/**
 * @brief Copy both pads' held, pressed and repeated buttons into the runtime, or clear them while time is stopped.
 * @param runtime Field runtime.
 */
extern "C" void func_00464E40(FieldRuntime* runtime)
{
    if (runtime->rate != 0.0f)
    {
        ResidentInputSystem* input = g_input_system;
        FieldRuntime::Input* entry = runtime->inputs;

        for (s32 slot = 0; slot < 2; slot++, entry++)
        {
            entry->unk00 = resident_pad_get_held(input, slot);
            entry->unk02 = resident_pad_get_pressed(input, slot);
            entry->unk04 = resident_pad_get_repeated(input, slot);
        }
    }
    else
    {
        memset_guess(runtime->inputs, 0, sizeof(runtime->inputs));
    }
}

extern "C" const u16 D_004ED2D0[16];

/**
 * @brief Turn a button glyph code into the glyph of the pad button the player has mapped to it.
 * @param runtime Runtime holding the button map.
 * @param code Glyph code; 0x20-0x27 and 0x30-0x37 name the eight mapped actions in two glyph styles.
 * @return Codes below 0x20 unchanged; otherwise the mapped button's index in the first style or index + 0x10 in the
 *         second, or 0x20 when the code or its button isn't known.
 */
extern "C" s32 func_00464EF0(FieldRuntime* runtime, s32 code)
{
    s32 result;

    if (code < 0x20)
    {
        result = code;
    }
    else if (code < 0x40)
    {
        u16 button;

        switch (code)
        {
        case 0x20:
        case 0x30:
            button = runtime->button_map->buttons[0];
            break;

        case 0x21:
        case 0x31:
            button = runtime->button_map->buttons[1];
            break;

        case 0x22:
        case 0x32:
            button = runtime->button_map->buttons[2];
            break;

        case 0x23:
        case 0x33:
            button = runtime->button_map->buttons[3];
            break;

        case 0x24:
        case 0x34:
            button = runtime->button_map->buttons[4];
            break;

        case 0x25:
        case 0x35:
            button = runtime->button_map->buttons[5];
            break;

        case 0x26:
        case 0x36:
            button = runtime->button_map->buttons[6];
            break;

        case 0x27:
        case 0x37:
            button = runtime->button_map->buttons[7];
            break;
        }

        const u16* entry = D_004ED2D0;
        s32 index;

        for (index = 0; index < 16; index++, entry++)
        {
            if (*entry == button)
            {
                break;
            }
        }

        if (index < 16)
        {
            if (code < 0x30)
            {
                result = index;
            }
            else
            {
                result = index + 0x10;
            }
        }
        else
        {
            result = 0x20;
        }
    }
    else
    {
        result = 0x20;
    }

    return result;
}

/**
 * @brief Find one of the field runtime's display chunks.
 * @param runtime Field runtime.
 * @param index Chunk index.
 * @return Chunk, or null when the list is shorter.
 */
extern "C" LibResourceChunkHeader* func_004650B0(FieldRuntime* runtime, s32 index)
{
    LibResourceChunkHeader* chunk = static_cast<LibResourceChunkHeader*>(runtime->display_chunks);

    for (s32 i = 0;; i++)
    {
        if (i == index)
        {
            return chunk;
        }

        chunk = chunk->next_offset == 0 ? 0 : reinterpret_cast<LibResourceChunkHeader*>(reinterpret_cast<u8*>(chunk) + chunk->next_offset);

        if (!chunk)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Count the 0x401E control codes in a keyed text and copy their four-byte arguments.
 * @param runtime Field runtime.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot's index.
 * @param arguments Receives four bytes per code, or null.
 * @return Number of 0x401E codes.
 */
extern "C" s32 func_00465100(FieldRuntime* runtime, s32 slot, s32 key, u8* arguments)
{
    s32 count = 0;
    const u8* text = static_cast<const u8*>(func_00465340(runtime, slot, key));

    while (*text)
    {
        u16 code = *text++;

        // TODO: The game sign-extends the code before this test, which a compare with a long zero gives.
        if (code == 0L)
        {
            break;
        }

        if (code & 0x80)
        {
            code = (code & 0x7F) | (*text++ << 7);

            if (code & 0x4000)
            {
                switch (code)
                {
                case 0x4002:
                case 0x4008:
                case 0x4012:
                case 0x4013:
                case 0x401A:
                case 0x401D:
                case 0x4020:
                case 0x4021:
                case 0x4022:
                case 0x4023:
                    text++;
                    break;
                case 0x4005:
                case 0x4006:
                case 0x400A:
                case 0x400C:
                case 0x400E:
                case 0x4014:
                case 0x4015:
                    text += 4;
                    break;
                case 0x4011:
                case 0x401C:
                    while (*text)
                    {
                        text++;
                    }

                    text++;
                    break;
                case 0x401E:
                    count++;

                    if (arguments)
                    {
                        arguments[0] = text[0];
                        arguments[1] = text[1];
                        arguments[2] = text[2];
                        arguments[3] = text[3];
                        text += 4;
                        arguments += 4;
                    }
                    else
                    {
                        text += 4;
                    }

                    break;
                }
            }
        }
    }

    return count;
}

/** One entry of a resource slot's key index: a key and the offset of its data in the second section. */
struct LibResourceIndexEntry
{
    s32 key;
    s32 offset;
};

extern "C" u8 D_00505D00[];

/**
 * @brief Look a key up in a resource slot's sorted index by halving steps.
 * @param runtime Runtime that owns the slot table.
 * @param slot_index Resource slot index.
 * @param key Key to find.
 * @return The key's data in the slot's second section, or the placeholder text at D_00505D00 when it isn't there.
 */
extern "C" void* func_00465340(FieldRuntime* runtime, u32 slot_index, s32 key)
{
    void* result = D_00505D00;
    LibManagedResourceSlot* slot = &runtime->resource_slots[slot_index];
    LibResourceIndexEntry* table = reinterpret_cast<LibResourceIndexEntry*>(slot->sections[0]);
    s32 step = slot->unk30;
    LibResourceIndexEntry* end = table + step;
    step /= 2;
    LibResourceIndexEntry* entry = table + step;
    LibResourceIndexEntry* previous = 0;

    for (;;)
    {
        if (key == entry->key)
        {
            result = slot->sections[1] + entry->offset;
            break;
        }

        if (step >= 2)
        {
            step /= 2;
        }

        LibResourceIndexEntry* next;

        if (entry->key < key)
        {
            next = entry + step;

            if (next >= end)
            {
                break;
            }
        }
        else
        {
            next = entry - step;

            if (next < table)
            {
                break;
            }
        }

        if (next == previous)
        {
            break;
        }

        previous = entry;
        entry = next;
    }

    return result;
}

typedef struct LibResourceSlotOwner
{
    u8 pad00[0x14];
    LibManagedResourceSlot slots[16];
} LibResourceSlotOwner;

/**
 * @brief Queue the slot allocation for release and deactivate the resource slot.
 * @param manager Owner of the sixteen resource slots.
 * @param index Resource slot to release.
 */
extern "C" void lib_release_resource_slot(void* manager, s32 index)
{
    LibManagedResourceSlot* slot = &((LibResourceSlotOwner*)manager)->slots[index];

    if (slot->active)
    {
        if (slot->allocation)
        {
            resident_queue_allocation_release(g_resident_release_queues, slot->allocation);
            slot->allocation = 0;
        }

        slot->active = 0;
        FlushCache(0);
    }
}

extern "C" void func_00465610(void* manager, LibManagedResourceSlot* slot, void* data, void* allocation);

/**
 * @brief Find the first inactive resource slot.
 * @param manager Owner of the sixteen resource slots.
 * @return Slot, or null when all are active.
 */
static inline LibManagedResourceSlot* find_free_resource_slot(void* manager)
{
    LibManagedResourceSlot* slot = ((LibResourceSlotOwner*)manager)->slots;

    for (s32 i = 0; i < 16; i++, slot++)
    {
        if (!slot->active)
        {
            return slot;
        }
    }

    return 0;
}

/**
 * @brief Put resource data that's already in memory into a free resource slot.
 * @param manager Owner of the sixteen resource slots.
 * @param data Resource data.
 * @return The slot's identifier, or zero when no slot is free.
 */
extern "C" u16 func_004654A0(void* manager, void* data)
{
    LibManagedResourceSlot* slot = find_free_resource_slot(manager);

    if (!slot)
    {
        return 0;
    }

    func_00465610(manager, slot, data, 0);
    FlushCache(0);
    return slot->identifier;
}

/**
 * @brief Copy a resource into a new 128-byte aligned allocation and bind a free resource slot to the copy.
 * @param manager Runtime that owns the slot table.
 * @param data Resource to copy.
 * @return The slot's identifier, or zero when no slot is free or the allocation fails.
 */
extern "C" u16 func_00465520(void* manager, void* data)
{
    LibManagedResourceSlot* slot = find_free_resource_slot(manager);

    if (!slot)
    {
        return 0;
    }

    LibResourceHeader* header = static_cast<LibResourceHeader*>(data);
    u8* allocation = new (0) u8[header->size + 128];

    if (!allocation)
    {
        return 0;
    }

    void* aligned = reinterpret_cast<void*>((reinterpret_cast<u32>(allocation) + 127) & ~127);
    memcpy_guess(aligned, header, header->size);
    func_00465610(manager, slot, aligned, allocation);
    FlushCache(0);
    return slot->identifier;
}

/**
 * @brief Bind a resource slot to a resource: resolve its four section offsets and copy its header values.
 * @param manager Runtime that owns the slot table; unused.
 * @param slot Slot to fill.
 * @param data Resource header.
 * @param allocation Allocation that holds the resource when the slot owns it, otherwise null.
 */
extern "C" void func_00465610(void* manager, LibManagedResourceSlot* slot, void* data, void* allocation)
{
    LibResourceHeader* header = static_cast<LibResourceHeader*>(data);
    slot->allocation = allocation;
    slot->data = header;
    slot->sections[0] = reinterpret_cast<u8*>(header) + header->offsets[0];
    slot->sections[1] = reinterpret_cast<u8*>(header) + header->offsets[1];
    slot->sections[2] = reinterpret_cast<u8*>(header) + header->offsets[2];
    slot->sections[3] = reinterpret_cast<u8*>(header) + header->offsets[3];
    slot->unk18 = header->unk20;
    slot->unk1c = header->unk24;
    slot->unk20 = header->unk28;
    slot->unk24 = header->unk2c;
    slot->unk28 = header->unk30;
    slot->unk2c = header->unk34;
    slot->unk30 = header->unk3c;
    slot->loaded = 0;
    slot->unk48 = header->unk20;
    slot->flag = header->unk38 != 1;
    slot->active = 1;
}

/** Available transfer range in one of the runtime's sixteen resource slots. */
struct LibResourceGap {
    u8 available;
    u8 unk01[3];
    s32 start, end, size;
};

extern "C" LibManagedResourceSlot* func_004659B0(FieldRuntime*, LibResourceGap*);

extern "C" u8* func_00451C00(LibResourceHeader*, s32, s32);

extern "C" s32 lib_load_resource_slot(FieldRuntime* runtime, void* data)
{
    LibResourceHeader* source = (LibResourceHeader*)data;
    LibResourceGap gaps[16];
    LibManagedResourceSlot* slot = func_004659B0(runtime, gaps);
    s32 prefix;
    u8* remainder;
    s32 remainder_size;
    if (slot == 0)
        return 0;
    remainder = 0;
    slot->unk18 = source->unk20;
    slot->unk1c = source->unk24;
    slot->unk20 = source->unk28;
    slot->unk24 = source->unk2c;
    slot->unk28 = source->unk30;
    slot->unk2c = source->unk34;
    slot->unk30 = source->unk3c;
    slot->flag = source->unk38 != 1;
    remainder_size = 0;

    if (slot->unk18 > 0)
    {
        slot->unit_count = 1024 / slot->unk28;
        s32 required = slot->unk18 / slot->unit_count + 1;
        s32 selected = -1;
        s32 capacity = 0;
        LibResourceGap* gap = gaps;

        for (s32 i = 0; i < 16; i++, gap++)
        {
            if (gap->available)
            {
                s32 units = gap->size / slot->unk2c;

                if (capacity < required)
                {
                    if (capacity < units)
                    {
                        capacity = units;
                        selected = i;
                    }
                }
                else if (units >= required && units < capacity)
                {
                    capacity = units;
                    selected = i;
                }
            }
        }

        if (selected >= 0)
        {
            prefix = source->offsets[3];
            slot->start = gaps[selected].start;

            if (capacity >= required)
            {
                slot->loaded = source->unk20;
                slot->loaded_units = required;
                slot->unk48 = 0;
                func_00451C00(source, slot->start, slot->loaded);
            }
            else
            {
                slot->loaded = slot->unit_count * capacity;
                slot->loaded_units = capacity;
                slot->unk48 = slot->unk18 - slot->loaded;
                remainder = func_00451C00(source, slot->start, slot->loaded);
                remainder_size = source->size - (remainder - (u8*)source);
            }

            slot->end = slot->start + slot->unk2c * slot->loaded_units;
        }
        else
        {
            prefix = source->size;
            slot->loaded = 0;
            slot->unk48 = slot->unk18;
        }
    }
    else
    {
        prefix = source->size;
        slot->unk48 = 0;
        slot->loaded = 0;
    }

    u8* allocation = new (0) u8[prefix + remainder_size + 128];
    if (allocation == 0)
        return 0;
    source = (LibResourceHeader*)RESIDENT_ALIGN_RESOURCE(allocation);
    memcpy_guess(source, data, prefix);
    if (remainder_size != 0)
        memcpy_guess((u8*)source + prefix, remainder, remainder_size);
    slot->allocation = allocation;
    slot->data = source;
    slot->sections[0] = (u8*)source + source->offsets[0];
    slot->sections[1] = (u8*)source + source->offsets[1];
    slot->sections[2] = (u8*)source + source->offsets[2];
    slot->sections[3] = (u8*)source + source->offsets[3];
    slot->active = 1;
    FlushCache(0);
    return slot->identifier;
}

/**
 * @brief List the free space after each loaded resource slot and find a free slot.
 * @param runtime Runtime that owns the slot table.
 * @param gaps Sixteen entries, one per slot; each receives the gap between its slot's end and the next loaded
 *             slot's start (or the end of the resource area) and is marked available when the gap is not empty.
 * @return The first inactive slot, or null when every slot is active.
 */
extern "C" LibManagedResourceSlot* func_004659B0(FieldRuntime* runtime, LibResourceGap* gaps)
{
    LibManagedResourceSlot* free_slot = 0;
    LibManagedResourceSlot* slot = runtime->resource_slots;

    for (s32 i = 0; i < 16; i++, slot++, gaps++)
    {
        gaps->available = 0;

        if (slot->active)
        {
            if (slot->loaded > 0)
            {
                s32 start = slot->end;
                s32 end = runtime->resource_area_end;
                LibManagedResourceSlot* other = runtime->resource_slots;

                for (s32 j = 0; j < 16; j++, other++)
                {
                    if (other->active && other->loaded > 0)
                    {
                        s32 other_start = other->start;

                        if (other_start >= start && other_start < end)
                        {
                            end = other_start;
                        }
                    }
                }

                if (start != end)
                {
                    gaps->start = start;
                    gaps->end = end;
                    gaps->size = end - start;
                    gaps->available = 1;
                }
            }
        }
        else if (!free_slot)
        {
            free_slot = slot;
        }
    }

    return free_slot;
}

/**
 * @brief Remove a transform receiver from the runtime display queue and detach it from its update list.
 * @param runtime Runtime manager.
 * @param object Transform receiver.
 * @return One when it was queued, otherwise zero.
 */
extern "C" s32 func_00465A90(FieldRuntime* runtime, LibTransformOwner* object)
{
    LibRuntimeListState* list = (LibRuntimeListState*)runtime;
    LibRuntimeListNode* node = (LibRuntimeListNode*)object;

    if (!node->owner)
    {
        return 0;
    }

    node->owner = 0;
    LibRuntimeListNode* previous = node->previous;
    LibRuntimeListNode* next = node->next;

    if (!previous)
    {
        list->first = next;
    }
    else
    {
        previous->next = next;
    }

    if (!next)
    {
        list->last = previous;
    }
    else
    {
        next->previous = previous;
    }

    if (object->owner)
    {
        lib_object_detach_owner(object);
    }

    list->count--;
    return 1;
}

/**
 * @brief Append a transform receiver to the runtime display queue.
 * @param runtime Runtime manager.
 * @param object Transform receiver.
 * @return One when queued, or zero if the receiver already has an owner.
 */
extern "C" s32 lib_queue_display_object(FieldRuntime* runtime, LibTransformOwner* object)
{
    LibRuntimeListState* list = (LibRuntimeListState*)runtime;
    LibRuntimeListNode* node = (LibRuntimeListNode*)object;

    if (node->owner)
    {
        return 0;
    }

    node->owner = runtime;

    if (!list->first)
    {
        list->last = node;
        list->first = node;
        node->previous = 0;
        node->next = 0;
    }
    else
    {
        LibRuntimeListNode* last = list->last;
        last->next = node;
        node->previous = last;
        node->next = 0;
        list->last = node;
    }

    list->count++;
    return 1;
}

/** One queued display object with the keys FieldRuntime::update sorts by. */
struct FieldDisplayEntry
{
    LibCallbackTransform* object;
    s32 order;
    s32 unk08;
    s32 priority;
};

/** @brief Hand the queued display objects to the renderer, ordered by priority and then by their order value. */
void FieldRuntime::update()
{
    if (display_count <= 0)
    {
        return;
    }

    FieldDisplayEntry entries[256];
    LibCallbackTransform* object = static_cast<LibCallbackTransform*>(display_first);
    FieldDisplayEntry* entry = entries;

    for (; object; object = reinterpret_cast<LibCallbackTransform*>(reinterpret_cast<LibRuntimeListNode*>(object)->next))
    {
        if (object->owner)
        {
            lib_object_detach_owner(object);
        }

        entry->object = object;
        entry->order = object->unka4;
        entry->unk08 = object->unka0;
        entry->priority = object->unka9;
        entry++;
    }

    if (display_count >= 2)
    {
        for (s32 i = 0; i < display_count - 1; i++)
        {
            s32 j = display_count - 1;
            FieldDisplayEntry* current = &entries[j];
            FieldDisplayEntry* previous = current - 1;

            for (; j > i; j--, current--, previous--)
            {
                if (current->order < previous->order)
                {
                    LibCallbackTransform* first = previous->object;
                    s32 order = previous->order;
                    s32 unk08 = previous->unk08;
                    s32 priority = previous->priority;
                    previous->object = current->object;
                    previous->order = current->order;
                    previous->unk08 = current->unk08;
                    previous->priority = current->priority;
                    current->object = first;
                    current->order = order;
                    current->unk08 = unk08;
                    current->priority = priority;
                }
            }
        }

        for (s32 i = 0; i < display_count - 1; i++)
        {
            s32 j = display_count - 1;
            FieldDisplayEntry* current = &entries[j];
            FieldDisplayEntry* previous = current - 1;

            for (; j > i; j--, current--, previous--)
            {
                if (previous->priority < current->priority)
                {
                    LibCallbackTransform* first = previous->object;
                    s32 order = previous->order;
                    s32 unk08 = previous->unk08;
                    s32 priority = previous->priority;
                    previous->object = current->object;
                    previous->order = current->order;
                    previous->unk08 = current->unk08;
                    previous->priority = current->priority;
                    current->object = first;
                    current->order = order;
                    current->unk08 = unk08;
                    current->priority = priority;
                }
            }
        }
    }

    FieldDisplayEntry* queued = entries;

    for (s32 i = 0; i < display_count; i++, queued++)
    {
        static_cast<LibUpdateList*>(g_renderer)->append_node(queued->object, -1);
    }
}

/** @brief Hand the runtime to the release queues once, so it's deleted after the frame. */
void FieldRuntime::destroy()
{
    if (!release_queued)
    {
        resident_enqueue_object(g_resident_release_queues, this);
        release_queued = 1;
    }
}

/** @brief Destroy the queued display objects and release every loaded resource slot's allocation but the first. */
FieldRuntime::~FieldRuntime()
{
    lib_object_detach_owner(this);

    if (display_count > 0)
    {
        for (;;)
        {
            LibTransformOwner* node = static_cast<LibTransformOwner*>(display_first);

            if (!node)
            {
                break;
            }

            func_00465A90(this, node);
            node->destroy();
        }
    }

    LibManagedResourceSlot* slot = &resource_slots[1];

    for (s32 i = 1; i < 16; i++, slot++)
    {
        if (slot->active && slot->allocation)
        {
            resident_queue_allocation_release(g_resident_release_queues, slot->allocation);
            slot->allocation = 0;
        }
    }
}

/**
 * @brief Initialize the runtime for a screen size: its screen scale, resource space, first resource slot and queues.
 * @param width Screen width.
 * @param height Screen height.
 * @param reserved_width Width of an area kept out of the resource space, or zero.
 * @param reserved_height Height of that area, or zero.
 * @param scale Scale factor.
 */
FieldRuntime::FieldRuntime(float width, float height, u16 reserved_width, u16 reserved_height, float scale)
{
    g_vram_allocator->unk14 = 0xFFD00;
    s32 display_width = g_display->display_area.width;
    s32 display_height = g_display->display_area.height;
    LibDisplayArea* area = &g_display->display_area;
    unk524 = width;
    unk528 = height;
    unk52c = display_width - 1;
    unk530 = display_height - 1;
    screen_scale_x = 16.0f * (display_width / width);
    screen_scale_y = 16.0f * (display_height / height);
    screen_offset_x = 16.0f * (GS_COORDINATE_CENTRE - display_width / 2);
    screen_offset_y = 16.0f * (GS_COORDINATE_CENTRE - display_height / 2);
    unk544 = screen_scale_x * scale;
    u32 size = display_width * display_height + area->base_width * area->base_height;
    u16 pages = 0;

    if (reserved_width > 0 && reserved_height > 0)
    {
        size = (size - reserved_width * reserved_height) & ~0x3F;
        pages = size >> 6;
    }

    unk548 = size;
    unk5fc = pages;
    size >>= 10;
    u32 end = size & ~0x1F;
    s32 low = size & 0x1F;
    s32 remainder = (low << 10) / 32 / 32;

    if (remainder == 0)
    {
        end -= 32;
        remainder = 32;
    }

    resource_area_end = end;
    unk550 = remainder;
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    button_map = reinterpret_cast<ButtonMap*>(resident_find_entry(table, 1));
    void** chunks = reinterpret_cast<void**>(resident_find_entry(table, 0x25466887));
    display_chunks = chunks[1];
    LibResourceHeader* header = static_cast<LibResourceHeader*>(chunks[0]);
    LibManagedResourceSlot* slot = resource_slots;

    for (s32 i = 0; i < 16; i++, slot++)
    {
        slot->identifier = i;

        if (i == 0)
        {
            slot->data = header;
            slot->sections[2] = reinterpret_cast<u8*>(header) + header->offsets[2];
            slot->sections[3] = 0;
            slot->sections[0] = 0;
            slot->sections[1] = 0;
            slot->unk18 = header->unk20;
            slot->unk1c = header->unk24;
            slot->unk20 = header->unk28;
            slot->unk24 = header->unk2c;
            slot->unk28 = header->unk30;
            slot->unk2c = header->unk34;
            slot->unk30 = 0;
            slot->loaded = slot->unk18;
            slot->unit_count = 1024 / slot->unk28;
            slot->loaded_units = slot->unk18 / slot->unit_count + 1;
            slot->start = 0;
            slot->end = slot->unk2c * slot->loaded_units;
            slot->unk48 = 0;
            slot->flag = 1;
            slot->active = 1;
        }
        else
        {
            slot->active = 0;
        }
    }

    display_last = 0;
    display_first = 0;
    display_count = 0;
    text_banks[0].resource_slot = 0;
    text_banks[0].base_key = 0;
    text_banks[1].resource_slot = 0;
    text_banks[1].base_key = 0;
    character_names = 0;
    rate = 1.0f;
    inputs[0].unk02 = 0;
    inputs[0].unk00 = 0;
    inputs[1].unk02 = 0;
    inputs[1].unk00 = 0;
    unk600 = 1;
    unk5ff = 1;
    unk5fe = 1;
    release_queued = 0;
    g_update_list->append_node(this, -1);
}

/**
 * @brief Called by the state hook when the list closes; the base does nothing.
 * @param result Chosen item number, or zero when cancelled.
 */
void LibClass174F70::func_004662A0(s32 result)
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

/** @brief Destroy the lines, the frame widgets and the container. */
LibClass174F70::~LibClass174F70()
{
}

/**
 * @brief Add a line of text from a resource slot.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot.
 * @return The line's widget, or null when the lines are used up or the text can't be measured.
 */
LibTextWidget* LibClass174F70::add_item(s32 slot, u32 key)
{
    if (item_count >= item_capacity)
    {
        return 0;
    }

    LibTextWidget* item = &items[item_count];
    lib_text_set_resource(item, slot, key, 0);

    if (!lib_text_measure_bounds(item))
    {
        return 0;
    }

    item_count++;
    return item;
}

/**
 * @brief Run the list's open, select and close states: open the frame, show the items, fade in, move the cursor with
 *        the pad until an item is confirmed or the list cancelled, then fade out, hide and close.
 * @param first First update flag, unused here.
 * @param second Second update flag, unused here.
 * @param third Third update flag, unused here.
 */
void LibClass174F70::func_00412C40(bool first, bool second, bool third)
{
    if (unk13f8 == 0)
    {
        return;
    }

    switch (unk13f8)
    {
    case 1:
        if (show_frame)
        {
            unk16c.transition_state = 1;
            unk13f8++;
        }
        else
        {
            unk13f8 = 3;
        }

        break;
    case 2:
        if (unk16c.in_transition_state(0))
        {
            unk13f8++;
        }

        break;
    case 3:
    {
        LibTextWidget* item = items;

        for (s32 i = 0; i < item_capacity; i++, item++)
        {
            item->unk3d = 1;
        }

        unk1fc.unk3d = 1;
        unk250.unk3d = 1;
        unkf0.unk3d = 1;
        s32 index = unk13f0 < 0 ? 0 : unk13f0 - 1;
        float y = index * 28;
        LibTextWidget* selected = &items[index];
        unk1fc.unk18.unk04 = 16.0f + y;
        unk1fc.needs_redraw = 1;
        unk250.unk18.unk04 = 40.0f + y;
        unk250.needs_redraw = 1;
        unkf0.position.y = 30.0f + y;
        unkf0.needs_redraw = 1;
        float width = selected->extent.width;
        unk1fc.unk18.unk08 = 2.0f + width;
        unk250.unk18.unk08 = width;

        if (show_frame)
        {
            unk13f8 = 5;
        }
        else
        {
            unkE0 = 0.0f;
            unk13f8++;
        }

        break;
    }
    case 4:
    {
        float alpha = unkE0;

        alpha += 21.333334f * field_rate(g_field_runtime);

        if (!(alpha < 128.0f))
        {
            alpha = 128.0f;
            unk13f8++;
        }

        unkE0 = alpha;
        geometry_dirty = 1;
        break;
    }
    case 5:
        if (unk13f0 < 0)
        {
            unk13f0 = 1;
        }

        unk13f4 = -1;
        unk13f8++;
        break;
    case 6:
    {
        if (!unkf0.arrived)
        {
            break;
        }

        s32 index = unk13f0 < 0 ? 0 : unk13f0 - 1;
        float y = index * 28;
        LibTextWidget* selected = &items[index];
        unk1fc.unk18.unk04 = 16.0f + y;
        unk1fc.needs_redraw = 1;
        unk250.unk18.unk04 = 40.0f + y;
        unk250.needs_redraw = 1;
        unkf0.position.y = 30.0f + y;
        unkf0.needs_redraw = 1;
        float width = selected->extent.width;
        unk1fc.unk18.unk08 = 2.0f + width;
        unk250.unk18.unk08 = width;

        u16 repeat = g_field_runtime->inputs[unk13fc].unk04;
        bool moved = false;

        if (repeat & 0x10)
        {
            if (unk13f0 > 1)
            {
                unk13f0--;
            }
            else
            {
                unk13f0 = item_capacity;
            }

            moved = true;
        }
        else if (repeat & 0x40)
        {
            if (unk13f0 < item_capacity)
            {
                unk13f0++;
            }
            else
            {
                unk13f0 = 1;
            }

            moved = true;
        }

        if (moved)
        {
            resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);

            if (show_cursor)
            {
                unkf0.set_move_target(36.0f, (unk13f0 - 1) * 28 + 30, 0.05f);
            }

            break;
        }

        u16 pressed = g_field_runtime->inputs[unk13fc].unk02;

        if (pressed & g_field_runtime->button_map->buttons[0])
        {
            resident_sound_play(g_sound, 1, 0, 0, 127, 64, 0);
            unk13f4 = unk13f0;
        }
        else if (unk13fe && (pressed & g_field_runtime->button_map->buttons[1]))
        {
            resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
            unk13f4 = 0;
        }

        if (unk13f4 >= 0)
        {
            if (unk13ff)
            {
                unk13f8 = 0;
            }
            else
            {
                unk13f8++;
            }
        }

        break;
    }
    case 7:
        if (show_frame)
        {
            unk13f8 = 9;
        }
        else
        {
            unk13f8++;
        }

        break;
    case 8:
    {
        float alpha = unkE0;

        alpha -= 21.333334f * field_rate(g_field_runtime);

        if (alpha <= 0.0f)
        {
            alpha = 0.0f;
            unk13f8++;
        }

        unkE0 = alpha;
        geometry_dirty = 1;
        break;
    }
    case 9:
        LibTextWidget* item = items;

        for (s32 i = 0; i < item_capacity; i++, item++)
        {
            item->unk3d = 0;
        }

        unk1fc.unk3d = 0;
        unk250.unk3d = 0;
        unkf0.unk3d = 0;

        if (show_frame)
        {
            unk16c.transition_state = 5;
            unk13f8++;
        }
        else
        {
            unk13f8 = 11;
        }

        break;
    case 10:
        if (unk16c.in_transition_state(0))
        {
            unk13f8++;
        }

        break;
    case 11:
        unk13f8 = 0;
        unkab = 0;
        func_004662A0(unk13f4);

        if (unk1404)
        {
            destroy();
        }

        break;
    }
}

/**
 * @brief Set the list up for up to 16 items: frame, cursor, markers and item text widgets, attached by the flags.
 * @param capacity Number of items, at most 16.
 * @param flags Bit 0x10000 hides the frame, 0x4 the cursor, 0x8 both markers; 0x2 picks the single marker over the
 *        pair; 0x20 clears unk13f8 and unkab; 0x1, 0x10 and 0x80000000 are kept as flags.
 * @param text_flag Flag passed to each item's text setup.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Frame width.
 * @param height Frame height.
 * @return 1 on success, 0 when a part can't be set up or the capacity is too large.
 */
s32 LibClass174F70::init(s32 capacity, u32 flags, u8 text_flag, float x, float y, float width, float height)
{
    if (capacity > 16)
    {
        return 0;
    }

    item_capacity = capacity;
    item_count = 0;
    unk13f4 = -1;
    unk13f0 = -1;
    unk13fc = 0;
    this->text_flag = text_flag;
    unk13fe = (flags & 0x1) != 0;
    unk13ff = (flags & 0x10) != 0;
    show_frame = (flags & 0x10000) == 0;
    show_cursor = (flags & 0x4) == 0;
    unk1404 = (flags & 0x80000000) != 0;
    bool marker = false;
    bool markers = false;

    if (!(flags & 0x8))
    {
        if (flags & 0x2)
        {
            marker = true;
        }
        else
        {
            markers = true;
        }
    }

    show_marker = marker;
    show_markers = markers;
    lib_container_init(this, 3, x, y, 0, 0.0f, 0);

    if (!unk16c.init_frame(width, height))
    {
        return 0;
    }

    if (show_frame)
    {
        lib_container_attach_widget(this, &unk16c);
    }

    if (!func_0041AD10(&unk1fc, 40.0f, 16.0f, 0.0f, 28.0f))
    {
        return 0;
    }

    if (show_markers)
    {
        lib_container_attach_widget(this, &unk1fc);
    }

    if (!lib_marker_init_rectangle(&unk250, 40.0f, 40.0f, 0.0f, 2.25f))
    {
        return 0;
    }

    if (show_marker)
    {
        lib_container_attach_widget(this, &unk250);
    }

    LibTextWidget* item = items;

    for (s32 i = 0; i < item_capacity; i++, item++)
    {
        if (!lib_text_init_resource_rectangle(item, 0, 0, this->text_flag, 0.0f, 0.0f, 0.0f, 0.0f))
        {
            return 0;
        }

        item->unk18.unk00 = 40.0f;
        item->unk18.unk04 = 16 + i * 28;
        item->needs_redraw = 1;
        lib_container_attach_widget(this, item);
    }

    if (!lib_moving_widget_init_position(&unkf0, 36.0f, 30.0f))
    {
        return 0;
    }

    if (show_cursor)
    {
        lib_container_attach_widget(this, &unkf0);
    }

    LibTextWidget* hidden = items;

    for (s32 i = 0; i < item_capacity; i++, hidden++)
    {
        hidden->unk3d = 0;
    }

    unk1fc.unk3d = 0;
    unk250.unk3d = 0;
    unkf0.unk3d = 0;

    if (flags & 0x20)
    {
        unk13f8 = 0;
        unkab = 0;
    }
    else
    {
        unk13f8 = 1;
    }

    return 1;
}
extern "C" s32 lib_moving_widget_init_position(LibClass175030* object, float x, float y);

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}
