#include "overlays/3454-00/skills/turrell_mine.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/skills/turrell_mine_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2C3D50Object;
class Battle2C40C0Object3;
struct Battle2C40C0Object9;
class Battle2C4690Object3;
struct Battle2C4690Object5;
struct Battle3B4C50Object;

extern u8 D_3E0920[];

/** @brief Keep the effect at its target and finish it at the frame 150. */
void BattleTurrellMineSetup::update()
{
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    FieldVec4A position = ((BattleActor*)this->target)->position;
    this->position = position;
    FieldVec4A rotation = ((BattleActor*)this->target)->rotation;
    this->rotation = rotation;
    func_003B2750((Battle3B2750Object11*)this);

    if (!(battle_get_part_frame(&part_set) < 150.0f))
    {
        is_finished = 1;
    }
}

/**
 * @brief Stop the ability and let its setup effect finish.
 * @param self Roger.
 */
void stop_turrell_mine(BattleRogerActor* self)
{
    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        s32 effect = (s32)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(effect + 0x1F0)), 150.0f);
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
}

struct Battle2C3D50Object4
{
    Battle2C3D50Object* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2C3D50Object3 : public BattlePlayerActor
{
    u8 unk2ec0[0x38];
    Battle2C3D50Object4 unk2ef8[1];
    u8 unk2f04[0xCC];
    s32 unk2fd0;
    float unk2fd4;
    float unk2fd8;
    u8 unk2fdc;
    u8 unk2fdd;
    u8 unk2fde;
    u8 unk2fdf[0x1];
    u8 unk2fe0;
};

class Battle2C3D50Object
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
    FieldVec4A unk70;
    u8 unk80[0x210];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2C3D50Object3* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xC5];
    s32 unk460;
    u8 unk464[0x4];
    float unk468;
    s8 unk46c;
};

/**
 * @brief Drop the mines one after the other while Roger moves, and end the ability three seconds after the last one.
 * @param self Roger.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void drop_turrell_mines(Battle2C3D50Object3* self)
{
    FieldVec4A position;
    FieldVec4A size;

    if (g_battle->status->phase >= 6)
    {
        self->ability_active = 0;
        self->unkcda = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        return;
    }

    switch (self->unk2fdc)
    {
    case 1:
        float interval = self->unk2fd8;
        float timer = self->unk2fd4;
        timer += g_frame_ticks;

        if (!(timer < interval))
        {
            u8 mine_index = self->unk2fdd;
            timer -= interval;
            Battle2C3D50Object* new_effect = (Battle2C3D50Object*)new (0) BattleTurrellMine;
            Battle2C3D50Object* mine = new_effect;

            if (mine != 0)
            {
                mine->unk334 = self->unk2fd0;
                mine->unk338 = self;
                ((Battle2B2F50Object2*)&mine->unk290)->func_slot2C();
                s32 ability = self->ability;
                mine->unk358 = 2;
                mine->unk35c = ability;
                mine->unk60 = position = self->position;
                size.x = 1.6f;
                size.y = 1.6f;
                size.z = 1.6f;
                size.w = 1.0f;
                mine->unk70 = size;
                void* record;
                bool has_failed;
                record = (void*)((s32)self + find_ability_slot(self, self->ability) * 8 + 0xDA4);
                has_failed = 1;

                if (mine->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, 2), battle_get_indexed_entry((BattleIndexedData*)record, 3), 0, 0) &
                    0xFF)
                {
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, mine, 1, 2);

                    if (slot >= 0)
                    {
                        float chain_rate = from_sixteenths(self->unk2fde);
                        has_failed = 0;
                        mine->unk394 = chain_rate;
                        mine->unk460 = (s32)record;
                        mine->unk290 = 2;
                        mine->unk294 = slot;
                        mine->unk39a = 1;
                        s32 index = mine_index & 0xFF;
                        self->unk2ef8[index].unk06 = 2;
                        self->unk2ef8[index].unk04 = slot;
                        self->unk2ef8[index].unk08 = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    }
                }

                if (has_failed)
                {
                    mine->func_slot10();
                    mine = 0;
                    FlushCache(0);
                }
            }

            self->unk2ef8[mine_index & 0xFF].unk00 = mine;
            self->unk2fdd++;

            if (self->unk2fdd >= self->unk2fe0)
            {
                self->unk2fdc = 2;
                timer = 0.0f;
                void* sequencer2 = self->sequencer;

                if (sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                    self->sequencer = 0;
                }
            }
        }

        self->unk2fd4 = timer;
        break;
    case 2:
        float wait_timer = self->unk2fd4 + g_frame_ticks;
        self->unk2fd4 = wait_timer;

        if (!(wait_timer < 180.0f))
        {
            self->ability_active = 0;
            self->unkcda = 0;
        }

        break;
    }
}

struct Battle2C40C0Object6
{
    u8 unk00[0x8];
};

class Battle2C40C0Object5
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

    virtual s32 func_slot6C(s32 value0);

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

    virtual s32 func_slotC8();

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x19C];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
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
    Battle2C40C0Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2C40C0Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2BF720Object9 unk2ef8[18];
    s32 unk2fd0;
    s32 unk2fd4;
    float unk2fd8;
    s8 unk2fdc;
    s8 unk2fdd;
    s8 unk2fde;
    u8 unk2fdf[0x1];
    s8 unk2fe0;
};

class Battle2C40C0Object3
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
    Battle2C40C0Object9* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle2C40C0Object5* unk334;
    Battle2C40C0Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3D];
    u8 unk39d;
    u8 unk39e[0x1];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle2C40C0Object9
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(Battle2C40C0Object3* effect, s32 kind, s32 index)
{
    effect->unk358 = kind;
    effect->unk35c = index;
}

/**
 * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
 * @param self Roger.
 */
void update_turrell_mine_skill(Battle2C40C0Object5* self)
{
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* sequencer2 = (void*)self->unkbb8;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
            self->unkbb8 = 0;
        }

        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)9));
        self->unk2fdc = 0;
        self->unk2fdd = 0;
        self->unk2fde = self->func_slotC8();
        self->unk2fd4 = 0;
        self->unk2fd0 = self->unkb88;
        Battle2C40C0Object3* new_effect = (Battle2C40C0Object3*)new (0) BattleTurrellMineSetup;
        Battle2C40C0Object3* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            set_origin(effect, 2, self->unkcdf);
            effect->unk50->unk7c = self->unk50;
            effect->unk458 = 0;
            bool has_failed = 1;
            effect->unk39f = 1;
            effect->unk3a1 = 1;

            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0), battle_get_indexed_entry((BattleIndexedData*)record, (s32)1),
                                    0, 0) &
                0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    effect->unk298 = 3;
                    has_failed = 0;
                    effect->unk29c = 0;
                    self->unk2ec6 = 4;
                    self->unk2ec4 = slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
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
        s32 level = self->func_slot6C(0x56);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            *(s32*)&self->unk2fd8 = 0;
            self->unk2fe0 = 0;
            return;
        case 2:
        case 1:
            self->unk2fd8 = 50.0f;
            self->unk2fe0 = 4;
            return;
        case 5:
        case 4:
        case 3:
            self->unk2fd8 = 40.0f;
            self->unk2fe0 = 6;
            return;
        case 7:
        case 6:
            self->unk2fd8 = 30.0f;
            self->unk2fe0 = 8;
            return;
        default:
            self->unk2fd8 = 25.0f;
            self->unk2fe0 = 10;
            return;
        }

        break;
    case 1:
        Battle2C40C0Object3* effect2 = self->unk2ec0;

        if (effect2 != 0)
        {
            bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

            if (is_loaded2)
            {
                if (effect2->unk39d == 0)
                {
                    return;
                }

                self->unk2ec0 = 0;
                self->unk570++;
                return;
            }

            self->unk2ec0 = 0;
            self->unk570++;
            return;
        }

        self->unk570 = step + 1;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unk2fdc = 1;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}
