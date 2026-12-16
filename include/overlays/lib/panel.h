#ifndef SO3_OVERLAYS_LIB_PANEL_H
#define SO3_OVERLAYS_LIB_PANEL_H

#include "types.h"
#include "main/decode.h"
#include "overlays/lib/label_widgets.h"

#ifdef __cplusplus
class LibContainer;
struct LibPanel;
struct N54Owner84_004BD360;
struct ResidentResourceHeader;
#else
typedef struct LibContainer LibContainer;
typedef struct LibPanel LibPanel;
typedef struct N54Owner84_004BD360 N54Owner84_004BD360;
typedef struct ResidentResourceHeader ResidentResourceHeader;
#endif

#define LIB_ENTRY_SHARED_FONT 0x25466887

/** Four packed panel colors used by the resident panel API. */
typedef struct LibWidgetColors4C5590
{
    u32 values[4];
} LibWidgetColors4C5590;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Unlink a widget from the container and clear its owner.
 * @param object Container receiver.
 * @param child Widget to detach.
 */
void func_004C6120(LibContainer* object, LibWidget* child);

/**
 * @brief Detach the widget from its associated object.
 * @param object Widget receiver.
 */
void lib_panel_detach(LibPanel* object);

/**
 * @brief Allocate and initialize the panel transform, then set its third component.
 * @param object Panel widget.
 * @param z Third transform component.
 * @return One on successful setup, otherwise zero.
 */
s32 lib_panel_init_transform(LibPanel* object, float z);

/**
 * @brief Configure the widget mode and rectangle.
 * @param object Widget receiver.
 * @param mode Widget mode.
 * @param x Origin x.
 * @param y Origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param extra Additional widget component.
 * @return Configuration status.
 */
s32 lib_panel_init_rectangle(LibPanel* object, s32 mode, float x, float y, float width, float height, float extra);

/**
 * @brief Set the four packed panel colors.
 * @param object Panel widget.
 * @param colors Four packed colors.
 */
void lib_panel_set_colors(LibPanel* object, const LibWidgetColors4C5590* colors);
#ifdef __cplusplus

/** Set the active byte and notify the embedded receiver. */
void func_004C61F0(N54Owner84_004BD360* object);

/**
 * @brief Load the shared font, upload its textures and store it in the resident entry table.
 * @param chunks Loaded chunk list, or null to read archive resources 8 and 9.
 * @param source Loaded texture block; read from the archive when chunks is null.
 * @return One when the font is loaded, or zero when an allocation or decode fails.
 */
s32 lib_load_shared_font(struct LibFontChunk* chunks, struct ResidentResourceHeader* source);

}
#endif

extern "C" void func_00461830(void* embedded, void* adjusted);
#ifdef __cplusplus

/** 0xF0-byte container, with a list base and a secondary transform base. */
class LibContainer : public LibListReceiver, public LibCallbackTransform
{
public:
    /** @brief Initialize the container transform state. */
    LibContainer()
    {
        type_id = 0x6FF1;
    }

    /**
     * @brief Initialize the container with its default mode and supplied transform.
     * @param x First transform component.
     * @param y Second transform component.
     * @param z Third transform component.
     */
    LibContainer(float x, float y, float z)
    {
        type_id = 0x6FF1;
        lib_container_init(this, 5, x, y, 0, z, 0);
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
        type_id = 0x6FF1;
        lib_container_init(this, code, x, y, 0, z, 0);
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
        type_id = 0x6FF1;
        lib_container_init(this, code, x, y, first, z, second);
    }

    /** @brief Destroy the container. */
    virtual ~LibContainer();

    /**
     * @brief Update the container and its widgets.
     * @param first First update flag.
     * @param second Second update flag.
     * @param third Third update flag.
     */
    virtual void func_0044B100(bool first, bool second, bool third);

    /** @brief Prepare the container storage. */
    virtual void render();

    /**
     * @brief Prepare the container transform.
     * @param value Notification value.
     */
    virtual void on_packet_complete(u32 value);

    /** @brief Run the default container state hook. */
    virtual void func_00412C40();

    LibStorageBlock0C unkD0;
    u8 unkDC[4];
    float unkE0;
    u8 unkE4[0xC];
};

/** 0x90-byte widget, constructed inline over LibWidget. */
struct LibPanel : public LibWidget
{
    /** @brief Initialize widget state and select kind 1. */
    LibPanel()
    {
        unk50.unk0c = 0.0f;
        unk50.unk08 = 0.0f;
        unk50.unk04 = 0.0f;
        unk50.unk00 = 0.0f;
        unk38 = 1;
        unk60 = 0;
    }

    /**
     * @brief Initialize widget state and drawing dimensions.
     * @param mode Drawing mode.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Drawing width.
     * @param height Drawing height.
     * @param extra Extra drawing coordinate.
     */
    LibPanel(s32 mode, float x, float y, float width, float height, float extra)
    {
        unk50.unk0c = 0.0f;
        unk50.unk08 = 0.0f;
        unk50.unk04 = 0.0f;
        unk50.unk00 = 0.0f;
        unk38 = 1;
        lib_panel_init_rectangle(this, mode, x, y, width, height, extra);
    }

    /** @brief Destroy the widget. */
    virtual ~LibPanel()
    {
        lib_panel_detach(this);
    }

    /** @brief Refresh the panel drawing state. */
    virtual void func_00413D20();

    /** @brief Draw the panel. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibUiRect16 unk50;
    void* unk60;
    u32 colors[4];
    float centre_x;
    float centre_y;
    float step_width;
    float step_height;
    float unk84;
    u8 transition_state;
    u8 unk89;
    u8 unk8a;
    u8 unk8b;
    u8 unk8c;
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

/** Arguments func_004C4B90 builds a panel's packet from. */
struct LibPanelDrawArgs
{
    const LibVector4* position;
    const LibUiRect16* rect;
    u32 address;
    u32* colors;
    float alpha;
    float unk84;
    u8 unk8b;
    u8 unk8a;
};

/**
 * @brief Write a panel's drawing packet.
 * @param panel Panel.
 * @param packet Where the packet's contents start.
 * @param args What to draw.
 * @return The end of the packet.
 */
extern "C" u8* func_004C4B90(LibPanel* panel, u8* packet, const LibPanelDrawArgs* args);
#endif

/**
 * @brief Read a container's alpha, which scales its widgets' alpha.
 * @param container Container.
 * @return Alpha, 128 for opaque.
 */
static inline float container_alpha(const LibContainer* container)
{
    return container->unkE0;
}

#endif
