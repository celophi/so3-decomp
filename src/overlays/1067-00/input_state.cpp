#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/input_state.h"

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)

/** @brief Destroy the inherited input node. */
FieldInputState::~FieldInputState()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 0.
 */
s32 FieldInputState::get_default_list_kind()
{
    return 0;
}

/** @brief Detach the input and queue it for release. */
void FieldInputState::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Read the pressure of one pad button.
 * @param object Unused.
 * @param slot Pad slot.
 * @param button Single button bit.
 * @return The button's pressure, 0 for no button or an unpressurised one, or -1 when the pad is not analog.
 */
extern "C" s32 func_00224D10(void* object, s32 slot, u32 button)
{
    u8 pressures[12];

    if (!button)
    {
        return 0;
    }

    if (!resident_pad_get_pressures(g_input_system, slot, pressures, 0, 11))
    {
        return -1;
    }

    switch (button)
    {
    case 0x20:
        return pressures[0];
    case 0x80:
        return pressures[1];
    case 0x10:
        return pressures[2];
    case 0x40:
        return pressures[3];
    case 0x1000:
        return pressures[4];
    case 0x2000:
        return pressures[5];
    case 0x4000:
        return pressures[6];
    case 0x8000:
        return pressures[7];
    case 0x400:
        return pressures[8];
    case 0x800:
        return pressures[9];
    case 0x100:
        return pressures[10];
    case 0x200:
        return pressures[11];
    }

    return 0;
}

/**
 * @brief Clear all transient control words.
 * @param unused Unused reset argument.
 */
void FieldInputState::clear(s32 unused)
{
    button_masks[0] = 0;
    button_masks[1] = 0;
    button_masks[2] = 0;
    button_masks[3] = 0;
    button_masks[4] = 0;
    button_masks[5] = 0;
    button_masks[6] = 0;
    button_masks[7] = 0;
}

/**
 * @brief Copy both pads' buttons into the runtime, or clear them while time is stopped.
 * @param runtime Field runtime.
 */
extern "C" void func_464E40(FieldRuntime* runtime);

/** @brief Read both pads' button masks and the first pad's sticks, then clear the latched presses. */
void FieldInputState::update()
{
    if (0.0f == g_frame_ticks)
    {
        button_masks[0] = 0;
        button_masks[1] = 0;
        button_masks[2] = 0;
        button_masks[3] = 0;
        button_masks[4] = 0;
        button_masks[5] = 0;
        button_masks[6] = 0;
        button_masks[7] = 0;
    }
    else
    {
        button_masks[0] = resident_pad_get_held(g_input_system, 0);
        button_masks[2] = resident_pad_get_held_since_clear(g_input_system, 0);
        button_masks[4] = resident_pad_get_pressed(g_input_system, 0);
        button_masks[6] = resident_pad_get_repeated(g_input_system, 0);
    }

    button_masks[1] = resident_pad_get_held(g_input_system, 1);
    button_masks[3] = resident_pad_get_held_since_clear(g_input_system, 1);
    button_masks[5] = resident_pad_get_pressed(g_input_system, 1);
    button_masks[7] = resident_pad_get_repeated(g_input_system, 1);
    resident_pad_get_sticks(g_input_system, 0, &axes[0], &axes[1], &axes[2], &axes[3]);
    func_464E40(g_field_runtime);
    resident_pad_clear_latched(g_input_system, 0);
    resident_pad_clear_latched(g_input_system, 1);
}
