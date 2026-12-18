#include "include_asm.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/grid_effect.h"

void FieldGrid::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
}

void FieldGrid::func_002729B0()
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

    if (!unk20_3)
    {
        func_slot28();
        resident_enqueue_object(g_resident_release_queues, this);
        unk20_3 = 1;
    }
}

s32 FieldEffect::func_slot24()
{
    return 300;
}

void FieldEffect::func_slot28()
{
    if (unk18 != 0)
    {
        func_0046B3F0(unk18);

        if (unk18 != 0)
        {
            unk18->destroy();
            unk18 = 0;
        }
    }

    if (unk1c != 0 && unk1c->unk08 == 0)
    {
        delete unk1c;
        unk1c = 0;
    }
}

// TODO: The game keeps its own copy of the Lib model's destroy here, next to the first field model handlers.
void LibObject1751A0::destroy()
{
    release_textures();
    LibColorModel::destroy();
}

void FieldEffect::func_slot2c()
{
    unk20_2 = 0;
    unk20_0 = unk20_1;
}

void FieldEffect::func_slot38()
{
    if (unk1c != 0)
    {
        unk1c->func_slot30()->clear();
    }
}

void FieldEffect::func_slot3c(s32 enabled)
{
    if (unk18 != 0)
    {
        if (enabled)
        {
            unk18->draw_flags |= 1;
        }
        else
        {
            unk18->draw_flags = unk18->draw_flags & ~1;
        }
    }
}

s32 FieldGrid::selected_cell()
{
    return -1;
}

/** @brief Destroy the object. */
FieldParticleEffect::~FieldParticleEffect()
{
}

void FieldEffect::func_slot1c(LibObject1751A0* target)
{
}

void FieldEffect::func_slot20()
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
    if (!unk0C)
    {
        delete[] unk08;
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

/** @brief Run every listed object's slot 0x2C handler. */
void FieldEffectList::reset_objects()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->func_slot2c();
    }
}

/** @brief Run every listed object's slot 0x38 handler. */
void FieldEffectList::clear_objects()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->func_slot38();
    }
}

/** @brief Release every listed object: flagged ones through slot 0x28, the rest through their release handler. */
void FieldEffectList::release_objects()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        FieldEffect* object = static_cast<FieldEffect*>(node);
        node = node->next;

        if (object->unk20_4)
        {
            object->func_slot28();
        }
        else
        {
            object->release();
        }
    }
}

/**
 * @brief Pass a flag to every listed object's slot 0x3C handler.
 * @param enabled Flag to pass.
 */
void FieldEffectList::enable_objects(s32 enabled)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->func_slot3c(enabled);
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
        node = reinterpret_cast<FieldListLinks*>(&sentinel);
    }
    else
    {
        node = after;
    }

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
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
 * @brief Report whether any bit of the attached shape's bitset is set.
 * @return One when a bit is set, otherwise zero.
 */
s32 FieldEffect::has_set_bits()
{
    if (unk1c != 0)
    {
        FieldGridBitset* bits = unk1c->func_slot30();
        s32 words = bits->unk04;
        u64* word = bits->unk08;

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

/** @brief Create the linked object once the field has a current object, then run the queued steps. */
void FieldEffect::update()
{
    if (!unk20_2)
    {
        if (!g_field_context_ref->context->loader->current_object)
        {
            return;
        }

        func_slot34();
        unk20_2 = 1;
    }

    if (unk20_0)
    {
        for (s32 i = 0; i < func_slot24(); i++)
        {
            func_slot20();

            if (unk18 != 0)
            {
                unk18->update();
            }
        }

        unk20_0 = 0;
    }
}

/**
 * @brief Create the grid, then a Lib image model on it, add the model to the renderer and set it up.
 * @return The linked object.
 */
LibObject1751A0* FieldEffect::func_slot34()
{
    func_slot30();
    unk18 = new (0) LibObject1751A0;
    func_0046B480(unk18, reinterpret_cast<LibGridBase*>(unk1c));
    static_cast<LibRenderer*>(g_renderer)->append_node(unk18, -1);
    func_slot1c(unk18);
    return unk18;
}

FieldEffect::~FieldEffect()
{
    func_slot28();
}

/** @brief Start with no target or owner and every state bit clear. */
FieldEffect::FieldEffect()
{
    unk18 = 0;
    unk1c = 0;
    unk20_0 = 0;
    unk20_1 = 0;
    unk20_2 = 0;
    unk20_3 = 0;
    unk20_4 = 0;
}
