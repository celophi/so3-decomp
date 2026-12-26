#include "overlays/3253-00/skills/uraouka_sakkou.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Turn the attack like its owner and put it on the ground at one of the listed distances.
 * @param self Attack to place.
 * @param index Distance to use.
 */
void place_uraouka_sakkou(BattleGeneralAttack* self, s32 index)
{
    FieldVec4A direction;
    FieldVec4A new_position;
    BattleActor* caster = (BattleActor*)self->unk338;
    self->rotation = caster->rotation;
    func_004E7600(&self->rotation, &direction);
    self->direction = direction;
    vu0_move_against_xyz(&new_position, &caster->position, &direction, D_3E1E10[index]);
    new_position.y = get_ground_height(&new_position);
    self->position = new_position;
}

/**
 * @brief Update the attack: follow Nel while she runs, and change the time between two hits from strike to strike.
 */
void BattleUraoukaSakkouEffect::update()
{
    s32 marker;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        BattleGeneralAttack::update();

        switch (unk36f)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                unk36f = 1;
                return;
            }

            break;
        case 1:
            BattleActor* caster = (BattleActor*)unk338;
            FieldVec4A caster_position = caster->position;
            position = caster_position;
            FieldVec4A caster_rotation = caster->rotation;
            rotation = caster_rotation;
            break;
        case 2:
            if (!(battle_get_part_frame(&part_set) <= unk4d0))
            {
                hit_interval = 6.0f;
                unk36f = 3;
                return;
            }

            break;
        case 3:
            if (!(battle_get_part_frame(&part_set) <= unk4f8))
            {
                hit_interval = 20.0f;
                unk36f = 4;
                return;
            }

            break;
        case 4:
            if (!(battle_get_part_frame(&part_set) <= unk570))
            {
                hit_interval = 8.0f;
                unk36f = 5;
            }

            break;
        }
    }
}

/**
 * @brief Stop Uraouka Sakkou: end its sounds and fade the attack out.
 * @param self Nel.
 */
void stop_uraouka_sakkou(BattleNelActor* self)
{
    self->ability_active = 0;
    BattleSequencer* running_sequencer = self->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2D0EB0Object6
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle2D0EB0Object6 D_3E1DD0[];

/**
 * @brief Update Uraouka Sakkou.
 *
 * Nel runs at the target and gets faster. When an opponent is near she starts a row of strikes and turns to it before each of them, else the skill ends.
 *
 * @param self Nel.
 */
void update_uraouka_sakkou_skill(BattleNelActor* self)
{
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A run_direction;
    FieldVec4A movement;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A run_movement;
    FieldVec4A front_position;
    FieldVec4A search_center;
    FieldVec4A previous_position;
    FieldVec4A no_movement;

    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    if (self->action_counter2 != 0)
    {
        float delay = self->unk2f48 - g_frame_ticks;
        self->unk2f48 = delay;

        if (delay <= 0.0f)
        {
            BattleGeneralAttack* waiting_effect = (BattleGeneralAttack*)self->ability_effect.object;

            if (waiting_effect != 0)
            {
                bool is_waiting_effect_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->ability_effect.pool,
                                                                        self->ability_effect.slot, self->ability_effect.serial);

                if (is_waiting_effect_loaded)
                {
                    place_uraouka_sakkou(waiting_effect, self->action_counter2 - 1);
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_counter2 = 0;
        }
    }

    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleSequencer* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (122, D_3E35C0) BattleDebugText, D_3E35E0);
        }

        BattleUraoukaSakkouEffect* effect = new (125, D_3E35C0) BattleUraoukaSakkouEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->emitter_count = 10;
            start_position = self->position;
            effect->position = start_position;
            start_rotation = self->rotation;
            effect->rotation = start_rotation;
            s32 shape_source = battle_get_indexed_entry(ability_data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(ability_data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape_data, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 effect_slot = battle_add_effect(effects, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        effect->strike_sequence = (void*)battle_get_indexed_entry(ability_data, 6);
                        effect->unk290 = 2;
                        has_failed = 0;
                        effect->unk294 = effect_slot;
                        effect->shape_follows_node = 1;
                        effect->shape_node = (void*)func_4A0B70((u32)effect->model, D_3E3600);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 67.0f, 77.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 88.0f, 97.0f);
                        s32 third_window = add_attack_window((Battle3C8390Object2*)effect, 4, 112.0f, 125.0f);
                        s32 fourth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 146.0f, 170.0f);
                        s32 fifth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 188.0f, 204.0f);
                        s32 sixth_window = add_attack_window((Battle3C8390Object2*)effect, 4, 215.0f, 226.0f);
                        s32 seventh_window = add_attack_window((Battle3C8390Object2*)effect, 4, 265.0f, 270.0f);
                        s32 last_window = add_attack_window((Battle3C8390Object2*)effect, 4, 300.0f, 350.0f);
                        set_all_attack_windows_resistance((Battle3C8150Object2*)effect, 0x20);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, third_window, 40.0f, 0.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, fourth_window, 17.0f, 15.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, fourth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, fifth_window, 38.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, fifth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, sixth_window, 32.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, sixth_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, seventh_window, 50.0f, 40.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, seventh_window, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 10.0f, 10.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect, last_window, 0xFF);
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = effect_slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, effect_slot);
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

        self->ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (202, D_3E35C0) BattleDebugText, D_3E3610);
        }

        break;
    case 1:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            set_motion_repeat(&self->part_set, (u8)1);
            self->unk2f40 = 30.0f;
            self->unk2f44 = 0.08726646f;
            self->action_step++;
            func_004E7600(&self->rotation, &run_direction);
            vu0_scale_xyz(&movement, &run_direction, 30.0f);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
            self->previous_run_position = self->position;
        }

        break;
    case 2:
        float speed = self->unk2f40;
        speed += 0.5f * g_frame_ticks;
        speed = ee_min(speed, 40.0f);
        self->unk2f40 = speed;
        float turn_rate = self->unk2f44;
        turn_rate += 0.004363323f * g_frame_ticks;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        self->unk2f44 = turn_rate;
        func_004E7600(&self->rotation, &direction);
        turn_direction_by_yaw_pitch(&self->position, &self->target->position, (Battle3AE190Object*)&direction, turn_rate, 0.0f);
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        func_004E8EE0(&self->rotation, &angles);
        vu0_scale_xyz(&run_movement, &direction, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&run_movement, 0, 1);
        func_003B7F70((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&self->position, 2, self->radius);
        BattleUraoukaSakkouEffect* run_effect = (BattleUraoukaSakkouEffect*)self->ability_effect.object;
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->ability_effect.pool, self->ability_effect.slot,
                                                 self->ability_effect.serial);

        if (!is_loaded)
        {
            self->ability_effect.object = 0;
            run_effect = 0;
        }

        bool has_run_ended = 0;
        front_position = self->position;
        search_center = front_position;
        front_position.x += 100.0f * direction.x;
        front_position.z += 100.0f * direction.z;
        bool has_found_actor = 0;

        if (battle_actor_is_down(self->target) || is_out_of_battle((const BattleObjectB84*)self->target))
        {
            has_run_ended = 1;
        }
        else
        {
            BattleCharacterManager* characters = g_battle->app->characters;
            s32 side = get_actor_side(self->target);
            s32 index = 0;

            while (index < 0xB)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && (side & 0xFF) == get_actor_side(actor) && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    is_actor_in_range(&search_center, actor, 200.0f) != 0)
                {
                    if (run_effect != 0)
                    {
                        run_effect->target = actor;
                    }

                    self->action_counter2 = 1;
                    self->strike_target = actor;
                    battle_actor_turn_to_actor(self, actor, (float)0.05f);
                    self->unk2f48 = 3.0f;
                    has_found_actor = has_run_ended = 1;
                    break;
                }

                index++;
            }

            if (!has_found_actor)
            {
                previous_position = self->previous_run_position;
                self->previous_run_position = front_position;

                if (vector_distance(&previous_position, &front_position) < 15.0f)
                {
                    has_run_ended = 1;
                }
            }
        }

        if (has_run_ended)
        {
            clear_vector((LibVector4*)&no_movement);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
            skip_motion_movement(&self->part_set);
            set_motion_repeat(&self->part_set, (u8)0);

            if (has_found_actor)
            {
                battle_set_part_frame(&self->part_set, (float)61.0f);

                if (run_effect != 0)
                {
                    start_uraouka_sakkou_strikes((Battle2D0C20Object*)run_effect);
                }
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 0);
                self->ability_active = 0;
                BattleSequencer* stopped_sequencer = self->sequencer;

                if (stopped_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, stopped_sequencer, 3);
                    self->sequencer = 0;
                }

                if (run_effect != 0)
                {
                    run_effect->is_fading = 1;
                    run_effect->fade_rate = 0.035714287f;
                    self->ability_effect.object = 0;
                }
            }

            BattleSequencer* looping_sequencer = self->sequencer;

            if (looping_sequencer != 0)
            {
                looping_sequencer->signal7 = 1;
            }

            self->action_step++;
            return;
        }

        break;
    case 6:
    case 5:
    case 4:
    case 3:
        s32 strike = step - 2;
        Battle2D0EB0Object6* strike_entry = &D_3E1DD0[strike];
        float limit = strike_entry->unk00;

        if (!(battle_get_part_frame(&self->part_set) < limit))
        {
            battle_actor_turn_to_actor(self, self->strike_target, strike_entry->unk08);
            self->unk2f48 = strike_entry->unk04;
            self->action_step++;
            self->action_counter2 = strike + 1;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleUraoukaSakkouEffect::~BattleUraoukaSakkouEffect()
{
}
