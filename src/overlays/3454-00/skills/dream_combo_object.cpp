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

class Battle2B2050Object;
class BattleEffect;
class LibTransform;
struct ResidentSoundEmitter;

class BattleDreamComboEffect;
struct BattlePartSet;

struct Battle270480Object4;
struct Battle2BE170Object2;
struct Battle2BE170Object3;
struct Battle2BE290Object2;
struct Battle2BE290Object3;
class Battle2BE3D0Object;
struct Battle3B5870Object;
struct Battle3B5E50Object;

extern u8 D_15FFD0[];
extern u8 D_15FFF4[];
extern u8 D_3E04E0[];
extern float D_3E0520[];
extern u8 D_3E0898[];

/**
 * @brief Show the impact on the ground for the steps that strike it, when the hit test found nothing.
 * @param self Combo effect.
 * @param position Position of the strike.
 */
void miss_with_dream_combo(BattleDreamComboEffect* self, void* position)
{
    s32 step = self->unk36d;

    if (step == 1 || step == 3 || step == 5)
    {
        create_dream_combo_impact((Battle2BE290Object3*)self, position, 0);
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
    battle_apply_attack_hit(self->unk338, hit_actor, point, self->attack_kind, self->attack_index, origin, self->power_rate * self->power, 0, 0);
    create_dream_combo_impact((Battle2BE290Object3*)self, origin, hit_actor);
}

/** @brief Find the point of the weapon that hits. */
void BattleDreamComboEffect::on_model_created()
{
    hit_node = (void*)func_473390((u32)model, D_3E0878);
}

struct Battle2BDF60Object4
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0x31];
    s8 unk39d;
    u8 unk39e[0xC2];
    s32 unk460;
    u8 unk464[0x1C];
    FieldVec4A unk480;
    FieldVec4A unk490;
    FieldVec4A unk4a0;
};

class Battle2BDF60Object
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

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x148];
    s32 unk208;
};

/**
 * @brief Take the weapon off its owner and throw it away.
 *
 * Its position and direction come from two nodes of the model. Without them the effect just ends.
 *
 * @param self Combo effect.
 */
void attach_dream_combo(Battle2BDF60Object4* self)
{
    FieldVec4A start;
    FieldVec4A end;
    FieldVec4A direction;
    FieldVec4A angles;
    Battle2BDF60Object* start_node = (Battle2BDF60Object*)lib_find_named_entry(self->unk50, (char*)D_3E0888);

    if (start_node != 0)
    {
        if (start_node->unk61 == 0)
        {
            start_node->func_slot60();
        }

        start.x = start_node->unk9c;
        start.y = start_node->unkac;
        start.z = start_node->unkbc;
        start.w = 1.0f;
        self->unk60 = start;
        self->unk490 = start;
        Battle2B2050Object* end_node = (Battle2B2050Object*)lib_find_named_entry(self->unk50, (char*)D_3E0898);

        if (end_node != 0)
        {
            if (end_node->unk61 == 0)
            {
                end_node->func_slot60();
            }

            end.x = end_node->unk9c;
            end.y = end_node->unkac;
            end.z = end_node->unkbc;
            end.w = 1.0f;
            vu0_subtract_xyz(&direction, &end, &start);
            func_004CF5E0(&direction);
            float x = direction.x;
            float z = direction.z;
            direction.x = z;
            direction.z = -x;
            self->unk4a0 = direction;
            self->unk4a0.x *= -8.0f;
            self->unk4a0.z *= 8.0f;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            angles.z += 1.5707964f;
            self->unk480 = angles;
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
        }
        else
        {
            self->unk39d = 1;
            stop_effect_emitters(self->unk290);
            return;
        }

        start_node->unk208 = self->unk58;
        self->unk368 = 0;
        self->unk460 = 0;
        self->unkeb = 0;
        set_model_render_mode((Battle270480Object4*)self, (bool)1);
        Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter(self->unk290, 0);

        if (emitter != 0)
        {
            emitter->unk3ec = 120.0f;
        }
    }
    else
    {
        self->unk39d = 1;
        stop_effect_emitters(self->unk290);
    }
}

struct Battle2BE170Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[192];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle2BE170Object2* unk334;
    Battle2BE170Object3* unk338;
    u8 unk33c[0x2C];
    float unk368;
    u8 unk36c[0x1];
    s8 unk36d;
    u8 unk36e[0x142];
    s8 unk4b0;
};

struct Battle2BE170Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle2BE170Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Start one strike of the combo: set its frame and turn the effect to the target.
 * @param self Combo effect.
 * @param step Number of the strike.
 * @param frame Frame of the motion to go on at.
 */
void start_dream_combo_step(Battle2BE170Object* self, u8 step, float frame)
{
    float ground;
    FieldVec4A position;
    FieldVec4A direction2;
    FieldVec4A angles;
    battle_set_part_frame((BattlePartSet*)self->unk1f0, frame);
    self->unk368 = frame;
    self->unk36d = step;
    self->unk4b0 = 0;
    position = self->unk338->unk60;
    direction2 = self->unk334->unk60;
    direction2.x -= position.x;
    direction2.y = 0.0f;
    direction2.z -= position.z;
    func_004CF5E0(&direction2);
    self->unk2b0 = direction2;
    battle_sample_ground_height(g_battle->app->stage_holder->stage, &position, (Battle265660Object3*)&ground);
    position.y = ground;
    FieldVec4A* start = &position;
    FieldVec4A* direction = &direction2;
    vu0_move_against_xyz(self->unk60, start, direction, D_3E0520[step & 0xFF]);
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction2, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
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

struct Battle2BE290Object3
{
    u8 unk00[0x334];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xCC];
    s32 unk464;
    s32 unk468;
};

struct Battle2BE290Object
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x234];
    u8 unk290[180];
    Battle2BE290Object2* unk344;
    u8 unk348[0x8];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x10];
    s32 unk370;
    float unk374;
    u8 unk378[0x18];
    s32 unk390;
    float unk394;
    u8 unk398;
};

struct Battle2BE290Object2
{
    s32 unk00;
};

/**
 * @brief Create the impact of a strike. It can hit others too, but not the actor that was hit already.
 * @param self Combo effect.
 * @param position Position of the impact.
 * @param hit_actor Actor that was hit already, or null.
 */
void create_dream_combo_impact(Battle2BE290Object3* self, void* position, void* hit_actor)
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
        settings.unk04 = self->unk464;
        settings.unk08 = self->unk468;
        settings.unk0c = (s32)position;
        settings.unk20 = self->unk338;
        settings.unk24 = self->unk334;
        Battle2BE290Object* effect = (Battle2BE290Object*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            s32 attack_index = self->unk35c;
            effect->unk358 = self->unk358;
            effect->unk35c = attack_index;
            effect->unk370 = 0;
            effect->unk374 = 10.0f;
            effect->unk350 = 6000.0f;
            effect->unk398 |= 0x20;

            if (hit_actor != 0)
            {
                set_effect_hit_timer((Battle3B5E50Object*)effect->unk290, hit_actor, 6000.0f);
            }

            effect->unk394 = self->unk394;
            effect->unk390 = 0x80;

            if (allocate_sound_slots((Battle3B5AC0Object2*)effect->unk290, 1) != 0)
            {
                s32 sound = resident_sound_play_at(g_sound, 0x1C6, effect->unk58, 0, 0, 0x7F, 0);
                Battle2BE290Object2* sounds = effect->unk344;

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
    Battle2B2050Object* unk46c;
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

class Battle2BE3D0Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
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

                            Battle2B2050Object* hit_node = self->unk46c;
                            hit_position.x = hit_node->unk9c;
                            hit_position.y = hit_node->unkac;
                            hit_position.z = hit_node->unkbc;
                            hit_position.w = 1.0f;
                        }
                        else
                        {
                            hit_position = self->unk60;
                        }

                        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position, 0xF, 4);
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

    if (!has_live_particles((Battle3B5CC0Object7*)self->unk290) && are_lights_gone)
    {
        ((Battle2BE3D0Object4*)self->unk290)->func_slot0C();
    }
}

/** @brief Destroy the object. */
BattleDreamComboEffect::~BattleDreamComboEffect()
{
    for (s32 i = 0; i < 3; i++)
    {
        BattleObject* target = unk470[i];

        if (target != 0)
        {
            target->destroy();
            unk470[i] = 0;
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
