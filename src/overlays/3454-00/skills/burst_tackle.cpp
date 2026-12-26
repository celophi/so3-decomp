#include "overlays/3454-00/skills/burst_tackle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/held_sparks_effect.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Find the two wave models of the effect, once its model exists. */
void BattleBurstTackleEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    wave = (void*)func_00473940(model, (const char*)D_3E0D98);
    second_wave = (void*)func_00473940(model, (const char*)D_3E0DA0);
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
    u8 unk33c[0x124];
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
            float phase = wrapped_time * D_3DD678[index];

            if (!(phase <= 1.0f))
            {
                phase -= 1.0f;
                wrapped_time = phase * D_3DD668[index];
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
        float second_phase = D_3DD680[0] * second_time;

        if (!(second_phase <= 1.0f))
        {
            second_phase -= 1.0f;
            second_time = second_phase * D_3DD670[0];
        }

        self->unk470 = second_time;
        wave->unk7d0 = second_phase;
        s32 owner = self->unk338;
        Battle2DEF80Object2* owner_rotation = (Battle2DEF80Object2*)(owner + 0x90);
        func_004CCBE0(owner_rotation, &direction);
        self->unk90 = owner_rotation->unk00;
        vu0_move_along_xyz(self->unk60, (void*)(owner + 0x60), &direction, 150.0f);
        func_003B2750((Battle3B2750Object11*)self);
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
    bool has_failed;
    Battle2DF130Object3* settings;

    if (g_battle->status->phase <= 5)
    {
        Battle2DF130Object* burst = (Battle2DF130Object*)operator new(0xB0, 0);

        if (burst != 0)
        {
            burst = (Battle2DF130Object*)func_003AB000((Battle3AB000Object2*)burst);
        }

        if (burst != 0)
        {
            Battle2DF130Object2* emitter = burst->unk28;
            has_failed++;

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
                FlushCache(0);
            }
        }
    }
}

class Battle2DF310Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(s32 value0, s32 value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

/**
 * @brief End the rush of Burst Tackle: play the last part of the motion and show a ring where it hit.
 * @param self Actor to work on.
 */
void end_cliff_burst_tackle(BattleCliffActor* self)
{
    FieldVec4A direction;
    FieldVec4A start_size;
    FieldVec4A end_size;
    set_motion_repeat((BattlePartSet*)&self->part_set, 0);
    skip_motion_movement((BattlePartSet*)&self->part_set);
    battle_set_part_frame((BattlePartSet*)&self->part_set, 27.0f);
    BattleEffect* effect = self->skill_effect.object;

    if (effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->skill_effect.pool, self->skill_effect.slot, self->skill_effect.serial);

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
        void* ring_memory = (void*)func_00100AC0(0xAC0, 0);

        if (ring_memory != 0)
        {
            ring_memory = func_003977D0((Battle3977D0Object*)ring_memory);
        }

        Battle2DF310Object3* ring = (Battle2DF310Object3*)ring_memory;

        if (ring != 0)
        {
            set_shared_texture((Battle39B040Object2*)ring, 0x12, 4);
            set_ring_shape((Battle3AE210Object*)ring, 0x80808080, 0x80808080, 100.0f, -50.0f, 0.0f);
            func_004CCBE0(&self->rotation, &direction);
            ring->unk910 = direction;
            ring->func_slot20((s32)&self->last_position);
            start_size.x = 500.0f;
            start_size.w = 1.0f;
            end_size.w = 1.0f;
            start_size.z = 0.0f;
            start_size.y = 500.0f;
            end_size.x = 300.0f;
            BattleWaveMotion* first_growth = (BattleWaveMotion*)&ring->unk970;
            end_size.y = 300.0f;
            end_size.z = 0.0f;
            ring->unk970 = start_size;
            vu0_scale_xyz(&first_growth->acceleration, &end_size, 0.5f);

            first_growth->alpha_speed = -400.0f;
            first_growth->alpha_acceleration = -100.0f;
            first_growth->alpha_acceleration *= 0.5f;
            BattleWaveMotion* second_growth = (BattleWaveMotion*)&ring->unk9b0;
            second_growth->set(start_size, end_size, -400.0f, -100.0f);
            bool is_added = 0;

            if (ring->func_slot108((s32)second_growth, (s32)first_growth) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), ring, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    ring->unk820 = 2;
                    ring->unk824 = slot;
                }
            }

            if (!is_added)
            {
                ring->func_slot10();
                func_00121FE0(0);
            }
        }
    }
}

/**
 * @brief Hit every opponent near a point with Burst Tackle.
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 BattleCliffActor::hit_actors_with_cliff_burst_tackle(FieldVec4A* point)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_position;
    bool has_hit = 0;

    if (g_battle->status->phase <= 4)
    {
        BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
        s32 side = battle_get_side(target, this) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = (BattleActor*)characters->actors[index];

            if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !actor->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)point, (BattleActor*)actor, 120.0f) != 0)
            {
                position = actor->position;
                vu0_subtract_xyz(&direction, &position, point);
                direction.y = 0.0f;
                func_004CF5E0(&direction);
                hit_position.x = point->x + 150.0f * direction.x;
                hit_position.y = this->position.y - 100.0f;
                hit_position.z = point->z + 150.0f * direction.z;
                last_position = hit_position;
                float chain_rate = get_chain_bonus();
                chain_rate *= 0.0625f;
                battle_apply_attack_hit(this, actor, &hit_position, 2, ability, 0, (s32)(256.0f * chain_rate), 0, 0);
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
    u8 unk54[0x4BC];
    u32 unk510;
};

/**
 * @brief Run Cliff's Burst Tackle. He rushes at the target, turning toward it, until he hits, is blocked or the time runs out.
 * @param self Actor to work on.
 */
void update_cliff_burst_tackle(BattleCliffActor* self)
{
    s32 marker;
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A raised_position;
    FieldVec4A direction;
    FieldVec4A first_point;
    FieldVec4A first_velocity;
    FieldVec4A center;
    FieldVec4A last_center;
    FieldVec4A rush_direction;
    FieldVec4A velocity;
    FieldVec4A angles;
    FieldVec4A hit_point;
    FieldVec4A zero_velocity;
    FieldVec4A end_velocity;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)4)));
        self->unkcc0 = 0.0f;
        BattleBurstTackleEffect* new_effect = (BattleBurstTackleEffect*)new (0) BattleBurstTackleEffect;
        BattleBurstTackleEffect* effect = new_effect;

        if (effect != 0)
        {
            start_position = self->position;
            effect->position = start_position;
            start_rotation = *(FieldVec4A*)&self->sound_emitter->orientation;
            effect->rotation = start_rotation;
            effect->target = (void*)self;
            effect->attacker = (void*)self;
            ((Battle2B2F50Object2*)&effect->pool)->func_slot2C();
            effect->unk458[0] = 0;
            bool has_failed = 1;
            u8 is_model_loaded = effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0)),
                                                     battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0);

            if (is_model_loaded)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->end_mode = 3;
                    has_failed = 0;
                    effect->end_limit = 0.0f;
                    effect->pool = 2;
                    effect->slot = slot;
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->skill_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        self->last_position = self->position;

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 11.0f))
        {
            raised_position = self->position;
            raised_position.y -= 120.0f;
            func_004CCBE0(&self->rotation, &direction);
            vu0_move_along_xyz(&first_point, &raised_position, &direction, 200.0f);
            u8 has_hit_early = ((BattleCliffActor*)self)->hit_actors_with_cliff_burst_tackle(&first_point);

            if (has_hit_early)
            {
                end_cliff_burst_tackle((BattleCliffActor*)self);
                self->action_step = 100;
                return;
            }
        }

        if (get_motion_marker((BattlePartSet*)&self->part_set, (float*)&marker))
        {
            func_004CCBE0(&self->rotation, &first_velocity);
            first_velocity.x *= 125.0f;
            first_velocity.y = 0.0f;
            first_velocity.z *= 125.0f;
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&first_velocity, 0, 1);
            self->rush_turn_angle = 0.08726646f;
            self->rush_time = 0.0f;
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)1);
            BattleBurstTackleEffect* running_effect = (BattleBurstTackleEffect*)self->skill_effect.object;

            if (running_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_loaded)
                {
                    running_effect->advances_motion = 0;
                    battle_set_part_frame((BattlePartSet*)&running_effect->part_set, (float)17.0f);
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
            skip_motion_movement((BattlePartSet*)&self->part_set);
            battle_set_part_frame((BattlePartSet*)&self->part_set, (float)27.0f);
            BattleBurstTackleEffect* ended_effect = (BattleBurstTackleEffect*)self->skill_effect.object;

            if (ended_effect != 0)
            {
                bool is_still_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_still_loaded)
                {
                    battle_set_part_frame((BattlePartSet*)&ended_effect->part_set, (float)27.0f);
                }

                self->skill_effect.object = 0;
            }

            self->action_step = 100;
        }

        break;
    case 2:
        const FieldVec4A* position = &self->position;
        center = *position;
        center.y -= 120.0f;
        last_center = self->last_position;
        self->last_position = center;
        float turn_angle = self->rush_turn_angle;
        turn_angle += 0.004363323f * D_1B6688;
        turn_angle = ee_min(turn_angle, 0.43633232f);
        self->rush_turn_angle = turn_angle;
        func_004CCBE0(&self->rotation, &rush_direction);
        turn_direction_by_yaw_pitch(&self->position, (void*)((s32)self->target + 0x60), (FieldVec4A*)&rush_direction, turn_angle, 0.0f);
        velocity = rush_direction;
        velocity.x *= 125.0f;
        velocity.y = 0.0f;
        velocity.z *= 125.0f;
        knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &rush_direction, 0.0f);
        func_004CE4C0(&self->rotation, &angles);
        vu0_move_along_xyz(&hit_point, &center, &rush_direction, 200.0f);
        u8 has_hit = ((BattleCliffActor*)self)->hit_actors_with_cliff_burst_tackle(&hit_point);
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (!((BattleActor*)self->target)->is_down() && !is_out_of_battle((const BattleObjectB84*)self->target))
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
            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&zero_velocity, 0, 1);
        }

        if (has_hit || is_blocked)
        {
            end_cliff_burst_tackle((BattleCliffActor*)self);
            self->action_step++;
            return;
        }

        float rush_time = self->rush_time + D_1B6688;
        self->rush_time = rush_time;

        if (!(rush_time < 120.0f))
        {
            set_motion_repeat((BattlePartSet*)&self->part_set, (u8)0);
            battle_set_part_frame((BattlePartSet*)&self->part_set, (float)27.0f);
            BattleBurstTackleEffect* late_effect = (BattleBurstTackleEffect*)self->skill_effect.object;

            if (late_effect != 0)
            {
                bool is_late_effect_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_late_effect_loaded)
                {
                    late_effect->advances_motion = 1;
                    battle_set_part_frame((BattlePartSet*)&late_effect->part_set, (float)27.0f);
                }

                self->skill_effect.object = 0;
            }

            self->action_step++;
            end_velocity = rush_direction;
            end_velocity.x *= 25.0f;
            end_velocity.y = 0.0f;
            end_velocity.z *= 25.0f;
            knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&end_velocity, 0, 1);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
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
