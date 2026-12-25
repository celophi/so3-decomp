#include "overlays/3454-00/skills/dream_combo.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/dream_combo_object.h"
#include "overlays/3454-00/skills/peppita.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleDreamComboEffect;
struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle2BE9F0Object2;
struct Battle2BE9F0Object7;
struct Battle3C7E70Object3;

extern float D_3E04C0[];

struct Battle2BE9F0Object5
{
    u8 unk00[0x8];
};

class Battle2BE9F0Object4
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
    u8 unk572;
    u8 unk573[0x615];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2BE9F0Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2BE9F0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

class Battle2BE9F0Object2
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
    Battle2BE9F0Object7* unk50;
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
    Battle2BE9F0Object4* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xD];
    s8 unk36d;
    u8 unk36e[0x26];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xF];
    s8 unk3aa;
    u8 unk3ab[0xAD];
    s8 unk458;
    u8 unk459[0x7];
    Battle2BE9F0Object4* unk460;
    s32 unk464;
    s32 unk468;
    u8 unk46c[0x4];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x34];
    s8 unk4b0;
};

struct Battle2BE9F0Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Update the ability with random strikes in a row.
 *
 * Each further strike needs the button and fury. The same strike never comes twice in a row.
 *
 * @param self Peppita.
 */
void update_dream_combo_skill(Battle2BE9F0Object4* self)
{
    float marker;
    u8 next_strike;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk571 = 0;
        self->unk572 = 0;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        void* record = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, (s32)7));
        battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.5f);
        Battle2BE9F0Object2* new_effect = (Battle2BE9F0Object2*)new (0) BattleDreamComboEffect;
        Battle2BE9F0Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = (s32)self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            s32 index = self->unkcdf;
            effect->unk358 = 2;
            effect->unk35c = index;
            effect->unk458 = 0;
            effect->unk50->unk7c = self->unk50;
            effect->unk460 = self;
            effect->unk60 = self->unk60;
            effect->unk90 = self->unk90;
            s32 impact_animation = battle_get_indexed_entry((BattleIndexedData*)record, (s32)4);
            effect->unk464 = battle_get_indexed_entry((BattleIndexedData*)record, (s32)3);
            effect->unk468 = impact_animation;
            s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)record, (s32)1);
            s32 copy = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)record, (s32)2) - shape_data);
            bool has_failed = 1;

            if (copy != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)record, (s32)2), copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk3aa = 1;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        effect->unk39a = 2;
                        self->unk2ec6 = 4;
                        has_failed = 0;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)manager, (s32)4, slot);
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
        if (self->unk572 == 0 && check_chain_input((BattlePlayerActor*)self, (s32)0x1B, (s32)0, -1) != 0)
        {
            self->unk572 = 1;
        }

        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (self->unk571 < (u8)marker)
        {
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            u8 is_controlled = func_003AC860((BattleActor*)self);
            bool goes_on = 0;

            if (is_controlled != 0)
            {
                if (self->unk572 != 0 && pay_skill_step_fury((BattlePlayerActor*)self, (s32)0x1B, (s32)0, (s32)1) != 0)
                {
                    goes_on = 1;
                }
            }
            else if ((self->unk572 != 0 || func_0010C8E0() <= 0.35f) && pay_skill_step_fury((BattlePlayerActor*)self, (s32)0x1B, (s32)0, (s32)1) != 0)
            {
                goes_on = 1;
            }

            if (goes_on)
            {
                next_strike = (u8)(4.99f * func_0010C8E0()) + 1;

                if (next_strike == self->unk571)
                {
                    next_strike++;

                    if (next_strike > 5)
                    {
                        next_strike = 1;
                    }
                }

                self->unk571 = next_strike;
                self->unk572 = 0;
            }
            else
            {
                next_strike = 6;
                self->unk570++;
            }

            battle_set_part_frame((BattlePartSet*)self->unk1f0, D_3E04C0[next_strike]);
            Battle2BE9F0Object2* effect2 = self->unk2ec0;

            if (effect2 != 0)
            {
                bool alive = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (alive)
                {
                    start_dream_combo_step((Battle2BE170Object*)effect2, next_strike, D_3E04C0[next_strike]);
                }
                else
                {
                    self->unk2ec0 = 0;
                }
            }

            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.2f);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer2 = (void*)self->unkbb8;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}

struct Battle2BEFF0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattlePeppitaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away.
 * @param self Peppita.
 */
void func_002BEFF0(BattlePeppitaActor* self)
{
    Battle2BEFF0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 7));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)record;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attach_child_effect((Battle3B2F80Object*)attack, 0, battle_get_indexed_entry((BattleIndexedData*)record, 3),
                                battle_get_indexed_entry((BattleIndexedData*)record, 4));
            add_attack_window((Battle3C8390Object2*)attack, 4, 46.0f, 105.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 8, 101.0f, 150.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 50.0f, 30.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x177);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 105.0f))
        {
            BattleGeneralAttack* effect = (BattleGeneralAttack*)self->ability_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->ability_effect.is_registered();

                if (is_loaded)
                {
                    effect->hit_interval = 5.0f;
                }
                else
                {
                    self->ability_effect.object = 0;
                }
            }

            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 150.0f))
        {
            self->ability_effect.object = 0;
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer2 = self->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
