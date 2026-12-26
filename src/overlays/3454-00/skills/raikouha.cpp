#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleEffect;
class BattleRaikouhaEffect;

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
        s32 side = battle_get_side(nearest, attacker) & 0xFF;
        BattleCharacterManager* characters = g_battle->app->characters;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && actor != (BattleActor*)target && (side & 0xFF) == (battle_get_side(actor, attacker) & 0xFF) && !actor->is_down() &&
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
            target = (near_actors[resident_next_random_word() % near_count]);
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
void BattleRaikouhaEffect::hit_actor_with_raikouha(s32 origin, void* contact_point, s32 actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)&pool, origin, (s32)contact_point, (s32)((void*)actor));
    is_finished = 0;
    has_ended = 1;

    if (actor == (s32)target)
    {
        find_next_raikouha_target();
    }
}

struct Battle2CC400Object
{
    float unk00;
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
        Battle2CC400Object* ground_level = (Battle2CC400Object*)&g_battle->ground_y;

        if (!(current_position.y < ground_level->unk00))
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

            ability_effect.clear();
        }

        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);
    }
}

struct Battle2CC6B0Object2
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

/**
 * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
 */
void BattleNelActor::update_raikouha_skill()
{
    switch (action_step)
    {
    case 0:
    {
        stop_nel_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        unk2f40 = -1.0f;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, (s32)6));
        BattleEffectSettings settings;
        settings.data = ability_data;
        settings.model_entry = 2;
        settings.animation_entry = 3;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = this;
        BattleEffect* start_effect = (BattleEffect*)create_effect_from_settings(&settings);

        if (start_effect != 0)
        {
            start_effect->follows_owner_position = 1;
            start_effect->follows_owner_rotation = 1;
            start_effect->follows_owner_direction = 0;
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = start_effect;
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
            raikouha_duration = 180.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            raikouha_duration = 270.0f;
            return;
        default:
            raikouha_duration = 360.0f;
            return;
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&part_set) < 48.0f))
        {
            action_step++;
            ability_effect.object = 0;
            *(s32*)&unk2f40 = 0;
            BattleRaikouhaEffect* made = new (0) BattleRaikouhaEffect;
            BattleRaikouhaEffect* effect = made;

            if (effect != 0)
            {
                effect->set_actors(target, this);
                s32 index = ability;
                effect->set_attack(2, index);
                effect->deletes_itself = 1;
                LibTransform* node = (LibTransform*)lib_find_named_entry((const LibEntryManager*)model, (const char*)D_3E0AA0);

                if (node->matrix_ready == 0)
                {
                    node->update_transform_matrix();
                }

                FieldVec4A position_of_node;
                position_of_node.x = node->transform.m[0][3];
                position_of_node.y = node->transform.m[1][3];
                position_of_node.z = node->transform.m[2][3];
                position_of_node.w = 1.0f;
                FieldVec4A direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                position_of_node.x += 20.0f * direction.x;
                position_of_node.z += 20.0f * direction.z;
                effect->position = position_of_node;
                effect->rotation = rotation;
                effect->direction = direction;
                effect->takes_rotation_direction = 0;
                FieldVec4A speed_settings;
                speed_settings.x = 50.0f;
                speed_settings.y = 0.0f;
                speed_settings.z = 50.0f;
                speed_settings.w = 0.0f;
                effect->speed = speed_settings;
                FieldVec4A homing;
                homing.x = 1.0471976f;
                homing.y = 2.0943952f;
                homing.z = 10.0f;
                homing.w = 0.0f;
                effect->set_homing(3, &homing, raikouha_duration);
                void* flight_data = &this->ability_data[find_ability_slot(ability)];
                s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)0), shape_data, 1) & 0xFF)
                {
                    s32 effect_slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    effect_slot = effects->add(effect, (s32)1, (s32)2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(get_chain_bonus());
                        has_failed = 0;
                        effect->power_rate = chain_bonus;
                        effect->hit_interval = 12.0f;
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        ((BattleFireBoltEffect*)effect)->start_model_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)flight_data, (s32)7),
                                                     0);
                        raikouha_effect.pool = 2;
                        raikouha_effect.slot = effect_slot;
                        raikouha_effect.serial = effects->get_serial((s32)2, effect_slot);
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
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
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
