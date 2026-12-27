#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/faint_light_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/interface/inline_methods.h"
#include "overlays/3253-00/magic/fairy_light.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

struct Battle38DFF0Object
{
    u8 unk00[0x60];
    u8 unk60[724];
    void* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x4];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0xFC];
    s32 unk4a4;
};

/**
 * @brief End the light. If it has not reached its target yet, the spell is applied now.
 * @param self Effect to work on.
 */
void fade_out_fairy_light(Battle38DFF0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        if (self->unk36c < 2)
        {
            battle_apply_attack_hit(self->unk338, self->unk334, self->unk60, self->unk358, self->unk35c, 0, 0x100, 0, 0);
        }

        self->unk36c = 3;
        s32 particles = self->unk4a4;

        if (particles != 0)
        {
            stop_effect_emitters((void*)(particles + 0xD0));
        }
    }

    self->unk364 += g_frame_ticks;
}

class Battle38E0A0Object12;
class Battle38E0A0Object3;
struct BattleResetFields69020;

class Battle38E0A0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position);
};

class Battle38E0A0Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A* position, float time, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent);
};

/**
 * @brief Wrap an angle that passed a full turn.
 * @param angle Angle in radians.
 * @return Wrapped angle.
 */
static inline float wrap_turn(float angle)
{
    if (!(angle < 6.2831855f))
    {
        angle -= 6.2831855f;
    }

    return angle;
}

/**
 * @brief Set the next middle point from the curve.
 * @param self Object.
 * @param t Place along the curve from 0 to 1.
 * @return New middle point.
 */
static inline FieldVec4A update_middle(BattleFairyLightEffect* self, float t)
{
    FieldVec4A point = ((LibVectorCurveTrack*)(Battle38E0A0Object12*)self->curve)->sample_once(t);
    return self->middle_point = point;
}

/**
 * @brief Start the particles that surround the target once the light has reached it.
 */
void BattleFairyLightEffect::create_fairy_light_particles()
{
    BattleModelEffect* effect = new (591, g_fairy_object_cpp_name) BattleModelEffect;

    if (effect != 0)
    {
        effect->target = target;

        if (effect->load((void*)hit_effect_data, 0, 0))
        {
            effect->sound_emitter->set_translation_vector((LibVector4*)&((BattleActorBody*)target)->position);
            FieldVec4A scale;
            ((BattleEffectOwner*)(&effect->pool))->get_target_scale(&scale, 2);
            effect->model_scale = scale;
            hit_effect = effect;
        }
        else if (effect != 0)
        {
            effect->destroy();
            effect = 0;
        }
    }

    if (effect == 0)
    {
        battle_show_debug_text(new (604, g_fairy_object_cpp_name) BattleDebugText, g_fairy_light_particle_text);
    }
}

/**
 * @brief Fly the light along a curve to the target, let it circle the target while it rises, then send it away and fade it out. It hits the target when the
 * curve ends.
 */
void BattleFairyLightEffect::update()
{
    BattleFairyLightEffect* self = (BattleFairyLightEffect*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();

    if (self->hit_effect != 0)
    {
        self->hit_effect->sound_emitter->set_translation_vector((const LibVector4*)&((BattleActorBody*)self->target)->position);
    }

    if ((Battle38E0A0Object3*)self->glow != 0)
    {
        ((Battle38E0A0Object3*)self->glow)->func_slot20(&self->position);
    }

    if (self->light != 0)
    {
        self->light->set_translation_vector((const LibVector4*)&self->position);
    }

    if (self->is_fading_in != 0)
    {
        FieldVec4A tint = self->color;
        float opacity = tint.x;
        opacity += 0.05f;
        opacity = ee_min_tied(opacity, 1.0f);
        tint.x = opacity;
        tint.y = opacity;
        tint.z = opacity;
        tint.w = opacity;
        battle_effect_body_set_color((Battle270810Object6*)self, &tint);

        if ((Battle38E0A0Object3*)self->glow != 0)
        {
            u8 alpha = (u8)(64.0f * opacity);
            set_faint_light_color((u8*)(Battle38E0A0Object3*)self->glow, alpha << 24, 0x81);
        }

        if (self->light != 0)
        {
            self->light->color.w = opacity;
        }

        if (opacity == 1.0f)
        {
            ((BattleModelObject*)self)->set_model_render_mode((u8)0);
            self->is_fading_in = 0;
        }
    }

    float time = self->timer;

    switch (self->state)
    {
    case 0:
    {
        float angle = battle_get_angle_between(&((BattleActorBody*)self->target)->position, &self->position, 0);
        angle += 1.5707964f;
        FieldVec4A turn;
        lib_compute_sine_cosine_pair_degree9((wrap_turn(angle)), (LibVector4*)&turn);
        float reach = 50.0f + ((BattleActorBody*)self->target)->get_radius();
        FieldVec4A offset;
        offset.x = reach * turn.z;
        offset.y = -0.5f * ((BattleActorBody*)self->target)->get_height();
        offset.z = reach * turn.w;
        offset.w = 1.0f;
        self->goal = offset;
        self->state = 1;
    }
    case 1:
    {
        vu0_load_sum_vf1(&((BattleActorBody*)self->target)->position, &self->goal);
        FieldVec4A middle;

        if (time != 0.0f)
        {
            middle = self->middle_point;
        }
        else
        {
            vu0_load_vf2_and_scale(&self->position, 0.5f);
            vu0_store_scaled_sum_vf2(&middle);
        }

        FieldVec4A end;
        vu0_store_grid_frame_vector(&end);
        reset_trail_state((BattleResetFields69020*)(Battle38E0A0Object12*)self->curve);
        FieldVec4A tangent;
        clear_vector((LibVector4*)&tangent);
        ((Battle38E0A0Object12*)self->curve)->func_slot20(&self->position, 0.0f, &tangent, &tangent);
        ((Battle38E0A0Object12*)self->curve)->func_slot20(&middle, 0.5f, &tangent, &tangent);
        ((Battle38E0A0Object12*)self->curve)->func_slot20(&end, 1.0f, &tangent, &tangent);
        ((LibVectorCurveTrackBase*)self->curve)->compute_tangents();
        float step = 1.0f / (60.0f - time);
        FieldVec4A place = ((LibVectorCurveTrack*)(Battle38E0A0Object12*)self->curve)->sample_once(step);
        self->position = place;
        update_middle(self, 0.5f + 0.5f * step);
        FieldVec4A ahead = ((LibVectorCurveTrack*)(Battle38E0A0Object12*)self->curve)->sample_once(0.01f + step);
        lib_direction_angles_xz((LibVector4*)&place, (const LibVector4*)&ahead, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&place);

        if (!(time < 40.0f))
        {
            void* matrix = (u8*)&self->rotation;
            FieldVec4A rotation;
            func_004CDA40(&rotation, matrix);
            rotation.z = 0.5235988f;
            lib_quaternion_from_euler((FieldVec4B*)matrix, (const float*)&rotation);

            if (!(time + g_frame_ticks < 60.0f))
            {
                self->state = 2;
                time = 0.0f;
                self->next_position = end;
                FieldVec4A center = ((BattleActorBody*)self->target)->position;
                FieldVec4A position = self->position;
                self->circle_angle = battle_get_angle_between(&center, &position, 0);
                create_fairy_light_particles();

                if (self->light_sequencer != 0)
                {
                    self->light_sequencer->signals[7] = 1;
                }

                battle_apply_attack_hit(self->attacker, (BattleActorBody*)self->target, &self->position, self->attack_kind, self->attack_index, 0, 0x100, 0, 0);
            }
        }

        break;
    }
    case 2:
    {
        if (!(time < 120.0f))
        {
            time = 120.0f;
        }

        FieldVec4A place = self->next_position;
        self->position = place;
        float angle = self->circle_angle;
        angle += 0.10471976f * g_frame_ticks;
        angle = wrap_turn(angle);
        FieldVec4A turn;
        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&turn);
        self->circle_angle = angle;
        float reach = 50.0f + ((BattleActorBody*)self->target)->get_radius();
        FieldVec4A point = ((BattleActorBody*)self->target)->position;
        point.x += reach * turn.z;
        point.y -= (0.5f + 0.0055555557f * time) * ((BattleActorBody*)self->target)->get_height();
        point.z += reach * turn.w;
        self->next_position = point;
        lib_direction_angles_xz((LibVector4*)&place, (const LibVector4*)&point, 0.0f);

        if (!(time < 120.0f))
        {
            self->state = 3;

            if (self->hit_effect != 0)
            {
                stop_effect_emitters(&self->hit_effect->pool);
            }
        }
        else
        {
            place.z = 0.5235988f;
        }

        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&place);
        break;
    }
    case 3:
    {
        self->state = 4;
        time = 0.0f;
        vu0_subtract_xyz(&self->next_position, &self->position, &((BattleActorBody*)self->target)->position);
        FieldVec4A direction;
        ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&direction);
        vu0_load_direction_scale_height(&direction, 2000.0f, 400.0f + 600.0f * battle_random_fraction());
        vu0_store_moved_back_xz_lowered_vf5(&self->goal);

        if (self->light_sequencer != 0)
        {
            self->light_sequencer->signals[6] = 1;
        }
    }
    case 4:
    {
        FieldVec4A position = self->position;
        FieldVec4A goal = self->goal;
        FieldVec4A direction;
        ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&direction);
        float turn = 0.08726646f * g_frame_ticks;
        turn_direction_by_yaw_pitch(&position, &goal, (FieldVec4A*)&direction, turn, turn);
        FieldVec4A rotation;
        clear_vector((LibVector4*)&rotation);
        lib_direction_angles_xz((LibVector4*)&rotation, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&rotation);
        vu0_move_along_xyz(&position, &position, &direction, g_frame_ticks * (0.10471976f * (2.0f * time + (50.0f + ((BattleActorBody*)self->target)->get_radius()))));
        self->position = position;
        s32 fade_step = self->second_step;

        if (fade_step > 0)
        {
            float opacity = 1.0f - 0.05f * (time - 60.0f);
            opacity = ee_max_tied(opacity, 0.0f);
            FieldVec4A tint;
            tint.x = opacity;
            tint.y = opacity;
            tint.z = opacity;
            tint.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)self, &tint);

            if ((Battle38E0A0Object3*)self->glow != 0)
            {
                u8 alpha = (u8)(64.0f * opacity);
                set_faint_light_color((u8*)(Battle38E0A0Object3*)self->glow, alpha << 24, 0x81);
            }

            if (self->light != 0)
            {
                self->light->color.w = opacity;
            }

            if (opacity <= 0.0f)
            {
                time = 0.0f;
                self->state++;
            }
        }
        else if (fade_step == 0 && !(time <= 60.0f))
        {
            ((BattleModelObject*)self)->set_model_render_mode((u8)2);
            self->second_step = 1;
            stop_effect_emitters(&self->pool);
        }

        break;
    }
    default:
        if (!(time < 60.0f))
        {
            self->is_finished = 1;

            if (self->light_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(self->light_sequencer, 0);
                self->light_sequencer = 0;
            }
        }

        break;
    }

    self->timer = time + g_frame_ticks;
}

struct Battle38EBB0Object5
{
    u8 unk00[0x60];
    u8 unk60[0x428];
    BattleDiscModel* unk498;
    LibLight* unk49c;
    u8 unk4a0[0x10];
    s8 unk4b0;
};

/**
 * @brief Load the effect, make it black so that it can fade in, and give it a glow and a light.
 * @param self Object to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Whether the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 * TODO: My guess is that the two values divided for each light are its range and the distance at which it starts to fall off.
 */
s32 load_fairy_light(Battle38EBB0Object5* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    ((BattleModelObject*)self)->set_model_render_mode(2);
    FieldVec4A black;
    clear_vector((LibVector4*)&black);
    battle_effect_body_set_color((Battle270810Object6*)self, &black);
    self->unk4b0 = 1;
    BattleDiscModel* faint_light = (BattleDiscModel*)operator new(0x960, 127, g_fairy_object_cpp_name);

    if (faint_light != 0)
    {
        faint_light = (BattleDiscModel*)func_003A5A30((Battle3AAC80Object2*)faint_light);
    }

    if (faint_light != 0 && faint_light != 0)
    {
        faint_light->set_translation_vector((const LibVector4*)self->unk60);
        faint_light->radius = 150.0f;
        faint_light->center_color = 0x60A0;
        faint_light->edge_color = 0;
        faint_light->blend_mode = 1;
        bool was_added = false;

        if (faint_light->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(faint_light, 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                faint_light->pool = 2;
                faint_light->slot = slot;
                self->unk498 = faint_light;
            }
        }

        if (!was_added)
        {
            faint_light->destroy();
            faint_light = 0;
            FlushCache(0);
        }
    }

    if (faint_light == 0)
    {
        battle_show_debug_text(new (150, g_fairy_object_cpp_name) BattleDebugText, g_fairy_light_faint_light_text);
    }

    LibLight* light = (LibLight*)new (153, g_fairy_object_cpp_name) LibLight;

    if (light != 0)
    {
        self->unk49c = light;
        light->set_translation_vector((const LibVector4*)self->unk60);
        light->kind = 5;
        light->set_falloff(2);

        light->color.x = 0.85f;
        light->color.y = 0.6f;
        light->color.z = 0.0f;
        light->color.w = 0.0f;
        light->set_range(200.0f);

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(500.0f);

        g_light_list->append_node(light, -1);
    }

    if (light == 0)
    {
        battle_show_debug_text(new (198, g_fairy_object_cpp_name) BattleDebugText, g_fairy_light_light_text);
    }

    return 1;
}
