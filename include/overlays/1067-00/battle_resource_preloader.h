#ifndef SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H
#define SO3_OVERLAYS_1067_00_BATTLE_RESOURCE_PRELOADER_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/1067-00/object_lists.h"

#define BATTLE_PRELOAD_REQUEST_COUNT LibBattleSetup::FILE_COUNT

/** The battle program and its common file, which the first request reads together. */
enum
{
#ifdef SO3_FIELD_1070
    FIELD_BATTLE_RESOURCE_PROGRAM = 0xC1F,
    FIELD_BATTLE_RESOURCE_COMMON = 0xC20
#else
    FIELD_BATTLE_RESOURCE_PROGRAM = 0xD7E,
    FIELD_BATTLE_RESOURCE_COMMON = 0xD7F
#endif
};

/**
 * @brief Add up the sizes of the battle program and its common file, in whole disc sectors.
 * @return Size in bytes.
 */
u32 battle_program_size();

/** Loader that reads the next battle's files while the player still walks around. */
class FieldBattleResourcePreloader : public FieldResourcePreloader
{
public:
    /** @brief Make the request records, with no battle selected yet. */
    FieldBattleResourcePreloader()
    {
        FieldResourcePreloader::reset_requests();
        allocate_requests(BATTLE_PRELOAD_REQUEST_COUNT);
        refresh_pending = 0;
        include_music = 0;
        load_kind = FIELD_LOAD_KIND_BATTLE;
        start_delay = 0;
        battle_id = -1;
        battle_area = -1;
        tutorial_id = -1;
    }

    /** @brief Clear the field context's pointer to this object, then destroy it. */
    virtual ~FieldBattleResourcePreloader();

    /**
     * @brief Read the next file when nothing else is loading and there is enough memory.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    /** @brief Finish the current read and go to the next file. */
    virtual void advance_requests();

    /** @brief List the selected battle's files again, and cancel the reads that it no longer needs. */
    void rebuild_requests();

    /** @brief Forget the finished reads of the requests that have no buffer any more. */
    void forget_unbuffered_reads();

    /**
     * @brief Skip the files that are done or not needed, and finish the preload when none is left.
     * @return True when every request is done.
     */
    bool skip_finished_requests();

    /**
     * @brief Point the requests at a new list of files, keeping the ones that stay the same.
     * @param new_plan New list.
     */
    void reconcile_requests(LibBattleSetup* new_plan);

    /**
     * @brief Point a request at another file.
     * @param index Request index.
     * @param file_key File to read.
     * @param size Bytes to read, or -1 for the whole file.
     */
    void set_request(s32 index, s32 file_key, s32 size);

    /**
     * @brief Select the battle to preload and list its files.
     * @param id Battle id.
     * @param area Battle area.
     * @param formation Enemy formation.
     * @param tutorial Battle tutorial, or -1 for none.
     * @param with_music Whether to preload the start of the battle music too.
     */
    void select_battle(s32 id, s32 area, u8 formation, s8 tutorial, bool with_music);

    /**
     * @brief Read the selected battle id.
     * @return Selected id.
     */
    s32 selected_id()
    {
        return battle_id;
    }

    /**
     * @brief Read the selected battle area.
     * @return Selected area.
     */
    s32 selected_area()
    {
        return battle_area;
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
    s32 battle_area;
    s32 start_delay;
    u8 battle_formation;
    s8 tutorial_id;
    u8 refresh_pending : 1;
    bool include_music : 1;
};

#endif
