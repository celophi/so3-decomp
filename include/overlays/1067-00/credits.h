#ifndef SO3_OVERLAYS_1067_00_CREDITS_H
#define SO3_OVERLAYS_1067_00_CREDITS_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

#ifdef __cplusplus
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
#else
typedef struct FieldClass15BA90 FieldClass15BA90;
typedef struct ItemCreationClass1746A0 ItemCreationClass1746A0;
typedef struct LibCameraContext LibCameraContext;
typedef struct LibContainer LibContainer;
typedef struct LibDrawBuffer LibDrawBuffer;
typedef struct LibListObject LibListObject;
typedef struct LibModel LibModel;
typedef struct LibMoviePlayer LibMoviePlayer;
typedef struct LibPanel LibPanel;
typedef struct LibTextWidget LibTextWidget;
typedef struct ResidentHeap ResidentHeap;
#endif

#ifdef __cplusplus

/** One line's fade: alpha, time left, fade time, drift, home position and step. */
typedef struct FieldLineFade15BA70
{
    float alpha;
    float time;
    float duration;
    float drift;
    float x;
    float y;
    s32 step;
} FieldLineFade15BA70;

/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
extern "C" void func_002BE0A0(struct LibDrawSettings* settings);

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
extern "C" s32 func_002F99F0(FieldClass15BA90* object, LibPanel* panel);

/** Partial Field object with vtable D_15BA10 in main data and an owned child at offset 0x14. */

class FieldClass15BA10 : public FieldListObject
{
public:
    /** @brief Clear the child and the state byte, and script variable 0. */
    FieldClass15BA10();

    virtual ~FieldClass15BA10();

    /** @brief Detach and delete the child, then delete this object. */
    virtual void func_001DD7B0();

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
class FieldClass15BA50 : public FieldListObject
{
public:
    /** @brief Start with no draw buffer or model, uncentred. */
    inline FieldClass15BA50();

    /** @brief Destroy the object. */
    virtual ~FieldClass15BA50();

    /** @brief Detach this object, delete the child when present, then delete this object. */
    virtual void func_001DD7B0();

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
class FieldClass15BA70 : public LibListObject
{
public:
    FieldClass15BA70(LibCameraContext* display);

    virtual ~FieldClass15BA70();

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

    LibContainer* unk14;
    LibContainer* unk18;
    LibContainer* unk1c;
    LibContainer* unk20;
    LibTextWidget* lines[200];
    ItemCreationClass1746A0* unk344;
    ItemCreationClass1746A0* unk348;
    FieldClass15BA50* models[10];
    LibClipRegion* unk374[10];
    LibClipRegion* unk39c[10];
    ResidentHeap* movie_heap;
    LibMoviePlayer* movie;
    FieldLineFade15BA70 fades[200];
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

    FieldClass1525F0* packet;
    u32 quadwords;
    LibPanel* panel;
    u8 pending;
    u8 unka1[0xF];
};
#endif

#endif
