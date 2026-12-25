#include "overlays/3454-00/skills/max_extension.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Hit an actor and fly on.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_max_extension(void* self, s32 origin, void* point, void* hit_actor)
{
    hit_actor_with_effect((Battle3B41F0Object2*)((u8*)self + 0x290), origin, (s32)point, (s32)hit_actor);
    ((u8*)self)[0x39D] = 0;
    ((u8*)self)[0x4FC] = 1;
}

/** @brief Find the node of the fire, once the model exists. */
void BattleMaxExtensionEffect::on_model_created()
{
    N57Owner510text_002DF7D0* effect = (N57Owner510text_002DF7D0*)this;
    ((BattleEffectBody*)this)->BattleEffectBody::on_model_created();
    effect->unk510 = func_473390(effect->unk50, D_3E0DA8);
}

/**
 * @brief Update the flight: spin the fire, raise dust from the ground and stop hitting after a certain distance.
 */
void BattleMaxExtensionEffect::update()
{
    s32 marker;
    FieldVec4A angles;
    FieldVec4A dust_position;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        s32 fire_node = this->fire_node;
        void* node_rotation = (void*)(fire_node + 0x30);

        if (fire_node != 0)
        {
            ((LibVector4*)&angles)->func_004CDA40((LibVector4*)node_rotation);
            float roll = angles.z + 0.3926991f * g_frame_ticks;
            angles.z = roll;

            if (!(roll < 6.2831855f))
            {
                angles.z = roll - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)node_rotation, (float*)&angles);
        }

        func_003C8B30((Battle3C8B30Object4*)this);

        switch (unk36f)
        {
        case 0:
            if (get_motion_marker(&part_set, (float*)&marker))
            {
                set_motion_repeat(&part_set, 1);
                unk36f++;
            }

            break;
        case 1:
            if (!(distance < 2000.0f))
            {
                set_motion_repeat(&part_set, 0);
                can_hit = 0;
                unk36f++;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set) && !has_live_particles((Battle3B5CC0Object7*)&unk290))
            {
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }

        dust_timer -= g_frame_ticks;

        if (dust_timer <= 0.0f)
        {
            dust_timer += 4.0f;
            dust_position = position;
            dust_position.y = get_ground_height(&dust_position);
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&dust_position, 0, 50.0f);
        }
    }
}

/**
 * @brief Stop Max Extension early and fade out its first effect.
 * @param self Actor to work on.
 */
void stop_cliff_max_extension(BattleCliffActor* self)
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

struct Battle2E18D0Object7
{
    u8 unk00[0x8];
};

class Battle2E18D0Object4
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

    u8 unk04[0x5C];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[116];
    Battle2B2050Object* unk264;
    u8 unk268[0x308];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E18D0Object7 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2E18D0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2E18D0Object4* unk20;
    Battle2E18D0Object4* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2E18D0Object2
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
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2E18D0Object4* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x28];
    s32 unk388;
    u8 unk38c[0x8];
    float unk394;
    u8 unk398;
    s8 unk399;
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    FieldVec4A unk460;
    u8 unk470[0x78];
    float unk4e8;
    u8 unk4ec[0x9];
    s8 unk4f5;
    u8 unk4f6[0x3];
    s8 unk4f9;
    u8 unk4fa[0x6];
    s32 unk500;
    u8 unk504[0x10];
    s32 unk514;
};

/**
 * @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets.
 * @param self Actor to work on.
 */
void update_cliff_max_extension(Battle2E18D0Object4* self)
{
    void* shot_data;
    bool has_failed;
    s32 shape_start;
    void* skill_data;
    Battle2B2050Object* hand_node;
    Battle2E18D0Object6 settings;
    FieldVec4A position;
    FieldVec4A velocity;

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

        skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)&self->unk90;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 136.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.083333336f);
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 143.0f))
        {
            Battle2E18D0Object2* shot = (Battle2E18D0Object2*)new (0) BattleMaxExtensionEffect;

            if (shot != 0)
            {
                shot->unk334 = (s32)self->unkb88;
                shot->unk338 = self;
                ((Battle2B2F50Object2*)&shot->unk290)->func_slot2C();
                shot->unk399 = 6;
                shot->unk458 = 0;
                s32 ability = self->unkcdf;
                shot->unk358 = 2;
                shot->unk35c = ability;
                set_flight_homing((Battle3C9A30Object*)&shot->unk460, (s32)0, (Battle3C9A30Object2*)0, (float)0.0f);
                shot->unk4f5 = 1;
                shot->unk298 = 1;
                shot->unk29c = 0x461C4000;
                hand_node = self->unk264;

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                position.x = hand_node->unk9c;
                position.y = hand_node->unkac;
                position.z = hand_node->unkbc;
                position.w = 1.0f;
                shot->unk60 = position;
                shot->unk90 = self->unk90;
                velocity.x = 25.0f;
                velocity.y = 0.1f;
                velocity.z = 36.0f;
                velocity.w = 0.0f;
                shot->unk460 = velocity;
                shot_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
                shape_start = battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)3);
                s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4) - shape_start);
                has_failed = 1;

                if (shape_data != 0)
                {
                    if (shot->func_slot54(battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)2),
                                          battle_get_indexed_entry((BattleIndexedData*)shot_data, (s32)4), shape_data, 1) &
                        0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), shot, 1, 2);

                        if (slot >= 0)
                        {
                            float chain_rate = from_sixteenths(self->func_slotC8());
                            has_failed = 0;
                            shot->unk394 = chain_rate;
                            shot->unk4e8 = 30.0f;
                            shot->unk4f9 = 1;
                            shot->unk350 = 7.0f;
                            shot->unk39a = 2;
                            shot->unk290 = 2;
                            shot->unk294 = slot;
                            shot->unk388 = 0x20;
                            shot->unk398 |= 8;
                        }
                    }
                }

                if (has_failed)
                {
                    shot->func_slot10();
                    func_00121FE0(0);
                }
            }

            self->unk2ec0 = 0;
            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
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
