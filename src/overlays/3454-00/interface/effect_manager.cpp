#include "main/resident_data.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/renderer.h"

extern u16 D_3DC8C8[];

/**
 * @brief Attach the effects of a model to its root again, after the root was exchanged.
 * @param model Model that owns the effects.
 */
void BattleEffectManager::reattach_model_effects(BattleModelObject* model)
{
    const BattleGridBitset* slots = &used_slots[MODEL_EFFECT_POOL];
    s32 count = slots->count;

    for (s32 i = 0; i < count; i++)
    {
        if (slots->test(i))
        {
            BattleModelObject* effect = (BattleModelObject*)effects[MODEL_EFFECT_POOL][i];

            if (effect != 0 && effect->holder == model)
            {
                effect->model->linked = model->model;
                effect->model->func_00473E20();
            }
        }
    }
}

/**
 * @brief Check whether a slot still holds the effect that was put there.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 * @param serial Serial number the effect got.
 * @return Whether the slot is in use and has that serial number.
 */
u8 BattleEffectManager::is_loaded(s32 pool, s32 slot, s32 serial)
{
    if (pool >= 0 && pool <= 4 && serial > -1 && slot >= 0 && slot < D_3DC8C8[pool] && used_slots[pool].test(slot) && serial == serials[pool][slot])
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Read the serial number of a slot, to notice later when the slot has been given to another effect.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 * @return Serial number, or -1 for a bad pool or slot.
 */
s32 BattleEffectManager::get_serial(s32 pool, s32 slot)
{
    if (pool < 0 || pool >= POOL_COUNT)
    {
        return -1;
    }

    if (slot < 0 || D_3DC8C8[pool] <= slot)
    {
        return -1;
    }

    return serials[pool][slot];
}

/**
 * @brief Add an effect that outlives a battle, so the debug build's leak check has to ignore it.
 * @param effect Effect.
 * @param list_kind Zero for the renderer's list, else the update list.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1.
 */
s32 BattleEffectManager::add_without_leak_check(void* effect, s32 list_kind, s32 pool)
{
    return add(effect, list_kind, pool);
}

/**
 * @brief Put an effect into a pool and into the list that runs it.
 * @param effect Effect.
 * @param list_kind Zero for the renderer's list, else the update list; the image model pool always uses the renderer's.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1 when the pool is full or the manager takes no effects.
 */
s32 BattleEffectManager::add(void* effect, s32 list_kind, s32 pool)
{
    if (!is_accepting)
    {
        return -1;
    }

    u32 slot = find_free_slot(pool);

    if (slot == -1)
    {
        return -1;
    }

    if (pool == IMAGE_MODEL_POOL || list_kind == 0)
    {
        if (inserts_first)
        {
            g_renderer->insert_node_after(g_renderer, effect, -1);
        }
        else
        {
            g_renderer->append_node(effect, -1);
        }
    }
    else if (inserts_first)
    {
        g_update_list->insert_node_after(g_update_list, effect, -1);
    }
    else
    {
        g_update_list->append_node(effect, -1);
    }

    effects[pool][slot] = (LibListObject*)effect;
    used_slots[pool].set_bit(slot);
    serials[pool][slot] = next_serial;
    next_serial = (next_serial + 1) & 0x7FFFFFFF;
    return slot;
}

/**
 * @brief Find a slot of a pool that is not in use.
 * @param pool Pool, 0 to 4.
 * @return Slot, or -1 when the pool is full.
 */
s32 BattleEffectManager::find_free_slot(s32 pool)
{
    const BattleGridBitset* slots = &used_slots[pool];
    LibListObject** objects = effects[pool];
    s32 count = slots->count;

    for (s32 i = 0; i < count; i++)
    {
        if (objects[i] == 0 && slots->test(i) == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Take an effect out of its pool and delete it. An image model that is still used only loses one use.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 */
void BattleEffectManager::remove(s32 pool, u32 slot)
{
    BattleGridBitset* slots = &used_slots[pool];
    LibListObject** entry = &effects[pool][slot];

    if (*entry != 0)
    {
        if ((*entry)->owner == g_renderer)
        {
            if (pool == IMAGE_MODEL_POOL)
            {
                LibImageModel* model = (LibImageModel*)*entry;

                if (model->get_user_count() <= 0)
                {
                    model->destroy();
                }
                else
                {
                    model->release_user();
                }

                *entry = 0;
            }
            else if (*entry != 0)
            {
                (*entry)->destroy();
                *entry = 0;
            }
        }
        else if (*entry != 0)
        {
            (*entry)->detach_owner();
            (*entry)->destroy();
            *entry = 0;
        }

        slots->clear_bit(slot);
    }
}

/** @brief Release the resources of an image model and queue it for deletion. */
void LibImageModel::destroy()
{
    ((LibRenderResource*)((u8*)this + 0x5A4))->release_textures();
    LibColorModel::destroy();
}

/** @brief Remove the effects of all pools. */
void BattleEffectManager::remove_all()
{
    for (s32 i = 0; i < POOL_COUNT; i++)
    {
        remove_pool(i);
    }
}

/**
 * @brief Remove every effect of a pool.
 * @param pool Pool, 0 to 4.
 */
void BattleEffectManager::remove_pool(s32 pool)
{
    const BattleGridBitset* slots = &used_slots[pool];

    for (s32 i = 0; i < slots->count; i++)
    {
        if (slots->test(i))
        {
            remove(pool, i);
        }
    }
}

/** @brief Free the tables of the five pools. */
BattleEffectManager::~BattleEffectManager()
{
    for (s32 i = 0; i < POOL_COUNT; i++)
    {
        delete[] effects[i];
        effects[i] = 0;
        delete[] serials[i];
        serials[i] = 0;
    }
}

/** @brief Free the bits. */
BattleGridBitset::~BattleGridBitset()
{
    if (!borrowed)
    {
        delete[] bits;
    }
}

/** @brief Start with five empty pools. */
BattleEffectManager::BattleEffectManager()
{
    BattleGridBitset* slots = used_slots;

    for (s32 i = 0; i < POOL_COUNT; i++)
    {
        slots->resize(D_3DC8C8[i]);
        slots->clear();
        slots++;
        effects[i] = new (0) LibListObject*[D_3DC8C8[i]];
        LibListObject** entry = effects[i];
        s32 slot = 0;

        // TODO: My guess is that this was a plain for loop; the compiler unrolls one, and the original isn't unrolled.
        if (slot < D_3DC8C8[i])
        {
            do
            {
                *entry = 0;
                slot++;
                entry++;
            } while (slot < D_3DC8C8[i]);
        }

        serials[i] = new (0) s32[D_3DC8C8[i]];
    }

    next_serial = 0;
    is_accepting = 1;
    inserts_first = 0;
    FlushCache(0);
}

/**
 * @brief Give the camera the renderer's extra full screen filter with its default colors, switched off.
 * @param renderer Renderer that owns the filter.
 * @param display Display the filter works on.
 * TODO: My guess is that the filter blurs or tints the picture during camera effects; I have not seen it in the game.
 */
void BattleCamera::set_up_camera_filter(LibRenderer* renderer, LibDisplay* display)
{
    LibClass1727E0* filter = (LibClass1727E0*)renderer->extra;
    filter->func_004209C0(8, 8);
    filter->display = display;
    filter->unk96 = 0;
    filter->unk99 = 0;
    filter->unkd8 = 0.8f;
    filter->unk11c = 0.18f;
    filter->unkb4 = 0x80C8406A;
    filter->unkb0 = 0x68806469;
    filter->unka0[0] = -0.7f;
    filter->unka0[1] = -1.9f;
    filter->unka0[2] = 0.7f;
    filter->unka0[3] = 0;
    filter->unk98 = 1;
    filter->unk9e = 1;
    filter->unkb8[0] = 0x808080;
    filter->unkdc[0] = 0;
    filter->unkfc[0] = -4.0f;
    g_renderer_extra_enabled = 0;
    hidden_actor_filter = (LibClass1727E0*)filter;
}
