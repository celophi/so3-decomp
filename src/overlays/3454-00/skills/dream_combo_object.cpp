#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/skills/peppita.h"

/**
 * @brief Let the weapon of the combo fly away the first time this is called.
 */
void BattleEffect::fade_out_dream_combo()
{
    if (fade_timer == 0.0f)
    {
        attach_dream_combo((BattleDreamComboEffect*)this);
    }

    fade_timer += g_frame_ticks;
}

class BattleEffect;
class LibTransform;

class BattleDreamComboEffect;
struct BattlePartSet;

struct Battle2BE290Object2;
class Battle2BE3D0Object;
extern u8 D_15FFD0[];
extern u8 D_15FFF4[];
extern u8 D_3E04E0[];
extern float D_3E0520[];
extern u8 D_3E0898[];

/**
 * @brief Show the impact on the ground for the steps that strike it, when the hit test found nothing.
 * @param position Position of the strike.
 */
void BattleDreamComboEffect::miss_with_dream_combo(void* position)
{
    s32 step = second_step;

    if (step == 1 || step == 3 || step == 5)
    {
        create_dream_combo_impact(position, 0);
    }
}

/**
 * @brief Hit an actor and show the impact.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleEffect::hit_actor_with_dream_combo(void* origin, void* point, void* hit_actor)
{
    battle_apply_attack_hit(attacker, hit_actor, point, attack_kind, attack_index, origin, power_rate * power, 0, 0);
    ((BattleDreamComboEffect*)this)->create_dream_combo_impact(origin, hit_actor);
}

/** @brief Find the point of the weapon that hits. */
void BattleDreamComboEffect::on_model_created()
{
    hit_node = (void*)func_473390((u32)model, D_3E0878);
}

/**
 * @brief Take the weapon off its owner and throw it away.
 *
 * Its position and direction come from two nodes of the model. Without them the effect just ends.
 *
 * @param self Combo effect.
 */
void attach_dream_combo(BattleDreamComboEffect* self)
{
    FieldVec4A start;
    FieldVec4A end;
    FieldVec4A direction;
    FieldVec4A angles;
    LibTransform* start_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E0888);

    if (start_node != 0)
    {
        if (start_node->matrix_ready == 0)
        {
            start_node->update_transform_matrix();
        }

        start.x = start_node->transform.m[0][3];
        start.y = start_node->transform.m[1][3];
        start.z = start_node->transform.m[2][3];
        start.w = 1.0f;
        self->position = start;
        self->throw_position = start;
        LibTransform* end_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E0898);

        if (end_node != 0)
        {
            if (end_node->matrix_ready == 0)
            {
                end_node->update_transform_matrix();
            }

            end.x = end_node->transform.m[0][3];
            end.y = end_node->transform.m[1][3];
            end.z = end_node->transform.m[2][3];
            end.w = 1.0f;
            vu0_subtract_xyz(&direction, &end, &start);
            func_004CF5E0(&direction);
            float x = direction.x;
            float z = direction.z;
            direction.x = z;
            direction.z = -x;
            self->throw_velocity = direction;
            self->throw_velocity.x *= -8.0f;
            self->throw_velocity.z *= 8.0f;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            angles.z += 1.5707964f;
            self->throw_angles = angles;
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        }
        else
        {
            self->is_finished = 1;
            stop_effect_emitters(&self->pool);
            return;
        }

        start_node->parent_transform = self->sound_emitter;
        self->timer = 0.0f;
        self->holder = 0;
        self->advances_motion = 0;
        ((BattleModelObject*)self)->set_model_render_mode((bool)1);
        Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter((u8*)&self->pool, 0);

        if (emitter != 0)
        {
            emitter->unk3ec = 120.0f;
        }
    }
    else
    {
        self->is_finished = 1;
        stop_effect_emitters(&self->pool);
    }
}

/**
 * @brief Start one strike of the combo: set its frame and turn the effect to the target.
 * @param self Combo effect.
 * @param step Number of the strike.
 * @param frame Frame of the motion to go on at.
 */
void start_dream_combo_step(BattleDreamComboEffect* self, u8 step, float frame)
{
    float ground;
    FieldVec4A position;
    FieldVec4A direction2;
    FieldVec4A angles;
    battle_set_part_frame((BattlePartSet*)&self->part_set, frame);
    self->timer = frame;
    self->second_step = step;
    self->has_tested_hit = 0;
    position = ((BattleActor*)self->attacker)->position;
    direction2 = ((BattleActor*)self->target)->position;
    direction2.x -= position.x;
    direction2.y = 0.0f;
    direction2.z -= position.z;
    func_004CF5E0(&direction2);
    self->direction = direction2;
    g_battle->app->stage_holder->stage->sample_ground_height(&position, (Battle265660Object3*)&ground);
    position.y = ground;
    FieldVec4A* start = &position;
    FieldVec4A* direction = &direction2;
    vu0_move_against_xyz(&self->position, start, direction, D_3E0520[step & 0xFF]);
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction2, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
}

struct Battle2BE290Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2BE290Object2
{
    s32 unk00;
};

/**
 * @brief Create the impact of a strike. It can hit others too, but not the actor that was hit already.
 * @param position Position of the impact.
 * @param hit_actor Actor that was hit already, or null.
 */
void BattleDreamComboEffect::create_dream_combo_impact(void* position, void* hit_actor)
{
    Battle2BE290Object4 settings;

    if (g_battle->status->phase <= 5)
    {
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk30 = 0;
        settings.unk00 = 0;
        settings.unk04 = impact_model_data;
        settings.unk08 = impact_animation_data;
        settings.unk0c = (s32)position;
        settings.unk20 = (s32)attacker;
        settings.unk24 = (s32)target;
        BattleDreamComboEffect* effect = (BattleDreamComboEffect*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            s32 attack_index = this->attack_index;
            effect->attack_kind = attack_kind;
            effect->attack_index = attack_index;
            effect->hit_emitter_index = 0;
            effect->unk374 = 10.0f;
            effect->hit_interval = 6000.0f;
            effect->hit_override_flags |= 0x20;

            if (hit_actor != 0)
            {
                ((BattleEffectOwner*)(&effect->pool))->set_effect_hit_timer(hit_actor, 6000.0f);
            }

            effect->power_rate = power_rate;
            effect->power = 0x80;

            if (((BattleEffectOwner*)(&effect->pool))->allocate_sound_slots(1) != 0)
            {
                s32 sound = resident_sound_play_at(g_sound, 0x1C6, effect->sound_emitter, 0, 0, 0x7F, 0);
                Battle2BE290Object2* sounds = (Battle2BE290Object2*)effect->sounds;

                if (sounds != 0)
                {
                    sounds->unk00 = sound;
                }
            }
        }
    }
}

struct Battle2BE3D0Object5
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0x1];
    u8 unk36d;
    u8 unk36e[0x2F];
    u8 unk39d;
    u8 unk39e[0xC2];
    s32 unk460;
    u8 unk464[0x8];
    LibTransform* unk46c;
    Battle2BE3D0Object* unk470[4];
    FieldVec4A unk480;
    FieldVec4A unk490;
    FieldVec4A unk4a0;
    u8 unk4b0;
};

class Battle2BE3D0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x228];
    float unk22c;
};

/**
 * @brief Update the combo.
 *
 * While it is held it hits during the window of the current strike. After it was thrown away it spins, grows and fades out.
 *
 * @param effect Combo effect.
 */
void update_dream_combo(s32 effect)
{
    FieldVec4A hit_position;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A position;
    FieldVec4A color;
    Battle2BE3D0Object5* self = (Battle2BE3D0Object5*)effect;

    if (!!has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    bool are_lights_gone = 1;
    s32 i = 0;
    float time = self->unk368;
    float fade_step = 0.025f * g_frame_ticks;

    while (i < 3)
    {
        Battle2BE3D0Object* light = self->unk470[i];

        if (light != 0)
        {
            float brightness = light->unk22c;
            brightness -= fade_step;
            brightness = ee_max(brightness, 0.0f);
            light->unk22c = brightness;

            if (brightness <= 0.0f)
            {
                Battle2BE3D0Object* light2 = self->unk470[i];

                if (light2 != 0)
                {
                    light2->func_slot10();
                    self->unk470[i] = 0;
                }
            }
            else
            {
                are_lights_gone = 0;
            }
        }

        i++;
    }

    if (self->unk39d == 0)
    {
        if (self->unk460 != 0)
        {
            u8 step = self->unk36d;

            if (0 <= step && step <= 5)
            {
                Battle2B7510Object* window = (Battle2B7510Object*)((s32)D_3E04E0 + step * 8);

                if (window->unk00 <= time)
                {
                    if (time <= window->unk04 || self->unk4b0 == 0)
                    {
                        LibTransform* hit_transform = (LibTransform*)self->unk46c;

                        if (hit_transform != 0)
                        {
                            if (!hit_transform->matrix_ready)
                            {
                                hit_transform->update_transform_matrix();
                            }

                            LibTransform* hit_node = self->unk46c;
                            hit_position.x = hit_node->transform.m[0][3];
                            hit_position.y = hit_node->transform.m[1][3];
                            hit_position.z = hit_node->transform.m[2][3];
                            hit_position.w = 1.0f;
                        }
                        else
                        {
                            hit_position = self->unk60;
                        }

                        test_effect_hit((BattleEffectOwner*)self->unk290, &hit_position, 0xF, 4);
                        self->unk4b0 = 1;
                    }
                }
            }

            if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->unk39d = 1;
                stop_effect_emitters(self->unk290);
            }
        }
        else
        {
            angles = self->unk480;
            float angle = angles.z + 0.08726646f * g_frame_ticks;
            angles.z = angle;

            if (!(angle < 6.2831855f))
            {
                angles.z = angle - 6.2831855f;
            }

            self->unk480 = angles;
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
            float seconds = 0.016666668f * time;
            velocity = self->unk4a0;
            position = self->unk490;
            position.x -= velocity.z * time;
            position.y -= 800.0f * seconds + -980.0f * seconds * seconds;
            position.z -= velocity.x * time;
            self->unk60 = position;
            FieldVec4A* scale_vector = &self->unk40;
            color = *scale_vector;
            float fade = 0.033333335f * time;
            fade = ee_min(fade, 1.0f);
            float size = 1.0f + fade;
            color.x = size;
            color.y = size;
            color.z = size;
            color.w *= 1.0f - fade;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);

            if (fade == 1.0f)
            {
                self->unk39d = 1;
                stop_effect_emitters(self->unk290);
            }
        }

        time += g_frame_ticks;
        self->unk368 = time;
        return;
    }

    stop_effect_emitters(self->unk290);

    if (!((BattleEffectOwner*)self->unk290)->has_live_particles() && are_lights_gone)
    {
        ((BattleEffectOwner*)self->unk290)->release();
    }
}

/** @brief Destroy the object. */
BattleDreamComboEffect::~BattleDreamComboEffect()
{
    for (s32 i = 0; i < 3; i++)
    {
        BattleObject* target = lights[i];

        if (target != 0)
        {
            target->destroy();
            lights[i] = 0;
        }
    }
}

struct Battle2BE8D0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xA4];
    float unk350;
    u8 unk354[0x19];
    s8 unk36d;
    u8 unk36e[0x102];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x34];
    s8 unk4b0;
};

/**
 * @brief Create the combo effect.
 * @param self Effect to set up.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BE8D0(Battle2BE8D0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_15FFD0;
    self->unk2a8 = (s32)D_15FFF4;
    self->unk36d = 0;
    self->unk4b0 = 0;
    self->unk470 = 0;
    self->unk474 = 0;
    self->unk478 = 0;
    self->unk350 = 20.0f;
    return self;
}

/**
 * @brief Stop the ability and throw its weapon away.
 */
void BattlePeppitaActor::stop_dream_combo()
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* effect = (void*)(s32)ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                attach_dream_combo((BattleDreamComboEffect*)effect);
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}
