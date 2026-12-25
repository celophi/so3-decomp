#include "overlays/3454-00/skills/flash_chariot.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/flash_chariot_object.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Flash Chariot early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_flash_chariot(BattleCliffActor* self)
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

struct Battle2BF720Object2;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2E0520Object3;
struct Battle2E0520Object8;
struct Battle2E0910Object;

struct Battle2E0520Object6
{
    u8 unk00[0x8];
};

class Battle2E0520Object5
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
    BattleSequencer* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E0520Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E0520Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2E0520Object3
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
    Battle2E0520Object8* unk50;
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
    Battle2E0520Object5* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x1];
    s8 unk399;
    u8 unk39a[0x10];
    s8 unk3aa;
    u8 unk3ab[0x259];
    s32 unk604;
};

struct Battle2E0520Object8
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Run Cliff's Flash Chariot: one attack with a long window of fast punches and two single ones.
 * @param self Actor to work on.
 */
void update_cliff_flash_chariot(Battle2E0520Object5* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        BattleSequencer* old_sequencer = self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        Battle2E0520Object3* new_effect = (Battle2E0520Object3*)new (0) BattleFlashChariotEffect;
        Battle2E0520Object3* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk50->unk7c = self->unk50;
            effect->unk399 = 6;
            effect->unk60 = position = self->unk60;
            effect->unk90 = rotation = self->unk90;
            effect->unk604 = battle_get_indexed_entry((BattleIndexedData*)skill_data, 6);
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 1), shape_data, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* effects = (void*)(s32)g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        effect->unk3aa = 1;
                        has_failed = 0;
                        effect->unk33c = func_00473390(effect->unk50, D_3E0B60);
                        effect->unk350 = 8.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 4, 18.0f, 165.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 184.0f, 190.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 225.0f, 230.0f);
                        self->unk2ec6 = 4;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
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
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 166.0f))
        {
            BattleSequencer* sequencer = self->unkbb8;

            if (sequencer != 0)
            {
                sequencer->signal7 = 1;
            }

            self->unk570++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* finished_sequencer = self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
