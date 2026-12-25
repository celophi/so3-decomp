#include "overlays/3454-00/skills/magnetic_field.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/magnetic_field_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2D6A10Object2;

extern u8 D_3E0BE0[];
extern u8 D_3E0BF0[];

/** @brief Destroy the object. */
BattleMagneticFieldEffect::~BattleMagneticFieldEffect()
{
}

struct Battle2D6A10Object5
{
    u8 unk00[0x8];
};

class Battle2D6A10Object4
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
    u8 unk70[0x180];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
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
    Battle2D6A10Object5 unkda4[1072];
    u8 unk2f24[0x4];
    Battle2D6A10Object2* unk2f28;
    s16 unk2f2c;
    s16 unk2f2e;
    s32 unk2f30;
};

class Battle2D6A10Object2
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2D6A10Object4* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x8];
    s8 unk3a0;
    u8 unk3a1[0xB7];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x4];
    s8 unk46c;
};

/**
 * @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion.
 * @param actor Maria.
 */
void update_magnetic_field_skill(void* actor)
{
    Battle2D6A10Object2* effect;
    Battle2D6A10Object2* made;
    void* ability_data;
    bool has_failed;
    s32 effect_slot;
    void* manager;
    float chain_bonus;
    void* last_sequencer;
    void* old_sequencer;

    FieldVec4A start_position;
    Battle2D6A10Object4* self = (Battle2D6A10Object4*)actor;

    switch (self->unk570)
    {
    case 0:
        stop_maria_skill_effects((BattleMariaActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->unkcc0 = 0;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat((BattlePartSet*)self->unk1f0, (u8)0);
        self->unk570++;
        old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]),
                                                  (s32)4));
        made = (Battle2D6A10Object2*)new (0) BattleMagneticFieldEffect;
        effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk458 = 0;
            effect->unk3a0 = 1;
            effect->unk60 = start_position = self->unk60;
            ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            has_failed = 1;

            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                manager = (void*)(s32)g_battle->app->effects;
                effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (effect_slot >= 0)
                {
                    chain_bonus = from_sixteenths(self->func_slotC8());
                    has_failed = 0;
                    effect->unk394 = chain_bonus;
                    effect->unk290 = 2;
                    effect->unk294 = effect_slot;
                    effect->unk350 = 30.0f;
                    self->unk2f2e = 2;
                    self->unk2f2c = effect_slot;
                    self->unk2f30 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, effect_slot);
                    start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5), (s32)0);
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2f28 = effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
