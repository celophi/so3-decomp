#include "overlays/3454-00/skills/makousen.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/makousen_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2E5FF0Object2;
struct Battle2E5FF0Object8;

struct Battle2E5FF0Object5
{
    u8 unk00[0x8];
};

class Battle2E5FF0Object4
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
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E5FF0Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E5FF0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x30];
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

class Battle2E5FF0Object2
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
    Battle2E5FF0Object8* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2E5FF0Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xC0];
    s8 unk458;
    u8 unk459[0xF];
    s32 unk468;
    s32 unk46c;
    u8 unk470[0x58];
    s32 unk4c8;
    s32 unk4cc;
};

struct Battle2E5FF0Object8
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Run Albel's Makousen. Each time the player chains it, he goes on draining.
 * @param self Actor to work on.
 */
void update_albel_makousen(Battle2E5FF0Object4* self)
{
    s32 marker;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* sequencer_or_effects = (void*)self->unkbb8;

        if (sequencer_or_effects != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer_or_effects, 3);
            self->unkbb8 = 0;
        }

        s32 aura_wall = self->unk2efc;

        if (aura_wall != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)((void*)(g_battle->app->effects)), (s32)self->unk2f02, (s32)self->unk2f00, self->unk2f04);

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
        self->func_slot20(find_ability_slot((BattlePlayerActor*)((void*)self), (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)((void*)self), (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)4));
        Battle2E5FF0Object2* new_effect = (Battle2E5FF0Object2*)new (0) BattleMakousenEffect;
        Battle2E5FF0Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            bool has_failed = 1;
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk50->unk7c = self->unk50;
            effect->unk458 = 0;
            FieldVec4A position = self->unk60;
            effect->unk60 = position;
            FieldVec4A rotation = self->unk90;
            effect->unk90 = rotation;
            u8 is_model_loaded = effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                                     battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0);

            if (is_model_loaded)
            {
                sequencer_or_effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)sequencer_or_effects, effect, 1, 4);

                if (slot >= 0)
                {
                    float chain_rate = from_sixteenths(self->func_slotC8());
                    has_failed = 0;
                    effect->unk394 = chain_rate;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->unk2ec6 = 4;
                    self->unk2ec4 = slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)sequencer_or_effects, (s32)4, slot);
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
        self->unk570++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)((void*)self->unk1f0), (float*)((void*)&marker)))
        {
            self->unk570++;
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)1);
        }

        break;
    case 2:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0x19, (s32)0, -100) != 0)
        {
            self->unk571 = 1;
        }

        if (g_battle->status->phase <= 5)
        {
            if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
            {
                if (self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)((void*)self), (s32)0x19, (s32)0, (s32)1) != 0)
                {
                    battle_set_part_frame((BattlePartSet*)((void*)self->unk1f0), (float)64.0f);
                    Battle2E5FF0Object2* running_effect = self->unk2ec0;

                    if (running_effect != 0)
                    {
                        bool is_still_loaded = battle_is_effect_loaded((Battle243D50Object*)((void*)(g_battle->app->effects)), (s32)self->unk2ec6,
                                                                       (s32)self->unk2ec4, self->unk2ec8);

                        if (is_still_loaded)
                        {
                            battle_set_part_frame((BattlePartSet*)((void*)running_effect->unk1f0), (float)64.0f);
                        }
                        else
                        {
                            self->unk2ec0 = 0;
                        }
                    }

                    self->unk571 = 0;
                }
                else
                {
                    set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)0);
                    self->unk570++;
                }

                resume_motion((BattlePartSet*)((void*)self->unk1f0));
                return;
            }
        }
        else
        {
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)0);
            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            self->unk2ec0 = 0;
            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)self->unk1f0)))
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
