#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"

struct FieldListInputFlags
{
    u16 unk00;
    u16 unk02;
};

struct FieldListInputRuntime
{
    u8 pad00[0x554];
    FieldListInputFlags* flags;
    u8 pad558[0x9A];
    u16 mask;
};

void FieldClass15AD40::func_slot5c()
{
    if (this->FieldClass15AE60::unk2c)
    {
        this->FieldClass15AE60::unk2c--;
    }

    if (this->FieldClass15AE60::unk84)
    {
        s32 active = ((FieldState23B3A0*)this->FieldClass15AE60::unk04)->unk75 != 0;
        active = active ? this->FieldClass15AE60::pad29[1] == 0 : active;

        if (active)
        {
            this->FieldClass15AE60::unk24 = this->FieldClass15AE60::unk28 + this->FieldClass15AE60::unk22 * this->FieldClass15AE60::unk26;
            FieldListInputRuntime* runtime = (FieldListInputRuntime*)g_field_runtime;
            FieldListInputFlags* flags = runtime->flags;
            u16 mask = runtime->mask;

            if (!(mask & flags->unk00) && (mask & flags->unk02))
            {
                this->FieldClass15AE60::unk24 = -1;
            }

            (&static_cast<FieldClass15AE60&>(*this))->handle_navigation();
        }

        (&static_cast<FieldClass15AE60&>(*this))->step_scroll();
    }
    else if (this->FieldClass15AE60::unk85)
    {
        this->refresh_rows(this->FieldClass15AE60::unk22);
        this->FieldClass15AE60::unk85 = 0;
    }
}

void FieldClass15AD40::set_selection_marker(LibDrawWidget* target, u32 color)
{
    if (!this->selection_marker)
    {
        this->selection_marker = new (0) FieldClass153170;
        func_0023B850((FieldObject23B850*)this->selection_marker, (FieldTarget23B850*)target, color);
        lib_container_attach_widget(this->FieldClass15AE70::unk10, this->selection_marker);

        if (this->FieldClass15AE60::unk3c)
        {
            this->selection_marker->unk5c = 1;
        }
    }

    if (target)
    {
        if (this->FieldClass15AE60::pad29[1] == 0 || this->FieldClass15AE60::unk3c)
        {
            this->selection_marker->visible = 1;

            if (this->FieldClass15AE60::unk3c && this->FieldClass15AE60::pad29[1] == 2 && (s8)this->FieldClass15AE60::pad29[0] > 0)
            {
                this->selection_marker->visible = 0;
            }

            func_0023B7E0((FieldObject23B950*)this->selection_marker, (FieldTarget23B850*)target);
            this->selection_marker->set_bright_color(color);
            func_0023B780((FieldObject23B950*)this->selection_marker);
        }
    }
    else
    {
        this->selection_marker->visible = 0;
    }
}

int func_002CD9E0(void* object) { return 1; }

/** @brief Release the list window and its base display lists. */
FieldClass15AD40::~FieldClass15AD40()
{
}

/** @brief Initialize the list window and its display slots. */
FieldClass15AD40::FieldClass15AD40()
{
    FieldClass15AE60::unk04 = 0;
    FieldClass15AE60::unk00 = 0;
    selection_marker = 0;
    unk88 = 0;
    FieldClass15AE60::unk2b = 0;
    FieldClass15AE60::pad30[0] = 0;
    unk84 = 0;
    unk85 = 0;
    FieldClass15AE60::unk8c = 0xFF;

    for (s32 i = 0; i <= 14; i++)
    {
        unk48[i] = 0;
    }

    FieldClass15AE70();
    FieldClass15AE60::unk3c = 0;
}

/**
 * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
 * @return True when the selection, scroll or page changed (a cursor sound is played).
 */
bool FieldClass15AE60::handle_navigation()
{
    if (unk18 < 2)
    {
        return false;
    }

    bool changed = false;
    bool enabled = true;

    if (pad30[0])
    {
        u16 first = g_field_runtime->inputs[0].unk00;
        u16 second = g_field_runtime->inputs[0].unk02;

        if (g_field_runtime->inputs[0].unk04 & 0xFF00)
        {
            enabled = false;
        }

        if (first & 0xFF00)
        {
            enabled = false;
        }

        if (second & 0xFF00)
        {
            enabled = false;
        }
    }

    s32 index = unk28;
    s32 scroll = 0;
    s32 page = 0;
    u16 buttons = g_field_runtime->inputs[0].unk04;

    if (buttons & 0x10)
    {
        if ((unk2b & 1) && enabled)
        {
            if (index < unk26)
            {
                scroll--;
            }
            else
            {
                index -= unk26;
            }
        }
    }
    else if (buttons & 0x40)
    {
        if ((unk2b & 2) && enabled)
        {
            if (index >= unk26 * (unk27 - 1))
            {
                scroll++;
            }
            else
            {
                index += unk26;
            }
        }
    }
    else if (buttons & 0x80)
    {
        if ((unk2b & 4) && enabled)
        {
            if (unk26 > 1)
            {
                if (index == 0)
                {
                    index = unk26 - 1;
                    scroll--;
                }
                else
                {
                    index--;
                }
            }
        }
    }
    else if (buttons & 0x20)
    {
        if ((unk2b & 8) && enabled)
        {
            if (unk26 > 1)
            {
                if (index == unk26 * unk27 - 1)
                {
                    index = unk26 * (unk27 - 1);
                    scroll++;
                }
                else
                {
                    index++;
                }
            }
        }
    }
    else if ((buttons & 0x400) && unk2c == 0)
    {
        unk2c = 4;

        if (unk22 > 0)
        {
            page--;
        }
        else
        {
            index = index % unk26;
        }
    }
    else if ((buttons & 0x800) && unk2c == 0)
    {
        unk2c = 4;

        if (unk22 < unk20)
        {
            page++;
        }
        else
        {
            index = index % unk26 + unk26 * (unk27 - 1);
        }
    }

    if (index != unk28)
    {
        unk28 = index;
        float duration = scroll ? 0.06666667f : 0.05f;
        ItemCreationClass175030* selector = (ItemCreationClass175030*)unk04;
        selector->set_move_target(unk08 + (float)(unk1a * (index % unk26)),
                                  unk0c + (float)(unk1c * (index / unk26)), duration);
        changed = true;
    }

    if ((scroll < 0 && unk22 > 0) || (scroll > 0 && unk22 < unk20))
    {
        pad29[0] = scroll;
        changed = true;
        pad29[1] = 1;
    }

    if (page != 0)
    {
        if (page < 0)
        {
            unk22 -= unk27;

            if (unk22 < 0)
            {
                unk22 = 0;
            }
        }
        else
        {
            unk22 += unk27;

            if (unk22 > unk20)
            {
                unk22 = unk20;
            }
        }

        refresh_rows(unk22);
        LibListIndicator* indicator = (LibListIndicator*)unk00;
        indicator->position = 100.0f * (unk14 + (float)(unk22 * unk1c)) / (float)(unk1e * unk1c);
        indicator->needs_redraw = 1;
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/**
 * @brief Recompute the selected index and test the runtime input mask against two input words.
 * @param object List state.
 * @return 1 when the first word matches, 0xFFFF (index set to -1) when only the second does, otherwise 0.
 */
u16 func_002CDFB0(FieldStateCE420* object)
{
    object->unk24 = object->unk28 + object->unk22 * object->unk26;
    FieldListInputRuntime* runtime = (FieldListInputRuntime*)g_field_runtime;
    FieldListInputFlags* flags = runtime->flags;
    u16 mask = runtime->mask;
    s32 result = 0;

    if (mask & flags->unk00)
    {
        result = 1;
    }
    else if (mask & flags->unk02)
    {
        result = -1;
        object->unk24 = result;
    }

    return result;
}

/**
 * @brief Step the list's row scroll and move the scroll indicator with it.
 */
void FieldClass15AE60::step_scroll()
{
    if (pad29[1] == 1)
    {
        unk14 = 0.0f;
        pad29[1] = 2;

        if ((s8)pad29[0] < 0)
        {
            refresh_rows(unk22 - 1);
            unk10 = -unk1c;
        }
    }

    if (pad29[1] == 2)
    {
        float step = (float)(u32)unk1c / 4.0f * g_field_runtime->rate;

        if ((s8)pad29[0] < 0)
        {
            unk14 -= step;
            unk10 += step;

            if (unk10 >= 0.0f)
            {
                unk10 = 0.0f;
                unk14 = 0.0f;
                unk22--;
                pad29[1] = 0;
            }
        }
        else
        {
            unk14 += step;
            float position = unk10 - step;
            unk10 = position;

            if (position <= -(float)(u32)unk1c)
            {
                unk10 = 0.0f;
                unk14 = 0.0f;
                unk22++;
                refresh_rows(unk22);
                pad29[1] = 0;
            }
        }

        set_scroll_position(unk10);
        LibListIndicator* indicator = (LibListIndicator*)unk00;
        indicator->position = 100.0f * (unk14 + (float)(unk22 * unk1c)) / (float)(unk1e * unk1c);
        indicator->needs_redraw = 1;
    }
}

/**
 * @brief Store the selector coordinates and enable position updates.
 * @param selector Selector widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_selector_position(ItemCreationClass175030* selector, float x, float y)
{
    selector->LibMovementState::position.x = x;
    selector->LibMovementState::position.y = y;
    selector->arrived = 1;
    selector->needs_redraw = 1;
}

void FieldClass15AE60::configure_selection(s32 count, s32 start, s32 selected)
{
    this->unk18 = count;
    this->unk1e = (this->unk18 + this->unk26 - 1) / this->unk26;
    this->unk20 = this->unk1e - this->unk27;

    if (this->unk20 < 0)
    {
        this->unk20 = 0;
    }

    this->unk22 = start;
    this->refresh_rows(this->unk22);
    this->unk14 = 0.0f;
    this->unk10 = 0.0f;
    this->pad29[1] = 0;
    this->set_scroll_position(this->unk10);
    this->unk28 = selected;
    ItemCreationClass175030* selector = (ItemCreationClass175030*)this->unk04;
    set_selector_position(selector,
                          this->unk08 + (float)(this->unk1a * (this->unk28 % this->unk26)),
                          this->unk0c + (float)(this->unk1c * (this->unk28 / this->unk26)));
    this->unk04->needs_redraw = 1;
    LibListIndicator* indicator = (LibListIndicator*)this->unk00;
    indicator->extent = 100.0f * (u32)this->unk27 / (u32)this->unk1e;
    indicator->needs_redraw = 1;
    indicator = (LibListIndicator*)this->unk00;
    indicator->position = 100.0f * (this->unk14 + (float)(this->unk22 * this->unk1c)) / (float)(this->unk1e * this->unk1c);
    indicator->needs_redraw = 1;
}

void func_002CE420(FieldStateCE420* object, u8 first, u32 second, u16 third, u16 fourth)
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
