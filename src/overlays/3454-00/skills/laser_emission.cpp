#include "overlays/3454-00/skills/laser_emission.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2D8420Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x278];
    float unk364;
    u8 unk368[0x4];
    s8 unk36c;
    u8 unk36d[0x30];
    u8 unk39d;
    u8 unk39e;
    u8 unk39f[0xC9];
    Battle2D8420Object2* unk468[1];
};

struct Battle2D8420Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Fade out the beam and its three extra nodes.
 * @param self Beam effect.
 */
void fade_out_laser_emission(Battle2D8420Object* self)
{
    s32 index;
    Battle2D8420Object2* node;
    float opacity;
    float new_opacity;
    fade_out_effect((Battle3B24E0Object6*)self);

    if (self->unk39e != 0)
    {
        self->unk36c = 4;
    }

    index = 0;

    while (index < 3)
    {
        node = self->unk468[index];
        opacity = 1.0f - 0.035714287f * self->unk364;
        opacity = ee_max(opacity, 0.0f);
        new_opacity = ee_min(node->unk22c, opacity);
        index++;
        node->unk22c = new_opacity;
    }

    if (self->unk39d != 0)
    {
        self->unkeb = 0;
        self->unk36c = 5;
    }
}

/**
 * @brief Hit an actor with four times the normal power.
 * @param self Beam effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact.
 * @param actor Actor that was hit.
 */
void hit_actor_with_laser_emission(BattleLaserEmissionEffect* self, void* origin, void* contact_point, void* actor)
{
    battle_apply_attack_hit(self->unk338, actor, contact_point, self->attack_kind, self->attack_index, origin, 256.0f * self->power_rate, 0, 0);
}

struct Battle2D8520Object2
{
    u8 unk00[0x10];
};

/** @brief Find the two ends of the beam and the three nodes that fade with it. */
void BattleLaserEmissionEffect::on_model_created()
{
    Battle2D8520Object2 name;
    BattleLaserEmissionEffect* self = this;
    void* model_scene = self->model;
    self->beam_start_node = (void*)func_00473940(model_scene, (const char*)D_3E0BB0);
    self->beam_end_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)model_scene, (char*)D_3E0C50);

    for (s32 i = 0; i < 3; i++)
    {
        sprintf((char*)&name, (const char*)D_3E0C68, i);
        self->fade_nodes[i] = (void*)func_004737E0((s32)model_scene, &name);
    }
}

struct Battle2D85C0Object
{
    u8 unk00[0x368];
    s32 unk368;
    u8 unk36c;
};

/**
 * @brief End the beam quickly if it has not finished its first hits yet.
 * @param self Beam effect.
 */
void cancel_laser_emission(Battle2D85C0Object* self)
{
    if (self->unk36c < 2)
    {
        self->unk36c = 6;
        self->unk368 = 0;
    }
}

struct Battle2D85E0Object4
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Update the beam: it hits along its line from frame 23 to 35, then around its base from frame 60 to 84, and is released after its last particle.
 */
void BattleLaserEmissionEffect::update()
{
    FieldVec4A beam_start;
    FieldVec4A beam_end;
    FieldVec4A blast_center;

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    switch (this->state)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 23.0f))
        {
            this->state = 1;
            hit_interval = 12.0f;
        }

        break;
    case 1:
        LibTransform* start_transform = (LibTransform*)beam_start_node;

        if (!start_transform->matrix_ready)
        {
            start_transform->update_transform_matrix();
        }

        Battle2B2050Object* start_node = (Battle2B2050Object*)beam_start_node;
        beam_start.x = start_node->unk9c;
        beam_start.y = start_node->unkac;
        beam_start.z = start_node->unkbc;
        beam_start.w = 1.0f;
        LibTransform* end_transform = (LibTransform*)beam_end_node;

        if (!end_transform->matrix_ready)
        {
            end_transform->update_transform_matrix();
        }

        Battle2B2050Object* end_node = (Battle2B2050Object*)beam_end_node;
        beam_end.x = end_node->unk9c;
        beam_end.y = end_node->unkac;
        beam_end.z = end_node->unkbc;
        beam_end.w = 1.0f;
        test_effect_line_hit((Battle3B4C50Object*)&unk290, &beam_start, &beam_start, &beam_end, 3, 12.0f);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 35.0f))
        {
            this->state = 2;
            return;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 60.0f))
        {
            this->state = 3;
            timer = 12.0f;
            return;
        }

        break;
    case 3:
        blast_center = position;
        blast_center.y -= 80.0f;
        test_effect_hit((Battle3B5870Object*)&unk290, &blast_center, 0xF, 8);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 84.0f))
        {
            this->state = 4;
            return;
        }

        break;
    case 4:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->state = 5;
            return;
        }

        break;
    case 5:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    case 6:
        stop_effect_emitters(&unk290);
        float time = timer + g_frame_ticks;
        timer = time;

        if (!(time < 20.0f))
        {
            timer = 20.0f;
            this->state = 5;
            advances_motion = 0;
        }

        s32 index = 0;

        while (index < 3)
        {
            Battle2D85E0Object4* node = (Battle2D85E0Object4*)fade_nodes[index];
            float opacity = node->unk22c;
            opacity = ee_min(opacity, 1.0f - 0.05f * timer);
            index++;
            node->unk22c = opacity;
        }

        break;
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }
}

/** @brief Destroy the object. */
BattleLaserEmissionEffect::~BattleLaserEmissionEffect()
{
}

struct Battle2D89B0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
};

/**
 * @brief Construct the beam effect in its first step.
 * @param self Memory of the effect.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D89B0(Battle2D89B0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160DE0;
    self->unk2a8 = (s32)D_160E04;
    self->unk36c = 0;
    return self;
}

/**
 * @brief Stop Laser Emission: release its sounds and end the beam quickly if it has just started.
 * @param self Maria.
 */
void stop_laser_emission(BattleMariaActor* self)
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
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && effect->state <= 1)
            {
                effect->state = 6;
                effect->timer = 0.0f;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2D8AD0Object5
{
    u8 unk00[0x8];
};

class Battle2D8AD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual u8 func_slotC8();

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2D8AD0Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2D8AD0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2D8AD0Object2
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

    u8 unk04[0x4C];
    Battle2D8AD0Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D8AD0Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
};

struct Battle2D8AD0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion.
 * @param self Maria.
 */
void update_laser_emission_skill(Battle2D8AD0Object4* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (self->unk570)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        Battle2D8AD0Object2* made = (Battle2D8AD0Object2*)new (0) BattleLaserEmissionEffect;
        Battle2D8AD0Object2* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk458 = 0;
            effect->unk50->unk7c = self->unk50;
            effect->unk60 = start_position = self->unk60;
            effect->unk90 = start_rotation = self->unk90;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 effect_slot;
                    void* manager = (void*)(s32)g_battle->app->effects;
                    effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_bonus;
                        effect->unk39a = 2;
                        effect->unk290 = 4;
                        effect->unk294 = effect_slot;
                        self->unk2ec6 = 4;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, 4, effect_slot);
                    }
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
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 300);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
