#ifndef SO3_OVERLAYS_LIB_CODE_WIDGETS_H
#define SO3_OVERLAYS_LIB_CODE_WIDGETS_H

#include "types.h"
#include "main/item_category.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"
#include "clamp.h"
#include "main/system.h"
#include "main/input.h"
#include "overlays/lib/draw_widget.h"

#ifdef __cplusplus
struct LibObject172410;
struct LibObject172440;
#else
typedef struct LibObject172410 LibObject172410;
typedef struct LibObject172440 LibObject172440;
#endif

/** Four-byte factor record of the D_00504AA0 table, indexed by factor ID minus one. */
typedef struct LibRecord504AA0
{
    u32 price : 20;
    u32 unk14 : 5;
    u32 battle_usable : 1;
    u32 unk1a : 2;
    u32 dropped : 1;
    u32 unk1d : 3;
} LibRecord504AA0;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Look up one of the eleven codes at D_00505620 by its one-based position.
 * @param id One-based position, 1 to 11.
 * @return The code, or zero for an invalid position.
 */
s32 func_0040B330(s32 id);

/**
 * @brief Calculate an item type's catalog price: its base price plus the price of each of its factors.
 * @param record Item type's category record.
 * @return The price, at most 99999999.
 */
u32 func_00414130(const ItemCreationCategoryRecord* record);

/**
 * @brief Initialize the item code widget's rectangle and drawing storage.
 * @param object Item code widget.
 * @param x Rectangle origin x.
 * @param y Rectangle origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param code Initial item code.
 * @param variation Code variation.
 * @param flag Drawing state flag.
 * @return One on successful initialization, otherwise zero.
 */
s32 lib_item_code_init_rectangle(LibObject172410* object, float x, float y, float width, float height, u16 code, u8 variation, u8 flag);

/**
 * @brief Initialize the detail code widget's rectangle and drawing storage.
 * @param object Detail code widget.
 * @param code Initial detail code.
 * @param variation Code variation.
 * @param flag Drawing state flag.
 * @param x Rectangle origin x.
 * @param y Rectangle origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on successful initialization, otherwise zero.
 */
s32 lib_detail_code_init_rectangle(LibObject172440* object, u16 code, u8 variation, u8 flag, float x, float y, float width, float height);
#ifdef __cplusplus
}
#endif

/** Code lists that func_0040AFA0 points into its loaded resource. */

/** Code tables that func_0040AFA0 points into its loaded resource. */

extern "C" const LibRecord504AA0 D_00504AA0[];
#ifdef __cplusplus
/** Item code widget with MAIN vtable at 0x172410. */
struct LibObject172410 : public LibDrawWidget
{
    /** @brief Initialize the item code widget and select kind 15. */
    LibObject172410()
    {
        unk38 = 15;
    }

    virtual ~LibObject172410();

    /** @brief Draw the code widget. */
    virtual void draw();

    u16 unkfc;
    u8 unkfe;
    u8 unkff;
};
/** Detail code widget with MAIN vtable at 0x172440. */
struct LibObject172440 : public LibDrawWidget
{
    /** @brief Initialize the detail code widget and select kind 16. */
    LibObject172440()
    {
        unk38 = 16;
    }

    virtual ~LibObject172440();

    /** @brief Draw the code widget. */
    virtual void draw();

    u16 unkfc;
    u8 unkfe;
    u8 unkff;
};
#endif

/**
 * @brief Return the resident game state.
 * @return Game state at D_001B64F8.
 */
static inline LibGameState* lib_game_state()
{
    return reinterpret_cast<LibGameState*>(D_001B64F8);
}

#endif
