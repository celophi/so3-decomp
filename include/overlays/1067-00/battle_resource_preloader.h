#ifndef SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H
#define SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/1067-00/timed_quads.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Sum the two resource sizes rounded up to 2,048-byte boundaries.
 * @return Combined aligned size.
 */
u32 func_002CBAE0();
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Prepare the battle overlay, archive and selected resources while in the field.
 *
 * The field context owns one 0x7D8-byte preloader and lists it with the other
 * resource loaders. Its 26 requests follow resource_plan; the first buffer
 * holds resources 0xD7E and 0xD7F for the battle transition.
 */
class FieldBattleResourcePreloader : public FieldResourcePreloader
{
public:
    /** @brief Allocate 26 request records and initialize the preload state and selection sentinels. */
    FieldBattleResourcePreloader()
    {
        FieldResourcePreloader::reset_requests();
        allocate_requests(0x1A);
        refresh_pending = 0;
        include_optional_resource = 0;
        load_kind = 2;
        start_delay = 0;
        unk7c8 = -1;
        unk7cc = -1;
        unk7d5 = -1;
    }

    /** @brief Clear the field context's pointer to this object, then destroy it. */
    virtual ~FieldBattleResourcePreloader();

    /**
     * @brief Start pending battle reads when the field state and available memory permit.
     * @param flag One to request cancellation, zero to continue loading.
     */
    virtual void update_requests(s32 flag);

    /**
     * @brief Mark the current read complete and advance to the next pending request.
     *
     * Waits for callback_ready and any field resource block to clear. A pending
     * cancellation clears the request's completion flag. A pending refresh
     * reconciles the records against the new selection before advancing.
     */
    virtual void advance_requests();

    /** @brief Rebuild the resource selection and cancel reads whose file keys changed. */
    void rebuild_requests();

    /**
     * @brief Reconcile request records with the supplied resource plan.
     * @param source Plan whose file keys replace the current selection.
     */
    void reconcile_requests(LibClass3F5B80* source);

    /**
     * @brief Store the resource selection and rebuild its requests.
     * @param id Setting stored at offset 0x7C8.
     * @param area Setting stored at offset 0x7CC.
     * @param kind Setting stored at offset 0x7D4.
     * @param mode Setting stored at offset 0x7D5.
     * @param flag Whether to include the optional resource in slot 2.
     */
    void set_resource_selection(s32 id, s32 area, u8 kind, s8 mode, bool flag);

    /**
     * @brief Read the setting stored at offset 0x7C8.
     * @return Selected id.
     */
    s32 selected_id()
    {
        return unk7c8;
    }

    /**
     * @brief Read the setting stored at offset 0x7CC.
     * @return Selected level.
     */
    s32 selected_level()
    {
        return unk7cc;
    }

    LibClass3F5B80 resource_plan;
    s32 unk7c8;
    s32 unk7cc;
    s32 start_delay;
    u8 unk7d4;
    s8 unk7d5;
    u8 refresh_pending : 1;
    bool include_optional_resource : 1;
    u8 unk7d6_2_7 : 6;
};

/** Partial FieldClass1553B0 object with vtable D_155610 in main data. */
class FieldClass155610 : public FieldClass1553B0
{
public:
    /** @brief Create the timed quad controller and add it to the context's object list. */
    FieldClass155610();

    virtual ~FieldClass155610();

    /** @brief Update the controller. */
    virtual void update();

    FieldTimedQuadController* unk20;
};
#endif

#endif
