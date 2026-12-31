#ifndef SO3_OVERLAYS_1067_00_OCCLUDER_MANAGER_H
#define SO3_OVERLAYS_1067_00_OCCLUDER_MANAGER_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/CharacterManager.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/vector.h"

class LibOccluder;

/**
 * Occluder a script placed on the map: owns the renderer object that hides what is behind it, and keeps the placement so
 * the object can be rebuilt.
 */
class FieldOccluder : public FieldListObject
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /** @brief Start with no occluder and no id. */
    FieldOccluder()
    {
        occluder = 0;
        id = -1;
    }

    virtual ~FieldOccluder();

    /** @brief Drop the renderer occluder, then detach and delete the node. */
    virtual void release();

    /** @brief Detach and destroy the renderer occluder, if there is one. */
    void release_renderer_occluder();

    /**
     * @brief Create the node's occluder and remember its placement.
     * @param id Id a script removes the occluder by.
     * @param translation Occluder position.
     * @param orientation Occluder rotation quaternion.
     * @param half_width Half the occluder's width.
     * @param half_depth Half the occluder's depth.
     * @param one_sided Whether the occluder hides anything only when seen from its front.
     */
    void build_occluder(s32 id, const LibVector4* translation, const LibVector4* orientation, float half_width, float half_depth, u8 one_sided);

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldOccluder* get_next()
    {
        return static_cast<FieldOccluder*>(next);
    }

    LibVector4 translation;
    LibVector4 orientation;
    LibOccluder* occluder;
    s32 id;
    float half_width;
    float half_depth;
    u8 one_sided : 1;
};

/** The map's occluders. Their renderer objects can be dropped and rebuilt while the list stays. */
class FieldOccluderList : public FieldUpdateList
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object)
    {
        lib_free(object);
    }

    FieldOccluderList()
    {
    }

    /** @brief Release the listed objects and destroy the inherited list. */
    virtual ~FieldOccluderList();

    /** @brief Rebuild every listed occluder's renderer occluder from its remembered placement. */
    void rebuild_occluders();

    /** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
    void release_occluders();

    /**
     * @brief Detach and release every listed occluder with the given id.
     * @param id Id to remove.
     */
    void release_by_id(s32 id);

    u8 unk78[4];
};

#endif
