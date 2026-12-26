#include "overlays/3253-00/skills/kuhazan.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/skills/skill_checks.h"

/**
 * @brief Let the blade of air fade and stop it from hitting, the first time it is asked to fade.
 * @param self Effect to work on.
 */
void fade_out_kuhazan(BattleKuhazanEffect* self)
{
    if (self->fade_timer == 0.0f && self->state == 0)
    {
        self->timer = 20.0f;
        self->second_step = 1;
    }

    self->fade_timer += g_frame_ticks;
}

/** Part of the blade's model that shows its trail. */
struct KuhazanTube
{
    u8 unk00[0x6C];
    s16 is_hidden;
};

/** The members of a light that the blade fades. */
struct KuhazanLight
{
    u8 unk00[0x22C];
    float brightness;
};

/** The members of a model part that the blade fades. */
struct KuhazanModelPart
{
    u8 unk00[0x270];
    FieldVec4A color;
    u8 unk280[0x16C];
    float glow;
};

/**
 * @brief Hide the trail of the blade and stop its particles.
 * @param self Effect to work on.
 */
static inline void stop_kuhazan_blade(BattleKuhazanEffect* self)
{
    KuhazanTube* tube = (KuhazanTube*)func_004A1120(self->model, D_3E4768);

    if (tube != 0)
    {
        tube->is_hidden = 1;
    }

    stop_effect_emitters(&self->pool);
}

/** @brief Update the blade of air: move it, test it for hits and let it fade. */
void BattleKuhazanEffect::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&pool);
    float time = timer;

    switch (state)
    {
    case 2:
    {
        bool has_faded = 0;
        KuhazanLight* light = (KuhazanLight*)lights;

        if (light != 0)
        {
            float brightness = 1.0f - 0.083333336f * time;

            if (brightness <= 0.0f)
            {
                brightness = 0.0f;
                has_faded = 1;
            }

            light->brightness = brightness;
        }
        else
        {
            has_faded = 1;
        }

        if (has_faded && has_live_particles((BattleEffectOwner*)&pool) == 0)
        {
            state = 4;
        }

        break;
    }
    case 3:
    {
        if (!(time < 56.0f))
        {
            state = 4;
        }

        float brightness = 1.0f - 0.055555556f * time;
        brightness = ee_max(brightness, 0.0f);
        FieldVec4A color;
        color.x = brightness;
        color.y = brightness;
        color.z = brightness;
        color.w = brightness;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        KuhazanLight* light = (KuhazanLight*)lights;

        if (light != 0)
        {
            light->brightness = brightness;
        }

        FieldVec4A new_position;
        const void* point = &position;
        const void* flight = &direction;
        vu0_move_along_xyz_scale_first(&new_position, point, flight, 50.0f * g_frame_ticks);
        battle_sample_ground_height(g_battle->app->stage_holder->stage, &new_position, (Battle265660Object3*)&new_position.y);
        position = new_position;
        break;
    }
    case 0:
    {
        if (!(time < 20.0f))
        {
            float brightness = 1.0f - 0.16666667f * (time - 20.0f);

            if (brightness <= 0.0f)
            {
                brightness = 0.0f;
                state = 3;
            }

            KuhazanLight* light = (KuhazanLight*)lights;

            if (light != 0)
            {
                light->brightness = brightness;
            }

            for (s32 i = 0; i < 3; i++)
            {
                KuhazanModelPart* part = ((KuhazanModelPart**)emitters)[i];

                if (part != 0)
                {
                    FieldVec4A color = *(const FieldVec4A*)&part_colors[i];
                    color.w *= brightness;
                    part->color = color;

                    if (brightness == 0.0f)
                    {
                        part->glow = 0.0f;
                    }
                }
            }
        }

        FieldVec4A new_position;
        const void* point = &position;
        const void* flight = &direction;
        vu0_move_along_xyz_scale_first(&new_position, point, flight, 50.0f * g_frame_ticks);
        void* hit_actor;
        s32 hit_kind;

        if (second_step == 0)
        {
            Battle2B8E30Object8 hit_test;
            u8 one = 1;
            hit_test.unk0c = one;
            hit_test.unk0f = one;
            hit_test.unk11 = 4;
            hit_test.unk00 = (s32)&new_position;
            hit_test.unk04 = (s32)&hit_point;
            hit_test.unk08 = (s32)&hit_actor;
            hit_test.unk0d = 0;
            hit_test.unk0e = 0;
            hit_kind = find_effect_hit((Battle3B5210Object*)&pool, &hit_test);
        }
        else
        {
            hit_kind = -1;
        }

        if (hit_kind == 0)
        {
            check_attacker(attacker, 276, D_3E4770);
            check_attack_number(attack_kind, 277, D_3E4770);
            check_attack_number(attack_index, 278, D_3E4770);
            battle_apply_attack_hit(attacker, hit_actor, &hit_point, attack_kind, attack_index, &new_position, 0x100, 0, 0);
            stop_kuhazan_blade(this);
            time = 0.0f;
            state = 2;
        }
        else if (hit_kind == 3)
        {
            state = 4;
        }
        else if (!(time < unk2a0))
        {
            if (end_mode == 0)
            {
                stop_kuhazan_blade(this);
                time = 0.0f;
                state = 2;
            }
            else
            {
                state = 3;
                time = 0.0f;
            }
        }

        position = new_position;
        break;
    }
    case 4:
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }

    time += g_frame_ticks;
    timer = time;
}

/**
 * @brief Load the blade of air, work out how far it can fly, and keep the colors of its parts for the fade.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_kuhazan_effect(BattleKuhazanEffect* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    FieldVec4A start = self->position;
    start.y -= 25.0f;
    float distance = cast_battle_ray(&start, &self->direction, &self->hit_point, 0, 0, 1, 1300.0f, 100.0f);

    if (!(distance < 0.0f))
    {
        self->unk2a0 = 0.02f * distance;
        self->end_mode = 0;
    }
    else
    {
        self->unk2a0 = 26.0f;
        self->end_mode = 1;
    }

    for (s32 i = 0; i < 3; i++)
    {
        KuhazanModelPart* part = ((KuhazanModelPart**)self->emitters)[i];

        if (part != 0)
        {
            *(FieldVec4A*)&self->part_colors[i] = part->color;
        }
    }

    return 1;
}
