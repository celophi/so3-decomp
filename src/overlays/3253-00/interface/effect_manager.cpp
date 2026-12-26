#include "main/resident_data.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/renderer.h"

extern const char D_3E0E70[];
extern const char D_3E0E90[];
extern const char D_3E0EB0[];
extern const char D_3E0EE0[];
extern u16 D_3DCFE8[];

void func_004D91E0(LibScreenText* text, u32 color, s32 width, s32 height);

void func_459DB0(void* object);

/**
 * @brief Count the slots of a pool that are not in use.
 * @param pool Pool, 0 to 4.
 * @return Number of free slots.
 */
s32 BattleEffectManager::count_free_slots(s32 pool)
{
    const BattleGridBitset* slots = &used_slots[pool];
    LibListObject** objects = effects[pool];
    s32 free_count = 0;

    for (s32 slot = 0; slot < slots->count; slot++)
    {
        if (objects[slot] == 0 && slots->test(slot) == 0)
        {
            free_count++;
        }
    }

    return free_count;
}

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
    if (pool >= 0 && pool <= 4 && serial > -1 && slot >= 0 && slot < D_3DCFE8[pool] && used_slots[pool].test(slot) && serial == serials[pool][slot])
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

    if (slot < 0 || D_3DCFE8[pool] <= slot)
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
    records_caller = 0;
    return add(effect, list_kind, pool);
}

/**
 * @brief Put an object at the start of a list.
 * @param list List to change.
 * @param object Object to put in.
 * @param kind Kind of the node.
 */
static inline void insert_node_first(LibUpdateList* list, void* object, s32 kind)
{
    void* position = list;
    list->insert_node_after(position, object, kind);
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
    return_address = ee_get_return_address();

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
            insert_node_first(g_renderer, effect, -1);
        }
        else
        {
            g_renderer->append_node(effect, -1);
        }
    }
    else if (inserts_first)
    {
        insert_node_first(g_update_list, effect, -1);
    }
    else
    {
        g_update_list->append_node(effect, -1);
    }

    if (records_caller)
    {
        return_addresses[pool][slot] = return_address;
    }

    records_caller = 1;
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
        return_addresses[pool][slot] = 0;
    }
}

/** @brief Release the resources of an image model and queue it for deletion. */
void LibImageModel::destroy()
{
    func_459DB0((u8*)this + 0x5A4);
    LibColorModel::destroy();
}

/**
 * @brief Look for an effect that is still in use.
 * @param manager Effect manager.
 * @param has_leak Set when there is one.
 */
static inline void find_effect_leak(BattleEffectManager* manager, bool& has_leak)
{
    for (s32 pool = 0; pool < BattleEffectManager::POOL_COUNT; pool++)
    {
        const BattleGridBitset* slots = &manager->used_slots[pool];
        LibListObject** objects = manager->effects[pool];

        for (s32 slot = 0; slot < slots->count; slot++)
        {
            if (objects[slot] != 0 && slots->test(slot) != 0 && manager->return_addresses[pool][slot] != 0)
            {
                has_leak = true;
                return;
            }
        }
    }
}

/** @brief When effects are left at the end of a battle, list them with the address that created each until a button is pressed. */
void BattleEffectManager::check_leaks()
{
    char text[128];
    bool has_leak = false;
    find_effect_leak(this, has_leak);

    if (has_leak)
    {
        g_program_running = 0;
        g_display->set_output(true, false);
        g_display->set_clear_color(0, 0x10, 0x68, 0x48);
        s32 frame = 0;
        bool is_done;

        do
        {
            is_done = false;
            g_display->flip(frame, g_packet_queue);
            frame++;
            lib_packet_queue_sync(g_packet_queue, 0);
            lib_begin_frame_packet();
            ((LibScreenText*)g_screen_text)->begin(0x20, 0x20);
            func_004D91E0((LibScreenText*)g_screen_text, 0x80808040, 0x10, 0x10);
            func_004D9590((LibScreenText*)g_screen_text, D_3E0E70);
            func_004D91E0((LibScreenText*)g_screen_text, 0x80404080, 0x16, 0x16);
            func_004D9590((LibScreenText*)g_screen_text, D_3E0E90);
            func_004D91E0((LibScreenText*)g_screen_text, 0x80808080, 0x12, 0x11);

            for (s32 pool = 0; pool < POOL_COUNT; pool++)
            {
                const BattleGridBitset* slots = &used_slots[pool];
                LibListObject** objects = effects[pool];

                for (s32 slot = 0; slot < slots->count; slot++)
                {
                    if (objects[slot] != 0 && slots->test(slot) != 0)
                    {
                        s32 address = return_addresses[pool][slot];

                        if (address != 0)
                        {
                            sprintf(text, D_3E0EB0, pool, slot, address);
                            func_004D9590((LibScreenText*)g_screen_text, text);
                        }
                    }
                }
            }

            if (resident_pad_get_held(g_input_system, 0) & (PAD_CIRCLE | PAD_CROSS))
            {
                is_done = true;
            }

            FlushCache(0);
            resident_packet_submit(((LibScreenText*)g_screen_text)->packet, 0);
            lib_packet_queue_sync(g_packet_queue, 0);
            g_display->wait_for_field(frame);
        } while (!is_done);
    }

    g_program_running = 1;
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
        delete[] return_addresses[i];
        return_addresses[i] = 0;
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
        slots->resize(D_3DCFE8[i]);
        slots->clear();
        slots++;
        effects[i] = new (55, D_3E0EE0) LibListObject*[D_3DCFE8[i]];
        LibListObject** entry = effects[i];
        s32 slot = 0;

        // TODO: My guess is that this was a plain for loop; the compiler unrolls one, and the original isn't unrolled.
        if (slot < D_3DCFE8[i])
        {
            do
            {
                *entry = 0;
                slot++;
                entry++;
            } while (slot < D_3DCFE8[i]);
        }

        // TODO: My guess is that this was a plain serials[i]; that gives another instruction order here.
        u8* tables = (u8*)((s32)this + i * 4);
        *(s32**)(tables + 0x78) = new (63, D_3E0EE0) s32[D_3DCFE8[i]];
        return_addresses[i] = new (66, D_3E0EE0) s32[D_3DCFE8[i]];
        s32 k = 0;

        if (k < D_3DCFE8[i])
        {
            do
            {
                return_addresses[i][k] = 0;
                k++;
            } while (k < D_3DCFE8[i]);
        }
    }

    next_serial = 0;
    is_accepting = 1;
    inserts_first = 0;
    records_caller = 1;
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
