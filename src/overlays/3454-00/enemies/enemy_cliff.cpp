#include "overlays/3454-00/enemies/enemy_cliff.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/held_sparks_effect.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/burst_tackle.h"
#include "overlays/3454-00/skills/flash_chariot_object.h"
#include "overlays/3454-00/skills/max_extension.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleEnemyCliffActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle302DA0Object2;
class Battle302FD0Object3;
class Battle303450Object2;
struct Battle303450Object6;
struct Battle3037D0Object;
struct Battle303A80Object2;
struct Battle303A80Object6;
class Battle303C60Object;
struct Battle303C60Object6;
struct Battle304EF0Object4;
struct Battle3977D0Object;
struct Battle39B040Object2;
struct Battle3AB000Object2;
struct Battle3AE210Object;

float func_004CCBE0(void* object0, void* object1);

class Battle302DA0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0xC];
    Battle302DA0Object2* unk28;
    u8 unk2c[0x4];
    u8 unk30[1];
};

struct Battle302DA0Object2Base
{
    u8 unk00[0xC];
};

class Battle302DA0Object2 : public Battle302DA0Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

struct Battle302DA0Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    u8 unk40[0x8];
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    float unk70;
    float unk74;
    s32 unk78;
    s32 unk7c;
};

struct Battle302DA0Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Throw a burst of particles at a place.
 * @param self Enemy that acts.
 * @param place Position of the burst.
 */
void create_enemy_cliff_spark_burst(void* self, Battle302DA0Object4* place)
{
    bool has_failed;
    Battle302DA0Object3* settings;

    if (g_battle->status->phase <= 5)
    {
        Battle302DA0Object* particles = (Battle302DA0Object*)operator new(0xB0, 0);

        if (particles != 0)
        {
            particles = (Battle302DA0Object*)func_003AB000((Battle3AB000Object2*)particles);
        }

        if (particles != 0)
        {
            Battle302DA0Object2* emitter = particles->unk28;
            has_failed++;

            if (emitter != 0)
            {
                emitter->func_slot10((s32)particles->unk30);
                settings = (Battle302DA0Object3*)particles->unk30;
            }
            else
            {
                settings = 0;
            }

            if (settings != 0)
            {
                settings->unk00 = place->unk00;
                settings->unk10.x = 128.0f;
                settings->unk10.y = 128.0f;
                settings->unk10.z = 128.0f;
                settings->unk10.w = 128.0f;
                settings->unk20 = settings->unk10;
                settings->unk3c = 15.0f;
                settings->unk48 = 20.0f;
                settings->unk30 = get_effect_texture(g_battle->app->clut_changer);
                settings->unk34 = 8;
                settings->unk4c = 1200.0f;
                settings->unk50 = -30.0f;
                settings->unk54 = 0.25f;
                settings->unk58 = 1;
                settings->unk5c = 0x3E4CCCCD;
                settings->unk60 = 0x112;
                settings->unk64 = 22.0f;
                settings->unk68 = 4.5f;
                settings->unk6c = 0.5f;
                settings->unk70 = -100.0f;
                settings->unk74 = -2000.0f;
                settings->unk78 = 0xF;
                settings->unk7c = 2;

                if (particles->func_slot1C() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, 1, 2);

                    if (slot >= 0)
                    {
                        has_failed = 0;
                        particles->unk14 = 2;
                        particles->unk18 = slot;
                    }
                }
            }

            if (has_failed)
            {
                particles->func_slot10();
                FlushCache(0);
            }
        }
    }
}

/**
 * @brief Throw the particle burst of Fiery Tackle at a place. Other actions leave it out.
 * @param place Position of the burst.
 */
void BattleEnemyCliffActor::func_slot30(void* place)
{
    if (action == 20)
    {
        create_enemy_cliff_spark_burst(this, (Battle302DA0Object4*)place);
    }
}

/**
 * @brief Remember that an attack did damage, and whether it was the target that was hit.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyCliffActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;

    if ((u32)hit_actor == (u32)target)
    {
        has_hit_target = 1;
    }
}

struct Battle302FD0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyCliffActor* unk20;
    BattleEnemyCliffActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle302FD0Object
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
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleEnemyCliffActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x28];
    s32 unk388;
    u8 unk38c[0xC];
    u8 unk398;
    s8 unk399;
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    FieldVec4A unk460;
    u8 unk470[0x78];
    float unk4e8;
    u8 unk4ec[0x9];
    s8 unk4f5;
    u8 unk4f6[0x3];
    s8 unk4f9;
    u8 unk4fa[0x6];
    s32 unk500;
    u8 unk504[0x10];
    s32 unk514;
};

class Battle302FD0Object2
{
public:
    u8 unk00[0x18];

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

class Battle302FD0Object3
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Run Max Shockwave: create the effect of the charge, turn to the target and shoot the shock wave at frame 143.
 *        He cannot be hit meanwhile.
 */
void BattleEnemyCliffActor::update_skill_5()
{
    Battle302FD0Object6 settings;
    FieldVec4A node_position;
    FieldVec4A flight_speed;
    void* records;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        void* records2 = &effect_records;
        action_step = step + 1;
        sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x2F));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records2;
        settings.unk04 = 0x25;
        settings.unk08 = 0x26;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk20 = this;
        settings.unk24 = this;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            skill_effect.pool = settings.unk2a;
            skill_effect.slot = settings.unk28;
            skill_effect.serial = settings.unk2c;
        }

        skill_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 45.0f))
        {
            if (invincibility_timer < 120.0f)
            {
                invincibility_timer = 120.0f;
            }

            action_step++;
        }
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 136.0f))
        {
            battle_actor_turn_to_actor(this, this->target, (float)0.083333336f);
            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 143.0f))
        {
            Battle302FD0Object* effect2 = (Battle302FD0Object*)new (0) BattleMaxExtensionEffect;

            if (effect2 != 0)
            {
                effect2->unk334 = (s32)this->target;
                effect2->unk338 = this;
                ((Battle302FD0Object2*)&effect2->unk290)->func_slot2C();
                effect2->unk399 = 6;
                effect2->unk458 = 0;
                s32 index = action;
                effect2->unk358 = 1;
                effect2->unk35c = index;
                set_flight_homing((Battle3C9A30Object*)&effect2->unk460, 0, 0, 0.0f);
                effect2->unk4f5 = 1;
                effect2->unk298 = 1;
                effect2->unk29c = 0x461C4000;
                Battle302FD0Object3* joint = (Battle302FD0Object3*)control_joint2;

                if (joint->unk61 == 0)
                {
                    joint->func_slot60();
                }

                node_position.x = joint->unk9c;
                node_position.y = joint->unkac;
                node_position.z = joint->unkbc;
                node_position.w = 1.0f;
                effect2->unk60 = node_position;
                effect2->unk90 = rotation;
                flight_speed.x = 30.0f;
                flight_speed.y = 0.1f;
                flight_speed.z = 42.0f;
                flight_speed.w = 0.0f;
                effect2->unk460 = flight_speed;
                records = &effect_records;
                s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, (s32)40);
                s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29) - entry);
                bool has_failed = 1;

                if (entry_copy != 0)
                {
                    if (effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x27),
                                             battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29), entry_copy, 1) &
                        0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect2, 1, 2);

                        if (slot >= 0)
                        {
                            effect2->unk4e8 = 30.0f;
                            effect2->unk4f9 = 1;
                            effect2->unk350 = 5.0f;
                            has_failed = 0;
                            effect2->unk39a = 2;
                            effect2->unk290 = 2;
                            effect2->unk294 = slot;
                            effect2->unk388 = 0x20;
                            effect2->unk398 |= 8;
                        }
                    }
                }

                if (has_failed)
                {
                    effect2->func_slot10();
                    func_00121FE0(0);
                }
            }

            skill_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            records = sequencer;

            if (records != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, records, 3);
                sequencer = 0;
            }
        }

        break;
    }
}

class Battle303450Object2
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
    Battle303450Object6* unk50;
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
    BattleEnemyCliffActor* unk338;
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

class Battle303450Object3
{
public:
    u8 unk00[0x18];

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

struct Battle303450Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

s32 func_00100AC0(u32 value0, s32 value1);

/** @brief Run Fists of Fury: create its effect and wait for the motion to end. */
void BattleEnemyCliffActor::update_skill_4()
{
    FieldVec4A position;
    FieldVec4A rotation;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        void* records = &effect_records;
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2D));
        Battle303450Object2* effect = (Battle303450Object2*)new (0) BattleFlashChariotEffect;
        Battle303450Object2* effect2 = effect;

        if (effect2 != 0)
        {
            effect2->unk334 = (s32)this->target;
            effect2->unk338 = this;
            ((Battle303450Object3*)&effect2->unk290)->func_slot2C();
            s32 action = this->action;
            effect2->unk358 = 1;
            effect2->unk35c = action;
            effect2->unk50->unk7c = (s32)model;
            effect2->unk399 = 6;
            effect2->unk60 = position = this->position;
            effect2->unk90 = rotation = this->rotation;
            effect2->unk604 = battle_get_indexed_entry((BattleIndexedData*)records, 0x2E);
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x23);
            s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, 0x24) - entry);
            bool has_failed = 1;

            if (entry_copy != 0)
            {
                if (effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0x22),
                                         battle_get_indexed_entry((BattleIndexedData*)records, 0x24), entry_copy, 1) &
                    0xFF)
                {
                    s32 slot;
                    void* effects = (void*)(s32)g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 4);

                    if (slot >= 0)
                    {
                        effect2->unk394 = from_sixteenths(get_chain_bonus());
                        effect2->unk290 = 4;
                        effect2->unk294 = slot;
                        effect2->unk3aa = 1;
                        has_failed = 0;
                        effect2->unk33c = func_00473390(effect2->unk50, D_3E3938);
                        effect2->unk350 = 8.0f;
                        add_attack_window((Battle3C8390Object2*)effect2, 4, 18.0f, 165.0f);
                        add_attack_window((Battle3C8390Object2*)effect2, 4, 184.0f, 190.0f);
                        add_attack_window((Battle3C8390Object2*)effect2, 4, 225.0f, 230.0f);
                        skill_effect.pool = 4;
                        skill_effect.slot = slot;
                        skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect2->func_slot10();
                effect2 = 0;
                func_00121FE0(0);
            }
        }

        skill_effect.object = (BattleEffect*)effect2;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 166.0f))
        {
            BattleSequencer* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                sequencer->signal7 = 1;
            }

            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle3037D0Object5
{
    u8 unk00[0x90];
    u8 unk90[352];
    u8 unk1f0[11680];
    Battle3037D0Object* unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    u8 unk2f9c[0x24];
    u8 unk2fc0[1];
};

struct Battle3037D0Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[1];
};

class Battle3037D0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(s32 value0, s32 value1);

    u8 unk04[0xC];
    u8 unk10[32];
    float unk30;
    float unk34;
    u8 unk38[0x7E8];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle3037D0Object4
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief End Fiery Tackle: go on to the last part of the motion and show a ring wave at the place of the impact.
 * @param self Enemy that acts.
 */
void end_enemy_cliff_tackle(Battle3037D0Object5* self)
{
    FieldVec4A direction;
    FieldVec4A start_size;
    FieldVec4A end_size;
    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
    skip_motion_movement((BattlePartSet*)self->unk1f0);
    battle_set_part_frame((BattlePartSet*)self->unk1f0, 27.0f);
    Battle3037D0Object* skill_effect = self->unk2f90;

    if (skill_effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f96, self->unk2f94, self->unk2f98);

        if (is_loaded)
        {
            skill_effect->unkeb = 1;
            skip_motion_movement((BattlePartSet*)skill_effect->unk1f0);
            battle_set_part_frame((BattlePartSet*)skill_effect->unk1f0, 27.0f);
        }

        self->unk2f90 = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* memory = (void*)func_00100AC0(0xAC0, 0);

        if (memory != 0)
        {
            memory = func_003977D0((Battle3977D0Object*)memory);
        }

        Battle3037D0Object3* wave = (Battle3037D0Object3*)memory;

        if (wave != 0)
        {
            set_shared_texture((Battle39B040Object2*)wave, 0x12, 4);
            set_ring_shape((Battle3AE210Object*)wave, 0x80808080, 0x80808080, 100.0f, -50.0f, 0.0f);
            func_004CCBE0(self->unk90, &direction);
            wave->unk910 = direction;
            wave->func_slot20((s32)self->unk2fc0);
            start_size.x = 500.0f;
            start_size.w = 1.0f;
            end_size.w = 1.0f;
            start_size.z = 0.0f;
            start_size.y = 500.0f;
            Battle3037D0Object4* first_layer = (Battle3037D0Object4*)&wave->unk970;
            end_size.x = 300.0f;
            end_size.y = 300.0f;
            end_size.z = 0.0f;
            wave->unk970 = start_size;
            vu0_scale_xyz(first_layer->unk10, &end_size, 0.5f);

            first_layer->unk30 = -400.0f;
            first_layer->unk34 = -100.0f;
            first_layer->unk34 *= 0.5f;
            Battle3037D0Object4* second_layer = (Battle3037D0Object4*)&wave->unk9b0;
            second_layer->unk00 = start_size;
            vu0_scale_xyz(second_layer->unk10, &end_size, 0.5f);
            second_layer->unk30 = -400.0f;
            second_layer->unk34 = -100.0f;
            second_layer->unk34 *= 0.5f;
            bool is_added = 0;

            if (wave->func_slot108((s32)second_layer, (s32)first_layer) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 0, 2);

                if (slot >= 0)
                {
                    is_added = 1;
                    wave->unk820 = 2;
                    wave->unk824 = slot;
                }
            }

            if (!is_added)
            {
                wave->func_slot10();
                func_00121FE0(0);
            }
        }
    }
}

struct Battle303A80Object
{
    Battle303A80Object6* unk00;
};

struct Battle303A80Object6
{
    u8 unk00[0x70];
    Battle303A80Object2* unk70;
};

struct Battle303A80Object2
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent within 120 of a point.
 * @param self Enemy that acts.
 * @param point Center of the area.
 * @return Whether anybody was hit. It is also set once the battle is over.
 */
u8 hit_enemies_near_enemy_cliff(BattleEnemyCliffActor* self, FieldVec4A* point)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_position;
    bool has_hit = 0;

    if (g_battle->status->phase <= 4)
    {
        Battle303A80Object* app = (Battle303A80Object*)&g_battle->app;
        Battle303A80Object2* model_scale = app->unk00->unk70;
        s32 side = battle_get_side(self->target, 0) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = model_scale->unk78[index];

            if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, 0) & 0xFF) && !battle_actor_is_down(actor) &&
                !is_out_of_battle((const BattleObjectB84*)actor) &&
                battle_point_near_actor((Battle3ACC50Object*)point, (Battle3ACC50Object2*)actor, 120.0f) != 0)
            {
                position = actor->position;
                vu0_subtract_xyz(&direction, &position, point);
                direction.y = 0.0f;
                func_004CF5E0(&direction);
                hit_position.x = point->x + 150.0f * direction.x;
                hit_position.y = self->position.y - 100.0f;
                hit_position.z = point->z + 150.0f * direction.z;
                self->tackle_position = hit_position;
                battle_apply_attack_hit(self, actor, &hit_position, 1, self->action, 0, 0x100, 0, 0);
                has_hit = 1;
            }

            index++;
        }
    }
    else
    {
        has_hit = 1;
    }

    return has_hit;
}

class Battle303C60Object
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
    u8 unka0[0x4B];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleEnemyCliffActor* unk334;
    BattleEnemyCliffActor* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xB6];
    s8 unk458;
};

struct Battle303C60Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

class Battle303C60Object2
{
public:
    u8 unk00[0x18];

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

s32 func_00100AC0(u32 value0, s32 value1);

void battle_set_part_frame(BattlePartSet* object, float value);

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run Fiery Tackle: rush at the target until he hits somebody, gets stuck or 120 ticks have passed. */
void BattleEnemyCliffActor::update_skill_3()
{
    s32 marker;
    FieldVec4A position3;
    FieldVec4A rotation;
    FieldVec4A position4;
    FieldVec4A direction;
    FieldVec4A position5;
    FieldVec4A direction2;
    FieldVec4A position2;
    FieldVec4A tackle_position;
    FieldVec4A direction3;
    FieldVec4A velocity;
    FieldVec4A angles;
    FieldVec4A position6;
    FieldVec4A velocity2;
    FieldVec4A velocity3;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        void* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2C));
        Battle303C60Object* effect = (Battle303C60Object*)new (0) BattleBurstTackleEffect;
        Battle303C60Object* effect2 = effect;

        if (effect2 != 0)
        {
            position3 = this->position;
            effect2->unk60 = position3;
            rotation = ((Battle303C60Object6*)sound_emitter)->unk30;
            effect2->unk90 = rotation;
            effect2->unk334 = this;
            effect2->unk338 = this;
            ((Battle303C60Object2*)&effect2->unk290)->func_slot2C();
            effect2->unk458 = 0;
            bool has_failed = 1;
            u8 is_loaded = effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x20),
                                                battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x21), 0, 0);

            if (is_loaded)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 2);

                if (slot >= 0)
                {
                    effect2->unk39f = 1;
                    effect2->unk3a1 = 1;
                    effect2->unk298 = 3;
                    has_failed = 0;
                    effect2->unk29c = 0;
                    effect2->unk290 = 2;
                    effect2->unk294 = slot;
                    this->skill_effect.pool = 2;
                    this->skill_effect.slot = slot;
                    this->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                }
            }

            if (has_failed)
            {
                effect2->func_slot10();
                effect2 = 0;
                func_00121FE0(0);
            }
        }

        this->skill_effect.object = (BattleEffect*)effect2;
        break;
    case 1:
        this->tackle_position = this->position;

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 11.0f))
        {
            position4 = this->position;
            position4.y -= 120.0f;
            func_004CCBE0(&this->rotation, &direction);
            vu0_move_along_xyz(&position5, &position4, &direction, 200.0f);
            u8 has_hit = hit_enemies_near_enemy_cliff(this, &position5);

            if (has_hit)
            {
                end_enemy_cliff_tackle((Battle3037D0Object5*)this);
                action_step = 100;
                return;
            }
        }

        if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            func_004CCBE0(&this->rotation, &direction2);
            direction2.x *= 125.0f;
            direction2.y = 0.0f;
            direction2.z *= 125.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&direction2, 0, 1);
            this->turn_limit = 0.08726646f;
            tackle_time = 0.0f;
            set_motion_repeat((BattlePartSet*)part_set.parts, (u8)1);
            Battle303C60Object* skill_effect = (Battle303C60Object*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                          (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded2)
                {
                    skill_effect->unkeb = 0;
                    battle_set_part_frame((BattlePartSet*)skill_effect->unk1f0, (float)17.0f);
                }
                else
                {
                    this->skill_effect.object = 0;
                }
            }

            action_step++;
            return;
        }

        if (g_battle->status->phase >= 6)
        {
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)27.0f);
            Battle303C60Object* skill_effect2 = (Battle303C60Object*)this->skill_effect.object;

            if (skill_effect2 != 0)
            {
                bool is_loaded3 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                          (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded3)
                {
                    battle_set_part_frame((BattlePartSet*)skill_effect2->unk1f0, (float)27.0f);
                }

                this->skill_effect.object = 0;
            }

            action_step = 100;
        }

        break;
    case 2:
        const FieldVec4A* position = &this->position;
        position2 = *position;
        position2.y -= 120.0f;
        tackle_position = this->tackle_position;

        this->tackle_position = position2;
        float turn_limit = this->turn_limit;
        turn_limit += 0.004363323f * D_1B6688;
        turn_limit = ee_min(turn_limit, 0.43633232f);
        this->turn_limit = turn_limit;
        func_004CCBE0(&this->rotation, &direction3);
        turn_direction_by_yaw_pitch(&this->position, (void*)((s32)this->target + 0x60), (Battle3AE190Object*)&direction3, turn_limit, (float)0.0f);
        velocity = direction3;
        velocity.x *= 125.0f;
        velocity.y = 0.0f;
        velocity.z *= 125.0f;
        knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction3, 0.0f);
        func_004CE4C0((void*)&this->rotation, (const void*)(void*)&angles);
        vu0_move_along_xyz(&position6, &position2, &direction3, 200.0f);
        u8 has_hit2 = hit_enemies_near_enemy_cliff(this, &position6);
        bool is_blocked = 0;

        if (has_hit2 == 0)
        {
            if (!battle_actor_is_down(this->target) && !is_out_of_battle((const BattleObjectB84*)this->target))
            {
                if (vector_distance(&position2, &tackle_position) < 30.0f)
                {
                    is_blocked = 1;
                }
            }
            else
            {
                action_step++;
                return;
            }
        }
        else
        {

            clear_vector((LibVector4*)&velocity2);
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity2, 0, 1);
        }

        if (has_hit2 || is_blocked)
        {
            end_enemy_cliff_tackle((Battle3037D0Object5*)this);
            action_step++;
            return;
        }

        float time = tackle_time + D_1B6688;
        tackle_time = time;

        if (!(time < 120.0f))
        {
            set_motion_repeat((BattlePartSet*)part_set.parts, (u8)0);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)27.0f);
            Battle303C60Object* skill_effect3 = (Battle303C60Object*)this->skill_effect.object;

            if (skill_effect3 != 0)
            {
                bool is_loaded4 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                          (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded4)
                {
                    skill_effect3->unkeb = 1;
                    battle_set_part_frame((BattlePartSet*)skill_effect3->unk1f0, (float)27.0f);
                }

                this->skill_effect.object = 0;
            }

            action_step++;
            velocity3 = direction3;
            velocity3.x *= 25.0f;
            velocity3.y = 0.0f;
            velocity3.z *= 25.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity3, 0, 1);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle304390Object4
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
    BattleEnemyCliffActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Electric Fists: create two attacks one after the other, each placed behind him so that it lines up with
 *        its model.
 */
void BattleEnemyCliffActor::update_skill_2()
{
    Battle304390Object4 settings;
    FieldVec4A attack_position;
    FieldVec4A direction2;
    FieldVec4A attack_position2;
    FieldVec4A direction3;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        this->skill_effect.object = 0;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x2B));
        break;
    case 1:
        action_step = step + 1;
        settings.unk20 = 0;
        settings.unk00 = (s32)&effect_records;
        settings.unk1c = 0;
        settings.unk04 = 0x1D;
        settings.unk14 = 0;
        settings.unk08 = 0x1F;
        settings.unk0c = 30;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk20 = 7;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E39C0);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)19.0f, (float)30.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)44.0f, (float)52.0f);
            s32 window3 = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)77.0f, (float)85.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, (u32)0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window2, (u32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (float)60.0f, (float)25.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (u32)0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (u32)0xFF);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = attack;
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 33.0f))
        {
            battle_actor_turn_to_actor(this, this->target, (float)0.050000004f);
            action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 36.0f))
        {
            action_step++;
            BattleEffect* skill_effect = this->skill_effect.object;

            if (skill_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                         (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded)
                {
                    func_004CCBE0(&rotation, &direction2);
                    vu0_move_against_xyz(&attack_position, (u8*)&position, &direction2, 360.277f);
                    skill_effect->position = attack_position;
                    const FieldVec4A* direction = &rotation;
                    skill_effect->rotation = *direction;
                    return;
                }

                this->skill_effect.object = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 68.0f))
        {
            battle_actor_turn_to_actor(this, this->target, (float)0.083333336f);
            action_step++;
            return;
        }

        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 73.0f))
        {
            action_step++;
            BattleEffect* skill_effect2 = this->skill_effect.object;

            if (skill_effect2 != 0)
            {
                bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                          (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded2)
                {
                    func_004CCBE0(&rotation, &direction3);
                    vu0_move_against_xyz(&attack_position2, (u8*)&position, &direction3, 442.233f);
                    skill_effect2->position = attack_position2;
                    const FieldVec4A* direction = &rotation;
                    skill_effect2->rotation = *direction;
                    return;
                }

                this->skill_effect.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle304820Object6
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
    BattleEnemyCliffActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle304820Object2
{
    float unk00;
    float unk04;
};

struct Battle304820Object3
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle304820Object3 D_3E3660[];

/** @brief Run Infinity Kick: a series of kicks, each with a turn to the target first. */
void BattleEnemyCliffActor::update_skill_1()
{
    Battle304820Object6 settings;
    FieldVec4A direction2;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        void* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2A));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        settings.unk08 = 0x1C;
        settings.unk04 = 0x1A;
        s32 position = (s32) & this->position;
        settings.unk0c = 0x1B;
        settings.unk10 = position;
        settings.unk18 = (s32)&rotation;
        settings.unk20 = 10;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 12.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E39C0);
            add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 28.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 4, 54.0f, 70.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)attack, 4, 94.0f, 100.0f);
            s32 window3 = add_attack_window((Battle3C8390Object2*)attack, 4, 114.0f, 118.0f);
            s32 window4 = add_attack_window((Battle3C8390Object2*)attack, 4, 131.0f, 134.0f);
            s32 window5 = add_attack_window((Battle3C8390Object2*)attack, 4, 158.0f, 162.0f);
            s32 window6 = add_attack_window((Battle3C8390Object2*)attack, 4, 175.0f, 180.0f);
            s32 window7 = add_attack_window((Battle3C8390Object2*)attack, 4, 204.0f, 213.0f);
            s32 window8 = add_attack_window((Battle3C8390Object2*)attack, 4, 234.0f, 242.0f);
            s32 window9 = add_attack_window((Battle3C8390Object2*)attack, 4, 264.0f, 270.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
            set_attack_windows_down_chance((s32)attack, window2, window9, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, (float)30.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window2, (float)24.0f, (float)38.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window2, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (float)22.0f, (float)30.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window4, (float)26.0f, (float)32.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window5, (float)26.0f, (float)25.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window6, (float)26.0f, (float)35.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window7, (float)35.0f, (float)45.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window7, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window8, (float)35.0f, (float)12.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window9, (float)20.0f, (float)90.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window9, (u32)0x169);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = attack;
        break;
    case 0xD:
    case 0xB:
    case 9:
    case 7:
    case 5:
    case 3:
    case 1:
        Battle304820Object2* row = (Battle304820Object2*)&D_3E3660[step >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < row->unk00))
        {
            battle_actor_turn_to_actor(this, this->target, row->unk04);
            action_step++;
        }

        break;
    case 0xE:
    case 0xC:
    case 10:
    case 8:
    case 6:
    case 4:
    case 2:
        Battle304820Object3* row2 = &D_3E3660[(step - 1) >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < row2->unk08))
        {
            BattleEffect* skill_effect = this->skill_effect.object;

            if (skill_effect != 0)
            {
                func_004CCBE0(&rotation, &direction2);
                vu0_move_against_xyz((u8*)&skill_effect->position, (u8*)&this->position, &direction2, row2->unk0c);
                const FieldVec4A* direction = &rotation;
                skill_effect->rotation = *direction;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/**
 * @brief Run the light follow-up attack. When the target is low he mostly falls back to the attack for the middle
 *        distance.
 * @param self Enemy that acts.
 */
void update_enemy_cliff_light_follow_up(BattleEnemyCliffActor* self)
{
    FieldVec4A position;
    FieldVec4A position2;

    switch (self->action_step)
    {
    case 0:
        position = self->position;
        position2 = self->target->position;

        if (position.y - position2.y < 150.0f && resident_random_fraction() <= 0.8f)
        {
            self->action = 1;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            s32 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        self->action_step++;
        break;
    case 1:
        BattleActionData* action_data = self->action_data[self->action];
        action_data->knockback_forward = 0xF;
        action_data->knockback_up = 0x2D;
        self->action_step++;
        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 15.0f))
        {
            BattleActionData* action_data2 = self->action_data[self->action];
            action_data2->knockback_forward = 40;
            action_data2->knockback_up = 60;
            self->action_step++;
        }

        break;
    }
}

class Battle304EF0Object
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

    virtual void func_slot5C(s32 value0);

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(s32 value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[851];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    s8 unk573;
    u8 unk574[0x4BC];
    FieldVec4A unka30;
    u8 unka40[0x7C];
    float unkabc;
    u8 unkac0[0xC4];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle304EF0Object4* unkbf8[2298];
    u8 unk2fe0;
};

struct Battle304EF0Object4
{
    u8 unk00[0x21];
    u8 unk21;
};

/**
 * @brief Go on with another attack. After the close light attack that is one of the next two light attacks, after a
 *        heavy attack it takes a target high above him.
 * @param self Enemy that acts.
 * @return Whether another attack was started.
 */
u8 try_enemy_cliff_follow_up_attack(Battle304EF0Object* self)
{
    FieldVec4A position;
    FieldVec4A position2;
    s32 next_action;
    bool can_follow_up = 0;

    if (self->unk2fe0 != 0 && battle_part_is_finished((BattlePartSet*)self->unk1f0))
    {
        u8 action = self->unk561;

        if (action == 0)
        {
            if (self->unk2fe0 != 0 && resident_random_fraction() <= 0.4f)
            {
                if (resident_random_fraction() <= 0.5f)
                {
                    next_action = 1;
                }
                else
                {
                    next_action = 2;
                }

                can_follow_up = 1;
            }

            goto block_17;
        }

        if (action == 6)
        {
            position = self->unk60;
            position2 = self->unkb88->position;

            if (!(position.y - position2.y < 150.0f))
            {
                if (resident_random_fraction() <= 0.5f)
                {
                    next_action = 3;
                }
                else
                {
                    next_action = 9;
                }

                can_follow_up = 1;

                if (next_action == 3)
                {
                    clear_vector((LibVector4*)&self->unka30);
                    self->unkabc = 8.0f + 3.0f * resident_random_fraction();
                    self->func_slot84(next_action & 0xFF);
                    start_path_to_destination((BattleEnemyActor*)self);
                    battle_actor_set_state((Battle2A0720Object4*)self, 1);
                    self->unk55f = 5;
                    return 1;
                }
            }
        }
    }

block_17:

    if (can_follow_up)
    {
        float reach = (float)(u32)self->unkbf8[next_action]->unk21;

        if (!(0.0625f * self->unkb84->scaled_fury < reach))
        {
            self->unk570 = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
            self->unk561 = next_action;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)self->unkb88, 0.05f);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            battle_actor_use_fury((BattleActor*)self, reach);
            play_attack_voice((BattleActor*)self, 1);

            if (next_action >= 6)
            {
                func_002709E0((BattleEffectBody*)self, 1, 0);
            }
            else
            {
                func_002709E0((BattleEffectBody*)self, 0, 0);
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Run a light attack. When the target is high above him he switches to the follow-up attack.
 * @param self Enemy that acts.
 */
void update_enemy_cliff_light_attack(BattleEnemyCliffActor* self)
{
    if (self->action_step == 0)
    {
        FieldVec4A position = self->position;
        FieldVec4A position2 = self->target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            self->action = 3;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            battle_actor_turn_to_actor(self, self->target, 0.0f);
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        if (self->action == 3)
        {
            self->action = 1;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags2 = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
        }

        self->action_step++;
    }
}

/** @brief Run the current attack. */
void BattleEnemyCliffActor::update_attack()
{
    s32 action = this->action;

    switch (action)
    {
    case 0:
        if (try_enemy_cliff_follow_up_attack((Battle304EF0Object*)this) != 0)
        {
            return;
        }
    case 1:
        update_enemy_cliff_light_attack(this);
        break;
    case 2:
        switch (action_step)
        {
        case 0:
            BattleActionData* action_data = this->action_data[action];
            action_data->knockback_forward = 20;
            action_data->knockback_up = 0x23;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 20.0f))
            {
                BattleActionData* action_data2 = this->action_data[this->action];
                action_data2->knockback_forward = 40;
                action_data2->knockback_up = 0xF;
                action_step++;
            }

            break;
        }

        break;
    case 3:
        update_enemy_cliff_light_follow_up(this);
        break;
    case 6:
        if (try_enemy_cliff_follow_up_attack((Battle304EF0Object*)this) != 0)
        {
            return;
        }

        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_skill(BattleEnemyCliffActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->skill_effect.release(0.035714287f);
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Fists of Fury: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_fists_of_fury(BattleEnemyCliffActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->skill_effect.release(0.035714287f);
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Electric Fists: release the sequence. The effect only fades when it has not reached frame 77.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_electric_fists(BattleEnemyCliffActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    BattleEffect* skill_effect = self->skill_effect.object;

    if (skill_effect != 0)
    {
        if (battle_get_part_frame(&self->part_set) < 77.0f)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                skill_effect->is_fading = 1;
                skill_effect->fade_rate = 0.035714287f;
            }

            self->skill_effect.clear();
            return;
        }

        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Infinity Kick: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_infinity_kick(BattleEnemyCliffActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->skill_effect.release(0.035714287f);
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Clean up the running skill when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyCliffActor::on_state_change(u8 new_state, u8 previous_state)
{
    has_hit_target = 0;
    has_hit = 0;
    u8 action = this->action;

    if (action >= 0x12)
    {
        s32 new_state2 = new_state;

        if (new_state2 == 6 || new_state2 == 7 || new_state2 == 0x10)
        {
            switch (action)
            {
            case 0x12:
                stop_enemy_cliff_infinity_kick(this);
                break;
            case 0x13:
                stop_enemy_cliff_electric_fists(this);
                break;
            case 20:
                void* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                BattleEffect* skill_effect = this->skill_effect.object;

                if (skill_effect != 0)
                {
                    bool is_loaded = this->skill_effect.is_registered();

                    if (is_loaded)
                    {
                        skill_effect->advances_motion = 1;
                        battle_set_part_frame(&skill_effect->part_set, 27.0f);
                    }

                    this->skill_effect.object = 0;
                }

                break;
            case 0x15:
                stop_enemy_cliff_fists_of_fury(this);
                break;
            default:
                stop_enemy_cliff_skill(this);
                break;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyCliffActor::BattleEnemyCliffActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
    stand_blend_frames = 10.0f;
    walk_speed = 0.75f;
    has_hit_target = 0;
    has_hit = 0;
}
