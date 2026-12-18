#include "include_asm.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_party_commands.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"

/** Partial receiver with a float at 0x14 and a state bit at 0x604. */
struct FieldStateCD390
{
    /**
     * @brief Set the float at offset 0x14 to one when the state bit is set.
     * @return Zero when the bit was set; one otherwise.
     */
    s32 func_002CD390();

    u8 pad00[0x14];
    float value;
    u8 pad18[0x5EC];
    u8 enabled : 1;
    u8 other : 7;
};

s32 FieldStateCD390::func_002CD390()
{
    if (enabled)
    {
        value = 1.0f;
        return 0;
    }

    return 1;
}

/** One-shot callback that clears the script flags at 0x4C8 (when it set it) and 0x604, then deletes itself. */
class FieldClass15AD30 : public FieldCallback
{
public:
    /**
     * @brief Clear the flags set when the object was created, then delete this object.
     * @param arg Unused.
     */
    /** @brief Take the script's message flags, remembering whether the hold flag at 0x4C8 was free. */
    FieldClass15AD30()
    {
        restore = !reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk4c8_0;

        if (restore)
        {
            reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk4c8_0 = 1;
        }

        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk604_0 = 1;
    }

    virtual void on_notify(void* arg);

    u8 restore : 1;
};

/**
 * @brief Clear the flags set when the object was created, then delete this object.
 * @param arg Unused.
 */
void FieldClass15AD30::on_notify(void* arg)
{
    if (restore)
    {
        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk4c8_0 = 0;
    }

    reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->unk604_0 = 0;
    delete this;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldDisplayScript* script)
{
    if ((s32)script->unk550 > 0)
    {
        return;
    }

    if (static_cast<u32*>(script->script_data)[1])
    {
        u8* data = static_cast<u8*>(script->script_data);
        script->unk550 = lib_load_resource_slot(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
    else if (script->unk59d_3 && script->unk54c)
    {
        script->unk550 = lib_load_resource_slot(g_field_runtime, script->unk54c);
    }
}

// TODO: The game colours the window's register as if it came out of an inline helper; this one is my guess.
/**
 * @brief Allocate a message window.
 * @return The window, or null.
 */
static inline FieldRisingMessageWindow* create_window()
{
    return new (0) FieldRisingMessageWindow;
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

    if ((s32)script->unk550 <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->unk550;
}

/**
 * @brief Script command: open a rising message window for a text key, taking the field's message hold flag.
 * @param count Number of argument words.
 * @return Zero when the command can't run yet, otherwise one.
 */
s32 FieldScriptCommandState::open_rising_message(u32 count)
{
    if (check_resident_flag(count))
    {
        u32 flags = unk548[2];
        s32 lines = unk548[1];

        if (!(flags & 2) && lines > 0)
        {
            s32 key = 0;

            if (count > 3)
            {
                key = unk548[3];
            }

            FieldRisingMessageWindow* window = create_window();
            FieldClass15AD30* callback = new (0) FieldClass15AD30;

            if (!window || !callback)
            {
                return 1;
            }

            s8 sound_type = (unk548[0] & 0x80000000) ? 0x7F : (s8)(flags >> 24);
            window->init(callback, field_script_text_source(), key, 1, sound_type, 1);
            static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
            unk14 = 1.0f;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Move the camera to mode 8 with option 2 and no speed.
 * @param object Script command receiver; unused.
 * @return Always 1.
 */
s32 func_002CD740(void* object)
{
    func_00254230(g_field_context_ref->context->menu_camera, 8, 2, 0.0f);
    return 1;
}

void func_002CD780(void* object) {}

void func_002CD790(void* object) {}

void func_002CD7A0(void* object) {}

void func_002CD7B0(void* object) {}
