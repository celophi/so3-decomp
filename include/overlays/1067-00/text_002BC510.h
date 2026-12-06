#ifndef SO3_OVERLAYS_1067_00_TEXT_002BC510_H
#define SO3_OVERLAYS_1067_00_TEXT_002BC510_H

#include "overlays/1067-00/text_001DD3C0.h"


#ifdef __cplusplus
class LibCameraContext;

/** Owner of a display context whose byte at 0x09 reports readiness, with vtable D_159AA0 in main data. */
class FieldClass159AA0
{
public:
    LibCameraContext* display;
    u32 unk04;
    u8 unk08;
    u8 unk09;
    u32 unk0c;

    /** @brief Start with no display and every state clear. */
    FieldClass159AA0();

    /** @brief Delete the display. */
    virtual ~FieldClass159AA0();
};

/** Partial Field object with vtable D_159A80 in main data. */
class FieldClass159A80 : public FieldListObject
{
public:
    virtual ~FieldClass159A80();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the object for release instead of deleting it. */
    virtual void func_001DD7B0();

    /** @brief Reset the attached object's mode, then release this object. */
    virtual void update();

    void* unk14;
    u16 unk18;
};

extern "C" {
#endif

/**
 * @brief Apply a mode to the object.
 * @param object Object to update.
 * @param mode Mode value; zero and one select different updates.
 */
void func_002BC650(void* object, u16 mode);

/**
 * @brief Apply the requested state when the global receiver is available.
 * @param object Caller receiver; unused by the imported routine.
 * @param enabled State passed to the imported routine.
 * @return True when the global receiver is available.
 */
bool func_002BC610(void* object, bool enabled);

#ifdef __cplusplus
}
#endif

#endif
