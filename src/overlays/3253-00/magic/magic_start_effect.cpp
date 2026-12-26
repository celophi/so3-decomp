#include "overlays/3253-00/magic/magic_start_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"

class BattleActor;

struct Battle3976C0Object2;

extern u8 D_16C9E0[];
extern u8 D_16686C[];
extern u8 D_1668B0[];

void* func_00390EE0(Battle3976C0Object2* self, s16 value);

float func_004E7600(void* object0, void* object1);

/**
 * @brief Show the spinning rings of a spell that starts. They face the way the caster does and their color depends on its side.
 * @param self Script of the spell.
 * @param delay Time before the rings appear.
 */
void create_magic_start_rings(BattleMagicScript* self, float delay)
{
    FieldVec4A facing;
    FieldVec4A position;
    BattleActor* owner = self->caster;
    func_004E7600((void*)((s32)owner->sound_emitter + 0x30), &facing);
    LibTransform* bone = (LibTransform*)owner->control_joint2;

    if (bone == 0)
    {
        func_115C20(60, D_3E88D0, 0x18A88, 0, 0, 0, 0);
    }

    if (bone->matrix_ready == 0)
    {
        bone->update_transform_matrix();
    }

    position.x = bone->transform.m[0][3];
    position.y = bone->transform.m[1][3];
    position.z = bone->transform.m[2][3];
    position.w = 1.0f;
    u32 color = 0xB0808080;
    u8 kind;

    if (owner->is_enemy == 0)
    {
        kind = 3;
    }
    else
    {
        kind = 1;
    }

    BattleMagicStartRing* ring = new (76, D_3E88D0) BattleMagicStartRing;

    if (ring != 0)
    {
        set_shared_texture((BattleBufferedModel*)ring, 0x18, kind);
        ring->copy_translation((LibVector4*)&position);
        ring->facing = facing;
        set_ring_shape((Battle3AE210Object*)ring, color, color, 70.0f, 40.0f, 0.0f);
        FieldVec4A angle;
        FieldVec4A speed;
        clear_vector((LibVector4*)&angle);
        clear_vector((LibVector4*)&speed);
        angle.z = 1.5707964f;
        ring->spin_velocity = angle;
        vu0_scale_xyz(&ring->spin_acceleration, &speed, 0.5f);
        ring->fade_in_rate = 0.055555556f;
        ring->unkac4 = 0.083333336f;
        ring->end_mode = 1;
        ring->end_limit = delay;
        bool added = false;

        if (ring->owner_slot08() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

            if (slot >= 0)
            {
                added = true;
                ring->pool = 2;
                ring->slot = slot;
            }
        }

        if (!added)
        {
            delete ring;
            FlushCache(0);
        }
    }

    BattleMagicStartRing* ring2 = new (111, D_3E88D0) BattleMagicStartRing;

    if (ring2 != 0)
    {
        ring2->segment_count = 0x20;
        set_shared_texture((BattleBufferedModel*)ring2, 0x18, kind);
        ring2->copy_translation((LibVector4*)&position);
        ring2->facing = facing;
        set_ring_shape((Battle3AE210Object*)ring2, color, color, 120.0f, 90.0f, 0.0f);
        FieldVec4A angle2;
        FieldVec4A speed2;
        clear_vector((LibVector4*)&angle2);
        clear_vector((LibVector4*)&speed2);
        angle2.z = -1.5707964f;
        ring2->spin_velocity = angle2;
        vu0_scale_xyz(&ring2->spin_acceleration, &speed2, 0.5f);
        ring2->fade_in_rate = 0.055555556f;
        ring2->unkac4 = 0.083333336f;
        ring2->end_mode = 1;
        ring2->end_limit = delay;
        bool added2 = false;

        if (ring2->owner_slot08() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring2, 0, 2);

            if (slot >= 0)
            {
                added2 = true;
                ring2->pool = 2;
                ring2->slot = slot;
            }
        }

        if (!added2)
        {
            delete ring2;
            FlushCache(0);
        }
    }
}

struct Battle386730Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
};

/**
 * @brief Destroy the magic ring model.
 * @param self Model to destroy.
 * @param flags Above zero to free the memory too.
 * @return The model.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0037CB20(Battle386730Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C9E0;
        self->unk640 = (s32)D_16686C;
        self->unk838 = (s32)D_1668B0;
        func_00390EE0((Battle3976C0Object2*)self, 0);

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleMagicStartRing::~BattleMagicStartRing()
{
}
