#include "include_asm.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldListWindowOpener::get_default_list_kind()
{
    return 3;
}

/** @brief Detach the object and queue it on the resident release queue. */
void FieldListWindowOpener::release()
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
 * @return One once the window exists, or zero when the resource or the window can't be created.
 */
s32 FieldListWindowOpener::open_list_window()
{
    if (!resource_slot)
    {
        void* data = g_field_context_ref->context->archives->find_entry_data(0x535953, 0, 0);

        if (!data)
        {
            return 0;
        }

        resource_slot = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));

        if (!resource_slot)
        {
            return 0;
        }
    }

    if (!this->window)
    {
        this->window = new (0) FieldListWindow;

        if (!this->window)
        {
            return 0;
        }

        this->window->init(120.0f, 190.0f, 400.0f, 84.0f, 2, 0, 0);
        this->window->unk13fc = 0;
        this->window->add_item(resource_slot, 5);
        this->window->add_item(resource_slot, 4);
        FieldListWindow* window = this->window;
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

        this->window->unkab = 1;
        lib_queue_display_object(g_field_runtime, this->window);
    }

    return 1;
}
#pragma pop

/** @brief Run the list window and release this object once it has closed. */
void FieldListWindowOpener::update()
{
    FieldListWindow* list = window;

    if (!list)
    {
        return;
    }

    switch (static_cast<s8>(unk1c))
    {
    case 0:
    {
        ResidentContextScript* state = g_field_context_ref->context->script;

        switch (list->unk13f4)
        {
        case -1:
            state->wait_timer = 10.0f;
            return;
        case 0:
        case 2:
            state->list_window_result = 0;
            break;
        default:
            state->list_window_result = 1;
            break;
        }

        state->wait_timer = 0.0f;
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

            release();
        }

        break;
    }
    }
}

/** @brief Release the window's resource slot and clear the context's reference. */
FieldListWindowOpener::~FieldListWindowOpener()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    g_field_context_ref->context->script->list_opener = 0;
}

/** @brief Start with no window or resource slot, then open the window. */
FieldListWindowOpener::FieldListWindowOpener()
{
    window = 0;
    resource_slot = 0;
    unk1c = 0;
    open_list_window();
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the list window. */
inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldListWindow::~FieldListWindow()
{
}

/**
 * @brief Ignore the chosen item.
 * @param result Chosen item number; unused.
 */
void FieldListWindow::func_004662A0(s32 result)
{
}
