#ifndef SO3_OVERLAYS_1070_00_READ_ITEM_GRAPHIC_DATA_H
#define SO3_OVERLAYS_1070_00_READ_ITEM_GRAPHIC_DATA_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/vector.h"

enum
{
    /** Request states of the item loader's decoder. */
    FIELD_ITEM_GRAPHIC_LOADED = 2,
    FIELD_ITEM_GRAPHIC_DECODE_NEXT = 3,
    FIELD_ITEM_GRAPHIC_DECODING = 4,
    FIELD_ITEM_GRAPHIC_PAUSED = 6,

    /** An item's model file is its model index past the first one. */
    FIELD_FIRST_ITEM_MODEL_FILE = 0x52,
    FIELD_LAST_ITEM_MODEL_FILE = 0x1B1,

    FIELD_ITEM_GRAPHIC_REQUEST_KIND = 5,
    FIELD_ITEM_GRAPHIC_BLOCK_COUNT = 2
};

/** Loader that shows one item's model, turning in front of a camera of its own ("ReadItemGraphicData.cpp"). */
class FieldItemGraphicLoader : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Create the display list, lights and camera the model is shown with. */
    FieldItemGraphicLoader();

    /** @brief Free the decoded blocks and destroy the display objects. */
    virtual ~FieldItemGraphicLoader();

    /** @brief Destroy the model and queue the loader for release. */
    virtual void release();

    /**
     * @brief Load, decode, build and turn the item's model.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    /** @brief Move on to the next request that isn't loaded once the current read finishes. */
    virtual void advance_requests();

    /**
     * @brief Drop the shown model and pick the next item.
     * @param code Item code, or a negative number for none.
     */
    void select_item(s32 code);

    /**
     * @brief Move the camera around the model and aim it at an offset point.
     * @param distance Distance from the model centre along the view direction.
     * @param pitch Vertical view angle, inverted before use.
     * @param yaw Horizontal view angle.
     * @param side Sideways offset of the look-at point.
     * @param height Vertical offset of the look-at point, inverted before use.
     */
    void orbit_camera(float distance, float pitch, float yaw, float side, float height);

    /**
     * @brief Replace the requests with fresh ones.
     * @param count Number of requests.
     */
    inline void allocate_requests(s32 count);

    u8 unk38[4];
    ResidentDecodeStream decode_stream;
    FieldVec4A model_position;
    u8* block_data[FIELD_ITEM_GRAPHIC_BLOCK_COUNT];
    s32 item_code;
    float rotation;
    LibUpdateListObject* display_list;
    LibLightList* lights;
    LibCamera* camera;
    LibTransform* look_at;
    LibScene* scene;
    LibTransformOwner* root;
    LibAnimation* animation;
    float start_delay;
    float animation_frame;
    s8 block_index;
    u8 cancelled : 1;
    bool hidden : 1;
    u8 hidden_changed : 1;
    u8 item_pending : 1;
    u8 unka5_4_7 : 4;
};

#endif
