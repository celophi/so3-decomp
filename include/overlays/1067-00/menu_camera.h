#ifndef SO3_OVERLAYS_1067_00_MENU_CAMERA_H
#define SO3_OVERLAYS_1067_00_MENU_CAMERA_H

#include "types.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_runtime.h"

#ifdef __cplusplus
struct FieldEntryOwner293F0;
struct ResidentContext08;
#else
typedef struct FieldEntryOwner293F0 FieldEntryOwner293F0;
typedef struct ResidentContext08 ResidentContext08;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 func_00254BD0(void* camera);

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void func_00258170(struct ResidentContext08* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {

/**
 * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
 * @param loader Loader holding the current field object.
 * @param visible Nonzero shows the scene and clears the flag.
 */
void func_00258750(FieldClass153CD0* loader, s32 visible);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Clear bit 0 in inactive entries of a 26-entry array.
 * @param object Receiver holding the entry array.
 */
void func_002793F0(FieldEntryOwner293F0* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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

/** Partial input state with its held-button word. */
struct FieldInputWord
{
    u8 unk00[0x24];
    u32 held;
};

#endif
