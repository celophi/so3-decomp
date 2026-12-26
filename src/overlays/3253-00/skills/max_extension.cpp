#include "overlays/3253-00/skills/max_extension.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Hit an actor and fly on.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_max_extension(BattleMaxExtensionEffect* self, s32 origin, void* point, void* hit_actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&self->unk290, origin, (s32)point, (s32)hit_actor);
    self->is_finished = 0;
}

/** @brief Find the node of the fire, once the model exists. */
void BattleMaxExtensionEffect::on_model_created()
{
    N57Owner510text_002DF7D0* effect = (N57Owner510text_002DF7D0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk510 = func_4A0B70(effect->unk50, D_3E42F8);
}

/**
 * @brief Update the flight: spin the fire, raise dust from the ground and stop hitting after a certain distance.
 */
void BattleMaxExtensionEffect::update()
{
    s32 marker;
    FieldVec4A angles;
    FieldVec4A dust_position;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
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

        func_003C40E0((Battle3C8B30Object4*)this);

        switch (unk36f)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                unk36f++;
            }

            break;
        case 1:
            if (!(distance < 2000.0f))
            {
                set_motion_repeat(&part_set, 0);
                can_hit = 0;
                unk36f++;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set) && !has_live_particles((Battle3B5CC0Object7*)&unk290))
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
            func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&dust_position, 0, 50.0f);
        }
    }
}

/**
 * @brief Stop Max Extension early and fade out its first effect.
 * @param self Actor to work on.
 */
void stop_cliff_max_extension(BattleCliffActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets.
 * @param self Actor to work on.
 */
void update_cliff_max_extension(BattleCliffActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (66, D_3E4310) BattleDebugText, D_3E4330);
        }

        BattleEffect* effect = new (69, D_3E4310) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = self->position;
            effect->position = position;
            effect->rotation = self->rotation;
            set_effect_actors(*effect, self, self);
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (105, D_3E4310) BattleDebugText, D_3E4350);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 136.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.083333336f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 143.0f))
        {
            BattleMaxExtensionEffect* shot = new (125, D_3E4310) BattleMaxExtensionEffect;

            if (shot != 0)
            {
                set_effect_actors(*shot, self->target, self);
                shot->emitter_count = 6;
                shot->unk458[0] = 0;
                set_effect_attack(*shot, 2, self->ability);
                get_flight_settings(shot)->homing_mode = 0;
                get_flight_settings(shot)->homing_time = 0;
                get_flight_settings(shot)->unk95 = 1;
                shot->set_range(1, 10000.0f);
                Battle2B2050Object* hand_node = (Battle2B2050Object*)self->control_joint2;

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
                shot->rotation = self->rotation;
                FieldVec4A speed(80.0f, -2.5f, 55.0f, 0.0f);
                get_flight_settings(shot)->speed = speed;
                BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
                s32 shape_source = battle_get_indexed_entry(data, 3);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 4) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 4), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                    if (slot >= 0)
                    {
                        get_flight_settings(shot)->unk88 = 30.0f;
                        get_flight_settings(shot)->unk99 = 1;
                        shot->hit_interval = 6.0f;
                        has_failed = 0;
                        shot->hit_mode = 2;
                        shot->unk290 = 2;
                        shot->unk294 = slot;
                        *(s32*)&shot->unk378[8] = 0x20;
                        shot->hit_override_flags |= 8;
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
                battle_show_debug_text(new (178, D_3E4310) BattleDebugText, D_3E4370);
            }

            self->skill_effect.object = 0;
            self->action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
