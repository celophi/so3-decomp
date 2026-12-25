#include "overlays/3454-00/skills/ethereal_blast.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2B5C60Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    s32 unk368;
    u8 unk36c[0xF4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

struct Battle2B5C60Object
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Start to end the beam: stop its emitters and let its light fade.
 * @param self Beam effect.
 */
void fade_out_ethereal_blast(Battle2B5C60Object2* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk468 = 1;
        stop_effect_emitters(self->unk290);
        self->unkeb = 0;
        self->unk460 = (Battle2B5C60Object*)func_004737E0(self->unk50, D_3E06D8);
        Battle2B5C60Object* light = self->unk460;

        if (light != 0)
        {
            self->unk464 = light->unk22c;
        }

        self->unk368 = 0;
    }

    self->unk364 += g_frame_ticks;
}

void test_effect_hit(Battle3B5870Object* self, void* object, u8 value, s8 value2);

/** @brief Update the beam. It hits between the times 52 and 80, and its light fades when it ends. */
void BattleEtherealBlastEffect::update()
{
    FieldVec4A position;

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    if (is_ending == 0)
    {
        u8 state = this->state;

        if (state == 0)
        {
            float time = timer;

            if (52.0f <= time)
            {
                if (80.0f <= time)
                {
                    this->state = state + 1;
                }

                if (get_emitter_position((Battle3B5BE0Object3*)&unk290, &position, 1) == 0)
                {
                    position = ((BattleActor*)target)->position;
                    float height = ((BattleActor*)target)->height;
                    position.y -= 0.55f * height;
                }

                test_effect_hit((Battle3B5870Object*)&unk290, &position, 0xF, 4);
            }
        }
        else if (has_live_particles((Battle3B5CC0Object7*)&unk290) == 0)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }
    else if (light != 0 && unk36d == 0)
    {
        float brightness = light_brightness * (1.0f - 0.05f * timer);
        brightness = ee_max(brightness, 0.0f);
        (light)->unk22c = brightness;

        if (brightness == 0.0f)
        {
            unk36d++;
        }
    }
    else if (has_live_particles((Battle3B5CC0Object7*)&unk290) == 0)
    {
        static_cast<BattleEffectOwner&>(*this).release();
    }

    timer += g_frame_ticks;
}

/** @brief Destroy the object. */
BattleEtherealBlastEffect::~BattleEtherealBlastEffect()
{
}

struct Battle2B5FB0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    s32 unk368;
    u8 unk36c[0xF4];
    Battle2B5C60Object* unk460;
    float unk464;
    s8 unk468;
};

/**
 * @brief Stop the ability and let its beam fade.
 * @param self Fayt.
 */
void stop_ethereal_blast(BattleFaytActor* self)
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
        Battle2B5FB0Object* effect = (Battle2B5FB0Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk468 = 1;
                stop_effect_emitters(effect->unk290);
                effect->unkeb = 0;
                effect->unk460 = (Battle2B5C60Object*)func_004737E0(effect->unk50, D_3E06D8);
                Battle2B5C60Object* light = effect->unk460;

                if (light != 0)
                {
                    effect->unk464 = light->unk22c;
                }

                effect->unk368 = 0;
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

struct Battle2B60B0Object7
{
    u8 unk00[0x8];
};

class Battle2B60B0Object4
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
    u8 unk54[0x4];
    Battle2B60B0Object6* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    void* unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2B60B0Object7 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2B60B0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2B60B0Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

struct Battle2B60B0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2B60B0Object4* unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2B60B0Object2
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
    void* unk50;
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
    Battle2B60B0Object4* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xF];
    s8 unk3aa;
    u8 unk3ab[0xAD];
    s8 unk458;
    u8 unk459[0xF];
    s8 unk468;
};

/**
 * @brief Update the ability that shoots a beam. It creates a flash and the beam, then waits for the motion to end.
 * @param self Fayt.
 */
void update_ethereal_blast_skill(Battle2B60B0Object4* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2B60B0Object5 settings;

    switch (self->unk570)
    {
    case 0:
        end_enchant_weapon((BattleFaytActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];

        if (self->unkbb8 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->unkbb8, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        position = self->unk60;
        rotation = self->unk58->unk30;
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk08 = 1;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk00 = (s32)record;
        settings.unk04 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self->unkb88;
        create_effect_from_settings((Battle3AC3F0Object5*)&settings);
        Battle2B60B0Object2* new_effect = (Battle2B60B0Object2*)new (0) BattleEtherealBlastEffect;
        Battle2B60B0Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 index = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = index;
            effect->unk60 = position;
            effect->unk90 = rotation;
            effect->unk458 = 0;
            s32 source = battle_get_indexed_entry((BattleIndexedData*)record, (s32)4);
            s32 copy = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record, (s32)5) - source);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)2),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)3), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* manager = (void*)(s32)g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk290 = 2;
                        effect->unk294 = slot;
                        self->unk2ec6 = 2;
                        has_failed = 0;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)2, slot);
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
        self->unk570++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer = self->unkbb8;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
