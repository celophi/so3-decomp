#include "overlays/3253-00/skills/dream_combo_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/skills/peppita.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/light_inlines.h"
#include "overlays/lib/light_list.h"
#include "overlays/3253-00/effects/multi_wave_object.h"

/**
 * @brief Let the weapon of the combo fly away the first time this is called.
 * @param self Combo effect.
 */
void fade_out_dream_combo(BattleEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        attach_dream_combo((Battle2BDF60Object4*)self);
    }

    self->fade_timer += g_frame_ticks;
}

struct BattlePartSet;

struct Battle270480Object4;
struct Battle3B5870Object;

extern float D_3E1E90[][2];
extern u8 D_3E28C8[];

/** One of the two circles of the wave on the ground. */
struct DreamComboWaveCircle
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float start_speed;
    float end_speed;
    float alpha;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

/** Settings of the wave on the ground. */
struct DreamComboWaveSettings
{
    DreamComboWaveCircle circles[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s16 unkb6;
    s32 unkb8;
    s32 unkbc;
};

/**
 * @brief Work out how strong a light is at the distance where it is cut off.
 * @param light Light to update.
 */
static inline void update_cutoff_attenuation(LibLight* light)
{
    switch (light->falloff)
    {
    case 0:
    case 1:
        light->cutoff_attenuation = light->range / light->cutoff_distance;
        break;
    case 2:
        float distance = light->cutoff_distance;
        float range = light->range;
        light->cutoff_attenuation = range * range / (distance * distance);
        break;
    }
}

/**
 * @brief Find a place for another light.
 * @param lights The three lights of the combo.
 * @return Index of the free place, or -1.
 */
static inline s32 find_free_light(LibLight** lights)
{
    if (lights != 0)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (lights[i] == 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Show the impact on the ground for the strikes that reach it, when the hit test found nothing.
 * @param self Combo effect.
 * @param position Position of the strike.
 */
void miss_with_dream_combo(BattleDreamComboEffect* self, void* position)
{
    s32 step = self->unk36d;

    if (step == 1 || step == 3 || step == 5)
    {
        create_dream_combo_impact(self, (FieldVec4A*)position);
        self->has_new_impact = 1;
        self->impact_position = *(FieldVec4A*)position;
    }
}

/**
 * @brief Hit an actor and show the impact.
 * @param self Combo effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_dream_combo(BattleEffect* self, void* origin, void* point, void* hit_actor)
{
    check_attacker(self->unk338, 488, D_3E2890);
    check_attack_number(self->attack_kind, 489, D_3E2890);
    check_attack_number(self->attack_index, 490, D_3E2890);
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    create_dream_combo_impact((BattleDreamComboEffect*)self, (FieldVec4A*)origin);
}

/** @brief Find the point of the weapon that hits. */
void BattleDreamComboEffect::on_model_created()
{
    hit_node = (LibTransform*)func_4A0B70((u32)model, D_3E28A8);
}

/**
 * @brief Take the weapon off its owner and throw it away.
 *
 * Its position and direction come from two nodes of the model. Without them the effect just ends.
 *
 * @param object Combo effect.
 */
void attach_dream_combo(Battle2BDF60Object4* object)
{
    BattleDreamComboEffect* self = (BattleDreamComboEffect*)object;
    FieldVec4A start;
    FieldVec4A end;
    FieldVec4A direction;
    FieldVec4A angles;
    LibTransform* start_node = (LibTransform*)lib_find_named_entry(self->model, (char*)D_3E28B8);

    if (start_node != 0)
    {
        if (!start_node->matrix_ready)
        {
            start_node->update_transform_matrix();
        }

        start.x = start_node->transform.m[0][3];
        start.y = start_node->transform.m[1][3];
        start.z = start_node->transform.m[2][3];
        start.w = 1.0f;
        self->position = start;
        self->throw_position = start;
        LibTransform* end_node = (LibTransform*)lib_find_named_entry(self->model, (char*)D_3E28C8);

        if (end_node != 0)
        {
            if (!end_node->matrix_ready)
            {
                end_node->update_transform_matrix();
            }

            end.x = end_node->transform.m[0][3];
            end.y = end_node->transform.m[1][3];
            end.z = end_node->transform.m[2][3];
            end.w = 1.0f;
            vu0_subtract_xyz(&direction, &end, &start);
            func_004EA000(&direction);
            float x = direction.x;
            float z = direction.z;
            direction.x = z;
            direction.z = -x;
            self->throw_velocity = direction;
            self->throw_velocity.x *= -8.0f;
            self->throw_velocity.z *= 8.0f;
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            angles.z += 1.5707964f;
            self->throw_angles = angles;
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        }
        else
        {
            self->is_finished = 1;
            stop_effect_emitters(&self->unk290);
            return;
        }

        start_node->parent_transform = (LibTransform*)self->sound_emitter;
        self->timer = 0;
        self->holder = 0;
        self->advances_motion = 0;
        set_model_render_mode((Battle270480Object4*)self, (bool)1);
        Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter((u8*)&self->unk290, 0);

        if (emitter != 0)
        {
            emitter->unk3ec = 120.0f;
        }
    }
    else
    {
        self->is_finished = 1;
        stop_effect_emitters(&self->unk290);
    }
}

/**
 * @brief Create the wave on the ground and the light of a strike.
 * @param self Combo effect.
 */
void create_dream_combo_light(BattleDreamComboEffect* self)
{
    FieldVec4A size;
    FieldVec4A end_size;
    DreamComboWaveSettings settings;
    FieldVec4A position;

    if (g_battle->status->phase <= 5)
    {
        clear_vector((LibVector4*)&size);
        clear_vector((LibVector4*)&end_size);
        size.x = size.y = 500.0f;
        end_size.x = end_size.y = 200.0f;
        settings.circles[0].start_speed = -500.0f;
        settings.circles[0].end_speed = -300.0f;
        settings.circles[0].alpha = 150.0f;
        settings.circles[0].unk3c = 0;
        settings.circles[0].color = 0x80808080;
        settings.circles[0].size = size;
        settings.circles[0].end_size = end_size;
        settings.circles[1].start_speed = -500.0f;
        settings.circles[1].end_speed = -300.0f;
        settings.circles[1].alpha = -50.0f;
        settings.circles[1].unk3c = 0;
        settings.circles[1].color = 0x80808080;
        settings.circles[1].size = size;
        settings.circles[1].end_size = end_size;
        settings.position = self->impact_position;
        settings.position.y = -7.0f;
        settings.unkb0 = 0x10;
        settings.unkb4 = 0x12;
        settings.unkb6 = 7;
        settings.unkb8 = 0;
        settings.unkbc = 0;
        battle_create_multi_wave((Battle39FAD0Object6*)&settings, 1, 0);
        s32 index = find_free_light(self->lights);

        if (index >= 0)
        {
            LibLight* light = new (348, D_3E2890) LibLight;

            if (light != 0)
            {
                self->lights[index] = light;
                position = self->impact_position;
                position.y -= 30.0f;
                light->set_translation_vector((LibVector4*)&position);
                light->kind = 5;
                light->falloff = 2;
                update_cutoff_attenuation(light);
                light->color.x = 1.0f;
                light->color.y = 1.0f;
                light->color.z = 0.5f;
                light->color.w = 1.0f;
                light->range = 220.0f;
                update_cutoff_attenuation(light);
                light->mask = 3;
                light->unk289 = 1;
                light->unk288 = 1;
                light->unk28e = 1;
                light->has_cutoff = 1;
                light->cutoff_distance = 550.0f;
                update_cutoff_attenuation(light);
                g_light_list->append_node(light, -1);
            }

            if (light == 0)
            {
                battle_show_debug_text(new (371, D_3E2890) BattleDebugText, D_3E28E0);
            }
        }
    }
}

/**
 * @brief Set the type ID of an object.
 * @param object Object to change.
 * @param type_id New type ID.
 */
void set_object_type_id(LibTransformOwner* object, u16 type_id)
{
    object->type_id = type_id;
}

/**
 * @brief Create the impact of a strike.
 * @param self Combo effect.
 * @param position Position of the impact.
 */
void create_dream_combo_impact(BattleDreamComboEffect* self, const FieldVec4A* position)
{
    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = new (263, D_3E2890) BattleEffect;

        if (effect != 0)
        {
            bool has_failed = 1;

            if (effect->load((void*)self->impact_model_data, self->impact_animation_data, 0, 0))
            {
                effect->position = *position;
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->unk298 = 3;
                    effect->unk29c = 0.0f;
                    effect->unk290 = 2;
                    has_failed = 0;
                    effect->unk294 = slot;

                    if (allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, 1) != 0)
                    {
                        set_effect_sound(*effect, 0, play_sound_at_emitter(effect->sound_emitter, 0x18C, 0x7F));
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
            battle_show_debug_text(new (289, D_3E2890) BattleDebugText, D_3E2900);
        }
    }
}

/**
 * @brief Update the combo.
 *
 * While it is held it hits during the window of the current strike. After it was thrown away it spins, grows and fades out.
 */
void BattleDreamComboEffect::update()
{
    FieldVec4A hit_position;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A position;
    FieldVec4A color;

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    bool are_lights_gone = 1;
    s32 i = 0;
    float time = timer;
    float fade_step = 0.025f * g_frame_ticks;

    while (i < 3)
    {
        LibLight* light = lights[i];

        if (light != 0)
        {
            float brightness = light->color.w;
            brightness -= fade_step;
            brightness = ee_max(brightness, 0.0f);
            light->color.w = brightness;

            if (brightness <= 0.0f)
            {
                LibLight* faded_light = lights[i];

                if (faded_light != 0)
                {
                    faded_light->destroy();
                    lights[i] = 0;
                }
            }
            else
            {
                are_lights_gone = 0;
            }
        }

        i++;
    }

    if (has_new_impact != 0)
    {
        create_dream_combo_light(this);
        has_new_impact = 0;
    }

    if (is_finished == 0)
    {
        if (holder != 0)
        {
            this->position = holder->position;
            rotation = holder->rotation;
            s32 step = unk36d;

            if (step > 0 && step <= 5)
            {
                float* window = D_3E1E90[step];

                if (window[0] <= time)
                {
                    if (time <= window[1] || has_tested_hit == 0)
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
                            hit_position = this->position;
                        }

                        test_effect_hit((Battle3B5870Object*)&unk290, &hit_position, 0xF, 4);
                        has_tested_hit = 1;
                    }
                }
            }

            if (battle_part_is_finished(&part_set))
            {
                is_finished = 1;
                stop_effect_emitters(&unk290);
            }
        }
        else
        {
            angles = throw_angles;
            float angle = angles.z + 0.08726646f * g_frame_ticks;
            angles.z = angle;

            if (!(angle < 6.2831855f))
            {
                angles.z = angle - 6.2831855f;
            }

            throw_angles = angles;
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
            float seconds = 0.016666668f * time;
            velocity = throw_velocity;
            position = throw_position;
            position.x -= velocity.z * time;
            position.y -= 800.0f * seconds + -980.0f * seconds * seconds;
            position.z -= velocity.x * time;
            this->position = position;
            FieldVec4A* scale_vector = &scale;
            color = *scale_vector;
            float fade = 0.033333335f * time;
            fade = ee_min(fade, 1.0f);
            float size = 1.0f + fade;
            color.x = size;
            color.y = size;
            color.z = size;
            color.w *= 1.0f - fade;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);

            if (fade == 1.0f)
            {
                is_finished = 1;
                stop_effect_emitters(&unk290);
            }
        }

        time += g_frame_ticks;
        timer = time;
        return;
    }

    stop_effect_emitters(&unk290);

    if (!has_live_particles((Battle3B5CC0Object7*)&unk290) && are_lights_gone)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }
}

/** @brief Destroy the object. */
BattleDreamComboEffect::~BattleDreamComboEffect()
{
    for (s32 i = 0; i < 3; i++)
    {
        LibLight* light = lights[i];

        if (light != 0)
        {
            light->destroy();
            lights[i] = 0;
        }
    }
}

/** @brief Start without lights and with nothing hit yet. */
BattleDreamComboEffect::BattleDreamComboEffect()
{
    unk36d = 0;
    has_tested_hit = 0;
    has_new_impact = 0;
    lights[0] = 0;
    lights[1] = 0;
    lights[2] = 0;
    hit_interval = 20.0f;
}

/**
 * @brief Stop the ability and throw its weapon away.
 * @param self Peppita.
 */
void stop_dream_combo(BattlePeppitaActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* effect = (void*)(s32)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                attach_dream_combo((Battle2BDF60Object4*)effect);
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
