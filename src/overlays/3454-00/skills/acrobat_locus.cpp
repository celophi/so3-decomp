#include "overlays/3454-00/skills/acrobat_locus.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/acrobat_locus_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF720Object2;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2DC080Object;

/**
 * @brief Stop Acrobat Locus early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_acrobat_locus(BattleCliffActor* self)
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

struct Battle2DC080Object4
{
    u8 unk00[0x8];
};

class Battle2DC080Object3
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
    Battle2DC080Object4 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2DC080Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2DC080Object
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
    LibEntryManager* unk50;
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
    Battle2DC080Object3* unk338;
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
    u8 unk3ab[0x255];
    s8 unk600;
};

/**
 * @brief Run Cliff's Acrobat Locus: one attack with nine hit windows.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_cliff_acrobat_locus(Battle2DC080Object3* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (s32)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)]), 5));
        Battle2DC080Object* new_effect = (Battle2DC080Object*)new (0) BattleAcrobatLocusEffect;
        Battle2DC080Object* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk399 = 7;
            effect->unk60 = position = self->unk60;
            effect->unk90 = rotation = self->unk90;
            void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 2);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 3) - shape_start);
            bool has_failed = 1;

            if (shape_or_effects != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 1), (s32)shape_or_effects, 1) &
                    0xFF)
                {
                    shape_or_effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        effect->unk3aa = 1;
                        has_failed = 0;
                        effect->unk33c = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E0CE0);
                        effect->unk350 = 6.0f;
                        add_attack_window((Battle3C8390Object2*)effect, 8, 36.0f, 41.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 50.0f, 55.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 99.0f, 105.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 111.0f, 117.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 132.0f, 137.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 143.0f, 148.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 164.0f, 166.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 4, 208.0f, 212.0f);
                        add_attack_window((Battle3C8390Object2*)effect, 8, 246.0f, 274.0f);
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                FlushCache(0);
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
