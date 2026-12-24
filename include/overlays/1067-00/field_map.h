#ifndef SO3_OVERLAYS_1067_00_FIELD_MAP_H
#define SO3_OVERLAYS_1067_00_FIELD_MAP_H

#include "types.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/vector.h"

class FieldMapWindow;
struct LibAnimation;
class LibCamera;
class LibUpdateListObject;
class LibContainer;
class LibLightList;
class LibScene;
#ifdef SO3_FIELD_1070
class LibPacketBuffer;
class LibScreenText;
#endif
struct LibTextWidget;
class LibTransform;

/** Ways the field map can be shown, cycled by a button and kept in the save data. */
enum FieldMapLayout
{
    FIELD_MAP_LAYOUT_CORNER = 0,
    FIELD_MAP_LAYOUT_FULL = 1,
    FIELD_MAP_LAYOUT_HIDDEN = 2,
    FIELD_MAP_LAYOUT_COUNT = 3
};

/** Map image flags. */
enum FieldMapImageFlag
{
    FIELD_MAP_IMAGE_EXPLORED_CELLS = 0x1
};

/**
 * Map image file: its size, the map position of the world origin and its block size, then the image header 0x20 bytes
 * in. Maps flagged FIELD_MAP_IMAGE_EXPLORED_CELLS only show the 16-pixel cells the player has visited.
 */
typedef struct FieldMapImage
{
    u8 pad[8];
    s16 width;
    s16 height;
    s16 origin_x;
    s16 origin_y;
    s16 tile_width;
    s16 tile_height;
    u16 flags;
    u8 pad16[0xE];
    u32 first;
    u32 second;
} FieldMapImage;

/**
 * Completion record of one area's map, in a table that ends at a flag of -1: the script flag set once its message was
 * shown, its cell count and the area (FieldResourceDescriptor::map_area).
 */
struct FieldMapCompletion
{
    s16 flag;
    s16 cell_count;
    s8 area;
    u8 unk5;
};

/** Optional packet hook of FieldMapWindow; build_packet calls slot 0xC with the image. */
class FieldImageHook
{
public:
    virtual ~FieldImageHook();

    /**
     * @brief Add to the image's packet.
     * @param image Image whose packet is being built.
     */
    virtual void build(FieldMapWindow* image);
};

/**
 * The field map: the area's map image with markers for the player, the actors and the event shapes, a caption and the
 * area's exploration progress. Its packet completion callback is at 0x90 (0x13E0 bytes).
 */
class FieldMapWindow : public LibSecondPassTransform, public FieldCallback
{
public:
    /**
     * @brief Start with no resources, the default draw depth and the marker GIF tags, then create the image's draw list,
     * lights, camera and camera target, and fit the camera to the screen.
     */
    FieldMapWindow();

    /** @brief Free the buffer and the packet buffer. */
    virtual ~FieldMapWindow();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the scene objects, the container and the resource slot, then queue the batch for release. */
    virtual void destroy();

    /** @brief Update the map: its display mode, visited cells, direction arrow scene, texts and completion message. */
    virtual void update();

    /** @brief Mark the batch drawn and queue its packet chunks, with the completion callback on the last one. */
    virtual void render();

    /** @brief Draw in bucket 9. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Fade the map in or out, fit the view for its layout, then start the packet with the scissor rectangle and
     * let the hook and build_map_packet add the rest.
     * @param matrix Camera passed on to build_map_packet.
     * @param context Unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Release the image's texture and finish the packet.
     * @param argument Unused.
     */
    virtual void on_notify(void* argument);

    /**
     * @brief Set the packet size and allocate the packet buffer.
     * @param quadwords Packet size in quadwords.
     */
    void allocate_packet(s32 quadwords);

    /**
     * @brief Set up the map image, then count the explored cells of the current area and find its completion record.
     * @param buffer Image buffer; the image starts at its first 128-byte boundary.
     * @param unused Unused.
     */
    void setup_image(void* buffer, u32 unused);

    /**
     * @brief Mark every visible event shape on the map with a triangle, coloured by the shape's kind; on maps with
     *        hidden areas, only shapes in explored cells are shown.
     */
    void draw_event_markers();

    /**
     * @brief Draw a marker for every visible actor on the map: enemies fade with distance, exits and items pulse, and each
     *        marker gets a dark outline. On maps with hidden areas only explored cells are shown.
     */
    void draw_actor_markers();

    /**
     * @brief Draw the player on the map: a cone showing the camera's heading and field of view, then a pulsing arrow with
     *        a shadow that points where the player faces.
     * @param camera Camera the cone follows.
     */
    void draw_player_marker(const LibCamera* camera);

    /**
     * @brief Fit a requested view rectangle to the image: centre the image when it is smaller than the view, otherwise
     * scroll it to the image's origin plus its offset, clamped to the image.
     * @param x Requested left edge.
     * @param y Requested top edge.
     * @param width Requested width.
     * @param height Requested height.
     */
    void fit_view(s32 x, s32 y, s32 width, s32 height);

    /**
     * @brief Build the field map's packet: upload the image blocks in view, draw them, then draw the markers.
     *
     * Maps with flag bit 0 only show the cells whose bit is set in the save data's section, joined into horizontal runs.
     * @param matrix Camera passed on to the marker pass.
     */
    void build_map_packet(const void* matrix);

    /**
     * @brief Build the image's fade colour from its alpha.
     * @param highlighted Nonzero for the highlighted colour.
     * @return Packed colour with the scaled alpha in the top byte; undefined for modes other than 0 and 1.
     */
    u32 update_fade_colour(s32 highlighted);

    /**
     * @brief Drop the map's caption and progress texts and release their container and the system text slot; they
     *        are built again a few frames after the map is shown again.
     */
    void release_texts();

    /**
     * @brief Test whether the map only shows the cells the player has explored.
     * @return One when the map image is loaded and flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
     */
    s32 shows_explored_cells();

#ifdef SO3_FIELD_1070
    /**
     * @brief Replace the map's caption with a copy of a text.
     * @param text Caption text.
     */
    void set_caption(const char* text);
#else
    /**
     * @brief Drop the map's caption and pick the script text shown in its place.
     * @param key Text key in the field script's text slot, or -1 for none.
     */
    void set_caption(u32 key);
#endif

    u8 unk94[0xC];
    float matrix[4][4];
    FieldVec4A focus;
    s32 view_x;
    s32 view_y;
    s32 view_width;
    s32 view_height;
    s32 scroll_x;
    s32 scroll_y;
    s32 request_x;
    s32 request_y;
    s32 request_width;
    s32 request_height;
    u8* image_buffer;
    FieldMapImage* map_image;
#ifdef SO3_FIELD_1070
    LibPacketBuffer* packet;
#else
    FieldGsPacket* packet;
#endif
    FieldImageHook* hook;
    const FieldMapCompletion* completion;
#ifndef SO3_FIELD_1070
    LibContainer* container;
    LibTextWidget* caption;
    LibTextWidget* progress_text;
#endif
    s32 packet_quadwords;
    float timer;
    float progress_delay;
#ifdef SO3_FIELD_1070
    u8 unk138[0x48];
#else
    u8 unk144[0x4C];
#endif
    u8 upload_chain[0x1040];
    DmaSourceTag* chain_cursor;
    u32 unk11d4;
    GsGifTag quad_marker;
    GsGifTag marker;
    s32 screen_left;
    s32 screen_top;
    s32 screen_right;
    s32 screen_bottom;
    s32 depth;
    s32 resource_slot;
#ifndef SO3_FIELD_1070
    u32 caption_key;
    u32 progress_key;
    s32 text_delay;
    LibUpdateListObject* draw_list;
    LibLightList* lights;
    LibCamera* camera;
    LibTransform* camera_target;
    LibScene* scene;
    LibTransform* scene_node;
    LibAnimation* animation;
    float animation_frame;
#endif
    FieldTransitionChunk chunks[32];
    u32 extra_packets[32];
    s32 chunk_count;
    s32 extra_count;
    s8 completion_state;
    u8 palette_queued : 1;
    u8 show_during_events : 1;
    u8 hide_player : 1;
    u8 counts_progress : 1;
    u8 scene_visible : 1;
    u8 unk13c5_5_7 : 3;
    u8 unk13c6[2];
    s32 explored_cells;
    s32 area_cells;
#ifdef SO3_FIELD_1070
    LibScreenText* text;
    char* caption_text;
#endif
    float fade;
    u32 texture_address;
    u8 unk13d8;
    u8 layout;
    u8 previous_layout;
    u8 drawn_layout;
    u8 unk13dc[4];
};

/**
 * @brief Build a UV value that points at a texel's centre.
 * @param u Texel column.
 * @param v Texel row.
 * @return UV register value.
 */
static inline u64 texel_centre(s32 u, s32 v)
{
    return (s64)(s32)((u * 16 + 8) | ((v * 16 + 8) << 16));
}

#endif
