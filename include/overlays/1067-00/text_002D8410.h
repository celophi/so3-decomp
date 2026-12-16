#ifndef SO3_OVERLAYS_1067_00_TEXT_002D8410_H
#define SO3_OVERLAYS_1067_00_TEXT_002D8410_H

#include "types.h"
#include "overlays/1067-00/text_002D5260.h"

#include "overlays/1067-00/text_001DD3C0.h"

/** Partial 0x74-byte receiver whose byte at offset 0x70 contains state flags. */
struct FieldState2D9F80
{
    u8 unk00[0x70];
    u8 unk70_0_1 : 2;
    u8 unk70_2 : 1;
    u8 unk70_3_7 : 5;
};

#ifdef __cplusplus
class FieldClass15B800;
#else
typedef struct FieldClass15B800 FieldClass15B800;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Deactivate the object and release its batch entry.
 * @param object Object to deactivate.
 */
void func_002D84F0(FieldClass15B800* object);

/**
 * @brief Clear this object's active state and attached resources.
 * @param object Receiver to clear.
 */
void func_002D9730(FieldListObject* object);

/**
 * @brief Load the system resource, then create whichever of the batch, container and widgets don't exist yet.
 * @param object Object to set up.
 */
void func_002D9990(FieldClass15B800* object);

/**
 * @brief Set state flag 2 on the object.
 * @param object Receiver whose flags are updated.
 */
void func_002D9F80(FieldState2D9F80* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"

/** Retained field attachment with a context callback. */
class FieldClass15B800 : public FieldListObject, public FieldClass1DD400
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass15B800();

    virtual ~FieldClass15B800();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Clear the attached resources, detach the object and delete it. */
    virtual void func_001DD7B0();

    virtual void update();

    /**
     * @brief Point every widget that wants it at the table entry's image.
     * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
     */
    virtual void func_001DDB30(void* arg);

    /** @brief Deactivate the object and release its batch entry. */
    inline void release_batch_entry();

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

#endif
