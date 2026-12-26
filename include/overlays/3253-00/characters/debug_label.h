#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_DEBUG_LABEL_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_DEBUG_LABEL_H

#include "types.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/characters/debug_reports.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/render_channels.h"

extern u32 D_1B66C0;
extern const char D_3E08C0[];
extern const char D_3E15D8[];
extern const char D_3E1C58[];

/**
 * @brief Start without a font.
 * @param quadwords Size of the text packet in quadwords.
 */
inline LibScreenText::LibScreenText(s32 quadwords) : shared_font(0), font_image(0), packet(new (38, D_3E08C0) LibPacketBuffer(quadwords))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/** Text of the debug build that is drawn with a printer of its own, with vtable D_157360 in main data. */
class ResidentDebugLabel : public LibListObject
{
public:
    /** @brief Create the printer and start with half transparent white. */
    ResidentDebugLabel()
    {
        followed = 0;
        color = 0x80FFFFFF;
        printer = new (143, D_3E1C58) LibScreenText(0x100);

        if (printer != 0)
        {
            printer->depth = D_1B66C0;
            printer->unk18 = 1;
        }
    }

    /** @brief Delete the printer. */
    virtual ~ResidentDebugLabel()
    {
        delete printer;
    }

    /** @brief Draw the text. */
    virtual void update();

    char text[0x80];
    void* followed;
    LibScreenText* printer;
    u32 color;
};

/** Line of the debug build that a list draws; its code is in Lib. */
class LibDebugLine : public LibListObject
{
public:
    LibDebugLine();

    /**
     * @brief Move the first end.
     * @param start New place.
     * @return The new place.
     */
    FieldVec4A set_start(const FieldVec4A& start)
    {
        return this->start = start;
    }

    /**
     * @brief Move the second end.
     * @param end New place.
     * @return The new place.
     */
    FieldVec4A set_end(const FieldVec4A& end)
    {
        return this->end = end;
    }

    /**
     * @brief Place the line.
     * @param start First end.
     * @param end Second end.
     * @param unk50 Not known; 0 in every call.
     */
    void set_points(const FieldVec4A& start, const FieldVec4A& end, s32 unk50)
    {
        set_start(start);
        set_end(end);
        this->unk50 = unk50;
    }

    s32 unk14;
    s32 unk18;
    u8 pad1c[0x14];
    FieldVec4A start;
    FieldVec4A end;
    s32 unk50;
};

/** Debug label of the battle, with vtable D_15AC50 in main data. */
class BattleDebugLabel : public ResidentDebugLabel
{
public:
    BattleDebugLabel();

    virtual ~BattleDebugLabel()
    {
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind()
    {
        return 14;
    }

    virtual void update();
};

#endif
