#ifndef SO3_OVERLAYS_1067_00_ANIMATION_ENTRIES_H
#define SO3_OVERLAYS_1067_00_ANIMATION_ENTRIES_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"

struct LibAnimation;

/**
 * Keyed animation entry with vtable D_151240 in main data. It loads its animation once the current object's
 * activation delay has run out, then plays it.
 */
class FieldKeyedAnimationEntry : public FieldListObject
{
public:
    /**
     * @brief Start with no animation, waiting to load the given resource.
     * @param data Animation resource, aligned to 128 bytes when loaded.
     * @param key Key the owner looks this entry up by.
     */
    FieldKeyedAnimationEntry(void* data, u32 key);

    /**
     * @brief Play the animation again from frame zero.
     * @param value Integer the entry stores as a float.
     */
    void restart(s32 value);

    /** @brief Destroy the animation. */
    virtual ~FieldKeyedAnimationEntry();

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

/** A map object's animation list: plays the map's own animation and keeps its keyed entries, vtable D_151260. */
class FieldMapAnimationList : public FieldListObject, public FieldUpdateList
{
public:
    /** @brief Start with no animation, at frame zero. */
    FieldMapAnimationList()
    {
        animation = 0;
        frame = 0.0f;
    }

    /** @brief Stop and destroy the animation, then release the listed nodes. */
    virtual ~FieldMapAnimationList();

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
    void load_and_play_animation(void* data, void* scene);

    LibAnimation* animation;
    float frame;
};

#endif
