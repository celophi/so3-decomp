#ifndef SO3_OVERLAYS_1067_00_STATUS_DAMAGE_H
#define SO3_OVERLAYS_1067_00_STATUS_DAMAGE_H

#include "types.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/row_containers.h"

class FieldScript;
class FieldStatusPanel;
class LibScissorWidget;
class LibContainer;
struct LibNumberWidget;
struct LibTextWidget;

void recover_party(FieldScript* object, u32 word, float value);

/** Notices of the status panel: FieldStatusPanel::widgets and notice_timers index. */
enum FieldStatusNotice
{
    STATUS_NOTICE_INVENTION = 0,
    STATUS_NOTICE_SHOP_DELIVERY = 1,
    STATUS_NOTICE_SIGNED_INVENTION = 2,
    STATUS_NOTICE_INVENTOR_MET = 3,
    STATUS_NOTICE_COUNT = 4
};

/**
 * Field status panel: runs the party's timed field effects such as poison damage while walking, and slides in up to
 * four notices, one of them with a Fol amount.
 */
class FieldStatusPanel : public FieldListObject, public FieldCallback
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldStatusPanel();

    virtual ~FieldStatusPanel();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Clear the attached resources, detach the object and delete it. */
    virtual void release();

    virtual void update();

    /**
     * @brief Point every widget that wants it at the table entry's image.
     * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
     */
    virtual void on_notify(void* arg);

    /** @brief Deactivate the object and release its batch entry. */
    inline void release_batch_entry();

    /**
     * @brief Load the system resource, then create whichever of the batch, container and widgets don't exist yet.
     */
    void create_widgets();

    /** @brief Ask the panel to rebuild its widgets on the next update. */
    void request_rebuild();

    /** @brief Clear the panel's active state and release its batch, container, widgets and system slot. */
    void release_status_widgets();

    u32 unk18;
    FieldImageUploadBatch* upload_batch;
    LibContainer* container;
    LibImageWidget* widgets[STATUS_NOTICE_COUNT];
    LibTextWidget* texts[2];
    LibNumberWidget* number;
    LibScissorWidget* clips[2];
    s32 system_slot;
    float notice_timers[STATUS_NOTICE_COUNT];
    float resume_delay;
    float poison_timer;
    float factor_133_timer;
    float factor_142_timer;
    s32 entry_index;
    u8 active : 1;
    u8 needs_image_entry : 1;
    u8 rebuild_widgets : 1;
#ifdef SO3_FIELD_1070
    u8 creation_fast_forward : 1;
    u8 unk70_4_7 : 4;
#else
    u8 unk70_3_7 : 5;
#endif
    u8 unk71[3];
};

#endif
