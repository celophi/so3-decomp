#ifndef SO3_OVERLAYS_LIB_DISPLAY_MANAGER_H
#define SO3_OVERLAYS_LIB_DISPLAY_MANAGER_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/camera_context.h"

class LibDisplayManager;

/** 0x98-byte display manager with a list interface and secondary intrusive receiver. */
class LibDisplayManager : public LibUpdateList, public LibListObject
{
public:
    /** @brief Initialize the manager interfaces and current display. */
    LibDisplayManager();

    /** @brief Destroy both manager interfaces. */
    virtual ~LibDisplayManager();

    /**
     * @brief Report the manager type.
     * @return Manager type value.
     */
    virtual s32 get_default_list_kind();

    /** @brief Update the manager's intrusive receiver. */
    virtual void update();

    /**
     * @brief Turn the display's effect on or off and pick its level.
     * @param display Display the effect applies to.
     * @param enabled Nonzero to turn the effect on.
     * @param first_flag Passed to the display unchanged.
     * @param second_flag Passed to the display and kept here.
     * @param level Effect level; it picks the two scales passed to the display.
     * @param mask Passed to the display unchanged.
     */
    void set_display_effect(LibCameraContext* display, bool enabled, bool first_flag, bool second_flag, s32 level,
                            u32 mask);

    /** @brief Run LibCamera::func_004E1E70 on the current camera, if there is one. */
    void func_004DB0F0();

    /** @brief Queue the current camera, if there is one, for VIF1 DMA. */
    void submit_camera();

    /** @brief Set unk94 and write the current camera's matrices, if there is one. */
    void prepare_camera();

    /**
     * @brief Step the manager's current camera with Lib's two camera work buffers when the step is enabled.
     */
    void apply_screen_step();

    LibCameraContext* effect_display;
    LibListObject* current_display;
    u8 unk94;
    u8 effect_enabled;
    u8 unk96;
    u8 effect_level;
};

/** Update list that is also a list object (vtables D_00178F30 and D_00178F68 in main data); only its destructor is known. */
class LibUpdateListObject : public LibUpdateList, public LibListObject
{
public:
    /** @brief Start with nothing displayed and object kind bit 2 set. */
    inline LibUpdateListObject();

    /**
     * @brief Return the list kind.
     * @return Eight.
     */
    virtual s32 get_default_list_kind();

    /** @brief Update the display list. */
    virtual void update();

    virtual ~LibUpdateListObject();

    LibCameraContext* effect_display;
    LibListObject* current_display;
    u8 unk94;
    u8 effect_enabled;
    u8 unk96;
    s8 effect_level;
};

#endif
