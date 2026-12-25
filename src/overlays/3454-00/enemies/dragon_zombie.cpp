#include "overlays/3454-00/enemies/dragon_zombie.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle345970Object;
struct Battle345970Object3;
struct Battle345970Object4;
class Battle346700Object;
class Battle346700Object2;
class Battle346700Object5;
struct Battle3B3AB0Object3;

extern u8 D_3E1E30[];
extern u8 D_3E1E40[];
extern s32 D_3E1E50[];
extern s32 D_3E1E54[];
extern s32 D_3E1E58[];
extern s32 D_3E1E5C[];
extern FieldVec4A D_3E1E60[];
extern u8 D_3E3E18[];

float func_004CCBE0(void* object0, void* object1);

struct Battle345970Object5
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
    Battle345970Object3* unk24;
    Battle345970Object4* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle345970Object3
{
    u8 unk00[0x58];
    Battle27C5C0Object* unk58;
    u8 unk5c[0x4];
    u8 unk60[2988];
    Battle345970Object* unkc0c;
    u8 unkc10[0xB0];
    u8 unkcc0[1];
};

struct Battle345970Object4
{
    u8 unk00[0x58];
    s32 unk58;
};

struct Battle345970Object
{
    u8 unk00[0x20];
    u8 unk20[50];
    u16 unk52;
};

struct Battle345970Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/**
 * @brief Attack back in the direction of an attacker.
 * @param self Enemy.
 * @param attacker Actor that hit the enemy.
 */
void splash_dragon_zombie_attacker(Battle345970Object3* self, Battle345970Object4* attacker)
{
    Battle345970Object5 settings;
    FieldVec4A hit_direction;
    settings.unk00 = (s32)self->unkcc0;
    settings.unk20 = 0;
    settings.unk1c = 0;
    settings.unk14 = 0;
    settings.unk18 = 0;
    settings.unk04 = D_3E1E50[0];
    settings.unk08 = D_3E1E54[0];
    settings.unk0c = D_3E1E58[0];
    void* emitter = (void*)attacker->unk58;
    get_direction_between_nodes(self, self->unk58, (Battle27C5C0Object2*)emitter, &hit_direction);
    settings.unk14 = (s32)&hit_direction;
    vu0_add_scaled_xyz(&hit_direction, &hit_direction, self->unk60, 30.0f);
    settings.unk10 = (s32)&hit_direction;
    settings.unk2c = 1;
    settings.unk30 = 5;
    settings.unk34 = 80.0f;
    settings.unk28 = attacker;
    settings.unk24 = self;
    settings.unk20 = D_3E1E5C[0];
    void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

    if (attack != 0)
    {
        start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 0x1D), 0);
        Battle345970Object* action_data = self->unkc0c;
        Battle345970Object2* entry = (Battle345970Object2*)action_data->unk20;
        set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack,
                                add_attack_window((Battle3C8390Object2*)attack, 4, (float)(u32)entry->unk02, (float)(u32)entry->unk04), action_data->unk52);
    }
}

class Battle345B10Object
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
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleDragonZombieActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
};

class Battle345B10Object2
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

struct Battle345B10Object4
{
    FieldVec4A unk00;
};

struct Battle345B10Object6
{
    FieldVec4A unk00;
};

struct Battle345B10Object5
{
    FieldVec4A unk00;
};

struct Battle345B10Object3
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Shoot a flying attack.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the flight.
 * @param direction Direction of the flight.
 * @param rotation Rotation.
 * @param duration Life time in ticks.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void shoot_dragon_zombie_flight(BattleDragonZombieActor* self, Battle345B10Object3* files, Battle345B10Object4* position, Battle345B10Object5* direction,
                                Battle345B10Object6* rotation, float duration)
{
    Battle345B10Object* flight = (Battle345B10Object*)new (0) BattleGeneralFlightModel;

    if (flight != 0)
    {
        flight->unk174 = (s32)self->target;
        flight->unk178 = self;
        ((Battle345B10Object2*)&flight->unkd0)->func_slot2C();
        s32 action = self->action;
        flight->unk198 = 1;
        flight->unk19c = action;
        set_flight_homing((Battle3C9A30Object*)&flight->unk220, 0, 0, 0.0f);
        void* records = (void*)((s32)self + 0xCC0);
        flight->unkd8 = 1;
        flight->unkdc = duration;
        flight->unk2b5 = 1;
        flight->unk220 = D_3E1E60[0];
        flight->unk60 = position->unk00;
        flight->unk90 = rotation->unk00;
        flight->unkf0 = direction->unk00;
        flight->unk1e2 = 0;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);

        bool has_failed = 1;

        if (record_entry2 != 0 && flight->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

            if (slot >= 0)
            {
                flight->unk1da = 1;
                flight->unkd0 = 2;
                flight->unkd4 = slot;
                start_model_effect_sequencer((BattleFireBoltEffect*)(Battle3B3AB0Object3*)flight,
                                             (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1D), 0);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            flight->func_slot10();
            FlushCache(0);
        }
    }
}

struct Battle345D60Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle345D60Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDragonZombieActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe. */
void BattleDragonZombieActor::update_skill_2()
{
    Battle345D60Object5 settings;
    Battle345D60Object3* records;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            s32 joint = (s32)control_joint3;

            if (joint != 0)
            {
                records = (Battle345D60Object3*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1A), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x16);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, joint, 2, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1C));
                }
            }

            action_step++;
        }

        break;
    case 1:
        records = (Battle345D60Object3*)((s32)action_data[action] + 0x20);
        float frame2 = battle_get_part_frame(&part_set);
        u16 last_frame = records->unk04;
        float breath_end = (float)(u32)last_frame;

        if (!(frame2 < breath_end))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle345F80Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle345F80Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDragonZombieActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 1: breathe. */
void BattleDragonZombieActor::update_skill_1()
{
    Battle345F80Object5 settings;
    Battle345F80Object3* records;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            s32 joint = (s32)control_joint3;

            if (joint != 0)
            {
                records = (Battle345F80Object3*)&effect_records;
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x19), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x15);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, joint, 2, 1, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1B));
                }
            }

            action_step++;
        }

        break;
    case 1:
        records = (Battle345F80Object3*)((s32)action_data[action] + 0x20);
        float frame2 = battle_get_part_frame(&part_set);
        u16 last_frame = records->unk04;
        float breath_end = (float)(u32)last_frame;

        if (!(frame2 < breath_end))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle3461A0Object4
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
};

struct Battle3461A0Object10
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDragonZombieActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run the attacks: shoot from a node of the model. */
void BattleDragonZombieActor::update_attack()
{
    FieldVec4A muzzle_position;
    Battle345B10Object5 forward;
    Battle345B10Object6 rotation;
    Battle3461A0Object10 settings;
    void* records;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }
    }

    s32 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* target4 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)target4->start_frame))
            {
                Battle3461A0Object4* shot_node = this->shot_node;

                if (shot_node != 0)
                {
                    if (shot_node->unk61 == 0)
                    {
                        shot_node->func_slot60();
                    }

                    muzzle_position = func_004DA6F0(this->shot_node);
                    func_004CBAC0(&rotation, (void*)((s32)sound_emitter + 0x90));
                    func_004CCBE0(&rotation, &forward);
                    shoot_dragon_zombie_flight(this, (Battle345B10Object3*)D_3E1E40, (Battle345B10Object4*)&muzzle_position, &forward, &rotation, 700.0f);
                }

                action_step++;
            }

            break;
        }
    }

    s32 action2 = this->action;

    if (action2 == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action2] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                s32 joint = (s32)control_joint3;

                if (joint != 0)
                {
                    records = &effect_records;
                    memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1A), 0x160);
                    settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x16);
                    settings.unk124 = this;
                    settings.unk128 = 1;
                    settings.unk12c = this->action;
                    this->breath = battle_create_breath(this, &settings, joint, 2, 1, 300.0f);

                    if (this->breath != 0)
                    {
                        start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1C));
                    }
                }

                action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action2] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                BattleBreathObject* breath = this->breath;

                if (breath != 0)
                {
                    breath->stop();
                    this->breath = 0;
                }

                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Attack back at the attacker and remember what it did.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param unused3 Unused.
 */
void BattleDragonZombieActor::record_damage_taken(void* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 unused3)
{
    splash_dragon_zombie_attacker((Battle345970Object3*)this, (Battle345970Object4*)attacker);
    record_enemy_damage((Battle28BEC0Object18*)this, (Battle28BEC0Object19*)attacker, unused, unused2, hp_damage, mp_damage, unused3);
}

/**
 * @brief End the breath.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleDragonZombieActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleBreathObject* breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and find the node the shots start at. */
void BattleDragonZombieActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x34:
        variant = 0;
        break;
    case 0x15A:
        variant = 1;
        break;
    case 0x15B:
        variant = 2;
        break;
    case 0x15C:
        variant = 3;
        break;
    case 0x15D:
        variant = 4;
        break;
    }

    shot_node = (Battle3461A0Object4*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3E18);
    find_model_joints((Battle2A1390Object4*)this);
}
