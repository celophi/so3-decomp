#ifndef SO3_OVERLAYS_1067_00_TEXT_002F9C90_H
#define SO3_OVERLAYS_1067_00_TEXT_002F9C90_H

#include "types.h"
#include "overlays/1067-00/development_line_target.h"
#include "sdk/main/libdma_0012B2C8.h"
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
class FieldClass1525F0;
class FieldClass15BBB0;
class LibAnimation;
class LibScene;
class LibTransformOwner;
struct FieldClass15BBB0Marker;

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
    u8 unk16;
    u8 unk17;
    u8 unk18[4];
    u32 unk1c;
    u32 unk20;
    u8* unk24;
    u8* unk28;
    u8* unk2c[4];
    LibScene* unk3c;
    LibScene* unk40;
    LibAnimation* unk44[4];
    LibTransformOwner* unk54;
    u8 unk58;
    s8 unk59;
    s8 unk5a;
    u8 unk5b;
    u8 unk5c;
    u8 display_attached;
    u8 unk5e[2];
    float rotation;
    float values[5];
    float unk78;
    u8 unk7c[4];
    LibVector4 unk80;
    LibVector4 unk90;
    LibListObject* display;
    LibListObject* previous_display;
    u8 unka8[8];
    LibTransform member;
    u8 unk2c0;
    u8 unk2c1[3];
    float unk2c4;
    u8 unk2c8[8];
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
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void func_002FD2E0(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height);

/**
 * @brief Advance the window's model animation; at the end of a loop switch to a random animation set.
 * @param object Model window.
 */
void func_002FD490(FieldStatus14* object);

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param object Model window.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
float func_002FD640(FieldStatus14* object, s32 index, float blend);

/**
 * @brief Release the window's animations, resource buffers, model objects and allocations.
 * @param object Model window.
 */
void func_002FD800(FieldStatus14* object);

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param object Model window receiving the resources.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 func_002FDA70(FieldStatus14* object, s32 first_key, s32 second_key);

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @param object Model window whose resources finished loading.
 * @return One on success, or zero when an object couldn't be created.
 */
s32 func_002FDCD0(FieldStatus14* object);

/**
 * @brief Decode the next block of the window's loaded model resources.
 * @param object Model window whose resources are being decoded.
 */
void func_002FE020(FieldStatus14* object);

#ifdef __cplusplus
/**
 * @brief Advance a marker's timer: count an expiring marker down, swing a pulsing one between 15 and 30, or fade a
 * plain one in up to 30.
 * @param marker Marker to advance.
 */
void func_002FE8C0(FieldClass15BBB0Marker* marker);

/**
 * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
 * @param object Field camera overlay whose packet to extend.
 */
void func_002FEC10(FieldClass15BBB0* object);
#endif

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
 * @brief Create the target's finished items, then release the targets.
 * @param object Category-one development target.
 */
void func_002FAE20(FieldClass15BB30* object);

/**
 * @brief Advance the category-one development target by one step.
 * @param object Category-one development target.
 * @return One when the step produced an item, otherwise zero.
 */
s32 func_002FAEB0(FieldClass15BB30* object);

/**
 * @brief Set up the new-item development target: draw candidate item types from the inventors' recipe lists.
 * @param object New-item development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @return One on success, or zero for an invalid argument or when no recipe applies.
 */
u8 func_002FAF50(FieldClass15BB30* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Clear the state of every populated target that is not in state three.
 * @param object Receiver containing the target entries.
 */
void func_002FB560(FieldStateTargets* object);

/**
 * @brief Finish every target that is not in state three, crediting each target's amount on success.
 * @param object Receiver containing the target entries.
 * @param succeeded Whether the step succeeded.
 */
void func_002FB5B0(FieldStateTargets* object, bool succeeded);

/**
 * @brief Randomly reduce the targets' remaining amount at 0x68 by up to a fifth of the per-target amount at 0x6C.
 * @param object Receiver containing the target entries.
 */
void func_002FB650(FieldStateTargets* object);

/**
 * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
 * @param object Receiver containing the cost.
 * @return True when the cost was paid.
 */
bool func_002FB6F0(ItemCreationTargetPrefix* object);

/**
 * @brief Clear every populated target's byte at 0xA, then run the game state update.
 * @param object Receiver containing the target entries.
 */
void func_002FB840(FieldStateTargets* object);

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param object Receiver containing the targets' totals.
 * @param value Value to store.
 */
void func_002FB8E0(FieldStateTargets* object, u32 value);

/**
 * @brief Total the active targets' amounts and store them in the receiver's totals.
 * @param object Receiver containing the target entries.
 */
void func_002FB9B0(FieldStateTargets* object);

/**
 * @brief Reset the targets and set them up for a workshop line and up to three inventors.
 * @param object Targets to set up.
 * @param kind Development kind.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill from one through nine, or zero.
 * @return One on success, or zero for an invalid argument.
 */
u8 func_002FBA90(ItemCreationTargetPrefix* object, u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

/**
 * @brief Set up the refinement development target for an item instance.
 * @param object Refinement development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @param identifier One-based allocation identifier of the item to refine.
 * @return One on success, or zero for an invalid argument or an item without a qualifying factor.
 */
u8 func_002FC310(FieldClass15BB50* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier);

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 * @param object Refinement development target.
 */
void func_002FBFE0(FieldClass15BB50* object);

/**
 * @brief Advance the refinement development target by one step.
 * @param object Refinement development target.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
s32 func_002FC120(FieldClass15BB50* object);

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 * @param object Upgrade development target.
 */
void func_002FC9F0(FieldClass15BB70* object);

/**
 * @brief Set up the combination development target for a base item and a material item.
 * @param object Combination development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param base One-based allocation identifier of the item that receives factors.
 * @param material One-based allocation identifier of the item whose factors are transferred.
 * @return One on success, or zero for an invalid argument or items without usable factors.
 */
u8 func_002FCC50(FieldClass15BB70* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material);

/**
 * @brief Advance the upgrade development target by one step.
 * @param object Upgrade development target.
 * @return One for a completed step, two once every step or factor slot is used.
 */
s32 func_002FCB40(FieldClass15BB70* object);


/**
 * @brief Test whether an item instance has a factor whose record has a nonzero five-bit field at bit 20.
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FBED0(s16 identifier);

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC730(s16 identifier);

/**
 * @brief Test whether an item instance that is a synthesis material has a factor.
 * @param identifier One-based allocation identifier.
 * @return One when it has a factor, otherwise zero (also for an invalid or free instance).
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
    /** @brief Start with no stop request. */
    FieldClass15BC40()
    {
        requested = 0;
    }

    /**
     * @brief Flag the stop request.
     * @param argument Unused.
     */
    virtual void func_001DDB30(void* argument);

    u8 requested;
    u8 unk05[3];
};

/** Timed screen marker drawn by the field camera overlay, keyed by a kind byte. */
struct FieldClass15BBB0Marker
{
    /** @brief Start as a free slot. */
    FieldClass15BBB0Marker()
    {
        kind = -1;
        timer = 0.0f;
        pulsing = 0;
        fading = 0;
        expiring = 0;
    }

    s8 kind;
    u8 unk01[3];
    s32 x;
    s32 y;
    float timer;
    u8 pulsing : 1;
    u8 fading : 1;
    u8 expiring : 1;
    u8 unk10_3 : 5;
    u8 unk11[3];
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
    FieldClass15BBB0Marker markers[4];
    u8 unkec[0x44];
    u8 chain[0x840];
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u8* unk980[6];
    u32 unk998;
    FieldClass1525F0* packet;
    void* packet_start;
    DmaSourceTag* chain_cursor;
    u32* vif_flush;
    u8 unk9ac[4];
    u32* vif_direct;
    u32 texture;
    float unk9b8;
    float unk9bc;
    s32 unk9c0;
    s32 unk9c4;
    s8 unk9c8;
    s8 unk9c9;
    s8 unk9ca;
    u8 unk9cb[5];
    FieldVec4A unk9d0;
    float unk9e0;
    float unk9e4;
    u32 unk9e8;
    char name[0x11];
    u8 unk9fd_0 : 1;
    u8 unk9fd_1 : 1;
    u8 unk9fd_2 : 1;
    u8 unk9fd_3_7 : 5;
    u8 unk9fe[2];
};
#endif

#endif
