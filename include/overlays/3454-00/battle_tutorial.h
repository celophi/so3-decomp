#ifndef SO3_OVERLAYS_3454_00_BATTLE_TUTORIAL_H
#define SO3_OVERLAYS_3454_00_BATTLE_TUTORIAL_H

#include "overlays/lib/clip_region.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/model.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/vector.h"

class BattleActor;

/** Marker model made of six triangles that turns and bounces above a point, with vtable D_170B80 in main data. */
class BattleTutorialMarker : public LibModel
{
public:
    BattleTutorialMarker()
    {
        type_id = 0x4014;
        angle = 0.0f;
        height = -20.0f;
        is_rising = 0;
        is_paused = 0;
    }

    virtual ~BattleTutorialMarker();

    /** @brief Turn and bounce the marker while it is shown and not paused. */
    virtual void update();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    /** @brief Build the six triangles of the marker at its current height, with a pulsing brightness. */
    void build_tutorial_marker();

    LibDrawBuffer buffer;
    float angle;
    float height;
    s32 is_rising;
    u8 is_paused;
};

/** Battle tutorial that runs a script of floats: titles, help texts, waits and actor positions; vtable D_170B30 in main data. */
class BattleTutorial : public LibListObject
{
public:
    BattleTutorial();

    virtual ~BattleTutorial();

    /** @brief Release the tutorial's resources and delete the object. */
    virtual void destroy();

    /** @brief Load the tutorial's texts once they are read, run its script and fade what it shows. */
    virtual void update();

    /**
     * @brief Check if the script can go on.
     * @return Whether no state is set.
     */
    bool is_idle() const
    {
        return !(state != 0);
    }

    /**
     * @brief Clear flags of the script.
     * @param mask The flags.
     */
    void clear_flags(u16 mask)
    {
        flags = flags & ~mask;
    }

    /**
     * @brief Set flags of the script.
     * @param mask The flags.
     */
    void set_flags(u16 mask)
    {
        flags |= mask;
    }

    /**
     * @brief Read the next number of the script.
     * @return The number.
     */
    float next()
    {
        return *script++;
    }

    /** @brief Free the tutorial's texts and destroy its widgets and marker. */
    void release_tutorial();

    /** @brief Run the lesson's script until a command has to wait for something. */
    void run_tutorial_script();

    /**
     * @brief Change what the tutorial waits for and show the matching help text.
     * @param new_state New state, or -1 to only fade the help out.
     */
    void set_tutorial_state(s32 new_state);

    /**
     * @brief Show the marker that points at something on the screen.
     * @param x X on the screen.
     * @param y Y on the screen.
     * @param angle Angle in radians.
     */
    void show_tutorial_marker(float x, float y, float angle);

    /**
     * @brief Show an instruction at the top of the screen, fading over from the one before.
     * @param text_id Text to show.
     */
    void show_tutorial_title(s32 text_id);

    /** @brief Move the title below the open menu and fade the titles, the help, the message and the marker in or out. */
    void update_tutorial_fades();

    /**
     * @brief Wait for what the current state needs: a button, an action, a warp, some time or the end of the battle.
     * Also handles the question whether to leave the tutorial.
     */
    void update_tutorial_state();

    u8 lesson;
    u8 title_index;
    u8 awaited_action;
    u8 unk17;
    u16 flags;
    u8 titles_fade_out;
    u8 help_fades_out;
    u8 marker_fades_out;
    u8 keeps_target_camera;
    u8 shows_action_messages;
    u8 unk1f[0x5];
    s32 resource_buffer;
    BattleActor* actor;
    LibContainer* help_container;
    LibContainer* unused_container;
    LibContainer* message_container;
    LibTextWidget* titles[2];
    LibTextWidget* help;
    LibTextWidget* message;
    s32 resource_slot;
    BattleTutorialMarker* marker;
    float title_y;
    float title_alphas[2];
    float help_alpha;
    float marker_alpha;
    float wait_seconds;
    float message_seconds;
    float message_alpha;
    float* script;
    float* repeat_start;
    s16 step;
    s16 state;
    s16 previous_state;
    s16 warp_step;
    FieldVec4A warp_position;
};

#endif
