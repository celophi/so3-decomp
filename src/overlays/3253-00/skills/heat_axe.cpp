#include "overlays/3253-00/skills/heat_axe.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Create the explosion where the axe strikes the ground.
 * @param position Position of the explosion.
 */
void BattleHeatAxeEffect::create_heat_axe_explosion(const FieldVec4A* position)
{
    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* explosion = new (261, D_3E2DB0) BattleGeneralAttack;

        if (explosion != 0)
        {
            explosion->target = target;
            explosion->attacker = attacker;
            static_cast<BattleEffectOwner&>(*explosion).link_owner();
            set_effect_origin(explosion, attack_kind, attack_index);
            explosion->position = *position;
            s32 shape_source;
            s32 shape_data;
            BattleIndexedData* record = ability_record;
            shape_source = battle_get_indexed_entry(record, 4);
            shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(ability_record, 5) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (explosion->load((void*)battle_get_indexed_entry(record, 3), battle_get_indexed_entry(record, 5), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, 1, 2);

                    if (slot >= 0)
                    {
                        explosion->hit_mode = 2;
                        explosion->pool = 2;
                        explosion->slot = slot;
                        has_failed = 0;
                        explosion->power = 0x40;
                        explosion->hit_interval = 16.0f;
                        add_attack_window((Battle3C8390Object2*)explosion, 4, 1.0f, 32.0f);

                        if (((BattleEffectOwner*)(&explosion->pool))->allocate_sound_slots(1) != 0)
                        {
                            s32 sound = play_sound_at_emitter(explosion->sound_emitter, 382, 0x7F);
                            set_effect_sound(*explosion, 0, sound);
                        }
                    }
                }
            }

            if (has_failed)
            {
                explosion->destroy();
                explosion = 0;
                FlushCache(0);
            }
        }

        if (explosion == 0)
        {
            battle_show_debug_text(new (301, D_3E2DB0) BattleDebugText, D_3E2DD0);
        }
    }
}

/**
 * @brief Update the axe.
 *
 * It follows its holder and hits between the times 160 and 165. Then it creates an explosion if the ground is close. When it was canceled it fades out.
 *
 */
void BattleHeatAxeEffect::update()
{
    float ground;
    FieldVec4A hit_position;
    FieldVec4A blast_position;
    FieldVec4A color;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    bool has_ended = 0;

    if (is_canceled == 0)
    {
        if (!battle_part_is_finished(&part_set))
        {
            position = holder->position;
            rotation = holder->rotation;
            float time = timer;

            if (has_struck == 0)
            {
                if (time <= 165.0f)
                {
                    if (160.0f <= time)
                    {
                        if (hit_node != 0)
                        {
                            if (!hit_node->matrix_ready)
                            {
                                hit_node->update_transform_matrix();
                            }

                            LibTransform* node = hit_node;
                            hit_position.x = node->transform.m[0][3];
                            hit_position.y = node->transform.m[1][3];
                            hit_position.z = node->transform.m[2][3];
                            hit_position.w = 1.0f;
                        }
                        else
                        {
                            hit_position = position;
                        }

                        test_effect_hit((Battle3B5870Object*)&pool, &hit_position, 0xF, 4);
                    }
                }
                else
                {
                    has_struck = 1;

                    if (hit_node != 0)
                    {
                        if (!hit_node->matrix_ready)
                        {
                            hit_node->update_transform_matrix();
                        }

                        LibTransform* node = hit_node;
                        blast_position.x = node->transform.m[0][3];
                        blast_position.y = node->transform.m[1][3];
                        blast_position.z = node->transform.m[2][3];
                        blast_position.w = 1.0f;
                    }
                    else
                    {
                        blast_position = position;
                    }

                    g_battle->app->stage_holder->stage->sample_ground_height(&blast_position, (Battle265660Object3*)&ground);

                    if (ground <= 60.0f + blast_position.y)
                    {
                        blast_position.y = ground;
                        create_heat_axe_explosion(&blast_position);
                    }
                }
            }

            time += g_frame_ticks;
            timer = time;
        }
        else
        {
            has_ended = 1;
        }
    }
    else
    {
        if (fading_shape != 0)
        {
            float fade_time = timer;

            if (fade_time <= 10.0f)
            {
                color = *(FieldVec4A*)&fading_shape->base_color_factor;
                color.w = ee_max(1.0f - 0.1f * fade_time, 0.0f);
                LibColorModel* shape = fading_shape;
                *(FieldVec4A*)&shape->base_color_factor = color;
                vu0_multiply_xyzw(&shape->combined_color_factor, &shape->base_color_factor, &shape->color_modulation);
                fade_time += g_frame_ticks;
                timer = fade_time;
            }
            else if (((BattleEffectOwner*)(&pool))->has_live_particles() == 0)
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }
    }

    if (has_ended)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }
}

/**
 * @brief Load the effect and find the point of the axe that hits.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleHeatAxeEffect::load_heat_axe(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    hit_node = (LibTransform*)lib_find_named_entry(model, (char*)D_3E28A8);
    return 1;
}

/** @brief Destroy the object. */
BattleHeatAxeEffect::~BattleHeatAxeEffect()
{
}

/**
 * @brief Stop the ability. An axe that has not struck yet is hidden and fades out.
 */
void BattleRogerActor::stop_heat_axe()
{
    ability_active = 0;
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleHeatAxeEffect* effect = (BattleHeatAxeEffect*)ability_effect.object;

        if (effect != 0)
        {
            if (action_step <= 1)
            {
                bool is_loaded = ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->is_canceled = 1;
                    effect->timer = 0;
                    effect->advances_motion = 0;
                    stop_effect_emitters(&effect->pool);
                    LibTransform* flame_shape = (LibTransform*)func_004A1120(effect->model, (const char*)D_3E2D98);

                    if (flame_shape != 0)
                    {
                        flame_shape->draw_flags = 1;
                    }

                    effect->fading_shape = (LibColorModel*)func_004A1120(effect->model, (const char*)D_3E2DA0);
                }
            }

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

float func_004E7600(void* object0, void* object1);

/**
 * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
 */
void BattleRogerActor::update_heat_axe_skill()
{
    FieldVec4A start;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A movement;
    FieldVec4A no_movement;
    float frame = battle_get_part_frame(&part_set);

    if (126.0f <= frame && frame <= 164.0f)
    {
        start = position;
        goal = target->position;
        goal.y = 0.0f;
        start.y = 0.0f;

        if (frame <= 162.0f)
        {
            func_004E7600(&rotation, &direction);
            turn_direction_toward(&start, &goal, &direction, 0.13962634f, 0);
            clear_vector((LibVector4*)&angles);
            angles.w = 1.0f;
            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&rotation, &angles);
        }
        else
        {
            func_004E7600(&rotation, &direction);
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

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
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* current_sequencer = sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            sequencer = 0;
        }

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 8));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (96, D_3E2DE8) BattleDebugText, D_3E2E00);
        }

        BattleHeatAxeEffect* effect = new (99, D_3E2DE8) BattleHeatAxeEffect;

        if (effect != 0)
        {
            effect->target = target;
            effect->attacker = this;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = this->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->model->linked = model;
            effect->holder = this;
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
                        effect->ability_record = ability_data;
                        effect->pool = 4;
                        effect->slot = effect_slot;
                        effect->hit_mode = 2;
                        has_failed = 0;
                        ability_effect.pool = 4;
                        ability_effect.slot = effect_slot;
                        ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, effect_slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (136, D_3E2DE8) BattleDebugText, D_3E2E20);
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(frame < 156.0f))
        {
            action_step = step + 1;
            ability_effect.object = 0;
        }

        break;
    case 2:
        float distance = vector_distance(&start, &goal);
        distance *= 0.5f;
        float speed = distance;
        speed = ee_min(speed, 65.0f);

        if (frame < 164.0f)
        {
            vu0_scale_xyz(&movement, &direction, speed);
            knock_back_actor((Battle2928D0Object2*)this, &movement, 0, 1);
            return;
        }

        clear_vector((LibVector4*)&no_movement);
        knock_back_actor((Battle2928D0Object2*)this, &no_movement, 0, 1);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* last_sequencer = sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}
