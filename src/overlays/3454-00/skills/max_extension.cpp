#include "overlays/3454-00/skills/max_extension.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Hit an actor and fly on.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_max_extension(void* self, s32 origin, void* point, void* hit_actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)self + 0x290), origin, (s32)point, (s32)hit_actor);
    ((u8*)self)[0x39D] = 0;
    ((u8*)self)[0x4FC] = 1;
}

/** @brief Find the node of the fire, once the model exists. */
void BattleMaxExtensionEffect::on_model_created()
{
    N57Owner510text_002DF7D0* effect = (N57Owner510text_002DF7D0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk510 = (u32)lib_find_named_entry((const LibEntryManager*)effect->unk50, (const char*)D_3E0DA8);
}

/**
 * @brief Update the flight: spin the fire, raise dust from the ground and stop hitting after a certain distance.
 */
void BattleMaxExtensionEffect::update()
{
    s32 marker;
    FieldVec4A angles;
    FieldVec4A dust_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        s32 fire_node = this->fire_node;
        void* node_rotation = (void*)(fire_node + 0x30);

        if (fire_node != 0)
        {
            ((LibVector4*)&angles)->func_004CDA40((LibVector4*)node_rotation);
            float roll = angles.z + 0.3926991f * g_frame_ticks;
            angles.z = roll;

            if (!(roll < 6.2831855f))
            {
                angles.z = roll - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)node_rotation, (float*)&angles);
        }

        BattleGeneralFlight::update();

        switch (third_step)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                third_step++;
            }

            break;
        case 1:
            if (!(distance < 2000.0f))
            {
                set_motion_repeat(&part_set, 0);
                can_hit = 0;
                third_step++;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set) && !((BattleEffectOwner*)(&pool))->has_live_particles())
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }

        dust_timer -= g_frame_ticks;

        if (dust_timer <= 0.0f)
        {
            dust_timer += 4.0f;
            dust_position = position;
            dust_position.y = get_ground_height(&dust_position);
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&dust_position, 0, 50.0f);
        }
    }
}

/**
 * @brief Stop Max Extension early and fade out its first effect.
 */
void BattleCliffActor::stop_cliff_max_extension()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/** @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets. */
void BattleCliffActor::update_cliff_max_extension()
{
    void* shot_data;
    bool has_failed;
    s32 shape_start;
    BattleIndexedData* skill_data;
    LibTransform* hand_node;

    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        skill_data = &ability_data[find_ability_slot(this->ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, (s32)7)));
        BattleEffectSettings settings;
        settings.data = skill_data;
        settings.animation_entry = 1;
        settings.position = &this->position;
        settings.model_entry = 0;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = this;
        BattleEffect* effect = create_effect_from_settings(&settings);

        if (effect != 0)
        {
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = (BattleEffect*)effect;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 136.0f))
        {
            turn_to_actor(target, (float)0.083333336f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 143.0f))
        {
            BattleMaxExtensionEffect* shot = (BattleMaxExtensionEffect*)new (0) BattleMaxExtensionEffect;

            if (shot != 0)
            {
                shot->set_actors(target, this);
                shot->emitter_count = 6;
                shot->unk458[0] = 0;
                s32 ability = this->ability;
                shot->set_attack(2, ability);
                shot->set_homing(0, 0, 0.0f);
                shot->deletes_itself = 1;
                shot->end_mode = 1;
                shot->end_limit = 10000.0f;
                hand_node = (LibTransform*)control_joint2;

                if (hand_node->matrix_ready == 0)
                {
                    hand_node->update_transform_matrix();
                }

                FieldVec4A position;
                position.x = hand_node->transform.m[0][3];
                position.y = hand_node->transform.m[1][3];
                position.z = hand_node->transform.m[2][3];
                position.w = 1.0f;
                shot->position = position;
                shot->rotation = rotation;
                FieldVec4A velocity;
                velocity.x = 25.0f;
                velocity.y = 0.1f;
                velocity.z = 36.0f;
                velocity.w = 0.0f;
                shot->speed = velocity;
                shot_data = &ability_data[find_ability_slot(this->ability)];
                shape_start = battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)3);
                s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4) - shape_start);
                has_failed = 1;

                if (shape_data != 0)
                {
                    if (shot->load((void*)battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)2),
                                          battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(shot, 1, 2);

                        if (slot >= 0)
                        {
                            float chain_rate = from_sixteenths(get_chain_bonus());
                            has_failed = 0;
                            shot->power_rate = chain_rate;
                            shot->hit_line_radius = 30.0f;
                            shot->hits_along_path = 1;
                            shot->hit_interval = 7.0f;
                            shot->hit_mode = 2;
                            shot->pool = 2;
                            shot->slot = slot;
                            shot->hit_override.knockback_resistance = 0x20;
                            shot->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK_RESISTANCE;
                        }
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    FlushCache(0);
                }
            }

            skill_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
