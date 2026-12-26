#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"

class BattleActor;

/**
 * @brief Show the spinning rings of a spell that starts. Their color depends on the side of the caster.
 * @param direction Direction the rings face, or null for the direction of the caster.
 * @param delay Time before the rings appear.
 */
void BattleMagicScript::create_magic_start_rings(FieldVec4A* direction, float delay)
{
    FieldVec4A facing;
    FieldVec4A position;
    BattleActor* owner = caster;

    if (direction == 0)
    {
        ((FieldVec4B*)&owner->sound_emitter->orientation)->lib_quaternion_inverse_z_direction(&facing);
    }
    else
    {
        facing = *direction;
    }

    LibTransform* bone = (LibTransform*)owner->control_joint2;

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

    if (battle_get_side(owner, owner) == 0)
    {
        kind = 3;
    }
    else
    {
        kind = 1;
    }

    BattleMagicStartRing* ring = new (0) BattleMagicStartRing;

    if (ring != 0)
    {
        set_shared_texture((Battle39B040Object2*)ring, 0x18, kind);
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

        if (ring->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(ring, 0, 2);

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

    BattleMagicStartRing* ring2 = new (0) BattleMagicStartRing;

    if (ring2 != 0)
    {
        ring2->segment_count = 0x20;
        set_shared_texture((Battle39B040Object2*)ring2, 0x18, kind);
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

        if (ring2->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(ring2, 0, 2);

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

/** @brief Destroy the object. */
BattleMagicStartRing::~BattleMagicStartRing()
{
}
