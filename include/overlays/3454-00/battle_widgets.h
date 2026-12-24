#ifndef SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H

#include "types.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"

/** Widget that steps an array of image animations, with vtable D_15E230 in main data. */
class BattleClass15E230 : public LibWidget
{
public:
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
    u8 unk58[0x18];
};

/** Animated widget with vtable D_15E1D0 in main data. */
class BattleClass15E1D0 : public BattleClass15E230
{
public:
    virtual ~BattleClass15E1D0()
    {
    }

    virtual void update_widget();
};

/** Animated widget with vtable D_15E200 in main data. */
class BattleClass15E200 : public BattleClass15E230
{
public:
    virtual ~BattleClass15E200()
    {
    }

    virtual void update_widget();
};

/** Widget with vtable D_15E320 in main data. */
class BattleClass15E320 : public LibWidget
{
public:
    virtual ~BattleClass15E320()
    {
    }

    virtual void update_widget();

    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[0x3C];
};

/** Panel with vtable D_15D870 in main data. */
class BattleClass15D870 : public LibPanel
{
public:
    virtual ~BattleClass15D870()
    {
    }

    virtual void draw();
};

/** Container of two images, with vtable D_15D7A0 in main data. */
class BattleClass15D7A0 : public LibContainer
{
public:
    virtual ~BattleClass15D7A0();

    virtual void update_state();

    LibImageWidget images[2];
};

/** Container with a moving widget, a panel, a marker and two texts, with vtable D_15DEB0 in main data. */
class BattleClass15DEB0 : public LibContainer
{
public:
    virtual ~BattleClass15DEB0();

    virtual void update_state();

    u8 unkf0[4];
    LibMovingWidget mover;
    BattleClass15D870 panel;
    LibMarker marker;
    LibTextWidget texts[2];
};

/** Container with vtable D_15DF70 in main data. */
class BattleClass15DF70 : public LibContainer
{
public:
    virtual ~BattleClass15DF70();

    virtual void update_state();

    BattleClass15E320 unkf0;
    BattleClass15E1D0 unk178;
    BattleClass15E200 unk1e8;
};

/** Container with vtable D_15E030 in main data. */
class BattleClass15E030 : public LibContainer
{
public:
    virtual ~BattleClass15E030();

    virtual void update_state();

    u8 unkf0[4];
    BattleClass15E320 unkf4;
    BattleClass15E1D0 unk17c;
    LibTextWidget text;
};

/** Container with vtable D_15E0F0 in main data. */
class BattleClass15E0F0 : public LibContainer
{
public:
    virtual ~BattleClass15E0F0();

    virtual void update_state();

    u8 unkf0[4];
    BattleClass15E320 unkf4;
    BattleClass15E1D0 unk17c;
    BattleClass15E200 unk1ec;
};

/** Container with vtable D_15E260 in main data. */
class BattleClass15E260 : public LibContainer
{
public:
    virtual ~BattleClass15E260();

    virtual void update_state();

    BattleClass15E1D0 unkf0;
    BattleClass15E200 unk160;
};

#endif
