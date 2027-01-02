#include "overlays/3454-00/skills/kikousyou_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/battle_spark_settings.h"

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

class Battle2E3160Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

/**
 * @brief Hide the palm of the shot, stop its emitters and keep its light for the fade.
 * @param self Effect to work on.
 */
static inline void stop_kikousyou_shot(BattleKikousyouEffect* self)
{
    LibModel* palm = (LibModel*)lib_find_renderable_entry(self->model, g_kikou_text);

    if (palm != 0)
    {
        palm->draw_flags = 1;
    }

    self->stop_effect_emitters();
    self->light = (LibLight*)self->model->lib_find_light_entry(g_light00_text);
    LibLight* light = self->light;

    if (light != 0)
    {
        self->light_strength = light->color.w;
    }

    self->advances_motion = 0;
}

/** @brief Update the shot: move it, test it for hits, then show a burst of sparks and let it fade. */
void BattleKikousyouEffect::update()
{
    BattleActor* hit_actor;
    BattleSparkSettings params;
    FieldVec4A slow_position;
    FieldVec4A faded_color;
    FieldVec4A position;
    BattleHitQuery hit_test;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();

        if (is_finished != 0 || g_battle->status->phase >= 7)
        {
            ((Battle2E3160Object2*)&pool)->func_slot0C();
        }
        else
        {
            u8 state = this->state;
            float time = timer;

            switch (state)
            {
            case 3:
            case 2:
                BattleSparkEmitter* burst = new (0) BattleSparkEmitter;

                if (burst != 0)
                {
                    burst->set_default_settings(&params);
                    BattleState* battle = g_battle;
                    params.position = this->position;
                    params.emission_flags = 3;
                    params.emission_rate = 20.0f;
                    params.offscreen_emission_rate = 10.0f;
                    params.primitive = 3;
                    params.start_radius = 15.0f;
                    params.image_file = battle->app->effect_textures->get_texture();
                    params.image_index = 20;
                    params.velocity_spread = 1.4f;
                    params.velocity.x = 600.0f;
                    params.velocity.y = 600.0f;
                    params.velocity.z = 600.0f;
                    params.acceleration.x = -400.0f;
                    params.acceleration.y = -400.0f;
                    params.acceleration.z = -400.0f;
                    params.alpha_speed = -200.0f;
                    params.alpha_acceleration = -350.0f;
                    params.width = 2.0f;
                    params.height = 2.0f;
                    params.trail_kind = 3;
                    params.trail_step = 1.0f;
                    params.spark_count = 20;
                    params.trail_length = 3;

                    if (burst->create_model(&params) != 0)
                    {
                        ((BattleSparkModel*)burst->model)->update_emission();
                        this->burst = burst;
                    }
                    else
                    {
                        delete burst;

                        FlushCache(0);
                    }
                }

                if (this->state == 2)
                {
                    this->state = 4;
                }
                else
                {
                    this->state = 5;
                }
            case 4:
                const void* point = &this->position;
                const void* direction = (u8*)&this->direction;
                vu0_move_along_xyz_scale_first(&slow_position, point, direction, 4.4117646f * g_frame_ticks);
                this->position = slow_position;
            case 5:
                float fade = 1.0f - 0.05f * time;

                if (this->light != 0)
                {
                    fade = ee_min(fade, 1.0f);
                    this->light->color.w = light_strength * fade;
                }

                const FieldVec4A* color = &this->color;
                faded_color = *color;
                float alpha = 0.75f * fade;
                alpha = ee_min(faded_color.w, alpha);
                faded_color.w = alpha;
                battle_effect_body_set_color((BattleModelObject*)this, &faded_color);

                if (!(time < 20.0f))
                {
                    this->light = 0;
                    BattleSparkEmitter* running_burst = (BattleSparkEmitter*)this->burst;

                    if (running_burst == 0 || running_burst->has_live_cells() == 0)
                    {
                        BattleSparkEmitter* finished_burst = (BattleSparkEmitter*)this->burst;

                        delete finished_burst;

                        this->burst = 0;
                        ((Battle2E3160Object2*)&pool)->func_slot0C();
                    }
                }

                break;
            case 1:
                if (motion_player.is_finished())
                {
                    ((Battle2E3160Object2*)&pool)->func_slot0C();
                }
            case 0:
                const void* point2 = &this->position;
                const void* direction2 = (u8*)&this->direction;
                vu0_move_along_xyz_scale_first(&position, point2, direction2, 14.705882f * g_frame_ticks);
                this->position = position;

                if (time < 34.0f)
                {
                    u8 one = 1;
                    hit_test.hits_actors = one;
                    hit_test.hits_target_side = one;
                    hit_test.shape_mask = FIRST_HIT_SHAPE;
                    hit_test.position = &position;
                    hit_test.contact = (FieldVec4A*)hit_point;
                    hit_test.actor = &hit_actor;
                    hit_test.hits_objects = 0;
                    hit_test.hits_ground = 0;
                    s32 hit_kind = find_effect_hit(&hit_test);

                    if (hit_kind == 0)
                    {
                        battle_apply_attack_hit(attacker, hit_actor, hit_point, attack_kind, attack_index, &position,
                                                (s32)(power_rate * power), 0, 0);
                        stop_kikousyou_shot(this);
                        time = 0.0f;
                        this->state = 2;
                    }
                    else if (hit_kind == 3)
                    {
                        ((Battle2E3160Object2*)&pool)->func_slot0C();
                    }
                    else if (end_mode == 0 && !(time < unk2a0))
                    {
                        stop_kikousyou_shot(this);
                        time = 0.0f;
                        this->state = 3;
                    }
                }
                else
                {
                    this->state = 1;
                }

                break;
            default:
                is_finished = 1;
                ((Battle2E3160Object2*)&pool)->func_slot0C();
                break;
            }

            time += g_frame_ticks;
            timer = time;
        }
    }
}

/**
 * @brief Load the shot and work out how long it can fly before it reaches an obstacle.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_kikousyou_effect(BattleKikousyouEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(((BattleEffect*)self)->BattleEffect::load(model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    float distance = cast_battle_ray(&self->position, &self->direction, self->hit_point, 0, 0, 1, 500.0f, 100.0f);

    if (!(distance < 0.0f))
    {
        self->unk2a0 = 0.068f * distance;
        self->end_mode = 0;
    }
    else
    {
        self->unk2a0 = 34.0f;
        self->end_mode = 1;
    }

    return 1;
}
