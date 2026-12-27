#include "overlays/3253-00/skills/raikouha.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

/**
 * @brief Let the lightning look for its next target: a random other opponent within 750 units, or else the nearest one.
 */
void BattleRaikouhaEffect::find_next_raikouha_target()
{
    FieldVec4A center;
    BattleActor* near_actors[11];
    FieldVec4A actor_center;

    if (g_battle->status->phase <= 5)
    {
        s32 near_count = 0;
        center = position;
        float nearest_distance = 500000.0f;
        BattleActor* nearest = (BattleActor*)target;
        s32 side = get_actor_side(nearest);
        BattleCharacterManager* characters = g_battle->app->characters;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor != target && (side & 0xFF) == get_actor_side(actor) && !actor->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)actor))
            {
                actor_center = actor->position;
                float height = actor->height;
                actor_center.y -= 0.5f * height;
                float distance = vector_distance(&center, &actor_center);

                if (distance < 750.0f)
                {
                    near_actors[near_count++] = actor;
                }

                if (distance < nearest_distance)
                {
                    nearest = actor;
                    nearest_distance = distance;
                }
            }

            index++;
        }

        if (near_count > 0)
        {
            target = near_actors[resident_next_random_word() % near_count];
            return;
        }

        target = nearest;
    }
}

/**
 * @brief Hit an actor without ending the flight, and go on to the next target if it was the one the lightning was after.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleRaikouhaEffect::hit_actor_with_raikouha(s32 origin, void* contact_point, BattleActor* actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&pool, origin, (s32)contact_point, (s32)actor);
    is_finished = 0;

    if (actor == target)
    {
        find_next_raikouha_target();
    }
}

struct GroundLevel
{
    float y;
};

/**
 * @brief Update the lightning: let it bounce off the ground, look for a new target when the old one is down, and finish it once it stops homing.
 */
void BattleRaikouhaEffect::update()
{
    FieldVec4A current_position;
    FieldVec4A direction;
    FieldVec4A angles;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralFlightModel::update();
        current_position = position;
        GroundLevel* ground_level = (GroundLevel*)&g_battle->ground_y;

        if (!(current_position.y < ground_level->y))
        {
            float ground_height = get_ground_height(&current_position);

            if (!(current_position.y < ground_height))
            {
                current_position.y = ground_height;
                direction = this->direction;
                direction.y = -battle_random_fraction();
                lib_normalize_vector3((float*)&direction);
                this->direction = direction;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            }
        }

        if (is_homing != 0)
        {
            void* target_actor = this->target;

            if (((BattleActor*)target_actor)->is_down() || is_out_of_battle((const BattleObjectB84*)target_actor))
            {
                find_next_raikouha_target();
            }
        }
        else
        {
            if (is_finished == 0)
            {
                BattleSequencer* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    sequencer->signals[7] = 1;
                }
            }

            is_finished = 1;
        }
    }
}

/**
 * @brief Stop Raikouha if Nel is interrupted before the lightning has left her.
 */
void BattleNelActor::cancel_raikouha()
{
    if (g_battle->status->phase <= 5 && unk2f40 < 0.0f)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }

        ability_active = 0;
        has_placed_object = 0;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);
    }
}

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 */
void BattleNelActor::update_raikouha_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A position_of_node;
    FieldVec4A direction;
    FieldVec4A speed_settings;
    FieldVec4A homing;

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        unk2f40 = -1.0f;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 6));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (65, g_raikouha_cpp_name) BattleDebugText, g_raikouha_sequencer_text);
        }

        BattleEffect* start_effect = new (68, g_raikouha_cpp_name) BattleEffect;

        if (start_effect != 0)
        {
            start_position = position;
            start_effect->position = start_position;
            start_rotation = *(FieldVec4A*)&sound_emitter->orientation;
            start_effect->rotation = start_rotation;
            start_effect->model->linked = model;
            start_effect->set_actors(this, this);
            s32 start_ability = this->ability;
            start_effect->set_attack(2, start_ability);
            start_effect->unk458[0] = 0;
            start_effect->ends_itself = 1;
            start_effect->waits_for_particles = 1;
            start_effect->follows_owner_position = 1;
            start_effect->follows_owner_rotation = 1;
            bool has_start_failed = 1;

            if (start_effect->load((void*)battle_get_indexed_entry(ability_data, 2), battle_get_indexed_entry(ability_data, 3), 0, 0) & 0xFF)
            {
                BattleEffectManager* start_effects = get_effect_manager();
                s32 start_slot = start_effects->add(start_effect, 1, 4);

                if (start_slot >= 0)
                {
                    start_effect->pool = 4;
                    start_effect->slot = start_slot;
                    start_effect->end_mode = 3;
                    has_start_failed = 0;
                    start_effect->end_limit = 0;
                    ability_effect.pool = 4;
                    ability_effect.slot = start_slot;
                    ability_effect.serial = start_effects->get_serial(4, start_slot);
                }
            }

            if (has_start_failed)
            {
                delete start_effect;
                start_effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = start_effect;

        if (start_effect == 0)
        {
            battle_show_debug_text(new (112, g_raikouha_cpp_name) BattleDebugText, g_raikouha_emitter_text);
        }

        s32 level = get_ability_level(0x42);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            raikouha_duration = 0.0f;
            return;
        case 3:
        case 2:
        case 1:
            raikouha_duration = 120.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            raikouha_duration = 210.0f;
            return;
        default:
            raikouha_duration = 300.0f;
            return;
        }

        break;
    case 1:
        if (!(motion_player.get_frame() < 48.0f))
        {
            action_step++;
            ability_effect.object = 0;
            unk2f40 = 0.0f;
            BattleRaikouhaEffect* effect = new (151, g_raikouha_cpp_name) BattleRaikouhaEffect;

            if (effect != 0)
            {
                effect->set_actors(target, this);
                s32 ability = this->ability;
                effect->set_attack(2, ability);
                effect->deletes_itself = 1;
                LibTransform* node = (LibTransform*)lib_find_named_entry(model, g_weapon02_text);

                if (node == 0)
                {
                    debug_report_error(160, g_raikouha_cpp_name, 0x18A9A, 0, 0, 0, 0);
                }

                if (!node->matrix_ready)
                {
                    node->update_transform_matrix();
                }

                position_of_node.x = node->transform.m[0][3];
                position_of_node.y = node->transform.m[1][3];
                position_of_node.z = node->transform.m[2][3];
                position_of_node.w = 1.0f;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                position_of_node.x += 20.0f * direction.x;
                position_of_node.z += 20.0f * direction.z;
                effect->position = position_of_node;
                effect->rotation = rotation;
                effect->direction = direction;
                effect->takes_rotation_direction = 0;
                speed_settings.x = 50.0f;
                speed_settings.y = 0.0f;
                speed_settings.z = 50.0f;
                speed_settings.w = 0.0f;
                effect->speed = speed_settings;
                homing.x = 1.0471976f;
                homing.y = 2.0943952f;
                homing.z = 10.0f;
                homing.w = 0.0f;
                effect->set_homing(3, &homing, raikouha_duration);
                BattleIndexedData* flight_data = &this->ability_data[find_ability_slot(this->ability)];
                s32 shape_source = battle_get_indexed_entry(flight_data, 1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(flight_data, 2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(flight_data, 0), shape_data, 1) & 0xFF)
                {
                    BattleEffectManager* effects = get_effect_manager();
                    s32 effect_slot = effects->add(effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        effect->hit_interval = 12.0f;
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        has_failed = 0;
                        ((BattleFireBoltEffect*)effect)->start_model_effect_sequencer((void*)battle_get_indexed_entry(flight_data, 7), 0);
                        raikouha_effect.pool = 2;
                        raikouha_effect.slot = effect_slot;
                        raikouha_effect.serial = effects->get_serial(2, effect_slot);
                    }
                }

                if (has_failed)
                {
                    delete effect;
                    effect = 0;
                    FlushCache(0);
                }
            }

            raikouha_effect.object = effect;

            if (effect == 0)
            {
                battle_show_debug_text(new (225, g_raikouha_cpp_name) BattleDebugText, g_raikouha_effect_text);
            }
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleRaikouhaEffect::~BattleRaikouhaEffect()
{
}
