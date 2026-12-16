#include "include_asm.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass157160::get_default_list_kind()
{
    return 3;
}

/** @brief Detach the object and queue it on the resident release queue. */
void FieldClass157160::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/scalar_indicator_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"

/** @brief Initialize the panel. */
inline LibClass1722E0::LibClass1722E0()
{
    unk38 = 2;
}

// TODO: The game calls LibClass174F70's constructor out of line here but inlines its members' constructors in
// the copy; only depth 1 around this function gives both. I don't know what the original did.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Load the window's resource slot, then create and open the two-line list window, widening it to its text.
 * @param object Owner of the window.
 * @return One once the window exists, or zero when the resource or the window can't be created.
 */
extern "C" s32 func_00291450(FieldClass157160* object)
{
    if (!object->resource_slot)
    {
        void* data = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 0, 0);

        if (!data)
        {
            return 0;
        }

        object->resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));

        if (!object->resource_slot)
        {
            return 0;
        }
    }

    if (!object->window)
    {
        object->window = new (0) FieldClass157180;

        if (!object->window)
        {
            return 0;
        }

        object->window->init(120.0f, 190.0f, 400.0f, 84.0f, 2, 0, 0);
        object->window->unk13fc = 0;
        object->window->add_item(object->resource_slot, 5);
        object->window->add_item(object->resource_slot, 4);
        FieldClass157180* window = object->window;
        float widest = 0.0f;

        for (s32 i = 0; i < window->item_count; i++)
        {
            LibTextExtent* bounds = lib_text_measure_bounds(&window->items[i]);

            if (widest < bounds->width)
            {
                widest = bounds->width;
            }
        }

        if (widest != 0.0f)
        {
            widest += 64.0f;
            window->set_position(0.5f * (640.0f - widest), window->translation.y);
            window->unk16c.set_width(widest);
        }

        object->window->unkab = 1;
        lib_queue_display_object(g_field_runtime, object->window);
    }

    return 1;
}
#pragma pop

/** @brief Run the list window and release this object once it has closed. */
void FieldClass157160::update()
{
    FieldClass157180* list = window;

    if (!list)
    {
        return;
    }

    switch (static_cast<s8>(unk1c))
    {
    case 0:
    {
        ResidentContextObject38* state = g_field_context_ref->context->unk38;

        switch (list->unk13f4)
        {
        case -1:
            state->unk14 = 10.0f;
            return;
        case 0:
        case 2:
            state->unk424 = 0;
            break;
        default:
            state->unk424 = 1;
            break;
        }

        state->unk14 = 0.0f;
        unk1c = 2;
        break;
    }
    case 2:
    {
        u8 closed = list->unk13f8 == 0;

        if (closed)
        {
            if (list)
            {
                list->destroy();
                window = 0;
            }

            func_001DD7B0();
        }

        break;
    }
    }
}

/** @brief Release the window's resource slot and clear the context's reference. */
FieldClass157160::~FieldClass157160()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    g_field_context_ref->context->unk38->unk5d4 = 0;
}

/** @brief Start with no window or resource slot, then open the window. */
FieldClass157160::FieldClass157160()
{
    window = 0;
    resource_slot = 0;
    unk1c = 0;
    func_00291450(this);
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the list window. */
inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldClass157180::~FieldClass157180()
{
}

/**
 * @brief Ignore the chosen item.
 * @param result Chosen item number; unused.
 */
void FieldClass157180::func_004662A0(s32 result)
{
}
