#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/inline_methods.h"
#include "overlays/3454-00/magic/fairy_light.h"

/**
 * @brief End the light. If it has not reached its target yet, the spell is applied now.
 * @param self Effect to work on.
 */
void fade_out_fairy_light(BattleFairyLightEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        if (self->state < 2)
        {
            battle_apply_attack_hit(self->attacker, self->target, &self->position, self->attack_kind, self->attack_index, 0, self->power_rate * self->power, 0, 0);
        }

        self->state = 3;
        s32 particles = (s32)self->hit_effect;

        if (particles != 0)
        {
            stop_effect_emitters((void*)(particles + 0xD0));
        }
    }

    self->fade_timer += g_frame_ticks;
}

class Battle38E0A0Object2;
class Battle38E0A0Object12;
class Battle38E0A0Object13;
class Battle38E0A0Object3;
struct Battle38E0A0Object5;
struct Battle38E0A0Object6;
struct BattleResetFields69020;

void func_004AF060(void* object0);

float func_004CCBE0(void* object0, void* object1);

class Battle38E0A0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
};

class Battle38E0A0Object13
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

struct Battle38E0A0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    /** @brief Get unk698. */
    float get_unk698() const
    {
    return unk698;
    }

    /** @brief Get unk520. */
    float get_unk520() const
    {
    return unk520;
    }
};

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

struct Battle38E0A0Object5
{
    u8 unk00[0x1FA];
    s8 unk1fa;
    s8 unk1fb;
};

struct Battle38E0A0Object2Layout
{
    s32 unk00;
    u8 unk04[0x54];
    Battle38E0A0Object13* unk58;
    u8 unk5c[0x14];
    FieldVec4A unk70;
    u8 unk80[0x50];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    Battle38E0A0Object6* unk174;
    u8 unk178[0xA8];
};

struct Battle38E0A0Object2LayoutInit : Battle38E0A0Object2Layout
{
    Battle38E0A0Object2LayoutInit()
    {
    construct_battle_model_object(this);
    }

    ~Battle38E0A0Object2LayoutInit();
};

struct Battle38E0A0Object2LayoutMade : Battle38E0A0Object2LayoutInit
{
    Battle38E0A0Object2LayoutMade()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    }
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
 * @brief Move an effect to one of its points.
 * @param effect Effect.
 * @param index Point index.
 */
static inline void place_at_part(Battle38E0A0Object2* effect, s32 index)
{
    FieldVec4A position;
    ((BattleEffectOwner*)effect->unkd0)->get_target_scale(&position, index);
    effect->unk70 = position;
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

    func_003B2750((Battle3B2750Object11*)self);

    if (self->hit_effect != 0)
    {
        self->hit_effect->unk58->func_slot20(&((Battle38E0A0Object6*)self->target)->unk60);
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
        FieldVec4A tint = self->scale;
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
        float angle = battle_get_angle_between(&((Battle38E0A0Object6*)self->target)->unk60, &self->position, 0);
        angle += 1.5707964f;
        FieldVec4A turn;
        func_004CC2D0((wrap_turn(angle)), &turn);
        float reach = 50.0f + ((Battle38E0A0Object6*)self->target)->get_unk520();
        FieldVec4A offset;
        offset.x = reach * turn.z;
        offset.y = -0.5f * ((Battle38E0A0Object6*)self->target)->get_unk698();
        offset.z = reach * turn.w;
        offset.w = 1.0f;
        self->goal = offset;
        self->state = 1;
    }
    case 1:
    {
        vu0_load_sum_vf1(&((Battle38E0A0Object6*)self->target)->unk60, &self->goal);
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
        func_004AF060((Battle38E0A0Object12*)self->curve);
        float step = 1.0f / (60.0f - time);
        FieldVec4A place = ((LibVectorCurveTrack*)(Battle38E0A0Object12*)self->curve)->sample_once(step);
        self->position = place;
        update_middle(self, 0.5f + 0.5f * step);
        FieldVec4A ahead = ((LibVectorCurveTrack*)(Battle38E0A0Object12*)self->curve)->sample_once(0.01f + step);
        func_004CEE30(&place, &ahead, 0.0f);
        func_004CE4C0(&self->rotation, &place);

        if (!(time < 40.0f))
        {
            void* matrix = (u8*)&self->rotation;
            FieldVec4A rotation;
            func_004CDA40(&rotation, matrix);
            rotation.z = 0.5235988f;
            func_004CE4C0(matrix, &rotation);

            if (!(time + D_1B6688 < 60.0f))
            {
                self->state = 2;
                time = 0.0f;
                self->next_position = end;
                FieldVec4A center = ((Battle38E0A0Object6*)self->target)->unk60;
                FieldVec4A position = self->position;
                self->circle_angle = battle_get_angle_between(&center, &position, 0);
                Battle38E0A0Object2* effect = (Battle38E0A0Object2*)new (0) Battle38E0A0Object2LayoutMade;

                if (effect != 0)
                {
                    effect->unk174 = (Battle38E0A0Object6*)self->target;

                    if (effect->func_slot50(self->hit_effect_data, 0, 0) != 0)
                    {
                        effect->unk58->func_slot20(&((Battle38E0A0Object6*)self->target)->unk60);
                        place_at_part(effect, 2);
                        self->hit_effect = effect;
                    }
                    else if (effect != 0)
                    {
                        effect->func_slot10();
                    }
                }

                if ((Battle38E0A0Object5*)self->sequencer != 0)
                {
                    ((Battle38E0A0Object5*)self->sequencer)->unk1fb = 1;
                }

                battle_apply_attack_hit(self->attacker, (Battle38E0A0Object6*)self->target, &self->position, self->attack_kind, self->attack_index, 0, (s32)(self->power_rate * self->power), 0, 0);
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
        angle += 0.10471976f * D_1B6688;
        angle = wrap_turn(angle);
        FieldVec4A turn;
        func_004CC2D0(angle, &turn);
        self->circle_angle = angle;
        float reach = 50.0f + ((Battle38E0A0Object6*)self->target)->get_unk520();
        FieldVec4A point = ((Battle38E0A0Object6*)self->target)->unk60;
        point.x += reach * turn.z;
        point.y -= (0.5f + 0.0055555557f * time) * ((Battle38E0A0Object6*)self->target)->get_unk698();
        point.z += reach * turn.w;
        self->next_position = point;
        func_004CEE30(&place, &point, 0.0f);

        if (!(time < 120.0f))
        {
            self->state = 3;

            if (self->hit_effect != 0)
            {
                stop_effect_emitters(self->hit_effect->unkd0);
            }
        }
        else
        {
            place.z = 0.5235988f;
        }

        func_004CE4C0(&self->rotation, &place);
        break;
    }
    case 3:
    {
        self->state = 4;
        time = 0.0f;
        vu0_subtract_xyz(&self->next_position, &self->position, &((Battle38E0A0Object6*)self->target)->unk60);
        FieldVec4A direction;
        func_004CCBE0(&self->rotation, &direction);
        vu0_load_direction_scale_height(&direction, 2000.0f, 400.0f + 600.0f * battle_random_fraction());
        vu0_store_moved_back_xz_lowered_vf5(&self->goal);

        if ((Battle38E0A0Object5*)self->sequencer != 0)
        {
            ((Battle38E0A0Object5*)self->sequencer)->unk1fa = 1;
        }
    }
    case 4:
    {
        FieldVec4A position = self->position;
        FieldVec4A goal = self->goal;
        FieldVec4A direction;
        func_004CCBE0(&self->rotation, &direction);
        float turn = 0.08726646f * D_1B6688;
        turn_direction_by_yaw_pitch(&position, &goal, (FieldVec4A*)&direction, turn, turn);
        FieldVec4A rotation;
        clear_vector((LibVector4*)&rotation);
        func_004CEE30(&rotation, &direction, 0.0f);
        func_004CE4C0(&self->rotation, &rotation);
        vu0_move_along_xyz(&position, &position, &direction, D_1B6688 * (0.10471976f * (2.0f * time + (50.0f + ((Battle38E0A0Object6*)self->target)->get_unk520()))));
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

            if ((Battle38E0A0Object5*)self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, (Battle38E0A0Object5*)self->sequencer, 0);
                self->sequencer = 0;
            }
        }

        break;
    }

    self->timer = time + D_1B6688;
}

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
s32 load_fairy_light(BattleFairyLightEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    bool was_added;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    ((BattleModelObject*)self)->set_model_render_mode(2);
    FieldVec4A black;
    clear_vector((LibVector4*)&black);
    battle_effect_body_set_color((Battle270810Object6*)self, &black);
    self->is_fading_in = 1;
    BattleDiscModel* faint_light = (BattleDiscModel*)func_00100AC0(0x960, 0);

    if (faint_light != 0)
    {
        faint_light = (BattleDiscModel*)func_003AAC80((Battle3AAC80Object2*)faint_light);
    }

    if (faint_light != 0 && faint_light != 0)
    {
        faint_light->set_translation_vector((const LibVector4*)&self->position);
        faint_light->radius = 150.0f;
        faint_light->center_color = 0x60A0;
        faint_light->edge_color = 0;
        faint_light->blend_mode = 1;
        was_added = 0;

        if (faint_light->owner_slot08() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), faint_light, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                faint_light->pool = 2;
                faint_light->slot = slot;
                self->glow = (void*)faint_light;
            }
        }

        if (!was_added)
        {
            faint_light->destroy();
            func_00121FE0(0);
        }
    }

    LibLight* light = (LibLight*)new (0) LibLight;

    if (light != 0)
    {
        self->light = (LibLight*)light;
        light->set_translation_vector((const LibVector4*)&self->position);
        light->kind = 5;
        light->falloff = 2;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float falloff_start = light->cutoff_distance;
            float range = light->range;
            light->cutoff_attenuation = range * range / (falloff_start * falloff_start);
            break;
        }

        light->color.x = 0.85f;
        light->color.y = 0.6f;
        light->color.z = 0.0f;
        light->color.w = 0.0f;
        light->range = 200.0f;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float falloff_start2 = light->cutoff_distance;
            float range2 = light->range;
            light->cutoff_attenuation = range2 * range2 / (falloff_start2 * falloff_start2);
            break;
        }

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->cutoff_distance = 500.0f;

        switch (light->falloff)
        {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            float falloff_start3 = light->cutoff_distance;
            float range3 = light->range;
            light->cutoff_attenuation = range3 * range3 / (falloff_start3 * falloff_start3);
            break;
        }

        g_light_list->append_node(light, -1);
    }

    return 1;
}
