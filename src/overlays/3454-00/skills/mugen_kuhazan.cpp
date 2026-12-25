#include "overlays/3454-00/skills/mugen_kuhazan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

extern float D_3E0300[];
extern float D_3E0304[];

struct Battle2E71A0Object7
{
    u8 unk00[0x8];
};

class Battle2E71A0Object4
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

    u8 unk04[0x8C];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[116];
    Battle2B2050Object* unk264;
    u8 unk268[0x308];
    u8 unk570;
    u8 unk571;
    u8 unk572;
    u8 unk573;
    u8 unk574[0x614];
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
    Battle2E71A0Object7 unkda4[1067];
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

struct Battle2E71A0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2E71A0Object4* unk20;
    Battle2E71A0Object4* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2E71A0Object2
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
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
    Battle2E71A0Object4* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0xC];
    s8 unk1ac;
    u8 unk1ad[0x27];
    float unk1d4;
    u8 unk1d8[0x58];
    u8 unk230[48];
    u8 unk260[1];
};

struct PointBattle2E71A0Object2
{
    float unk00[4];

    PointBattle2E71A0Object2()
    {
    }
};

/**
 * @brief Run Albel's Mugen Kuhazan. He throws blades of air for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_albel_mugen_kuhazan(Battle2E71A0Object4* self)
{
    void* skill_data;
    s32 unused;
    s32 data_offset;
    s32 unused2;
    s32 shape_start;
    u8 section;
    s32 next_section_right;
    s32 aura_wall;
    s32 next_section_left;
    bool has_failed;
    s32 slot;
    Battle2B2050Object* hand_node;
    bool has_ended;
    bool is_loaded;
    s32 ability;
    float marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2E71A0Object6 settings;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        aura_wall = self->unk2efc;

        if (aura_wall != 0)
        {
            is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2f02, (s32)self->unk2f00, self->unk2f04);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), (float)300.0f);
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }

        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk571 = 0;
        void* running_sequencer = (void*)self->unkbb8;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (s32)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)6));
        break;
    case 1:
        if (self->unk573 == 0 && check_chain_input((BattlePlayerActor*)self, (s32)0x1B, (s32)0, (u32)-1) != 0)
        {
            self->unk573 = 1;
        }

        section = self->unk571;

        if (self->unk572 == 0 && (section == 1 || section == 2))
        {

            if (!(get_motion_channel((BattlePartSet*)self->unk1f0, 8) <= 0.0f))
            {
                hand_node = self->unk264;

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                position.x = hand_node->unk9c;
                position.y = hand_node->unkac;
                position.z = hand_node->unkbc;
                position.w = 1.0f;
                rotation = self->unk90;
                data_offset = find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8;
                settings.unk1c = 0;
                settings.unk18 = 0;
                skill_data = (void*)((s32)self + data_offset + 0xDA4);
                settings.unk10 = 0;
                settings.unk14 = 0;
                settings.unk04 = 2;
                settings.unk08 = 3;
                settings.unk0c = (s32)&position;
                settings.unk30 = 0;
                settings.unk00 = (s32)skill_data;
                settings.unk14 = (s32)&rotation;
                settings.unk20 = self;
                settings.unk24 = self;
                void* effect = (void*)(s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

                if (effect != 0)
                {
                    start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7), 0);
                }

                Battle2E71A0Object2* wave = (Battle2E71A0Object2*)new (0) BattleKuhazanEffect;

                if (wave != 0)
                {
                    wave->unk174 = (s32)self->unkb88;
                    wave->unk178 = self;
                    ((Battle2B2F50Object2*)&wave->unkd0)->func_slot2C();
                    ability = self->unkcdf;
                    wave->unk198 = 2;
                    wave->unk19c = ability;
                    wave->unk60 = position;
                    wave->unk90 = rotation;
                    shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
                    s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
                    has_failed = 1;

                    if (shape_data != 0 && wave->func_slot50(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0), shape_data, 1) & 0xFF)
                    {
                        slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, (s32)1, (s32)2);

                        if (slot >= 0)
                        {
                            wave->unk1d4 = from_sixteenths(self->func_slotC8());
                            start_model_effect_sequencer((BattleFireBoltEffect*)wave, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)8),
                                                         0);
                            has_failed = 0;
                            wave->unkd0 = 2;
                            wave->unkd4 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        wave->func_slot10();
                        func_00121FE0(0);
                    }
                }

                self->unk572 = 1;
            }
        }
        else
        {
            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    self->unk571 = 1;
                    self->unk572 = 0;
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, D_3E0304[0]);
                    break;
                case 1:
                    if (self->unk573 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, 0x1B, 0, 1) != 0)
                    {
                        next_section_left = 2;
                        self->unk571 = next_section_left;
                        self->unk572 = 0;
                        self->unk573 = 0;
                        battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.15f);
                    }
                    else
                    {
                        next_section_left = 4;
                        self->unk570++;
                        self->unk571 = next_section_left;
                    }

                    battle_set_part_frame((BattlePartSet*)self->unk1f0, D_3E0300[next_section_left]);
                    break;
                case 2:
                    if (self->unk573 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, 0x1B, 0, 1) != 0)
                    {
                        next_section_right = 1;
                        self->unk571 = next_section_right;
                        self->unk572 = 0;
                        self->unk573 = 0;
                        battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.15f);
                    }
                    else
                    {
                        next_section_right = 3;
                        self->unk570++;
                        self->unk571 = next_section_right;
                        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
                    }

                    battle_set_part_frame((BattlePartSet*)self->unk1f0, D_3E0300[next_section_right]);
                    break;
                }
            }
        }

        break;
    default:
        has_ended = 0;

        if (self->unk571 == 3)
        {
            if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
            {
                has_ended = 1;
                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
                resume_motion((BattlePartSet*)self->unk1f0);
            }
        }
        else if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            has_ended = 1;
        }

        if (has_ended)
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
