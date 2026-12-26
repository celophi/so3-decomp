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
    u8 pause_mask = effect_pause_mask;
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
 * @param speed Speed of the last push. Zero stops him.
 */
void BattleAdrayActor::end_adray_chaos_tide_rush(float speed)
{
    FieldVec4A velocity = rush_direction;
    velocity.y = 0.0f;
    velocity.x *= speed;
    velocity.z *= speed;
    knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, 0, 1);
    set_motion_hold(&part_set, 0);
    resume_motion(&part_set);
    BattleEffect* effect = chaos_tide_effect.object;

    if (effect != 0)
    {
        bool is_loaded = chaos_tide_effect.is_registered();

        if (is_loaded != 0)
        {
            effect->follows_owner_position = 0;
            effect->follows_owner_rotation = 0;
            effect->follows_owner_direction = 0;
            set_motion_hold(&effect->part_set, 0);
            resume_motion(&effect->part_set);
        }

        chaos_tide_effect.clear();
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
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 BattleAdrayActor::hit_actors_with_adray_chaos_tide(FieldVec4A* point)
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
        s32 side = battle_get_side(target, this) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            Battle2F2F50Object3* actor = characters->unk78[index];

            if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !((BattleActor*)actor)->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)point, (BattleActor*)actor, 120.0f) != 0)
            {
                position = actor->unk60;
                vu0_subtract_xyz(&direction, &position, point);
                direction.y = 0.0f;
                func_004CF5E0(&direction);
                hit_position.x = point->x + 150.0f * direction.x;
                hit_position.y = this->position.y - 100.0f;
                hit_position.z = point->z + 150.0f * direction.z;
                last_position = hit_position;
                float chain_rate = get_chain_bonus();
                chain_rate *= 0.0625f;

                if (action_counter2 == 0)
                {
                    power = 256.0f * chain_rate;
                }
                else
                {
                    power = 384.0f * chain_rate;
                }

                battle_apply_attack_hit(this, actor, &hit_position, 2, ability, 0, power, 0, 0);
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
    BattleAdrayActor* unk20;
    BattleAdrayActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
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
    BattleAdrayActor* unk20;
    BattleAdrayActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Run Adray's Chaos Tide. He rushes forward until he hits, is blocked or the time runs out. In one of sixteen cases it is a stronger version.
 * @param self Actor to work on.
 */
void update_adray_chaos_tide(BattleAdrayActor* self)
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

    switch (self->action_step)
    {
    case 0:
        ((BattleAdrayActor*)self)->reset_adray_skill_effects();
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)&self->part_set, 1);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)10)));

        if ((func_0010CF80() & 0xFF) >= 0x10)
        {
            self->action_counter2 = 0;
            model_entry = 2;
            animation_entry = 3;
        }
        else
        {
            model_entry = 4;
            animation_entry = 5;
            self->action_counter2 = 1;
        }

        start_settings.unk0c = (s32)&self->position;
        start_settings.unk04 = model_entry;
        start_settings.unk08 = animation_entry;
        start_settings.unk14 = (s32)&self->rotation;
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
            self->skill_effect.pool = start_settings.unk2a;
            self->skill_effect.slot = start_settings.unk28;
            self->skill_effect.serial = start_settings.unk2c;
        }

        self->skill_effect.object = (BattleGeneralAttack*)start_effect;
        BattleChaosTideEffect* new_effect = (BattleChaosTideEffect*)new (0) BattleChaosTideEffect;
        BattleChaosTideEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->target = (void*)self;
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            effect->position = self->position;
            effect->rotation = self->rotation;
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 0;
            effect->follows_owner_direction = 0;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0)),
                                    battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0) &
                0xFF)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, (s32)1, (s32)2);

                if (slot >= 0)
                {
                    effect->pool = 2;
                    effect->slot = slot;
                    effect->end_mode = 3;
                    effect->end_limit = 0.0f;
                    set_motion_hold((BattlePartSet*)&effect->part_set, 1);
                    self->chaos_tide_effect.pool = 2;
                    has_failed = 0;
                    self->chaos_tide_effect.slot = slot;
                    self->chaos_tide_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                }
            }

            if (has_failed)
            {
                delete effect;

                effect = 0;
                func_00121FE0(0);
            }
        }

        self->chaos_tide_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 20.0f))
        {
            self->last_position = self->position;
            func_004CCBE0(&self->rotation, &self->rush_direction);
            self->rush_time = 0.0f;
            self->action_step++;
        }

        break;
    case 2:
        position = self->position;
        last_position = self->last_position;
        self->last_position = position;
        velocity = self->rush_direction;
        velocity.x *= 36.0f;
        velocity.y = 0.0f;
        velocity.z *= 36.0f;
        knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
        vu0_move_along_xyz(&hit_point, &position, &self->rush_direction, 50.0f);
        s32 has_hit = ((BattleAdrayActor*)self)->hit_actors_with_adray_chaos_tide(&hit_point) & 0xFF;
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (vector_distance(&position, &last_position) < 25.0f && self->rush_time != 0.0f)
            {
                is_blocked = 1;
                self->last_position = self->position;
                self->last_position.x += 115.0f * self->rush_direction.x;
                self->last_position.y -= 112.0f;
                self->last_position.z += 115.0f * self->rush_direction.z;
            }
        }
        else
        {
            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&zero_velocity, (s32)0, (s32)1);
        }

        if (has_hit != 0 || is_blocked)
        {
            hit_settings.unk1c = 0;
            hit_settings.unk18 = 0;
            hit_settings.unk10 = 0;
            hit_settings.unk14 = 0;
            hit_settings.unk30 = 0;
            s32 hit_data = (s32)&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
            hit_settings.unk20 = self;
            hit_settings.unk24 = self;
            hit_settings.unk00 = hit_data;
            hit_settings.unk04 = 6;
            hit_settings.unk08 = 7;
            hit_settings.unk0c = (s32)&self->last_position;
            s32 direction = (s32)&self->rotation;
            Battle2F3190Object7* block = &hit_settings;
            hit_settings.unk14 = direction;
            (s32) create_effect_from_settings((Battle3AC3F0Object5*)block);
            ((BattleAdrayActor*)self)->end_adray_chaos_tide_rush(0.0f);
            self->action_step++;
            return;
        }

        float rush_time = self->rush_time + D_1B6688;
        self->rush_time = rush_time;

        if (!(rush_time < 30.0f))
        {
            ((BattleAdrayActor*)self)->end_adray_chaos_tide_rush(16.0f);
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            self->chaos_tide_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Destroy the object. */
BattleChaosTideEffect::~BattleChaosTideEffect()
{
}
