#include "overlays/3454-00/skills/kikousyou.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/kikousyou_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

struct Battle2492C0Object6;
struct Battle275090Object5;
struct Battle2E38C0Object7;
struct Battle2E41D0Object2;
class Battle2E5FF0Object4;
class Battle2E6C20Object5;
class Battle2E71A0Object4;
class Battle2E78D0Object5;

extern u8 D_3E0E28[];
extern u8 D_3E0E58[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E37F0ObjectBase
{
    u8 unk00[0xC];
};

class Battle2E37F0Object : public Battle2E37F0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Destroy the effect with its burst of sparks. */
BattleKikousyouEffect::~BattleKikousyouEffect()
{
    Battle2E37F0Object* burst = this->burst;

    if (burst != 0)
    {
        if (burst != 0)
        {
            burst->func_slot08(1);
        }

        this->burst = 0;
    }
}

struct Battle2E38C0Object8
{
    u8 unk00[0x8];
};

class Battle2E38C0Object5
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
    void* unk50;
    u8 unk54[0x4];
    Battle2E38C0Object7* unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E38C0Object8 unkda4[1059];
    u8 unk2ebc[0x4];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x30];
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

struct Battle2E38C0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2E38C0Object5* unk20;
    Battle2E38C0Object5* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

class Battle2E38C0Object2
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
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2E38C0Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xC0];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
};

struct Battle2E38C0Object7
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand.
 * @param self Actor to work on.
 */
void update_albel_kikousyou(Battle2E38C0Object5* self)
{
    bool is_loaded;
    void* palm_data;
    s32 shape_data;
    float chain_rate;
    bool has_failed;
    s32 aura_wall;
    s32 slot;
    void* skill_data;
    void* finished_sequencer;
    void* old_sequencer;
    s32 shape_start;
    Battle2B2050Object* node;
    float marker;
    Battle2E38C0Object6 settings;
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        aura_wall = self->unk2efc;

        if (aura_wall != 0)
        {
            is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f02, self->unk2f00, self->unk2f04);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), 300.0f);
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }

        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        void* running_sequencer = (void*)self->unkbb8;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->unkbb8 = 0;
        }

        skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 7));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk08 = 1;
        settings.unk0c = (s32)self->unk60;
        settings.unk30 = 0;
        settings.unk04 = 0;
        settings.unk14 = (s32)self->unk90;
        settings.unk18 = (s32)self->unk50;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 start_effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (start_effect != 0)
        {
            self->unk2ec6 = settings.unk2a;
            self->unk2ec4 = settings.unk28;
            self->unk2ec8 = settings.unk2c;
        }

        self->unk2ec0 = start_effect;
        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 30.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.2f);
            self->unk570++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            self->unk2ec0 = 0;

            if (g_battle->status->phase <= 5)
            {
                Battle2E38C0Object2* palm = (Battle2E38C0Object2*)new (0) BattleKikousyouEffect;

                if (palm != 0)
                {
                    palm->unk334 = (s32)self->unkb88;
                    palm->unk338 = self;
                    ((Battle2B2F50Object2*)&palm->unk290)->func_slot2C();
                    s32 ability = self->unkcdf;
                    palm->unk358 = 2;
                    palm->unk35c = ability;
                    node = (Battle2B2050Object*)func_00473390(self->unk50, D_3E0E28);

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    position.x = node->unk9c;
                    position.y = node->unkac;
                    position.z = node->unkbc;
                    position.w = 1.0f;
                    palm->unk60 = position;
                    palm->unk90 = rotation = self->unk58->unk30;
                    palm_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
                    shape_start = battle_get_indexed_entry((BattleIndexedData*)palm_data, 4);
                    shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)palm_data, 5) - shape_start);
                    palm->unk458 = 0;
                    has_failed = 1;

                    if (shape_data != 0)
                    {
                        if (palm->func_slot54(battle_get_indexed_entry((BattleIndexedData*)palm_data, 2),
                                              battle_get_indexed_entry((BattleIndexedData*)palm_data, 3), shape_data, 1) &
                            0xFF)
                        {
                            slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), palm, 1, 2);

                            if (slot >= 0)
                            {
                                chain_rate = from_sixteenths(self->func_slotC8());
                                has_failed = 0;
                                palm->unk394 = chain_rate;
                                palm->unk290 = 2;
                                palm->unk294 = slot;
                            }
                        }
                    }

                    if (has_failed)
                    {
                        palm->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }

            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
