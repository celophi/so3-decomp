#ifndef SO3_OVERLAYS_1067_00_TEXT_002F9C90_H
#define SO3_OVERLAYS_1067_00_TEXT_002F9C90_H

#include "types.h"
#include "overlays/1067-00/development_line_target.h"
#ifdef __cplusplus
#include "overlays/1067-00/text_002F3310.h"
#include "overlays/1067-00/text_001DD3C0.h"
#else
#include "overlays/1067-00/text_002F1B20.h"
#endif


/** Partial receiver with an enable byte and five floats at offsets 0x5C-0x74. */
typedef struct FieldFloatState5C
{
    u8 unk00[0x5C];
    u8 enabled;
    u8 unk5D[7];
    float values[5];
} FieldFloatState5C;

#ifdef __cplusplus
/** Status window with an owned transform/display object. */
class FieldClass15BB90 : public FieldListObject
{
public:
    /** @brief Initialize the window and its owned display object. */
    FieldClass15BB90();

    virtual ~FieldClass15BB90();

    /** @brief Release the window resources. */
    virtual void func_001DD7B0();

    /** @brief Update the window state. */
    virtual void update();

    s16 status;
    u8 unk16[6];
    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u8 unk58;
    u8 unk59[2];
    u8 unk5b;
    u8 unk5c;
    u8 display_attached;
    u8 unk5e[2];
    float rotation;
    float values[5];
    u32 unk78;
    u8 unk7c[4];
    LibVector4 unk80;
    LibVector4 unk90;
    LibListObject* display;
    LibListObject* previous_display;
    u8 unka8[8];
    LibTransform member;
    u8 unk2c0[0x10];
};
typedef FieldClass15BB90 FieldStatus14;
#else
/** Partial receiver with a signed halfword at offset 0x14. */
typedef struct FieldStatus14
{
    u8 unk00[0x14];
    s16 status;
} FieldStatus14;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enable the receiver and store five float values.
 * @param object Receiver containing the enable byte and values.
 * @param first First value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 * @param fourth Fourth value to store.
 * @param fifth Fifth value to store.
 */
void func_002FD1B0(FieldFloatState5C* object, float first, float second, float third, float fourth, float fifth);

/**
 * @brief Attach the current auxiliary display to its manager.
 * @param object Status window containing the display.
 */
void field_attach_model_display(FieldStatus14* object);

/**
 * @brief Replace the model preview camera with a copy of the source camera.
 * @param object Status window containing the display.
 * @param attached Camera supplying the view and projection state.
 */
void field_replace_model_camera(FieldStatus14* object, void* attached);

/**
 * @brief Request the keyed status resource while the window is idle.
 * @param object Status window receiving the request.
 * @param key Resource key.
 * @return One after a successful request, or zero otherwise.
 */
s32 field_request_model_resource(FieldStatus14* object, s32 key);

/**
 * @brief Advance cancellation state or clear the receiver's associated object.
 * @param object Receiver with a signed status at offset 0x14 and associated resources.
 */
void field_cancel_model_request(FieldStatus14* object);

/**
 * @brief Return whether the receiver's halfword at offset 0x14 is zero.
 * @param object Receiver containing the halfword.
 * @return Nonzero if the halfword is zero.
 */
s32 func_002FD480(const FieldStatus14* object);

/**
 * @brief Clear pending purchase quantities and totals.
 * @param object Shop transaction to reset.
 */
void shop_clear_purchases(ShopTransaction* object);

/**
 * @brief Read an item code from a shop category.
 * @param object Shop transaction containing the item lists.
 * @param category Item category, including the all-items list.
 * @param index Index within the selected category.
 * @return One-based item code, or zero when either index is out of range.
 */
u16 shop_get_category_item(const ShopTransaction* object, u8 category, u16 index);

/**
 * @brief Sell one item allocation, credit fol and update the inventory counts.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return One when the allocation is removed, or zero for an invalid or inactive allocation.
 */
s32 shop_sell_item(ShopTransaction* transaction, s16 identifier);

/**
 * @brief Complete pending purchases, update stock and deduct the total from fol.
 * @param transaction Shop transaction to complete and reset.
 */
void shop_complete_purchase(ShopTransaction* transaction);

/**
 * @brief Decrease the selected purchase quantity by one.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero for an invalid code or an empty quantity.
 */
s32 shop_decrease_quantity(ShopTransaction* transaction, u32 code);

/**
 * @brief Increase the selected purchase quantity after checking stock, fol and inventory space.
 * @param transaction Shop transaction to update.
 * @param code Item code in the low halfword.
 * @return One on success, or zero when the item cannot be added.
 */
s32 shop_increase_quantity(ShopTransaction* transaction, u32 code);

/**
 * @brief Calculate the sale price of an item instance.
 * @param transaction Shop transaction containing the play time used for pricing.
 * @param identifier One-based allocation identifier.
 * @return Sale price, or zero for an invalid or unsellable instance.
 */
s32 shop_get_sale_price(ShopTransaction* transaction, s16 identifier);

/**
 * @brief Limit purchases by the per-item inventory capacity and finite shop stock.
 * @param transaction Shop transaction; unused by this accessor.
 * @param code One-based item code.
 * @return Purchase limit, or zero when the code is invalid or the inventory is full.
 */
s32 shop_get_buy_limit(ShopTransaction* transaction, u16 code);

/**
 * @brief Calculate an item's purchase price with stock adjustments and the shop discount.
 * @param transaction Shop transaction containing the price adjustments.
 * @param code One-based item code in the low halfword.
 * @return Purchase price from one through 99999999, or zero for an invalid code.
 */
s32 shop_get_buy_price(ShopTransaction* transaction, u32 code);

/**
 * @brief Initialize the shop lists, pending purchases and price adjustments.
 * @param transaction Shop transaction to initialize.
 * @param shop_id One-based shop identifier from one through 42.
 * @param discount_percent Purchase discount, capped at 99 percent.
 * @return One on success, or zero for an invalid shop identifier.
 */
s32 shop_init_transaction(ShopTransaction* transaction, u8 shop_id, u8 discount_percent);

/**
 * @brief Find a target entry by its byte key and return its state.
 * @param object Receiver containing the target entries.
 * @param key Byte key to find.
 * @return The first matching entry state, or zero if no entry matches.
 */
u8 func_002FB510(const FieldStateTargets* object, u8 key);

/**
 * @brief Set every populated target state to two.
 * @param object Receiver containing the target entries.
 */
void func_002FB8A0(FieldStateTargets* object);


/**
 * @brief Test whether an identifier contains a qualifying nonempty entry.
 * @param identifier Signed item identifier.
 * @return One when the predicate holds, otherwise zero.
 */
u8 func_002FBED0(s16 identifier);

/**
 * @brief Test whether an identifier passes the empty-entry predicate.
 * @param identifier Signed item identifier.
 * @return One when the predicate holds, otherwise zero.
 */
u8 func_002FC730(s16 identifier);

/**
 * @brief Test whether an identifier passes the nonempty-entry predicate.
 * @param identifier Signed item identifier.
 * @return One when the predicate holds, otherwise zero.
 */
u8 func_002FC880(s16 identifier);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "main/dma_queue.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/tracks.h"

/** Stop receiver inside FieldClass15BBB0, with vtable D_15BC40 in main data. */
class FieldClass15BC40 : public FieldClass1DD400
{
public:
    /**
     * @brief Flag the stop request.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 requested;
    u8 unk05[3];
};

/** Camera transform that draws through its own packet buffer on VIF1. */
class FieldClass15BBB0 : public LibTransformOwner, public DmaSubmission
{
public:
    FieldClass15BBB0();

    /** @brief Free the buffers and the packet buffer, and clear the context's camera flag. */
    virtual ~FieldClass15BBB0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void destroy();

    virtual void update();

    /** @brief Queue the object's DMA submission. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    FieldClass15BC40 receiver;
    u8 unk9c[0x94];
    u8 chain[0x850];
    u8* unk980[6];
    u8* unk998;
    ResidentPacketBuffer* packet;
    u8 unk9a0[0x20];
    s32 unk9c0;
    u8 unk9c4[6];
    u8 unk9ca;
    u8 unk9cb[5];
    FieldVec4A unk9d0;
    float unk9e0;
    float unk9e4;
    u32 unk9e8;
    char name[0x11];
    u8 unk9fd_0 : 1;
    u8 unk9fd_1_7 : 7;
    u8 unk9fe[2];
};
#endif

#endif
