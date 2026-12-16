#ifndef SO3_OVERLAYS_1067_00_FIELD_CAMERA_H
#define SO3_OVERLAYS_1067_00_FIELD_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"

#ifdef __cplusplus
class FieldClass152410;
struct FieldVec4A;
class LibCamera;
class LibClass1745F0;
class LibTransform;
#else
typedef struct FieldClass152410 FieldClass152410;
typedef struct FieldVec4A FieldVec4A;
typedef struct LibCamera LibCamera;
typedef struct LibClass1745F0 LibClass1745F0;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param camera Camera owning the effect.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void func_00225550(FieldClass152410* camera, u32 count, float acceleration);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Field context owner with an owned child and an initial position. */
class FieldClass152410 : public FieldListObject
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass152410();

    /** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
    virtual ~FieldClass152410();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Update this registered object. */
    virtual void update();

    /**
     * @brief Report whether another camera is about to take over.
     * @return True while a next camera is set.
     */
    bool is_switching() const
    {
        if (next_camera)
        {
            return true;
        }

        return false;
    }

    u8 unk14[0xC];
    FieldVec4A unk20;
    FieldClass1514D0 unk30;
    FieldClass150D00 unk250;
    LibClass1745F0* depth_of_field;
    float unk304;
    LibCamera* unk308;
    LibCamera* camera;
    LibTransform* transform;
    LibCamera* next_camera;
    char next_camera_name[0x11];
    u32 next_flags;
    float next_duration;
    float unk334;
    float unk338;
    float unk33c;
    float unk340;
    float unk344;
    float unk348;
    char unk34c[0x11];
    char camera_name[0x11];
    s8 unk36e;
    s8 unk36f;
    u8 unk370_0 : 1;
    u8 unk370_1 : 1;
    u8 unk370_2 : 1;
    u8 unk370_3 : 1;
    u8 unk370_4 : 1;
    u8 unk370_5_7 : 3;
    u8 unk371[0xF];
};
#endif

#endif
