#ifndef SO3_OVERLAYS_1067_00_CREDITS_H
#define SO3_OVERLAYS_1067_00_CREDITS_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

class FieldClass15BA90;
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
void func_002BE0A0(struct LibDrawSettings* settings);

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
s32 attach_panel(FieldClass15BA90* object, LibPanel* panel);

/** Partial Field object with vtable D_15BA10 in main data and an owned child at offset 0x14. */

class FieldClass15BA10 : public FieldListObject
{
public:
    /** @brief Clear the child and the state byte, and script variable 0. */
    FieldClass15BA10();

    virtual ~FieldClass15BA10();

    /** @brief Detach and delete the child, then delete this object. */
    virtual void release();

    virtual void update();

    FieldListObject* unk14;
    s8 unk18;
};

/** Partial FieldListObject subclass with vtable D_15BA30 in main data. */
class FieldClass15BA30 : public FieldListObject
{
public:
    /** @brief Clear the child and the state, clear script variable 0 and set context flag 0xDD bit 0. */
    FieldClass15BA30();

    virtual ~FieldClass15BA30();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    virtual void update();

    LibListObject* unk14;
    s8 unk18;
};

/** Field image with vtable D_15BA50 in main data: a textured quad drawn through its own draw buffer and model. */
class FieldImageQuad : public FieldListObject
{
public:
    /** @brief Start with no draw buffer or model, uncentred. */
    inline FieldImageQuad();

    /** @brief Destroy the object. */
    virtual ~FieldImageQuad();

    /** @brief Detach this object, delete the child when present, then delete this object. */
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

/** Field object with vtable D_15BA70 in main data, created by FieldClass15BA30 with the display context. */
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
        for (s32 i = 0; i < 200; i++)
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
        for (s32 i = 0; i < 10; i++)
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

    LibContainer* unk14;
    LibContainer* unk18;
    LibContainer* unk1c;
    LibContainer* unk20;
    LibTextWidget* lines[200];
    ItemCreationClass1746A0* unk344;
    ItemCreationClass1746A0* unk348;
    FieldImageQuad* models[10];
    LibClipRegion* unk374[10];
    LibClipRegion* unk39c[10];
    ResidentHeap* movie_heap;
    LibMoviePlayer* movie;
    FieldCreditsLineFade fades[200];
    float line_y[200];
    float model_y[10];
    float unk1cf4;
    s32 state;
    u8 unk1cfc;
    u8 unk1cfd[3];
    LibSystemSettings* settings;
    LibCameraContext* display;
    ResidentResourceHeader* unk1d08;
    u8* unk1d0c;
    u8* unk1d10;
    const float* unk1d14;
    s32 unk1d18;
    s32 unk1d1c;
    float unk1d20;
    float unk1d24;
    float unk1d28;
    float unk1d2c;
    float unk1d30;
    float unk1d34;
    u8 unk1d38;
    u8 unk1d39[3];
    float unk1d3c;
    float speed;
    u8 unk1d44;
    u8 unk1d45;
    u8 unk1d46;
    u8 unk1d47;
    s32 unk1d48;
};

/** A lib panel's transform: draws the panel's packet on VIF1 and destroys itself once the panel lets go. */
class FieldClass15BA90 : public LibTransformOwner, public DmaSubmission
{
public:
    FieldClass15BA90();

    /** @brief Free the packet buffer. */
    virtual ~FieldClass15BA90();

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
