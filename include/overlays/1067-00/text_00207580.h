#ifndef SO3_OVERLAYS_1067_00_TEXT_00207580_H
#define SO3_OVERLAYS_1067_00_TEXT_00207580_H

#include "types.h"
#include "overlays/1067-00/text_00202240.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Reset two words, store a float value and set a bit.
 * @param object Receiver to update.
 * @param value Integer converted to the float value.
 */
void func_002077B0(FieldState2C* object, int value);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/field_list.h"
#include "overlays/lib/animation.h"

/**
 * Keyed animation entry with vtable D_151240 in main data. It loads its
 * animation once the current object's unk90 has run out, then plays it.
 */
class FieldClass151240 : public FieldListObject
{
public:
    /**
     * @brief Start with no animation, waiting to load the given resource.
     * @param data Animation resource, aligned to 128 bytes when loaded.
     * @param key Key the owner looks this entry up by.
     */
    FieldClass151240(void* data, u32 key);

    /** @brief Destroy the animation. */
    virtual ~FieldClass151240();

    /** @brief Load the animation when it is due, then advance it until it ends. */
    virtual void update();

    LibAnimation* animation;
    void* data;
    float frame;
    u32 unk20;
    float unk24;
    u32 key;
    u8 playing : 1;
    u8 pending : 1;
};

/** Field list object that owns a node list and plays one animation, with vtable D_151260 in main data. */
class FieldClass151260 : public FieldListObject, public FieldClass1502A0
{
public:
    /** @brief Start with no animation, at frame zero. */
    FieldClass151260()
    {
        animation = 0;
        frame = 0.0f;
    }

    /** @brief Stop and destroy the animation, then release the listed nodes. */
    virtual ~FieldClass151260();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Update the listed nodes, then advance the animation frame. */
    virtual void update();

    /**
     * @brief Load an animation from a resource, bind it to a scene and start playing it.
     * @param data Animation resource, aligned to 128 bytes before use.
     * @param scene Scene the animation channels bind to.
     */
    void func_002078F0(void* data, void* scene);

    LibAnimation* animation;
    float frame;
};
#endif

#endif
