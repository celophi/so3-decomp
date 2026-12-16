#ifndef SO3_OVERLAYS_1067_00_FIELD_TRANSITION_H
#define SO3_OVERLAYS_1067_00_FIELD_TRANSITION_H

#include "types.h"
#include "overlays/1067-00/glow_effects.h"

#ifdef __cplusplus

/** Field list object with a 50-tick delay, with vtable D_155540 in main data. */
class FieldClass155540 : public FieldListObject
{
public:
    /** @brief Start with a 50-tick delay, the flag clear and nothing attached. */
    FieldClass155540()
    {
        unk18 = 50.0f;
        unk1d_0 = 0;
        unk14 = 0;
    }

    virtual ~FieldClass155540();

    /**
     * @brief Report the list this object joins by default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Count down the delay and run the attached action. */
    virtual void update();

    FieldClass156E60* unk14;
    float unk18;
    u8 unk1c;
    u8 unk1d_0 : 1;
    u8 unk1d_1_7 : 7;
};
#endif

#endif
