#ifndef SO3_OVERLAYS_1067_00_TEXT_002541F0_H
#define SO3_OVERLAYS_1067_00_TEXT_002541F0_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 func_00254BD0(void* camera);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"

/** Camera controller retained by the field context. */
class FieldClass1537C0 : public FieldListObject, public FieldClass1DD400
{
public:
    FieldClass1537C0();

    virtual ~FieldClass1537C0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach from the owning list and queue the object for release. */
    virtual void func_001DD7B0();

    /** @brief Update the camera. */
    virtual void update();

    /**
     * @brief Handle the FieldClass1DD400 request.
     * @param arg Request argument.
     */
    virtual void func_001DDB30(void* arg);

    class LibClass1726C0* unk18;
    class LibClass172630* unk1c;
    float unk20;
    float unk24;
    class FieldClass153E00* menu;
    s32 unk2c;
    u32 unk30;
    u32 unk34;
    u8 unk38[4];
    u32 unk3c;
    u32 unk40;
    s32 unk44[3];
    s8 unk50;
    u8 unk51_0 : 1;
    u8 unk51_1 : 1;
    u8 unk51_2 : 1;
    u8 unk51_3 : 1;
    u8 unk51_4 : 1;
    u8 unk51_5 : 1;
    u8 unk51_6 : 1;
    u8 unk51_7 : 1;
    u8 unk52_0 : 1;
    u8 unk52_1_7 : 7;
    u8 unk53;
};
#endif

#ifdef __cplusplus
extern "C"
{
    void func_00254230(void* object, s32 first, s32 second, float third);
}
#endif

#endif
