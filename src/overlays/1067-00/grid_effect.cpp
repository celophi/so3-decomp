#include "include_asm.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_loader.h"

void FieldGrid::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
}

/**
 * @brief Do nothing: a plain grid has no trail samples to write.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output Trail sample records.
 * @param stamp Nonzero to write the particle size into the control records.
 */
void FieldGrid::fill_trail_samples(s32 capacity, void* output, u32 stamp)
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldEffect::get_default_list_kind()
{
    return 4;
}

void FieldEffect::release()
{
    lib_object_detach_owner(this);

    if (!released)
    {
        release_model_and_grid();
        resident_enqueue_object(g_resident_release_queues, this);
        released = 1;
    }
}

s32 FieldEffect::prewarm_step_count()
{
    return 300;
}

void FieldEffect::release_model_and_grid()
{
    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

// TODO: The game keeps its own copy of the Lib model's destroy here, next to the first field model handlers.
void LibImageModel::destroy()
{
    release_textures();
    LibColorModel::destroy();
}

void FieldEffect::restart()
{
    model_created = 0;
    prewarm_pending = prewarm;
}

void FieldEffect::clear_cells()
{
    if (particle_grid != 0)
    {
        particle_grid->get_live_cells()->clear();
    }
}

void FieldEffect::set_hidden(s32 hidden)
{
    if (image_model != 0)
    {
        if (hidden)
        {
            image_model->draw_flags |= LIB_DRAW_HIDDEN;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~LIB_DRAW_HIDDEN;
        }
    }
}

/**
 * @brief Report the cell features the emitters may fill in: every one.
 * @return The mask -1.
 */
u32 FieldGrid::feature_mask()
{
    return -1;
}

/** @brief Destroy the object. */
FieldParticleEffect::~FieldParticleEffect()
{
}

void FieldEffect::setup_model(LibImageModel* target)
{
}

void FieldEffect::emit_step()
{
}

FieldGridSubElement::FieldGridSubElement()
{
}

FieldGridSubElement::~FieldGridSubElement()
{
}

FieldGridBitset::~FieldGridBitset()
{
    if (!borrowed)
    {
        delete[] bits;
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldEffectList::get_default_list_kind()
{
    return 4;
}

/** @brief Release the listed objects, detach this node and queue it for release. */
void FieldEffectList::release()
{
    release_nodes();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the field node and its secondary list. */
FieldEffectList::~FieldEffectList()
{
}

/** @brief Make every listed effect create its model again on its next update. */
void FieldEffectList::reset_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->restart();
    }
}

/** @brief Retire every listed effect's grid cells. */
void FieldEffectList::clear_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->clear_cells();
    }
}

/**
 * @brief Release every listed effect: those kept on release only drop their model and grid, the rest are released.
 */
void FieldEffectList::release_objects()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        if (list_head() == node)
        {
            break;
        }

        FieldEffect* object = static_cast<FieldEffect*>(node);
        node = node->next;

        if (object->keep_on_release)
        {
            object->release_model_and_grid();
        }
        else
        {
            object->release();
        }
    }
}

/**
 * @brief Hide or show every listed effect's image model.
 * @param hidden Nonzero to hide the models.
 */
void FieldEffectList::set_objects_hidden(s32 hidden)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->set_hidden(hidden);
    }
}

/**
 * @brief Find the next listed object with a key.
 * @param key Key to look for.
 * @param after Object to continue after, or null to search from the start.
 * @return The object found, or null.
 */
FieldEffect* FieldEffectList::find_object(u32 key, FieldEffect* after)
{
    FieldListLinks* node;

    if (after == 0)
    {
        node = list_head();
    }
    else
    {
        node = after;
    }

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        if (key == static_cast<FieldEffect*>(node)->key)
        {
            return static_cast<FieldEffect*>(node);
        }
    }

    return 0;
}

/** @brief Update the listed objects while a field object is current and the context isn't paused. */
void FieldEffectList::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->loader->current_object == 0 || context->state_flags.menu_open || context->state_flags.battle_starting)
    {
        return;
    }

    update_nodes();
}

/**
 * @brief Report whether any grid cell is live.
 * @return One when a cell is live, otherwise zero.
 */
s32 FieldEffect::has_set_bits()
{
    if (particle_grid != 0)
    {
        FieldGridBitset* live_cells = particle_grid->get_live_cells();
        s32 words = live_cells->words;
        u64* word = live_cells->bits;

        for (s32 i = 0; i < words; i++, word++)
        {
            if (!*word)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/** @brief Create the model once a field object is current, then run the prewarm steps if they are pending. */
void FieldEffect::update()
{
    if (!model_created)
    {
        if (!g_field_context_ref->context->loader->current_object)
        {
            return;
        }

        create_model();
        model_created = 1;
    }

    if (prewarm_pending)
    {
        for (s32 i = 0; i < prewarm_step_count(); i++)
        {
            emit_step();

            if (image_model != 0)
            {
                image_model->update();
            }
        }

        prewarm_pending = 0;
    }
}

/**
 * @brief Create the grid and an image model drawing it, add the model to the renderer and set it up.
 * @return The image model.
 */
LibImageModel* FieldEffect::create_model()
{
    create_grid();
    image_model = new (0) LibImageModel;
    lib_image_model_hold(image_model, reinterpret_cast<LibGridBase*>(particle_grid));
    static_cast<LibRenderer*>(g_renderer)->append_node(image_model, -1);
    setup_model(image_model);
    return image_model;
}

FieldEffect::~FieldEffect()
{
    release_model_and_grid();
}

/** @brief Start with no model or grid and every state bit clear. */
FieldEffect::FieldEffect()
{
    image_model = 0;
    particle_grid = 0;
    prewarm_pending = 0;
    prewarm = 0;
    model_created = 0;
    released = 0;
    keep_on_release = 0;
}
