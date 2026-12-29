#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "main/resident_data.h"
#include "overlays/1067-00/occluder_manager.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene_objects.h"

extern const char g_fld_occluder_manager_cpp_name[];

/**
 * @brief Detach and destroy a node's renderer occluder, if there is one.
 * @param node Node owning the occluder.
 */
static inline void drop_occluder(FieldOccluder* node)
{
    if (node->occluder != 0)
    {
        lib_object_detach_owner(node->occluder);
        node->occluder->destroy();
        node->occluder = 0;
    }
}

/** @brief Detach and destroy the renderer occluder, if there is one. */
void FieldOccluder::release_renderer_occluder()
{
    drop_occluder(this);
}

/**
 * @brief Create the node's occluder, place it and add it to the renderer's occluder list.
 * @param node Node receiving the occluder.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param one_sided Whether the occluder hides anything only when seen from its front.
 */
static inline void create_occluder(FieldOccluder* node, const LibVector4* translation,
                                   const LibVector4* orientation, float half_width, float half_depth, u8 one_sided)
{
    node->occluder = new (89, g_fld_occluder_manager_cpp_name) LibOccluder;

    if (node->occluder != 0)
    {
        node->occluder->set_translation_vector(translation);
        node->occluder->set_orientation(orientation);
        node->occluder->half_width = half_width;
        node->occluder->half_depth = half_depth;
        node->occluder->one_sided = one_sided;
        lib_occluder_update_corners(node->occluder);
        static_cast<LibRenderer*>(g_renderer)->occluders.append_node(node->occluder, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Create the node's occluder and remember its placement.
 * @param id Id a script removes the occluder by.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param one_sided Whether the occluder hides anything only when seen from its front.
 */
void FieldOccluder::build_occluder(s32 id, const LibVector4* translation, const LibVector4* orientation, float half_width, float half_depth, u8 one_sided)
{
    create_occluder(this, translation, orientation, half_width, half_depth, one_sided);
    this->id = id;
    copy_vector(&this->translation, translation);
    copy_vector(&this->orientation, orientation);
    this->half_width = half_width;
    this->half_depth = half_depth;
    this->one_sided = one_sided;
}

/** @brief Rebuild every listed occluder's renderer occluder from its remembered placement. */
void FieldOccluderList::rebuild_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);
        create_occluder(current, &current->translation, &current->orientation, current->half_width,
                        current->half_depth, current->one_sided);
    }
}

/** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
void FieldOccluderList::release_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);

        drop_occluder(current);
    }
}

/**
 * @brief Detach and release every listed occluder with the given id.
 * @param id Id to remove.
 */
void FieldOccluderList::release_by_id(s32 id)
{
    FieldOccluder* node;
    FieldOccluder* current = static_cast<FieldOccluder*>(list_head()->next);

    for (;;)
    {
        node = current;

        if (current == 0 || list_head() == current)
        {
            break;
        }

        current = current->get_next();

        if (id == node->id)
        {
            lib_object_detach_owner(node);
            node->release();
        }
    }
}
