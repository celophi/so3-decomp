#include "overlays/3253-00/interface/battle_result.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/image_lib.h"
#include "overlays/3253-00/interface/result_widgets.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/widget_aggregate.h"

struct Battle22B6A0Object;
struct Battle22BA60Object4;
struct Battle22BA60Object6;
struct Battle22C360Object;
struct Battle22C790Object2;
struct Battle22CC10Object;
struct Battle22CC10Object10;
struct Battle22CC10Object12;
struct Battle22CC10Object3;
struct Battle22CC10Object5;
struct Battle22CC10Object7;
struct Battle22CC10Object8;
struct Battle22CC10Object9;
struct Battle22DAB0Object2;
struct Battle22DBE0Object;
struct Battle22DBE0Object3;
struct Battle22DBE0Object5;
struct Battle22DBE0Object7;
struct Battle22E040Object;
struct Battle22E040Object16;
struct Battle22E040Object3;
struct Battle22E040Object5;
struct Battle22E810Object;
struct Battle22E810Object2;
struct Battle22E810Object3;
struct Battle22E810Object7;
struct Battle22E9E0Object2;
struct Battle22EB00Object3;
struct Battle22ECB0Object;
struct Battle22F120Object;
struct Battle22F120Object2;
struct Battle22F120Object3;
struct Battle22F120Object4;
struct Battle22F190Object;
struct Battle22F9C0Object;

extern void* D_3DD030[];
extern u16 D_3E08CE[];
extern Battle22BA60Object4 D_3E09A0[];

void func_00414D20(void* object0, u16 value1, u16 value2);

float func_004C67C0(void* object0, s32 value1, s32 value2);

struct Battle22CAD0Object3
{
    u8 unk00[0x154];
    s32 unk154;
    u8 unk158[0x1C];
    s32 unk174;
    u8 unk178[0x8];
    s32 unk180;
    u8 unk184[0x4];
    u16 unk188;
    u16 unk18a;
    u16 unk18c;
    s8 unk18e;
};

/**
 * @brief Read the pad, run the page that is shown, open or close the requested windows and play the queued sound.
 * @param self Result window.
 */
void update_result_window(Battle22CAD0Object3* self)
{
    if (g_field_runtime->unk5fe != 0 && g_field_runtime->unk5ff != 0)
    {
        if (self->unk154 != 0)
        {
            FieldRuntime* runtime = g_field_runtime;
            self->unk188 = runtime->inputs[0].held;
            self->unk18a = runtime->inputs[0].pressed;
            self->unk18c = runtime->inputs[0].repeated;
            const u16* buttons = g_field_runtime->button_map->buttons;
            self->unk18e = (self->unk18a & (buttons[0] | buttons[1])) != 0;
            s32 page = self->unk154;

            switch (page)
            {
            case 1:
                update_win_page((Battle22E040Object16*)self);
                break;
            case 2:
                update_level_up_page((Battle22DBE0Object7*)self);
                break;
            case 3:
                update_trophy_page((Battle22CC10Object12*)self);
                break;
            }

            if (self->unk174 != 0)
            {
                update_result_dialogs((Battle22E810Object7*)self);
            }
        }
    }
    else
    {
        self->unk18c = 0;
        self->unk18a = 0;
        self->unk188 = 0;
    }

    s32 sound = self->unk180;

    if (sound >= 0)
    {
        resident_sound_play(g_sound, sound, 0, 0, 0x7F, 0x40, 0);
        self->unk180 = -1;
    }
}

struct Battle22CC10Object12
{
    u8 unk00[0x18];
    s32 unk18;
    Battle22CC10Object10* unk1c;
    u8 unk20[0x68];
    s32 unk88;
    u8 unk8c[0x80];
    Battle22CC10Object* unk10c;
    Battle22CC10Object5* unk110[10];
    Battle22CC10Object3* unk138;
    Battle22CC10Object7* unk13c;
    Battle22CC10Object8* unk140;
    Battle22CC10Object9* unk144;
    float unk148;
    s32 unk14c;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    u8 unk15c[0x4];
    s32 unk160;
    s32 unk164;
    u8 unk168[0x4];
    s32 unk16c;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17c;
    s32 unk180;
    s32 unk184;
    u8 unk188[0x4];
    u16 unk18c;
    u8 unk18e;
    s8 unk18f;
    s8 unk190;
};

struct Battle22CC10ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22CC10ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x1B8];
    s32 unk26c;
};

struct Battle22CC10Object : public Battle22CC10ObjectBase, public Battle22CC10ObjectBase20
{
};

struct Battle22CC10Object3Base
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22CC10Object13
{
    u8 unk00[0x43];
    s8 unk43;
    u8 unk44[0x88];
};

struct Battle22CC10Object3Base20
{
    s32 unk20;
    u8 unk24[0x6A];
    s16 unk8e;
    u8 unk90[0x20];
    s32 unkb0;
    u8 unkb4[0x1C];
    s32 unkd0;
    u8 unkd4[0x1C];
    Battle22CC10Object13 unkf0[2];
};

struct Battle22CC10Object3 : public Battle22CC10Object3Base, public Battle22CC10Object3Base20
{
};

struct Battle22CC10Object5
{
    u8 unk00[0x324];
    s8 unk324;
    s8 unk325;
};

class Battle22CC10Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle22CC10Object7
{
    u8 unk00[0x100C];
    s32 unk104c;
};

struct Battle22CC10Object8
{
    u8 unk00[0x1444];
    s32 unk13f4;
    s32 unk13f8;
};

struct Battle22CC10Object9
{
    u8 unk00[0x498];
    s32 unk498;
    s32 unk49c;
};

struct Battle22CC10Object10
{
    u8 unk00[0x20];
    s16 unk20;
    u8 unk22[0x858];
    s16 unk87a;
};

struct Battle22CC10Object11
{
    u8 unk00;
    u8 unk01;
};

extern Battle22CC10Object11 D_3E0900[];

/**
 * @brief Set up the scroll arrows of the list.
 * @param arrows Scroll arrows.
 * @param layer Draw layer.
 * @return False when out of memory.
 */
static inline bool create_arrows(Battle22CC10Object3* arrows, s32 layer)
{
    lib_container_init((LibContainer*)arrows, 0.0f, 0.0f, 0, 9, 0.0f, layer);
    arrows->unk8e = 0x7FFC;

    Battle22CC10Object13* arrow = arrows->unkf0;

    for (s32 i = 0; i < 2; i++, arrow++)
    {
        if (lib_image_widget_init((LibImageWidget*)arrow, i + 0x4E, 0, 0, 0, 0, 112.0f, 94.0f + 212.0f * i) == 0)
        {
            return false;
        }

        arrow->unk43 = 0;
        lib_container_attach_widget((LibContainer*)arrows, (LibWidget*)arrow);
    }

    return true;
}

/**
 * @brief Show the arrows of the directions that the list can scroll to.
 * @param arrows Scroll arrows.
 * @param position First row.
 * @param last Last position.
 */
static inline void show_arrows(Battle22CC10Object3* arrows, s32 position, const s32& last)
{
    bool up;
    bool down;

    if (position == 0)
    {
        up = true;
        down = false;
    }
    else if (position == last)
    {
        up = false;
        down = true;
    }
    else
    {
        up = down = true;
    }

    arrows->unkf0[0].unk43 = up;
    arrows->unkf0[1].unk43 = down;
}

/**
 * @brief Choose the message of the window.
 * @param self Save window.
 * @param kind Message kind.
 * @param number Message number.
 */
static inline void set_message(Battle22CC10Object12* self, s32 kind, s32 number)
{
    self->unk16c = kind;
    self->unk170 = number;
    self->unk174 = 1;
}

/**
 * @brief Check that no window is still open.
 * @param self Save window.
 * @return True when all windows are closed.
 */
static inline bool is_settled(const Battle22CC10Object12* self)
{
    if (self->unk174 != 0)
    {
        return false;
    }

    if (self->unk13c != 0 && !is_equal(self->unk13c->unk104c, 4))
    {
        return false;
    }

    if (self->unk140 != 0 && !is_equal(self->unk140->unk13f8, 0))
    {
        return false;
    }

    if (self->unk144 != 0 && !is_equal(self->unk144->unk49c, 0))
    {
        return false;
    }

    return true;
}

/**
 * @brief Run the trophy page of the result screen.
 * @param self Result screen.
 */
void update_trophy_page(Battle22CC10Object12* self)
{
    switch (self->unk158)
    {
    case 0:
    {
        clear_result_page((Battle22F190Object*)self);
        Battle22CC10Object* header = (Battle22CC10Object*)create_widget<BattleResultHeading>(690, g_battle_result_cpp_name);

        if (header == 0)
        {
            debug_report_error(692, g_battle_result_cpp_name, 0x74BAE5, 0, 0, 0, 0);
        }

        if (!init_result_heading((Battle22BA60Object6*)header, self->unk18, 2, 0, 80.0f))
        {
            debug_report_error(695, g_battle_result_cpp_name, 0x74BAE6, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22CC10ObjectBase20*)header);
        header->unk26c = 1;
        self->unk10c = header;
        self->unk148 = 15.0f;
        self->unk178 = 0;
        s32 count = self->unk88;
        s32 rest;

        if (count <= 6)
        {
            rest = 0;
        }
        else
        {
            rest = count - 6;
            count = 6;
        }

        self->unk164 = count;
        self->unk150 = count;
        self->unk17c = rest;

        if (rest > 0)
        {
            self->unk138 = (Battle22CC10Object3*)new (716, g_battle_result_cpp_name) BattleScrollArrows;

            if (self->unk138 == 0)
            {
                debug_report_error(718, g_battle_result_cpp_name, 0x74BAE8, 0, 0, 0, 0);
            }

            if (!create_arrows(self->unk138, self->unk18))
            {
                debug_report_error(721, g_battle_result_cpp_name, 0x74BAE9, 0, 0, 0, 0);
            }

            lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22CC10Object3Base20*)self->unk138);
        }

        self->unk158++;
        break;
    }
    case 1:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            if (self->unk160 < self->unk164)
            {
                Battle22CC10Object5* line = (Battle22CC10Object5*)create_trophy_row((Battle22DAB0Object2*)self, self->unk160, self->unk160);

                if (line == 0)
                {
                    debug_report_error(736, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
                }

                line->unk325 = 1;
                self->unk110[self->unk160] = line;
                self->unk160++;
            }

            self->unk148 = 2.0f;

            if (self->unk160 == self->unk164)
            {
                self->unk158++;
            }
        }

        break;
    case 2:
    {
        if (self->unk14c < self->unk150)
        {
            break;
        }

        if (self->unk138 != 0)
        {
            show_arrows(self->unk138, self->unk178, self->unk17c);
        }

        self->unk158++;
    }
    case 3:
    {
        u16 buttons = self->unk18c;
        bool moved = false;

        if (buttons & 0x10)
        {
            if (self->unk178 < self->unk17c)
            {
                self->unk178++;
                self->unk110[0]->unk325 = 5;

                for (s32 i = 0; i < 5; i++)
                {
                    Battle22CC10Object5* line = self->unk110[i + 1];
                    line->unk324 = 1;
                    line->unk325 = 6;
                    self->unk110[i] = line;
                }

                Battle22CC10Object5* line = (Battle22CC10Object5*)create_trophy_row((Battle22DAB0Object2*)self, 5, self->unk178 + 5);

                if (line == 0)
                {
                    debug_report_error(783, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
                }

                line->unk325 = 3;
                self->unk110[5] = line;
                moved = true;
            }
        }
        else if (buttons & 0x40)
        {
            if (self->unk178 > 0)
            {
                self->unk178--;
                self->unk110[5]->unk325 = 5;

                for (s32 i = 5; i > 0; i--)
                {
                    Battle22CC10Object5* line = self->unk110[i - 1];
                    line->unk324 = 0;
                    line->unk325 = 6;
                    self->unk110[i] = line;
                }

                Battle22CC10Object5* line = (Battle22CC10Object5*)create_trophy_row((Battle22DAB0Object2*)self, 0, self->unk178);

                if (line == 0)
                {
                    debug_report_error(802, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
                }

                line->unk325 = 3;
                self->unk110[0] = line;
                moved = true;
            }
        }

        if (moved)
        {
            self->unk180 = 0;
            self->unk14c = 0;
            self->unk150 = 7;
            self->unk158--;
        }
        else if (self->unk18e != 0)
        {
            if (self->unk138 != 0)
            {
                ((Battle22CC10Object6*)&self->unk138->unk20)->func_slot10();
                self->unk138 = 0;
            }

            self->unk180 = 1;
            self->unk18f = 1;
            self->unk158 = -4;
        }

        break;
    }
    case 4:
        if (is_settled(self))
        {
            if (self->unk140->unk13f4 == 1)
            {
                self->unk158 = -5;
            }
            else
            {
                self->unk158 = 0x11;
            }
        }

        break;
    case 5:
        if (is_settled(self))
        {
            s32 choice = self->unk144->unk498;

            if (choice > 0)
            {
                self->unk184 = choice - 1;
                g_field_runtime->message_arguments[31] = choice;
                func_00414D20(self->unk1c, self->unk184, 6);
                self->unk158 = 6;
            }
            else
            {
                self->unk158 = -4;
            }
        }

        break;
    case 6:
        if (self->unk1c->unk87a == 1)
        {
            switch (self->unk1c->unk20)
            {
            case 2:
            case 0:
                func_00414D20(self->unk1c, self->unk184, 10);
                self->unk158 = -13;
                break;
            case -10:
                self->unk180 = 3;
                self->unk158 = -7;
                break;
            case -2:
                self->unk180 = 3;
                self->unk158 = -9;
                break;
            case 1:
            case -12:
            case -3:
                self->unk180 = 3;
                self->unk158 = -8;
                break;
            case -11:
                self->unk180 = 3;
                self->unk158 = -10;
                break;
            case -13:
            case -15:
                self->unk180 = 3;
                self->unk158 = -11;
                break;
            default:
                self->unk180 = 3;
                self->unk158 = -12;
                break;
            }
        }

        break;
    case 0xD:
        if (is_settled(self) && self->unk1c->unk87a == 1)
        {
            switch (self->unk1c->unk20)
            {
            case 0:
                self->unk180 = 4;
                self->unk190 = 1;
                self->unk158 = -15;
                break;
            case -10:
                self->unk180 = 3;
                self->unk158 = -7;
                break;
            case -2:
                self->unk180 = 3;
                self->unk158 = -9;
                break;
            case 1:
            case -12:
            case -3:
                self->unk180 = 3;
                self->unk158 = -8;
                break;
            case -11:
                self->unk180 = 3;
                self->unk158 = -10;
                break;
            case -13:
            case -15:
                self->unk180 = 3;
                self->unk158 = -11;
                break;
            default:
                self->unk180 = 3;
                self->unk158 = -14;
                break;
            }
        }

        break;
    case 0xE:
    case 0xC:
    case 0xB:
    case 10:
    case 9:
    case 8:
    case 7:
        if (is_settled(self) && self->unk18e != 0)
        {
            self->unk180 = 1;
            self->unk158 = -5;
        }

        break;
    case 0xF:
        if (is_settled(self) && self->unk18e != 0)
        {
            self->unk180 = 1;
            self->unk158 = 0x11;
        }

        break;
    case 0x11:
        self->unk174 = 1;
        close_result_page((Battle22F120Object*)self);
        self->unk148 = 5.0f;
        self->unk158++;
        break;
    case 0x12:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            self->unk18f = 0;
            self->unk154 = 0;
        }

        break;
    }

    if (self->unk158 < 0)
    {
        self->unk158 = -self->unk158;
        const Battle22CC10Object11* message = &D_3E0900[self->unk158 - 4];
        set_message(self, message->unk00, message->unk01);
    }
}

void update_trophy_page(Battle22CC10Object12* self);

void operator delete(void* object);

#pragma inline_depth(4)

struct Battle22DAB0ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22DAB0ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[136];
    u8 unk17c[112];
    u8 unk1ec[1];
};

struct Battle22DAB0Object : public Battle22DAB0ObjectBase, public Battle22DAB0ObjectBase20
{
};

struct Battle22DAB0Object2
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x70];
    s32 unk8c[48];
    u8 unk14c[1];
};

/**
 * @brief Create the row of one trophy and queue it for display.
 * @param self Result window.
 * @param row Row on the page, counted from the top.
 * @param trophy_index Index in the list of new trophies.
 * @return The row, or 0 when it could not be created.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 create_trophy_row(Battle22DAB0Object2* self, s32 row, s32 trophy_index)
{
    Battle22DAB0Object* widget = (Battle22DAB0Object*)create_widget<BattleResultLine>(626, g_battle_result_cpp_name);

    if (widget == 0)
    {
        return 0;
    }

    if (!init_result_line((Battle22C360Object*)widget, self->unk18, 0, self->unk14, self->unk8c[trophy_index] + 0x3F4, self->unk14c, 300.0f - 32.0f * row))
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, (LibTransformOwner*)((Battle22DAB0ObjectBase20*)widget));
    return (s32)widget;
}

struct Battle22DBE0Object7
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x3C];
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68[41];
    Battle22DBE0Object* unk10c;
    Battle22DBE0Object5* unk110[8];
    Battle22DBE0Object3* unk130[6];
    float unk148;
    s32 unk14c;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    u8 unk15c[0x4];
    s32 unk160;
    s32 unk164;
    s32 unk168;
    u8 unk16c[0x14];
    s32 unk180;
    u8 unk184[0x6];
    u16 unk18a;
};

struct Battle22DBE0ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22DBE0ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x1B8];
    s32 unk26c;
};

struct Battle22DBE0Object : public Battle22DBE0ObjectBase, public Battle22DBE0ObjectBase20
{
};

struct Battle22DBE0Object3Base
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22DBE0Object3Base20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[136];
    u8 unk17c[112];
    u8 unk1ec[140];
    s32 unk278;
};

struct Battle22DBE0Object3 : public Battle22DBE0Object3Base, public Battle22DBE0Object3Base20
{
};

struct Battle22DBE0Object8
{
    u16 unk00;
    u16 unk02;
};

extern Battle22DBE0Object8 D_3E08F0[];

struct Battle22DBE0Object5Base
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22DBE0Object5Base20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x271];
    s8 unk325;
};

struct Battle22DBE0Object5 : public Battle22DBE0Object5Base, public Battle22DBE0Object5Base20
{
};

/**
 * @brief Pick the heading message of a row.
 * @param self Window.
 * @param row Row number.
 * @return Message number, or zero for a row without a heading.
 */
static inline s32 heading_message(const Battle22DBE0Object7* self, s32 row)
{
    if (row > 0)
    {
        return 0;
    }

    if (self->unk64 >= 2)
    {
        return 4;
    }

    return 3;
}

/**
 * @brief Run the page of the level-ups: show the number of levels gained, the two totals and the skills that were learned.
 * @param self Result window.
 */
void update_level_up_page(Battle22DBE0Object7* self)
{
    s32 step = self->unk158;

    switch (step)
    {
    case 0:
        clear_result_page((Battle22F190Object*)self);
        Battle22DBE0Object* title = (Battle22DBE0Object*)create_widget<BattleResultHeading>(515, g_battle_result_cpp_name);

        if (title == 0)
        {
            debug_report_error(517, g_battle_result_cpp_name, 0x74BADF, 0, 0, 0, 0);
        }

        if (!init_result_heading((Battle22BA60Object6*)title, self->unk18, 1, self->unk58, 80.0f))
        {
            debug_report_error(520, g_battle_result_cpp_name, 0x74BAE0, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22DBE0ObjectBase20*)title);
        title->unk26c = 1;
        self->unk10c = title;
        self->unk148 = 15.0f;
        self->unk164 = self->unk64;
        self->unk150 = self->unk64 + 2;
        self->unk158++;
        break;
    case 1:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            if (self->unk168 < 2)
            {
                Battle22DBE0Object3* total = (Battle22DBE0Object3*)create_widget<BattleResultNumber>(537, g_battle_result_cpp_name);

                if (total == 0)
                {
                    debug_report_error(539, g_battle_result_cpp_name, 0x74BAE1, 0, 0, 0, 0);
                }

                s32 column = self->unk168;
                const Battle22DBE0Object8* entry = &D_3E08F0[column];
                s32 message = entry->unk02;
                s32 number = column == 0 ? self->unk5c : self->unk60;

                if (number >= 2)
                {
                    message++;
                }

                if (!init_result_number((Battle22C790Object2*)total, (float)(u32)entry->unk00, self->unk18, message, number, &self->unk14c))
                {
                    debug_report_error(547, g_battle_result_cpp_name, 0x74BAE2, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22DBE0Object3Base20*)total);
                total->unk278 = 1;
                self->unk130[self->unk168] = total;
                self->unk168++;
            }

            if (self->unk160 < self->unk164)
            {
                Battle22DBE0Object5* skill_row = (Battle22DBE0Object5*)create_widget<BattleResultLine>(556, g_battle_result_cpp_name);

                if (skill_row == 0)
                {
                    debug_report_error(558, g_battle_result_cpp_name, 0x74BAE3, 0, 0, 0, 0);
                }

                s32 row = self->unk160;
                s32 message = heading_message(self, row);
                s32 skill = self->unk68[row];

                if (!init_result_line((Battle22C360Object*)skill_row, self->unk18, message, self->unk14, skill > 0 ? skill : 0x520 - skill, &self->unk14c,
                                      300.0f - 32.0f * row))
                {
                    debug_report_error(579, g_battle_result_cpp_name, 0x74BAE4, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22DBE0Object5Base20*)skill_row);
                skill_row->unk325 = 1;
                self->unk110[self->unk160] = skill_row;
                self->unk160++;
            }

            self->unk148 = 2.0f;

            if (self->unk168 == 2 && self->unk160 == self->unk164)
            {
                self->unk158++;
                return;
            }
        }

        break;
    case 2:
        if (self->unk14c == self->unk150)
        {
            self->unk158 = step + 1;
            return;
        }

        break;
    case 3:
        const u16* buttons = g_field_runtime->button_map->buttons;

        if (self->unk18a & (buttons[0] | buttons[1]))
        {
            self->unk180 = 1;
            close_result_page((Battle22F120Object*)self);
            self->unk148 = 5.0f;
            self->unk158++;
            return;
        }

        break;
    case 4:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            self->unk154 = 0;
        }

        break;
    }
}

struct Battle22E040Object16
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x4];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34;
    u8 unk35[0x3];
    s32 unk38[53];
    Battle22E040Object* unk10c;
    Battle22E040Object5* unk110[8];
    Battle22E040Object3* unk130[6];
    float unk148;
    s32 unk14c;
    s32 unk150;
    s32 unk154;
    s32 unk158;
    u8 unk15c[0x4];
    s32 unk160;
    s32 unk164;
    s32 unk168;
    u8 unk16c[0x14];
    s32 unk180;
    u8 unk184[0x6];
    u16 unk18a;
};

struct Battle22E040ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22E040ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x1B8];
    s32 unk26c;
};

struct Battle22E040Object : public Battle22E040ObjectBase, public Battle22E040ObjectBase20
{
};

struct Battle22E040Object3Base
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22E040Object3Base20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[136];
    u8 unk17c[112];
    u8 unk1ec[140];
    s32 unk278;
};

struct Battle22E040Object3 : public Battle22E040Object3Base, public Battle22E040Object3Base20
{
};

struct Battle22E040Object4
{
    u16 unk00;
    u16 unk02;
};

extern Battle22E040Object4 D_3E08E8[];

struct Battle22E040Object5Base
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22E040Object5Base20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x271];
    s8 unk325;
};

struct Battle22E040Object5 : public Battle22E040Object5Base, public Battle22E040Object5Base20
{
};

struct Battle22E040Object13
{
    const u8* unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC];
    s32 unk50;
    u8 unk54[0x1C];
};

struct Battle22E040Object12Base00
{
    u8 unk00[0x10];
    const u8* unk10;
    u8 unk14[0xC];
};

struct Battle22E040Object12Base20
{
    const u8* unk20;
    u8 unk24[0x68];
    s16 unk8c;
    u8 unk8e[0x22];
    const u8* unkb0;
    u8 unkb4[0x1C];
    s32 unkd0;
    u8 unkd4[0x1C];
    Battle22E040Object13 unkf0;
    Battle22E040Object13 unk160;
    u8 unk1d0[0x20];
};

struct Battle22E040Object12 : Battle22E040Object12Base00, Battle22E040Object12Base20
{
};

/**
 * @brief Run the page of the rewards: show the money and the experience, the obtained items, and a label for every bonus that applied.
 * @param self Result window.
 */
void update_win_page(Battle22E040Object16* self)
{
    switch (self->unk158)
    {
    case 0:
        clear_result_page((Battle22F190Object*)((void*)self));
        Battle22E040Object* header = (Battle22E040Object*)create_widget<BattleResultHeading>(374, g_battle_result_cpp_name);

        if (header == 0)
        {
            debug_report_error(376, g_battle_result_cpp_name, 0x74BAD3, 0, 0, 0, 0);
        }

        if (!init_result_heading((Battle22BA60Object6*)header, self->unk18, 0, 0, 80.0f))
        {
            debug_report_error(379, g_battle_result_cpp_name, 0x74BAD4, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040ObjectBase20*)header);
        header->unk26c = 1;
        self->unk10c = header;
        self->unk148 = 15.0f;
        self->unk160 = 0;
        self->unk168 = 0;
        self->unk14c = 0;
        self->unk164 = self->unk30;
        self->unk150 = self->unk30 + 2;
        self->unk158++;
        break;
    case 1:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            if (self->unk168 < 2)
            {
                Battle22E040Object3* bar = (Battle22E040Object3*)create_widget<BattleResultNumber>(398, g_battle_result_cpp_name);

                if (bar == 0)
                {
                    debug_report_error(400, g_battle_result_cpp_name, 0x74BAD5, 0, 0, 0, 0);
                }

                const Battle22E040Object4* place = &D_3E08E8[self->unk168];

                if (!init_result_number((Battle22C790Object2*)((void*)bar), (float)(static_cast<u32>(place->unk00)), self->unk18, (s32)place->unk02,
                                        (self->unk168 == 0 ? self->unk28 : self->unk20), &self->unk14c))
                {
                    debug_report_error(405, g_battle_result_cpp_name, 0x74BAD6, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040Object3Base20*)bar);
                bar->unk278 = 1;
                self->unk130[self->unk168] = bar;
                self->unk168++;
            }

            if (self->unk160 < self->unk164)
            {
                Battle22E040Object5* line = (Battle22E040Object5*)create_widget<BattleResultLine>(414, g_battle_result_cpp_name);

                if (line == 0)
                {
                    debug_report_error(416, g_battle_result_cpp_name, 0x74BAD7, 0, 0, 0, 0);
                }

                s32 index = self->unk160;
                s32 kind;

                if (index > 0)
                {
                    kind = 0;
                }
                else if (self->unk30 >= 2)
                {
                    kind = 2;
                }
                else
                {
                    kind = 1;
                }

                if (!init_result_line((Battle22C360Object*)line, self->unk18, kind, self->unk14, self->unk38[index] + 0x543, &self->unk14c,
                                      300.0f - 32.0f * index))
                {
                    debug_report_error(428, g_battle_result_cpp_name, 0x74BAD8, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040Object5Base20*)line);
                line->unk325 = 1;
                self->unk110[self->unk160] = line;
                self->unk160++;
            }

            self->unk148 = 2.0f;

            if (self->unk168 == 2 && self->unk160 == self->unk164)
            {
                self->unk158++;
            }
        }

        break;
    case 2:
        if (self->unk14c == self->unk150)
        {
            if (self->unk24 > 0)
            {
                Battle22E040Object12* amount = (Battle22E040Object12*)new (446, g_battle_result_cpp_name) BattleResultBonus;

                if (amount == 0)
                {
                    debug_report_error(448, g_battle_result_cpp_name, 0x74BAD9, 0, 0, 0, 0);
                }

                if (!init_bonus_label((Battle22F9C0Object*)amount, 462.0f, 230.0f, self->unk18 + 1, self->unk24))
                {
                    debug_report_error(451, g_battle_result_cpp_name, 0x74BADA, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040Object12Base20*)amount);
            }

            if (self->unk2c > 0)
            {
                Battle22E040Object12* amount = (Battle22E040Object12*)new (456, g_battle_result_cpp_name) BattleResultBonus;

                if (amount == 0)
                {
                    debug_report_error(458, g_battle_result_cpp_name, 0x74BADB, 0, 0, 0, 0);
                }

                if (!init_bonus_label((Battle22F9C0Object*)amount, 462.0f, 280.0f, self->unk18 + 1, self->unk2c))
                {
                    debug_report_error(461, g_battle_result_cpp_name, 0x74BADC, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040Object12Base20*)amount);
            }

            if (self->unk34 != 0)
            {
                Battle22E040Object12* amount = (Battle22E040Object12*)new (466, g_battle_result_cpp_name) BattleResultBonus;

                if (amount == 0)
                {
                    debug_report_error(468, g_battle_result_cpp_name, 0x74BADD, 0, 0, 0, 0);
                }

                if (!init_bonus_label((Battle22F9C0Object*)amount, 78.0f, 280.0f, self->unk18 + 1, 0))
                {
                    debug_report_error(471, g_battle_result_cpp_name, 0x74BADE, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E040Object12Base20*)amount);
            }

            self->unk158++;
        }

        break;
    case 3:
        const u16* buttons = g_field_runtime->button_map->buttons;

        if (self->unk18a & (buttons[0] | buttons[1]))
        {
            self->unk180 = 1;
            close_result_page((Battle22F120Object*)((void*)self));
            self->unk148 = 5.0f;
            self->unk158++;
        }

        break;
    case 4:
        self->unk148 -= g_field_runtime->rate;

        if (self->unk148 <= 0.0f)
        {
            self->unk154 = 0;
        }

        break;
    }
}

struct Battle22E810Object7
{
    u8 unk00[0x13C];
    Battle22E810Object* unk13c;
    Battle22E810Object2* unk140;
    Battle22E810Object3* unk144;
    u8 unk148[0x24];
    s32 unk16c;
    s32 unk170;
    s32 unk174;
};

struct Battle22E810Object
{
    u8 unk00[0x20];
    u8 unk20[0xFEC];
    s32 unk104c;
};

struct Battle22E810Object2
{
    u8 unk00[0x20];
    u8 unk20[0x1428];
    s32 unk13f8;
};

struct Battle22E810Object3
{
    u8 unk00[0x20];
    u8 unk20[0x47C];
    s32 unk488;
};

class Battle22E810Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

class Battle22E810Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

class Battle22E810Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

/**
 * @brief Close the message, yes/no and slot windows that are open, and open the requested ones once they are gone.
 * @param self Result window.
 */
void update_result_dialogs(Battle22E810Object7* self)
{
    switch (self->unk174)
    {
    case 1:
        Battle22E810Object* old_message = self->unk13c;

        if (old_message != 0)
        {
            ((LibMessageWindow*)old_message)->func_00461B60();
        }

        Battle22E810Object2* old_choice = self->unk140;

        if (old_choice != 0)
        {
            old_choice->unk13f8 = 7;
        }

        Battle22E810Object3* old_slots = self->unk144;

        if (old_slots != 0)
        {
            old_slots->unk488 = 4;
        }

        self->unk174++;
    case 2:
        Battle22E810Object* closed_message = self->unk13c;

        if (closed_message != 0 && is_less(closed_message->unk104c, 0))
        {
            ((Battle22E810Object4*)closed_message->unk20)->func_slot10((s32)closed_message);
            self->unk13c = 0;
        }

        Battle22E810Object2* closed_choice = self->unk140;

        if (closed_choice != 0 && is_equal(closed_choice->unk13f8, 0))
        {
            ((Battle22E810Object5*)closed_choice->unk20)->func_slot10((s32)closed_choice);
            self->unk140 = 0;
        }

        Battle22E810Object3* closed_slots = self->unk144;

        if (closed_slots != 0 && is_equal(closed_slots->unk488, 0))
        {
            ((Battle22E810Object6*)closed_slots->unk20)->func_slot10((s32)closed_slots);
            self->unk144 = 0;
        }

        if (self->unk13c != 0 || self->unk140 != 0 || self->unk144 != 0)
        {
            break;
        }

        self->unk174++;
    case 3:
        s32 message = self->unk16c;

        if (message != 0)
        {
            Battle22E810Object* new_message = (Battle22E810Object*)open_result_message((Battle22ECB0Object*)self, message);

            if (new_message == 0)
            {
                debug_report_error(271, g_battle_result_cpp_name, 0x74BAD0, 0, 0, 0, 0);
            }

            self->unk13c = new_message;
            self->unk16c = 0;
        }

        if (self->unk170 == 1)
        {
            Battle22E810Object2* new_choice = (Battle22E810Object2*)create_yes_no_window((Battle22EB00Object3*)self);

            if (new_choice == 0)
            {
                debug_report_error(279, g_battle_result_cpp_name, 0x74BAD1, 0, 0, 0, 0);
            }

            self->unk140 = new_choice;
            self->unk170 = 0;
        }

        if (self->unk170 == 2)
        {
            Battle22E810Object3* new_slots = (Battle22E810Object3*)create_card_slot_window((Battle22E9E0Object2*)self);

            if (new_slots == 0)
            {
                debug_report_error(287, g_battle_result_cpp_name, 0x74BAD2, 0, 0, 0, 0);
            }

            self->unk144 = new_slots;
            self->unk170 = 0;
        }

        self->unk174 = 0;

        break;
    }
}

struct Battle22E9E0ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22E9E0ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[124];
    u8 unk170[144];
    u8 unk200[88];
    u8 unk258[1];
};

struct Battle22E9E0Object : public Battle22E9E0ObjectBase, public Battle22E9E0ObjectBase20
{
};

struct Battle22E9E0Object2
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
};

/**
 * @brief Open the window that asks for a memory card slot.
 * @param self Result window.
 * @return The window, or 0 when it could not be created.
 */
s32 create_card_slot_window(Battle22E9E0Object2* self)
{
    Battle22E9E0Object* window = (Battle22E9E0Object*)create_widget<BattleCardSlotWindow>(207, g_battle_result_cpp_name);

    if (window == 0)
    {
        return 0;
    }

    if (init_card_slot_window((Battle22B6A0Object*)window, self->unk1c, self->unk14) == 0)
    {
        return 0;
    }

    ((LibCallbackTransform*)&window->unk20)->set_codes_and_z(0, 9, 0.0f, self->unk18 + 0x10, 0);
    lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22E9E0ObjectBase20*)window);
    return (s32)window;
}

struct Battle22EB00ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22EB00ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x1A8];
    u8 unk250[0x5C];
};

struct Battle22EB00Object : public Battle22EB00ObjectBase, public Battle22EB00ObjectBase20
{
};

struct Battle22EB00Object3
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
};

struct Battle22EB00Object2
{
    u8 unk00[0x40];
    s8 unk3c;
    u8 unk3d[0x57];
    s32 unk94;
};

/**
 * @brief Open the window with the choices Yes and No.
 * @param self Result window.
 * @return The window, or 0 when it could not be created.
 */
s32 create_yes_no_window(Battle22EB00Object3* self)
{
    Battle22EB00Object* window = (Battle22EB00Object*)create_widget<LibTextLinesContainer>(182, g_battle_result_cpp_name);

    if (window == 0)
    {
        return 0;
    }

    if (!((LibTextLinesContainer*)window)->init(252.0f, 256.0f, 136.0f, 88.0f, 2, 0x13, 0))
    {
        return 0;
    }

    s32 line = 0;

    do
    {
        Battle22EB00Object2* text = (Battle22EB00Object2*)((LibTextLinesContainer*)window)->add_item(self->unk14, line + 0xA55);
        line++;
        text->unk94 = 0x288080;
        text->unk3c = 1;
    } while (line < 2);

    ((LibCallbackTransform*)&window->unk20)->set_codes_and_z(0, 9, 0.0f, self->unk18 + 0x10, 0);
    ((LibMarker*)window->unk250)->set_bright_color(0x288080);
    lib_queue_display_object(g_field_runtime, (LibTransformOwner*)(Battle22EB00ObjectBase20*)window);
    return (s32)window;
}

/** @brief Initialize the widget. */
inline LibPageWaitIcon::LibPageWaitIcon()
{
    kind = 8;
}

/** @brief Construct the multiline text. */
inline LibMessageWindowText::LibMessageWindowText()
{
}

/** @brief Construct the window's widgets. */
inline LibMessageWindow::LibMessageWindow()
{
}

struct Battle22ECB0Object
{
    u8 unk00[0x14];
    u32 unk14;
    s32 unk18;
};

/**
 * @brief Allocate a message window.
 * @return The window, or null without memory.
 */
static inline LibMessageWindow* make_window()
{
    return new (136, g_battle_result_cpp_name) LibMessageWindow;
}

#pragma push
// TODO: this one only matches with an inline depth of 2; I haven't worked out what the original did.
#pragma inline_depth(2)
/**
 * @brief Open a message window sized to fit one text and queue it for display.
 * @param self Object with the text resource and the display depth.
 * @param message Index of the text.
 * @return The window, or null when it could not be set up.
 */
LibMessageWindow* open_result_message(Battle22ECB0Object* self, s32 message)
{
    LibMessageWindow* window = make_window();

    if (window == 0)
    {
        return 0;
    }

    s32 key = D_3E08CE[message];
    float width;
    float height;

    {
        LibTextWidget label;

        if (lib_text_init_resource_rectangle(&label, 0.0f, 0.0f, 0.0f, 0.0f, self->unk14, key, 0) == 0)
        {
            return 0;
        }

        LibTextExtent* extent = lib_text_measure_bounds(&label);
        width = 64.0f + extent->width;
        height = 34.0f + extent->height;
    }

    if (window->setup(self->unk14, key, 0xC0000, (640.0f - width) / 2.0f, 128.0f, width, height, false) == 0)
    {
        return 0;
    }

    window->set_codes_and_z(0, 9, 0.0f, self->unk18 + 0x10, 0);
    window->text.base_char_delay = window->text.char_delay = 0.0f;
    lib_queue_display_object(g_field_runtime, window);
    return window;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Release the drawing storage and the widget base. */
LibPageWaitIcon::~LibPageWaitIcon()
{
}
#pragma pop

struct Battle22F120Object
{
    u8 unk00[0x10C];
    Battle22F120Object2* unk10c;
    Battle22F120Object4* unk110;
    u8 unk114[0x1C];
    Battle22F120Object3* unk130[1];
};

struct Battle22F120Object2
{
    u8 unk00[0x26C];
    s32 unk26c;
};

struct Battle22F120Object3
{
    u8 unk00[0x278];
    s32 unk278;
};

struct Battle22F120Object4
{
    u8 unk00[0x325];
    s8 unk325;
};

/**
 * @brief Let the title, the totals and all rows of the page leave the screen.
 * @param window Result window.
 */
void close_result_page(Battle22F120Object* window)
{
    Battle22F120Object* view = window;
    Battle22F120Object2* title = view->unk10c;

    if (title != 0)
    {
        title->unk26c = 6;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle22F120Object3* total = view->unk130[i];

        if (total != 0)
        {
            total->unk278 = 3;
        }
    }

    s32 row = 0;

    do
    {
        Battle22F120Object4* row_widget = view->unk110;

        if (row_widget != 0)
        {
            row_widget->unk325 = 8;
        }

        row++;
        view = (Battle22F120Object*)((u8*)view + 4);
    } while (row < 8);
}

struct Battle22F190Object
{
    u8 unk00[0x10C];
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    s32 unk144;
    u8 unk148[0x4];
    s32 unk14c;
    u8 unk150[0x10];
    s32 unk160;
    u8 unk164[0x4];
    s32 unk168;
    s32 unk16c;
    s32 unk170;
    s32 unk174;
};

/**
 * @brief Forget the widgets of the page and reset its counters.
 * @param window Result window.
 */
void clear_result_page(Battle22F190Object* window)
{
    window->unk10c = 0;
    window->unk130 = 0;
    window->unk134 = 0;
    window->unk110 = 0;
    window->unk114 = 0;
    window->unk118 = 0;
    window->unk11c = 0;
    window->unk120 = 0;
    window->unk124 = 0;
    window->unk128 = 0;
    window->unk12c = 0;
    window->unk138 = 0;
    window->unk13c = 0;
    window->unk140 = 0;
    window->unk144 = 0;
    window->unk160 = 0;
    window->unk168 = 0;
    window->unk14c = 0;
    window->unk174 = 0;
    window->unk170 = 0;
    window->unk16c = 0;
}
