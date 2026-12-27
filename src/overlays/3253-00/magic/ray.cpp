#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/magic/ray_object.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Shoot the bullet from the hand of the caster to a place high above the first target.
 */
void BattleMagicScript::create_ray_bullet()
{
    FieldVec4A position;
    FieldVec4A goal;
    BattleRayBullet* bullet = new (251, g_ray_cpp_name) BattleRayBullet;

    if (bullet != 0)
    {
        BattleActor* target = targets[0];
        bullet->target = target;
        bullet->attacker = caster;
        static_cast<BattleEffectOwner&>(*bullet).link_owner();
        bullet->set_attack(0, SPELL_RAY);
        bool has_failed;
        LibTransform* joint = (LibTransform*)caster->control_joint2;

        if (joint == 0)
        {
            debug_report_error(262, g_ray_cpp_name, 0x18A88, 0, 0, 0, 0);
        }

        if (joint->matrix_ready == 0)
        {
            joint->update_transform_matrix();
        }

        has_failed = true;
        position.x = joint->transform.m[0][3];
        position.y = joint->transform.m[1][3];
        position.z = joint->transform.m[2][3];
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
                has_failed = false;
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

    if (bullet == 0)
    {
        battle_show_debug_text(new (302, g_ray_cpp_name) BattleDebugText, g_ray_bullet_text);
    }
}

/**
 * @brief Run the spell Ray: shoot the bullet, open the circle in the sky and the one on the ground when it has arrived, and end after them.
 */
void BattleMagicScript::update_ray_spell()
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (step)
        {
        case 0:
            if (state.is_file_borrowed == 0)
            {
                create_magic_start_rings(2.5f);
            }
            else
            {
                state.is_caster_free = 1;
            }

            create_ray_bullet();
            step = 1;
            break;
        case 1:
        {
            u8 is_bullet_gone = false;
            BattleMagicScriptEffect* slot = &effects[1];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    release_slot(slot);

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
                bool was_added = false;
                BattleRaySkyCircle* sky_circle = new (112, g_ray_cpp_name) BattleRaySkyCircle;

                if (sky_circle != 0)
                {
                    sky_circle->target = targets[0];
                    sky_circle->attacker = caster;
                    static_cast<BattleEffectOwner&>(*sky_circle).link_owner();
                    sky_circle->set_attack(0, SPELL_RAY);
                    sky_circle->unk458[0] = 0;
                    sky_circle->laser_texture = battle_get_indexed_entry(&data, 7);
                    s32 shape_data = battle_get_indexed_entry(&data, 1);
                    shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry(&data, 2) - shape_data);
                    bool has_failed = true;

                    if (sky_circle->load((void*)battle_get_indexed_entry(&data, 0), battle_get_indexed_entry(&data, 2), shape_data, 1) & 0xFF)
                    {
                        s32 slot_index = g_battle->app->effects->add(sky_circle, 1, 2);

                        if (slot_index >= 0)
                        {
                            sky_circle->hit_mode = 2;
                            effects[0].slot = slot_index;
                            effects[0].pool = 2;
                            has_failed = false;
                            was_added = true;
                            ((BattleGeneralAttack*)sky_circle)->start_effect_sequencer((void*)battle_get_indexed_entry(&data, 8), 0);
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

                if (sky_circle == 0)
                {
                    battle_show_debug_text(new (150, g_ray_cpp_name) BattleDebugText, g_ray_sky_circle_text);
                }

                if (was_added)
                {
                    BattleEffect* ground_circle = new (158, g_ray_cpp_name) BattleEffect;

                    if (ground_circle != 0)
                    {
                        BattleActor* target = targets[0];
                        ground_circle->target = target;
                        ground_circle->attacker = caster;
                        static_cast<BattleEffectOwner&>(*ground_circle).link_owner();
                        ground_circle->set_attack(0, SPELL_RAY);
                        ground_circle->unk458[0] = 0;
                        FieldVec4A place = target->position;
                        place.y = get_ground_height(&place) - 30.0f;
                        ground_circle->position = place;
                        bool has_failed = true;

                        if (ground_circle->load((void*)battle_get_indexed_entry(&data, 3), battle_get_indexed_entry(&data, 4), 0, 0) & 0xFF)
                        {
                            s32 slot_index = g_battle->app->effects->add(ground_circle, 1, 2);

                            if (slot_index >= 0)
                            {
                                ground_circle->ends_itself = 1;
                                ground_circle->waits_for_particles = 1;
                                ground_circle->end_mode = 3;
                                ground_circle->end_limit = 5.0f;
                                ground_circle->pool = 2;
                                ground_circle->slot = slot_index;
                                has_failed = false;
                                ((BattleGeneralAttack*)ground_circle)->start_effect_sequencer((void*)battle_get_indexed_entry(&data, 9), 0);
                            }
                        }

                        if (has_failed)
                        {
                            ground_circle->destroy();
                            ground_circle = 0;
                            FlushCache(0);
                        }
                    }

                    if (ground_circle == 0)
                    {
                        battle_show_debug_text(new (194, g_ray_cpp_name) BattleDebugText, g_ray_ground_circle_text);
                    }
                }
            }

            break;
        }
        case 2:
        {
            BattleMagicScriptEffect* slot = &effects[0];

            if (slot->effect != 0)
            {
                if (slot->effect->is_finished != 0)
                {
                    release_slot(slot);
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
                second_timer += g_frame_ticks;

                if (!(second_timer < 45.0f))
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

        if (state.is_caster_free == 0)
        {
            float time = timer;
            time += g_frame_ticks;

            if (!(time < 150.0f))
            {
                state.is_caster_free = 1;
            }

            timer = time;
        }
    }
}
