#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "main/resident_data.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/text_001ED7E0_callbacks.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/1067-00/text_00207580.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0020DA30.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/text_0027E520.h"
#include "main/decode.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_00293610.h"




typedef struct FieldState270EE0
{
    u8 unk00[0x1D0];
    u32 value;
    u8 unk1d4[0x0C];
    u32 flags;
    u8 unk1e4[0x16];
    u8 unk1fa_0 : 1;
    u8 unk1fa_1 : 1;
    u8 unk1fa_2_7 : 6;
} FieldState270EE0;


/** Delayed release with vtable D_154BF0 in main data: releases its target after a number of frames. */
class FieldClass154BF0 : public FieldListObject
{
public:
    /** @brief Start with no target and no delay. */
    FieldClass154BF0()
    {
        target = 0;
        delay = 0.0f;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass154BF0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count the delay down, then release the target and this object. */
    virtual void update();

    FieldListObject* target;
    float delay;
};

/** Light flicker with vtable D_154BB0 in main data: eases the light's intensity towards random targets. */
class FieldClass154BB0 : public FieldListObject
{
public:
    /** @brief Start with the widest flicker range. */
    FieldClass154BB0()
    {
        range = 40;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass154BB0();

    /** @brief Step the intensity, and pick a new random target and duration when the current one runs out. */
    virtual void update();

    LibLight* light;
    float base;
    float intensity;
    float target;
    float step;
    float timer;
    float scale;
    s32 range;
};

FieldClass154BB0::~FieldClass154BB0()
{
}

void func_0026EEA0(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

s32 func_0026EED0(const void* object)
{
    return 4;
}

// TODO: func_00270190 inlines this but it keeps its out-of-line copy; only auto-inlining does that here.
#pragma push
#pragma auto_inline on
/**
 * @brief Query a height entry's grid at a point inside its band.
 * @param entry Entry to query.
 * @param point Point to query.
 * @param height Receives the grid height.
 * @param range Margin added to the band; zero skips the band test.
 * @return True with the height written, false outside the band or the grid.
 */
bool func_0026EEE0(FieldHeightEntry* entry, const FieldVec4A* point, float* height, s16 range)
{
    if (range)
    {
        if (entry->top + range < point->y)
        {
            return false;
        }

        if (entry->bottom - range > point->y)
        {
            return false;
        }
    }

    float ground = func_004E7250(entry->grid, reinterpret_cast<const LibVector4*>(point));

    if (entry->grid->out_of_range)
    {
        return false;
    }

    *height = ground;
    return true;
}
#pragma pop

/**
 * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
 *        holes skipped, in world space.
 * @param entry Entry to fill.
 * @param grid Grid transform.
 */
void func_0026EFA0(FieldHeightEntry* entry, LibClass175530* grid)
{
    entry->grid = grid;
    s16 highest = -0x7FFE;
    s16 lowest = 0x7FFE;
    LibHeightGrid* cells = grid->grid;
    s32 count = cells->stride * cells->rows;
    s16* heights = cells->heights;

    for (s32 i = 0; i < count; i++, heights++)
    {
        s16 height = *heights;

        if (height != LIB_HEIGHT_GRID_HOLE)
        {
            if (highest < height)
            {
                highest = height;
            }

            if (height < lowest)
            {
                lowest = height;
            }
        }
    }

    if (!grid->matrix_ready)
    {
        grid->update_transform_matrix();
    }

    LibVector4 translation;
    LibVector4 scales;
    translation.x = grid->base_transform.m[0][3];
    translation.y = grid->base_transform.m[1][3];
    translation.z = grid->base_transform.m[2][3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&grid->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    entry->top = translation.y + highest * scales.y;
    entry->bottom = translation.y + lowest * scales.y;
}

/** @brief Step the intensity, and pick a new random target and duration when the current one runs out. */
void FieldClass154BB0::update()
{
    timer -= g_frame_ticks;
    intensity += step;
    light->color.w = intensity;

    if (timer <= 0.0f)
    {
        intensity = target;
        timer = resident_random_range(4, 20);
        target = base + scale * (0.01f * resident_random_range(-range, range));
        step = (target - intensity) / timer;
    }
}

/**
 * @brief Turn on the light flag of every type-0x100 model in the object's entry table that isn't already set up.
 * @param object Object owning the entry table.
 */
extern "C" void func_0026F1F0(FieldClass150F90* object)
{
    LibEntryManager* table = static_cast<LibEntryManager*>(object->unk7c);

    if (!table)
    {
        return;
    }

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(table, 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(table, model)))
    {
        if (model->type_id == 0x100 && !model->func_004A2870() && !D_001B6550)
        {
            model->unk59d_1 = 1;
            model->unk59d_0 = 1;
        }
    }
}

/**
 * @brief Hand the scene over to a fader that releases it in two frames, restore the camera, then run the base reset.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass154C10::func_00204E40(s32 value)
{
    if (unk7c)
    {
        FieldClass154BF0* fader = new (0) FieldClass154BF0;
        fader->target = static_cast<FieldListObject*>(unk7c);
        fader->delay = 2.0f;
        g_update_list->append_node(fader, -1);
        unk7c = 0;
    }

    func_00226340(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14));
    FieldClass151510::func_00204E40(value);
}

/**
 * @brief Reset the actor and release its child, both node lists, its height entries and the buffer at 0x1F4.
 * @param object Actor to release.
 */
void func_0026F3A0(FieldClass154C10* object)
{
    object->func_00204E40(0);
    object->unk8c_0 = 0;

    if (object->unkd8)
    {
        lib_object_detach_owner(object->unkd8);
        object->unkd8->func_001DD7B0();
        object->unkd8 = 0;
    }

    object->unkdc.func_001DD730();
    object->unk154.func_001DD730();
    delete[] object->height_entries;
    object->height_entries = 0;
    delete[] object->cell_masks;
    object->cell_masks = 0;
}

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

extern "C" const char D_31ACF8[];

extern "C" s32 lib_compare_bounded_strings(const char* first, const char* second, s32 count);

/**
 * @brief Attach a random flicker to each light entry named RNDLIGHT.
 * @param actor Actor whose scene is searched.
 */
extern "C" void func_0026F460(FieldClass154C10* actor)
{
    char name[32];

    if (!actor->unk7c)
    {
        return;
    }

    s32 count = static_cast<LibEntryManager*>(actor->unk7c)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (static_cast<LibEntryManager*>(actor->unk7c)->entries[i].metadata->kind != 2)
        {
            continue;
        }

        lib_copy_entry_name(static_cast<LibEntryManager*>(actor->unk7c), i, name);

        if (lib_compare_bounded_strings(name, D_31ACF8, 8) != 0)
        {
            continue;
        }

        FieldClass154BB0* flicker = new (0) FieldClass154BB0;
        flicker->light = static_cast<LibLight*>(static_cast<LibEntryManager*>(actor->unk7c)->entries[i].handle);
        flicker->intensity = flicker->base = flicker->light->color.w;
        flicker->scale = flicker->base;
        flicker->timer = resident_random_range(4, 20);
        flicker->target = flicker->base + flicker->scale * (0.01f * resident_random_range(-flicker->range, flicker->range));
        flicker->step = (flicker->target - flicker->intensity) / flicker->timer;

        switch (name[8])
        {
        case '0':
            flicker->range = 40;
            break;
        case '1':
            flicker->range = 20;
            break;
        }

        actor->unk154.append_node(flicker, -1);
    }
}

extern "C" void func_0020BF50(void* object, void* resource);

/**
 * @brief Forward to the FieldClass151510 handler at 0x20BF50.
 * @param object Receiver, passed through unchanged.
 * @param resource Resource, passed through unchanged.
 * @param first Unused.
 * @param second Unused.
 */
void func_0026F670(void* object, void* resource, s32 first, s32 second)
{
    func_0020BF50(object, resource);
}

/** Keyed context entry linked from the context's entry list. */
struct FieldKeyedContextEntry
{
    u8 unk00[8];
    FieldKeyedContextEntry* next;
    u8 unk0c[8];
    void* value;
    u8 unk18[0x10];
    u32 key;
    u8 flags;
};

/** Context entry list whose sentinel entry starts at offset 0x14. */
struct FieldKeyedContextList
{
    u8 unk00[0x14];
    FieldKeyedContextEntry head;
};

/** Partial context holding its entry list. */
struct FieldKeyedContext
{
    u8 unk00[0xD8];
    FieldKeyedContextList* list;
};

/** Partial owner of the keyed animation list at offset 0xD8. */
struct FieldAnimationListOwner
{
    u8 unk00[0xD8];
    FieldClass154CC0* list;
};

/**
 * @brief Test flag bit 0 of the first context entry with the supplied key.
 * @param context Context containing the keyed entry list.
 * @param key Entry key.
 * @return Flag bit 0, or zero when no entry has the key.
 */
s32 field_context_test_entry_flag(void* context, u32 key)
{
    FieldKeyedContextEntry* entry;
    FieldKeyedContextEntry* head = &static_cast<FieldKeyedContext*>(context)->list->head;

    for (entry = head; ; )
    {
        entry = entry->next;

        if (entry == 0 || head == entry)
        {
            break;
        }

        if (key == entry->key)
        {
            return entry->flags & 1;
        }
    }

    return 0;
}

/**
 * @brief Return the value pointer of the first context entry with the supplied key.
 * @param context Context containing the keyed entry list.
 * @param key Entry key.
 * @return Stored pointer, or null when no entry has the key.
 */
void* field_context_get_entry_value(void* context, u32 key)
{
    FieldKeyedContextEntry* entry;
    FieldKeyedContextEntry* head = &static_cast<FieldKeyedContext*>(context)->list->head;

    for (entry = head; ; )
    {
        entry = entry->next;

        if (entry == 0 || head == entry)
        {
            break;
        }

        if (key == entry->key)
        {
            return entry->value;
        }
    }

    return 0;
}

/**
 * @brief Reset the first entry with the supplied key and apply an integer value.
 * @param context Context containing the keyed entry list.
 * @param key Entry key.
 * @param value Signed integer converted to float by the entry update.
 */
void field_context_apply_entry_value(void* context, u32 key, s32 value)
{
    FieldKeyedContextEntry* entry;
    FieldKeyedContextEntry* head = &static_cast<FieldKeyedContext*>(context)->list->head;

    for (entry = head; ; )
    {
        entry = entry->next;

        if (entry == 0 || head == entry)
        {
            break;
        }

        if (key == entry->key)
        {
            func_002077B0(reinterpret_cast<FieldState2C*>(entry), value);
            break;
        }
    }
}

/**
 * @brief Add a keyed animation entry to the owner's animation list, when it has one.
 * @param owner Owner of the list.
 * @param data Animation resource.
 * @param key Key the entry is looked up by.
 */
extern "C" void func_0026F780(FieldAnimationListOwner* owner, void* data, u32 key)
{
    if (owner->list)
    {
        owner->list->append_node(new (0) FieldClass151240(data, key), -1);
    }
}

/** Link of a keyed state list. */
struct FieldKeyedLink26F870
{
    u8 unk00[8];
    FieldKeyedLink26F870* next;
};

/** Keyed state list element with a position, a key, a 16-character name and a state. */
struct FieldKeyedState26F870
{
    FieldKeyedLink26F870 link;
    u8 unk0c[0x14];
    FieldVec4A position;
    u8 unk30[0xB4];
    s16 key;
    u8 unke6[6];
    char name[0x10];
    u8 unkfc;
    s8 state;
};

/** Owner of a keyed state list whose sentinel starts at offset 0xDC. */
struct FieldKeyedStateOwner26F870
{
    u8 unk00[0xDC];
    FieldKeyedLink26F870 head;
};

/**
 * @brief Find the keyed state list element with the given 16-character name.
 * @param object List owner.
 * @param name Name to look for.
 * @return The element, or null.
 */
extern "C" void* func_0026F800(FieldKeyedStateOwner26F870* object, const char* name)
{
    FieldKeyedLink26F870* node = &object->head;

    for (;;)
    {
        node = node->next;

        if (!node || &object->head == node)
        {
            break;
        }

        FieldKeyedState26F870* element = reinterpret_cast<FieldKeyedState26F870*>(node);

        if (!strncmp(element->name, name, 0x10))
        {
            return element;
        }
    }

    return 0;
}


/**
 * @brief Test whether the list holds an element with the key whose state is 1 to 5.
 * @param context List owner.
 * @param selector Key to look for.
 * @return One when such an element exists, otherwise zero.
 */
s32 func_0026F870(void* context, s32 selector)
{
    const FieldKeyedStateOwner26F870* object = static_cast<const FieldKeyedStateOwner26F870*>(context);
    const FieldKeyedLink26F870* node = &object->head;
    const FieldKeyedLink26F870* sentinel = node;

    for (;;)
    {
        node = node->next;
        bool absent = !node;

        if (absent || sentinel == node)
        {
            break;
        }

        const FieldKeyedState26F870* element = reinterpret_cast<const FieldKeyedState26F870*>(node);

        if (selector == element->key)
        {
            bool active;

            if (element->state <= 0 || element->state >= 6)
            {
                active = false;
            }
            else
            {
                active = true;
            }

            if (active)
            {
                return 1;
            }
        }
    }

    return 0;
}

// TODO: Guessed shape. The game reads left.x before right.x and leaves two dead copies, like FieldVec4B's
// subtract() called from operator-=; those read right.x first, so these stand-ins keep x in a local.
/**
 * @brief Subtract the first three components of a vector in place.
 * @param left Vector to update.
 * @param right Vector to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B field_subtract_xyz(FieldVec4B& left, const FieldVec4A& right)
{
    float x = left.x;
    left.x = x - right.x;
    left.y -= right.y;
    left.z -= right.z;
    return left;
}

/**
 * @brief Subtract the first three components of a vector in place.
 * @param left Vector to update.
 * @param right Vector to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B field_subtract_assign(FieldVec4B& left, const FieldVec4A& right)
{
    field_subtract_xyz(left, right);
    return left;
}

/** Partial field object with a position and the word func_0026F8F0 requires. */
struct FieldActor26F8F0
{
    u8 unk00[0x20];
    FieldVec4A position;
    u8 unk30[0x548];
    u32 unk578;
};

/**
 * @brief Pass a value to every keyed element within 200 units of the object with a key.
 * @param context List owner.
 * @param selector Key of the object.
 * @param value Value passed to each element.
 * @return Always 0.
 */
s32 func_0026F8F0(void* context, s32 selector, u32 value)
{
    FieldKeyedStateOwner26F870* object = static_cast<FieldKeyedStateOwner26F870*>(context);
    FieldActor26F8F0* actor = reinterpret_cast<FieldActor26F8F0*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), selector, 8));

    if (!actor->unk578)
    {
        return 0;
    }

    FieldKeyedLink26F870* node = &object->head;

    for (;;)
    {
        node = node->next;

        if (!node)
        {
            break;
        }

        bool end;

        if (&object->head == node)
        {
            end = true;
        }
        else
        {
            end = false;
        }

        if (end)
        {
            break;
        }

        FieldKeyedState26F870* element = reinterpret_cast<FieldKeyedState26F870*>(node);

        if (element->key == -1)
        {
            continue;
        }

        FieldVec4B delta(actor->position);
        field_subtract_assign(delta, element->position);

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(delta)) <= 200.0f)
        {
            func_00289EF0(reinterpret_cast<FieldFadeState289EF0*>(element), value, 0.0f);
            return 0;
        }
    }

    return 0;
}

/**
 * @brief Start the nearest unkeyed element within 300 units of the object with a key.
 * @param context List owner.
 * @param selector Key of the object.
 * @param value Value passed to the element.
 * @return 1 when an element is started; otherwise 0.
 */
s32 func_0026FA40(void* context, s32 selector, u32 value)
{
    FieldActor26F8F0* actor = reinterpret_cast<FieldActor26F8F0*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), selector, 8));

    if (!actor->unk578)
    {
        return 0;
    }

    FieldVec4A nearest_delta;
    float nearest_distance = 3.4028235e38f;
    FieldKeyedStateOwner26F870* object = static_cast<FieldKeyedStateOwner26F870*>(context);
    FieldKeyedLink26F870* node = &object->head;
    FieldKeyedState26F870* nearest = 0;

    for (;;)
    {
        node = node->next;

        if (!node)
        {
            break;
        }

        bool end;

        if (&object->head == node)
        {
            end = true;
        }
        else
        {
            end = false;
        }

        if (end)
        {
            break;
        }

        FieldKeyedState26F870* element = reinterpret_cast<FieldKeyedState26F870*>(node);

        if (element->key != -1)
        {
            continue;
        }

        func_0028B0E0(reinterpret_cast<FieldFadeState289EF0*>(element));
        FieldVec4B delta(actor->position);
        field_subtract_assign(delta, element->position);
        float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(delta));

        if (distance <= 300.0f && nearest_distance > distance)
        {
            nearest_distance = distance;
            nearest = element;
            nearest_delta = reinterpret_cast<const FieldVec4A&>(delta);
        }
    }

    if (nearest)
    {
        func_0028A260(reinterpret_cast<FieldFadeState289EF0*>(nearest), &nearest_delta,
                      reinterpret_cast<FieldClass152430*>(actor), selector, value);
        return 1;
    }

    return 0;
}

/** Door state with vtable D_156F60 in main data, laid out as FieldFadeState289EF0. */
class FieldClass156F60 : public FieldListObject
{
public:
    /** @brief Clear the door's links and flags. */
    FieldClass156F60()
    {
        FieldFadeState289EF0* state = reinterpret_cast<FieldFadeState289EF0*>(this);
        state->unkbc = 0;
        state->unkc0 = 0;
        state->unkc4 = 0;
        state->channel = 0;
        state->unke6 = 0;
        state->unke7_0 = 0;
        state->key = 0xFFFF;
        state->state = 0;
        state->unkcc = 0;
        state->unkdc = 1.0f;
        state->unke0 = 0.0f;
        state->unke8 = 0.0f;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass156F60();

    u8 unk14[0xEC];
};

extern "C" {
extern const char D_31AD08[];
extern const char D_31AD18[];
extern const char D_31AD28[];
}

/** Per-door setting matched by name. */
struct FieldDoorSetting
{
    float unk00;
    char name[0x11];
    s8 state;
    u8 unk16[2];
};

/**
 * @brief Create a door state for each door node, apply its named settings, then free the settings table.
 * @param actor Actor whose scene is searched.
 */
extern "C" void func_0026FC00(FieldClass154C10* actor)
{
    char name[32];

    for (void* node = lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0); node != 0;
         node = lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), node))
    {
        lib_copy_handle_entry_name(static_cast<LibEntryManager*>(actor->unk7c), node, name);
        bool door = false;

        if (lib_compare_bounded_strings(name, D_31AD08, 10) == 0)
        {
            door = true;
        }
        else if (lib_compare_bounded_strings(name, D_31AD18, 9) == 0)
        {
            door = true;
        }
        else if (lib_compare_bounded_strings(name, D_31AD28, 8) == 0)
        {
            door = true;
        }

        if (!door)
        {
            continue;
        }

        FieldClass156F60* object = new (0) FieldClass156F60;

        if (func_0028BA70(reinterpret_cast<FieldFadeState289EF0*>(object), node, static_cast<LibEntryManager*>(actor->unk7c), static_cast<FieldClass151260*>(actor->unkd8)->animation))
        {
            actor->unkdc.append_node(object, -1);

            if (actor->unk1cc)
            {
                for (s32 i = 0; i < 16; i++)
                {
                    if (strcmp(name, reinterpret_cast<FieldDoorSetting*>(actor->unk1cc)[i].name) == 0)
                    {
                        reinterpret_cast<FieldFadeState289EF0*>(object)->unke8 = reinterpret_cast<FieldDoorSetting*>(actor->unk1cc)[i].unk00;
                        reinterpret_cast<FieldFadeState289EF0*>(object)->state = reinterpret_cast<FieldDoorSetting*>(actor->unk1cc)[i].state;
                        break;
                    }
                }
            }
        }
        else
        {
            delete object;
        }
    }

    delete[] reinterpret_cast<FieldDoorSetting*>(actor->unk1cc);
    actor->unk1cc = 0;
}

FieldClass156F60::~FieldClass156F60()
{
}

/** Shape list node with its key at offset 0x6E. */
struct FieldShapeNode26FF10
{
    u8 unk00[8];
    FieldShapeNode26FF10* next;
    u8 unk0c[0x62];
    u16 key;
};

/** Shape list whose sentinel starts at offset 0x10. */
struct FieldShapeList26FF10
{
    u8 unk00[0x10];
    u8 head[8];
    FieldShapeNode26FF10* first;
};

/** Field object with its shape list at offset 0xA8. */
struct FieldShapeOwner26FF10
{
    u8 unk00[0xA8];
    FieldShapeList26FF10* shapes;
};

/**
 * @brief Remove the first shape with the key from the object's shape list.
 * @param context Field object.
 * @param key Shape key.
 */
void func_0026FF10(void* context, u16 key)
{
    FieldShapeList26FF10* list = static_cast<FieldShapeOwner26FF10*>(context)->shapes;

    if (!list)
    {
        return;
    }

    FieldShapeNode26FF10* node = list->first;

    for (;;)
    {
        FieldShapeNode26FF10* current = node;

        if (!current || reinterpret_cast<FieldShapeNode26FF10*>(list->head) == current)
        {
            break;
        }

        node = node->next;

        if (current->key == key)
        {
            func_0020E090(reinterpret_cast<FieldClass151640*>(list), reinterpret_cast<FieldListObject*>(current));
            break;
        }
    }
}

void func_0026FF70(FieldRoot26FF70* root)
{
    struct FieldClass151640* object = root->unkA8;
    FieldContext26FF70* context;
    func_0045B210(object, root->unkB0);
    func_0045B110(object, static_cast<LibScene*>(root->unk7C));
    context = root->unkD8;

    if (context->unk8c != 0)
    {
        func_0020DDD0(object, context);
    }
}

/**
 * @brief Create the root's shape resource unless it has one.
 * @param root Field receiver that owns the resource.
 * @return Always 1.
 */
extern "C" s32 func_0026FFD0(FieldRoot26FF70* root)
{
    if (root->unkA8)
    {
        return 1;
    }

    root->unkA8 = new (0) FieldClass151640;
    return 1;
}

/**
 * @brief Set the colour modulation of every renderable entry, then remember it.
 * @param root Object owning the renderable entries.
 * @param color Colour modulation.
 */
void func_00270100(FieldRoot26FF70* root, const LibVector4* color)
{
    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(root->unk7C), 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(root->unk7C), entry)))
    {
        copy_vector(&entry->color_modulation, color);
        entry->update_combined_color_factor();
    }

    copy_vector(&root->unkC0, color);
}

extern "C" s32 func_0045DCC0(LibVector4* points);

/**
 * @brief Find a point's cell in a grid of 1000-unit cells.
 * @param columns Cells per row.
 * @param x Distance from the grid's left edge.
 * @param z Distance from the grid's near edge.
 * @return Cell index.
 */
static inline s16 field_cell_index(s8 columns, float x, float z)
{
    return (s8)(s32)(x / 1000.0f) + columns * (s8)(s32)(z / 1000.0f);
}

/** Down ray for the shape height test: a start point and a direction. */
struct FieldHeightRay
{
    FieldVec4A start;
    FieldVec4A direction;
};

/**
 * @brief Collect the ground heights under a point: from the height entries of the point's grid cell (or every entry
 *        when there is no cell grid), then from the shape lists when asked to.
 * @param object Object owning the height entries and the shape lists.
 * @param point Point to test; without a cell grid its w is set to one.
 * @param heights Receives up to eight heights.
 * @param range Margin added to each entry's band; zero skips the band test.
 * @param use_shapes Nonzero to also cast a ray down through the shape lists.
 * @return How many heights were stored.
 */
extern "C" s32 func_00270190(FieldClass154C10* object, const FieldVec4A* point, float* heights, s16 range, bool use_shapes)
{
    s32 count = 0;
    float height;

    if (object->height_entries)
    {
        if (object->cell_masks)
        {
            if (point->x < object->cell_bounds.min_x || !(point->x < object->cell_bounds.max_x))
            {
                goto shapes;
            }

            if (point->z < object->cell_bounds.min_z || !(point->z < object->cell_bounds.max_z))
            {
                goto shapes;
            }

            u32 mask = object->cell_masks[field_cell_index(object->cell_columns, point->x - object->cell_bounds.min_x,
                                                           point->z - object->cell_bounds.min_z)];

            if (mask)
            {
                for (s32 i = 0; i < 32 && count < 8; i++)
                {
                    if (mask & (1 << i))
                    {
                        if (func_0026EEE0(&object->height_entries[i], point, &height, range))
                        {
                            heights[count++] = height;
                        }
                    }
                }
            }
        }
        else
        {
            const_cast<FieldVec4A*>(point)->w = 1.0f;

            for (s32 i = 0; i < object->height_entry_count && count < 8; i++)
            {
                if (func_0026EEE0(&object->height_entries[i], point, &height, range))
                {
                    heights[count++] = height;
                }
            }
        }
    }

shapes:
    if (object->unk1fa_1 && object->unkA8 && use_shapes)
    {
        FieldHeightRay ray;
        FieldVec4A down(0.0f, -1.0f, 0.0f, 1.0f);
        FieldVec4A start = *point;
        start.y += 100.0f;
        ray.start = start;
        ray.direction = down;

        for (s32 i = 0; i < 2; i++)
        {
            u8 hit;

            if (i == 0)
            {
                if (!object->unkA8->unk00)
                {
                    continue;
                }

                hit = func_0045D030(object->unkA8, &ray);
            }
            else
            {
                hit = func_0020D060(reinterpret_cast<FieldShapeListOwner20*>(object->unkA8), &ray);
            }

            if (!hit)
            {
                continue;
            }

            LibVector4 points[2];
            s32 found = func_0045DCC0(points);

            if (!found)
            {
                continue;
            }

            if (found == 1)
            {
                heights[count++] = points[0].y;
            }
            else
            {
                heights[count++] = points[0].y < points[1].y ? points[0].y : points[1].y;
            }
        }
    }

    return count;
}

/** @brief Under the field heap, re-add the child, rebuild its scene data, reset the actor and its shapes, and refresh. */
void FieldClass154C10::func_00204210()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk70);

    if (unkd8)
    {
        g_update_list->append_node(unkd8, -1);
    }

    if (unk1d4)
    {
        static_cast<FieldClass151260*>(unkd8)->func_002078F0(unk1d4, unk7c);
        func_0026FC00(this);
    }

    if (unkB0)
    {
        func_0020BE50();
    }

    if (unkA8)
    {
        func_001DEE90(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
    }

    func_0026F460(this);
    resident_exchange_allocation_heap(heap);
}

/** @brief Apply a pending scene show request once the gate allows it, then update the actor and both lists. */
void FieldClass154C10::update()
{
    if (unk1fa_2 && func_00204420())
    {
        unk1fa_2 = false;
        func_00472A00(static_cast<LibEntryManager*>(unk7c), false);
    }

    FieldClass151510::update();
    unkdc.update_nodes();
    unk154.update_nodes();
}

extern "C" {
extern u8 D_001B65A0;
extern const char D_31AD38[];
}

extern "C" s32 func_002047D0(FieldClass150F90* object, bool separate, s32 flag);

extern "C" void func_00203F30(FieldClass150F90* object, u8 enabled);

extern "C" void func_00472570(LibEntryManager* manager, s32 check);

extern "C" void* func_00472C90(const LibEntryManager* manager, void* handle);

extern "C" void* func_004731A0(const LibEntryManager* manager);

/** Partial kind-8 scene entry part at 0x5A4: its byte at 0x88. */
struct FieldModelPart5A4
{
    u8 unk00[0x88];
    u8 unk88;
};

/** Partial kind-8 scene entry object: its flags at 0x6A and its part at 0x5A4. */
struct FieldModelEntry
{
    u8 unk00[0x6A];
    u16 unk6a;
    u8 unk6c[0x538];
    FieldModelPart5A4 unk5a4;
};

/** Partial height grid flags. */
struct FieldHeightGridFlags
{
    u8 unk00[0x50];
    u8 unk50;
    u8 unk51;
    u8 unk52[0xF];
    u8 unk61;
};

/**
 * @brief Set a bit in every cell mask of a rectangle of the object's cell grid.
 * @param object Object that owns the grid.
 * @param x_start First column.
 * @param z First row.
 * @param x_end Column past the last one.
 * @param z_end Row past the last one.
 * @param bit Bit to set.
 */
static inline void field_mark_cells(FieldClass154C10* object, s32 x_start, s32 z, s32 x_end, s32 z_end, u32 bit)
{
    for (; z < z_end; z++)
    {
        for (s32 x = x_start; x < x_end; x++)
        {
            object->cell_masks[x + z * object->cell_columns] |= bit;
        }
    }
}

/**
 * @brief Load the object's scene, then build its height entries and the cell grid that says which entries cover
 *        each 1000-unit cell.
 * @param object Object to set up.
 */
extern "C" void func_00270770(FieldClass154C10* object)
{
    D_001B65A0 = 0;

    if (!func_002047D0(object, 0, 1))
    {
        D_001B65A0 = g_field_context_ref->context->unkdf_0 != 0;
        return;
    }

    D_001B65A0 = g_field_context_ref->context->unkdf_0 != 0;
    func_00472570(static_cast<LibEntryManager*>(object->unk7c), 0);

    if (object->unk1e0 & 8)
    {
        func_004724A0(static_cast<LibEntryManager*>(object->unk7c));
    }

    object->unk80 = lib_find_transform_entry(static_cast<LibEntryManager*>(object->unk7c), D_31AD38);
    func_00203F30(object, 1);
    func_00472A00(static_cast<LibEntryManager*>(object->unk7c), 1);
    s32 count = static_cast<LibEntryManager*>(object->unk7c)->header->count;

    for (s32 i = 0; i < count; i++)
    {

        if (static_cast<LibEntryManager*>(object->unk7c)->entries[i].metadata->kind == 8)
        {
            FieldModelEntry* model = static_cast<FieldModelEntry*>(static_cast<LibEntryManager*>(object->unk7c)->entries[i].handle);
            FieldModelPart5A4* part = &model->unk5a4;

            if (part)
            {
                part->unk88 = 2;
            }

            model->unk6a &= ~1;
        }
    }

    LibClass175530* grid = static_cast<LibClass175530*>(func_004731A0(static_cast<LibEntryManager*>(object->unk7c)));
    object->height_entry_count = 0;

    while (grid)
    {
        object->height_entry_count++;
        grid = static_cast<LibClass175530*>(func_00472C90(static_cast<LibEntryManager*>(object->unk7c), grid));
    }

    if (object->height_entry_count)
    {
        object->height_entries = new (0) FieldHeightEntry[object->height_entry_count];
        grid = static_cast<LibClass175530*>(func_004731A0(static_cast<LibEntryManager*>(object->unk7c)));
        s32 found = 0;
        FieldHeightBounds total;
        total.min_x = 3.4028235e38f;
        total.min_z = 3.4028235e38f;
        total.max_x = -3.4028235e38f;
        total.max_z = -3.4028235e38f;
        FieldHeightBounds* bounds = new (0) FieldHeightBounds[object->height_entry_count];

        while (grid)
        {
            func_0026EFA0(&object->height_entries[found], grid);
            s32* extent = &grid->grid->min_x;
            grid->update_transform_matrix();
            LibVector4 corner;
            FieldHeightBounds box;
            corner.x = extent[0];
            corner.y = 0.0f;
            corner.z = extent[1];
            corner.w = 1.0f;
            vu0_dot_matrix_rows(grid->get_transform_matrix(), &corner, &corner);
            box.min_x = corner.x;
            box.min_z = corner.z;
            corner.x = extent[2];
            corner.y = 0.0f;
            corner.z = extent[3];
            corner.w = 1.0f;
            vu0_dot_matrix_rows(grid->get_transform_matrix(), &corner, &corner);
            box.max_x = corner.x;
            box.max_z = corner.z;

            if (!(box.min_x <= box.max_x))
            {
                float swap = box.min_x;
                box.min_x = box.max_x;
                box.max_x = swap;
            }

            if (!(box.min_z <= box.max_z))
            {
                float swap = box.min_z;
                box.min_z = box.max_z;
                box.max_z = swap;
            }

            if (!(total.min_x <= box.min_x))
            {
                total.min_x = box.min_x;
            }

            if (!(total.min_z <= box.min_z))
            {
                total.min_z = box.min_z;
            }

            if (total.max_x < box.max_x)
            {
                total.max_x = box.max_x;
            }

            if (total.max_z < box.max_z)
            {
                total.max_z = box.max_z;
            }

            bounds[found] = box;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk50 = 1;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk61 = 0;
            reinterpret_cast<FieldHeightGridFlags*>(grid)->unk51 = 0;
            found++;
            grid = static_cast<LibClass175530*>(func_00472C90(static_cast<LibEntryManager*>(object->unk7c), grid));
        }

        if (object->height_entry_count <= 32)
        {
            object->cell_bounds = total;
            object->cell_columns = (1000.0f + (total.max_x - total.min_x) - 1.0f) / 1000.0f;
            object->cell_rows = (1000.0f + (total.max_z - total.min_z) - 1.0f) / 1000.0f;

            if (!object->cell_columns)
            {
                object->cell_columns = 1;
            }

            if (!object->cell_rows)
            {
                object->cell_rows = 1;
            }

            object->cell_masks = new (0) u32[object->cell_columns * object->cell_rows];

            if (object->cell_masks)
            {
                memset_guess(object->cell_masks, 0, object->cell_columns * sizeof(u32) * object->cell_rows);

                for (s32 j = 0; j < found; j++)
                {
                    FieldHeightBounds* box = &bounds[j];
                    s32 x_start = (box->min_x - total.min_x) / 1000.0f;
                    s32 z = (box->min_z - total.min_z) / 1000.0f;
                    s32 x_end = 1.0f + (box->max_x - total.min_x) / 1000.0f;
                    s32 z_end = 1.0f + (box->max_z - total.min_z) / 1000.0f;

                    if (object->cell_columns < x_end)
                    {
                        x_end = object->cell_columns;
                    }

                    if (object->cell_rows < z_end)
                    {
                        z_end = object->cell_rows;
                    }

                    field_mark_cells(object, x_start, z, x_end, z_end, 1 << j);
                }
            }
        }

        delete[] bounds;
    }

    object->unk1fa_2 = 1;
    object->unk8c_3 = 1;
}

void func_00270EB0(FieldState270EE0* object, u32 flags)
{
    object->flags = flags;
    object->unk1fa_1 = (flags & 2) != 0;
}

void func_00270EE0(FieldState270EE0* object, u32 value, u32 flags)
{
    object->unk1fa_0 = 0;
    object->value = value;
    object->flags = flags;
    object->unk1fa_1 = (flags & 2) != 0;
}

/**
 * @brief Create the object's scene from its data, hand its script data to the field script unless asked not to, and
 * create the animation list when the channel is created.
 * @param object Object to set up.
 * @param mode Mode passed to the field script.
 * @param skip_script Nonzero to leave the field script alone.
 */
extern "C" void func_00270F30(FieldClass154C10* object, s32 mode, s32 skip_script)
{
    object->unk7c = new (0) FieldClass158820;
    lib_scene_use_data(static_cast<LibScene*>(object->unk7c), (u8*)RESIDENT_ALIGN_RESOURCE(object->unk1d0));
    func_00270770(object);

    if (!skip_script)
    {
        reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
            ->func_00217AD0((void*)RESIDENT_ALIGN_RESOURCE(object->unk1d8),
                            (void*)RESIDENT_ALIGN_RESOURCE(object->unk1dc), mode);
    }

    if (!object->func_0020BF00())
    {
        return;
    }

    object->unkB0 = (void*)RESIDENT_ALIGN_RESOURCE(object->unkAC);
    object->unkd8 = new (0) FieldClass151260;

    // TODO: This check does nothing, but the game reads unkd8 back here; I think code after it was removed.
    if (!object->unkd8)
    {
        return;
    }
}

void FieldClass154C10::func_001DD7B0()
{
    if (unkd8 != 0)
    {
        lib_object_detach_owner(unkd8);
        unkd8->func_001DD7B0();
        unkd8 = 0;
    }

    FieldClass150F90::func_001DD7B0();
    func_00226340(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14));
}

/** Field list object that owns an allocation, with vtable D_154BD0 in main data. */
class FieldClass154BD0 : public FieldListObject
{
public:
    /** @brief Start without an allocation. */
    FieldClass154BD0()
    {
        allocation = 0;
    }

    virtual ~FieldClass154BD0();

    /** @brief Detach the object, then delete it through its virtual handler. */
    virtual void update();

    void* allocation;
};

// TODO: Out of line in text_00207AF0, inlined into ~FieldClass154C10 here.
inline FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}

/** @brief Release the lists, buffers and scene, hand the pending allocation to a release object, then destroy the actor. */
FieldClass154C10::~FieldClass154C10()
{
    unkdc.func_001DD730();
    unk154.func_001DD730();
    delete[] height_entries;
    height_entries = 0;
    delete[] cell_masks;
    cell_masks = 0;
    delete static_cast<u8*>(unkAC);
    unkAC = 0;

    if (!unk1fa_3)
    {
        delete[] reinterpret_cast<u8*>(unk1d8);
        unk1d8 = 0;
        delete reinterpret_cast<u8*>(unk1dc);
        unk1dc = 0;
    }

    delete[] static_cast<u8*>(unk1d4);
    unk1d4 = 0;

    if (unk7c)
    {
        static_cast<LibEntryManager*>(unk7c)->destroy();
        unk7c = 0;
    }

    delete[] reinterpret_cast<u8*>(unk1cc);
    unk1cc = 0;

    if (!unk1fa_0 && unk1d0)
    {
        FieldClass154BD0* release = new (0) FieldClass154BD0;
        release->allocation = reinterpret_cast<void*>(unk1d0);
        g_update_list->append_node(release, -1);
        unk1d0 = 0;
    }
}

/** @brief Clear the height entries, the owned child and the state, and set type bit 0x80. */
FieldClass154C10::FieldClass154C10()
{
    height_entries = 0;
    unk7c = 0;
    unk1d0 = 0;
    unk1d8 = 0;
    unk1dc = 0;
    unk1d4 = 0;
    unkd8 = 0;
    unk1cc = 0;
    unk1fa_0 = 0;
    height_entry_count = 0;
    unk1e0 = 0;
    reinterpret_cast<FieldVec4B&>(unkc0) = FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f);
    unk1fa_1 = 0;
    unk1fa_2 = 0;
    unk1fa_3 = 0;
    cell_masks = 0;
    unk78 |= 0x80;
}


/** @brief Queue the owned allocation for release, then destroy the object. */
FieldClass154BD0::~FieldClass154BD0()
{
    if (allocation)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
    }
}

/** @brief Detach the object, then delete it through its virtual handler. */
void FieldClass154BD0::update()
{
    lib_object_detach_owner(this);
    func_001DD7B0();
}


/** @brief Destroy the object. */
FieldClass154BF0::~FieldClass154BF0()
{
}

/** @brief Count the delay down, then release the target and this object. */
void FieldClass154BF0::update()
{
    if (!(delay <= 0.0f))
    {
        delay -= 1.0f;
    }
    else
    {
        if (target)
        {
            target->func_001DD7B0();
        }

        lib_object_detach_owner(this);
        func_001DD7B0();
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass154BF0::get_default_list_kind()
{
    return 9;
}

// TODO: FieldHeapSceneResourceLoader keeps its destructor out of line, but this one inlines it.
/** @brief Destroy the inherited resource-loader state. */
inline FieldHeapSceneResourceLoader::~FieldHeapSceneResourceLoader()
{
}

/** @brief Destroy the context loader. */
FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

/**
 * @brief Release request buffers and delay the next read when cleanup found a buffer.
 * @return The inherited request-release result.
 */
s32 FieldContextResourceLoader::poll_request_release()
{
    s32 result = FieldSceneResourceLoader::poll_request_release();

    if (result == 1)
    {
        start_delay = 10;
    }

    return result;
}

/** @brief Notify the context callback and finish the loader requests. */
void FieldContextResourceLoader::finish_requests()
{
    FieldClass1DD400* child = completion_callback;

    if (child != 0)
    {
        child->func_001DDB30(this);
    }

    request_state = 5;
}

/**
 * @brief Advance retained resource reads and handle cancellation or field-state changes.
 *
 * The first read waits for the start delay and for any other scene loader that still holds
 * buffers; a finished set of requests notifies the completion callback.
 * @param cancel_request One requests cancellation; zero advances loading.
 */
void FieldContextResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
        if (g_field_context_ref->context->unkdd.unk6)
        {
            break;
        }

        if (!cancel_request)
        {
            if (field_records_blocked())
            {
                return;
            }

            if (current_request == 0)
            {
                if (start_delay > 0)
                {
                    start_delay--;
                    return;
                }

                FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(owner);
                LibListSentinel* node = &list->sentinel;
                bool busy = false;

                for (;;)
                {
                    node = node->next;

                    if (&list->sentinel == node)
                    {
                        break;
                    }

                    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(node);

                    if ((loader->get_load_kind() == 1 || loader->get_load_kind() == 2) && this != loader && loader->poll_request_release() == 2)
                    {
                        busy = true;
                    }
                }

                if (busy)
                {
                    return;
                }
            }

            for (; current_request < request_count; current_request++)
            {
                if (!requests[current_request].unk16_0)
                {
                    break;
                }
            }

            if (current_request >= request_count)
            {
                request_state = 2;
                return;
            }

            FlushCache(0);
            func_00433AA0();
            void* buffer = func_00433880((requests[current_request].byte_capacity + 0x7FF) & ~0x7FF, 0x80);

            if (!buffer)
            {
                return;
            }

            FieldSceneResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer;
            record->unk08_0 = 0;
            start_current_read();
        }
        else
        {
            start_delay = 10;
        }

        return;
    case 1:
        if (g_field_context_ref->context->unkdd.unk6)
        {
            return;
        }

        break;
    case 2:
        if (field_records_blocked())
        {
            return;
        }

        {
            FieldClass1DD400* child = completion_callback;

            if (child != 0)
            {
                child->func_001DDB30(this);
            }
        }

        request_state = 5;
        break;
    }

    if (request_state != 0 && request_state != 2)
    {
        FieldSceneResourceLoader::update_requests(cancel_request);
    }
}

/** @brief Consume completion and advance past requests already marked available. */
void FieldContextResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        do
        {
            current_request++;
        } while (current_request < request_count && requests[current_request].unk16_0);

        if (current_request >= request_count)
        {
            request_state = 2;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Queue the scene, data and optional auxiliary file requests for a field resource.
 * @param loader Loader to queue on.
 * @param resource_index Field resource index.
 * @param policy 0 loads the auxiliary file when it differs from the current one's, 1 always, 2 never.
 */
void func_00271C60(FieldContextResourceLoader* loader, s32 resource_index, u8 policy)
{
    loader->resource_index = resource_index;
    loader->auxiliary_policy = policy;

    switch (policy)
    {
    case 0:
        if (D_303CB0[resource_index].auxiliary_file_offset != D_303CB0[g_field_context_ref->context->unk08->unkb8].auxiliary_file_offset)
        {
            loader->load_auxiliary = 1;
        }
        else
        {
            loader->load_auxiliary = 0;
        }

        break;
    case 1:
        loader->load_auxiliary = 1;
        break;
    case 2:
        loader->load_auxiliary = 0;
        break;
    }

    if ((s32)resident_get_resource_size(g_resource_archive, D_303CB0[loader->resource_index].file_key) > 0x800)
    {
        field_append_file_request(loader, D_303CB0[loader->resource_index].file_key, 0);
    }

    FieldSceneResourceRequest* record = field_append_file_request(loader, D_303CB0[loader->resource_index].file_key + 1, 1);
    record->byte_capacity = (D_303CB0[loader->resource_index].byte_count + 0x7FF) & ~0x7FF;

    if (loader->load_auxiliary)
    {
        field_append_file_request(loader, func_002D4B30(loader->resource_index, 0), 2);
    }
}

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param loader Resource loader.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
extern "C" FieldSceneResourceRequest* field_append_file_request(FieldContextResourceLoader* loader, s32 file_key, s32 kind)
{
    if (loader->request_count >= loader->request_capacity)
    {
        return 0;
    }

    loader->requests[loader->request_count].reset_request();
    loader->requests[loader->request_count].file_key = file_key;
    loader->requests[loader->request_count].set_capacity(resident_get_resource_size(g_resource_archive, loader->requests[loader->request_count].file_key));
    loader->requests[loader->request_count].slot_index = loader->request_count;
    loader->requests[loader->request_count].kind = kind;
    loader->request_count++;
    return &loader->requests[loader->request_count - 1];
}

/** @brief Destroy the field node and its secondary list. */
FieldClass154CC0::~FieldClass154CC0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass154CC0::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldClass154CC0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** List object with four hook slots after the FieldListObject ones. */
class FieldListHooks2720C0 : public FieldListObject
{
public:
    virtual void func_slot1c();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();
};

/** Owner of a hook list whose sentinel starts at offset 0x14. */
struct FieldHookList2720C0
{
    u8 unk00[0x14];
    FieldClass150060 head;
};

/**
 * @brief Run slot 0x24 on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
extern "C" void func_002720C0(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldListHooks2720C0*>(current)->func_slot24();
    }
}

/** @brief Default handler that performs no work. */
void FieldClass1553B0::func_00272130()
{
}

/**
 * @brief Run slot 0x28 on every listed object.
 * @param object Owner of the list.
 */
extern "C" void func_00272140(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldClass150060* node = &list->head;

    for (;;)
    {
        node = node->unk08;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldListHooks2720C0*>(node)->func_slot28();
    }
}

/** @brief Default handler that performs no work. */
void FieldClass1553B0::func_002721A0()
{
}

/**
 * @brief Run slot 0x1C on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
extern "C" void func_002721B0(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldClass150060* node = list->head.unk08;

    for (;;)
    {
        FieldClass150060* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->unk08;
        static_cast<FieldListHooks2720C0*>(current)->func_slot1c();
    }
}

/** @brief Default reset handler. */
void FieldClass1553B0::func_00272220()
{
}

/**
 * @brief Run slot 0x20 on every listed object.
 * @param object Owner of the list.
 */
extern "C" void func_00272230(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldClass150060* node = &list->head;

    for (;;)
    {
        node = node->unk08;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldListHooks2720C0*>(node)->func_slot20();
    }
}

/** @brief Clear the controller's state bit. */
void FieldClass1553B0::func_00272290()
{
    unk1C_0 = 0;
}

/** @brief Advance the list's objects when their update conditions hold. */
void FieldClass154CC0::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->unkde_1 || ctx->unkdd.unk7 || ctx->unkdd.unk1 || ctx->unkdd.unk5 || !ctx->unk08->current_object)
    {
        return;
    }

    update_nodes();
}
