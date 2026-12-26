#include "overlays/3253-00/skills/burst_tackle.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/held_sparks_effect.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/skill_rings.h"
#include "overlays/3253-00/system/battle_setup.h"

/** @brief Find the two wave models of the effect, once its model exists. */
void BattleBurstTackleEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    wave = (void*)func_004A1120(model, (const char*)D_3E4118);
    second_wave = (void*)func_004A1120(model, (const char*)D_3E4120);
}

struct Battle2DEF80Object3
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x204];
    u8 unk2a4;
    u8 unk2a5[0x93];
    s32 unk338;
    u8 unk33c[0x114];
    Battle2DEF80Object* unk460;
    Battle2DEF80Object* unk464;
    float unk468[2];
    float unk470;
};

struct Battle2DEF80Object
{
    u8 unk00[0x7D0];
    float unk7d0;
    u8 unk7d4[0x4];
    float unk7d8;
};

struct Battle2DEF80Object2
{
    FieldVec4A unk00;
};

/** @brief Update the effect: scroll the textures of its waves and keep it in front of the owner. */
void BattleBurstTackleEffect::update()
{
    Battle2DEF80Object3* self = (Battle2DEF80Object3*)this;
    FieldVec4A direction;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        Battle2DEF80Object* wave = self->unk460;
        s32 index = 0;

        while (index < 2)
        {
            float time = self->unk468[index];
            time += g_frame_ticks;
            float wrapped_time = time;
            float phase = wrapped_time * D_3DDCB8[index];

            if (!(phase <= 1.0f))
            {
                phase -= 1.0f;
                wrapped_time = phase * D_3DDCA8[index];
            }

            self->unk468[index] = wrapped_time;
            phase = -phase;

            if (index != 0)
            {
                wave->unk7d8 = phase;
            }
            else
            {
                wave->unk7d0 = phase;
            }

            index++;
        }

        float second_time = self->unk470 + g_frame_ticks;
        wave = self->unk464;
        float second_phase = D_3DDCC0[0] * second_time;

        if (!(second_phase <= 1.0f))
        {
            second_phase -= 1.0f;
            second_time = second_phase * D_3DDCB0[0];
        }

        self->unk470 = second_time;
        wave->unk7d0 = second_phase;
        s32 owner = self->unk338;
        Battle2DEF80Object2* owner_rotation = (Battle2DEF80Object2*)(owner + 0x90);
        func_004E7600(owner_rotation, &direction);
        self->unk90 = owner_rotation->unk00;
        vu0_move_along_xyz(self->unk60, (void*)(owner + 0x60), &direction, 150.0f);
        func_003AD2A0((Battle3B2750Object11*)self);
    }
}

class Battle2DF130Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0xC];
    Battle2DF130Object2* unk28;
    u8 unk2c[0x4];
    u8 unk30[1];
};

struct Battle2DF130Object2Base
{
    u8 unk00[0xC];
};

class Battle2DF130Object2 : public Battle2DF130Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

struct Battle2DF130Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    u8 unk40[0x8];
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    s32 unk78;
    s32 unk7c;
};

struct Battle2DF130Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Create a short burst of particles at a position.
 * @param self Actor that asks for it. Not used.
 * @param position Position of the burst.
 */
void create_tackle_burst(void* self, Battle2DF130Object4* position)
{
    if (g_battle->status->phase <= 5)
    {
        Battle2DF130Object* burst = (Battle2DF130Object*)operator new(0xB0, 465, D_3E4130);

        if (burst != 0)
        {
            burst = (Battle2DF130Object*)func_003A5DC0((Battle3AB000Object2*)burst);
        }

        if (burst != 0)
        {
            bool has_failed = 1;
            Battle2DF130Object3* settings;
            Battle2DF130Object2* emitter = burst->unk28;

            if (emitter != 0)
            {
                emitter->func_slot10((s32)burst->unk30);
                settings = (Battle2DF130Object3*)burst->unk30;
            }
            else
            {
                settings = 0;
            }

            if (settings != 0)
            {
                settings->unk00 = position->unk00;
                settings->unk10.x = 128.0f;
                settings->unk10.y = 128.0f;
                settings->unk10.z = 128.0f;
                settings->unk10.w = 128.0f;
                settings->unk20 = settings->unk10;
                settings->unk3c = 15.0f;
                settings->unk48 = 20.0f;
                settings->unk30 = get_effect_texture(g_battle->app->clut_changer);
                settings->unk34 = 8;
                settings->unk4c = 1200.0f;
                settings->unk50 = -30.0f;
                settings->unk54 = 0.25f;
                settings->unk58 = 1;
                settings->unk5c = 0x3E4CCCCD;
                settings->unk60 = 0x112;
                settings->unk64 = 22.0f;
                settings->unk68 = 4.5f;
                settings->unk6c = 0.5f;
                settings->unk70 = -100.0f;
                settings->unk74 = -2000.0f;
                settings->unk78 = 0xF;
                settings->unk7c = 2;

                if (burst->func_slot1C() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, burst, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        burst->unk14 = 2;
                        burst->unk18 = slot;
                    }
                }
            }

            if (has_failed)
            {
                burst->func_slot10();
                burst = 0;
                FlushCache(0);
            }
        }

        if (burst == 0)
        {
            battle_show_debug_text(new (504, D_3E4130) BattleDebugText, D_3E4140);
        }
    }
}

/**
 * @brief End the rush of Burst Tackle: play the last part of the motion and show a ring where it hit.
 * @param self Actor to work on.
 */
void end_cliff_burst_tackle(BattleCliffActor* self)
{
    set_motion_repeat(&self->part_set, 0);
    skip_motion_movement(&self->part_set);
    battle_set_part_frame(&self->part_set, 27.0f);
    BattleEffect* effect = self->skill_effect.object;

    if (effect != 0)
    {
        bool is_loaded = self->skill_effect.is_registered();

        if (is_loaded)
        {
            effect->advances_motion = 1;
            skip_motion_movement(&effect->part_set);
            battle_set_part_frame(&effect->part_set, 27.0f);
        }

        self->skill_effect.object = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleShockWaveModel* ring = new (398, D_3E4130) BattleShockWaveModel;

        if (ring != 0)
        {
            set_shared_texture((Battle39B040Object2*)ring, 0x12, 4);
            set_skill_ring_shape(ring, 0x80808080, 0x80808080, 100.0f, -50.0f, 0.0f);
            FieldVec4A direction;
            func_004E7600(&self->rotation, &direction);
            ring->facing = direction;
            ring->set_translation_vector((const LibVector4*)&self->unk2ef0);
            FieldVec4A speed(500.0f, 500.0f, 0.0f, 1.0f);
            FieldVec4A acceleration(300.0f, 300.0f, 0.0f, 1.0f);
            SkillRingGrowth* outer_growth = (SkillRingGrowth*)&ring->outer_velocity;
            outer_growth->set(speed, acceleration, -400.0f, -100.0f);
            SkillRingGrowth* inner_growth = (SkillRingGrowth*)&ring->inner_velocity;
            inner_growth->set(speed, acceleration, -400.0f, -100.0f);
            bool is_added = 0;

            if (ring->owner_slot08() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    ring->unk290 = 2;
                    ring->unk294 = slot;
                }
            }

            if (!is_added)
            {
                ring->destroy();
                ring = 0;
                FlushCache(0);
            }
        }

        if (ring == 0)
        {
            battle_show_debug_text(new (428, D_3E4130) BattleDebugText, D_3E4160);
        }
    }
}

/**
 * @brief Hit every opponent near a point with Burst Tackle.
 * @param self Actor to work on.
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 hit_actors_with_cliff_burst_tackle(BattleCliffActor* self, FieldVec4A* point)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_position;
    bool has_hit = 0;

    if (g_battle->status->phase <= 4)
    {
        BattleCharacterManager* characters = g_battle->app->characters;
        u8 side = get_side(self->target);
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && side == get_side(actor) && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)point, (Battle3ACC50Object2*)actor, 120.0f) != 0)
            {
                position = actor->position;
                vu0_subtract_xyz(&direction, &position, point);
                direction.y = 0.0f;
                func_004EA000(&direction);
                hit_position.x = point->x + 150.0f * direction.x;
                hit_position.y = self->position.y - 100.0f;
                hit_position.z = point->z + 150.0f * direction.z;
                self->unk2ef0 = hit_position;
                battle_apply_attack_hit(self, actor, &hit_position, 2, self->ability, 0, 0x100, 0, 0);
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

struct N57Owner510text_002DF7D0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x4AC];
    u32 unk510;
};

/**
 * @brief Run Cliff's Burst Tackle. He rushes at the target, turning toward it, until he hits, is blocked or the time runs out.
 * @param self Actor to work on.
 */
void update_cliff_burst_tackle(BattleCliffActor* self)
{
    s32 marker;

    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (79, D_3E4130) BattleDebugText, D_3E4180);
        }

        self->unkcc0 = 0;
        BattleBurstTackleEffect* effect = new (84, D_3E4130) BattleBurstTackleEffect;

        if (effect != 0)
        {
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)self->sound_emitter)->orientation;
            effect->rotation = rotation;
            set_effect_actors(*effect, self, self);
            effect->unk458[0] = 0;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (124, D_3E4130) BattleDebugText, D_3E41A0);
        }

        break;
    }
    case 1:
        self->unk2ef0 = self->position;

        if (!(battle_get_part_frame(&self->part_set) < 11.0f))
        {
            FieldVec4A raised_position = self->position;
            raised_position.y -= 120.0f;
            FieldVec4A direction;
            func_004E7600(&self->rotation, &direction);
            FieldVec4A point;
            vu0_move_along_xyz(&point, &raised_position, &direction, 200.0f);

            u8 has_hit = hit_actors_with_cliff_burst_tackle(self, &point);

            if (has_hit)
            {
                end_cliff_burst_tackle(self);
                self->action_step = 100;
                return;
            }
        }

        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            FieldVec4A velocity;
            func_004E7600(&self->rotation, &velocity);
            velocity.x *= 125.0f;
            velocity.y = 0.0f;
            velocity.z *= 125.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
            self->rush_turn_angle = 0.08726646f;
            self->rush_time = 0.0f;
            set_motion_repeat(&self->part_set, 1);
            BattleEffect* effect = self->skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    effect->advances_motion = 0;
                    battle_set_part_frame(&effect->part_set, 17.0f);
                }
                else
                {
                    self->skill_effect.object = 0;
                }
            }

            self->action_step++;
            return;
        }

        if (g_battle->status->phase >= 6)
        {
            skip_motion_movement(&self->part_set);
            battle_set_part_frame(&self->part_set, 27.0f);
            BattleEffect* effect = self->skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    battle_set_part_frame(&effect->part_set, 27.0f);
                }

                self->skill_effect.object = 0;
            }

            self->action_step = 100;
        }

        break;
    case 2:
    {
        const FieldVec4A* position = &self->position;
        FieldVec4A center = *position;
        center.y -= 120.0f;
        FieldVec4A last_center = self->unk2ef0;
        self->unk2ef0 = center;
        float turn_angle = self->rush_turn_angle;
        turn_angle += 0.004363323f * g_frame_ticks;
        turn_angle = ee_min(turn_angle, 0.43633232f);
        self->rush_turn_angle = turn_angle;
        FieldVec4A rush_direction;
        func_004E7600(&self->rotation, &rush_direction);
        turn_direction_by_yaw_pitch(&self->position, &self->target->position, (Battle3AE190Object*)&rush_direction, turn_angle, 0.0f);
        FieldVec4A velocity = rush_direction;
        velocity.x *= 125.0f;
        velocity.y = 0.0f;
        velocity.z *= 125.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &rush_direction, 0.0f);
        func_004E8EE0(&self->rotation, &angles);
        FieldVec4A hit_point;
        vu0_move_along_xyz(&hit_point, &center, &rush_direction, 200.0f);
        u8 has_hit = hit_actors_with_cliff_burst_tackle(self, &hit_point);
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (!battle_actor_is_down(self->target) && !is_out_of_battle((const BattleObjectB84*)self->target))
            {
                if (vector_distance(&center, &last_center) < 30.0f)
                {
                    is_blocked = 1;
                }
            }
            else
            {
                self->action_step++;
                return;
            }
        }
        else
        {
            FieldVec4A stop;
            clear_vector((LibVector4*)&stop);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&stop, 0, 1);
        }

        if (has_hit || is_blocked)
        {
            end_cliff_burst_tackle(self);
            self->action_step++;
            return;
        }

        self->rush_time += g_frame_ticks;

        if (!(self->rush_time < 120.0f))
        {
            set_motion_repeat(&self->part_set, 0);
            battle_set_part_frame(&self->part_set, 27.0f);
            BattleEffect* effect = self->skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    effect->advances_motion = 1;
                    battle_set_part_frame(&effect->part_set, 27.0f);
                }

                self->skill_effect.object = 0;
            }

            self->action_step++;
            FieldVec4A end_velocity = rush_direction;
            end_velocity.x *= 25.0f;
            end_velocity.y = 0.0f;
            end_velocity.z *= 25.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&end_velocity, 0, 1);
        }

        break;
    }
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
