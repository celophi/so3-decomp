#include "overlays/3253-00/skills/fujin.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Let the whirlwind end.
 */
void BattleFujinEffect::fade_out_fujin()
{
    if (fade_timer == 0.0f)
    {
        state = 2;
        advances_motion = 0;
    }

    fade_timer += g_frame_ticks;
}

/**
 * @brief Hit an actor with the whirlwind. The hit has no origin.
 * @param origin Unused.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void BattleEffect::hit_actor_with_fujin(s32 origin, void* contact_point, void* actor)
{
    check_attacker(attacker, 243, D_3E3520);
    check_attack_number(attack_kind, 244, D_3E3520);
    check_attack_number(attack_index, 245, D_3E3520);
    battle_apply_attack_hit(attacker, actor, contact_point, attack_kind, attack_index, 0, 0x100, 0, 0);
}

/** @brief Find the two wind models and the three nodes that spin. */
void BattleFujinEffect::on_model_created()
{
    void* model_scene = model;
    wind_model = (LibColorModel*)func_4A1120((u32)model_scene, D_3E3530);
    spin_nodes[0] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E3538);
    spin_nodes[1] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E3540);
    spin_nodes[2] = (LibTransform*)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E28B8);
    second_wind_model = (LibColorModel*)func_4A1120((u32)model_scene, D_3E3550);
}

/** Model with a scrolling texture. */
struct ScrollingWindShape
{
    u8 unk00[0x7D0];
    float scroll;
};

/**
 * @brief Get the base color of a model.
 * @param model Model to read.
 * @return Its base color.
 */
static inline const FieldVec4A* get_wind_color(const LibColorModel* model)
{
    return (const FieldVec4A*)&model->base_color_factor;
}

/**
 * @brief Set the base color of a model and work out its combined color.
 * @param model Model to color.
 * @param color Base color.
 */
static inline void set_wind_color(LibColorModel* model, const FieldVec4A* color)
{
    *(FieldVec4A*)&model->base_color_factor = *color;
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Update the whirlwind: spin it around Nel and hit whoever touches it. When its time is up it stays where it is, gets wider and fades out.
 */
void BattleFujinEffect::update()
{
    FieldVec4A node_angles;
    FieldVec4A new_scale;
    FieldVec4A hit_position;
    FieldVec4A color;
    FieldVec4A second_color;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
    ScrollingWindShape* wind = (ScrollingWindShape*)wind_model;

    if (wind != 0)
    {
        float scroll = texture_offset + 0.022727273f * g_frame_ticks;

        if (!(scroll <= 1.0f))
        {
            scroll -= 1.0f;
        }

        texture_offset = scroll;
        wind->scroll = scroll;
    }

    for (s32 i = 0; i < 3; i++)
    {
        LibTransform* node = spin_nodes[i];
        LibVector4* spin_rotation = &node->orientation;

        if (node != 0)
        {
            func_004CDA40(&node_angles, spin_rotation);
            float yaw = node_angles.y + g_frame_ticks * D_3E1E28[i];
            node_angles.y = yaw;

            if (!(yaw < 6.2831855f))
            {
                node_angles.y = yaw - 6.2831855f;
            }

            func_004E8EE0(spin_rotation, &node_angles);
        }
    }

    u8 step = state;

    if (step < 3)
    {
        position = ((BattleActor*)attacker)->position;
    }

    if ((step & 0xFF) >= 2)
    {
        float time = growth_time;
        float width = 1.0f + 0.0005f * time * time;
        new_scale.y = 1.0f;
        new_scale.w = 1.0f;
        new_scale.x = width;
        new_scale.z = width;
        model_scale = new_scale;
        time += g_frame_ticks;
        growth_time = time;
    }

    switch (step & 0xFF)
    {
    case 0:
        float start_time = timer + g_frame_ticks;
        timer = start_time;

        if (!(start_time < 84.0f))
        {
            state++;
            has_started = 1;
            hit_interval = 8.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            state++;
            return;
        }

        hit_position = position;
        float height = ((BattleActor*)attacker)->height;
        hit_position.y -= 0.5f * height;
        test_effect_hit((Battle3B5870Object*)&pool, &hit_position, 3, 4);
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < duration))
        {
            state++;
            return;
        }

        break;
    case 2:
        float opacity = 0.0f;

        if (wind_model != 0)
        {
            color = *(const FieldVec4A*)&wind_model->base_color_factor;
            opacity = color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            set_wind_color(wind_model, &color);

            if (second_wind_model != 0)
            {
                set_wind_color(second_wind_model, &color);
            }
        }
        else if (second_wind_model != 0)
        {
            second_color = *get_wind_color(second_wind_model);
            opacity = second_color.w - 0.033333335f * g_frame_ticks;
            opacity = ee_max(opacity, 0.0f);
            second_color.w = opacity;
            set_wind_color(second_wind_model, &second_color);
        }

        if (opacity <= 0.0f)
        {
            stop_effect_emitters(&pool);
            state++;
            return;
        }

        break;
    default:
        if (!((BattleEffectOwner*)(&pool))->has_live_particles())
        {
            is_finished = 1;

            if (releases_itself != 0)
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleFujinEffect::~BattleFujinEffect()
{
}

/**
 * @brief Remove the whirlwind once it has finished and end the ability. When the battle is over it is faded out.
 */
void BattleNelActor::update_active_fujin()
{
    if (g_battle->status->phase <= 4)
    {
        BattleFujinEffect* effect = fujin_effect.object;

        if (effect != 0)
        {
            if (effect->is_finished != 0)
            {
                ability_active = 0;
                has_placed_object = 0;
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, fujin_effect.pool, fujin_effect.slot);
                void* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }
            }
        }
        else
        {
            ability_active = 0;
            has_placed_object = 0;
            void* leftover_sequencer = this->sequencer;

            if (leftover_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, leftover_sequencer, 3);
                this->sequencer = 0;
            }
        }
    }
    else
    {
        BattleFujinEffect* ending_effect = fujin_effect.object;

        if (ending_effect != 0)
        {
            bool is_loaded = fujin_effect.is_registered();

            if (is_loaded != 0)
            {
                ending_effect->is_fading = 1;
                ending_effect->fade_rate = 0.035714287f;
                ending_effect->releases_itself = 1;
            }

            fujin_effect.clear();
        }
    }
}

/**
 * @brief Update Fujin: create the whirlwind around Nel. Its time grows with the level of the ability.
 */
void BattleNelActor::update_fujin_skill()
{
    FieldVec4A start_position;
    float extra_time;

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        void* old_sequencer = sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            sequencer = 0;
        }

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (58, D_3E3558) BattleDebugText, D_3E3570);
        }

        BattleFujinEffect* effect = new (61, D_3E3558) BattleFujinEffect;

        if (effect != 0)
        {
            effect->target = target;
            effect->attacker = this;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = this->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            start_position = position;
            effect->position = start_position;
            effect->unk458[0] = 0;
            s32 shape_source = battle_get_indexed_entry(ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), shape_data, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 effect_slot = battle_add_effect(effects, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        has_failed = 0;
                        effect->hit_mode = 2;
                        effect->pool = 2;
                        effect->slot = effect_slot;
                        fujin_effect.pool = 2;
                        fujin_effect.slot = effect_slot;
                        fujin_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, effect_slot);
                        s32 level = get_ability_level(0x43);

                        if (level < 0)
                        {
                            level = -level;
                        }

                        switch (level)
                        {
                        case 0:
                            extra_time = 0.0f;
                            break;
                        case 3:
                        case 2:
                        case 1:
                            extra_time = 180.0f;
                            break;
                        case 7:
                        case 6:
                        case 5:
                        case 4:
                            extra_time = 300.0f;
                            break;
                        default:
                            extra_time = 480.0f;
                            break;
                        }

                        effect->duration = 84.0f + extra_time;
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
            battle_show_debug_text(new (130, D_3E3558) BattleDebugText, D_3E3588);
        }

        fujin_effect.object = effect;
        action_step++;
        action_counter2 = 0;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
