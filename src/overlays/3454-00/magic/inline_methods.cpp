#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/effects/shock_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/acid_rain.h"
#include "overlays/3454-00/magic/cure_condition.h"
#include "overlays/3454-00/magic/item_effect_object.h"
#include "overlays/3454-00/magic/item_effects_sub.h"
#include "overlays/3454-00/magic/magic_start_effect.h"

class LibTransform;

struct Battle26F900Object;
struct Battle394A00Object2;
struct Battle396210Object;

extern u8 D_16BC70[];

void* func_0026F900(Battle26F900Object* self, s16 value);

void func_4A8E30(void* object, s32 flags);

struct Battle394A00Object3Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle394A00Object3
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
    u8 unkd6;
    Battle394A00Object3Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle394A00Object2* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle394A00Object2
{
    u8 unk00[0x1DD];
    u8 unk1dd;
};

static inline u8 is_finished(const Battle394A00Object2* object)
{
    if (object != 0)
    {
        return object->unk1dd;
    }

    return 1;
}

/**
 * @brief Run the spell Acid Rain. It ends when the effect is over; the caster is free after 60 ticks.
 * @param self Spell script.
 */
void update_acid_rain_spell(Battle394A00Object3* self)
{
    if (g_battle->status->pause_flags == 0)
    {

        switch (self->unk14)
        {
        case 0:
            create_magic_start_rings((BattleMagicScript*)self, 0, 1.0f);
            create_acid_rain((Battle394850Object4*)self);
            self->unk14 = 1;
            break;
        case 1:
            if (is_finished(self->unke0))
            {
                self->unk14 = 2;

                if (self->unke0 != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), self->unke6, self->unke4);
                    self->unke0 = 0;
                }
            }

            break;
        case 2:
            if (self->unkd6_bits.bit1 != 0)
            {
                self->unkd6_bits.bit4 = 1;
                self->unk50 = 0;
                self->unkd6_bits.bit0 = 0;
            }

            break;
        default:
            self->unk14 = 2;
            break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float time = self->unk18;
            time += D_1B6688;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = time;
        }
    }
}

/**
 * @brief Free the array of the settings, and the settings themselves when asked.
 * @param object Settings to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_00394B70(void* object, s16 count)
{
    AllocationOwner00394B70* settings = (AllocationOwner00394B70*)object;

    if (settings != 0)
    {
        settings->vtable = D_16BAE0;

        if (settings != 0)
        {
            settings->vtable = D_16BB00;

            if (settings->allocation != 0)
            {
                operator delete[]((u8*)settings->allocation - 0x10);
            }

            settings->allocation = 0;
        }

        if (count > 0)
        {
            operator delete(object);
        }
    }

    return object;
}

/**
 * @brief Get the place of the node that the line follows.
 * @return Position kept in the settings.
 */
void* BattleObjectTailSource::get_position()
{
    LibTransform* node = (LibTransform*)followed_object;

    if (!node->matrix_ready)
    {
        node->update_transform_matrix();
    }

    BattleModelObject* node_model = (BattleModelObject*)followed_object;
    position.x = node_model->rotation.w;
    position.y = node_model->velocity.w;
    position.z = node_model->unkb0.w;
    position.w = 1.0f;
    return &position.x;
}

/**
 * @brief Keep a tail line that follows an object fully visible.
 * @return Always one.
 */
float BattleObjectTailSource::get_opacity()
{
    return 1.0f;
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
    func_00396210((Battle396210Object*)this, self);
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
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void attach_magic_start_ring_entry(Battle394C80Object2* self)
{
    Battle394C80Object* entry = new (0) Battle394C80ObjectMade(self);

    self->unk920 = entry;
}

/**
 * @brief Destroy the entry of a shock wave model, and free its memory when asked.
 * @param object Entry to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_00394CE0(void* object, s16 count)
{
    if (object != 0)
    {
        *(void**)object = D_16DFE0;

        if (object != 0)
        {
            *(void**)object = D_16BC50;

            if (object != 0)
            {
                *(void**)object = D_15D380;
                func_4A8E30(object, 0);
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
s32 func_00394D60(void* object)
{
    return 0;
}

/**
 * @brief Destroy the base of the model entries, and free its memory when asked.
 * @param object Entry to destroy.
 * @param count Above zero to free the memory too.
 * @return The same pointer.
 */
void* func_00394D90(void* object, s16 count)
{
    if (object != 0)
    {
        *(void**)object = D_16BC50;

        if (object != 0)
        {
            *(void**)object = D_15D380;
            func_4A8E30(object, 0);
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
void* func_00394E00(void* object, s16 count)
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
                    *(void**)object = D_15D380;
                    func_4A8E30(object, 0);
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
void func_00394E90(void* object)
{
}

/**
 * @brief Answer one for the entries of the ring models.
 * @param object Not used.
 * @return Always one.
 */
s32 func_00394EA0(void* object)
{
    return 1;
}

/**
 * @brief Answer five for the entries of the ring models.
 * @param object Not used.
 * @return Always five.
 */
s32 func_00394EB0(void* object)
{
    return 5;
}

/**
 * @brief Answer one for the item effects.
 * @param object Not used.
 * @return Always one.
 */
s32 func_00394EC0(void* object)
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
void* func_00394F60(void* object, s16 count)
{
    return func_00391CC0((Battle391CC0Object2*)((u8*)object - 0x290), count);
}

/** Return func_0038BFD0's result for the adjusted object and count. */

/** Return func_0038BFD0's result for the adjusted object and count. */

/** Return func_0038ACD0's result for the adjusted object and count. */

/** Return func_0038ACD0's result for the adjusted object and count. */

/**
 * @brief Destroy the effect through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_003951A0(void* object, s16 count)
{
    return func_0026F900((Battle26F900Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Destroy the item blast that hits everybody through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_003951D0(void* object, s16 count)
{
    return func_00375600((Battle375600Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Destroy the item blast that hits enemies through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_003951E0(void* object, s16 count)
{
    return func_00375980((Battle375980Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Apply the damage of an item blast to an actor, called through the part that tests the range.
 * @param hit_part Range part of the blast.
 * @param actor Actor in reach.
 */
void func_003951F0(void* hit_part, void* actor)
{
    apply_item_blast_hit((u8*)hit_part - 0x480, actor);
}

/**
 * @brief Destroy the status blast of an item through a pointer to its owner part.
 * @param object Owner part of the object.
 * @param count Above zero to free the memory too.
 * @return The whole object.
 */
void* func_00395210(void* object, s16 count)
{
    return func_00374BB0((Battle374BB0Object*)((u8*)object - 0x290), count);
}

/**
 * @brief Poison or stun an actor with an item blast, called through the part that tests the range.
 * @param hit_part Range part of the blast.
 * @param actor Actor in reach.
 */
void func_00395220(void* hit_part, void* actor)
{
    func_00375F30((Battle376050Object7*)((u8*)hit_part - 0x480), actor);
}
