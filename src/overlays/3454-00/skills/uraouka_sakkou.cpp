#include "overlays/3454-00/skills/uraouka_sakkou.h"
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
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
 * @param index Distance to use.
 */
void BattleGeneralAttack::place_uraouka_sakkou(s32 index)
{
    FieldVec4A direction;
    FieldVec4A new_position;
    BattleActor* caster = (BattleActor*)attacker;
    rotation = caster->rotation;
    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
    this->direction = direction;
    vu0_move_against_xyz(&new_position, &caster->position, &direction, D_3E0460[index]);
    new_position.y = get_ground_height(&new_position);
    position = new_position;
}

struct Battle2D0C20Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[352];
    float unk350;
    u8 unk354[0x1B];
    s8 unk36f;
    u8 unk370[0x294];
    void* unk604;
};

/**
 * @brief Start the strikes of Uraouka Sakkou: start its sounds and go to the part of the motion after the run.
 * @param self Attack effect.
 */
void start_uraouka_sakkou_strikes(Battle2D0C20Object* self)
{
    ((BattleGeneralAttack*)self)->start_effect_sequencer(self->unk604, 0);
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    battle_set_part_frame((BattlePartSet*)self->unk1f0, 61.0f);
    self->unk350 = 15.0f;
    self->unk36f = 2;
}

/**
 * @brief Update the attack: follow Nel while she runs, and change the time between two hits from strike to strike.
 */
void BattleUraoukaSakkouEffect::update()
{
    s32 marker;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleGeneralAttack::update();

        switch (third_step)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                third_step = 1;
                return;
            }

            break;
        case 1:
            BattleActor* caster = (BattleActor*)attacker;
            FieldVec4A caster_position = caster->position;
            position = caster_position;
            FieldVec4A caster_rotation = caster->rotation;
            rotation = caster_rotation;
            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) <= windows[2].end_frame))
            {
                hit_interval = 6.0f;
                third_step = 3;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) <= windows[3].end_frame))
            {
                hit_interval = 20.0f;
                third_step = 4;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) <= windows[6].end_frame))
            {
                hit_interval = 8.0f;
                third_step = 5;
            }

            break;
        }
    }
}

/**
 * @brief Stop Uraouka Sakkou: end its sounds and fade the attack out.
 */
void BattleNelActor::stop_uraouka_sakkou()
{
    ability_active = 0;
    BattleSequencer* running_sequencer = this->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signals[6] = 1;
    }

    BattleSequencer* sequencer = this->sequencer;

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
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
    }
    else
    {
        ability_effect.object = 0;
    }
}

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

struct Battle2D0EB0Object6
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle2D0EB0Object6 D_3E0420[];

struct Battle2D0EB0Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Update Uraouka Sakkou.
 *
 * Nel runs at the target and gets faster. When an opponent is near she starts a row of strikes and turns to it before each of them, else the skill ends.
 *
 */
void BattleNelActor::update_uraouka_sakkou_skill()
{
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    Battle2D0EB0Object8 run_direction;
    FieldVec4A movement;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A run_movement;
    FieldVec4A front_position;
    FieldVec4A search_center;
    FieldVec4A previous_position;
    FieldVec4A no_movement;
    bool has_failed;
    s32 third_window;

    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    if (action_counter2 != 0)
    {
        float delay = unk2f48 - g_frame_ticks;
        unk2f48 = delay;

        if (delay <= 0.0f)
        {
            BattleUraoukaSakkouEffect* waiting_effect = (BattleUraoukaSakkouEffect*)ability_effect.object;

            if (waiting_effect != 0)
            {
                bool is_waiting_effect_loaded = ability_effect.is_registered();

                if (is_waiting_effect_loaded)
                {
                    ((BattleGeneralAttack*)waiting_effect)->place_uraouka_sakkou((action_counter2 - 1));
                }
                else
                {
                    ability_effect.object = 0;
                }
            }

            action_counter2 = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5));
        BattleUraoukaSakkouEffect* made = new (0) BattleUraoukaSakkouEffect;
        BattleUraoukaSakkouEffect* effect = made;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->emitter_count = 10;
            start_position = position;
            effect->position = start_position;
            start_rotation = rotation;
            effect->rotation = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2) - shape_source);
            has_failed = 1;

            if (shape_data != 0)
            {
                u8 is_effect_ready = effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                                         battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2), shape_data, 1);

                if (is_effect_ready)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 effect_slot = manager->add(effect, (s32)1, (s32)2);

                    if (effect_slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(get_chain_bonus());
                        effect->strike_sequence = (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6);
                        effect->pool = 2;
                        has_failed = 0;
                        effect->slot = effect_slot;
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)lib_find_named_entry((const LibEntryManager*)effect->model, (const char*)D_3E0B60);
                        effect->add_window(4, 67.0f, 77.0f);
                        effect->add_window(4, 88.0f, 97.0f);
                        third_window = effect->add_window(4, 112.0f, 125.0f);
                        s32 fourth_window = effect->add_window(4, 146.0f, 170.0f);
                        s32 fifth_window = effect->add_window(4, 188.0f, 204.0f);
                        s32 sixth_window = effect->add_window(4, 215.0f, 226.0f);
                        s32 seventh_window = effect->add_window(4, 265.0f, 270.0f);
                        s32 last_window = effect->add_window(4, 300.0f, 350.0f);
                        effect->set_all_windows_resistance(0x20);
                        effect->set_window_knockback(third_window, 40.0f, 0.0f);
                        effect->set_window_knockback(fourth_window, 17.0f, 15.0f);
                        effect->set_window_down_chance(fourth_window, 0xFF);
                        effect->set_window_knockback(fifth_window, 38.0f, 45.0f);
                        effect->set_window_down_chance(fifth_window, 0xFF);
                        effect->set_window_knockback(sixth_window, 32.0f, 45.0f);
                        effect->set_window_down_chance(sixth_window, 0xFF);
                        effect->set_window_knockback(seventh_window, 50.0f, 40.0f);
                        effect->set_window_down_chance(seventh_window, 0xFF);
                        effect->set_window_knockback(last_window, 10.0f, 10.0f);
                        effect->set_window_down_chance(last_window, 0xFF);
                        ability_effect.pool = 2;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = manager->get_serial((s32)2, effect_slot);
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

        ability_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_repeat(&part_set, (u8)1);
            unk2f40 = 30.0f;
            unk2f44 = 0.08726646f;
            action_step++;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&run_direction);
            vu0_scale_xyz(&movement, &run_direction, 30.0f);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&movement, 0, 1);
            previous_run_position = position;
        }

        break;
    case 2:
        float speed = unk2f40;
        speed += 0.5f * g_frame_ticks;
        speed = ee_min(speed, 40.0f);
        unk2f40 = speed;
        float turn_rate = unk2f44;
        turn_rate += 0.004363323f * g_frame_ticks;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        unk2f44 = turn_rate;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
        turn_direction_by_yaw_pitch(&position, (void*)((s32)target + 0x60), (FieldVec4A*)&direction, turn_rate, 0.0f);
        clear_vector((LibVector4*)&angles);
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
        vu0_scale_xyz(&run_movement, &direction, speed);
        knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&run_movement, 0, 1);
        func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)&position, 2, radius);
        BattleUraoukaSakkouEffect* run_effect = (BattleUraoukaSakkouEffect*)ability_effect.object;
        bool is_loaded = ability_effect.is_registered();

        if (!is_loaded)
        {
            ability_effect.object = 0;
            run_effect = 0;
        }

        bool has_run_ended = 0;
        front_position = position;
        search_center = front_position;
        front_position.x += 100.0f * direction.x;
        front_position.z += 100.0f * direction.z;
        bool has_found_actor = 0;

        if (((BattleActor*)target)->is_down() || is_out_of_battle((const BattleObjectB84*)target))
        {
            has_run_ended = 1;
        }
        else
        {
            BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
            s32 side = battle_get_side((BattleActor*)target, this) & 0xFF;
            s32 index = 0;

            while (index < 0xB)
            {
                void* actor = (void*)(int)characters->actors[index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !((BattleActor*)actor)->is_down() &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&search_center, (BattleActor*)actor, 200.0f) != 0)
                {
                    if (run_effect != 0)
                    {
                        run_effect->target = actor;
                    }

                    action_counter2 = 1;
                    strike_target = (BattleActor*)actor;
                    turn_to_actor((BattleActor*)actor, (float)0.05f);
                    unk2f48 = 3.0f;
                    has_found_actor = has_run_ended = 1;
                    break;
                }

                index++;
            }

            if (!has_found_actor)
            {
                previous_position = previous_run_position;
                previous_run_position = front_position;

                if (vector_distance(&previous_position, &front_position) < 15.0f)
                {
                    has_run_ended = 1;
                }
            }
        }

        if (has_run_ended)
        {
            clear_vector((LibVector4*)&no_movement);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&no_movement, 0, 1);
            skip_motion_movement(&part_set);
            set_motion_repeat(&part_set, (u8)0);

            if (has_found_actor)
            {
                battle_set_part_frame(&part_set, (float)61.0f);

                if (run_effect != 0)
                {
                    ((BattleGeneralAttack*)run_effect)->start_effect_sequencer(run_effect->strike_sequence, (s32)0);
                    set_motion_repeat(&run_effect->part_set, (u8)0);
                    battle_set_part_frame(&run_effect->part_set, (float)61.0f);
                    run_effect->hit_interval = 15.0f;
                    run_effect->third_step = 2;
                }
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
                ability_active = 0;
                release_sequencer(3);

                if (run_effect != 0)
                {
                    run_effect->is_fading = 1;
                    run_effect->fade_rate = 0.035714287f;
                    ability_effect.object = 0;
                }
            }

            BattleSequencer* looping_sequencer = sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signals[7] = 1;
            }

            action_step++;
            return;
        }

        break;
    case 6:
    case 5:
    case 4:
    case 3:
        s32 strike = step - 2;
        Battle2D0EB0Object6* strike_entry = &D_3E0420[strike];
        float limit = strike_entry->unk00;

        if (!(battle_get_part_frame(&part_set) < limit))
        {
            turn_to_actor((BattleActor*)strike_target, strike_entry->unk08);
            unk2f48 = strike_entry->unk04;
            action_step++;
            action_counter2 = strike + 1;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleUraoukaSakkouEffect::~BattleUraoukaSakkouEffect()
{
}
