#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/widget_aggregate.h"
#include "main/resident_data.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/movie_player.h"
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
#include "overlays/lib/memory_card.h"
#include "overlays/lib/character_record.h"
#include "main/system.h"
#include "main/input.h"

/** Opaque 0x50-byte runtime resource slot. */
typedef struct LibCodeResourceSlot
{
    u8 bytes[0x50];
} LibCodeResourceSlot;
/** Partial sixteen-slot runtime table and code-resource selectors. */
typedef struct LibRuntimeCodeResources
{
    u8 pad00[0x14];
    LibCodeResourceSlot slots[16];
    s32 item_slot;
    u8 pad518[4];
    s32 factor_slot;
} LibRuntimeCodeResources;
/** Partial code-widget state and inherited initialization flag. */
typedef struct LibCodeWidgetState
{
    u8 pad00[0x39];
    u8 initialized;
    u8 pad3a[0x32];
    LibCodeResourceSlot* source;
    u8 pad70[0x88];
    u8 flag;
    u8 padf9[3];
    u16 code;
    u8 variation;
} LibCodeWidgetState;
s32 func_0040B330(s32 id);

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the indicator. */
inline LibListIndicator::~LibListIndicator()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: the list's destructor inlines LibClass172320's but calls LibClass1723F0's, and LibClass172320's own copy
// inlines LibClass1723F0's but calls the widgets', so I've scoped the inline depth to one around these two.
#pragma push
#pragma inline_depth(1)

/** @brief Destroy the aggregate and the container. */
inline LibClass172320::~LibClass172320()
{
}
#pragma pop

/** @brief Destroy the widget. */
LibObject172410::~LibObject172410()
{
}

void LibWidget::func_00413D20()
{
}

// TODO: Declared here with a u8 variant: the definition in text_0045AD10 only matches with an s32 one, and this
// caller only matches loading the ID before the variant.
extern "C" void func_00463DD0(LibDrawWidget* widget, u16 id, u8 variant);

/**
 * @brief Lay the item code widget's text out off screen and measure it.
 * @param object Item code widget to measure.
 * @return Extent of the laid-out text.
 */
extern "C" LibTextExtent* func_00413D30(LibObject172410* object)
{
    LibDrawRecord records[0x40];
    object->begin_layout(records, 0.0f);
    func_00463DD0(object, object->unkfc, object->unkfe);
    object->func_004637A0(records, object->record_count);
    object->align_records_vertically(records, object->record_count);
    return &object->extent;
}

/**
 * @brief Lay the item code out in the scratchpad and draw it, once; when fitting is on, a code wider or taller than the
 *        widget is laid out again at a smaller scale, and the scale is put back after drawing.
 */
void LibObject172410::draw()
{
    if (unkfc == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(0x70000000);
        float scale_x = draw_scale;
        float scale_y = draw_scale_y;
        begin_layout(records, 0.0f);
        func_00463DD0(this, unkfc, unkfe);
        func_004637A0(records, record_count);
        align_records_vertically(records, record_count);

        if (unkfa)
        {
            bool fitted = false;
            LibUiRect16* box = &unk18;
            LibTextExtent* size = &extent;

            if (!(size->width <= box->unk08))
            {
                draw_scale = scale_x * (box->unk08 / size->width);
                fitted = true;
            }

            if (!(size->height <= box->unk0c))
            {
                draw_scale_y = scale_y * (box->unk0c / size->height);
                fitted = true;
            }

            if (fitted)
            {
                begin_layout(records, 0.0f);
                func_00463DD0(this, unkfc, unkfe);
                func_004637A0(records, record_count);
                align_records_vertically(records, record_count);
            }
        }

        draw_records(records, record_count);
        draw_scale = scale_x;
        draw_scale_y = scale_y;
        unk3b = 1;
    }
}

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
s32 lib_item_code_init_rectangle(LibObject172410* object, float x, float y, float width, float height, u16 code, u8 variation, u8 flag)
{
    LibCodeWidgetState* state = (LibCodeWidgetState*)object;
    LibRuntimeCodeResources* resources;
    state->flag = flag;
    object->set_rectangle(x, y, width, height);
    resources = (LibRuntimeCodeResources*)g_field_runtime;
    state->source = &resources->slots[resources->item_slot];

    if (!object->allocate_storage(0, 64, 0, 0))
    {
        return 0;
    }

    state->code = code;
    state->variation = variation;
    state->initialized = 1;
    return 1;
}

/**
 * @brief Collect the codes of the game state bitsets an item type is marked in, one bit per code.
 * @param record Item type's category record.
 * @param mask Receives the 64-bit code mask as two words.
 */
extern "C" void func_00414010(const ItemCreationCategoryRecord* record, u32* mask)
{
    u32 codes[2];
    LibGameStateBitset* bitset;
    s32 i;
    u32* low;
    u32* high;

    // TODO: The target keeps both word addresses in registers across the loop; these pointers are how I got that.
    low = &codes[0];
    high = &codes[1];
    *high = 0;
    *low = 0;
    bitset = lib_game_state()->bitsets;

    for (i = 0; i < LIB_GAME_STATE_BITSET_COUNT; i++)
    {
        u16 item_type = record->catalog_index + 1;
        s32 index = item_type - 1;

        if ((u8)(bitset->bits[index / 8] & (1 << (index & 7))))
        {
            s32 code = func_0040B330(i + 1);

            if (code)
            {
                s32 bit = code - 1;
                codes[bit / 32] |= 1 << (bit & 31);
            }
        }

        bitset++;
    }

    mask[0] = *low;
    mask[1] = *high;
}

/**
 * @brief Read one of an item definition's eight factor IDs.
 * @param definition Item definition.
 * @param index Factor slot, 0 through 7.
 * @return Factor ID, or zero for an empty slot.
 */
static inline u16 definition_factor(const ItemCreationCategoryDefinition* definition, s32 index)
{
    u16 factor;

    switch (index)
    {
    case 0:
        factor = definition->initial_factor;
        break;
    case 1:
        factor = definition->factor1;
        break;
    case 2:
        factor = definition->factor2;
        break;
    case 3:
        factor = definition->factor3;
        break;
    case 4:
        factor = definition->factor4;
        break;
    case 5:
        factor = definition->factor5;
        break;
    case 6:
        factor = definition->factor6;
        break;
    case 7:
        factor = definition->final_factor;
        break;
    }

    return factor;
}

/**
 * @brief Calculate an item type's catalog price: its base price plus the price of each of its factors.
 * @param record Item type's category record.
 * @return The price, at most 99999999.
 */
u32 func_00414130(const ItemCreationCategoryRecord* record)
{
    const ItemCreationCategoryDefinition* definition = &D_001B64F0[record->catalog_index];
    u32 price = definition->base_price;

    for (s32 i = 0; i < 8; i++)
    {
        u16 factor = definition_factor(definition, i);

        if (factor)
        {
            price += D_00504AA0[factor - 1].price;
        }
    }

    if (price > 99999999)
    {
        price = 99999999;
    }

    return price;
}

/** @brief Destroy the widget. */
LibObject172440::~LibObject172440()
{
}

/**
 * @brief Lay out the text for a 16-bit ID glyph by glyph.
 * @param widget Widget to lay out into.
 * @param id ID passed to the code lookup.
 * @param variant Second lookup argument.
 */
extern "C" void func_00463C00(LibDrawWidget* widget, s32 id, u8 variant);

/** @brief Lay the detail code out in the scratchpad and draw it, once. */
void LibObject172440::draw()
{
    if (unkfc == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(0x70000000);
        begin_layout(records, 0.0f);
        func_00463C00(this, unkfc, unkfe);
        func_004637A0(records, record_count);
        align_records_vertically(records, record_count);
        draw_records(records, record_count);
        unk3b = 1;
    }
}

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
s32 lib_detail_code_init_rectangle(LibObject172440* object, u16 code, u8 variation, u8 flag, float x, float y, float width, float height)
{
    LibCodeWidgetState* state = (LibCodeWidgetState*)object;
    LibRuntimeCodeResources* resources;
    state->flag = flag;
    object->set_rectangle(x, y, width, height);
    resources = (LibRuntimeCodeResources*)g_field_runtime;
    state->source = &resources->slots[resources->factor_slot];

    if (!object->allocate_storage(0, 128, 0, 0))
    {
        return 0;
    }

    state->code = code;
    state->variation = variation;
    state->initialized = 1;
    return 1;
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibClass172320, LibClass1723F0) only match at depth one.
#pragma inline_depth(1)
