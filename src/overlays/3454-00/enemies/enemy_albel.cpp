#include "overlays/3454-00/enemies/enemy_albel.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

class BattleActor;

#include "overlays/3454-00/enemies/enemy_albel.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/effects/elastic_line_object.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle290590Object3;
struct Battle36DCC0Object3;
struct Battle36EC70Object2;
struct Battle36F550Object2;
struct Battle36F550Object3;

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Remember the actor that was hit last, and whether it was the target.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyAlbelActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    last_hit_actor = (s32)hit_actor;
    has_hit = 1;

    if ((s32)hit_actor == (s32)target)
    {
        has_hit_target = 1;
    }
}

struct Battle36D2C0Object4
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
    BattleEnemyAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run skill 5: make an attack with two hit windows and place it again before the second one. */
void BattleEnemyAlbelActor::update_skill_5()
{
    Battle36D2C0Object4 settings;
    FieldVec4A place;
    FieldVec4A direction;

    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        void* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2E));
        settings.unk00 = (s32)records;
        settings.unk04 = 0x26;
        settings.unk08 = 40;
        settings.unk0c = 0x27;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32) & this->rotation;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 14.0f;
        BattleGeneralAttack* new_attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (new_attack != 0)
        {
            s32 first_window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 29.0f, 42.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 49.0f, 57.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)new_attack, first_window, 0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)new_attack, second_window, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)new_attack, second_window, 60.0f, 10.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)new_attack, second_window, (u32)0x16E);
            skill_attack.pool = settings.unk3a;
            skill_attack.slot = settings.unk38;
            skill_attack.serial = settings.unk3c;
        }

        skill_attack.object = new_attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 49.0f))
        {
            battle_actor_turn_to_actor(this, this->target, (float)0.050000004f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 52.0f))
        {
            action_step++;
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                bool is_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)skill_attack.pool, (s32)skill_attack.slot, skill_attack.serial);

                if (is_loaded)
                {
                    func_004CCBE0(&this->rotation, &direction);
                    vu0_move_against_xyz(&place, (u8*)&position, &direction, 267.563f);
                    attack->position = place;
                    FieldVec4A* rotation = &this->rotation;
                    attack->rotation = *rotation;
                }

                skill_attack.object = 0;
                return;
            }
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

struct Battle36D5D0Object6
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
    BattleEnemyAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle36D5D0Object9
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle36D5D0Object9 D_3E10C0[];

/**
 * @brief Run skill 4: make an attack with four hit windows. Before each pair Albel turns to the target and the attack is placed again.
 */
void BattleEnemyAlbelActor::update_skill_4()
{
    Battle36D5D0Object6 settings;
    FieldVec4A direction;

    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        void* records = &effect_records;
        action_step = step + 1;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2D));
        settings.unk00 = (s32)records;
        settings.unk04 = 0x23;
        settings.unk08 = 0x25;
        settings.unk0c = 0x24;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk1c = (s32)model;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* new_attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (new_attack != 0)
        {
            s32 first_window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 52.0f, 58.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 69.0f, 75.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)new_attack, 8, 92.0f, 101.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)new_attack, 8, 114.0f, 124.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)new_attack, (s32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)new_attack, first_window, (float)60.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)new_attack, second_window, (float)60.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)new_attack, third_window, (float)46.0f, (float)20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)new_attack, third_window, (u32)0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)new_attack, fourth_window, (float)60.0f, (float)25.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)new_attack, fourth_window, (u32)0xFF);
            skill_attack.pool = settings.unk3a;
            skill_attack.slot = settings.unk38;
            skill_attack.serial = settings.unk3c;
        }

        skill_attack.object = new_attack;
        break;
    case 1:
    case 3:
        Battle36D5D0Object9* turn_timing = &D_3E10C0[action_step >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < turn_timing->unk00))
        {
            battle_actor_turn_to_actor(this, this->target, turn_timing->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        s32 pair = (action_step - 1) >> 1;
        Battle36D5D0Object9* place_timing = &D_3E10C0[pair];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < place_timing->unk08))
        {
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                func_004CCBE0(&rotation, &direction);
                vu0_move_against_xyz((u8*)&attack->position, (u8*)&position, &direction, place_timing->unk0c);
                const FieldVec4A* own_rotation = &rotation;
                attack->rotation = *own_rotation;

                if (pair == 0)
                {
                    attack->hit_interval = 4.0f;
                }
                else
                {
                    attack->hit_interval = 15.0f;
                }
            }

            action_step++;

            if (action_step >= 5)
            {
                skill_attack.object = 0;
                return;
            }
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

struct Battle36D9A0Object3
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
    BattleEnemyAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run skill 3: make a long attack with nine hit windows. */
void BattleEnemyAlbelActor::update_skill_3()
{
    Battle36D9A0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        skill_attack.object = 0;
    }

    switch (action_step)
    {
    case 0:
        loop_motion_section(this, 6, 3, 3, 0);
        BattleIndexedData* records = &effect_records;
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x2C));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x20;
        settings.unk00 = (s32)records;
        settings.unk08 = 0x22;
        settings.unk0c = 0x21;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 8.0f;
        BattleGeneralAttack* new_attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (new_attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)new_attack, 8, 115.0f, 149.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 0x10, 136.0f, 163.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 8, 163.0f, 192.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 0x10, 176.0f, 207.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 8, 203.0f, 231.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 0x10, 215.0f, 244.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 4, 145.0f, 175.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 4, 185.0f, 220.0f);
            add_attack_window((Battle3C8390Object2*)new_attack, 4, 226.0f, 260.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)new_attack, 0x20);
            skill_attack.pool = settings.unk3a;
            skill_attack.slot = settings.unk38;
            skill_attack.serial = settings.unk3c;
        }

        skill_attack.object = new_attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 93.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.16666667f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 105.0f))
        {
            BattleGeneralAttack* attack = skill_attack.object;

            if (attack != 0)
            {
                attack->rotation = rotation;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_attack.object = 0;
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

class Battle36DCC0Object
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
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle36DCC0Object3* unk334;
    Battle36DCC0Object3* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3F];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
    s8 unk476;
};

class Battle36DCC0Object2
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

struct Battle36DCC0Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x30];
    Battle36DCC0Object* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
};

struct Battle36DCC0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle36DCC0Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Create the effect that surrounds Albel during his dash skill.
 * @param self Enemy that acts.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_enemy_albel_dash_effect(Battle36DCC0Object3* self)
{
    Battle36DCC0Object4 resource;
    FieldVec4A position;
    FieldVec4A distance;
    FieldVec4A direction;
    Battle36DCC0Object5 color;
    Battle36DCC0Object* new_effect = (Battle36DCC0Object*)new (0) BattleDashEffect;
    Battle36DCC0Object* effect = new_effect;

    if (effect != 0)
    {
        effect->unk334 = self;
        effect->unk338 = self;
        ((Battle36DCC0Object2*)&effect->unk290)->func_slot2C();
        s32 action = self->action;
        effect->unk358 = 1;
        effect->unk35c = action;
        effect->unk90 = self->rotation;
        float center_offset = -0.5f * self->height;
        position = self->position;
        position.y += center_offset;
        distance.x = 30.0f;
        distance.y = 0.0f;
        distance.z = 30.0f;
        distance.w = 0.0f;
        func_004CCBE0(&self->rotation, &direction);
        effect->unk2b0 = direction;
        effect->unk3a2 = 0;
        effect->unk460 = distance;
        effect->unk475 = 1;
        position.x += direction.x * distance.x;
        position.y += distance.y;
        position.z += direction.z * distance.z;
        effect->unk60 = position;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&resource, 0xB), battle_get_indexed_entry((BattleIndexedData*)&resource, 0xC), 0,
                                0) &
            0xFF)
        {
            s32 slot;
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

            if (slot >= 0)
            {
                color.unk00 = 0x3EB33333;
                color.unk04 = 0x3DE147AE;
                color.unk08 = 0x3F147AE1;
                color.unk0c = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)effect, (const FieldVec4A*)&color);
                effect->unk39f = 1;
                effect->unk3a1 = 1;
                effect->unk298 = 1;
                effect->unk29c = 2.0f;
                effect->unk290 = 2;
                effect->unk294 = slot;
                effect->unk350 = 60.0f;
                has_failed = 0;
                self->unk2fc6 = 2;
                self->unk2fc4 = slot;
                self->unk2fc8 = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
            }
        }

        if (has_failed)
        {
            effect->func_slot10();
            effect = 0;
            FlushCache(0);
        }
    }

    self->unk2fc0 = effect;
}

struct Battle36DF70Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xCC];
    s8 unk476;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run skill 2: dash forward inside an effect until something blocks the way or 25 ticks are over. */
void BattleEnemyAlbelActor::update_skill_2()
{
    FieldVec4A velocity;
    FieldVec4A end_velocity;
    FieldVec4A dash_velocity;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        set_motion_hold((BattlePartSet*)part_set.parts, 1);
        action_step++;
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            action_step++;
            action_timer = 0.0f;
            func_004CCBE0(&rotation, &velocity);
            velocity.x *= 50.0f;
            velocity.y = 0.0f;
            velocity.z *= 50.0f;
            velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            create_enemy_albel_dash_effect((Battle36DCC0Object3*)this);
        }

        break;
    case 2:
        func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&position, 2, radius);
        action_timer += g_frame_ticks;
        float speed_x = ee_abs(this->velocity.x);
        float speed_z = ee_abs(this->velocity.z);

        if (speed_x < 20.0f && speed_z < 20.0f)
        {
            if (is_on_ground == 0)
            {
                goto block_13;
            }

            goto block_15;
        }

    block_13:

        if (is_blocked != 0 || !(action_timer < 25.0f))
        {
        block_15:
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, 23.0f);
            set_motion_hold((BattlePartSet*)part_set.parts, 0);
            resume_motion((BattlePartSet*)part_set.parts);
            Battle36DF70Object* effect = dash_effect;

            if (effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, dash_effect_pool, dash_effect_slot, dash_effect_serial);

                if (is_loaded)
                {
                    effect->unk3a9 = 1;
                    effect->unk360 = 0x3D124925;
                    effect->unk476 = 1;
                }

                dash_effect = 0;
                dash_effect_pool = -1;
                dash_effect_slot = -1;
                dash_effect_serial = -1;
            }

            action_step++;

            if (!(action_timer < 25.0f))
            {
                func_004CCBE0(&rotation, &end_velocity);
                end_velocity.x *= 25.0f;
                end_velocity.y = 0.0f;
                end_velocity.z *= 25.0f;
                end_velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&end_velocity, 0, 1);
                return;
            }
        }
        else
        {
            func_004CCBE0(&rotation, &dash_velocity);
            dash_velocity.x *= 50.0f;
            dash_velocity.y = 0.0f;
            dash_velocity.z *= 50.0f;
            dash_velocity.w = 1.0f;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&dash_velocity, 0, 1);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

class Battle36E270Object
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

struct Battle36E270Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyAlbelActor* unk20;
    BattleEnemyAlbelActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

class Battle36E270Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x18];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleEnemyAlbelActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
};

class Battle36E270Object3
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

/** @brief Run skill 1: turn to the target and fire a shot from the hand with an effect. */
void BattleEnemyAlbelActor::update_skill_1()
{
    float marker;
    FieldVec4A start;
    FieldVec4A rotation;
    Battle36E270Object4 settings;
    FieldVec4A direction;
    FieldVec4A angles;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)((s32)this + 0xCC0)), 0x29));
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 40.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            Battle36E270Object* node = (Battle36E270Object*)control_joint2;

            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            void* records = (void*)((s32)this + 0xCC0);
            start.x = node->unk9c;
            start.y = node->unkac;
            start.z = node->unkbc;
            start.w = 1.0f;
            rotation = this->rotation;
            settings.unk1c = 0;
            settings.unk18 = 0;
            settings.unk10 = 0;
            settings.unk14 = 0;
            settings.unk04 = 30;
            settings.unk08 = 0x1F;
            settings.unk0c = (s32)&start;
            settings.unk30 = 0;
            settings.unk00 = (s32)records;
            settings.unk14 = (s32)&rotation;
            settings.unk20 = this;
            settings.unk24 = this;
            void* effect = create_effect_from_settings((Battle3AC3F0Object5*)&settings);

            if (effect != 0)
            {
                start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2A), 0);
            }

            s32 copied_shape_data;
            s32 shape_data;
            bool has_failed;
            BattleKuhazanEffect* shot;
            shot = new (0) BattleKuhazanEffect;

            if (shot != 0)
            {
                shot->target = this->target;
                shot->unk338 = this;
                static_cast<BattleEffectOwner&>(*shot).link_owner();
                s32 action = this->action;
                shot->attack_kind = 1;
                shot->attack_index = action;
                shot->position = start;
                func_004CCBE0(&rotation, &direction);
                turn_direction_by_yaw_pitch(&start, (void*)((s32)this->target + 0x60), (Battle3AE190Object*)&direction, 0.05235988f, 0.0f);
                shot->direction = direction;
                shot->takes_rotation_direction = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&shot->rotation, (float*)&angles);
                shape_data = battle_get_indexed_entry((BattleIndexedData*)records, 0x1D);
                copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records, 30) - shape_data);
                has_failed = 1;

                if (copied_shape_data != 0 && shot->load((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1C), copied_shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                    if (slot >= 0)
                    {
                        start_model_effect_sequencer((BattleFireBoltEffect*)shot, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2B), 0);
                        has_failed = 0;
                        shot->unk290 = 2;
                        shot->unk294 = slot;
                    }
                }

                if (has_failed)
                {
                    shot->destroy();
                    FlushCache(0);
                }
            }

            action_step++;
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

class Battle36E620Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x54];
    u32 unk58;
    u8 unk5c[0x44];
    float unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x28];
    s32 unkd4;
    u8 unkd8[0x118];
    u8 unk1f0[832];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x14];
    union
    {
    u8 unk546;
    BattleFlagBits unk546_bits;
    };
    u8 unk547[0x29];
    u8 unk570;
    u8 unk571[0xEB];
    float unk65c;
    u8 unk660[0x8];
    float unk668;
    u8 unk66c[0x48];
    float unk6b4;
    u8 unk6b8[0x3D8];
    u8 unka90[244];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x246D];
    u8 unk2ff5;
};

/**
 * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
 * @param self Albel who steps.
 * @return One when it is over, otherwise zero.
 */
s32 update_enemy_albel_side_step(Battle36E620Object* self)
{
    float marker;
    s32 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkd4 = -1;
        self->func_slot20(self->unk2ff5, 0.0f, 0, 0);

        if (self->unk6b4 < 15.0f)
        {
            self->unk6b4 = 15.0f;
            self->unk546_bits.overrides_silent_hit = 0;
        }

        if (!(0.0625f * self->unkb84->scaled_fury < 100.0f))
        {
            battle_actor_use_fury((BattleActor*)self, 1.0f);
        }

        play_emitter_sound((ResidentSoundEmitter*)self->unk58, 0x14E, 0x68, 0x5DC);
        self->unk570++;
    case 1:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)self->unka90, 0, 1);
            set_fall_motion_speed((BattleActor*)self);
            self->unk65c = self->unk668;
            self->unk570++;
        }

        break;
    case 2:
        float speed_x = ee_abs(self->unka0);
        float speed_z = ee_abs(self->unka8);

        if (speed_x <= 1.0f && speed_z <= 1.0f && (self->unk530 != 0 || self->unk531 != 0))
        {
            self->unk65c = 1.0f;
            self->unk570++;
        }

        break;
    case 3:
        return 1;
    }

    return 0;
}

class Battle36E800Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    Battle3AD460Object2* unkb88;
    u8 unkb8c[0x2454];
    FieldVec4A unk2fe0;
    u8 unk2ff0[0x6];
    u8 unk2ff6;
};

struct Battle36E800Object2
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle36E800Object3
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 7: rush at the target in up to eight zigzag moves until it is hit.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_zigzag_attack(Battle36E800Object* self)
{
    FieldVec4A old_position;
    FieldVec4A to_target;
    FieldVec4A forward;
    Battle36E800Object2 turned_direction;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A old_position2;
    FieldVec4A to_target2;
    FieldVec4A forward2;
    Battle36E800Object3 turned_direction2;
    FieldVec4A direction2;
    FieldVec4A angles2;

    switch (self->unk570)
    {
    case 0:
        self->unk571 = 0;

        if (choose_open_side(self, 0, 0.7853982f) == 0)
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 0.0f);
            self->unk570 = 1;
        }
        else
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 24.0f);
            self->unk570 = 2;
        }

        self->unk2ff6 = 0;
        set_motion_hold((BattlePartSet*)self->unk1f0, 1);
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            old_position = self->unk60;
            float distance = vector_distance(&old_position, &self->unk2fe0);
            u32 one = 1;
            s32 stops = one & 0xFF;
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            resume_motion((BattlePartSet*)self->unk1f0);

            if (self->unk2ff6 == 0 && !(distance <= 170.0f) && self->unk571 <= 7 && battle_get_angle_to((Battle3AD460Object*)self, self->unkb88) <= 1.5707964f)
            {
                stops = 0;
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 72.0f);
                self->unk570 = 2;
                self->unk571++;
                vu0_subtract_xyz(&to_target, (void*)((s32)self->unkb88 + 0x60), &self->unk60);
                clear_vector((LibVector4*)&forward);
                float angle = battle_get_angle_between(&forward, &to_target, 0);
                angle += 0.43633232f;
                func_004CC2D0(angle, &turned_direction);
                clear_vector((LibVector4*)&direction);
                direction.x = turned_direction.unk08;
                direction.z = turned_direction.unk0c;
                func_004CF5E0(&direction);
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                battle_actor_turn_to((BattleActor*)self, &direction, 0.1f);
            }

            if (stops != 0)
            {
                set_motion_hold((BattlePartSet*)self->unk1f0, 0);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 147.0f);
                self->unk570 = 100;
            }

            self->unk2fe0 = self->unk60;
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            const FieldVec4A* own_position = &self->unk60;
            old_position2 = *own_position;
            float distance2 = vector_distance(&old_position2, &self->unk2fe0);
            u32 one = 1;
            s32 stops2 = one & 0xFF;
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            resume_motion((BattlePartSet*)self->unk1f0);

            if (self->unk2ff6 == 0 && !(distance2 <= 200.0f) && self->unk571 <= 7 && battle_get_angle_to((Battle3AD460Object*)self, self->unkb88) <= 1.4835298f)
            {
                stops2 = 0;
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 46.0f);
                self->unk570 = 1;
                self->unk571++;
                vu0_subtract_xyz(&to_target2, (void*)((s32)self->unkb88 + 0x60), &self->unk60);
                clear_vector((LibVector4*)&forward2);
                float angle2 = battle_get_angle_between(&forward2, &to_target2, 0);
                angle2 -= 0.5235988f;
                func_004CC2D0(angle2, &turned_direction2);
                clear_vector((LibVector4*)&direction2);
                direction2.x = turned_direction2.unk08;
                direction2.z = turned_direction2.unk0c;
                func_004CF5E0(&direction2);
                clear_vector((LibVector4*)&angles2);
                func_004CEE30(&angles2, &direction2, 0.0f);
                battle_actor_turn_to((BattleActor*)self, &direction2, 0.1f);
            }

            if (stops2 != 0)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 98.0f);
                self->unk570 = 3;
            }

            self->unk2fe0 = self->unk60;
        }

        break;
    case 3:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            self->func_slot28();
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle36EC70Object2
{
    u8 unk00[0x520];
    float unk520;

    float get_unk520() const
    {
    return unk520;
    }

    u8 unk524[0x3A];
    u8 unk55e;
};

/**
 * @brief Run attack 6: if the target attacks him, Albel steps to its side and strikes at once.
 * @param self Albel who attacks.
 * @return One while the side step runs, otherwise zero.
 */
u8 update_enemy_albel_counter_attack(BattleEnemyAlbelActor* self)
{
    FieldVec4A step;

    switch (self->action_counter4)
    {
    case 0:
        s32 target_state = ((Battle36EC70Object2*)self->target)->unk55e;

        if ((target_state == 5 || target_state == 10) &&
            battle_get_angle_to((Battle3AD460Object*)(Battle36EC70Object2*)self->target, (Battle3AD460Object2*)self) <= 0.43633232f)
        {
            if (choose_open_side(self, &step, 0.7853982f) == 0)
            {
                self->side_step_motion = 0xD;
                self->action_counter4 = 100;
            }
            else
            {
                self->side_step_motion = 0xE;
                self->action_counter4 = 100;
            }

            float speed = 0.6f * ((Battle36EC70Object2*)self->target)->get_unk520();
            speed = ee_max(speed, 20.0f);
            speed = ee_min(speed, 30.0f);
            step.x *= speed;
            step.y = -8.5f;
            step.z *= speed;
            self->dodge_velocity = step;

            if (self->brief_invincibility_timer < 60.0f)
            {
                self->brief_invincibility_timer = 60.0f;
                self->unk546_bits.overrides_silent_hit = 0;
            }

            func_002709E0(self, 0, 0);
            return 1;
        }

        self->action_counter4++;
        break;
    case 100:
        if (update_enemy_albel_side_step((Battle36E620Object*)self) != 0)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            self->action = 0;
            self->part_index = -1;
            self->set_motion(40, 0.0f, 0, 0);
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)(Battle36EC70Object2*)self->target, 0.1f);
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action_counter4 = 0;
        }

        return 1;
    }

    return 0;
}

struct Battle36EE80Object3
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
    BattleEnemyAlbelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0xC];
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_double_attack(BattleEnemyAlbelActor* self)
{
    float cost;
    Battle36EE80Object3 settings;
    FieldVec4A velocity;

    switch (self->action_step)
    {
    case 0:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)&self->effect_records;
        settings.unk04 = 0x19;
        settings.unk08 = 0x1B;
        settings.unk0c = 0x1A;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 1;
        settings.unk30 = self->action;
        settings.unk34 = 30.0f;
        BattleGeneralAttack* new_attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (new_attack != 0)
        {
            new_attack->shape_follows_node = 1;
            new_attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)new_attack->model, (char*)D_3E3E90);
            s32 window = add_attack_window((Battle3C8390Object2*)new_attack, 4, 24.0f, 48.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)new_attack, window, 0x187);
            make_hit_window_silent((IndexedRecordTableOwnertext_003C1A40*)new_attack, window);
            self->attack.pool = settings.unk3a;
            self->attack.slot = settings.unk38;
            self->attack.serial = settings.unk3c;
        }

        self->attack.object = new_attack;
        set_motion_hold((BattlePartSet*)self->part_set.parts, 1);
        self->action_step++;
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)self->part_set.parts) != 0)
        {
            BattleGeneralAttack* attack = self->attack.object;
            self->attack.object = 0;

            if (attack != 0 && attack->has_hit != 0 && can_pay_attack_fury((Battle290590Object3*)self, 1, 1, &cost, 1.0f) != 0)
            {
                battle_actor_use_fury(self, cost);
                set_motion_hold((BattlePartSet*)self->part_set.parts, 0);
                resume_motion((BattlePartSet*)self->part_set.parts);
                skip_motion_movement((BattlePartSet*)self->part_set.parts);
                battle_set_part_frame((BattlePartSet*)self->part_set.parts, 63.0f);
                self->action_step++;
                func_004CCBE0(&self->rotation, &velocity);
                velocity.x *= 10.0f;
                velocity.y = -5.0f;
                velocity.z *= 10.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
                return 1;
            }

            self->start_next_state();
            return 1;
        }

        break;
    }

    return 0;
}

class Battle36F0E0Object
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

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0xBB];
    float unk62c[11];
    u8 unk658[0x530];
    BattleActor* unkb88;
    u8 unkb8c[0x2464];
    BattleActor* unk2ff0;
    u8 unk2ff4;
    u8 unk2ff5[0x1];
    u8 unk2ff6;
    u8 unk2ff7;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run attack 0: go on with one strike after another as long as they hit. The chance to go on falls with each strike.
 * @param self Enemy that acts.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_repeat_attack(Battle36F0E0Object* self)
{
    s32 marker;
    float cost;
    float chance;

    switch (self->unk570)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            self->unk2ff7 = 0;
            self->unk2ff6 = 0;
            set_motion_hold((BattlePartSet*)self->unk1f0, 1);
            self->unk2ff4 = 0;
            self->unk570++;
        }

        break;
    case 1:
    case 2:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            resume_motion((BattlePartSet*)self->unk1f0);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            bool stops = 1;

            if (self->unk2ff7 != 0)
            {
                if (self->unk2ff6 == 0)
                {
                    self->unkb88 = self->unk2ff0;
                }

                self->unk2ff4++;
                u8 repeat_count = self->unk2ff4;

                if (repeat_count < 6)
                {
                    chance = 1.0f - 0.035f * repeat_count;
                }
                else
                {
                    chance = 0.5f - 0.025f * repeat_count;
                }

                if (resident_random_fraction() <= chance && can_pay_attack_fury((Battle290590Object3*)self, 0, 1, &cost, 1.0f) != 0)
                {
                    battle_actor_use_fury((BattleActor*)self, cost);
                    self->unk2ff7 = 0;
                    self->unk2ff6 = 0;
                    battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);

                    if (self->unk570 == 1)
                    {
                        battle_set_part_frame((BattlePartSet*)self->unk1f0, 34.0f);
                        self->unk570 = 2;
                    }
                    else
                    {
                        battle_set_part_frame((BattlePartSet*)self->unk1f0, 9.0f);
                        self->unk570 = 1;
                    }

                    for (s32 i = 0; i < 11; i++)
                    {
                        self->unk62c[i] = 0.0f;
                    }

                    stops = 0;
                }
            }

            if (stops)
            {
                if (self->unk570 == 1)
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 106.0f);
                    self->unk570 = 4;
                }
                else
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 61.0f);
                    self->unk570 = 3;
                }
            }
        }

        break;
    case 3:
        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            self->func_slot28();
            return 1;
        }

        break;
    }

    return 0;
}

/** @brief Run a normal attack. Each of the five actions has steps of its own. */
void BattleEnemyAlbelActor::update_attack()
{
    s32 marker;
    FieldVec4A velocity;

    switch (action)
    {
    case 0:
        if (update_enemy_albel_repeat_attack((Battle36F0E0Object*)this) != 0)
        {
            return;
        }

        break;
    case 1:
        if (update_enemy_albel_double_attack(this) != 0)
        {
            return;
        }

        break;
    case 6:
        if (update_enemy_albel_counter_attack(this) != 0)
        {
            return;
        }

        break;
    case 7:
        if (update_enemy_albel_zigzag_attack((Battle36E800Object*)this) != 0)
        {
            return;
        }

        break;
    case 8:
        switch (action_step)
        {
        case 0:
            if (get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), (float*)&marker))
            {
                action_step++;
                func_004CCBE0(&rotation, &velocity);
                velocity.x *= 16.0f;
                velocity.y = -22.0f;
                velocity.z *= 16.0f;
                velocity.w = 1.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            }

            break;
        }

        break;
    }

    this->BattleEnemyActor::update_attack();
}

struct Battle36F550Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle36F550Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Handle a state change: end the sequence, the dash effect and the attacks. A skill that is interrupted loses its attack.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEnemyAlbelActor::on_state_change(u8 new_state, u8 previous_state)
{
    void* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    Battle36DF70Object* dash_effect = this->dash_effect;

    if (dash_effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, dash_effect_pool, dash_effect_slot, dash_effect_serial);

        if (is_loaded)
        {
            dash_effect->unk3a9 = 1;
            dash_effect->unk360 = 0x3D124925;
            dash_effect->unk476 = 1;
        }

        this->dash_effect = 0;
        dash_effect_pool = -1;
        dash_effect_slot = -1;
        dash_effect_serial = -1;
    }

    u8 action = this->action;
    s32 state_code = new_state;

    if (action >= 0x12 && (state_code == 6 || state_code == 7 || state_code == 0x10))
    {
        switch (action)
        {
        case 20:
        case 0x15:
        case 0x16:
            if (g_battle->status->phase <= 5)
            {
                Battle36F550Object2* attack = (Battle36F550Object2*)skill_attack.object;

                if (attack != 0)
                {
                    bool is_attack_loaded = skill_attack.is_registered();

                    if (is_attack_loaded)
                    {
                        attack->unk3a9 = 1;
                        attack->unk360 = 0x3D124925;
                    }

                    skill_attack.object = 0;
                    skill_attack.pool = -1;
                    skill_attack.slot = -1;
                    skill_attack.serial = -1;
                }
            }
            else
            {
                skill_attack.object = 0;
            }

            break;
        }

        void* sequencer2 = this->sequencer;

        if (sequencer2 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
            this->sequencer = 0;
        }
    }

    if (previous_state == 5)
    {
        Battle36F550Object3* second_attack = (Battle36F550Object3*)this->attack.object;

        if (second_attack != 0)
        {
            bool is_second_attack_loaded = this->attack.is_registered();

            if (is_second_attack_loaded)
            {
                second_attack->unk3a9 = 1;
                second_attack->unk360 = 0x3D124925;
            }

            this->attack.object = 0;
            this->attack.pool = -1;
            this->attack.slot = -1;
            this->attack.serial = -1;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Create the actor with empty references to its attacks and effects. */
BattleEnemyAlbelActor::BattleEnemyAlbelActor()
{
    skill_attack.object = 0;
    skill_attack.slot = -1;
    skill_attack.pool = -1;
    skill_attack.serial = -1;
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
}
