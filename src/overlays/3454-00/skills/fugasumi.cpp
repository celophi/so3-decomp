#include "overlays/3454-00/skills/fugasumi.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

/** @brief Update the poison cloud: it can hit from tick 56 to 140, and is released after its last particle. */
void BattleFugasumiEffect::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
    u8 step = state;
    float time = timer;

    switch (step)
    {
    case 0:
        if (!(time < 56.0f))
        {
            hit_interval = 30.0f;
            state = 1;
        }

        break;
    case 1:
        if ((s32)((BattleActor*)this->target)->owner != 0)
        {
            FieldVec4A center = position;
            test_effect_hit((Battle3B5870Object*)&unk290, &center, 0xF, 4);
        }

        if (!(time < 140.0f))
        {
            state = 2;
        }

        break;
    case 2:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            state = 3;
        }

        break;
    case 3:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }

        break;
    }

    time += g_frame_ticks;
    timer = time;
}

/** @brief Destroy the object. */
BattleFugasumiEffect::~BattleFugasumiEffect()
{
}

struct Battle2CFC70Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[220];
    u8 unk36c;
};

/**
 * @brief Stop Fugasumi: release its sounds and end the cloud if it can still hit.
 * @param self Nel.
 */
void stop_fugasumi(BattleNelActor* self)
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
        Battle2CFC70Object* effect = (Battle2CFC70Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && effect->unk36c <= 1)
            {
                effect->unkeb = 0;
                stop_effect_emitters(effect->unk290);
                effect->unk36c = 3;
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

struct Battle2CFD50Object5
{
    u8 unk00[0x8];
};

class Battle2CFD50Object3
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

    u8 unk04[0x54];
    Battle2CFD50Object4* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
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
    Battle2CFD50Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2CFD50Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2CFD50Object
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
    Battle2CFD50Object3* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
};

struct Battle2CFD50Object4
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Update Fugasumi: create the cloud at Nel's place and wait for the end of the motion.
 * @param self Nel.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_fugasumi_skill(Battle2CFD50Object3* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    switch (self->unk570)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        Battle2CFD50Object* made = (Battle2CFD50Object*)new (0) BattleFugasumiEffect;
        Battle2CFD50Object* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            effect->unk458 = 0;
            effect->unk60 = start_position = self->unk60;
            effect->unk90 = start_rotation = self->unk58->unk30;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), shape_data, 1) &
                    0xFF)
                {
                    old_sequencer = g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)old_sequencer, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        float chain_bonus = from_sixteenths(self->func_slotC8());
                        has_failed = 0;
                        effect->unk394 = chain_bonus;
                        effect->unk39a = 2;
                        effect->unk290 = 2;
                        effect->unk294 = effect_slot;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)old_sequencer, 2, effect_slot);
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
        self->unk570++;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
