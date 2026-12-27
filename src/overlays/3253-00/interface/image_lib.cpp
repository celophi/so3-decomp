#include "overlays/3253-00/interface/image_lib.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/result_widgets.h"
#include "overlays/lib/marker.h"

struct Battle22B230Object2
{
    u8 unk00[0xCB];
    u8 unkcb;
    u8 unkcc[0x24];
    void* unkf0;
    u8 unkf4[0x40];
    u8 unk130;
    u8 unk131;
    u8 unk132[0x2];
    u8 unk134[20];
    float unk148;
    u8 unk14c[0x1D];
    u8 unk169;
    u8 unk16a[0x92];
    u8 unk1f8;
    u8 unk1f9[0x7];
    u8 unk208[0x20];
    float unk228;
    float unk22c;
    u8 unk224[0x18];
    u8 unk23c;
    u8 unk23d;
    u8 unk23e[0x1A];
    LibTextWidget unk264[2];
    s32 unk494;
    s32 unk498;
    s32 unk49c;
    u8 unk4a0[0x4];
};

/**
 * @brief Move the marker to the current choice and copy its color.
 * @param self Choice window.
 */
static inline void place_marker(Battle22B230Object2* self)
{
    s32 index = self->unk494 < 0 ? 0 : self->unk494 - 1;
    float offset = 28.0f * index;

    self->unk228 = 40.0f + offset;
    self->unk23c = 1;
    self->unk148 = 30.0f + offset;
    self->unk130 = 1;
    const LibTextWidget& entry = self->unk264[index];
    self->unk22c = entry.extent.width;
    ((LibMarker*)self->unk208)->set_bright_color(self->unk4a0[index] != 0 ? 0x288080L : 0x505050L);
}

/**
 * @brief Set whether the entries and markers are highlighted.
 * @param self Choice window.
 * @param shown New state.
 */
static inline void set_highlighted(Battle22B230Object2* self, u8 shown)
{
    self->unk264[0].enabled = shown;
    self->unk264[1].enabled = shown;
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
        self->unk4a0[i] = usable;
        self->unk264[i].tint = usable != 0 ? 0x288080L : 0x505050L;
        self->unk264[i].needs_redraw = 1;
    }

    if (self->unk49c == 0)
    {
        return;
    }

    switch (self->unk49c)
    {
    case 1:
        self->unk1f8 = 1;
        self->unk49c++;
        break;
    case 2:
        if (is_equal(self->unk1f8, 0))
        {
            self->unk494 = 1;
            set_highlighted(self, 1);
            place_marker(self);
            self->unk49c++;
        }

        break;
    case 3:
        if (self->unk169 != 0)
        {
            place_marker(self);

            if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[0])
            {
                if (self->unk4a0[self->unk494 - 1] != 0)
                {
                    resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
                    self->unk498 = self->unk494;
                }
                else
                {
                    resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
                }
            }
            else if (g_field_runtime->inputs[0].pressed & g_field_runtime->button_map->buttons[1])
            {
                resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
                self->unk498 = 0;
            }

            if (self->unk498 >= 0)
            {
                self->unk49c = 0;
            }
            else
            {
                bool moved = false;

                if (g_field_runtime->inputs[0].repeated & 0x10)
                {
                    if (self->unk494 > 1)
                    {
                        self->unk494--;
                    }
                    else
                    {
                        self->unk494 = 2;
                    }

                    moved = true;
                }
                else if (g_field_runtime->inputs[0].repeated & 0x40)
                {
                    if (self->unk494 < 2)
                    {
                        self->unk494++;
                    }
                    else
                    {
                        self->unk494 = 1;
                    }

                    moved = true;
                }

                if (moved)
                {
                    resident_sound_play(g_sound, 0, 0, 0, 0x7F, 0x40, 0);
                    ((LibMovementState*)self->unk134)->set_move_target( 36.0f, 30.0f + 28.0f * (self->unk494 - 1), 0.05f);
                }
            }
        }

        break;
    case 4:
        set_highlighted(self, 0);
        self->unk1f8 = 5;
        self->unk49c++;
        break;
    case 5:
        if (is_equal(self->unk1f8, 0))
        {
            self->unk49c = 0;
            self->unkcb = 0;
        }

        break;
    }
}

struct Battle22C000Object3;
struct Battle22C5E0Object3;

extern u16 D_3E0936[];
extern u8 D_3E0A90[];
extern u8 D_3E0AA0[];
extern u8 D_3E0AB0[];
extern u8 D_3E0AC0[];

struct Battle22B6A0Object
{
    u8 unk00[0x8E];
    s16 unk8e;
    u8 unk90[0x60];
    s32 unkf0;
    u8 unkf4[0x41];
    s8 unk135;
    u8 unk136[0x3E];
    u8 unk174[0x90];
    s8 unk204;
    u8 unk205[0x3];
    u8 unk208[0x41];
    s8 unk249;
    u8 unk24a[0x1A];
    u8 unk264[0x41];
    s8 unk2a5;
    u8 unk2a6[0x117];
    s8 unk3bd;
    u8 unk3be[0xD6];
    s32 unk494;
    s32 unk498;
    s32 unk49c;
    s8 unk4a0;
    s8 unk4a1;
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
    lib_container_init((LibContainer*)self, 158.0f, 256.0f, 3, 0, 0.0f, 0);
    self->unk8e = 0x6FF3;

    if (lib_panel_init_rectangle((LibPanel*)self->unk174, 0, 0.0f, 0.0f, 324.0f, 88.0f, 88.0f) == 0)
    {
        is_frame_ready = 0;
    }
    else
    {
        self->unk204 = 0;
        is_frame_ready = 1;
    }

    if (!is_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk174);

    if (lib_marker_init_rectangle((LibMarker*)self->unk208, 40.0f, 40.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk208);
    void* text = self->unk264;
    s32 index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)text, 40.0f, 16.0f + 28.0f * index, 0.0f, 0.0f, text_slot, index + 0xA58, 0) == 0)
        {
            return 0;
        }

        lib_text_measure_bounds((LibTextWidget*)text);
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)text);
        index++;
        text = (u8*)text + 0x118;
    } while (index < 2);

    if (lib_moving_widget_init_position((LibMovingWidget*)self->unkf4, 36.0f, 30.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);
    self->unk2a5 = 0;
    self->unk3bd = 0;
    self->unk249 = 0;
    self->unk135 = 0;
    self->unk4a0 = 0;
    self->unk4a1 = 0;
    self->unk494 = self->unk498 = -1;
    self->unk49c = 1;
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

/** Number label with a fixed count of digits. */
struct BattleDigitLabel : public BattleImageNumber
{
    s32 digit_count;
};

struct Battle22BA60Object6
{
    u8 unk00[0x8E];
    s16 unk8e;
    u8 unk90[0x3D];
    s8 unkcd;
    u8 unkce[0x22];
    u8 unkf0[0x8C];
    BattleImageLabel unk17c;
    BattleDigitLabel unk1f0;
    u8 unk268[0x4];
    s32 unk26c;
};

struct Battle22BA60Object2
{
    u16 unk00;
    u16 unk02;
};

extern Battle22BA60Object2 D_3E0940[];

/** @brief Width of a digit and the gap after it. */
struct Battle22BA60Object4
{
    u8 unk00;
    s8 unk01;
};

extern Battle22BA60Object4 D_3E09A0[];

/**
 * @brief Allocate the packet and the glyphs of a label.
 * @param label Label.
 * @param count Glyph count.
 * @return False when out of memory.
 */
static inline bool allocate_label(BattleAnimatedWidget* label, s32 count)
{
    if (lib_allocate_drawing_storage(&label->unk40, count * 14 + 2) == 0)
    {
        return false;
    }

    LibImageAnimation* glyphs = (LibImageAnimation*)func_00147180((s32)operator new[](count * sizeof(LibImageAnimation) + 0x10, 30, g_image_lib_cpp_name),
                                                                  (void*)init_glyph_image, 0, sizeof(LibImageAnimation), count);
    label->animations = glyphs;

    if (label->animations == 0)
    {
        return false;
    }

    label->animation_count = count;
    label->blue = 128.0f;
    label->green = 128.0f;
    label->red = 128.0f;
    label->scale = 1.0f;
    label->blend_index = -1;
    label->needs_rebuild = 0;
    label->depth_offset = 6;
    label->active = 1;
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
static inline bool create_label(BattleImageLabel* label, s32 message, float x, float y)
{
    if (!allocate_label(label, D_3E09B8[message]))
    {
        return false;
    }

    label->rect.x = x;
    label->rect.y = y;
    label->content = message;
    label->needs_rebuild = 1;
    return true;
}

/**
 * @brief Set up a label for a number.
 * @param label Label.
 * @param digits Number of digits.
 * @param value Number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_number(BattleDigitLabel* label, s32 digits, s32 value, float x, float y)
{
    if (!allocate_label(label, digits))
    {
        return false;
    }

    label->rect.x = x;
    label->rect.y = y;
    label->content = value;
    label->digit_count = digits;
    label->needs_rebuild = 1;
    return true;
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
    self->unk8e = 0x7FFA;

    if (!init_growing_quad((Battle230080Object*)self->unkf0, (Battle230080Object2*)D_3E0A90, (Battle230080Object3*)D_3E0AC0, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf0);

    const Battle22BA60Object2* entry = &D_3E0940[page];
    s32 message = entry->unk00;
    float x = -40.0f - (float)(u32)entry->unk02;

    if (!create_label(&self->unk17c, message, x, -36.0f))
    {
        return false;
    }

    self->unk17c.scale = 1.3333334f;
    self->unk17c.needs_redraw = 1;
    self->unk17c.blend_index = 11;
    self->unk17c.needs_redraw = 1;
    lib_container_attach_widget((LibContainer*)self, &self->unk17c);
    self->unk17c.enabled = 0;

    if (page == 1)
    {
        if (!create_number(&self->unk1f0, 3, level, -201.33334f, -36.0f))
        {
            return false;
        }

        self->unk1f0.scale = 1.3333334f;
        self->unk1f0.needs_redraw = 1;
        self->unk1f0.blend_index = 11;
        self->unk1f0.needs_redraw = 1;
        lib_container_attach_widget((LibContainer*)self, &self->unk1f0);
        self->unk1f0.enabled = 0;
    }

    self->unk26c = 0;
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
    u8 unkf4[0x218];
    float unk300;
    float unk304;
    float unk308;
    u8 unk30c[0x4];
    float unk310;
    float unk314;
    u8 unk318;
    u8 unk319;
};

class Battle22C000Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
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
                ((Battle22C000Object2*)self->unk20)->func_slot10();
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
                ((Battle22C000Object2*)self->unk20)->func_slot10();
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

struct Battle22C360Object
{
    u8 unk00[0x8E];
    s16 unk8e;
    u8 unk90[0x3D];
    s8 unkcd;
    u8 unkce[0x22];
    void* unkf0;
    u8 unkf4[0x8C];
    BattleImageLabel unk180;
    u8 unk1f4[0x84];
    float unk278;
    float unk27c;
    u8 unk280[0x90];
    float unk310;
    u8 unk314[0x11];
    s8 unk325;
};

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
    self->unk8e = 0x7FF9;

    if (!init_growing_quad((Battle230080Object*)self->unkf4, (Battle230080Object2*)D_3E0AA0, (Battle230080Object3*)D_3E0AC0, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);

    if (heading != 0)
    {
        if (!create_label(&self->unk180, D_3E0936[heading], 28.0f, -8.0f))
        {
            return false;
        }

        lib_container_attach_widget((LibContainer*)self, &self->unk180);
    }

    if (!lib_text_init_resource_rectangle((LibTextWidget*)self->unk1f4, 28.0f, -29.599998f, 0.0f, 0.0f, text_slot, text, 1))
    {
        return false;
    }

    self->unk278 = 0.8f;
    self->unk27c = 0.9f;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk1f4);
    self->unkf0 = counter;
    self->unk310 = y;
    self->unk325 = 0;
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
    u8 unkf4[0x178];
    float unk260;
    float unk264;
    float unk268;
    s32 unk26c;
};

class Battle22C5E0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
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
            ((Battle22C5E0Object2*)self->unk20)->func_slot10();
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

struct Battle22C790Object2
{
    u8 unk00[0x8E];
    s16 unk8e;
    u8 unk90[0x3D];
    s8 unkcd;
    u8 unkce[0x22];
    void* unkf0;
    u8 unkf4[0x8C];
    BattleImageLabel unk180;
    BattleDigitLabel unk1f4;
    u8 unk26c[0xC];
    s32 unk278;
};

struct Battle22C790Object
{
    u16 unk00;
    u16 unk02;
};

extern Battle22C790Object D_3E0920[];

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
    self->unk8e = 0x7FF8;

    if (!init_growing_quad((Battle230080Object*)self->unkf4, (Battle230080Object2*)D_3E0AB0, (Battle230080Object3*)D_3E0AC0, 0, 0.0f, 0.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf4);

    const Battle22C790Object* entry = &D_3E0920[label];
    s32 message = entry->unk00;
    float x = -28.0f - (float)(u32)entry->unk02;

    if (!create_label(&self->unk180, message, x, -8.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, &self->unk180);

    if (!create_number(&self->unk1f4, 8, number, -28.0f, -32.0f))
    {
        return false;
    }

    lib_container_attach_widget((LibContainer*)self, &self->unk1f4);
    self->unkf0 = counter;
    self->unk278 = 0;
    self->unkcd = 0;
    return true;
}
