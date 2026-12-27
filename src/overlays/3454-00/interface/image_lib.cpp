#include "overlays/3454-00/interface/image_lib.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/result_widgets.h"

struct Battle22B230Object2
{
    u8 unk00[0xCB];
    u8 unkcb;
    u8 unkcc[0x24];
    void* unkf0;
    u8 unkf4[0x3C];
    u8 unk130;
    u8 unk131;
    u8 unk132[0x2];
    u8 unk134[20];
    float unk148;
    u8 unk14c[0x1D];
    u8 unk169;
    u8 unk16a[0x8E];
    u8 unk1f8;
    u8 unk1f9[0x7];
    u8 unk200[28];
    float unk21c;
    float unk220;
    u8 unk224[0x18];
    u8 unk23c;
    u8 unk23d;
    u8 unk23e[0x1A];
    LibTextWidget unk258[2];
    s32 unk480;
    s32 unk484;
    s32 unk488;
    u8 unk48c[2];
};

/**
 * @brief Move the marker to the current choice and copy its color.
 * @param self Choice window.
 */
static inline void place_marker(Battle22B230Object2* self)
{
    s32 index = self->unk480 < 0 ? 0 : self->unk480 - 1;
    float offset = 28.0f * index;

    self->unk21c = 40.0f + offset;
    self->unk23c = 1;
    self->unk148 = 30.0f + offset;
    self->unk130 = 1;
    const LibTextWidget& entry = self->unk258[index];
    self->unk220 = entry.extent.width;
    ((LibMarker*)self->unk200)->set_bright_color(self->unk48c[index] != 0 ? 0x288080L : 0x505050L);
}

/**
 * @brief Close the window with a result.
 * @param self Choice window.
 * @param result Result.
 */
static inline void finish(Battle22B230Object2* self, s32 result)
{
    self->unk484 = result;
    self->unk488 = 0;
}

/**
 * @brief Set whether the entries and markers are highlighted.
 * @param self Choice window.
 * @param shown New state.
 */
static inline void set_highlighted(Battle22B230Object2* self, u8 shown)
{
    self->unk258[0].enabled = shown;
    self->unk258[1].enabled = shown;
    self->unk23d = shown;
    self->unk131 = shown;
}

/**
 * @brief Let the player choose one of the two memory card slots, and gray out a slot that can't be used.
 * @param self Memory card slot window.
 */
void update_card_slot_window(Battle22B230Object2* self)
{
    u16 allowed = lib_system_save_ready_slots((LibSystemSaveTask*)self->unkf0);

    for (s32 i = 0; i < 2; i++, allowed >>= 1)
    {
        u8 usable = allowed & 1;
        self->unk48c[i] = usable;
        self->unk258[i].tint = usable != 0 ? 0x288080L : 0x505050L;
        self->unk258[i].needs_redraw = 1;
    }

    if (self->unk488 == 0)
    {
        return;
    }

    switch (self->unk488)
    {
    case 1:
        self->unk1f8 = 1;
        self->unk488++;
        break;
    case 2:
        if (is_equal(self->unk1f8, 0))
        {
            self->unk480 = 1;
            set_highlighted(self, 1);
            place_marker(self);
            self->unk488++;
        }

        break;
    case 3:
        if (self->unk169 != 0)
        {
            place_marker(self);

            if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[0])
            {
                if (self->unk48c[self->unk480 - 1] != 0)
                {
                    resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
                    finish(self, self->unk480);
                }
                else
                {
                    resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
                    finish(self, -1);
                }
            }
            else if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[1])
            {
                resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
                finish(self, 0);
            }
            else
            {
                bool moved = false;

                if (g_field_runtime->inputs[0].repeated & 0x10)
                {
                    if (self->unk480 > 1)
                    {
                        self->unk480--;
                    }
                    else
                    {
                        self->unk480 = 2;
                    }

                    moved = true;
                }
                else if (g_field_runtime->inputs[0].repeated & 0x40)
                {
                    if (self->unk480 < 2)
                    {
                        self->unk480++;
                    }
                    else
                    {
                        self->unk480 = 1;
                    }

                    moved = true;
                }

                if (moved)
                {
                    resident_sound_play(g_sound, 0, 0, 0, 0x7F, 0x40, 0);
                    ((LibMovementState*)self->unk134)->set_move_target(36.0f, 30.0f + 28.0f * (self->unk480 - 1), 0.05f);
                }
            }
        }

        break;
    case 4:
        set_highlighted(self, 0);
        self->unk1f8 = 5;
        self->unk488++;
        break;
    case 5:
        if (is_equal(self->unk1f8, 0))
        {
            self->unk488 = 0;
            self->unkcb = 0;
        }

        break;
    }
}

struct Battle22C000Object3;
struct Battle22C5E0Object3;

extern u16 D_3DF716[];
extern u8 D_3DF920[];
extern u8 D_3DF930[];
extern u8 D_3DF940[];
extern u8 D_3DF950[];

struct Battle22B6A0Object
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x62];
    s32 unkf0;
    u8 unkf4[61];
    s8 unk131;
    u8 unk132[0x3E];
    u8 unk170[140];
    s8 unk1fc;
    u8 unk1fd[0x3];
    u8 unk200[61];
    s8 unk23d;
    u8 unk23e[0x1A];
    u8 unk258[61];
    s8 unk295;
    u8 unk296[0x113];
    s8 unk3a9;
    u8 unk3aa[0xD6];
    s32 unk480;
    s32 unk484;
    s32 unk488;
    s8 unk48c;
    s8 unk48d;
};

/**
 * @brief Set the memory card slot window up and start it.
 * @param self Memory card slot window.
 * @param memory_card Memory card access, which tells the slots that can be used.
 * @param text_slot Resource slot of the texts.
 * @return One on success, else zero.
 */
s32 init_card_slot_window(Battle22B6A0Object* self, s32 memory_card, s32 text_slot)
{
    bool is_frame_ready;
    self->unkf0 = memory_card;
    lib_container_init((LibContainer*)self, 176.0f, 256.0f, 3, 0, 0.0f, 0);
    self->unk8c = 0x6FF3;

    if (lib_panel_init_rectangle((LibPanel*)self->unk170, 0, 0.0f, 0.0f, 288.0f, 88.0f, 88.0f) == 0)
    {
        is_frame_ready = 0;
    }
    else
    {
        self->unk1fc = 0;
        is_frame_ready = 1;
    }

    if (!is_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk170);

    if (lib_marker_init_rectangle((LibMarker*)self->unk200, 40.0f, 40.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk200);
    void* text = self->unk258;
    s32 index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)text, 40.0f, 16.0f + 28.0f * index, 0.0f, 0.0f, text_slot, index + 0xA5E, 0) == 0)
        {
            return 0;
        }

        lib_text_measure_bounds((LibTextWidget*)text);
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)text);
        index++;
        text = (u8*)text + 0x114;
    } while (index < 2);

    if (lib_moving_widget_init_position((LibMovingWidget*)self->unkf4, 36.0f, 30.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);
    self->unk295 = 0;
    self->unk3a9 = 0;
    self->unk23d = 0;
    self->unk131 = 0;
    self->unk48c = 0;
    self->unk48d = 0;
    self->unk480 = -1;
    self->unk484 = 0;
    self->unk488 = 1;
    return 1;
}

// TODO: Only matches at optimization level 4, which the original file was probably compiled with.
#pragma push
#pragma optimization_level 4
/**
 * @brief Check which step a quad's animation is on.
 * @param quad Quad widget.
 * @param state Step to check for.
 * @return Whether the quad is on that step.
 */
static inline u8 is_quad_in_state(const BattleResultFrame* quad, s32 state)
{
    return quad->state == state;
}

/** @brief Run the heading: let the frame grow in, wait, fade the texts in, and fade out when asked to. */
void BattleResultHeading::update_state()
{
    if (state == 0)
    {
        return;
    }

    switch (state)
    {
    case 1:
        draws_enabled = 1;
        frame.state = 1;
        state++;
        break;
    case 2:
        if (frame.state == 3)
        {
            timer = 6.0f;
            state++;
        }

        break;
    case 3:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            label.enabled = 1;
            label.draw_alpha = 0.0f;
            label.needs_redraw = 1;
            number.enabled = 1;
            number.draw_alpha = 0.0f;
            number.needs_redraw = 1;
            state++;
        }

        break;
    case 4:
    {
        float alpha = label.draw_alpha;
        alpha += 2.6666667f * field_rate(g_field_runtime);

        if (128.0f <= alpha)
        {
            alpha = 128.0f;
            state++;
        }

        label.draw_alpha = alpha;
        label.needs_redraw = 1;
        number.draw_alpha = alpha;
        number.needs_redraw = 1;
        break;
    }
    case 5:
        if (is_quad_in_state(&frame, 0))
        {
            state = 0;
        }

        break;
    case 6:
    {
        float faded = alpha;
        faded -= 32.0f * field_rate(g_field_runtime);

        if (faded <= 0.0f)
        {
            state = 0;
            destroy();
        }

        alpha = faded;
        geometry_dirty = 1;
        break;
    }
    }
}
#pragma pop

struct BattleLabel22BA60
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x14];
    s32 unk34;
    u8 unk38;
    u8 unk39;
    u8 unk3a[0x2];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x2];
    u8 unk40[0x10];
    s32 unk50;
    s32 unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    s8 unk68;
    u8 unk69;
    u8 unk6a[0x2];
    s32 unk6c;
};
struct BattleNumber22BA60
{
    BattleLabel22BA60 base;
    s32 unk70;
};

struct Battle22BA60Object6
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3F];
    s8 unkcd;
    u8 unkce[0x22];
    u8 unkf0[0x88];
    BattleLabel22BA60 unk178;
    BattleNumber22BA60 unk1e8;
    u8 unk25c[0x4];
    s32 unk260;
};

struct Battle22BA60Object2
{
    u16 unk00;
    u16 unk02;
};

extern Battle22BA60Object2 D_3DF720[];

/** @brief Width of a digit and the gap after it. */
struct Battle22BA60Object4
{
    u8 unk00;
    s8 unk01;
};

extern Battle22BA60Object4 D_3DF790[];

/**
 * @brief Allocate the packet and the glyphs of a label.
 * @param label Label.
 * @param count Glyph count.
 * @return False when out of memory.
 */
static inline bool allocate_label(BattleLabel22BA60* label, s32 count)
{
    if (lib_allocate_drawing_storage((LibStorageBlock0C*)label->unk40, count * 14 + 2) == 0)
    {
        return false;
    }

    label->unk50 = func_00142F10((s32)operator new[](count * 100 + 0x10, 0), (void*)init_glyph_image, 0, 100, count);

    if (label->unk50 == 0)
    {
        return false;
    }

    label->unk54 = count;
    label->unk60 = 128.0f;
    label->unk5c = 128.0f;
    label->unk58 = 128.0f;
    label->unk64 = 1.0f;
    label->unk68 = -1;
    label->unk69 = 0;
    label->unk34 = 6;
    label->unk39 = 1;
    return true;
}

/**
 * @brief Set up a label for a message.
 * @param label Label.
 * @param message Message number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_label(BattleLabel22BA60* label, s32 message, float x, float y)
{
    if (!allocate_label(label, D_3DF7A8[message]))
    {
        return false;
    }

    label->unk18 = x;
    label->unk1c = y;
    label->unk6c = message;
    label->unk69 = 1;
    return true;
}

/**
 * @brief Set up a label for a number of up to three digits.
 * @param label Label.
 * @param value Number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_number(BattleNumber22BA60* label, s32 value, float x, float y)
{
    if (!allocate_label(&label->base, 3))
    {
        return false;
    }

    label->base.unk18 = x;
    label->base.unk1c = y;
    label->base.unk6c = value;
    label->unk70 = 3;
    label->base.unk69 = 1;
    return true;
}

/**
 * @brief Measure a number label.
 * @param label Number label.
 * @return Width of the digits.
 */
static inline float number_width(const BattleNumber22BA60* label)
{
    char text[11];
    sprintf(text, g_number_format_3, label->base.unk6c);

    float width = 0.0f;
    const char* digit = &text[9];

    while (true)
    {
        s32 letter = *digit;

        if (letter == ' ')
        {
            break;
        }

        digit--;
        const Battle22BA60Object4* glyph = &D_3DF790[letter - '0'];
        width += label->base.unk64 * (glyph->unk00 + glyph->unk01);
    }

    return width;
}

/**
 * @brief Set up a title that ends at a position.
 * @param label Label.
 * @param message Message number.
 * @param width Width of the message.
 * @param right Right edge.
 * @return False when out of memory.
 */
static inline bool create_title(BattleLabel22BA60* label, s32 message, u32 width, float right)
{
    float x = right - (float)width;
    return create_label(label, message, x, -36.0f);
}

/**
 * @brief Set the heading of a result page up. The second page has a number in its heading.
 * @param self Result heading.
 * @param layer Depth.
 * @param page Result page, 0 to 2.
 * @param level Number shown on page 1.
 * @param y Vertical position.
 * @return False when out of memory.
 * TODO: My guess is that the number is the level a character reached.
 */
bool init_result_heading(Battle22BA60Object6* self, s32 layer, s32 page, s32 level, float y)
{
    lib_container_init((LibContainer*)self, (g_field_runtime->unk524), y, 0, 9, 0.0f, layer);
    self->unk8c = 0x7FFA;

    if (!init_growing_quad((BattleResultFrame*)self->unkf0, (Battle230080Object2*)D_3DF920, (Battle230080Object3*)D_3DF950, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf0);

    if (page != 1)
    {
        const Battle22BA60Object2* entry = &D_3DF720[page];
        s32 message = entry->unk00;
        float x = -40.0f - (float)(u32)entry->unk02;

        if (!create_label(&self->unk178, message, x, -36.0f))
        {
            return false;
        }

        self->unk178.unk64 = 1.3333334f;
        self->unk178.unk3c = 1;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk178);
        self->unk178.unk3d = 0;
    }
    else
    {
        if (!create_number(&self->unk1e8, level, -40.0f, -36.0f))
        {
            return false;
        }

        self->unk1e8.base.unk64 = 1.3333334f;
        self->unk1e8.base.unk3c = 1;
        self->unk1e8.base.unk68 = 2;
        self->unk1e8.base.unk3c = 1;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk1e8);
        self->unk1e8.base.unk3d = 0;
        float width = number_width(&self->unk1e8);
        const Battle22BA60Object2* entry = &D_3DF720[1];
        s32 message = entry->unk00;
        u32 title = entry->unk02;
        float right = -40.0f - width;
        right -= 4.0f;

        if (!create_title(&self->unk178, message, title, right))
        {
            return false;
        }

        self->unk178.unk64 = 1.3333334f;
        self->unk178.unk3c = 1;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk178);
        self->unk178.unk3d = 0;
    }

    self->unk260 = 0;
    self->unkcd = 0;
    return true;
}

/**
 * @brief Construct one glyph of a label.
 * @param self Glyph image.
 * @return The glyph image.
 */
void* init_glyph_image(void* self)
{
    ((LibImageAnimation*)self)->lib_draw_state_init();
    return self;
}

struct Battle22C000Object4
{
    u8 unk00[0x20];
    u8 unk20[173];
    s8 unkcd;
    s8 unkce;
    u8 unkcf[0x11];
    float unke0;
    u8 unke4[0xC];
    Battle22C000Object3* unkf0;
    u8 unkf4[0x20C];
    float unk300;
    float unk304;
    float unk308;
    u8 unk30c[0x4];
    float unk310;
    float unk314;
    u8 unk318;
    u8 unk319;
};

struct Battle22C000Object3
{
    s32 unk00;
};

/**
 * @brief Read the frame rate factor of the field runtime.
 * @param runtime Field runtime.
 * @return The factor.
 */
static inline float get_rate(const FieldRuntime* runtime)
{
    return runtime->rate;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the animation of a result line: slide in from the left, slide out, scroll by one row or fade out. Count
 *        it as finished at the end.
 * @param self Result line.
 */
void update_result_line(Battle22C000Object4* self)
{
    float offset;
    s32 step = self->unk319;

    if (step != 0)
    {
        switch (step)
        {
        case 1:
            self->unkcd = 1;
            self->unk310 = 0.0f;
            self->unk300 = -240.0f;
            self->unk308 = 16.0f;
            self->unk319++;
        case 2:
            float x = self->unk300;
            float goal_x = self->unk310;
            float speed = self->unk308;

            if (goal_x - x <= 64.0f)
            {
                speed -= 1.85f;

                if (speed < 1.0f)
                {
                    speed = 1.0f;
                }

                self->unk308 = speed;
            }

            float next_x = x;
            next_x += speed * get_rate(g_field_runtime);

            if (!(next_x < goal_x))
            {
                next_x = goal_x;
                self->unk319 = 0;
            }

            self->unk300 = next_x;
            ((LibCallbackTransform*)self->unk20)->set_position(self->unk300, self->unk304);
            break;
        case 3:
            self->unkcd = 1;
            self->unk300 = -240.0f;
            self->unk319++;
        case 4:
            float returning_x = self->unk300;
            returning_x += 32.0f * get_rate(g_field_runtime);

            if (!(returning_x < 0.0f))
            {
                returning_x = 0.0f;
                self->unk319 = 0;
            }

            self->unk300 = returning_x;
            ((LibCallbackTransform*)self->unk20)->set_position(self->unk300, self->unk304);
            break;
        case 5:
            float leaving_x = self->unk300;
            leaving_x -= 32.0f * get_rate(g_field_runtime);

            if (leaving_x <= -240.0f)
            {
                self->unk319 = 0;
                ((LibCallbackTransform*)self->unk20)->destroy();
            }

            self->unk300 = leaving_x;
            ((LibCallbackTransform*)self->unk20)->set_position(self->unk300, self->unk304);
            break;
        case 6:
            if (self->unk318 == 0)
            {
                offset = -32.0f;
            }
            else
            {
                offset = 32.0f;
            }

            self->unk314 = self->unk304 + offset;
            self->unk319++;
        case 7:
            if (self->unk318 == 0)
            {
                self->unk304 -= 4.0f * get_rate(g_field_runtime);
                float goal_up = self->unk314;

                if (self->unk304 <= goal_up)
                {
                    self->unk304 = goal_up;
                    self->unk319 = 0;
                }
            }
            else
            {
                self->unk304 += 4.0f * get_rate(g_field_runtime);
                float goal_down = self->unk314;

                if (!(self->unk304 < goal_down))
                {
                    self->unk304 = goal_down;
                    self->unk319 = 0;
                }
            }

            ((LibCallbackTransform*)self->unk20)->set_position(self->unk300, self->unk304);
            break;
        case 8:
            float alpha = self->unke0;
            alpha -= 32.0f * get_rate(g_field_runtime);

            if (alpha <= 0.0f)
            {
                self->unk319 = 0;
                ((LibCallbackTransform*)self->unk20)->destroy();
            }

            self->unke0 = alpha;
            self->unkce = 1;
            break;
        }

        if (self->unk319 == 0)
        {
            Battle22C000Object3* counter = self->unkf0;

            if (counter != 0)
            {
                counter->unk00++;
            }
        }
    }
}
#pragma pop

struct BattleLabel22C360
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x14];
    s32 unk34;
    u8 unk38;
    u8 unk39;
    u8 unk3a[0x6];
    u8 unk40[0x10];
    s32 unk50;
    s32 unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    s8 unk68;
    u8 unk69;
    u8 unk6a[0x2];
    s32 unk6c;
};
struct Battle22C360Object
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3F];
    s8 unkcd;
    u8 unkce[0x22];
    void* unkf0;
    u8 unkf4[0x88];
    BattleLabel22C360 unk17c;
    u8 unk1ec[0x80];
    float unk26c;
    float unk270;
    u8 unk274[0x90];
    float unk304;
    u8 unk308[0x11];
    s8 unk319;
};

/**
 * @brief Allocate the packet and the glyphs of a label.
 * @param label Label.
 * @param count Glyph count.
 * @return False when out of memory.
 */
static inline bool allocate_label(BattleLabel22C360* label, s32 count)
{
    if (lib_allocate_drawing_storage((LibStorageBlock0C*)label->unk40, count * 14 + 2) == 0)
    {
        return false;
    }

    label->unk50 = func_00142F10((s32)operator new[](count * 100 + 0x10, 0), (void*)init_glyph_image, 0, 100, count);

    if (label->unk50 == 0)
    {
        return false;
    }

    label->unk54 = count;
    label->unk60 = 128.0f;
    label->unk5c = 128.0f;
    label->unk58 = 128.0f;
    label->unk64 = 1.0f;
    label->unk68 = -1;
    label->unk69 = 0;
    label->unk34 = 6;
    label->unk39 = 1;
    return true;
}

/**
 * @brief Set up a label for a message.
 * @param label Label.
 * @param message Message number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_label(BattleLabel22C360* label, s32 message, float x, float y)
{
    if (!allocate_label(label, D_3DF7A8[message]))
    {
        return false;
    }

    label->unk18 = x;
    label->unk1c = y;
    label->unk6c = message;
    label->unk69 = 1;
    return true;
}

/**
 * @brief Set a line of a result page up.
 * @param self Result line.
 * @param layer Depth.
 * @param heading Small heading above the lines, 0 for none.
 * @param text_slot Resource slot of the texts.
 * @param text Text number.
 * @param counter Counts the animations that ended.
 * @param y Vertical position.
 * @return False when out of memory.
 */
bool init_result_line(Battle22C360Object* self, s32 layer, s32 heading, s32 text_slot, s32 text, void* counter, float y)
{
    lib_container_init((LibContainer*)self, 0.0f, y, 0, 9, 0.0f, layer);
    self->unk8c = 0x7FF9;

    if (!init_growing_quad((BattleResultFrame*)self->unkf4, (Battle230080Object2*)D_3DF930, (Battle230080Object3*)D_3DF950, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);

    if (heading != 0)
    {
        if (!create_label(&self->unk17c, D_3DF716[heading], 28.0f, -8.0f))
        {
            return false;
        }

        lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk17c);
    }

    if (!lib_text_init_resource_rectangle((LibTextWidget*)self->unk1ec, 28.0f, -29.599998f, 0.0f, 0.0f, text_slot, text, 1))
    {
        return false;
    }

    self->unk26c = 0.8f;
    self->unk270 = 0.9f;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk1ec);
    self->unkf0 = counter;
    self->unk304 = y;
    self->unk319 = 0;
    self->unkcd = 0;
    return true;
}

struct Battle22C5E0Object4
{
    u8 unk00[0x20];
    u8 unk20[36];
    float unk44;
    u8 unk48[0x85];
    s8 unkcd;
    s8 unkce;
    u8 unkcf[0x11];
    float unke0;
    u8 unke4[0xC];
    Battle22C5E0Object3* unkf0;
    u8 unkf4[0x16C];
    float unk260;
    float unk264;
    float unk268;
    s32 unk26c;
};

struct Battle22C5E0Object3
{
    s32 unk00;
};

/**
 * @brief Read the frame time.
 * @param clock Field runtime.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const FieldRuntime* clock)
{
    return clock->rate;
}

/**
 * @brief Run the animation of a result number: slide in from the right, or fade out. Count it as finished at the end.
 * @param self Result number.
 */
void update_result_number(Battle22C5E0Object4* self)
{
    s32 state = self->unk26c;

    if (state == 0)
    {
        return;
    }

    switch (state)
    {
    case 1:
        self->unkcd = 1;
        float right_edge = g_field_runtime->unk524;
        self->unk268 = right_edge;
        self->unk260 = 240.0f + right_edge;
        self->unk264 = 16.0f;
        self->unk26c++;
    case 2:
        float x = self->unk260;
        float goal_x = self->unk268;
        float speed = self->unk264;

        if (x - goal_x <= 64.0f)
        {
            speed -= 1.85f;

            if (speed < 1.0f)
            {
                speed = 1.0f;
            }

            self->unk264 = speed;
        }

        x -= speed * g_field_runtime->rate;
        float next_x = x;

        if (next_x <= goal_x)
        {
            next_x = goal_x;
            self->unk26c = 0;
        }

        self->unk260 = next_x;
        ((LibCallbackTransform*)self->unk20)->set_position(self->unk260, self->unk44);
        break;
    case 3:
        float alpha = self->unke0;
        alpha -= 32.0f * ticks_of(g_field_runtime);

        if (alpha <= 0.0f)
        {
            self->unk26c = 0;
            ((LibCallbackTransform*)self->unk20)->destroy();
        }

        self->unke0 = alpha;
        self->unkce = 1;
        break;
    }

    if (self->unk26c == 0)
    {
        Battle22C5E0Object3* counter = self->unkf0;

        if (counter != 0)
        {
            counter->unk00++;
        }
    }
}

struct BattleLabel22C790
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x14];
    s32 unk34;
    u8 unk38;
    u8 unk39;
    u8 unk3a[0x6];
    u8 unk40[0x10];
    s32 unk50;
    s32 unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    s8 unk68;
    u8 unk69;
    u8 unk6a[0x2];
    s32 unk6c;
};
struct BattleNumber22C790
{
    BattleLabel22C790 base;
    s32 unk70;
};
struct Battle22C790Object2
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3F];
    s8 unkcd;
    u8 unkce[0x22];
    void* unkf0;
    u8 unkf4[0x88];
    BattleLabel22C790 unk17c;
    BattleNumber22C790 unk1ec;
    u8 unk260[0xC];
    s32 unk26c;
};

struct Battle22C790Object
{
    u16 unk00;
    u16 unk02;
};

extern Battle22C790Object D_3DF700[];

/**
 * @brief Allocate the packet and the glyphs of a label.
 * @param label Label.
 * @param count Glyph count.
 * @return False when out of memory.
 */
static inline bool allocate_label(BattleLabel22C790* label, s32 count)
{
    if (lib_allocate_drawing_storage((LibStorageBlock0C*)label->unk40, count * 14 + 2) == 0)
    {
        return false;
    }

    label->unk50 = func_00142F10((s32)operator new[](count * 100 + 0x10, 0), (void*)init_glyph_image, 0, 100, count);

    if (label->unk50 == 0)
    {
        return false;
    }

    label->unk54 = count;
    label->unk60 = 128.0f;
    label->unk5c = 128.0f;
    label->unk58 = 128.0f;
    label->unk64 = 1.0f;
    label->unk68 = -1;
    label->unk69 = 0;
    label->unk34 = 6;
    label->unk39 = 1;
    return true;
}

/**
 * @brief Set up a label for a message.
 * @param label Label.
 * @param message Message number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_label(BattleLabel22C790* label, s32 message, float x, float y)
{
    if (!allocate_label(label, D_3DF7A8[message]))
    {
        return false;
    }

    label->unk18 = x;
    label->unk1c = y;
    label->unk6c = message;
    label->unk69 = 1;
    return true;
}

/**
 * @brief Set up a label for a number of up to eight digits.
 * @param label Label.
 * @param value Number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_number(BattleNumber22C790* label, s32 value, float x, float y)
{
    if (!allocate_label(&label->base, 8))
    {
        return false;
    }

    label->base.unk18 = x;
    label->base.unk1c = y;
    label->base.unk6c = value;
    label->unk70 = 8;
    label->base.unk69 = 1;
    return true;
}

/**
 * @brief Set a number with its label up for a result page.
 * @param self Result number.
 * @param y Vertical position.
 * @param layer Depth.
 * @param label Which label stands above the number.
 * @param number Number to show.
 * @param counter Counts the animations that ended.
 * @return False when out of memory.
 */
bool init_result_number(Battle22C790Object2* self, float y, s32 layer, s32 label, s32 number, void* counter)
{
    lib_container_init((LibContainer*)self, 0.0f, y, 0, 9, 0.0f, layer);
    self->unk8c = 0x7FF8;

    if (!init_growing_quad((BattleResultFrame*)self->unkf4, (Battle230080Object2*)D_3DF940, (Battle230080Object3*)D_3DF950, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);

    const Battle22C790Object* entry = &D_3DF700[label];
    s32 message = entry->unk00;
    float x = -28.0f - (float)(u32)entry->unk02;

    if (!create_label(&self->unk17c, message, x, -8.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk17c);

    if (!create_number(&self->unk1ec, number, -28.0f, -32.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)&self->unk1ec);
    self->unkf0 = counter;
    self->unk26c = 0;
    self->unkcd = 0;
    return true;
}
