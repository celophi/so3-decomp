#include "overlays/3454-00/system/disc_error.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle1F2D40Object7;
class Battle1F2D40Object9;
struct Battle1F30E0Object4;
struct Battle1F30E0Object5;
class Battle1F30E0Object6;
class Battle1F3320Object;
struct Battle1FEE00Object3;
struct Battle24FE90Object;

extern u8 D_15BEE0[];
extern u8 D_15C470[];
extern u8 D_15C4EC[];
extern u8 D_15E880[];
extern u8 D_15E8FC[];

s32 func_0011C7C0(s32 value0);

s32 func_0011C7D0(s32 value0);

struct Battle1F2D40Object
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object D_3DC1D0[];

struct Battle1F2D40Object3
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object3 D_3DC1D2[];

struct Battle1F2D40Object5
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object5 D_3DC1D4[];

struct Battle1F2D40Object6
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object6 D_3DC1D6[];

struct Battle1F2D40Object11
{
    u8 unk00[0x24];
    LibWidget* unk24[2];
    Battle1F2D40Object7* unk2c[2];
    Battle1F2D40Object9* unk34;
};

struct Battle1F2D40Object7
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x3];
    s8 unk3c;
    u8 unk3d[0x4B];
    s32 unk88;
    u8 unk8c[0x88];
};

struct Battle1F2D40Object8
{
    s16 unk00;
    u8 unk02[0x8];
};

extern Battle1F2D40Object8 D_3DC1D8[];

class Battle1F2D40Object9
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle1F2D40Object12
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

s32 func_0024FFF0(void* object0);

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
    Battle1F2D40Object7* text;
    LibWidget* panel;
    Battle1F2D40Object12 fade_settings;
    float panel_x = D_3DC1D0[error_kind].unk00;
    float panel_y = D_3DC1D2[error_kind].unk00;
    s32 slot_index = slot != 0;
    void* front_layer = (void*)g_battle->app->front_layer;

    if (front_layer != 0)
    {
        panel = new (0) LibPanel;

        if (panel != 0)
        {
            lib_panel_init_rectangle((LibPanel*)panel, 0, panel_x, panel_y, D_3DC1D4[error_kind].unk00, D_3DC1D6[error_kind].unk00, 88.0f);
            func_004C6190(front_layer, panel);
            self->unk24[slot_index] = panel;
        }

        text = (Battle1F2D40Object7*)new (0) LibTextWidget;

        if (text != 0)
        {
            ((LibTextWidget*)text)
                ->init_resource_rectangle(-512.0f, 13.0f + panel_y, 0.0f, 0.0f, g_battle->status->system_messages, D_3DC1D8[error_kind].unk00, 0);
            text->unk88 = 0x3FA66666;
            text->unk3c = 1;
            func_004C6190(front_layer, text);
            self->unk2c[slot_index] = text;
        }
    }

    if (slot == 0)
    {
        Battle1F2D40Object9* fade = (Battle1F2D40Object9*)func_00100AC0(0x130, 0);

        if (fade != 0)
        {
            fade = (Battle1F2D40Object9*)func_0024FFF0(fade);
        }

        if (fade != 0)
        {
            fade_settings.unk00 = 2;
            fade_settings.unk04 = 0;
            fade_settings.unk08 = 0x5C100600;
            fade_settings.unk10 = 0;
            fade_settings.unk1c = -1.0f;
            fade_settings.unk14 = 0;
            fade_settings.unk18 = 0;
            fade_settings.unk20 = 0;
            fade_settings.unk0c = 0;

            if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFFC7B, 0) != 0)
            {
                ((LibRenderer*)g_renderer)->insert_node_after(((LibRenderer*)g_renderer)->sentinel.previous, fade, -1);
            }
            else
            {
                if (fade != 0)
                {
                    fade->func_slot08(1);
                }

                fade = 0;
            }
        }

        self->unk34 = fade;
    }
}
#pragma pop

struct Battle1F3050Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

/**
 * @brief Destroy a screen fade.
 * @param self Screen fade, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_screen_fade(Battle1F3050Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E880;
        self->unkd0 = (s32)D_15E8FC;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            destroy_screen_pass((Battle1FEE00Object3*)self, 0);
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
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
    Battle1F30E0Object6* unk34;
    s32 unk38;
};

struct Battle1F30E0Object2Bits3
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1F30E0Object4
{
    u8 unk00[0x3D];
    s8 unk3d;
};

struct Battle1F30E0Object5
{
    u8 unk00[0x3D];
    s8 unk3d;
};

class Battle1F30E0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

static inline s32 get_state()
{
    s32 state;

    if (func_0011C7C0(D_1B65E4) != 0)
    {
        state = 0;
    }
    else if (func_0011C7D0(D_1B65E4) > 300)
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
            g_field_runtime->unk5ff = 0;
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
            Battle1F30E0Object6* fade = self->unk34;

            if (fade != 0 && fade != 0)
            {
                func_004D65C0(fade);
                self->unk34->func_slot10();
                self->unk34 = 0;
            }

            g_battle->status->requested_pause_flags &= ~8;
            g_field_runtime->unk5ff = 1;
            self->unk14++;
            return;
        }

        break;
    case 2:
        void* panel = (void*)self->unk24;

        if (panel != 0)
        {
            func_0011ED90(D_1B65F4, panel);
            self->unk24 = 0;
        }

        void* text = (void*)self->unk2c;

        if (text != 0)
        {
            func_0011ED90(D_1B65F4, text);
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

/**
 * @brief Run the disc error object for one frame.
 * @param object Disc error object.
 */
void forward_disc_error_update(void* object)
{
    update_disc_error((Battle1F30E0Object7*)object);
}

struct Battle1F3320Object2
{
    s32 unk00;
    u8 unk04[0x20];
    s32 unk24[2];
    s32 unk2c[2];
    Battle1F3320Object* unk34;
};

class Battle1F3320Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Remove the panels, the texts and the screen fade, then destroy the disc error object.
 * @param self Disc error object, or null.
 * @param should_free Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_disc_error(Battle1F3320Object2* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BEE0;

        for (s32 slot = 0; slot < 2; slot++)
        {
            void* panel = (void*)self->unk24[slot];

            if (panel != 0)
            {
                resident_enqueue_object(g_resident_release_queues, panel);
            }

            void* text = (void*)self->unk2c[slot];

            if (text != 0)
            {
                resident_enqueue_object(g_resident_release_queues, text);
            }
        }

        Battle1F3320Object* fade = self->unk34;

        if (fade != 0)
        {
            lib_object_detach_owner(fade);
            self->unk34->func_slot10();
            self->unk34 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F3440Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
};

/**
 * @brief Construct the disc error object with no message shown.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_disc_error(Battle1F3440Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BEE0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk2c = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    return self;
}
