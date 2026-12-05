#ifndef SO3_OVERLAYS_1067_00_TEXT_00292D20_H
#define SO3_OVERLAYS_1067_00_TEXT_00292D20_H

#include "types.h"
#include "overlays/1067-00/text_001DD3C0.h"

/** Partial object whose word at 0x874 is the source FieldObject1573A0 hands on. */
struct FieldObject1573A0Source
{
    u8 unk00[0x874];
    void* unk874;
};

/** Listed field object that waits for a button press, then clears the field and hands over to a FieldClass15B860, with vtable D_1573A0 in main data. */
class FieldObject1573A0 : public FieldListObject, public FieldClass1DD400
{
public:
    /** @brief Start in state 0 with a five-tick delay, and mark the script as busy. */
    FieldObject1573A0();

    virtual ~FieldObject1573A0();

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void func_001DD7B0();

    /** @brief Run the delay, then the press, clear, hand-over and finish states. */
    virtual void update();

    /**
     * @brief Open the menu object on the camera controller and mark the hand-over as done.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Set the source and mark the field context as busy.
     * @param source Source object.
     */
    void set_source(FieldObject1573A0Source* source);

    FieldObject1573A0Source* source;
    float timer;
    float delay;
    s32 unk24;
    u8 state;
    u8 delay_done : 1;
    u8 handed_over : 1;
};

#endif
