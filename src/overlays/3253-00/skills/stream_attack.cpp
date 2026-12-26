#include "overlays/3253-00/skills/stream_attack.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/stream_attack_object.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Update Stream Attack.
 *
 * Roger runs off in a random direction and steers at the target with a growing speed. When an opponent is near he starts the blow, else the skill ends. Two of
 * his models fade out during the blow and come back after it.
 *
 * @param self Roger.
 */
void update_stream_attack_skill(BattleRogerActor* self)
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
    FieldVec4A direction;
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
    FieldVec4A dust_position;
    FieldVec4A dust_rotation;
    FieldVec4A fading_color;
    FieldVec4A returning_color;

    if (g_battle->status->phase >= 6)
    {
        u8 step = self->action_step;

        if (step >= 6 && step <= 7)
        {
            self->unk2fc8 = 0.0f;
            self->action_step = 8;
        }
        else
        {
            self->action_step = 9;
        }
    }

    u8 current_step = self->action_step;

    switch (current_step)
    {
    case 0:
        self->ability_active = 0;
        self->unkcda = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            BattleEffect* mine = self->mines[i].object;

            if (mine != 0)
            {
                bool is_live = is_effect_live(&self->mines[i]);

                if (is_live)
                {
                    mine->is_fading = 1;
                    mine->fade_rate = 0.035714287f;
                }

                self->mines[i].clear();
            }
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->has_shell_hit = 0;
        void* current_sequencer = self->sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 0xB));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (93, D_3E3030) BattleDebugText, D_3E3050);
        }

        BattleStreamAttackEffect* effect = new (96, D_3E3030) BattleStreamAttackEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability_index = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability_index;
            effect->model->linked = (LibEntryManager*)self->model;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->unk458[0] = 0;
            effect->record = ability_data;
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
                    s32 effect_slot = battle_add_effect(effects, effect, 1, 4);

                    if (effect_slot >= 0)
                    {
                        effect->ends_itself = 1;
                        effect->waits_for_particles = 1;
                        effect->unk298 = 3;
                        effect->unk29c = 0;
                        effect->unk290 = 4;
                        has_failed = 0;
                        effect->unk294 = effect_slot;
                        self->ability_effect.pool = 4;
                        self->ability_effect.slot = effect_slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, effect_slot);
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

        if (effect == 0)
        {
            battle_show_debug_text(new (148, D_3E3030) BattleDebugText, D_3E3070);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 33.0f))
        {
            battle_actor_turn_to_actor(self, self->target, (float)0.083333336f);
            self->action_step++;
        }

        break;
    case 2:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            set_motion_hold(&self->part_set, (u8)1);
            self->rush_timer = 15.0f;
            self->unk2fc4 = 0.05235988f;
            self->unk2fcc = 0.0f;
            self->action_step++;
            func_004E7600(&self->rotation, &direction);
            clear_vector((LibVector4*)&random_point);
            clear_vector((LibVector4*)&zero);
            random_point.x = 1.0f - 2.0f * battle_random_fraction();
            random_point.z = 1.0f - 2.0f * battle_random_fraction();
            turn_direction_toward((void*)&zero, (void*)&random_point, (Battle3ADD30Object*)&direction, (float)1.0471976f, 0);
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&self->rotation, &angles);
            vu0_scale_xyz(&movement, &direction, 15.0f);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
            self->unk2fb0 = self->position;
            return;
        }

        break;
    case 3:
        if (battle_actor_is_down(self->target) || is_out_of_battle((const BattleObjectB84*)self->target))
        {
            stop_stream_attack(self);
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            return;
        }

        speed = self->rush_timer;
        speed += 0.4f * g_frame_ticks;
        speed = ee_min(speed, 30.0f);
        self->rush_timer = speed;
        turn_rate = self->unk2fc4;
        turn_rate += 0.0034906585f * g_frame_ticks;
        turn_rate = ee_min(turn_rate, 0.43633232f);
        self->unk2fc4 = turn_rate;
        func_004E7600(&self->rotation, &run_direction);
        turn_direction_by_yaw_pitch(&self->position, &self->target->position, (Battle3AE190Object*)&run_direction, turn_rate, (float)0.0f);
        clear_vector((LibVector4*)&run_angles);
        func_004E9850(&run_angles, &run_direction, 0.0f);
        func_004E8EE0(&self->rotation, &run_angles);
        vu0_scale_xyz(&run_movement, &run_direction, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&run_movement, 0, 1);
        BattleStreamAttackEffect* attack_effect = (BattleStreamAttackEffect*)self->ability_effect.object;
        bool is_loaded = self->ability_effect.is_registered();

        if (!is_loaded)
        {
            self->ability_effect.object = 0;
            attack_effect = 0;
        }

        if (is_motion_held(&self->part_set) != 0)
        {
            battle_set_part_frame(&self->part_set, (float)55.0f);

            if (attack_effect != 0)
            {
                battle_set_part_frame(&attack_effect->part_set, (float)55.0f);
            }

            resume_motion(&self->part_set);
        }

        bool is_time_up = 0;
        float run_time = self->unk2fcc + g_frame_ticks;
        self->unk2fcc = run_time;

        if (!(run_time < 100.0f))
        {
            is_time_up = 1;
        }

        bool must_stop = 0;

        if (battle_actor_is_down(self->target) || is_out_of_battle((const BattleObjectB84*)self->target))
        {
            must_stop = 1;
        }
        else
        {
            const FieldVec4A* position = &self->position;
            current_position = *position;
            previous_position = self->unk2fb0;
            self->unk2fb0 = current_position;
            goal = self->target->position;
            goal.y = current_position.y;

            if (vector_distance(&current_position, &previous_position) < 5.0f || vector_distance(&current_position, &goal) < 50.0f || is_time_up)
            {
                clear_vector((LibVector4*)&no_movement);
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
                search_center = current_position;
                current_position.x += 80.0f * run_direction.x;
                current_position.z += 80.0f * run_direction.z;
                characters = g_battle->app->characters;
                is_actor_near = 0;
                side = get_actor_side(self->target);
                s32 actor_index = 0;

                while (actor_index < 0xB)
                {
                    BattleActor* actor = characters->actors[actor_index];

                    if (actor != 0 && (side & 0xFF) == get_actor_side(actor) && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor) && (is_actor_in_range(&search_center, actor, 160.0f) & 0xFF))
                    {
                        if (attack_effect != 0)
                        {
                            attack_effect->target = actor;
                        }

                        battle_actor_turn_to_actor(self, actor, (float)0.05f);
                        is_actor_near = 1;
                        break;
                    }

                    actor_index++;
                }

                skip_motion_movement(&self->part_set);
                set_motion_hold(&self->part_set, (u8)0);

                if (is_actor_near)
                {
                    battle_set_part_frame(&self->part_set, (float)80.0f);

                    if (attack_effect != 0)
                    {
                        battle_set_part_frame(&attack_effect->part_set, (float)80.0f);
                    }

                    void* run_sequencer = self->sequencer;

                    if (run_sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, run_sequencer, 20);
                        self->sequencer = 0;
                    }

                    self->sequencer =
                        battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 0xC));
                    resume_motion(&self->part_set);
                    self->action_step++;
                }
                else
                {
                    must_stop = 1;
                }
            }
        }

        if (must_stop)
        {
            self->ability_active = 0;

            if (attack_effect != 0)
            {
                static_cast<BattleEffectOwner&>(*attack_effect).release();
                self->ability_effect.object = 0;
            }

            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* stopped_sequencer = self->sequencer;

            if (stopped_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, stopped_sequencer, 3);
                self->sequencer = 0;
            }

            resume_motion(&self->part_set);
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase <= 4)
        {
            BattleEffect* dust = new (362, D_3E3030) BattleEffect;

            if (dust != 0)
            {
                dust->target = self;
                dust->unk338 = self;
                static_cast<BattleEffectOwner&>(*dust).link_owner();
                dust->unk458[0] = 0;
                dust_position = self->position;
                dust->position = dust_position;
                dust_rotation = self->rotation;
                dust->rotation = dust_rotation;
                bool has_dust_failed = 1;
                BattleIndexedData* dust_record = &self->ability_data[find_ability_slot(self, self->ability)];

                if (dust->load((void*)battle_get_indexed_entry(dust_record, 3), battle_get_indexed_entry(dust_record, 4), 0, 0) & 0xFF)
                {
                    s32 dust_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, dust, 1, 2);

                    if (dust_slot >= 0)
                    {
                        dust->ends_itself = 1;
                        dust->waits_for_particles = 1;
                        dust->unk298 = 3;
                        dust->unk29c = 0;
                        dust->unk290 = 2;
                        dust->unk294 = dust_slot;
                        has_dust_failed = 0;
                    }
                }

                if (has_dust_failed)
                {
                    delete dust;
                    dust = 0;
                    FlushCache(0);
                }
            }

            if (dust == 0)
            {
                battle_show_debug_text(new (398, D_3E3030) BattleDebugText, D_3E3090);
            }
        }

        self->action_step++;
        break;
    case 5:
        if (!(battle_get_part_frame(&self->part_set) < 107.0f))
        {
            if (self->axe_shapes[0] != 0)
            {
                ((LibColorModel*)self->axe_shapes[0])->set_blend_mode(2);
            }

            if (self->axe_shapes[1] != 0)
            {
                ((LibColorModel*)self->axe_shapes[1])->set_blend_mode(2);
            }

            self->unk2fc8 = 0.0f;
            self->action_step++;
            return;
        }

        break;
    case 6:
        fade_time = self->unk2fc8 + g_frame_ticks;

        if (!(fade_time < 5.0f))
        {
            fade_time = 5.0f;
            self->action_step = current_step + 1;
        }

        s32 fading_index = 0;
        self->unk2fc8 = fade_time;

        while (fading_index < 2)
        {
            LibColorModel* fading_model = (LibColorModel*)self->axe_shapes[fading_index];

            if (fading_model != 0)
            {
                fading_color = *get_skill_model_color(fading_model);
                fading_color.w = 128.0f - 25.6f * fade_time;
                set_skill_model_color(fading_model, &fading_color);
            }

            fading_index++;
        }

        break;
    case 7:
        if (!(battle_get_part_frame(&self->part_set) < 174.0f))
        {
            self->unk2fc8 = 0.0f;
            self->action_step++;
            return;
        }

        break;
    case 8:
        return_time = self->unk2fc8 + g_frame_ticks;
        bool is_done = 0;

        if (!(return_time < 4.0f))
        {
            is_done = 1;
            return_time = 4.0f;
            self->action_step = current_step + 1;
        }

        s32 returning_index = 0;
        self->unk2fc8 = return_time;

        while (returning_index < 2)
        {
            LibColorModel* returning_model = (LibColorModel*)self->axe_shapes[returning_index];

            if (returning_model != 0)
            {
                returning_color = *get_skill_model_color(returning_model);
                returning_color.w = 25.6f * return_time;
                set_skill_model_color(returning_model, &returning_color);

                if (is_done)
                {
                    returning_model->set_blend_mode(0);
                }
            }

            returning_index++;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            s32 release_delay = self->has_shell_hit != 0 ? 60 : 0;
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, release_delay);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleStreamAttackEffect::~BattleStreamAttackEffect()
{
}
