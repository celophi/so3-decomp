#ifndef SO3_OVERLAYS_1067_00_STATUS_DAMAGE_H
#define SO3_OVERLAYS_1067_00_STATUS_DAMAGE_H

#include "types.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/row_containers.h"

class FieldStatusPanel;
class ItemCreationClass1746A0;
class LibContainer;
struct LibObject174F20;
struct LibTextWidget;

void func_00218D80(FieldScriptCommandState* object, u32 word, float value);

/** Retained field attachment with a context callback. */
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

    u32 unk18;
    FieldClass15B770* unk1c;
    LibContainer* unk20;
    ItemCreationClass175110* widgets[4];
    LibTextWidget* texts[2];
    LibObject174F20* number;
    ItemCreationClass1746A0* clips[2];
    s32 unk48;
    float unk4c[4];
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    s32 entry_index;
    u8 active : 1;
    u8 unk70_1 : 1;
    u8 unk70_2 : 1;
    u8 unk70_3_7 : 5;
    u8 unk71[3];
};

#endif
