#ifndef SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H
#define SO3_OVERLAYS_1067_00_ENEMY_ACTOR_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

#ifdef __cplusplus
class FieldClass152FE0;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass152FE0 FieldClass152FE0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Run the field update and report whether it succeeds.
 * @param object Receiver to update.
 * @param key Load key passed through to the base load.
 * @return 1 when the update succeeds; otherwise 0.
 */
s32 func_00239B80(void* object, s32 key);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * Partial 0x6A0-byte FieldClass152F00 with vtable D_152FE0 in main data. Its
 * constructor sets type bit 0x20. Overrides and new virtual slots are not
 * declared yet.
 */
class FieldClass152FE0 : public FieldClass152F00
{
public:
    /** @brief Clear the vectors and state, and set type bit 0x20. */
    FieldClass152FE0()
    {
        unk69d = 0;
        unk684 = 0;
        unk688 = 0.0f;
        unk680 = 3.4028235e38f;
        unk2e0 = 2;
        unk650.set(FieldVec4A(0.0f));
        unk660.set(FieldVec4A(0.0f));
        unk670.set(FieldVec4A(0.0f));
        unk690 = -1;
        unk694 = -1;
        unk69c = 0;
        unk69f_0 = 0;
        unk69f_1 = 0;
        unk69f_2 = 0;
        set_type_bits(0x20);
    }

    /** @brief Destroy the object, clearing the list at unk5d0 first. */
    virtual ~FieldClass152FE0();

    /**
     * @brief Update the actor, then while it can act: write its pending key and level back to its script record
     * once, and mark its animation.
     */
    virtual void update();

    FieldClass1502A0 unk5d0;
    u8 unk648[8];
    FieldVec4B unk650;
    FieldVec4B unk660;
    FieldVec4B unk670;
    float unk680;
    float unk684;
    float unk688;
    float unk68c;
    s32 unk690;
    s32 unk694;
    s32 unk698;
    u8 unk69c;
    u8 unk69d;
    u8 unk69e;
    u8 unk69f_0 : 1;
    u8 unk69f_1 : 1;
    u8 unk69f_2 : 1;
    u8 unk69f_3_7 : 5;
};
#endif

#endif
