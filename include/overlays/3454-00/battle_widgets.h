#ifndef SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H

#include "types.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quad_widget.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/widget_aggregate.h"

/** Widget that steps an array of image animations, with vtable D_15E230 in main data. */
class BattleClass15E230 : public LibWidget
{
public:
    /** @brief Start without animations. */
    BattleClass15E230()
    {
        animations = 0;
    }

    /** @brief Free the animations. */
    virtual ~BattleClass15E230()
    {
        if (animations != 0)
        {
            delete[] animations;
            animations = 0;
        }
    }

    virtual void update_widget();

    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation* animations;
    s32 animation_count;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    s8 unk68;
    u8 unk69;
    s32 unk6c;
};

/** Animated widget with vtable D_15E1D0 in main data. */
class BattleClass15E1D0 : public BattleClass15E230
{
public:
    BattleClass15E1D0()
    {
    }

    virtual ~BattleClass15E1D0()
    {
    }

    virtual void update_widget();
};

/** Animated widget with vtable D_15E200 in main data. */
class BattleClass15E200 : public BattleClass15E230
{
public:
    BattleClass15E200()
    {
    }

    virtual ~BattleClass15E200()
    {
    }

    virtual void update_widget();
};

/** Quad widget that grows in and then settles, with a color for each end and vtable D_15E320 in main data. */
class BattleClass15E320 : public LibWidget
{
public:
    BattleClass15E320()
    {
    }

    virtual ~BattleClass15E320()
    {
    }

    virtual void update_widget();

    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
    LibQuadCorner corners[4];
    u32 edge_color;
    u32 color;
    float scale_x;
    float scale_y;
    float speed;
    s32 state;
};

/** Container of two images, with vtable D_15D7A0 in main data. */
class BattleClass15D7A0 : public LibContainer
{
public:
    BattleClass15D7A0()
    {
    }

    virtual ~BattleClass15D7A0();

    virtual void update_state();

    LibImageWidget images[2];
};

/** Container with a moving widget, a panel, a marker and two texts, with vtable D_15DEB0 in main data. */
class BattleClass15DEB0 : public LibContainer
{
public:
    BattleClass15DEB0()
    {
    }

    virtual ~BattleClass15DEB0();

    virtual void update_state();

    u8 unkf0[4];
    LibMovingWidget mover;
    LibAggregateFrame panel;
    LibMarker marker;
    LibTextWidget texts[2];
    s32 unk480;
    s32 unk484;
    s32 unk488;
    s8 unk48c;
    s8 unk48d;
};

/** Label that grows in, shows its two images and fades out, with vtable D_15DF70 in main data. */
class BattleClass15DF70 : public LibContainer
{
public:
    BattleClass15DF70()
    {
    }

    virtual ~BattleClass15DF70();

    virtual void update_state();

    BattleClass15E320 frame;
    BattleClass15E1D0 unk178;
    BattleClass15E200 unk1e8;
    u8 unk258[4];
    float timer;
    s32 state;
};

/** Container with vtable D_15E030 in main data. */
class BattleClass15E030 : public LibContainer
{
public:
    BattleClass15E030()
    {
    }

    virtual ~BattleClass15E030();

    virtual void update_state();

    u8 unkf0[4];
    BattleClass15E320 unkf4;
    BattleClass15E1D0 unk17c;
    LibTextWidget text;
    s32 unk300;
    float unk304;
    u8 unk308[0x10];
    s8 unk318;
    s8 unk319;
};

/** Container with vtable D_15E0F0 in main data. */
class BattleClass15E0F0 : public LibContainer
{
public:
    BattleClass15E0F0()
    {
    }

    virtual ~BattleClass15E0F0();

    virtual void update_state();

    u8 unkf0[4];
    BattleClass15E320 unkf4;
    BattleClass15E1D0 unk17c;
    BattleClass15E200 unk1ec;
    u8 unk25c[0x10];
    s32 unk26c;
};

/** Container with vtable D_15E260 in main data. */
class BattleClass15E260 : public LibContainer
{
public:
    BattleClass15E260()
    {
    }

    virtual ~BattleClass15E260();

    virtual void update_state();

    BattleClass15E1D0 unkf0;
    BattleClass15E200 unk160;
    u8 unk1d0[0x10];
    s32 unk1e0;
};

/** Aggregate container with vtable D_15D970 in main data. */
class BattleClass15D970 : public LibAggregateContainer
{
public:
    /** @brief Construct the container. */
    inline BattleClass15D970();

    virtual ~BattleClass15D970();

    s32 unk410;
};

struct BattleWindowOwner;

/** Three images of a BattleClass15DB90 entry. */
struct BattleClass15DB90Entry
{
    /** @brief Construct the images. */
    BattleClass15DB90Entry()
    {
        unk12c = unk130 = 0;
    }

    LibImageAnimation image;
    LibImageAnimation image2;
    LibImageAnimation image3;
    s32 unk12c;
    s32 unk130;
    s32 unk134;
    u8 unk138[0x18];
    s32 unk150;
    u8 unk154[0x14];
    s8 unk168;
    s8 unk169;
    s8 unk16a;
    u8 unk16b;
};

/** Transform with six entries of three images, with vtable D_15DB90 in main data. */
class BattleClass15DB90 : public LibCallbackTransform
{
public:
    BattleClass15DB90()
    {
    }

    virtual ~BattleClass15DB90();

    /** @brief Mark the packet active and queue it. */
    virtual void render();

    /**
     * @brief Update the entries, then draw them.
     * @param first Whether to do anything.
     * @param second Whether to update.
     * @param third Whether to draw.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /**
     * @brief Finish the packet.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    LibStorageBlock0C storage;
    u8 unkbc[4];
    BattleClass15DB90Entry entries[6];
    u8 unk948[4];
    float unk94c;
    s32 unk950;
    s32 unk954;
    s32 unk958;
    u8 unk95c[0x44];
};

/** Text with a number behind it and the width of the text. */
struct BattleTextNumber
{
    LibClass178720 text;
    LibNumberWidget number;
    float width;
    s32 unk218;
};

/** Text with one word behind it. */
struct BattleTextEntry
{
    LibTextWidget text;
    s32 unk114;
};

/** Text of type LibClass178720 with its width behind it. */
struct BattleText178720Entry
{
    LibClass178720 text;
    float width;
};

/** Item name with its width behind it. */
struct BattleItemCodeEntry
{
    LibItemCodeWidget code;
    float width;
};

/** Container with eight texts and numbers, with vtable D_15DD10 in main data. */
class BattleClass15DD10 : public BattleClass15D970
{
public:
    virtual ~BattleClass15DD10();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    BattleWindowOwner* unk420;
    BattleTextNumber unk424[8];
    LibSelectionBox unk1504;
    LibImageWidget unk1558;
    LibImageWidget unk1624[2];
    u8 unk17bc[0x10];
    s8 unk17cc;
    s8 unk17cd;
};

/** Container with two panels of seven texts each, with vtable D_15DDF0 in main data. */
class BattleClass15DDF0 : public LibContainer
{
public:
    virtual ~BattleClass15DDF0();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    BattleWindowOwner* unkf0;
    BattleTextEntry unkf4[7];
    LibAggregateFrame unk89c;
    LibImageWidget unk92c;
    LibImageWidget unk9f8[2];
    LibMovingWidget unkb90;
    LibMarker unkc0c;
    BattleTextEntry unkc64[7];
    LibAggregateFrame unk140c;
    LibSelectionBox unk149c;
    LibMovingWidget unk14f0;
    LibMarker unk156c;
    u8 unk15c4[0x3C];
};

/** Container with two groups of four texts, with vtable D_15E350 in main data. */
class BattleClass15E350 : public BattleClass15D970
{
public:
    virtual ~BattleClass15E350();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    BattleWindowOwner* unk420;
    LibTextWidget unk424[4];
    BattleText178720Entry unk874[4];
    LibImageWidget unkcd4;
    u8 unkda0[0x10];
};

/** Container with eleven item names, with vtable D_15DAB0 in main data. */
class BattleClass15DAB0 : public BattleClass15D970
{
public:
    virtual ~BattleClass15DAB0();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    BattleWindowOwner* unk420;
    BattleItemCodeEntry unk424[11];
    LibImageWidget unkf50;
    u8 unk101c[9];
    s8 unk1025;
    u8 unk1026[0xA];
};

/** Frame drawn behind the factor tooltip, with vtable D_15DC20 in main data. */
class BattleClass15DC20 : public LibWidget
{
public:
    virtual ~BattleClass15DC20();

    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
};

/** Tooltip that lists up to eight factor texts in a frame. */
class BattleFactorTooltip : public LibContainer
{
public:
    virtual ~BattleFactorTooltip();

    /** @brief Update the tooltip text animation. */
    virtual void update_state();

    BattleWindowOwner* unkf0;
    BattleClass15DC20 frame;
    LibTextWidget factor_texts[8];
    float position_x;
    float position_y;
    float position_z;
    u16 factor_ids[8];
    u8 state;
};

/** Battle object that owns six windows and names the text resource they read. */
struct BattleWindowOwner
{
    u8 unk00[0x1334];
    void* unk1334;
    BattleClass15DB90* unk1338;
    BattleClass15DD10* unk133c;
    BattleClass15DDF0* unk1340;
    BattleClass15E350* unk1344;
    BattleClass15DAB0* unk1348;
    BattleFactorTooltip* factor_tooltip;
    u8 unk1350[8];
    s32 unk1358;
    s32 unk135c;
    s32 unk1360;
    s32 unk1364;
    u8 unk1368[0x10];
    s32 unk1378;
    u8 unk137c[0x1C];
    s8 unk1398;
    s8 unk1399;
    s8 unk139a;
    u8 unk139b[6];
    s8 unk13a1;
};

/**
 * @brief Allocate and construct a widget.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* allocate_widget()
{
    return new (0) T;
}

/**
 * @brief Create a widget.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* construct_widget()
{
    return allocate_widget<T>();
}

/**
 * @brief Create a widget.
 * @return The widget, or null when out of memory.
 */
// TODO: the callers only match with the new three calls deep; I haven't worked out what the original did.
template<class T> inline T* create_widget()
{
    return construct_widget<T>();
}

#endif
