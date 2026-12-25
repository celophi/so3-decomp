#include "overlays/3454-00/enemies/dragoon.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/magic_charge_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleDragoonActor;
class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle2647C0Object3;
struct Battle270480Object4;
struct Battle361930Object2;
struct Battle361A40Object12;
class Battle361A40Object17;
struct Battle361A40Object18;
class Battle361A40Object2;
class Battle361A40Object3;
class Battle362470Object;
class Battle3626D0Object14;
class Battle362F20Object;
class Battle363130Object;
struct Battle3634B0Object3;
struct Battle3634B0Object4;
class Battle3634B0Object5;
struct Battle3638F0Object2;
class Battle363E00Object2;
class Battle363E00Object3;
struct Battle364290Object3;
class Battle364780Object2;
class Battle364B30Object;
class Battle364DD0Object;
struct Battle364E70Object2;
struct Battle364E70Object4;
struct Battle364E70Object5;
class Battle364E70Object6;
struct Battle364E70Object7;
class Battle3651C0Object3;
struct Battle3A1B60Object2;
struct Battle3A1C20Object2;
struct Battle3A3460Object2;

extern u8 D_3E1370[];
extern u8 D_3E1390[];
extern u8 D_3E13A0[];
extern u8 D_3E13B0[];
extern u8 D_3E13C0[];
extern u8 D_3E13D0[];
extern float D_3E13E0[];
extern u8 D_3E13F0[];
extern u8 D_3E1400[];
extern u8 D_3E1410[];
extern u8 D_3E1420[];
extern u8 D_3E1430[];
extern u8 D_3E1440[];
extern u8 D_3E1450[];
extern u8 D_3E1460[];
extern float D_3E1470[];
extern float D_3E1490[];
extern u8 D_3E14B0[];
extern u8 D_3E14D0[];
extern u8 D_3E14F0[];
extern u8 D_3E1530[];
extern u8 D_3E1540[];
extern u8 D_3E1558[];
extern u8 D_3E1570[];
extern u8 D_3E1580[];
extern u8 D_3E1590[];
extern u8 D_3E15A0[];
extern u8 D_3E3F08[];

s32 func_0010CAA0(s32 value0);

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle361930Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle361930Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDragoonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/**
 * @brief Start a breath and store it in one of the two slots.
 * @param self Enemy that acts.
 * @param record Numbers of the settings, the texture and the sequence.
 * @param slot Slot 0, or 1 for the one that distorts the picture.
 */
void start_dragoon_breath(BattleDragoonActor* self, Battle361930Object2* record, s32 slot)
{
    Battle361930Object3 settings;
    BattleIndexedData* records = &self->effect_records;
    s32 node = (s32)self->control_joint3;
    memcpy(&settings, (void*)battle_get_indexed_entry(records, record->unk00), 0x160);

    if (slot == 0)
    {
        settings.unkb8 = battle_get_indexed_entry(records, record->unk04);
    }
    else
    {
        settings.unkb8 = get_effect_texture(g_battle->app->clut_changer);
    }

    settings.unk124 = self;
    settings.unk128 = 1;
    settings.unk12c = self->action;
    void* breath = battle_create_breath(self, &settings, node, 1, 1, 0.0f);

    if (breath != 0)
    {
        s32 sequence_index = record->unk08;

        if (sequence_index >= 0)
        {
            start_breath_sequencer((Battle3B6630Object*)breath, (void*)battle_get_indexed_entry(records, sequence_index));
        }
    }

    self->breaths[slot] = (BattleObject*)breath;
}

struct Battle361A40Object16
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    Battle27C5C0Object* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[156];
    ResidentSoundEmitter* unk28c;
    u8 unk290[0x2B1];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    union
    {
    u8 unk542;
    BattleFlagBits unk542_bits;
    };
    u8 unk543[0x1E];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x4F];
    s32 unk5c0;
    s32 unk5c4;
    u8 unk5c8[0x16C];
    float unk734;
    float unk738;
    u8 unk73c[0x44C];
    BattleActor* unkb88;
    u8 unkb8c[0x14];
    Battle361A40Object3* unkba0;
    u8 unkba4[0x54];
    Battle361A40Object18* unkbf8[50];
    u8 unkcc0[8912];
    s32 unk2f90;
    Battle361A40Object2* unk2f94;
    u8 unk2f98[0x4];
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle361A40Object12* unk2fb0;
    u8 unk2fb4[12];
    s32 unk2fc0;
    u8 unk2fc4[0xC];
    FieldVec4A unk2fd0;
    FieldVec4A unk2fe0;
    float unk2ff0;
};

class Battle361A40Object2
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
};

class Battle361A40Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x40];
    s32 unk5c;
    u8 unk60[0x6];
    s8 unk66;
    s8 unk67;
};

struct Battle361A40Object18
{
    u8 unk00[0x20];
    u8 unk20[8];
    u8 unk28[8];
    u8 unk30[36];
    u16 unk54;
};

struct Battle361A40Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle361A40Object24
{
    u8 unk00[0xC];
};

struct Battle361A40Object5
{
    Battle361A40Object24 unk00[1];
};

extern Battle361A40Object5 D_3E1510[];

struct Battle361A40Object6
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle361A40Object7
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle361A40Object8
{
    u8 unk0[0x2];
    u16 unk2;
    u16 unk04;
};

struct Battle361A40Object9
{
    s32 unk00;
};

class Battle361A40Object17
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle361A40Object11
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle361A40Object12
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x19C];
    u8 unk1f0[332];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
    u8 unk3ab[0x245];
    s32 unk5f0;
};

struct Battle361A40Object13
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle361A40Object20
{
    u8 unk00[0x18];
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Run skill 3. One kind casts: it breathes a charge and starts a spell on a random character. The other jumps on the target.
 */
void BattleDragoonActor::update_skill_3()
{
    Battle361A40Object16* self = (Battle361A40Object16*)this;
    s32 candidate_count;
    s32 i;
    BattleCharacterManager* characters;
    Battle361A40Object8* window_timing;
    void* actor;
    Battle361A40Object12* attack2;
    Battle361A40Object9* next_candidate;
    Battle361A40Object12* attack;
    Battle361A40Object3* new_charge;
    Battle361A40Object4* breath_timing;
    Battle361A40Object8* sound_timing;
    Battle361A40Object6* charge_timing;
    Battle361A40Object7* breath_end_timing;
    Battle361A40Object8* charge_end_timing;
    Battle361A40Object17* target_node;
    Battle361A40Object11* strike_timing;
    Battle361A40Object13* strike_end_timing;
    Battle361A40Object18* action_data;
    s32 chosen[2];
    s32 candidates[3];

    Battle361A40Object20 direction;

    if (g_battle->status->phase >= 5)
    {
        Battle361A40Object2* breath = self->unk2f94;

        if (breath != 0)
        {
            breath->func_slot28();
            self->unk2f94 = 0;
        }

        self->unk570 = 100;
        Battle361A40Object3* charge = self->unkba0;

        if (charge != 0)
        {
            end_magic_charge((Battle3A1B60Object2*)charge);
            self->unkba0 = 0;
        }
    }

    if (self->unk2f90 >> 4 == 0)
    {
        switch (self->unk570)
        {
        case 0:
            self->unk2fc0 = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E15A0, (Battle27BD10Object4*)&self->unk60,
                                                           (Battle27BD10Object5*)self->unk90, self->unk50, (Battle27BD10Object6*)self->unk2fb4, (float)0.0f);
            self->unk570++;
            break;
        case 1:
            breath_timing = (Battle361A40Object4*)self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)breath_timing->unk02))
            {
                start_dragoon_breath((BattleDragoonActor*)self, (Battle361930Object2*)((void*)((s32)D_3E1510 + (self->unk2f90 >> 4) * 0xC)), 0);
                self->unk570++;
            }

            get_direction_between_nodes(self, self->unk58, (Battle27C5C0Object2*)self->unkb88->sound_emitter, (FieldVec4A*)&direction);
            battle_actor_turn_to((BattleActor*)self, &direction, 0.5f);
            break;
        case 2:
            charge_timing = (Battle361A40Object6*)self->unkbf8[self->unk561]->unk28;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)charge_timing->unk02))
            {
                new_charge = (Battle361A40Object3*)func_00100AC0(0x68, 0);

                if (new_charge != 0)
                {
                    new_charge = (Battle361A40Object3*)(s32)func_003A3460((Battle3A3460Object2*)new_charge, (BattleActor*)self);
                }

                if (new_charge != 0)
                {
                    new_charge->unk5c = 0x3D088889;
                    new_charge->unk66 = 0;
                    new_charge->unk67 = 0;
                    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), new_charge, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        new_charge->unk14 = 2;
                        new_charge->unk18 = slot;
                    }
                    else if (new_charge != 0)
                    {
                        new_charge->func_slot10();
                        new_charge = 0;
                    }
                }

                self->unkba0 = new_charge;
                self->unk570++;
            }

            break;
        case 3:
            breath_end_timing = (Battle361A40Object7*)self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)breath_end_timing->unk04))
            {
                Battle361A40Object2* breath2 = self->unk2f94;

                if (breath2 != 0)
                {
                    breath2->func_slot28();
                    self->unk2f94 = 0;
                    Battle361A40Object3* charge2 = self->unkba0;

                    if (charge2 != 0)
                    {
                        release_magic_charge((Battle3A1C20Object2*)charge2);
                    }
                }

                self->unk570++;
            }

            break;
        case 4:
            charge_end_timing = (Battle361A40Object8*)self->unkbf8[self->unk561]->unk28;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)charge_end_timing->unk04))
            {
                Battle361A40Object3* charge3 = self->unkba0;

                if (charge3 != 0)
                {
                    end_magic_charge((Battle3A1B60Object2*)charge3);
                    self->unkba0 = 0;
                }

                if (self->unk2fa0 < 0)
                {
                    candidate_count = 0;
                    i = 0;
                    next_candidate = (Battle361A40Object9*)candidates;
                    characters = g_battle->app->characters;

                    do
                    {
                        actor = (void*)(s32)characters->actors[0];

                        if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0 && !battle_actor_is_down((BattleActor*)actor) &&
                            !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            next_candidate->unk00 = (s32)actor;
                            candidate_count++;
                            next_candidate++;
                        }

                        i++;
                        characters = (BattleCharacterManager*)((u8*)characters + 4);
                    } while (i < 0xB);

                    chosen[0] = candidates[func_0010CAA0(candidate_count)];
                    self->unk2fa0 = start_magic((Battle2647C0Object3*)(g_battle->app->magic), 1, self, chosen, 1,
                                                (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, (s32)0x1A), 0);
                }

                self->unk570++;
            }

            break;
        }
    }
    else
    {
        switch (self->unk570)
        {
        case 0:
            u32 roll = battle_random();
            s32 voice = 0x15AB;

            if ((roll & 0xFF) <= 0x7F)
            {
                voice = 0x15AA;
            }

            battle_enemy_play_voice((BattleEnemyActor*)self, voice);

            self->unk541_bits.touches_ground = 1;

            self->unk542_bits.ignores_invincibility = 1;

            self->unk542_bits.overrides_silent_hit = 1;
            *(s32*)&self->unk734 = 0;
            self->unk738 = 150.0f;
            self->unk5c0 = 0x20;
            self->unk5c4 = 0;
            target_node = (Battle361A40Object17*)self->unkb88->body_joint;

            if (target_node->unk61 == 0)
            {
                target_node->func_slot60();
            }

            self->unk2fe0.x = target_node->unk9c;
            self->unk2fe0.y = target_node->unkac;
            self->unk2fe0.z = target_node->unkbc;
            self->unk2fe0.w = 1.0f;
            self->unk570++;
            break;
        case 1:
            strike_timing = (Battle361A40Object11*)self->unkbf8[self->unk561]->unk30;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)strike_timing->unk02))
            {
                self->unk2fb0 = (Battle361A40Object12*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E1570, (s32)4,
                                                                                       (Battle27BF90Object7*)&self->unk60, (Battle27BF90Object8*)self->unk90,
                                                                                       self->unk50, (Battle27BF90Object9*)&self->unk2fa4, (float)40.0f);
                resident_sound_play_at(g_sound, 0x206, self->unk28c, 0, 0, 0x7F, 0);
                self->unk2f9c = 0;
                self->unk570++;
            }

            break;
        case 2:
            strike_end_timing = (Battle361A40Object13*)self->unkbf8[self->unk561]->unk30;

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)strike_end_timing->unk04))
            {
                self->unk2fb0 = (Battle361A40Object12*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E1580, (s32)4,
                                                                                       (Battle27BF90Object7*)&self->unk60, (Battle27BF90Object8*)self->unk90,
                                                                                       self->unk50, (Battle27BF90Object9*)&self->unk2fa4, (float)40.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
                {
                    self->unk2fa4 = -1;
                    self->unk2fa8 = -1;
                    self->unk2fac = -1;
                    self->unk2fb0 = 0;
                }

                attack = self->unk2fb0;

                if (is_other_object(attack, 0) != 0)
                {
                    attack->unk3aa = 1;
                    attack->unk33c = func_00473390(attack->unk50, D_3E3AE8);
                    attack2 = self->unk2fb0;
                    action_data = self->unkbf8[self->unk561];
                    window_timing = (Battle361A40Object8*)action_data->unk28;
                    set_attack_windows_enabled((Battle3C8350Object*)attack2, 0);
                    attack2->unk5f0 = 0;
                    add_attack_window((Battle3C8390Object2*)self->unk2fb0, (s8)8, (float)(u32)window_timing->unk2, (float)(u32)window_timing->unk04);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->unk2fb0, 0, action_data->unk54);
                }

                self->unk734 = 30.0f;
                self->unk738 = 60.0f;
                self->unk5c0 = 0x20;
                self->unk5c4 = 0;
                self->unk570++;
            }
            else if (self->unk2f9c == 1)
            {
                self->unk2fd0 = self->unkb88->position;
                self->unk2fe0 = self->unk60;
                self->unk2ff0 = battle_get_part_frame((BattlePartSet*)self->unk1f0);
                self->unk2f9c++;
            }

            break;
        case 3:
            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
            {
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = -1;
                self->unk2fb0 = 0;
            }

            Battle361A40Object12* attack3 = self->unk2fb0;

            if (is_other_object(attack3, 0) != 0)
            {
                sound_timing = (Battle361A40Object8*)self->unkbf8[self->unk561]->unk28;

                if (!(battle_get_part_frame((BattlePartSet*)attack3->unk1f0) < (float)(u32)sound_timing->unk2))
                {
                    resident_sound_play_at(g_sound, 0x209, self->unk28c, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x20C, self->unk28c, 0, 0, 0x7F, 0);
                    self->unk570++;
                }
            }
            else
            {
                self->unk570++;
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

class Battle362470Object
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
};

struct Battle362470Object5
{
    u8 unk00[0x10];
};

/** @brief Run skill 2: breathe with two breaths while the hit window is open and turn to the target. */
void BattleDragoonActor::update_skill_2()
{
    Battle362470Object5 direction;

    if (g_battle->status->phase >= 5)
    {
        for (s32 i = 0; i < 2; i++)
        {
            Battle362470Object* breath = (Battle362470Object*)breaths[i];

            if (breath != 0)
            {
                breath->func_slot28();
                breaths[i] = 0;
            }
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (variant >> 4 == 1)
        {
            battle_enemy_play_voice(this, 0x15A6);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            s32 record_offset = (variant >> 4) * 0xC;
            start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)D_3E14D0 + record_offset)), 0);
            start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)D_3E14F0 + record_offset)), 1);
            action_step++;
        }

        get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)this->target->sound_emitter, (FieldVec4A*)&direction);
        battle_actor_turn_to(this, &direction, 0.5f);
        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            for (s32 j = 0; j < 2; j++)
            {
                Battle362470Object* breath2 = (Battle362470Object*)breaths[j];

                if (breath2 != 0)
                {
                    breath2->func_slot28();
                    breaths[j] = 0;
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle3626D0Bits541
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 4;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

class Battle3626D0Object14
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

    virtual float func_slot38(s32 value0, s32 value1);
};

struct Battle3626D0Object9
{
    u8 unk00[0x298];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x256];
    s8 unk4f6;
};

/**
 * @brief Run skill 1. One kind leaps and hits the ground after it touched someone, the other sends two waves over the ground.
 */
void BattleDragoonActor::update_skill_1()
{
    FieldVec4A impact;
    FieldVec4A effect_position;
    FieldVec4A wave_start;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    if (variant >> 4 == 0)
    {
        switch (action_step)
        {
        case 0:
            unk541_bits.touches_ground = 1;
            unk542_bits.ignores_invincibility = 1;
            unk542_bits.overrides_silent_hit = 1;
            *(s32*)&knockback_forward = 0;
            knockback_up = 97.0f;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                resident_sound_play_at(g_sound, 0x248, sound_emitter, 0, 0, 0x7F, 0);
                strike_step = 0;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                action_step = 100;
            }
            else if (strike_step != 0)
            {
                action_step++;
            }

            break;
        case 3:
            BattleActionTiming* impact_timing = (BattleActionTiming*)((s32)action_data[action] + 0x30);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)impact_timing->start_frame))
            {
                impact = position;
                impact.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1590, 4,
                                                                                            (Battle27BF90Object7*)&impact, (Battle27BF90Object8*)&rotation,
                                                                                            (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
                {
                    this->attack.slot = -1;
                    this->attack.serial = -1;
                    this->attack.pool = -1;
                    this->attack.object = 0;
                }

                BattleGeneralAttack* attack = this->attack.object;

                if (is_other_object(attack, 0) != 0)
                {
                    attack->shape_follows_node = 1;
                    attack->shape_node = (void*)func_00473390(attack->model, D_3E3860);
                }

                knockback_forward = 80.0f;
                *(s32*)&knockback_up = 0;
                knockback_power = (void*)0x20;
                knockback_resistance = 0;
                action_step++;
            }

            break;
        case 4:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            if (is_other_object(this->attack.object, 0) != 0)
            {
                BattleActionTiming* sound_timing = (BattleActionTiming*)((s32)action_data[action] + 0x30);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 30.0f + (float)(u32)sound_timing->start_frame))
                {
                    resident_sound_play_at(g_sound, 0x209, body_joint, 0, 0, 0x7F, 0);
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }
    }
    else
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
            u32 roll = battle_random();
            s32 voice = 0x15A8;

            if ((roll & 0xFF) <= 0x7F)
            {
                voice = 0x15A7;
            }

            battle_enemy_play_voice(this, voice);
            action_step++;
            break;
        case 1:
            BattleActionTiming* effect_timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)effect_timing->start_frame))
            {
                effect_position = position;
                effect_position.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E1558, (Battle27BD10Object4*)&effect_position,
                                                                         (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&effect.slot, 0.0f);
                action_step++;
            }

            break;
        case 2:
        case 3:
            BattleActionTiming* wave_timing = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (step == 2)
            {
                if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)wave_timing->start_frame)
                {
                    goto block_63;
                }

                goto block_69;
            }

        block_63:

            if (action_step == 3)
            {
                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)wave_timing->end_frame))
                {
                block_69:
                    wave_start = position;
                    wave_start.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                    wave_start.y -= 20.0f;
                    Battle3626D0Object9* wave = (Battle3626D0Object9*)battle_enemy_create_flight(
                        (Battle27B490Object5*)this, (Battle27B490Object6*)D_3E1540, 2000.0f, (Battle27B490Object7*)&wave_start, (Battle27B490Object8*)&rotation,
                        (const FieldVec4A*)D_3E1530, 0);

                    if (wave != 0)
                    {
                        wave->unk298 = 2;
                        wave->unk29c = 0x3F977777;
                        wave->unk4f6 = 0;
                        resident_sound_play_at(g_sound, 0x209, body_joint, 0, 0, 0x7F, 0);
                    }

                    action_step++;
                }
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleDragoonActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        resident_sound_play_at(g_sound, 0x248, sound_emitter, 0, 0, 0x7F, 0);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle362F20Object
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
};

struct Battle362F20Object6
{
    u8 unk00[0xC];
};

struct Battle362F20Object3
{
    Battle362F20Object6 unk00[1];
};

/** @brief Run a normal attack. Attack 0 plays a sound, attack 6 breathes while the hit window is open. */
void BattleDragoonActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        Battle362F20Object* breath = (Battle362F20Object*)breaths[0];

        if (breath != 0)
        {
            breath->func_slot28();
            breaths[0] = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            resident_sound_play_at(g_sound, 0x248, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)((Battle362F20Object3*)D_3E14B0) + (variant >> 4) * 0xC)), 0);
                action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
            {
                Battle362F20Object* breath2 = (Battle362F20Object*)breaths[0];

                if (breath2 != 0)
                {
                    breath2->func_slot28();
                    breaths[0] = 0;
                }

                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

class Battle363130Object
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
};

/**
 * @brief Handle a state change: drop the fixed knockback, the breaths, the effects and the magic charge.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleDragoonActor::on_state_change(u8 new_state, u8 previous_state)
{
    unk541_bits.touches_ground = 0;
    unk542_bits.ignores_invincibility = 0;
    unk542_bits.overrides_silent_hit = 0;

    for (s32 i = 0; i < 2; i++)
    {
        Battle363130Object* breath = (Battle363130Object*)breaths[i];

        if (breath != 0)
        {
            breath->func_slot28();
            breaths[i] = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    if (variant >> 4 == 0 && previous_state == 0xC)
    {
        void* charge = (void*)cast_effect;

        if (charge != 0)
        {
            end_magic_charge((Battle3A1B60Object2*)charge);
            cast_effect = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Update the dragoon and free the magic slot when its spell is over. */
void BattleDragoonActor::update()
{
    update_enemy_actor((Battle27F800Object4*)this);

    if (variant >> 4 == 0 && magic_slot >= 0 && is_magic_slot_finished((s32)g_battle->app->magic, (void*)magic_slot) != 0)
    {
        release_magic_slot((Battle264740Object*)g_battle->app->magic, magic_slot);
        magic_slot = -1;
    }
}

/** @brief Pick the kind and the variant from the character id, then look up the joints. */
void BattleDragoonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x5B:
        variant = 0;
        break;
    case 0x1F6:
        variant = 1;
        break;
    case 0x1F7:
        variant = 2;
        break;
    case 0x1F8:
        variant = 3;
        break;
    case 0x1F9:
        variant = 4;
        break;
    case 0x1FC:
        variant = 5;
        break;
    case 510:
        variant = 6;
        break;
    case 0x1FD:
        variant = 0x10;
        break;
    case 0x21E:
        variant = 0x11;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
