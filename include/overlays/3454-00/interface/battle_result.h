#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_RESULT_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_RESULT_H

#include "types.h"
#include "overlays/lib/clip_region.h"

struct Battle22CC10Object12;
struct Battle22DAB0Object2;
struct Battle22DBE0Object7;
struct Battle22E040Object16;
struct Battle22E810Object7;
struct Battle22E9E0Object2;
struct Battle22EB00Object3;
struct Battle22ECB0Object;
struct Battle22F120Object;
struct Battle22F190Object;
class LibMessageWindow;

/** Result window after a battle, with vtable D_15E1B0 in main data. */
class BattleResultWindow : public LibListObject
{
public:
    virtual ~BattleResultWindow();

    /** Report the list kind of the result window. */
    virtual s32 get_default_list_kind();

    /** Read the pad, run the page that is shown, open or close the requested windows and play the queued sound. */
    virtual void update();

    u8 unk14[0x140];
    s32 unk154;
    s32 unk158;
    u8 unk15c[0x4];
    s32 unk160;
    s32 unk164;
    s32 unk168;
    u8 unk16c[0x8];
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
 * @brief Run the page of the new trophies: show up to six rows, scroll through the rest, then offer to save them on the memory card.
 * @param self Result window.
 */
void update_trophy_page(Battle22CC10Object12* self);

s32 create_trophy_row(Battle22DAB0Object2* self, s32 row, s32 trophy_index);

/**
 * @brief Run the page of the level-ups: show the number of levels gained, the two totals and the skills that were learned.
 * @param self Result window.
 */
void update_level_up_page(Battle22DBE0Object7* self);

/**
 * @brief Run the page of the rewards: show the money and the experience, the obtained items, and a label for every bonus that applied.
 * @param self Result window.
 */
void update_win_page(Battle22E040Object16* self);

/**
 * @brief Close the message, yes/no and slot windows that are open, and open the requested ones once they are gone.
 * @param self Result window.
 */
void update_result_dialogs(Battle22E810Object7* self);

/**
 * @brief Open the window that asks for a memory card slot.
 * @param self Result window.
 * @return The window, or 0 when it could not be created.
 */
s32 create_card_slot_window(Battle22E9E0Object2* self);

/**
 * @brief Open the window with the choices Yes and No.
 * @param self Result window.
 * @return The window, or 0 when it could not be created.
 */
s32 create_yes_no_window(Battle22EB00Object3* self);

/**
 * @brief Open a message window sized to fit one text and queue it for display.
 * @param self Object with the text resource and the display depth.
 * @param message Index of the text.
 * @return The window, or null when it could not be set up.
 */
LibMessageWindow* open_result_message(Battle22ECB0Object* self, s32 message);

/**
 * @brief Let the title, the totals and all rows of the page leave the screen.
 * @param window Result window.
 */
void close_result_page(Battle22F120Object* window);

/**
 * @brief Forget the widgets of the page and reset its counters.
 * @param window Result window.
 */
void clear_result_page(Battle22F190Object* window);

#endif
