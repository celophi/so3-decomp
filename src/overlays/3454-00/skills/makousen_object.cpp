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
#include "overlays/3454-00/battle_spark_settings.h"

struct Battle2E5850Object3;

/** @brief Find the two breath models of the effect, once its model exists. */
void BattleMakousenEffect::on_model_created()
{
    this->BattleEffectBody::on_model_created();
    void* model = this->model;
    breath_node = (s32)lib_find_renderable_entry((LibEntryManager*)model, (const char*)D_3E0E90);
    second_breath_node = (s32)lib_find_renderable_entry((LibEntryManager*)model, (const char*)D_3E0EA0);
}

/**
 * @brief Create the particle emitter of the effect. It also shows what is drained from the victims.
 */
void BattleMakousenEffect::create_makousen_particles()
{
    BattleSparkEmitter* emitter = new (0) BattleSparkEmitter;

    if (emitter != 0)
    {
        BattleSparkSettings params;
        emitter->set_default_settings(&params);
        params.position = position;
        params.position.y -= 150.0f;
        particle_position = params.position;
        params.position_range.y = -0.5f;
        params.emission_flags = 0x40;
        params.color.x = 112.0f;
        params.color.y = 80.0f;
        params.color.z = 128.0f;
        params.color.w = 128.0f;
        params.emission_rate = 1.0f;
        params.primitive = 3;
        params.start_radius = 0;
        params.image_file = g_battle->app->effect_textures->get_texture();
        params.image_index = 0xB;
        params.velocity.x = 10.0f;
        params.velocity.y = 0.2f;
        params.velocity.z = 30.0f;
        params.spin_speed.x = 0.008726646f;
        params.spin_speed.y = 0.0038397243f;
        params.spin_speed.z = 0.48869219f;
        params.alpha_speed = 50.0f;
        params.alpha_acceleration = 300.0f;
        params.width = 2.5f;
        params.height = 2.5f;
        params.trail_kind = 3;
        params.trail_step = 1.0f;
        params.spark_count = 30;
        params.trail_length = 1;
        params.tail_line.start_color.x = 80.0f;
        params.tail_line.start_color.y = 80.0f;
        params.tail_line.start_color.z = 128.0f;
        params.tail_line.start_color.w = 96.0f;
        params.tail_line.end_color.x = 80.0f;
        params.tail_line.end_color.y = 80.0f;
        params.tail_line.end_color.z = 128.0f;
        params.tail_line.end_color.w = 0;
        params.tail_line.start_width = 3.0f;
        params.tail_line.end_width = 2.0f;
        params.tail_line.point_count = 20;
        params.tail_line.has_opacity = 1;
        params.tail_line.scales_with_distance = 0;
        params.tail_line.pause_mask = 0;
        params.has_tail_lines = 1;
        params.flies_to_target = 1;

        if (emitter->create_model(&params) == 0)
        {
            delete emitter;

            emitter = 0;
            FlushCache(0);
        }
    }

    this->emitter = (Battle2E5E60Object*)emitter;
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
    BattleSparkEmitter* unk480;
    Battle2E5850Object11 unk484[1];
    u8 unk48c[0x38];
    s32 unk4c4;
};

struct Battle2E5850Object3
{
    u8 unk00[0x7D4];
    float unk7d4;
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
        ((BattleEffect*)self)->BattleEffect::update();

        for (s32 i = 0; i < 2; i++)
        {
            Battle2E5850Object3* smoke = self->unk460[i];

            if (smoke != 0)
            {
                float phase = self->unk468[i] + g_frame_ticks * D_1B6140[i];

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
                ((BattleMakousenEffect*)self)->create_makousen_particles();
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
                    float delay = victim->unk04 - g_frame_ticks;
                    victim->unk04 = delay;

                    if (delay <= 0.0f && (u32)((u8)resident_next_random_word() & 0xFF) <= 0x1F)
                    {
                        victim->unk04 = 35.0f;
                        BattleActor* actor = victim->unk00;

                        if (!actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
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
                                BattleSparkEmitter* emitter = self->unk480;

                                if (emitter != 0)
                                {
                                    s32 owner = (s32)self->unk338;
                                    requests = (Battle2E5850Object6*)emitter->model;
                                    requests->unkb30 = drain_position;
                                    requests->unkb90 = 0;
                                    requests->unkb80 = zero_vector;
                                    requests->unkbb0 = owner;
                                    requests->unkbb4 = hp_gain;
                                    requests->unkbb8 = mp_gain;
                                    ((Battle2E5850Object6*)emitter->model)->func_slotFC(hp_gain, owner);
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
            BattleSparkEmitter* last_emitter = self->unk480;
            bool has_ended = 0;

            if (last_emitter != 0)
            {
                if (last_emitter->has_live_cells() == 0)
                {
                    BattleSparkEmitter* finished_emitter = self->unk480;

                    delete finished_emitter;

                    self->unk480 = 0;
                    has_ended = 1;
                }
            }
            else
            {
                has_ended = 1;
            }

            if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && !((BattleEffectOwner*)self->unk290)->has_live_particles() && has_ended)
            {
                ((Battle2E5850Object7*)self->unk290)->func_slot0C();
            }

            break;
        }

        self->unk368 += g_frame_ticks;
    }
}

struct Battle2E5D70Object3
{
    u8 unk00[0x78];
    s32 unk78;
};

/**
 * @brief Load the effect and list all actors it can drain.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleMakousenEffect::load_makousen_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    bool side = (battle_get_side((BattleActor*)(Battle2B9CC0Object2*)attacker, (Battle2B9CC0Object2*)attacker) & 0xFF) == 0;
    Battle2B9CC0Object2* victim = (Battle2B9CC0Object2*)&victims;
    s32 count = 0;
    s32 i;
    Battle2E5D70Object3* manager = (Battle2E5D70Object3*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        void* actor = (void*)(&manager->unk78)[i];

        if (actor != 0 && side == (battle_get_side((BattleActor*)actor, (Battle2B9CC0Object2*)attacker) & 0xFF))
        {
            victim->unk00 = (s32)actor;
            count++;
            victim->unk04 = 0;
            victim++;
        }
    }

    victim_count = count;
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
 */
void BattleAlbelActor::stop_albel_makousen()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 6)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}
