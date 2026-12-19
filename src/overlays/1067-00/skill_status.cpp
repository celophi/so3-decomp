#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/clip_region.h"
#include "include_asm.h"
#include "overlays/1067-00/skill_status.h"
#include "main/resident_data.h"
#include "main/heap.h"
#include "overlays/lib/tooltip_frame.h"

/** SkillStatusAttachment's text widget seen through its text and packet fields. */
struct SkillStatusTextView
{
    /** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
    void build_text_packet();

    u8 pad[0x3B];
    u8 unk3b;
    u8 pad3c[0x34];
    s32 unk70;
    u8 pad74[0x44];
    s32 unkB8;
    u8 padBC[0x44];
    s32 unk100;
};

void func_462320(SkillStatusTextView* state, s32, s32);

/** SkillStatusAttachment seen through its container alpha and fade state. */
struct SkillStatusFadeView
{
    /** @brief While fading in, raise the alpha to opaque over one second. */
    void step_fade_in();

    u8 pad00[0xCE];
    u8 alpha_changed;
    u8 padCF[0x11];
    float alpha;
    u8 padE4[0x174];
    u16 fade_state;
};

/** Partial LibWidget panel with vtable D_159FE0 in main data. */
class SkillStatusPanel : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~SkillStatusPanel()
    {
    }

    /** @brief Draw the panel rectangle with a two-pixel border, building the packet once. */
    virtual void draw();

    LibStorageBlock0C unk40;
};

/** Partial LibTextWidget text widget with vtable D_15A010 in main data. */
class SkillStatusText : public LibTextWidget
{
public:
    /** @brief Destroy the object. */
    virtual ~SkillStatusText()
    {
    }
};

/** Fading container with an embedded panel and text widget, with vtable D_159F20 in main data. */
class SkillStatusAttachment : public LibContainer
{
public:
    /** @brief Release the embedded widgets and container. */
    virtual ~SkillStatusAttachment();

    /**
     * @brief Allocate drawing storage and attach the embedded widgets.
     * @return One on success, or zero on failure.
     */
    u8 initialize();

    u32 resource_source;
    SkillStatusPanel panel;
    u8 unk140[4];
    SkillStatusText text;
    u16 fade_state;
};

static const float OPAQUE_ALPHA = 128.0f;

enum SkillStatusFade
{
    SKILL_STATUS_STILL = 0,
    SKILL_STATUS_FADING_IN = 1
};

/** @brief Release the embedded widgets and container. */
SkillStatusAttachment::~SkillStatusAttachment()
{
}

void SkillStatusFadeView::step_fade_in()
{
    if (fade_state == SKILL_STATUS_FADING_IN)
    {
        alpha += OPAQUE_ALPHA * g_field_runtime->rate;

        if (alpha >= OPAQUE_ALPHA)
        {
            alpha = OPAQUE_ALPHA;
            fade_state = SKILL_STATUS_STILL;
        }

        alpha_changed = 1;
    }
}

/**
 * @brief Allocate the panel's drawing storage and mark it ready.
 * @param panel Panel to set up.
 * @return Whether the storage was allocated.
 */
static inline bool skill_status_panel_init(SkillStatusPanel* panel)
{
    u8 allocated = lib_allocate_drawing_storage(&panel->unk40, 0x12);

    if (!allocated)
    {
        return false;
    }

    panel->unk39 = 1;
    return true;
}

/**
 * @brief Set the text widget up to lay its records out in the scratchpad.
 * @param text Text widget to set up.
 * @return Whether the storage was allocated.
 */
static inline bool skill_status_text_init(LibTextWidget* text)
{
    lib_text_init_rectangle(text, 0.0f, 0.0f, 0.0f, 0.0f);

    if (!text->allocate_storage(0, 0x80, 0, 0))
    {
        return false;
    }

    text->resource_slot = 0;
    text->unk100 = 0;
    text->unk70 = reinterpret_cast<u8*>(0x70000000);
    text->unk39 = 1;
    return true;
}

/**
 * @brief Allocate drawing storage and attach the embedded widgets.
 * @return One on success, or zero on failure.
 */
u8 SkillStatusAttachment::initialize()
{
    lib_container_init(this, 5, 0.0f, 0.0f, 0, 0.0f, 0);
    type_id = 0x6005;

    if (!skill_status_panel_init(&panel))
    {
        return 0;
    }

    lib_container_attach_widget(this, &panel);

    if (!skill_status_text_init(&text))
    {
        return 0;
    }

    text.set_position(6.0f, 6.0f);
    text.set_tint(0);
    text.set_scale(0.9f, 0.9f);
    text.set_glyph_spacing(-1.0f);
    lib_container_attach_widget(this, &text);
    fade_state = SKILL_STATUS_STILL;
    unkab = 0;
    return 1;
}

/** @brief Build the packet once: a background inset by two pixels, then a two-pixel border on each side. */
void SkillStatusPanel::draw()
{
    if (!unk3b)
    {
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        float alpha = (draw_alpha * lib_container_alpha(owner)) / 128.0f;
        float left = transform.translation.x + unk18.unk00;
        float top = transform.translation.y + unk18.unk04;
        s32 depth = transform.unka4;
        FieldRuntime* runtime = g_field_runtime;
        float scale_x = runtime->screen_scale_x;
        float offset_x = runtime->screen_offset_x;
        float scale_y = runtime->screen_scale_y;
        float offset_y = runtime->screen_offset_y;
        float right = left + unk18.unk08;
        float bottom = top + unk18.unk0c;
        u64 color = (u32)alpha << 24;
        u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000008;
        cursor[2] = GIF_TAG_NREG(14) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor[3] = 0x00F5555555515510;
        cursor[4] = 0x246;
        cursor[5] = color | 0xA0D0D0;
        s32 inner_top = (s32)(offset_y + (2.0f + top) * scale_y);
        s32 outer_top = (s32)(offset_y + top * scale_y);
        s32 inner_left = (s32)(offset_x + (2.0f + left) * scale_x);
        s32 outer_left = (s32)(offset_x + left * scale_x);
        s32 inner_bottom = (s32)(offset_y + scale_y * (bottom - 2.0f));
        s32 outer_bottom = (s32)(offset_y + scale_y * bottom);
        s32 inner_right = (s32)(offset_x + scale_x * (right - 2.0f));
        s32 outer_right = (s32)(offset_x + scale_x * right);
        cursor[6] = lib_frame_xyz(inner_left, inner_top, depth);
        cursor[7] = lib_frame_xyz(inner_right, inner_bottom, depth);
        cursor[8] = color | 0x80808;
        cursor[9] = lib_frame_xyz(outer_left, outer_top, depth);
        cursor[10] = lib_frame_xyz(outer_right, inner_top, depth);
        cursor[11] = lib_frame_xyz(outer_left, inner_top, depth);
        cursor[12] = lib_frame_xyz(inner_left, inner_bottom, depth);
        cursor[13] = lib_frame_xyz(inner_right, inner_top, depth);
        cursor[14] = lib_frame_xyz(outer_right, inner_bottom, depth);
        cursor[15] = lib_frame_xyz(outer_left, inner_bottom, depth);
        cursor[16] = lib_frame_xyz(outer_right, outer_bottom, depth);
        cursor[17] = 0;
        unk3b = 1;
    }
}

void SkillStatusTextView::build_text_packet()
{
    if (unk100 == 0)
    {
        unk3b = 0;
        return;
    }

    if (unk3b == 0)
    {
        resident_heap_do_nothing();
        reinterpret_cast<LibTextWidget*>(this)->func_004C74E0();
        func_462320(this, unk70, unkB8);
        unk3b = 1;
    }
}
