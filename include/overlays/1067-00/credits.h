#ifndef SO3_OVERLAYS_1067_00_CREDITS_H
#define SO3_OVERLAYS_1067_00_CREDITS_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

class FieldPanelTransform;
class ItemCreationClass1746A0;
class LibCameraContext;
class LibContainer;
class LibDrawBuffer;
class LibListObject;
class LibModel;
class LibMoviePlayer;
struct LibPanel;
struct LibTextWidget;
struct ResidentHeap;

enum
{
    FIELD_CREDITS_LINE_COUNT = 200,
    FIELD_CREDITS_MODEL_COUNT = 10
};

/** One line's fade: alpha, time left, fade time, drift, home position and step. */
typedef struct FieldCreditsLineFade
{
    float alpha;
    float time;
    float duration;
    float drift;
    float x;
    float y;
    s32 step;
} FieldCreditsLineFade;

/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
void reset_draw_settings(struct LibDrawSettings* settings);

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
s32 attach_panel(FieldPanelTransform* object, LibPanel* panel);

/**
 * Field object with vtable D_15BA10 in main data: it checks both memory cards for saves, then runs the script's
 * prompt packets and opens the menu the answer asks for.
 */
class FieldSavePrompt : public FieldListObject
{
public:
    /** @brief Clear the card task and the step, and script variable 0. */
    FieldSavePrompt();

    virtual ~FieldSavePrompt();

    /** @brief Detach and release the card task, then delete this object. */
    virtual void release();

    /** @brief Run the memory card check, then the script packets chosen by the script's answer variable. */
    virtual void update();

    FieldListObject* card_task;
    s8 step;
};

/** Credits scene switch with vtable D_15BA30 in main data: hides the field, runs FieldCredits, then restores the field. */
class FieldCreditsScene : public FieldListObject
{
public:
    /** @brief Clear the credits object and the step, clear script variable 0 and mark the credits active. */
    FieldCreditsScene();

    virtual ~FieldCreditsScene();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Step through the scene switch: hide the field, run the FieldCredits object, then restore the field. */
    virtual void update();

    LibListObject* credits;
    s8 step;
};

/** Field image with vtable D_15BA50 in main data: a textured quad drawn through its own draw buffer and model. */
class FieldImageQuad : public FieldListObject
{
public:
    /** @brief Start with no draw buffer or model, uncentred. */
    inline FieldImageQuad();

    /** @brief Destroy the model. */
    virtual ~FieldImageQuad();

    /** @brief Detach this object, destroy its model and delete this object. */
    virtual void release();

    /**
     * @brief Build the image's quad from a rectangle of its texture and queue the model for drawing.
     * @param x Left edge of the rectangle in the texture, in texels.
     * @param y Top edge of the rectangle in the texture.
     * @param width Rectangle width, which is also the quad's width.
     * @param height Rectangle height, which is also the quad's height.
     * @param color Vertex color.
     * @param depth Z position of the quad.
     */
    void set_rectangle(s32 x, s32 y, s32 width, s32 height, u32 color, s32 depth);

    /**
     * @brief Recreate the draw buffer and model and upload a texture.
     * @param texture Texture resource.
     */
    inline void set_texture(const LibImageResource* texture);

    class LibDrawBuffer* draw_buffer;
    LibModel* model;
    s32 texture_width;
    s32 texture_height;
    s32 palette_width;
    s32 palette_height;
    u8 end_mode;
    u8 centered;
    u8 has_palette;
};

/** Field object with vtable D_15BA70 in main data, created by FieldCreditsScene with the display context. */
class FieldCredits : public LibListObject
{
public:
    FieldCredits(LibCameraContext* display);

    virtual ~FieldCredits();

    virtual void update();

    /** @brief Scroll the lines up, dropping each one that leaves the top, and move the models with them. */
    void scroll();

    /** @brief Step each line's fade in, hold and fade out. */
    void fade_lines();

    /**
     * @brief Find the first free line slot and clear its fade.
     * @return Free slot, or 0 when every slot is in use.
     */
    s32 claim_line()
    {
        for (s32 i = 0; i < FIELD_CREDITS_LINE_COUNT; i++)
        {
            if (lines[i] == 0)
            {
                fades[i].step = 0;
                return i;
            }
        }

        return 0;
    }

    /**
     * @brief Find the first free model slot.
     * @return Free slot, or 0 when every slot is in use.
     */
    s32 claim_model()
    {
        for (s32 i = 0; i < FIELD_CREDITS_MODEL_COUNT; i++)
        {
            if (models[i] == 0)
            {
                return i;
            }
        }

        return 0;
    }

    /**
     * @brief Add a raised credits line, with its music variant above it in the music version.
     * @param key Message key of the line; the music variant is key + 2.
     * @param small Nonzero to draw the line at 0.8 scale.
     */
    void add_raised_line(s32 key, u8 small);

    /**
     * @brief Add a credits model from the credits texture below the screen, with a shadow copy for the music credits, and
     * clip it to the scrolling area unless the screen is widescreen.
     * @param model Index of the model's rectangle in the credits texture.
     * @param scale Model scale.
     */
    void add_credits_model(s32 model, float scale);

    /**
     * @brief Add a two-line credits title, with the music version's words beside it.
     * @param key Message key of the first line; the second follows it, the music version's words are key + 2 on.
     * @param tinted Nonzero to add the word after the second line.
     */
    void add_title(s32 key, s32 tinted);

    /**
     * @brief Add a credits heading line: an optional small line before it, and an optional third word after it.
     * @param key Message key of the heading; the music variant's words follow it.
     * @param small Nonzero to add the small line before the heading.
     * @param tinted Nonzero to add the word after the heading.
     */
    void add_heading(s32 key, s32 small, s32 tinted);

    /**
     * @brief Add one name of a credits row, fading in after a delay.
     * @param key Message key of the name; the music version's words are key + 2 and key + 3.
     * @param column Column of this name in its row.
     * @param count Names in the row.
     * @param delay Time before the name fades in.
     * @param style 0 for the name alone, 1 or 2 to add the word before it, 2 shifted half a column.
     */
    void add_name(s32 key, s32 column, s32 count, float delay, s32 style);

    /**
     * @brief Run the credits script until it waits or ends.
     * @return True once the script has ended.
     */
    bool run_script();

    /**
     * @brief Measure a credits script: sum its pauses, fixed gaps and model heights, then work out the scroll rate.
     * @param command Script of float words, each command followed by its operands.
     * @param duration Time the scroll should take.
     * @return Scroll rate.
     */
    float measure_script(const float* command, float duration);

    LibContainer* area_container;
    LibContainer* line_container;
    LibContainer* music_line_container;
    LibContainer* area_back_container;
    LibTextWidget* lines[FIELD_CREDITS_LINE_COUNT];
    ItemCreationClass1746A0* area_clip_widget;
    ItemCreationClass1746A0* clip_restore_widget;
    FieldImageQuad* models[FIELD_CREDITS_MODEL_COUNT];
    LibClipRegion* area_clips[FIELD_CREDITS_MODEL_COUNT];
    LibClipRegion* screen_clips[FIELD_CREDITS_MODEL_COUNT];
    ResidentHeap* movie_heap;
    LibMoviePlayer* movie;
    FieldCreditsLineFade fades[FIELD_CREDITS_LINE_COUNT];
    float line_y[FIELD_CREDITS_LINE_COUNT];
    float model_y[FIELD_CREDITS_MODEL_COUNT];
    float time_left;
    s32 state;
    u8 music_version;
    u8 unk1cfd[3];
    LibSystemSettings* settings;
    LibCameraContext* display;
    ResidentResourceHeader* resource;
    u8* text_buffer;
    u8* texture_buffer;
    const float* script;
    s32 message_slot;
    s32 start_delay;
    float wait;
    float pause_rate;
    float zoom;
    float x_scale;
    float base_scale;
    float center_x;
    u8 widescreen;
    u8 unk1d39[3];
    float scroll_rate;
    float speed;
    u8 finished;
    u8 double_step;
    u8 stepped;
    u8 unk1d47;
    s32 unk1d48;
};

/** A lib panel's transform: draws the panel's packet on VIF1 and destroys itself once the panel lets go. */
class FieldPanelTransform : public LibTransformOwner, public DmaSubmission
{
public:
    FieldPanelTransform();

    /** @brief Free the packet buffer. */
    virtual ~FieldPanelTransform();

    /** @brief Destroy the transform once the panel has let go of it. */
    virtual void update();

    /** @brief Queue the object's DMA submission. */
    virtual void render();

    /** @brief Draw in bucket 2. */
    virtual void set_default_draw_bucket();

    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Send the packet to channel 1 (VIF1) in normal mode.
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    FieldGsPacket* packet;
    u32 quadwords;
    LibPanel* panel;
    u8 pending;
    u8 unka1[0xF];
};

#endif
