#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel_object.h"

class Battle2B2050Object;
struct Battle2BF720Object2;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2C04B0Object2;
class Battle2C04B0Object4;
class Battle2C04B0Object6;

float func_004CCBE0(void* object0, void* object1);

struct Battle2C03B0Object
{
    u8 unk00[0x240];
    s8 unk240;
};

struct Battle2C03B0Object2
{
    u8 unk00[0x480];
    s8 unk480;
};

struct Battle2C03B0Object3
{
    u8 unk00[0x480];
    s8 unk480;
};

/**
 * @brief Tell the fish, the ball and the bee to leave, and forget them.
 * @param self Roger.
 */
void end_tri_funnel(BattleRogerActor* self)
{
    Battle2C03B0Object* fish = self->tri_funnel_fish;

    if (fish != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->tri_funnel_fish_pool, self->tri_funnel_fish_slot,
                                                 self->tri_funnel_fish_serial);

        if (is_loaded)
        {
            fish->unk240 = 1;
        }
    }

    Battle2C03B0Object2* ball = self->tri_funnel_ball;

    if (ball != 0)
    {
        bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->tri_funnel_ball_pool, self->tri_funnel_ball_slot,
                                                  self->tri_funnel_ball_serial);

        if (is_loaded2)
        {
            ball->unk480 = 1;
        }
    }

    Battle2C03B0Object3* bee = self->tri_funnel_bee;

    if (bee != 0)
    {
        bool is_loaded3 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->tri_funnel_bee_pool, self->tri_funnel_bee_slot,
                                                  self->tri_funnel_bee_serial);

        if (is_loaded3)
        {
            bee->unk480 = 1;
        }
    }

    self->tri_funnel_fish = 0;
    self->tri_funnel_fish_pool = -1;
    self->tri_funnel_fish_slot = -1;
    self->tri_funnel_fish_serial = -1;
    self->tri_funnel_ball = 0;
    self->tri_funnel_ball_pool = -1;
    self->tri_funnel_ball_slot = -1;
    self->tri_funnel_ball_serial = -1;
    self->tri_funnel_bee = 0;
    self->tri_funnel_bee_pool = -1;
    self->tri_funnel_bee_slot = -1;
    self->tri_funnel_bee_serial = -1;
}

struct Battle2C04B0Object11
{
    u8 unk00[0x8];
};

class Battle2C04B0Object8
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

    virtual s32 func_slot6C(s32 value0);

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

    u8 unk04[0x8C];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[40];
    Battle2B2050Object* unk218;
    u8 unk21c[0x354];
    u8 unk570;
    u8 unk571[0x647];
    s32 unkbb8;
    u8 unkbbc[0x104];
    s32 unkcc0;
    u8 unkcc4[0xD];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2C04B0Object11 unkda4[1066];
    u8 unk2ef4[0x4];
    Battle2BF720Object9 unk2ef8[10];
    Battle2C04B0Object2* unk2f70;
    s16 unk2f74;
    s16 unk2f76;
    s32 unk2f78;
    Battle2C04B0Object4* unk2f7c;
    s16 unk2f80;
    s16 unk2f82;
    s32 unk2f84;
    Battle2C04B0Object6* unk2f88;
    s16 unk2f8c;
    s16 unk2f8e;
    s32 unk2f90;
    u8 unk2f94[0x50];
    float unk2fe4;
};

class Battle2C04B0Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    Battle2C04B0Object8* unk174;
    Battle2C04B0Object8* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0xC];
    s8 unk1ac;
    u8 unk1ad[0x27];
    float unk1d4;
    u8 unk1d8[0xA];
    s8 unk1e2;
    u8 unk1e3[0x4D];
    s32 unk230;
    u8 unk234[0x4];
    s32 unk238;
    float unk23c;
    s8 unk240;
    u8 unk241[0x3];
    s32 unk244;
    u8 unk248[0x8];
    s32 unk250;
    s8 unk254;
};

class Battle2C04B0Object4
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
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle2C04B0Object8* unk334;
    Battle2C04B0Object8* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xCD];
    s32 unk470;
    u8 unk474[0x4];
    s32 unk478;
    float unk47c;
    s8 unk480;
    u8 unk481[0x3];
    s32 unk484;
    u8 unk488[0x8];
    FieldVec4A unk490;
    s32 unk4a0;
};

class Battle2C04B0Object6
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
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle2C04B0Object8* unk334;
    Battle2C04B0Object8* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xCD];
    s32 unk470;
    u8 unk474[0x4];
    float unk478;
    float unk47c;
    s8 unk480;
    u8 unk481[0x3];
    s32 unk484;
};

/**
 * @brief Update the ability that sends out the fish, the ball and the bee. They stay for 5 to 12 seconds, depending on the level.
 * @param actor Roger.
 */
void update_tri_funnel(void* actor)
{
    float duration;
    Battle2C04B0Object2* fish;
    Battle2C04B0Object4* ball;
    bool has_failed;
    bool has_failed2;
    Battle2C04B0Object6* bee;
    s32 i;
    bool has_failed3;
    void* manager;
    Battle2BF720Object2* old_effect;
    Battle2B2050Object* hand_node;
    Battle2C04B0Object8* self = (Battle2C04B0Object8*)actor;
    void* record;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A rotation;
    FieldVec4A size;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        for (i = 0; i < 10; i++)
        {
            old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 0;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unkcc0 = 0;
        void* sequencer2 = (void*)self->unkbb8;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (s32)battle_start_sequencer(
            self,
            (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)0xC));
        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->unk570 = step + 1;
            return;
        }

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 58.0f))
        {
            self->unk570++;
            s32 level = self->func_slot6C(0x5C);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                duration = 0.0f;
                break;
            case 3:
            case 2:
            case 1:
                duration = 300.0f;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                duration = 480.0f;
                break;
            default:
                duration = 720.0f;
                break;
            }

            record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            hand_node = self->unk218;

            if (hand_node->unk61 == 0)
            {
                hand_node->func_slot60();
            }

            position.x = hand_node->unk9c;
            position.y = hand_node->unkac;
            position.z = hand_node->unkbc;
            position.w = 1.0f;
            rotation = self->unk90;
            func_004CCBE0(&rotation, &forward);
            size.x = 1.5f;
            size.y = 1.5f;
            size.z = 1.5f;
            size.w = 1.0f;
            manager = g_battle->app->effects;
            Battle2C04B0Object2* new_fish = (Battle2C04B0Object2*)new (0) BattleTriFunnelFish;
            fish = new_fish;

            if (fish != 0)
            {
                fish->unk174 = self;
                fish->unk178 = self;
                ((Battle2B2F50Object2*)&fish->unkd0)->func_slot2C();
                has_failed = 1;
                s32 index = self->unkcdf;
                fish->unk198 = 2;
                fish->unk19c = index;
                fish->unk60 = position;
                fish->unkf0 = forward;
                fish->unk1e2 = 0;
                fish->unk90 = rotation;
                fish->unk230 = (s32)record;
                fish->unk70 = size;
                fish->unk23c = duration;

                if (fish->func_slot50(battle_get_indexed_entry((BattleIndexedData*)record, (s32)4), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, fish, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        fish->unk1d4 = chain_rate;
                        fish->unkd0 = 2;
                        fish->unkd4 = slot;
                        self->unk2f76 = 2;
                        self->unk2f74 = slot;
                        self->unk2f78 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot);
                    }
                }

                if (has_failed)
                {
                    fish->func_slot10();
                    fish = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2f70 = fish;
            Battle2C04B0Object4* new_ball = (Battle2C04B0Object4*)new (0) BattleTriFunnelBall;
            ball = new_ball;

            if (ball != 0)
            {
                ball->unk334 = self;
                ball->unk338 = self;
                ((Battle2B2F50Object2*)&ball->unk290)->func_slot2C();
                has_failed2 = 1;
                s32 index = self->unkcdf;
                ball->unk358 = 2;
                ball->unk35c = index;
                ball->unk60 = position;
                ball->unk490 = position;
                ball->unk2b0 = forward;
                ball->unk3a2 = 0;
                ball->unk90 = rotation;
                ball->unk470 = (s32)record;
                ball->unk70 = size;
                ball->unk47c = duration;

                if (ball->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0),
                                      battle_get_indexed_entry((BattleIndexedData*)record, (s32)1), 0, 0) &
                    0xFF)
                {
                    s32 slot2 = battle_add_effect((Battle243E90Object3*)manager, ball, (s32)1, (s32)2);

                    if (slot2 >= 0)
                    {
                        float chain_rate2 = from_sixteenths(self->func_slotC8());
                        has_failed2 = 0;
                        ball->unk394 = chain_rate2;
                        ball->unk290 = 2;
                        ball->unk294 = slot2;
                        self->unk2f82 = 2;
                        self->unk2f80 = slot2;
                        self->unk2f84 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot2);
                    }
                }

                if (has_failed2)
                {
                    ball->func_slot10();
                    ball = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2f7c = ball;
            Battle2C04B0Object6* new_bee = (Battle2C04B0Object6*)new (0) BattleTriFunnelBee;
            bee = new_bee;

            if (bee != 0)
            {
                bee->unk334 = self;
                bee->unk338 = self;
                ((Battle2B2F50Object2*)&bee->unk290)->func_slot2C();
                has_failed3 = 1;
                s32 index = self->unkcdf;
                bee->unk358 = 2;
                bee->unk35c = index;
                bee->unk60 = position;
                bee->unk2b0 = forward;
                bee->unk3a2 = 0;
                bee->unk90 = rotation;
                bee->unk470 = (s32)record;
                bee->unk70 = size;
                bee->unk47c = duration;

                if (bee->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), battle_get_indexed_entry((BattleIndexedData*)record, (s32)3),
                                     0, 0) &
                    0xFF)
                {
                    s32 slot3 = battle_add_effect((Battle243E90Object3*)manager, bee, (s32)1, (s32)2);

                    if (slot3 >= 0)
                    {
                        float chain_rate3 = from_sixteenths(self->func_slotC8());
                        has_failed3 = 0;
                        bee->unk394 = chain_rate3;
                        bee->unk290 = 2;
                        bee->unk294 = slot3;
                        self->unk2f8e = 2;
                        self->unk2f8c = slot3;
                        self->unk2f90 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot3);
                    }
                }

                if (has_failed3)
                {
                    bee->func_slot10();
                    bee = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2f88 = bee;
            self->unk2fe4 = 30.0f + duration;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer3 = (void*)self->unkbb8;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
