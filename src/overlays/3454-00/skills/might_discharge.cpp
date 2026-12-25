#include "overlays/3454-00/skills/might_discharge.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/skills/might_discharge_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2DE3D0Object;

struct Battle2DE1B0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2DE1B0Object : public Battle2DE1B0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Destroy the effect with its glows and light. */
BattleMightDischargeEffect::~BattleMightDischargeEffect()
{
    for (s32 i = 0; i < 2; i++)
    {
        s32 glow = glows[i];

        if (glow != 0)
        {
            ((Battle2DE1B0Object*)(glow + 0x820))->func_slot0C();
            glows[i] = 0;
        }
    }

    BattleObject* light = this->light;

    if (light != 0)
    {
        light->destroy();
        this->light = 0;
    }
}

struct Battle2DE2C0Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x1];
    s8 unk36e;
    u8 unk36f[0x101];
    s32 unk470;
};

/**
 * @brief Stop Might Discharge early. The effect only fades if the charge is not complete.
 * @param self Actor to work on.
 */
void stop_cliff_might_discharge(BattleCliffActor* self)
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
        Battle2DE2C0Object* effect = (Battle2DE2C0Object*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded && effect->unk36c == 0)
            {
                effect->unk36e = 1;
                effect->unkeb = 0;
                stop_effect_emitters(effect->unk290);

                if (!(effect->unk368 < 14.0f))
                {
                    effect->unk470 = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E0D28);
                }

                effect->unk368 = 0.0f;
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

struct Battle2DE3D0Object4
{
    u8 unk00[0x8];
};

class Battle2DE3D0Object3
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
    Battle2DE3D0Object4 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2DE3D0Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2DE3D0Object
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
    Battle2DE3D0Object3* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xCC];
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
};

/**
 * @brief Run Cliff's Might Discharge: play the motion and create the effect that does the damage.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_cliff_might_discharge(Battle2DE3D0Object3* self)
{
    FieldVec4A rotation;
    FieldVec4A position;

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

        void* data_or_effects = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 5));
        Battle2DE3D0Object* new_effect = (Battle2DE3D0Object*)new (0) BattleMightDischargeEffect;
        Battle2DE3D0Object* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk90 = rotation = self->unk90;
            effect->unk60 = position = self->unk60;
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)data_or_effects, 1), shape_data, 1) &
                    0xFF)
                {
                    data_or_effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)data_or_effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_rate;
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)data_or_effects, 2, slot);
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
