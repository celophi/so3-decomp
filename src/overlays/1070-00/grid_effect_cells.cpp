#include "include_asm.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/vector_inlines.h"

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

    if (particle_grid != 0 && particle_grid->user_count == 0)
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

// TODO: My guess is that the original file made a small grid somewhere: the game keeps its copies of the trail
// element's and the bit set's functions between the effects. Nothing calls this, so the linker drops it.
/**
 * @brief Allocate the storage of a small trail grid.
 * @param count Number of trail elements and of bits.
 * @param live_cells Receives the bit set.
 * @return The trail elements.
 */
LibTrailElement* field_effect_unused_trail_storage(s32 count, LibGridBitset** live_cells)
{
    *live_cells = new (0) LibGridBitset(count);
    return new (0) LibTrailElement[count];
}
