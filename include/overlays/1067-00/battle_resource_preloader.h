#ifndef SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H
#define SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/1067-00/timed_quads.h"

/** Resources of the battle program, read into the preloader's first request. */
enum
{
#ifdef SO3_FIELD_1070
    FIELD_BATTLE_RESOURCE_MAIN = 0xC1F,
    FIELD_BATTLE_RESOURCE_DATA = 0xC20
#else
    FIELD_BATTLE_RESOURCE_MAIN = 0xD7E,
    FIELD_BATTLE_RESOURCE_DATA = 0xD7F
#endif
};

enum
{
    BATTLE_PRELOAD_REQUEST_COUNT = 26
};

/**
 * @brief Sum the sizes of the two battle program resources, each rounded up to a 2,048-byte boundary.
 * @return Combined aligned size.
 */
u32 sum_aligned_resource_sizes();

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
        allocate_requests(BATTLE_PRELOAD_REQUEST_COUNT);
        refresh_pending = 0;
        include_optional_resource = 0;
        load_kind = FIELD_LOAD_KIND_BATTLE;
        start_delay = 0;
        battle_id = -1;
        battle_level = -1;
        battle_mode = -1;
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

    /** @brief Forget the finished reads of the requests that have no buffer any more. */
    void forget_unbuffered_reads();

#ifdef SO3_FIELD_1070
    /**
     * @brief Skip the requests that are loaded or have no file, and finish the preload when none is left.
     * @return True when every request is done.
     */
    bool skip_finished_requests();
#endif

    /**
     * @brief Reconcile request records with the supplied resource plan.
     * @param source Plan whose file keys replace the current selection.
     */
    void reconcile_requests(LibBattleSetup* source);

    /**
     * @brief Select the battle to preload and rebuild the requests for it.
     * @param id Battle id.
     * @param level Battle level.
     * @param formation Enemy formation.
     * @param mode Battle mode, or -1 for none.
     * @param include_optional Whether to load the optional resource in slot 2.
     */
    void set_resource_selection(s32 id, s32 level, u8 formation, s8 mode, bool include_optional);

    /**
     * @brief Read the selected battle id.
     * @return Selected id.
     */
    s32 selected_id()
    {
        return battle_id;
    }

    /**
     * @brief Read the selected battle level.
     * @return Selected level.
     */
    s32 selected_level()
    {
        return battle_level;
    }

    /**
     * @brief Read the selected enemy formation.
     * @return Selected formation.
     */
    u8 selected_formation()
    {
        return battle_formation;
    }

    LibBattleSetup resource_plan;
    s32 battle_id;
    s32 battle_level;
    s32 start_delay;
    u8 battle_formation;
    s8 battle_mode;
    u8 refresh_pending : 1;
    bool include_optional_resource : 1;
    u8 unk7d6_2_7 : 6;
};

/**
 * Controller that leaves footprints: each update it has its timed quad controller put a quad under every flagged actor
 * on the ground. Vtable D_155610 in main data.
 */
class FieldFootprintController : public FieldController
{
public:
    /** @brief Create the timed quad controller and add it to the context's object list. */
    FieldFootprintController();

    virtual ~FieldFootprintController();

    /** @brief Have the quad controller put a footprint under every flagged actor on the ground. */
    virtual void update();

    FieldTimedQuadController* quads;
};

#endif
