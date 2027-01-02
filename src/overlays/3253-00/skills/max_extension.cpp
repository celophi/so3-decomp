#include "overlays/3253-00/skills/max_extension.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/Init.h"

/**
 * @brief Hit an actor and fly on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleMaxExtensionEffect::hit_actor_with_max_extension(s32 origin, void* point, void* hit_actor)
{
    BattleEffectOwner::on_hit_actor((const FieldVec4A*)origin, (const FieldVec4A*)point, (BattleActor*)hit_actor);
    is_finished = 0;
}

/** @brief Find the node of the fire, once the model exists. */
void BattleMaxExtensionEffect::on_model_created()
{
    N57Owner510text_002DF7D0* effect = (N57Owner510text_002DF7D0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk510 = (u32)lib_find_named_entry((const LibEntryManager*)effect->unk50, g_fxdummy_fire00_text);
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
            if (motion_player.get_marker((float*)&marker))
            {
                motion_player.set_repeat(1);
                third_step++;
            }

            break;
        case 1:
            if (!(distance < 2000.0f))
            {
                motion_player.set_repeat(0);
                can_hit = 0;
                third_step++;
            }

            break;
        default:
            if (motion_player.is_finished() && !((BattleEffectOwner*)(&pool))->has_live_particles())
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
            func_003B7F70((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (FieldVec4A*)&dust_position, 0, 50.0f);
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

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets.
 */
void BattleCliffActor::update_cliff_max_extension()
{
    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 7));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (66, g_max_extension_cpp_name) BattleDebugText, g_max_extension_sequencer_text);
        }

        BattleEffect* effect = new (69, g_max_extension_cpp_name) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = this->position;
            effect->position = position;
            effect->rotation = rotation;
            effect->set_actors(this, this);
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->pool = 2;
                    effect->slot = slot;
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (105, g_max_extension_cpp_name) BattleDebugText, g_max_extension_start_effect_text);
        }

        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 136.0f))
        {
            turn_to_actor(target, 0.083333336f);
            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 143.0f))
        {
            BattleMaxExtensionEffect* shot = new (125, g_max_extension_cpp_name) BattleMaxExtensionEffect;

            if (shot != 0)
            {
                shot->set_actors(target, this);
                shot->emitter_count = 6;
                shot->loops_motion = 0;
                shot->set_attack(2, ability);
                shot->homing_mode = 0;
                shot->homing_duration = 0;
                shot->deletes_itself = 1;
                shot->set_range(1, 10000.0f);
                Battle2B2050Object* hand_node = (Battle2B2050Object*)control_joint2;

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                FieldVec4A position;
                position.x = hand_node->unk9c;
                position.y = hand_node->unkac;
                position.z = hand_node->unkbc;
                position.w = 1.0f;
                shot->position = position;
                shot->rotation = rotation;
                FieldVec4A speed(80.0f, -2.5f, 55.0f, 0.0f);
                shot->speed = speed;
                BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
                s32 shape_source = battle_get_indexed_entry(data, 3);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 4) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 4), shape_data, 1) & 0xFF)
                {
                    s32 slot = g_battle->app->effects->add(shot, 1, 2);

                    if (slot >= 0)
                    {
                        shot->hit_line_radius = 30.0f;
                        shot->hits_along_path = 1;
                        shot->hit_interval = 6.0f;
                        has_failed = 0;
                        shot->hit_mode = HIT_EVERY_ACTOR;
                        shot->pool = 2;
                        shot->slot = slot;
                        shot->hit_override.knockback_resistance = 0x20;
                        shot->hit_override_flags |= HIT_OVERRIDES_KNOCKBACK_RESISTANCE;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    shot = 0;
                    FlushCache(0);
                }
            }

            if (shot == 0)
            {
                battle_show_debug_text(new (178, g_max_extension_cpp_name) BattleDebugText, g_max_extension_shell_text);
            }

            skill_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
