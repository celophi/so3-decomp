#include "overlays/3454-00/skills/shisentou.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2CCDA0Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xFC];
    s8 unk464;
};

/**
 * @brief Stop the hits and the emitters of the shock wave. It is released once its particles are gone.
 * @param self Shock wave effect.
 */
void fade_out_shisentou(Battle2CCDA0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk464 = 1;
        stop_effect_emitters(self->unk290);
        self->unkeb = 0;
    }

    self->unk364 += g_frame_ticks;
}

/** @brief Find the node the hits are tested at. */
void BattleShisentouEffect::on_model_created()
{
    hit_node = (Battle2B2050Object*)func_473390((u32)model, D_3E06E0);
}

class Battle2CCE40Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update the shock wave: it can hit from tick 39 to 69, and is released after its last particle. */
void BattleShisentouEffect::update()
{
    FieldVec4A hit_position;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    {
        {
            func_003B2750((Battle3B2750Object11*)this);

            if (!battle_part_is_finished(&part_set) && is_ending == 0)
            {
                float time = timer;

                if (39.0f <= time && time <= 69.0f && (s32)((BattleActor*)this->target)->owner != 0)
                {
                    Battle2B2050Object* node = this->hit_node;

                    if (node != 0)
                    {
                        if (node->unk61 == 0)
                        {
                            node->func_slot60();
                        }

                        Battle2B2050Object* hit_node = this->hit_node;
                        hit_position.x = hit_node->unk9c;
                        hit_position.y = hit_node->unkac;
                        hit_position.z = hit_node->unkbc;
                        hit_position.w = 1.0f;
                    }
                    else
                    {
                        hit_position = position;
                    }

                    test_effect_hit((Battle3B5870Object*)&unk290, &hit_position, 0xF, 4);
                }

                time += D_1B6688;
                timer = time;
                return;
            }

            if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
            {
                is_finished = 1;
                ((Battle2CCE40Object4*)&unk290)->func_slot0C();
            }
        }
    }
}

/** @brief Destroy the object. */
BattleShisentouEffect::~BattleShisentouEffect()
{
}

struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2CD130Object;
struct Battle2CD130Object4;

struct Battle2CD060Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[468];
    s8 unk464;
};

/**
 * @brief Stop Shisentou: release its sounds and end the shock wave.
 * @param self Nel.
 */
void stop_shisentou(BattleNelActor* self)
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
        Battle2CD060Object* effect = (Battle2CD060Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk464 = 1;
                stop_effect_emitters(effect->unk290);
                effect->unkeb = 0;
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

struct Battle2CD130Object5
{
    u8 unk00[0x8];
};

class Battle2CD130Object3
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
    Battle2CD130Object4* unk58;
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
    Battle2CD130Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2CD130Object* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2CD130Object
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
    Battle2CD130Object3* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xF];
    s8 unk3aa;
    u8 unk3ab[0xB9];
    s8 unk464;
};

struct Battle2CD130Object2Base
{
    u8 unk00[0x18];
};

class Battle2CD130Object2 : public Battle2CD130Object2Base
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
};

struct Battle2CD130Object4
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Update Shisentou: create the shock wave at Nel's place and wait for the end of the motion.
 * @param self Nel.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_shisentou_skill(Battle2CD130Object3* self)
{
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
        Battle2CD130Object* made = (Battle2CD130Object*)new (0) BattleShisentouEffect;
        Battle2CD130Object* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2CD130Object2*)&effect->unk290)->func_slot2C();
            s32 ability = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = ability;
            FieldVec4A start_position = self->unk60;
            effect->unk60 = start_position;
            FieldVec4A start_rotation = self->unk58->unk30;
            effect->unk90 = start_rotation;
            s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)ability_data, 2);
            void* manager = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry((BattleIndexedData*)ability_data, 3) - shape_source);
            bool has_failed = 1;

            if (manager != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)ability_data, 1), (s32)manager, 1) &
                    0xFF)
                {
                    manager = g_battle->app->effects;
                    s32 effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                    if (effect_slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E06E0);
                        effect->unk39a = 2;
                        effect->unk290 = 2;
                        effect->unk294 = effect_slot;
                        has_failed = 0;
                        self->unk2ec6 = 2;
                        self->unk2ec4 = effect_slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, 2, effect_slot);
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
