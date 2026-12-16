#ifndef SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H
#define SO3_OVERLAYS_1067_00_CAMERA_SHAKE_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

#ifdef __cplusplus
struct FieldVec4A;
#else
typedef struct FieldVec4A FieldVec4A;
#endif

#ifdef __cplusplus
/** Partial FieldClass1507A0 object with vtable D_152E90 in main data. */
class FieldClass152E90 : public FieldClass1507A0
{
public:
    /** @brief Clear the queued object's state. */
    FieldClass152E90();

    virtual ~FieldClass152E90();

    /** @brief Clear the second vector, run one last step, then add this object to the resident queue. */
    virtual void func_001DD7B0();

    /** @brief Advance the object. */
    virtual void update();

    /** @brief Clear the four value pairs, both vectors and the word at 0x40. */
    void reset()
    {
        unk44 = unk48 = 0.0f;
        unk4c = unk50 = unk54 = unk58 = 0.0f;
        unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        unk30 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        unk40 = 0;
    }

    u8 unk1c[4];
    FieldVec4A unk20;
    FieldVec4A unk30;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    u8 unk64[0xC];
};
#endif

#endif
