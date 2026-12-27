#include "overlays/3253-00/skills/kikousyou_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/lib/scene.h"

extern const char g_kikou_text[];

/**
 * @brief End the flight of the shot the first time it is asked to fade.
 */
void BattleKikousyouEffect::fade_out_kikousyou()
{
    if (fade_timer == 0.0f)
    {
        state = 1;
        timer = 34.0f;
    }

    fade_timer += g_frame_ticks;
}

/** Settings of the burst of sparks. */
struct KikousyouBurstParams
{
    FieldVec4A position;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
    s32 texture;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

/** Part of the shot's model that can be hidden. */
struct KikousyouPalm
{
    u8 unk00[0x6C];
    s16 is_hidden;
};

/**
 * @brief Hide the palm of the shot, stop its emitters and keep its light for the fade.
 * @param self Effect to work on.
 */
static inline void stop_kikousyou_shot(BattleKikousyouEffect* self)
{
    KikousyouPalm* palm = (KikousyouPalm*)lib_find_renderable_entry(self->model, g_kikou_text);

    if (palm != 0)
    {
        palm->is_hidden = 1;
    }

    stop_effect_emitters(&self->pool);
    self->light = (KikousyouLight*)self->model->lib_find_light_entry(g_light00_text);
    KikousyouLight* light = self->light;

    if (light != 0)
    {
        self->light_strength = light->strength;
    }

    self->advances_motion = 0;
}

/** @brief Update the shot: move it, test it for hits, then show a burst of sparks and let it fade. */
void BattleKikousyouEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();

        if (is_finished != 0 || g_battle->status->phase >= 7)
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
        float time = timer;

        switch (state)
        {
        case 3:
        case 2:
        {
            BattleSparkEmitter* sparks = new (153, g_kikousyou_object_cpp_name) BattleSparkEmitter;

            if (sparks != 0)
            {
                KikousyouBurstParams params;
                sparks->set_default_settings(&params);
                BattleState* battle = g_battle;
                params.position = position;
                params.unk88 = 3;
                params.unk8c = 20.0f;
                params.unk90 = 10.0f;
                params.unk94 = 3;
                params.unk9c = 15.0f;
                params.texture = battle->app->effect_textures->get_texture();
                params.unka0 = 20;
                params.unka8 = 1.4f;
                params.unk30 = 600.0f;
                params.unk34 = 600.0f;
                params.unk38 = 600.0f;
                params.unk40 = -400.0f;
                params.unk44 = -400.0f;
                params.unk48 = -400.0f;
                params.unkb4 = -200.0f;
                params.unkb8 = -350.0f;
                params.unkbc = 2.0f;
                params.unkc0 = 2.0f;
                params.unkd0 = 3;
                params.unkd4 = 1.0f;
                params.unkdc = 20;
                params.unke0 = 3;

                if (sparks->create_model(&params) != 0)
                {
                    ((BattleSparkModel*)sparks->model)->update_emission();
                    burst = sparks;
                }
                else
                {
                    delete sparks;
                    sparks = 0;
                    FlushCache(0);
                }
            }

            if (sparks == 0)
            {
                battle_show_debug_text(new (185, g_kikousyou_object_cpp_name) BattleDebugText, g_kikousyou_hit_particle_text);
            }

            if (state == 2)
            {
                state = 4;
            }
            else
            {
                state = 5;
            }
        }
        case 4:
        {
            FieldVec4A slow_position;
            const void* point = &position;
            const void* flight = &direction;
            vu0_move_along_xyz_scale_first(&slow_position, point, flight, 4.4117646f * g_frame_ticks);
            position = slow_position;
        }
        case 5:
        {
            float fade = 1.0f - 0.05f * time;

            if (light != 0)
            {
                fade = ee_min(fade, 1.0f);
                light->strength = light_strength * fade;
            }

            const FieldVec4A* color = &this->color;
            FieldVec4A faded_color = *color;
            float alpha = 0.75f * fade;
            alpha = ee_min(faded_color.w, alpha);
            faded_color.w = alpha;
            battle_effect_body_set_color((Battle270810Object6*)this, &faded_color);

            if (!(time < 20.0f))
            {
                light = 0;

                if (burst == 0 || burst->has_live_cells() == 0)
                {
                    delete burst;
                    burst = 0;
                    static_cast<BattleEffectOwner&>(*this).release();
                }
            }

            break;
        }
        case 1:
            if (motion_player.is_finished())
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }
        case 0:
        {
            FieldVec4A new_position;
            const void* point = &position;
            const void* flight = &direction;
            vu0_move_along_xyz_scale_first(&new_position, point, flight, 14.705882f * g_frame_ticks);
            position = new_position;

            if (time < 34.0f)
            {
                void* hit_actor;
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
                s32 hit_kind = find_effect_hit((Battle3B5210Object*)&pool, &hit_test);

                if (hit_kind == 0)
                {
                    check_attacker(attacker, 278, g_kikousyou_object_cpp_name);
                    check_attack_number(attack_kind, 279, g_kikousyou_object_cpp_name);
                    check_attack_number(attack_index, 280, g_kikousyou_object_cpp_name);
                    battle_apply_attack_hit(attacker, hit_actor, &hit_point, attack_kind, attack_index, &new_position, power, 0, 0);
                    stop_kikousyou_shot(this);
                    time = 0.0f;
                    state = 2;
                }
                else if (hit_kind == 3)
                {
                    static_cast<BattleEffectOwner&>(*this).release();
                }
                else if (end_mode == 0 && !(time < unk2a0))
                {
                    stop_kikousyou_shot(this);
                    time = 0.0f;
                    state = 3;
                }
            }
            else
            {
                state = 1;
            }

            break;
        }
        default:
            is_finished = 1;
            static_cast<BattleEffectOwner&>(*this).release();
            break;
        }

        time += g_frame_ticks;
        timer = time;
    }
}

struct Battle2E3740Object
{
    u8 unk00[0x60];
    u8 unk60[568];
    s32 unk298;
    u8 unk29c[0x4];
    float unk2a0;
    u8 unk2a4[0xC];
    u8 unk2b0[0x1A0];
    u8 unk460[0x4];
};

/**
 * @brief Load the shot and work out how long it can fly before it reaches an obstacle.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_kikousyou_effect(Battle2E3740Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    float distance = cast_battle_ray(self->unk60, self->unk2b0, self->unk460, 0, 0, 1, 500.0f, 100.0f);

    if (!(distance < 0.0f))
    {
        self->unk2a0 = 0.068f * distance;
        self->unk298 = 0;
    }
    else
    {
        self->unk2a0 = 34.0f;
        self->unk298 = 1;
    }

    return 1;
}
