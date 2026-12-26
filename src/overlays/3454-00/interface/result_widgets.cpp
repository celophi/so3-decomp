#include "overlays/3454-00/interface/result_widgets.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/image_lib.h"

struct Battle22F1F0Object
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
};

/** @brief Pick and place the glyph images of the label's message. */
void BattleImageLabel::update_widget()
{
    float image_y;

    if (needs_rebuild != 0)
    {
        Battle22F1F0Object* glyph = (Battle22F1F0Object*)D_3DC980[content];
        LibImageAnimation* image = animations;

        while (true)
        {
            u16 chunk = glyph->unk04;

            if (chunk == 0)
            {
                break;
            }

            image->set_display_chunk(chunk);
            u16 y_offset = glyph->unk02;
            float label_scale = this->scale;
            image_y = (float)(u32)y_offset;
            float scaled_y = image_y * label_scale;
            image->position_x = (float)(u32)glyph->unk00 * label_scale;
            image->position_y = scaled_y;
            image->start(0);
            glyph++;
            image->in_front = 1;
            image++;
        }

        needs_redraw = 1;
        needs_rebuild = 0;
    }
}

struct Battle22F300Object3
{
    u8 unk00[0x3C];
    s8 unk3c;
    u8 unk3d[0x13];
    LibImageAnimation* unk50;
    u8 unk54[0x10];
    float unk64;
    u8 unk68[0x1];
    u8 unk69;
    u8 unk6a[0x2];
    s32 unk6c;
    s32 unk70;
};

/** @brief Turn the number into digits and place their images from right to left. */
void BattleImageNumber::update_widget()
{
    Battle22F300Object3* self = (Battle22F300Object3*)this;
    float right_edge;
    s32 digit;
    char* character;
    LibImageAnimation* image;
    s32 image_count;
    s32 index;
    char text[10];

    if (self->unk69 != 0)
    {
        sprintf(text, D_3DFAB0, self->unk6c);
        image_count = self->unk70;
        right_edge = 0.0f;
        image = self->unk50;
        character = &text[9];
        index = 0;

        while (index < image_count)
        {
            s32 code = *character;

            if (code == 0x20)
            {
                image->in_front = 0;
            }
            else
            {
                digit = code - 0x30;
                image->set_display_chunk(digit + 0x18);
                s32 digit_width = D_3DF790[digit].unk00;
                float label_scale = self->unk64;
                float left_edge = right_edge - (float)(u32)digit_width * label_scale;
                float spacing = D_3DF790[digit].unk01;
                image->position_x = left_edge;
                spacing *= label_scale;
                right_edge = left_edge - spacing;
                image->start(0);
                image->in_front = 1;
            }

            index++;
            character--;
            image++;
        }

        self->unk3c = 1;
        self->unk69 = 0;
    }
}

struct Battle22F460Object
{
    u8 unk00[0x14];
    Battle22F460Object4* unk14;
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    float unk28;
    Battle22F460Object3* unk2c;
    Battle22F460Object3* unk30;
    s32 unk34;
    u8 unk38[0x3];
    u8 unk3b;
    u8 unk3c[0xC];
    Battle22F460Object3* unk48;
    u8 unk4c[0x4];
    Battle22F460Object2* unk50;
    s32 unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    s8 unk68;
};

struct Battle22F460Object4
{
    u8 unk00[0x40];
    float unk40;
    float unk44;
    u8 unk48[0x7C];
    s32 unkc4;
    u8 unkc8[0x18];
    float unke0;
};

struct Battle22F460Object3
{
    s64 unk00;
    u8 unk08[0x8];
};

struct Battle22F460Object2
{
    u8 unk00[0x30];
    float unk30;
    float unk34;
    u8 unk38[0xC];
    float unk44;
    float unk48;
    float unk4c;
    u8 unk50[0xE];
    s8 unk5e;
    u8 unk5f;
    u8 unk60;
    u8 unk61[0x3];

    /**
     * @brief Set the position.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param z Depth.
     */
    void set_position(float x, float y, float z)
    {
    unk44 = x;
    unk48 = y;
    unk4c = z;
    }

    /**
     * @brief Set both scales.
     * @param scale Scale.
     */
    void set_scale(float scale)
    {
    unk34 = scale;
    unk30 = scale;
    }
};

/**
 * @brief Read the opacity of a container.
 * @param container Container.
 * @return Opacity, 128 for opaque.
 */
static inline float container_alpha(const Battle22F460Object4* container)
{
    return container->unke0;
}

/** @brief Draw the visible glyph images with the opacity of the container. */
void BattleAnimatedWidget::draw()
{
    Battle22F460Object* self = (Battle22F460Object*)this;

    if (self->unk3b == 0)
    {
        s32 drawn = 0;
        Battle22F460Object3* start;
        Battle22F460Object4* owner = self->unk14;
        FieldVec4A origin;
        origin.x = owner->unk40 + self->unk18;
        origin.y = owner->unk44 + self->unk1c;
        Battle22F460Object4* parent = self->unk14;
        s32 depth = parent->unkc4 + self->unk34;
        float scale = self->unk28 * container_alpha(parent) / 128.0f;
        start = self->unk48;
        Battle22F460Object3* cursor = start;
        self->unk30 = start;
        self->unk2c = start;
        cursor++;
        Battle22F460Object2* glyph = self->unk50;

        for (s32 i = 0; i < self->unk54; i++, glyph++)
        {
            if (glyph->unk60 != 0)
            {
                glyph->set_position(self->unk58, self->unk5c, self->unk60);
                glyph->set_scale(self->unk64);
                glyph->unk5e = self->unk68;
                lib_write_animation_quad((LibImageAnimation*)glyph, (u64**)&cursor, (LibVector4*)&origin, depth, scale, 0);
                drawn++;
            }
        }

        start = self->unk30;
        start->unk00 = (u64)(((u32)cursor - (u32)start - 0x10) / 16) | 0x70000000;

        if (drawn > 0)
        {
            self->unk3b = 1;
        }
    }
}

/** @brief Step the animation of every visible image and ask for a redraw when one changed. */
void BattleAnimatedWidget::update_widget()
{
    s32 changed_count = 0;
    LibImageAnimation* image = animations;
    s32 index = 0;

    if (0 < animation_count)
    {
        do
        {
            if (image->in_front != 0 && !!image->step())
            {
                changed_count++;
            }

            index++;
            image++;
        } while (index < animation_count);
    }

    if (changed_count > 0)
    {
        needs_redraw = 1;
    }
}

struct Battle22F720Object3
{
    u8 unk00[0x20];
    u8 unk20[32];
    float unk40;
    float unk44;
    u8 unk48[0x86];
    s8 unkce;
    u8 unkcf[0x11];
    float unke0;
    u8 unke4[0x48];
    s8 unk12c;
    u8 unk12d[0x1B];
    float unk148;
    float unk14c;
    float unk150;
    u8 unk154[0x48];
    s8 unk19c;
    u8 unk19d[0x1B];
    float unk1b8;
    float unk1bc;
    float unk1c0;
    u8 unk1c4[0x10];
    float unk1d4;
    float unk1d8;
    float unk1dc;
    u32 unk1e0;
};

class Battle22F720Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual float func_slot10();
};

/**
 * @brief Let the bonus label hop, flash once, stay for a moment and fade out, then destroy it.
 * @param self Bonus label.
 */
void update_bonus_label(Battle22F720Object3* self)
{
    u32 step = self->unk1e0;

    switch (step)
    {
    case 0:
        self->unk1d4 = 10.0f;
        self->unk1e0++;
        break;
    case 1:
        float drop = self->unk1d4 * static_cast<float>(g_field_runtime->rate);
        func_0044B190(self->unk20, self->unk40, self->unk44 - drop);
        float speed = self->unk1d4 - 2.25f;
        self->unk1d4 = speed;

        if (speed <= 0.0f)
        {
            self->unk1dc = 6.0f;
            self->unk1e0++;
        }

        self->unk1d4 = speed;
        break;
    case 2:
        float landing_time = self->unk1dc - g_field_runtime->rate;

        if (landing_time <= 0.0f)
        {
            self->unk1d8 = 0.0f;
            self->unk1e0++;
        }

        self->unk1dc = landing_time;
        break;
    case 3:
        float angle = self->unk1d8 + 4.5f * static_cast<float>(g_field_runtime->rate);

        if (!(angle < 90.0f))
        {
            self->unk1dc = 4.0f;
            angle = 90.0f;
            self->unk1e0++;
        }

        self->unk1d8 = angle;
        float wave = func_004CC690(3.1415927f * angle / 180.0f);
        float flash_color = 128.0f + 127.0f * wave;
        self->unk148 = flash_color;
        self->unk14c = flash_color;
        self->unk150 = flash_color;
        self->unk12c = 1;
        self->unk1b8 = flash_color;
        self->unk1bc = flash_color;
        self->unk1c0 = flash_color;
        self->unk19c = 1;
        break;
    case 4:
        float hold_time = self->unk1dc - g_field_runtime->rate;

        if (hold_time <= 0.0f)
        {
            self->unk1e0 = step + 1;
        }

        self->unk1dc = hold_time;
        break;
    case 5:
        float opacity = self->unke0;
        opacity -= 8.533334f * ticks_of(g_field_runtime);

        if (opacity <= 0.0f)
        {
            self->unk1e0 = 0;
            ((Battle22F720Object2*)self->unk20)->func_slot10();
        }

        self->unke0 = opacity;
        self->unkce = 1;
        float fade_color = 128.0f + 127.0f * (opacity / 128.0f);
        self->unk148 = fade_color;
        self->unk14c = fade_color;
        self->unk150 = fade_color;
        self->unk12c = 1;
        self->unk1b8 = fade_color;
        self->unk1bc = fade_color;
        self->unk1c0 = fade_color;
        self->unk19c = 1;
        break;
    }
}

struct BattleLabel22F9C0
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
    u8 unk3d[0x3];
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
/** Label that shows a number. */
struct BattleNumber22F9C0
{
    BattleLabel22F9C0 label;
    s32 unk70;
    u8 unk74[0xC];
};

struct Battle22F9C0Object
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x62];
    BattleLabel22F9C0 unkf0;
    BattleNumber22F9C0 unk160;
    s32 unk1e0;
};

/**
 * @brief Allocate the packet and the glyphs of a label.
 * @param label Label.
 * @param count Glyph count.
 * @return False when out of memory.
 */
static inline bool allocate_label(BattleLabel22F9C0* label, s32 count)
{
    if (func_00461860(label->unk40, count * 14 + 2) == 0)
    {
        return false;
    }

    label->unk50 = func_00142F10(func_00100B00(count * 100 + 0x10, 0), (void*)init_glyph_image, 0, 100, count);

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
 * @return False when out of memory.
 */
static inline bool create_label(BattleLabel22F9C0* label, s32 message)
{
    if (!allocate_label(label, D_3DF7A8[message]))
    {
        return false;
    }

    label->unk18 = 0.0f;
    label->unk1c = 0.0f;
    label->unk6c = message;
    label->unk69 = 1;
    return true;
}

/**
 * @brief Set up a label that shows a number.
 * @param counter Label.
 * @param number Number.
 * @param digits Digit count.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return False when out of memory.
 */
static inline bool create_number(BattleNumber22F9C0* counter, s32 number, s32 digits, float x, float y)
{
    if (!allocate_label(&counter->label, digits))
    {
        return false;
    }

    counter->label.unk18 = x;
    counter->label.unk1c = y;
    counter->label.unk6c = number;
    counter->unk70 = digits;
    counter->label.unk69 = 1;
    return true;
}

/**
 * @brief Set up a bonus label of the win page.
 * @param self Bonus label.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param depth Drawing depth.
 * @param number Percentage to show, or 0 for a label without a number.
 * @return True when all parts were created.
 */
bool init_bonus_label(Battle22F9C0Object* self, float x, float y, s32 depth, s32 number)
{
    lib_container_init((LibContainer*)self, 0, x, y, 9, 0.0f, depth);
    self->unk8c = 0x7FFB;

    if (!create_label(&self->unkf0, number == 0 ? 12 : 13))
    {
        return false;
    }

    func_004C6190(self, &self->unkf0);

    if (number > 0)
    {
        if (!create_number(&self->unk160, number, 3, 122.0f, -0.5f))
        {
            return false;
        }

        self->unk160.label.unk64 = 0.8333333f;
        self->unk160.label.unk3c = 1;
        self->unk160.label.unk68 = 3;
        self->unk160.label.unk3c = 1;
        func_004C6190(self, &self->unk160.label);
    }

    self->unk1e0 = 0;
    return true;
}

// TODO: Only matches at optimization level 4, which the original file was probably compiled with.
#pragma push
#pragma optimization_level 4
/** @brief Advance the grow-in animation and request a redraw. */
void BattleResultFrame::update_widget()
{
    if (state == 0)
    {
        return;
    }

    switch (state)
    {
    case 1:
        visible = 1;
        draw_alpha = 0.0f;
        scale_x = 0.0f;
        scale_y = 2.24f;
        speed = 0.1f;
        state++;
        break;
    case 2:
    {
        float alpha = draw_alpha;
        alpha += 6.0f;

        if (!(alpha < 128.0f))
        {
            alpha = 128.0f;
        }

        draw_alpha = alpha;
        float scale = scale_x;
        scale += speed;
        scale_x = scale;

        if (!(scale < 1.0f))
        {
            state++;
        }

        break;
    }
    case 3:
    {
        float velocity = speed;
        velocity += -0.007f;

        if (velocity < -0.007f)
        {
            velocity = -0.007f;
        }

        speed = velocity;
        float scale = scale_x;
        scale += velocity;

        if (scale < 1.0f)
        {
            scale = 1.0f;
        }

        scale_x = scale;
        float stretch = scale_y;
        stretch -= 0.04f;

        if (stretch <= 1.0f)
        {
            stretch = 1.0f;
            state = 0;
        }

        scale_y = stretch;
        break;
    }
    }

    needs_redraw = 1;
}
#pragma pop

// TODO: Only matches at optimization level 4, which the original file was probably compiled with.
#pragma push
#pragma optimization_level 4
/** Screen position of one quad corner. */
struct LibQuadPoint
{
    /** @brief Start at the origin. */
    LibQuadPoint()
    {
    y = 0;
    x = 0;
    }

    s32 x;
    s32 y;
};

/**
 * @brief Read a container's alpha.
 * @param container Container.
 * @return Its alpha.
 */
static inline float lib_quad_container_alpha(const LibContainer* container)
{
    return container->alpha;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Screen x.
 * @param y Screen y.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_quad_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}

/** @brief Write the quad into the drawing packet. */
void BattleResultFrame::draw()
{
    if (!packet_ready)
    {
        LibQuadPoint points[4];
        float left;
        float top;
        float width_scale;
        float height_scale;
        float screen_scale_x;
        float screen_scale_y;
        float screen_offset_x;
        float screen_offset_y;
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        FieldRuntime* runtime = g_field_runtime;
        width_scale = scale_x;
        left = transform.translation.x + rect.x;
        screen_scale_x = runtime->screen_scale_x;
        screen_offset_x = runtime->screen_offset_x;
        top = transform.translation.y + rect.y;
        height_scale = scale_y;
        screen_scale_y = runtime->screen_scale_y;
        screen_offset_y = runtime->screen_offset_y;

        LibQuadPoint* point = points;

        for (s32 i = 0; i < 4; i++)
        {
            point[i].x = (s32)(screen_offset_x + screen_scale_x * (left + corners[i].x * width_scale));
            point[i].y = (s32)(screen_offset_y + screen_scale_y * (top + corners[i].y * height_scale));
        }

        u32 edge = edge_color;
        u32 tint = color;
        s32 depth = container->depth;
        float alpha = (draw_alpha * lib_quad_container_alpha(container)) / 128.0f;
        u64* cursor = reinterpret_cast<u64*>(storage.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000006;
        cursor[2] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor[3] = 0x000000F515151510;
        cursor[4] = 0x24C;
        u64 bright = edge;
        cursor[5] = bright;
        cursor[6] = lib_quad_xyz(points[0].x, points[0].y, depth);
        u64 faint = ((s32)alpha << 24 | tint);
        cursor[7] = faint;
        cursor[8] = lib_quad_xyz(points[1].x, points[1].y, depth);
        cursor[9] = bright;
        cursor[10] = lib_quad_xyz(points[2].x, points[2].y, depth);
        cursor[11] = faint;
        cursor[12] = lib_quad_xyz(points[3].x, points[3].y, depth);
        cursor[13] = 0;
        packet_ready = 1;
    }
}
#pragma pop

struct Battle230080Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x19];
    s8 unk39;
    u8 unk3a[0x5];
    s8 unk3f;
    u8 unk40[16];
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    s32 unk70;
    s32 unk74;
    float unk78;
    float unk7c;
    u8 unk80[0x4];
    s32 unk84;
};

struct Battle230080Object2
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    s16 unk0c;
    s16 unk0e;
};

struct Battle230080Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

/**
 * @brief Set up a colored quad that grows when it appears.
 * @param self Quad.
 * @param corners Corner positions.
 * @param colors Edge color and fill color.
 * @param starts_hidden Nonzero to keep the quad hidden at first.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return Nonzero on success, 0 without memory.
 */
s32 init_growing_quad(Battle230080Object* self, Battle230080Object2* corners, Battle230080Object3* colors, s32 starts_hidden, float x, float y)
{
    self->unk18 = x;
    self->unk1c = y;

    if (lib_allocate_drawing_storage((LibStorageBlock0C*)self->unk40, 0xE) == 0)
    {
        return 0;
    }

    self->unk50 = corners->unk00;
    self->unk54 = corners->unk02;
    self->unk58 = corners->unk04;
    self->unk5c = corners->unk06;
    self->unk60 = corners->unk08;
    self->unk64 = corners->unk0a;
    self->unk68 = corners->unk0c;
    self->unk6c = corners->unk0e;
    self->unk70 = colors->unk00;
    self->unk74 = colors->unk04;
    *(s32*)&self->unk78 = colors->unk08;
    *(s32*)&self->unk7c = colors->unk0c;
    self->unk7c = 1.0f;
    self->unk78 = 1.0f;
    self->unk84 = 0;

    if (starts_hidden != 0)
    {
        self->unk3f = 0;
    }

    self->unk39 = 1;
    return 1;
}
