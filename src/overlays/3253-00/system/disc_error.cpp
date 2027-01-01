#include "overlays/3253-00/system/disc_error.h"
#include "overlays/3454-00/battle_setup.h"
#include "overlays/3253-00/interface/screen_mask.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/system/screen_pass_inlines.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_packets.h"

struct Battle1F30E0Object4;
struct Battle1F30E0Object5;

struct Battle1F2D40Object
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object D_3D82E0[];

struct Battle1F2D40Object3
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object3 D_3D82E2[];

struct Battle1F2D40Object5
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object5 D_3D82E4[];

struct Battle1F2D40Object6
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object6 D_3D82E6[];

struct Battle1F2D40Object11
{
    u8 unk00[0x24];
    LibWidget* unk24[2];
    LibTextWidget* unk2c[2];
    BattleScreenFade* fade;
};

struct Battle1F2D40Object8
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object8 D_3D82E8[];

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Create the panel and the text of a disc error message. For the first slot also darken the screen.
 * @param self Disc error object.
 * @param error_kind Which message; selects a row of the position table.
 * @param slot Slot to fill, zero or one.
 */
void create_disc_error_panel(Battle1F2D40Object11* self, s32 error_kind, s32 slot)
{
    LibTextWidget* text;
    LibWidget* panel;
    BattleScreenFadeSettings fade_settings;
    float panel_x = D_3D82E0[error_kind].unk00;
    float panel_y = D_3D82E2[error_kind].unk00;
    s32 slot_index = slot != 0;
    LibContainer* front_layer = g_battle->app->layers[LAYER_FRONT];

    if (front_layer != 0)
    {
        panel = new (240, g_disc_error_cpp_name) LibPanel;

        if (panel != 0)
        {
            lib_panel_init_rectangle((LibPanel*)panel, 0, panel_x, panel_y, D_3D82E4[error_kind].unk00, D_3D82E6[error_kind].unk00, 88.0f);
            lib_container_attach_widget(front_layer, panel);
            self->unk24[slot_index] = panel;
        }

        text = (LibTextWidget*)new (248, g_disc_error_cpp_name) LibTextWidget;

        if (text != 0)
        {
            ((LibTextWidget*)text)
                ->init_resource_rectangle(-512.0f, 13.0f + panel_y, 0.0f, 0.0f, g_battle->status->system_messages, D_3D82E8[error_kind].unk00, 0);
            lib_container_attach_widget(front_layer, text);
            self->unk2c[slot_index] = text;
        }
    }

    if (slot == 0)
    {
        BattleScreenFade* fade = new (258, g_disc_error_cpp_name) BattleScreenFade;

        if (fade != 0)
        {
            fade_settings.blend_mode = 2;
            fade_settings.start_color = 0;
            fade_settings.end_color = 0x5C100600;
            fade_settings.start_delay = 0;
            fade_settings.hold_time = -1.0f;
            fade_settings.fade_in_time = 0;
            fade_settings.fade_out_time = 0;
            fade_settings.end_delay = 0;
            fade_settings.skips_fade_in = 0;

            if (fade->start(&fade_settings, 0xFFFC7B, 0) != 0)
            {
                ((LibRenderer*)g_renderer)->insert_node_after(((LibRenderer*)g_renderer)->sentinel.previous, fade, -1);
            }
            else
            {
                delete fade;

                fade = 0;
            }
        }

        self->fade = fade;
    }
}
#pragma pop

/** @brief Destroy the fade. */
BattleScreenFade::~BattleScreenFade()
{
}

struct Battle1F30E0Object7
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    Battle1F30E0Object4* unk28;
    s32 unk2c;
    Battle1F30E0Object5* unk30;
    BattleScreenFade* fade;
    s32 unk38;
};

struct Battle1F30E0Object4
{
    u8 unk00[0x41];
    s8 unk3d;
};

struct Battle1F30E0Object5
{
    u8 unk00[0x41];
    s8 unk3d;
};

static inline s32 get_state()
{
    s32 state;

    if (resident_archive_get_flag_cc((const void*)(s32)g_resource_archive) != 0)
    {
        state = 0;
    }
    else if (resident_archive_get_read_result(g_resource_archive) > 300)
    {
        state = 1;
    }
    else
    {
        state = -1;
    }

    return state;
}

/**
 * @brief Watch the disc: while files cannot be read, pause the battle and show an error message; remove it when the
 *        disc is readable again.
 * @param self Disc error object.
 */
void update_disc_error(Battle1F30E0Object7* self)
{
    switch (self->unk14)
    {
    case 0:

        s32 error_kind = get_state();

        if (error_kind >= 0)
        {
            self->unk38 = error_kind;
            BattleStatus* status = g_battle->status;
            status->requested_pause_flags |= 8;
            g_field_runtime->updates_enabled = 0;
            create_disc_error_panel((Battle1F2D40Object11*)self, error_kind, 0);
            Battle1F30E0Object4* second_panel = self->unk28;

            if (second_panel != 0)
            {
                second_panel->unk3d = 0;
            }

            Battle1F30E0Object5* second_text = self->unk30;

            if (second_text != 0)
            {
                second_text->unk3d = 0;
            }

            self->unk14++;
        }

        break;
    case 1:

        s32 current_kind = get_state();

        if (current_kind < 0 || self->unk38 != current_kind)
        {
            BattleScreenFade* fade = self->fade;

            if (fade != 0 && fade != 0)
            {
                lib_object_detach_owner(fade);
                self->fade->destroy();
                self->fade = 0;
            }

            g_battle->status->requested_pause_flags &= ~8;
            g_field_runtime->updates_enabled = 1;
            self->unk14++;
            return;
        }

        break;
    case 2:
        void* panel = (void*)self->unk24;

        if (panel != 0)
        {
            resident_enqueue_object(g_resident_release_queues, panel);
            self->unk24 = 0;
        }

        void* text = (void*)self->unk2c;

        if (text != 0)
        {
            resident_enqueue_object(g_resident_release_queues, text);
            self->unk2c = 0;
        }

        Battle1F30E0Object4* second_panel2 = self->unk28;

        if (second_panel2 != 0)
        {
            second_panel2->unk3d = 1;
        }

        Battle1F30E0Object5* second_text2 = self->unk30;

        if (second_text2 != 0)
        {
            second_text2->unk3d = 1;
        }

        self->unk14++;
        self->unk18 = 0;
        self->unk1c = 0;
        break;
    default:
        self->unk14 = 0;
        break;
    }
}

s32 func_00117390(void* archive);

/**
 * @brief Watch the disc, and once show a panel when the archive reports a problem of its own.
 * @param self Disc error object.
 */
void update_disc_error_object(Battle1F30E0Object7* self)
{
    update_disc_error(self);

    if (self->unk18 == 0 && self->unk14 == 0 && func_00117390(g_resource_archive))
    {
        create_disc_error_panel((Battle1F2D40Object11*)self, 2, 1);
        self->unk18++;
    }
}

/** @brief Remove the panels, the texts and the screen fade, then destroy the disc error object. */
BattleDiscError::~BattleDiscError()
{
    for (s32 slot = 0; slot < 2; slot++)
    {
        void* panel = (void*)panels[slot];

        if (panel != 0)
        {
            resident_enqueue_object(g_resident_release_queues, panel);
        }

        void* text = (void*)texts[slot];

        if (text != 0)
        {
            resident_enqueue_object(g_resident_release_queues, text);
        }
    }

    if (fade != 0)
    {
        lib_object_detach_owner(fade);
        fade->destroy();
        fade = 0;
    }
}

/** @brief Construct the disc error object with no message shown. */
BattleDiscError::BattleDiscError()
{
    step = 0;
    is_archive_panel_shown = 0;
    unk1c = 0;
    unk20 = 0;
    panels[0] = 0;
    texts[0] = 0;
    panels[1] = 0;
    texts[1] = 0;
    fade = 0;
    error_kind = 0;
}
