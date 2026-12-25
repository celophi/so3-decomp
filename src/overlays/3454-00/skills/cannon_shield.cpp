#include "overlays/3454-00/skills/cannon_shield.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF720Object2;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2C80E0Object3;
struct Battle2C80E0Object9;
struct Battle2C86F0Object2;

struct Battle2C80E0Object6
{
    u8 unk00[0x8];
};

class Battle2C80E0Object5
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

    virtual u8 func_slotC8();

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
    Battle2C80E0Object6 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2C80E0Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x2C];
    Battle2BF720Object9 unk2ef8[1];
};

class Battle2C80E0Object3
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
    Battle2C80E0Object9* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2C80E0Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x2];
    s8 unk36f;
    u8 unk370[0x24];
    float unk394;
    u8 unk398[0xC0];
    s8 unk458;
    u8 unk459[0x7];
    Battle2C80E0Object5* unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494[1];
};

struct Battle2C80E0Object9
{
    u8 unk00[0x7C];
    s32 unk7c;
};

static inline void set_origin(Battle2C80E0Object3* object, s32 kind, s32 index)
{
    object->unk358 = kind;
    object->unk35c = index;
}

/**
 * @brief Update Cannon Shield: create the cannon with the files for its missiles and explosions, and wait for the end of the motion.
 * @param self Roger.
 */
void update_cannon_shield_skill(Battle2C80E0Object5* self)
{
    s32 kept_burst_data;
    s32 kept_trail_data;
    s32 kept_explosion_model;
    s32 kept_explosion_animation;
    u8 missile_level;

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

        for (s32 j = 0; j < 10; j++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[j].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[j].unk06,
                                                         (s32)self->unk2ef8[j].unk04, self->unk2ef8[j].unk08);

                if (is_loaded)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[j].unk00 = 0;
                self->unk2ef8[j].unk06 = -1;
                self->unk2ef8[j].unk04 = -1;
                self->unk2ef8[j].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* current_sequencer = (void*)self->unkbb8;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0xC));
        Battle2C80E0Object3* made = (Battle2C80E0Object3*)new (0) BattleCannonShieldEffect;
        Battle2C80E0Object3* effect = made;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            bool has_failed = 1;
            set_origin(effect, 2, self->unkcdf);
            effect->unk458 = 0;
            effect->unk50->unk7c = self->unk50;
            effect->unk460 = self;

            if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                s32 effect_slot;
                void* manager = g_battle->app->effects;
                effect_slot = battle_add_effect((Battle243E90Object3*)manager, effect, (s32)1, (s32)4);

                if (effect_slot >= 0)
                {
                    effect->unk394 = from_sixteenths(self->func_slotC8());

                    switch (self->func_slot6C(0x5D))
                    {
                    case 0:
                        missile_level = 0;
                        break;
                    case 3:
                    case 2:
                    case 1:
                        missile_level = 0;
                        break;
                    case 7:
                    case 6:
                    case 5:
                    case 4:
                        missile_level = 1;
                        break;
                    default:
                        missile_level = 2;
                        break;
                    }

                    effect->unk36f = missile_level;
                    s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)4);
                    s32 missile_shape_size = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5) - shape_start;
                    s32 missile_model = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)2);
                    s32 missile_animation = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)3);
                    s32 missile_shape = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)4);
                    s32 burst_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6);
                    kept_burst_data = burst_data;
                    s32 trail_data = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5);
                    kept_trail_data = trail_data;
                    s32 explosion_model = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7);
                    kept_explosion_model = explosion_model;
                    s32 explosion_animation = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)9);
                    kept_explosion_animation = explosion_animation;
                    s32 explosion_shape = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)8);
                    s32 explosion_shape_end = battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)9);
                    effect->unk464 = missile_model;
                    effect->unk468 = missile_animation;
                    effect->unk46c = missile_shape;
                    effect->unk470 = missile_shape_size;
                    effect->unk474 = burst_data;
                    effect->unk478 = trail_data;
                    effect->unk47c = explosion_model;
                    effect->unk480 = explosion_animation;
                    effect->unk484 = explosion_shape;
                    effect->unk488 = explosion_shape_end - explosion_shape;
                    effect->unk290 = 4;
                    effect->unk294 = effect_slot;
                    allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, 9);
                    self->unk2ec6 = 4;
                    has_failed = 0;
                    self->unk2ec4 = effect_slot;
                    self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, effect_slot);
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
    default:

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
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
