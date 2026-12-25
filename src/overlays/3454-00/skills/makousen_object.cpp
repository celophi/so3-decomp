#include "overlays/3454-00/skills/makousen_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/spark_object.h"
#include "overlays/3454-00/skills/albel.h"

/** @brief Find the two breath models of the effect, once its model exists. */
void BattleMakousenEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    breath_node = func_00473940(model, (const char*)D_3E0E90);
    second_breath_node = func_00473940(model, (const char*)D_3E0EA0);
}

class Battle2E5640Object
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* params);

    virtual void func_slot10(void* params);
};

struct Battle2E5640Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x400];
    FieldVec4A unk470;
    Battle2E5640Object* unk480;
};

struct Battle2E5640Params
{
    FieldVec4A unk00;
    u8 unk10[0x4];
    float unk14;
    u8 unk18[0x8];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x14];
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c[0x24];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x4];
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x10];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0xC];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    s32 unk10c;
    float unk110;
    float unk114;
    s32 unk118;
    u8 unk11c;
    u8 unk11d;
    u8 unk11e;
    u8 unk11f[0x1];
    u8 unk120;
    u8 unk121[0x5];
    u8 unk126;
    u8 unk127[0x9];
};

/**
 * @brief Create the particle emitter of the effect. It also shows what is drained from the victims.
 * @param self Effect to work on.
 */
void create_makousen_particles(Battle2E5640Object3* self)
{
    Battle2E5640Object* emitter = (Battle2E5640Object*)func_00100AC0(0x10, 0);

    if (emitter != 0)
    {
        emitter = (Battle2E5640Object*)(s32)func_0039C290((FieldArgumentStore12*)emitter);
    }

    if (emitter != 0)
    {
        Battle2E5640Params params;
        emitter->func_slot10(&params);
        params.unk00 = self->unk60;
        params.unk00.y -= 150.0f;
        self->unk470 = params.unk00;
        params.unk14 = -0.5f;
        params.unk88 = 0x40;
        params.unk20 = 112.0f;
        params.unk24 = 80.0f;
        params.unk28 = 128.0f;
        params.unk2c = 128.0f;
        params.unk8c = 1.0f;
        params.unk94 = 3;
        params.unk9c = 0;
        params.unk80 = get_effect_texture(g_battle->app->clut_changer);
        params.unka0 = 0xB;
        params.unk30 = 10.0f;
        params.unk34 = 0.2f;
        params.unk38 = 30.0f;
        params.unk50 = 0.008726646f;
        params.unk54 = 0.0038397243f;
        params.unk58 = 0.48869219f;
        params.unkb4 = 50.0f;
        params.unkb8 = 300.0f;
        params.unkbc = 2.5f;
        params.unkc0 = 2.5f;
        params.unkd0 = 3;
        params.unkd4 = 1.0f;
        params.unkdc = 30;
        params.unke0 = 1;
        params.unkf0 = 80.0f;
        params.unkf4 = 80.0f;
        params.unkf8 = 128.0f;
        params.unkfc = 96.0f;
        params.unk100 = 80.0f;
        params.unk104 = 80.0f;
        params.unk108 = 128.0f;
        params.unk10c = 0;
        params.unk110 = 3.0f;
        params.unk114 = 2.0f;
        params.unk118 = 20;
        params.unk11c = 1;
        params.unk11d = 0;
        params.unk11e = 0;
        params.unk120 = 1;
        params.unk126 = 1;

        if (emitter->func_slot0C(&params) == 0)
        {
            if (emitter != 0)
            {
                emitter->func_slot08(1);
            }

            emitter = 0;
            func_00121FE0(0);
        }
    }

    self->unk480 = emitter;
}

struct Battle2E5850Object11
{
    BattleActor* unk00;
    float unk04;
};

struct Battle2E5850Object8
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x93];
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0x11];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    Battle2E5850Object3* unk460[2];
    float unk468[2];
    u8 unk470[16];
    Battle2E5850Object5* unk480;
    Battle2E5850Object11 unk484[1];
    u8 unk48c[0x38];
    s32 unk4c4;
};

struct Battle2E5850Object3
{
    u8 unk00[0x7D4];
    float unk7d4;
};

class Battle2E5850Object5
{
public:
    Battle2E5850Object6* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();
};

class Battle2E5850Object6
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

    virtual void func_slotFC(s32 value0, s32 value1);

    u8 unk04[0xB2C];
    FieldVec4A unkb30;
    u8 unkb40[0x40];
    FieldVec4A unkb80;
    s32 unkb90;
    u8 unkb94[0x1C];
    s32 unkbb0;
    s32 unkbb4;
    s32 unkbb8;
};

class Battle2E5850Object7
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

/** @brief Update the effect. It damages actors in reach at random and gives the lost HP and MP to its owner. */
void BattleMakousenEffect::update()
{
    Battle2E5850Object8* self = (Battle2E5850Object8*)this;
    s32 unused;

    FieldVec4A center;
    FieldVec4A offset;
    FieldVec4A drain_position;
    FieldVec4A zero_vector;
    FieldVec4A hit_position;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        for (s32 i = 0; i < 2; i++)
        {
            Battle2E5850Object3* smoke = self->unk460[i];

            if (smoke != 0)
            {
                float phase = self->unk468[i] + D_1B6688 * D_1B6140[i];

                if (!(phase <= 1.0f))
                {
                    phase -= 1.0f;
                }

                self->unk468[i] = phase;
                smoke->unk7d4 = phase;
            }
        }

        switch (self->unk36c)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 60.0f))
            {
                self->unk36c = 1;
                create_makousen_particles((Battle2E5640Object3*)self);
            }

            break;
        case 1:
            if (self->unk3a9 != 0 || g_battle->status->phase >= 6)
            {
                self->unk36c = 3;
            }
            else
            {
                center = self->unk60;
                Battle2E5850Object11* victim = self->unk484;
                s32 victim_count = self->unk4c4;

                for (s32 j = 0; j < victim_count; j++)
                {
                    float delay = victim->unk04 - D_1B6688;
                    victim->unk04 = delay;

                    if (delay <= 0.0f && (u32)((u8)func_0010CF80() & 0xFF) <= 0x1F)
                    {
                        victim->unk04 = 35.0f;
                        BattleActor* actor = victim->unk00;

                        if (!battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            offset = actor->position;
                            offset.x -= center.x;
                            offset.z -= center.z;
                            float distance = offset.x * offset.x + offset.z * offset.z;
                            distance = ee_sqrt(distance);

                            if (distance - actor->radius <= 750.0f)
                            {
                                const FieldVec4A* position = &actor->position;
                                drain_position = *position;
                                drain_position.y -= 0.5f * get_height(actor);
                                vu0_subtract_xyz(&drain_position, &drain_position, self->unk470);
                                clear_vector((LibVector4*)&zero_vector);
                                zero_vector.w = 1.0f;

                                const FieldVec4A* position2 = &actor->position;
                                hit_position = *position2;
                                hit_position.y -= 0.5f * get_height(actor);
                                float dx = center.x - hit_position.x;
                                float dz = center.z - hit_position.z;
                                float inverse_distance = 1.0f / distance;
                                float radius = actor->radius;
                                dx *= inverse_distance;
                                dz *= inverse_distance;
                                hit_position.x += dx * radius;
                                hit_position.z += dz * radius;
                                battle_apply_attack_hit(self->unk338, actor, &hit_position, self->unk358, self->unk35c, &center,
                                                        (s32)(self->unk394 * self->unk390), 0, 0);
                                s32 hp_gain = actor->last_hp_damage;

                                if (hp_gain > 0)
                                {
                                    hp_gain = -hp_gain;
                                }
                                else
                                {
                                    hp_gain = 0;
                                }

                                s32 mp_gain = actor->last_mp_damage;

                                if (mp_gain > 0)
                                {
                                    mp_gain = -mp_gain;
                                }
                                else
                                {
                                    mp_gain = 0;
                                }

                                Battle2E5850Object6* requests;
                                Battle2E5850Object5* emitter = self->unk480;

                                if (emitter != 0)
                                {
                                    s32 owner = (s32)self->unk338;
                                    requests = emitter->unk00;
                                    requests->unkb30 = drain_position;
                                    requests->unkb90 = 0;
                                    requests->unkb80 = zero_vector;
                                    requests->unkbb0 = owner;
                                    requests->unkbb4 = hp_gain;
                                    requests->unkbb8 = mp_gain;
                                    emitter->unk00->func_slotFC(hp_gain, owner);
                                }
                                else
                                {
                                    lose_hp(self->unk338, hp_gain, 1, 0, 0);
                                    lose_mp(self->unk338, mp_gain, 1, 0, 0);
                                }
                            }
                        }
                    }

                    victim++;
                }

                if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 102.0f))
                {
                    self->unk36c = 3;
                }
            }

            break;
        default:
            Battle2E5850Object5* last_emitter = self->unk480;
            bool has_ended = 0;

            if (last_emitter != 0)
            {
                if (last_emitter->func_slot18() == 0)
                {
                    Battle2E5850Object5* finished_emitter = self->unk480;

                    if (finished_emitter != 0)
                    {
                        finished_emitter->func_slot08(1);
                    }

                    self->unk480 = 0;
                    has_ended = 1;
                }
            }
            else
            {
                has_ended = 1;
            }

            if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && !has_live_particles((Battle3B5CC0Object7*)self->unk290) && has_ended)
            {
                ((Battle2E5850Object7*)self->unk290)->func_slot0C();
            }

            break;
        }

        self->unk368 += D_1B6688;
    }
}

struct Battle2E5D70Object3
{
    u8 unk00[0x78];
    s32 unk78;
};

/**
 * @brief Load the effect and list all actors it can drain.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_makousen_effect(BattleMakousenEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    bool side = (battle_get_side((BattleActor*)(Battle2B9CC0Object2*)self->unk338, (Battle2B9CC0Object2*)self->unk338) & 0xFF) == 0;
    Battle2B9CC0Object2* victim = (Battle2B9CC0Object2*)&self->victims;
    s32 count = 0;
    s32 i;
    Battle2E5D70Object3* manager = (Battle2E5D70Object3*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        void* actor = (void*)(&manager->unk78)[i];

        if (actor != 0 && side == (battle_get_side((BattleActor*)actor, (Battle2B9CC0Object2*)self->unk338) & 0xFF))
        {
            victim->unk00 = (s32)actor;
            count++;
            victim->unk04 = 0;
            victim++;
        }
    }

    self->victim_count = count;
    return 1;
}

struct Battle2E5E60ObjectBase
{
    u8 unk00[0xC];
};

class Battle2E5E60Object : public Battle2E5E60ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Destroy the effect with its particle emitter. */
BattleMakousenEffect::~BattleMakousenEffect()
{
    Battle2E5E60Object* emitter = this->emitter;

    if (emitter != 0)
    {
        emitter->func_slot08(1);
    }

    this->emitter = 0;
}

/**
 * @brief Stop Makousen early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_albel_makousen(BattleAlbelActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 6)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}
