#ifndef SO3_OVERLAYS_1067_00_INVENTION_INFO_MANAGER_H
#define SO3_OVERLAYS_1067_00_INVENTION_INFO_MANAGER_H

#include "types.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldDisplayScript;
class FieldSavedState;

/** Steps of FieldInventionInfoManager::update. */
enum FieldInventionInfoStep
{
    INVENTION_INFO_SHOW_SCENE,
    INVENTION_INFO_CLEAR_SCENE,
    INVENTION_INFO_START_RETURN,
    INVENTION_INFO_WAIT_FOR_FIELD,
    INVENTION_INFO_FINISH
};

/** Script flags the Invention Info scene's script and its manager share. */
enum FieldInventionInfoFlag
{
    INVENTION_INFO_FLAG_CAN_LEAVE = 0x1A,
    INVENTION_INFO_FLAG_LEFT = 0x1B,
    INVENTION_INFO_FLAG_SHOWING = 0x545
};

/**
 * Listed object that runs the main menu's Invention Info scene until the player cancels, then clears it and brings back
 * the field and its main menu.
 */
class FieldInventionInfoManager : public FieldListObject, public FieldCallback
{
public:
    /** @brief Start with the scene showing and the player not yet allowed to leave. */
    FieldInventionInfoManager();

    virtual ~FieldInventionInfoManager();

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void release();

    /** @brief Show the scene until the player cancels, then clear it, bring the field back and finish. */
    virtual void update();

    /**
     * @brief Reopen the main menu on its Invention Info row once the field is back.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Set the field state to go back to, and stop the field from preloading the next map.
     * @param saved_state Field state FieldInventionInfoEnter kept.
     */
    void set_saved_state(FieldSavedState* saved_state);

    /** @brief Load the field to go back to once the load delay is over. */
    void load_field();

    /**
     * @brief Fade the scene out and tell its script that the player left.
     * @param script The field's display script.
     */
    void start_leaving(FieldDisplayScript* script);

    /** @brief Release the scene's controllers, change the music back and start the object that restores the field. */
    void start_return();

    FieldSavedState* saved_state;
    float timer;
    float load_delay;
    // The older Field build (1070-00) goes back to the previous music track instead of keeping one.
#ifndef SO3_FIELD_1070
    s32 music_track;
#endif
    u8 state;
    u8 load_started : 1;
    u8 return_done : 1;
};

#endif
