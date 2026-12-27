#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3253-00/effects/shock_wave_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/cure_condition.h"
#include "overlays/3253-00/magic/item_effect_object.h"
#include "overlays/3253-00/magic/item_effects_sub.h"

struct Battle26F900Object;
struct Battle396210Object;

extern u8 D_16BC70[];

void* func_00276C40(Battle26F900Object* self, s16 value);

void func_478A00(void* object, s32 flags);

/**
 * @brief Check whether an effect is over.
 * @param object Effect to check, or null.
 * @return Nonzero if the effect is over or missing.
 */
static inline u8 is_effect_finished(const BattleModelEffect* object)
{
    if (object != 0)
    {
        return object->is_finished;
    }

    return 1;
}

/**
 * @brief Run the spell Acid Rain. It ends when the effect is over; the caster is free after 60 ticks.
 */
void BattleMagicScript::update_acid_rain_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            create_magic_start_rings(1.0f);
            create_acid_rain();
            step = 1;
            break;
        case 1:
            if (is_effect_finished((const BattleModelEffect*)effects[0].effect))
            {
                step = 2;

                if (effects[0].effect != 0)
                {
                    g_battle->app->effects->remove(effects[0].pool, effects[0].slot);
                    effects[0].effect = 0;
                }
            }

            break;
        case 2:
            if (state.is_caster_free != 0)
            {
                state.is_finished = 1;
                file_data = 0;
                state.is_running = 0;
            }

            break;
        default:
            step = 2;
            break;
        }

        if (state.is_caster_free == 0)
        {
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}

struct Battle394C80Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x34];
};

struct Battle394C80Object2
{
    u8 unk00[0x920];
    Battle394C80Object* unk920;
};

struct Battle394C80ObjectInit : Battle394C80Object
{
    Battle394C80ObjectInit(Battle394C80Object2* self)
    {
        func_0038FA50((Battle396210Object*)this, self);
    }

    ~Battle394C80ObjectInit();
};

struct Battle394C80ObjectMade : Battle394C80ObjectInit
{
    Battle394C80ObjectMade(Battle394C80Object2* self) : Battle394C80ObjectInit(self)
    {
        unk00 = (s32)D_16BC70;
        unk0f = 130;
    }
};

/**
 * @brief Make the entry that prepares the drawing of the ring model and keep it in the model.
 * @param self Ring model.
 */
void attach_magic_start_ring_entry(Battle394C80Object2* self)
{
    Battle394C80Object* entry = new (274, g_wave_object_h_name) Battle394C80ObjectMade(self);

    self->unk920 = entry;
}

/**
 * @brief Destroy the entry of a shock wave model, and free its memory when asked.
 * @param object Entry to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_0038E510(void* object, s16 count)
{
    if (object != 0)
    {
        *(void**)object = D_16DFE0;

        if (object != 0)
        {
            *(void**)object = D_16BC50;

            if (object != 0)
            {
                *(void**)object = D_1589A0;
                func_478A00(object, 0);
            }
        }

        if (count > 0)
        {
            operator delete(object);
        }
    }

    return object;
}

/**
 * @brief Answer zero for the ring models.
 * @param object Not used.
 * @return Always zero.
 */
s32 func_0038E590(void* object)
{
    return 0;
}

/**
 * @brief Destroy the base of the model entries, and free its memory when asked.
 * @param object Entry to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_0038E5C0(void* object, s16 count)
{
    if (object != 0)
    {
        *(void**)object = D_16BC50;

        if (object != 0)
        {
            *(void**)object = D_1589A0;
            func_478A00(object, 0);
        }

        if (count > 0)
        {
            operator delete(object);
        }
    }

    return object;
}

/**
 * @brief Destroy the entry of a magic ring model, and free its memory when asked.
 * @param object Entry to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_0038E630(void* object, s16 count)
{
    if (object != 0)
    {
        *(void**)object = D_16BC70;

        if (object != 0)
        {
            *(void**)object = D_16DFE0;

            if (object != 0)
            {
                *(void**)object = D_16BC50;

                if (object != 0)
                {
                    *(void**)object = D_1589A0;
                    func_478A00(object, 0);
                }
            }
        }

        if (count > 0)
        {
            operator delete(object);
        }
    }

    return object;
}

/**
 * @brief Do nothing.
 * @param object Not used.
 */
void func_0038E6C0(void* object)
{
}

/**
 * @brief Answer one for the entries of the ring models.
 * @param object Not used.
 * @return Always one.
 */
s32 func_0038E6D0(void* object)
{
    return 1;
}

/**
 * @brief Answer five for the entries of the ring models.
 * @param object Not used.
 * @return Always five.
 */
s32 func_0038E6E0(void* object)
{
    return 5;
}

/**
 * @brief Answer one for the item effects.
 * @param object Not used.
 * @return Always one.
 */
s32 func_0038E6F0(void* object)
{
    return 1;
}

// TODO: These look like compiler this-adjusting thunks written out by hand. With C++ exceptions on they get a
// stack frame instead of the original tail jump, so they only match with exceptions off.
#pragma exceptions off

/**
 * @brief Destroy the dark circle through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_0038E790(void* object, s16 count)
{
    return func_0038A910((Battle391CC0Object2*)((u8*)object - 0x290), count);
}

/** Return func_00383530's result for the adjusted object and count. */

/** Return func_00383530's result for the adjusted object and count. */

/** Return func_003821C0's result for the adjusted object and count. */

/** Return func_003821C0's result for the adjusted object and count. */

/**
 * @brief Destroy the effect through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_0038E9D0(void* object, s16 count)
{
    return func_00276C40((Battle26F900Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Destroy the item blast that hits everybody through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_0038EA00(void* object, s16 count)
{
    return func_00368930((Battle375600Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Destroy the item blast that hits enemies through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_0038EA10(void* object, s16 count)
{
    return func_00368CB0((Battle375980Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Apply the damage of an item blast to an actor, called through the part that tests the range.
 * @param hit_part Range part of the blast.
 * @param actor Actor in reach.
 */
void func_0038EA20(void* hit_part, void* actor)
{
    apply_item_blast_hit((u8*)hit_part - 0x470, actor);
}

/**
 * @brief Destroy the status blast of an item through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_0038EA40(void* object, s16 count)
{
    return func_00367F50((Battle374BB0Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Poison or stun an actor with an item blast, called through the part that tests the range.
 * @param hit_part Range part of the blast.
 * @param actor Actor in reach.
 */
void func_0038EA50(void* hit_part, void* actor)
{
    func_00369280((Battle376050Object7*)((u8*)hit_part - 0x470), actor);
}
