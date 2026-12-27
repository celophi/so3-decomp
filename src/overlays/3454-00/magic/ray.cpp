#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/ray_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

/**
 * @brief Shoot the bullet from the hand of the caster to a place high above the first target.
 */
void BattleMagicScript::create_ray_bullet()
{
    FieldVec4A position;
    FieldVec4A goal;
    BattleRayBullet* bullet = new (0) BattleRayBullet;

    if (bullet != 0)
    {
        BattleActor* target = targets[0];
        bullet->target = target;
        bullet->attacker = caster;
        static_cast<BattleEffectOwner&>(*bullet).link_owner();
        bullet->set_attack(0, SPELL_RAY);
        bool has_failed;
        LibTransform* hand = (LibTransform*)caster->control_joint2;

        if (hand->matrix_ready == 0)
        {
            hand->update_transform_matrix();
        }

        has_failed = true;
        position.x = hand->transform.m[0][3];
        position.y = hand->transform.m[1][3];
        position.z = hand->transform.m[2][3];
        position.w = 1.0f;
        bullet->position = position;
        goal = target->position;
        goal.y = -1200.0f;
        bullet->rotation = caster->rotation;
        bullet->goal = goal;

        if (bullet->load((void*)battle_get_indexed_entry(&data, 5), battle_get_indexed_entry(&data, 6), 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(bullet, 1, 2);

            if (slot >= 0)
            {
                effects[1].slot = slot;
                effects[1].pool = 2;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            bullet->destroy();
            bullet = 0;
            FlushCache(0);
        }
    }

    effects[1].effect = bullet;
}

/**
 * @brief Run the spell Ray: shoot the bullet, open the circle in the sky and the one on the ground when it has arrived, and end after them.
 */
void BattleMagicScript::update_ray_spell()
{
    bool was_added;
    BattleRaySkyCircle* sky_circle;
    bool has_failed;
    s32 shape_entry;
    s32 shape_data;
    BattleActor* target_actor;

    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                create_magic_start_rings(0, 4.0f);
            }

            create_ray_bullet();
            step = 1;
            chain_bonus = caster->get_chain_bonus();
            break;
        case 1:
            u8 is_bullet_gone = 0;
            BattleMagicScriptEffect* slot = &effects[1];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    g_battle->app->effects->remove(slot->pool, slot->slot);
                    slot->effect = 0;

                    if (g_battle->status->phase <= 4)
                    {
                        is_bullet_gone = true;
                    }
                    else
                    {
                        step = 3;
                    }
                }
            }
            else
            {
                is_bullet_gone = 1;
            }

            if (is_bullet_gone)
            {
                step = 2;
                was_added = 0;
                sky_circle = new (0) BattleRaySkyCircle;

                if (sky_circle != 0)
                {
                    sky_circle->target = targets[0];
                    sky_circle->attacker = caster;
                    static_cast<BattleEffectOwner&>(*sky_circle).link_owner();
                    sky_circle->set_attack(0, SPELL_RAY);
                    BattleIndexedData* file_index = &data;
                    sky_circle->unk458[0] = 0;
                    sky_circle->file_index = file_index;
                    sky_circle->laser_texture = battle_get_indexed_entry(file_index, 9);
                    shape_entry = battle_get_indexed_entry(&data, 1);
                    shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry(&data, 2) - shape_entry);
                    has_failed = 1;

                    if (sky_circle->load((void*)(battle_get_indexed_entry(&data, 0)),
                                                battle_get_indexed_entry(&data, 2), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot_index = g_battle->app->effects->add(sky_circle, 1, 2);

                        if (slot_index >= 0)
                        {
                            if (state.is_chained != 0)
                            {
                                sky_circle->power_rate = from_sixteenths(chain_bonus);
                            }

                            sky_circle->hit_mode = 2;
                            effects[0].slot = slot_index;
                            effects[0].pool = 2;
                            has_failed = 0;
                            was_added = 1;
                            ((BattleGeneralAttack*)sky_circle)->start_effect_sequencer((void*)battle_get_indexed_entry(&data, 10),
                                                   0);
                        }
                    }

                    if (has_failed)
                    {
                        sky_circle->destroy();
                        sky_circle = 0;
                        FlushCache(0);
                    }
                }

                effects[0].effect = sky_circle;

                if (was_added)
                {
                    BattleEffectSettings settings;
                    settings.data = &data;
                    settings.model_entry = 3;
                    settings.animation_entry = 4;
                    target_actor = targets[0];
                    FieldVec4A ground_position;
                    ground_position = target_actor->position;
                    ground_position.y = get_ground_height(&ground_position) - 35.0f;
                    settings.position = &ground_position;
                    settings.attacker = caster;
                    settings.target = target_actor;
                    BattleEffect* ground_circle = create_effect_from_settings(&settings);

                    if (ground_circle != 0)
                    {
                        ground_circle->end_mode = 3;
                        ground_circle->end_limit = 5.0f;
                        ((BattleGeneralAttack*)ground_circle)->start_effect_sequencer((void*)battle_get_indexed_entry(&data, 11),
                                               0);
                    }
                }
            }

            break;
        case 2:
        {
            BattleMagicScriptEffect* slot = &effects[0];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    g_battle->app->effects->remove(slot->pool, slot->slot);
                    slot->effect = 0;
                    step = 3;
                }
            }
            else
            {
                step = 3;
            }

            break;
        }

        case 3:
            if (state.is_caster_free != 0)
            {
                float delay = second_timer + g_frame_ticks;
                second_timer = delay;

                if (!(delay < 45.0f))
                {
                    state.is_finished = 1;
                    file_data = 0;
                    state.is_running = 0;
                }
            }

            break;
        default:
            step = 3;
            break;
        }

        if (state.is_caster_free == 0 && step >= 2)
        {
            float time = timer;
            time += g_frame_ticks;
            float new_time = time;

            if (!(new_time < 240.0f))
            {
                state.is_caster_free = 1;
            }

            timer = new_time;
        }
    }
}
