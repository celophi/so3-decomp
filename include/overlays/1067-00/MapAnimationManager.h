#ifndef SO3_OVERLAYS_1067_00_MAP_ANIMATION_MANAGER_H
#define SO3_OVERLAYS_1067_00_MAP_ANIMATION_MANAGER_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/CharacterManager.h"

struct LibAnimation;

/** An extra animation of a map, which scripts start by its key. */
class FieldKeyedAnimationEntry : public FieldListObject
{
public:
    /**
     * @brief Wait to load an animation.
     * @param data Animation resource.
     * @param key Number that scripts start the animation by.
     */
    FieldKeyedAnimationEntry(void* data, u32 key);

    /**
     * @brief Play the animation from the start.
     * @param value Stored, but nothing reads it.
     */
    void restart(s32 value);

    /** @brief Destroy the animation. */
    virtual ~FieldKeyedAnimationEntry();

    /** @brief Load the animation once the map is active, then play it to its end. */
    virtual void update();

    /** @brief Reset every field, with no animation to load. */
    void clear()
    {
        frame = 0.0f;
        unk20 = 0;
        unk24 = 1.0f;
        animation = 0;
        playing = false;
        pending = false;
        key = 0;
        data = 0;
    }

    LibAnimation* animation;
    void* data;
    float frame;
    // TODO: I don't know what these two are for. The game sets them but never reads them.
    u32 unk20;
    float unk24;
    u32 key;
    u8 playing : 1;
    u8 pending : 1;
};

/** A map's own animation, and the list of its extra ones. */
class FieldMapAnimationList : public FieldListObject, public FieldUpdateList
{
public:
    /** @brief Start with no animation, at frame zero. */
    FieldMapAnimationList()
    {
        animation = 0;
        frame = 0.0f;
    }

    /** @brief Destroy the animation and release the entries. */
    virtual ~FieldMapAnimationList();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Update the entries, then advance the map's own animation. */
    virtual void update();

    /**
     * @brief Load the map's own animation and start playing it.
     * @param data Animation resource.
     * @param scene Scene that the animation moves.
     */
    void load_and_play_animation(void* data, void* scene);

    LibAnimation* animation;
    float frame;
};

#endif
