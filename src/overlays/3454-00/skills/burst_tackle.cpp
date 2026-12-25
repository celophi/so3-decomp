#include "overlays/3454-00/skills/burst_tackle.h"
#include "overlays/3454-00/outside_functions.h"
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

struct Battle2DF310Object7
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[11472];
    Battle2DF310Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x24];
    u8 unk2ef0[1];
};

struct Battle2DF310Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[1];
};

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
void end_cliff_burst_tackle(Battle2DF310Object7* self)
{
    FieldVec4A direction;
    FieldVec4A start_size;
    FieldVec4A end_size;
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    skip_motion_movement((BattlePartSet*)self->unk1f0);
    battle_set_part_frame((BattlePartSet*)self->unk1f0, 27.0f);
    Battle2DF310Object* effect = self->unk2ec0;

    if (effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2ec6, self->unk2ec4, self->unk2ec8);

        if (is_loaded)
        {
            effect->unkeb = 1;
            skip_motion_movement((BattlePartSet*)effect->unk1f0);
            battle_set_part_frame((BattlePartSet*)effect->unk1f0, 27.0f);
        }

        self->unk2ec0 = 0;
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
            func_004CCBE0(self->unk90, &direction);
            ring->unk910 = direction;
            ring->func_slot20((s32)self->unk2ef0);
            start_size.x = 500.0f;
            start_size.w = 1.0f;
            end_size.w = 1.0f;
            start_size.z = 0.0f;
            start_size.y = 500.0f;
            end_size.x = 300.0f;
            Battle2D5D20Object7* first_growth = (Battle2D5D20Object7*)&ring->unk970;
            end_size.y = 300.0f;
            end_size.z = 0.0f;
            ring->unk970 = start_size;
            vu0_scale_xyz(first_growth->unk10, &end_size, 0.5f);

            first_growth->unk30 = -400.0f;
            first_growth->unk34 = -100.0f;
            first_growth->unk34 *= 0.5f;
            Battle2B8E30Object3* second_growth = (Battle2B8E30Object3*)&ring->unk9b0;
            second_growth->unk00 = start_size;
            vu0_scale_xyz(second_growth->unk10, &end_size, 0.5f);
            second_growth->unk30 = -400.0f;
            second_growth->unk34 = -100.0f;
            second_growth->unk34 *= 0.5f;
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

struct Battle2DF5C0Object2
{
    u8 unk00[0x78];
    Battle2DF5C0Object3* unk78[1];
};

struct Battle2DF5C0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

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
        Battle2DF5C0Object2* characters = (Battle2DF5C0Object2*)g_battle->app->characters;
        s32 side = battle_get_side(self->target, self) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            Battle2DF5C0Object3* actor = characters->unk78[index];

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
                self->unk2ef0 = hit_position;
                float chain_rate = self->get_chain_bonus();
                chain_rate *= 0.0625f;
                battle_apply_attack_hit(self, actor, &hit_position, 2, self->ability, 0, (s32)(256.0f * chain_rate), 0, 0);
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

struct Battle2DF7D0Object6
{
    u8 unk00[0x8];
};

class Battle2DF7D0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x54];
    Battle2DF7D0Object5* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    void* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2DF7D0Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2DF7D0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    float unk2f00;
    float unk2f04;
};

class Battle2DF7D0Object2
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4B];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle2DF7D0Object4* unk334;
    Battle2DF7D0Object4* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle2DF7D0Object5
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Run Cliff's Burst Tackle. He rushes at the target, turning toward it, until he hits, is blocked or the time runs out.
 * @param self Actor to work on.
 */
void update_cliff_burst_tackle(Battle2DF7D0Object4* self)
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

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)4));
        self->unkcc0 = 0;
        Battle2DF7D0Object2* new_effect = (Battle2DF7D0Object2*)new (0) BattleBurstTackleEffect;
        Battle2DF7D0Object2* effect = new_effect;

        if (effect != 0)
        {
            start_position = self->unk60;
            effect->unk60 = start_position;
            start_rotation = self->unk58->unk30;
            effect->unk90 = start_rotation;
            effect->unk334 = self;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            effect->unk458 = 0;
            bool has_failed = 1;
            u8 is_model_loaded = effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                                     battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0);

            if (is_model_loaded)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->unk39f = 1;
                    effect->unk3a1 = 1;
                    effect->unk298 = 3;
                    has_failed = 0;
                    effect->unk29c = 0;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    self->unk2ec6 = 2;
                    self->unk2ec4 = slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        self->unk2ef0 = self->unk60;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 11.0f))
        {
            raised_position = self->unk60;
            raised_position.y -= 120.0f;
            func_004CCBE0(self->unk90, &direction);
            vu0_move_along_xyz(&first_point, &raised_position, &direction, 200.0f);
            u8 has_hit_early = hit_actors_with_cliff_burst_tackle((BattleCliffActor*)self, &first_point);

            if (has_hit_early)
            {
                end_cliff_burst_tackle((Battle2DF310Object7*)self);
                self->unk570 = 100;
                return;
            }
        }

        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            func_004CCBE0(self->unk90, &first_velocity);
            first_velocity.x *= 125.0f;
            first_velocity.y = 0.0f;
            first_velocity.z *= 125.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&first_velocity, 0, 1);
            self->unk2f00 = 0.08726646f;
            self->unk2f04 = 0.0f;
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)1);
            Battle2DF7D0Object2* running_effect = self->unk2ec0;

            if (running_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_loaded)
                {
                    running_effect->unkeb = 0;
                    battle_set_part_frame((BattlePartSet*)running_effect->unk1f0, (float)17.0f);
                }
                else
                {
                    self->unk2ec0 = 0;
                }
            }

            self->unk570++;
            return;
        }

        if (g_battle->status->phase >= 6)
        {
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)27.0f);
            Battle2DF7D0Object2* ended_effect = self->unk2ec0;

            if (ended_effect != 0)
            {
                bool is_still_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_still_loaded)
                {
                    battle_set_part_frame((BattlePartSet*)ended_effect->unk1f0, (float)27.0f);
                }

                self->unk2ec0 = 0;
            }

            self->unk570 = 100;
        }

        break;
    case 2:
        const FieldVec4A* position = &self->unk60;
        center = *position;
        center.y -= 120.0f;
        last_center = self->unk2ef0;
        self->unk2ef0 = center;
        float turn_angle = self->unk2f00;
        turn_angle += 0.004363323f * D_1B6688;
        turn_angle = ee_min(turn_angle, 0.43633232f);
        self->unk2f00 = turn_angle;
        func_004CCBE0(self->unk90, &rush_direction);
        turn_direction_by_yaw_pitch(&self->unk60, (void*)((s32)self->unkb88 + 0x60), (Battle3AE190Object*)&rush_direction, turn_angle, 0.0f);
        velocity = rush_direction;
        velocity.x *= 125.0f;
        velocity.y = 0.0f;
        velocity.z *= 125.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &rush_direction, 0.0f);
        func_004CE4C0(self->unk90, &angles);
        vu0_move_along_xyz(&hit_point, &center, &rush_direction, 200.0f);
        u8 has_hit = hit_actors_with_cliff_burst_tackle((BattleCliffActor*)self, &hit_point);
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (!battle_actor_is_down((BattleActor*)self->unkb88) && !is_out_of_battle((const BattleObjectB84*)self->unkb88))
            {
                if (vector_distance(&center, &last_center) < 30.0f)
                {
                    is_blocked = 1;
                }
            }
            else
            {
                self->unk570++;
                return;
            }
        }
        else
        {

            clear_vector((LibVector4*)&zero_velocity);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero_velocity, 0, 1);
        }

        if (has_hit || is_blocked)
        {
            end_cliff_burst_tackle((Battle2DF310Object7*)self);
            self->unk570++;
            return;
        }

        float rush_time = self->unk2f04 + D_1B6688;
        self->unk2f04 = rush_time;

        if (!(rush_time < 120.0f))
        {
            set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)27.0f);
            Battle2DF7D0Object2* late_effect = self->unk2ec0;

            if (late_effect != 0)
            {
                bool is_late_effect_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_late_effect_loaded)
                {
                    late_effect->unkeb = 1;
                    battle_set_part_frame((BattlePartSet*)late_effect->unk1f0, (float)27.0f);
                }

                self->unk2ec0 = 0;
            }

            self->unk570++;
            end_velocity = rush_direction;
            end_velocity.x *= 25.0f;
            end_velocity.y = 0.0f;
            end_velocity.z *= 25.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&end_velocity, 0, 1);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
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
