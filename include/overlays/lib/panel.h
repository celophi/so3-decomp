#ifndef SO3_OVERLAYS_LIB_PANEL_H
#define SO3_OVERLAYS_LIB_PANEL_H

#include "types.h"
#include "main/decode.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/clip_region.h"
#include "main/dma_queue.h"

class FieldGsPacket;
class FieldPanelTransform;
class LibContainer;
struct LibPanel;
struct N54Owner84_004BD360;
struct ResidentResourceHeader;

#define LIB_ENTRY_SHARED_FONT 0x25466887

/**
 * The four corner colours of a window gradient, packed as 0xAABBGGRR; the settings keep the player's window colours as
 * one.
 */
typedef struct LibPanelColors
{
    u32 values[4];
} LibPanelColors;

/**
 * @brief Let go of the panel's transform, which then destroys itself.
 * @param object Panel.
 */
void lib_panel_detach(LibPanel* object);

/**
 * @brief Give the panel a FieldPanelTransform at depth z and add it to the renderer's update list; a shown panel hands
 *        its drawing over to the transform.
 * @param object Panel.
 * @param z Transform depth.
 * @return One on success, otherwise zero.
 */
s32 lib_panel_init_transform(LibPanel* object, float z);

/**
 * @brief Allocate the panel's drawing storage and set its rectangle, fill and the window colors from the settings.
 * @param object Panel.
 * @param dim_fill Nonzero to dim the fill by the fill level instead of making it translucent.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @param fill_level Fill level out of 128.
 * @return One on success, or zero if the storage cannot be allocated.
 */
s32 lib_panel_init_rectangle(LibPanel* object, s32 dim_fill, float x, float y, float width, float height,
                             float fill_level);

/**
 * @brief Set the four packed panel colors.
 * @param object Panel widget.
 * @param colors Four packed colors.
 */
void lib_panel_set_colors(LibPanel* object, const LibPanelColors* colors);

/** Set the active byte and notify the embedded receiver. */
void func_004C61F0(N54Owner84_004BD360* object);

/**
 * @brief Load the shared font, upload its textures and store it in the resident entry table.
 * @param chunks Loaded chunk list, or null to read archive resources 8 and 9.
 * @param source Loaded texture block; read from the archive when chunks is null.
 * @return One when the font is loaded, or zero when an allocation or decode fails.
 */
s32 lib_load_shared_font(struct LibFontChunk* chunks, struct ResidentResourceHeader* source);

void func_00461830(void* embedded, void* adjusted);

struct LibWidget;

// The older Field build (1070-00) links against a Lib whose containers leave the type ID unset.
/** 0xF0-byte container, with a list base and a secondary transform base. */
class LibContainer : public LibListReceiver, public LibCallbackTransform
{
public:
    /** @brief Initialize the container transform state. */
    LibContainer()
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF1;
#endif
    }

    /**
     * @brief Initialize the container with its default mode and supplied transform.
     * @param x First transform component.
     * @param y Second transform component.
     * @param z Third transform component.
     */
    LibContainer(float x, float y, float z)
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF1;
#endif
        lib_container_init(this, x, y, 5, 0, z, 0);
    }

    /**
     * @brief Initialize the container with its mode and transform.
     * @param code Container mode.
     * @param x Transform x.
     * @param y Transform y.
     * @param z Transform z.
     */
    LibContainer(s32 code, float x, float y, float z)
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF1;
#endif
        lib_container_init(this, x, y, code, 0, z, 0);
    }

    /**
     * @brief Initialize the container with its mode, transform and both extra values.
     * @param code Container mode.
     * @param x Transform x.
     * @param y Transform y.
     * @param first First extra value.
     * @param z Transform z.
     * @param second Second extra value.
     */
    LibContainer(s32 code, float x, float y, s32 first, float z, s32 second)
    {
#ifndef SO3_FIELD_1070
        type_id = 0x6FF1;
#endif
        lib_container_init(this, x, y, code, first, z, second);
    }

    /** @brief Destroy the container. */
    virtual ~LibContainer();

    /**
     * @brief Update the container and its widgets.
     * @param first First update flag.
     * @param second Second update flag.
     * @param third Third update flag.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /** @brief Prepare the container storage. */
    virtual void render();

    /**
     * @brief Prepare the container transform.
     * @param value Notification value.
     */
    virtual void on_packet_complete(u32 value);

    /** @brief Run the default container state hook. */
    virtual void update_state();

#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) overrides the extra transform slot here; its use is unknown.
    virtual void func_slot74();
#endif

    /**
     * @brief Unlink a widget from the container and clear its owner.
     * @param child Widget to detach.
     */
    void detach_widget(LibWidget* child);

    /**
     * @brief Link a widget into the container after a position and record its owner.
     * @param position Node the widget follows.
     * @param child Widget to insert.
     */
    void insert_widget_after(void* position, LibWidget* child);

    LibStorageBlock0C setup_storage;
    u8 unkDC[4];
    float alpha;
    u8 unkE4[0xC];
};

/** LibPanel::transition_state: the steps of opening (grow the width, then the height, then fade in) and closing. */
enum LibPanelTransition
{
    LIB_PANEL_IDLE = 0,
    LIB_PANEL_OPEN = 1,
    LIB_PANEL_GROW_WIDTH = 2,
    LIB_PANEL_GROW_HEIGHT = 3,
    LIB_PANEL_FINISH_FADE_IN = 4,
    LIB_PANEL_CLOSE = 5,
    LIB_PANEL_SHRINK_HEIGHT = 6,
    LIB_PANEL_SHRINK_WIDTH = 7,
    LIB_PANEL_FINISH_FADE_OUT = 8
};

/** LibPanel::fade: which way the panel's alpha moves each update. */
enum LibPanelFade
{
    LIB_PANEL_FADE_NONE = 0,
    LIB_PANEL_FADE_IN = 1,
    LIB_PANEL_FADE_OUT = 2
};

/**
 * Window frame widget: a four-corner gradient fill inside a textured border, which can grow open and shrink shut. A
 * panel can hand its drawing over to a FieldPanelTransform.
 */
struct LibPanel : public LibWidget
{
    /** @brief Initialize widget state and select kind 1. */
    LibPanel()
    {
        transition_rect.height = 0.0f;
        transition_rect.width = 0.0f;
        transition_rect.y = 0.0f;
        transition_rect.x = 0.0f;
        kind = 1;
        transform = 0;
    }

    /**
     * @brief Create the panel and set its rectangle and fill.
     * @param dim_fill Nonzero to dim the fill by the fill level instead of making it translucent.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Panel width.
     * @param height Panel height.
     * @param fill_level Fill level out of 128.
     */
    LibPanel(s32 dim_fill, float x, float y, float width, float height, float fill_level)
    {
        transition_rect.height = 0.0f;
        transition_rect.width = 0.0f;
        transition_rect.y = 0.0f;
        transition_rect.x = 0.0f;
        kind = 1;
        lib_panel_init_rectangle(this, dim_fill, x, y, width, height, fill_level);
    }

    /** @brief Destroy the widget. */
    virtual ~LibPanel()
    {
        lib_panel_detach(this);
    }

    /** @brief Refresh the panel drawing state. */
    virtual void update_widget();

    /** @brief Draw the panel. */
    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
    LibUiRect transition_rect;
    FieldPanelTransform* transform;
    u32 colors[4];
    float centre_x;
    float centre_y;
    float step_width;
    float step_height;
    float fill_level;
    u8 transition_state;
    u8 fade;
    u8 dim_fill;
    u8 depth_masked;
    u8 draws_itself;
    u8 unk8d[3];

    /**
     * @brief Test the panel's open/close transition state.
     * @param state State to compare with; zero means no transition is running.
     * @return One when the panel is in that state, otherwise zero.
     */
    u8 in_transition_state(s32 state) const
    {
        return transition_state == state;
    }
};

/** A lib panel's transform: draws the panel's packet on VIF1 and destroys itself once the panel lets go. */
class FieldPanelTransform : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set up the transform with draw flag 0x400 and type 0x6FF9, with no packet and no panel. */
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
    u8 draws_panel;
    u8 unka1[0xF];
};

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
s32 attach_panel(FieldPanelTransform* object, LibPanel* panel);

/** What a panel's drawing packet is built from. */
struct LibPanelDrawArgs
{
    const LibVector4* position;
    const LibUiRect* rect;
    u32 depth;
    u32* colors;
    float alpha;
    float fill_level;
    u8 depth_masked;
    u8 dim_fill;
};

/**
 * @brief Write a panel's drawing packet.
 * @param panel Panel.
 * @param packet Where the packet's contents start.
 * @param args What to draw.
 * @return The end of the packet.
 */
u8* lib_panel_write_packet(LibPanel* panel, u8* packet, const LibPanelDrawArgs* args);

/**
 * @brief Read a container's alpha, which scales its widgets' alpha.
 * @param container Container.
 * @return Alpha, 128 for opaque.
 */
static inline float container_alpha(const LibContainer* container)
{
    return container->alpha;
}

#endif
