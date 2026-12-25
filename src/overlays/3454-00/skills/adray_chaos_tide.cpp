#include "overlays/3454-00/skills/adray_chaos_tide.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/adray.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Update the effect and scroll the textures of its waves. */
void BattleChaosTideEffect::update()
{
    s32 i;
    Battle2DEF80Object* wave;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    for (i = 0; i < 3; i++)
    {
        if (i == 0)
        {
            wave = this->wave;
        }
        else
        {
            wave = second_wave;
        }

        if (wave != 0)
        {
            float phase = scroll_phases[i] - g_frame_ticks * D_3DD648[i];

            if (phase < 0.0f)
            {
                phase = 1.0f;
            }

            scroll_phases[i] = phase;

            if (is_equal(i, 2))
            {
                wave->unk7d8 = phase;
            }
            else
            {
                wave->unk7d0 = phase;
            }
        }
    }
}

/** @brief Find the two wave models of the effect, once its model exists. */
void BattleChaosTideEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    wave = (Battle2DEF80Object*)func_00473940(model, (const char*)D_3E1058);
    second_wave = (Battle2DEF80Object*)func_00473940(model, (const char*)D_3E1068);
}

/**
 * @brief End the rush of Chaos Tide: set the last push, let the motion go on and release the wave.
 * @param self Actor to work on.
 * @param speed Speed of the last push. Zero stops him.
 */
void end_adray_chaos_tide_rush(BattleAdrayActor* self, float speed)
{
    FieldVec4A velocity = self->rush_direction;
    velocity.y = 0.0f;
    velocity.x *= speed;
    velocity.z *= speed;
    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
    set_motion_hold(&self->part_set, 0);
    resume_motion(&self->part_set);
    BattleEffect* effect = self->chaos_tide_effect.object;

    if (effect != 0)
    {
        bool is_loaded = self->chaos_tide_effect.is_registered();

        if (is_loaded != 0)
        {
            effect->follows_owner_position = 0;
            effect->follows_owner_rotation = 0;
            effect->follows_owner_direction = 0;
            set_motion_hold(&effect->part_set, 0);
            resume_motion(&effect->part_set);
        }

        self->chaos_tide_effect.clear();
    }
}

struct Battle2F2F50Object
{
    Battle2F2F50Object6* unk00;
};

struct Battle2F2F50Object6
{
    u8 unk00[0x70];
    Battle2F2F50Object2* unk70;
};

struct Battle2F2F50Object2
{
    u8 unk00[0x78];
    Battle2F2F50Object3* unk78[1];
};

struct Battle2F2F50Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Hit every opponent near a point with Chaos Tide. The rare version is stronger.
 * @param self Actor to work on.
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 hit_actors_with_adray_chaos_tide(BattleAdrayActor* self, FieldVec4A* point)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_position;
    s32 power;
    bool has_hit = 0;

    if (g_battle->status->phase <= 4)
    {
        Battle2F2F50Object* app_view = (Battle2F2F50Object*)&g_battle->app;
        Battle2F2F50Object2* characters = app_view->unk00->unk70;
        s32 side = battle_get_side(self->target, self) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            Battle2F2F50Object3* actor = characters->unk78[index];

            if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, self) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)point, (Battle3ACC50Object2*)actor, 120.0f) != 0)
            {
                position = actor->unk60;
                vu0_subtract_xyz(&direction, &position, point);
                direction.y = 0.0f;
                func_004CF5E0(&direction);
                hit_position.x = point->x + 150.0f * direction.x;
                hit_position.y = self->position.y - 100.0f;
                hit_position.z = point->z + 150.0f * direction.z;
                self->unk2f40 = hit_position;
                float chain_rate = self->get_chain_bonus();
                chain_rate *= 0.0625f;

                if (self->action_counter2 == 0)
                {
                    power = 256.0f * chain_rate;
                }
                else
                {
                    power = 384.0f * chain_rate;
                }

                battle_apply_attack_hit(self, actor, &hit_position, 2, self->ability, 0, power, 0, 0);
                has_hit = 1;
            }

            index++;
        }
    }
    else
    {
        has_hit = 1;
    }

    return has_hit;
}

struct Battle2F3190Object8
{
    u8 unk00[0x8];
};

class Battle2F3190Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    s8 unk571;
    u8 unk572[0x646];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F3190Object8 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    Battle2F3190Object2* unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    u8 unk2ed8[0x68];
    FieldVec4A unk2f40;
    FieldVec4A unk2f50;
    float unk2f60;
};

struct Battle2F3190Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2F3190Object5* unk20;
    Battle2F3190Object5* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2F3190Object2
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle2F3190Object5* unk334;
    Battle2F3190Object5* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0xB0];
    s8 unk458;
    u8 unk459[0xF];
    float unk468;
    float unk46c;
    float unk470;
};

struct Battle2F3190Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2F3190Object5* unk20;
    Battle2F3190Object5* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Run Adray's Chaos Tide. He rushes forward until he hits, is blocked or the time runs out. In one of sixteen cases it is a stronger version.
 * @param self Actor to work on.
 */
void update_adray_chaos_tide(Battle2F3190Object5* self)
{
    Battle2F3190Object6 start_settings;
    FieldVec4A position;
    FieldVec4A last_position;
    FieldVec4A velocity;
    FieldVec4A hit_point;
    FieldVec4A zero_velocity;
    Battle2F3190Object7 hit_settings;
    s32 model_entry;
    s32 animation_entry;

    switch (self->unk570)
    {
    case 0:
        reset_adray_skill_effects((BattleAdrayActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, 1);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)10));

        if ((func_0010CF80() & 0xFF) >= 0x10)
        {
            self->unk571 = 0;
            model_entry = 2;
            animation_entry = 3;
        }
        else
        {
            model_entry = 4;
            animation_entry = 5;
            self->unk571 = 1;
        }

        start_settings.unk0c = (s32)&self->unk60;
        start_settings.unk04 = model_entry;
        start_settings.unk08 = animation_entry;
        start_settings.unk14 = (s32)&self->unk90;
        start_settings.unk1c = 0;
        start_settings.unk18 = 0;
        start_settings.unk10 = 0;
        start_settings.unk30 = 0;
        start_settings.unk00 = (s32)skill_data;
        start_settings.unk20 = self;
        start_settings.unk24 = self;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&start_settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = start_settings.unk2a;
            self->unk2ec4 = start_settings.unk28;
            self->unk2ec8 = start_settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        Battle2F3190Object2* new_effect = (Battle2F3190Object2*)new (0) BattleChaosTideEffect;
        Battle2F3190Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            effect->unk60 = self->unk60;
            effect->unk90 = self->unk90;
            bool has_failed = 1;
            effect->unk458 = 0;
            effect->unk39f = 1;
            effect->unk3a1 = 1;
            effect->unk3a5 = 1;
            effect->unk3a6 = 0;
            effect->unk3a7 = 0;

            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                    battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0) &
                0xFF)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, (s32)1, (s32)2);

                if (slot >= 0)
                {
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    effect->unk298 = 3;
                    effect->unk29c = 0;
                    set_motion_hold((BattlePartSet*)effect->unk1f0, 1);
                    self->unk2ed2 = 2;
                    has_failed = 0;
                    self->unk2ed0 = slot;
                    self->unk2ed4 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                }
            }

            if (has_failed)
            {
                if (effect != 0)
                {
                    effect->func_slot08(1);
                }

                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ecc = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 20.0f))
        {
            self->unk2f40 = self->unk60;
            func_004CCBE0(&self->unk90, &self->unk2f50);
            self->unk2f60 = 0.0f;
            self->unk570++;
        }

        break;
    case 2:
        position = self->unk60;
        last_position = self->unk2f40;
        self->unk2f40 = position;
        velocity = self->unk2f50;
        velocity.x *= 36.0f;
        velocity.y = 0.0f;
        velocity.z *= 36.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
        vu0_move_along_xyz(&hit_point, &position, &self->unk2f50, 50.0f);
        s32 has_hit = hit_actors_with_adray_chaos_tide((BattleAdrayActor*)self, &hit_point) & 0xFF;
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (vector_distance(&position, &last_position) < 25.0f && self->unk2f60 != 0.0f)
            {
                is_blocked = 1;
                self->unk2f40 = self->unk60;
                self->unk2f40.x += 115.0f * self->unk2f50.x;
                self->unk2f40.y -= 112.0f;
                self->unk2f40.z += 115.0f * self->unk2f50.z;
            }
        }
        else
        {
            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero_velocity, (s32)0, (s32)1);
        }

        if (has_hit != 0 || is_blocked)
        {
            hit_settings.unk1c = 0;
            hit_settings.unk18 = 0;
            hit_settings.unk10 = 0;
            hit_settings.unk14 = 0;
            hit_settings.unk30 = 0;
            s32 hit_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            hit_settings.unk20 = self;
            hit_settings.unk24 = self;
            hit_settings.unk00 = hit_data;
            hit_settings.unk04 = 6;
            hit_settings.unk08 = 7;
            hit_settings.unk0c = (s32)&self->unk2f40;
            s32 direction = (s32)&self->unk90;
            Battle2F3190Object7* block = &hit_settings;
            hit_settings.unk14 = direction;
            (s32) create_effect_from_settings((Battle3AC3F0Object5*)block);
            end_adray_chaos_tide_rush((BattleAdrayActor*)self, 0.0f);
            self->unk570++;
            return;
        }

        float rush_time = self->unk2f60 + D_1B6688;
        self->unk2f60 = rush_time;

        if (!(rush_time < 30.0f))
        {
            end_adray_chaos_tide_rush((BattleAdrayActor*)self, 16.0f);
            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            self->unk2ecc = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleChaosTideEffect::~BattleChaosTideEffect()
{
}
