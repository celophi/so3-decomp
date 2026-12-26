#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B5570Object;
class BattleActor;
struct BattleIndexedData;

class BattleStreamAttackEffect;

struct Battle2C9920Object13
{
    u8 unk00[0x10];
};

static inline void set_origin(BattleStreamAttackEffect* object, s32 kind, s32 index)
{
    object->set_attack(kind, index);
}

/**
 * @brief Update Stream Attack.
 *
 * Roger runs off in a random direction and steers at the target with a growing speed. When an opponent is near he starts the blow, else the skill ends. Two of
 * his models fade out during the blow and come back after it.
 *
 */
void BattleRogerActor::update_stream_attack_skill()
{
    float speed;
    float turn_rate;
    float fade_time;
    float return_time;
    BattleCharacterManager* characters;
    s32 side;
    bool is_actor_near;
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    Battle2C9920Object13 direction;
    FieldVec4A random_point;
    FieldVec4A zero;
    FieldVec4A angles;
    FieldVec4A movement;
    FieldVec4A run_direction;
    FieldVec4A run_angles;
    FieldVec4A run_movement;
    FieldVec4A current_position;
    FieldVec4A previous_position;
    FieldVec4A goal;
    FieldVec4A no_movement;
    FieldVec4A search_center;

    if (g_battle->status->phase >= 6)
    {
        u8 step = action_step;

        if (step >= 6 && step <= 7)
        {
            unk2fc8 = 0.0f;
            action_step = 8;
        }
        else
        {
            action_step = 9;
        }
    }

    u8 current_step = action_step;

    switch (current_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            BattleEffect* mine = mines[i].object;

            if (mine != 0)
            {
                bool is_live = is_effect_live(&mines[i]);

                if (is_live)
                {
                    mine->is_fading = 1;
                    mine->fade_rate = 0.035714287f;
                }

                mines[i].clear();
            }
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        has_shell_hit = 0;
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0xB));
        BattleStreamAttackEffect* made = new (0) BattleStreamAttackEffect;
        BattleStreamAttackEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            set_origin(effect, 2, ability);
            effect->model->linked = model;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            effect->unk458[0] = 0;
            effect->laser_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7);
            effect->burst_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)8);
            s32 shell_shape = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6);
            s32 shell_shape_size = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7) - shell_shape;
            effect->shell_model_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5);
            effect->shell_shape_data = shell_shape;
            effect->shell_shape_size = shell_shape_size;
            start_position = this->position;
            effect->position = start_position;
            start_rotation = rotation;
            effect->rotation = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1) &
                    0xFF)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 effect_slot = manager->add(effect, (s32)1, (s32)4);

                    if (effect_slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, (const char*)D_3E06E0);
                        effect->ends_itself = 1;
                        effect->waits_for_particles = 1;
                        effect->end_mode = 3;
                        effect->end_limit = 0;
                        effect->pool = 4;
                        has_failed = 0;
                        effect->slot = effect_slot;
                        ability_effect.pool = 4;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = manager->get_serial((s32)4, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 33.0f))
        {
            turn_to_actor(target, (float)0.083333336f);
            action_step++;
        }

        break;
    case 2:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_hold(&part_set, (u8)1);
            rush_timer = 15.0f;
            unk2fc4 = 0.05235988f;
            unk2fcc = 0.0f;
            action_step++;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&direction);
            clear_vector((LibVector4*)&random_point);
            clear_vector((LibVector4*)&zero);
            random_point.x = 1.0f - 2.0f * battle_random_fraction();
            random_point.z = 1.0f - 2.0f * battle_random_fraction();
            turn_direction_toward((void*)&zero, (void*)&random_point, (FieldVec4A*)&direction, (float)1.0471976f, (s32)0);
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
            vu0_scale_xyz(&movement, &direction, 15.0f);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&movement, (s32)0, (s32)1);
            unk2fb0 = this->position;
            return;
        }

        break;
    case 3:
        if (target->is_down() || is_out_of_battle((const BattleObjectB84*)target))
        {
            stop_stream_attack();
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            return;
        }

        speed = rush_timer;
        speed += 0.4f * g_frame_ticks;
        speed = ee_min(speed, 30.0f);
        rush_timer = speed;
        turn_rate = unk2fc4;
        turn_rate += 0.0034906585f * g_frame_ticks;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        unk2fc4 = turn_rate;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&run_direction);
        turn_direction_by_yaw_pitch(&this->position, &target->position, (FieldVec4A*)&run_direction, turn_rate, (float)0.0f);
        clear_vector((LibVector4*)&run_angles);
        lib_direction_angles_xz((LibVector4*)&run_angles, (const LibVector4*)&run_direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&run_angles);
        vu0_scale_xyz(&run_movement, &run_direction, speed);
        knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&run_movement, (s32)0, (s32)1);
        BattleStreamAttackEffect* attack_effect = (BattleStreamAttackEffect*)ability_effect.object;
        bool is_loaded = ability_effect.is_registered();

        if (!is_loaded)
        {
            ability_effect.object = 0;
            attack_effect = 0;
        }

        if (is_motion_held(&part_set) != 0)
        {
            battle_set_part_frame(&part_set, (float)55.0f);

            if (attack_effect != 0)
            {
                battle_set_part_frame(&attack_effect->part_set, (float)55.0f);
            }

            resume_motion(&part_set);
        }

        bool is_time_up = 0;
        float run_time = unk2fcc + g_frame_ticks;
        unk2fcc = run_time;

        if (!(run_time < 100.0f))
        {
            is_time_up = 1;
        }

        bool must_stop = 0;

        if (target->is_down() || is_out_of_battle((const BattleObjectB84*)target))
        {
            must_stop = 1;
        }
        else
        {
            const FieldVec4A* position = &this->position;
            current_position = *position;
            previous_position = unk2fb0;
            unk2fb0 = current_position;
            goal = target->position;
            goal.y = current_position.y;

            if (vector_distance(&current_position, &previous_position) < 5.0f || vector_distance(&current_position, &goal) < 50.0f || is_time_up)
            {
                clear_vector((LibVector4*)&no_movement);
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&no_movement, (s32)0, (s32)1);
                search_center = current_position;
                current_position.x += 80.0f * run_direction.x;
                current_position.z += 80.0f * run_direction.z;
                characters = g_battle->app->characters;
                is_actor_near = 0;
                side = battle_get_side(target, this) & 0xFF;
                s32 actor_index = 0;

                while (actor_index < 0xB)
                {
                    BattleActor* actor = characters->actors[actor_index];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, this) & 0xFF) && !actor->is_down() &&
                        !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&search_center, (BattleActor*)((s32)actor), 160.0f) != 0)
                    {
                        if (attack_effect != 0)
                        {
                            attack_effect->target = actor;
                        }

                        turn_to_actor(actor, (float)0.05f);
                        is_actor_near = 1;
                        break;
                    }

                    actor_index++;
                }

                skip_motion_movement(&part_set);
                set_motion_hold(&part_set, (u8)0);

                if (is_actor_near)
                {
                    battle_set_part_frame(&part_set, (float)80.0f);

                    if (attack_effect != 0)
                    {
                        battle_set_part_frame(&attack_effect->part_set, (float)80.0f);
                    }

                    release_sequencer(20);

                    sequencer = battle_start_sequencer(
                        this, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&this->ability_data[find_ability_slot(ability)]), (s32)0xC));
                    resume_motion(&part_set);
                    action_step++;
                }
                else
                {
                    must_stop = 1;
                }
            }
        }

        if (must_stop)
        {
            ability_active = 0;

            if (attack_effect != 0)
            {
                attack_effect->is_fading = 1;
                attack_effect->fade_rate = 0.33333334f;
                ability_effect.object = 0;
            }

            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);

            resume_motion(&part_set);
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase <= 4)
        {
            BattleEffectSettings settings;
            BattleIndexedData* effect_data = &this->ability_data[find_ability_slot(ability)];
            settings.data = effect_data;
            settings.model_entry = 3;
            settings.animation_entry = 4;
            settings.position = &this->position;
            settings.rotation = &rotation;
            settings.attacker = this;
            settings.target = this;
            create_effect_from_settings(&settings);
        }

        action_step++;
        break;
    case 5:
        if (!(battle_get_part_frame(&part_set) < 107.0f))
        {
            if (axe_shapes[0] != 0)
            {
                ((LibColorModel*)axe_shapes[0])->set_blend_mode(2);
            }

            if (axe_shapes[1] != 0)
            {
                ((LibColorModel*)axe_shapes[1])->set_blend_mode(2);
            }

            unk2fc8 = 0.0f;
            action_step++;
            return;
        }

        break;
    case 6:
        fade_time = unk2fc8 + g_frame_ticks;

        if (!(fade_time < 5.0f))
        {
            fade_time = 5.0f;
            action_step = current_step + 1;
        }

        s32 fading_index = 0;
        unk2fc8 = fade_time;

        while (fading_index < 2)
        {
            Battle2B5570Object* fading_model = (Battle2B5570Object*)axe_shapes[fading_index];

            if (fading_model != 0)
            {
                FieldVec4A fading_color;
                fading_color = fading_model->unk570;
                fading_color.w = 128.0f - 25.6f * fade_time;
                fading_model->unk570 = fading_color;
                fading_model->func_slot8C();
            }

            fading_index++;
        }

        break;
    case 7:
        if (!(battle_get_part_frame(&part_set) < 174.0f))
        {
            unk2fc8 = 0.0f;
            action_step++;
            return;
        }

        break;
    case 8:
        return_time = unk2fc8 + g_frame_ticks;
        bool is_done = 0;

        if (!(return_time < 4.0f))
        {
            is_done = 1;
            return_time = 4.0f;
            action_step = current_step + 1;
        }

        s32 returning_index = 0;
        unk2fc8 = return_time;

        while (returning_index < 2)
        {
            Battle2B5570Object* returning_model = (Battle2B5570Object*)axe_shapes[returning_index];

            if (returning_model != 0)
            {
                FieldVec4A returning_color;
                returning_color = returning_model->unk570;
                returning_color.w = 25.6f * return_time;
                returning_model->unk570 = returning_color;
                returning_model->func_slot8C();

                if (is_done)
                {
                    returning_model->func_slot84(0);
                }
            }

            returning_index++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            s32 release_delay = 60;

            switch (has_shell_hit)
            {
            case 0:
                release_delay = 0;
                break;
            }

            release_sequencer(release_delay);
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleStreamAttackEffect::~BattleStreamAttackEffect()
{
}
