#include "overlays/3454-00/enemies/dragon_zombie.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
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
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;

class BattleActor;

extern u8 D_3E1E30[];
extern u8 D_3E1E40[];
extern s32 D_3E1E50[];
extern s32 D_3E1E54[];
extern s32 D_3E1E58[];
extern s32 D_3E1E5C[];
extern FieldVec4A D_3E1E60[];
extern const char g_dummy_box23_text[];

/**
 * @brief Attack back in the direction of an attacker.
 * @param self Enemy.
 * @param attacker Actor that hit the enemy.
 */
void splash_dragon_zombie_attacker(BattleDragonZombieActor* self, BattleActor* attacker)
{
    BattleAttackSettings settings;
    settings.data = &self->effect_records;
    settings.model_entry = D_3E1E50[0];
    settings.animation_entry = D_3E1E54[0];
    settings.shape_entry = D_3E1E58[0];
    void* emitter = (void*)((s32)attacker->sound_emitter);
    FieldVec4A hit_direction;
    get_direction_between_nodes(self, self->sound_emitter, (LibTransform*)emitter, &hit_direction);
    settings.direction = &hit_direction;
    vu0_add_scaled_xyz(&hit_direction, &hit_direction, &self->position, 30.0f);
    settings.position = &hit_direction;
    settings.attack_kind = 1;
    settings.attack_index = 5;
    settings.hit_interval = 80.0f;
    settings.target = (BattleActor*)attacker;
    settings.attacker = self;
    settings.emitter_count = D_3E1E5C[0];
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        ((BattleGeneralAttack*)attack)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)&self->effect_records, 0x1D), 0);
        BattleActionData* action_data = (BattleActionData*)self->action_data[5];
        BattleActionTiming* entry = (BattleActionTiming*)action_data->timings;
        attack->set_window_sound(attack->add_window(4, (float)(u32)entry->start_frame, (float)(u32)entry->end_frame), action_data->hit_sound);
    }
}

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
void BattleDragonZombieActor::shoot_dragon_zombie_flight(Battle345B10Object3* files, FieldVec4A* position, Battle345B10Object5* direction,
                                Battle345B10Object6* rotation, float duration)
{
    BattleGeneralFlightModel* flight = (BattleGeneralFlightModel*)new (0) BattleGeneralFlightModel;

    if (flight != 0)
    {
        flight->target = (void*)((s32)target);
        flight->attacker = this;
        ((Battle345B10Object2*)&flight->pool)->func_slot2C();
        s32 action = this->action;
        flight->attack_kind = 1;
        flight->attack_index = action;
        ((BattleFlightState*)&flight->speed)->set_homing(0, 0, 0.0f);
        BattleIndexedData* records = &effect_records;
        flight->end_mode = 1;
        flight->end_limit = duration;
        flight->deletes_itself = 1;
        flight->speed = D_3E1E60[0];
        flight->position = (*position);
        flight->rotation = rotation->unk00;
        flight->direction = direction->unk00;
        flight->takes_rotation_direction = 0;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);

        bool has_failed = 1;

        if (record_entry2 != 0 && flight->load((void*)(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00)), record_entry2, 1) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(flight, 1, 2);

            if (slot >= 0)
            {
                flight->hit_mode = 1;
                flight->pool = 2;
                flight->slot = slot;
                ((BattleFireBoltEffect*)flight)->start_model_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1D), 0);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            flight->destroy();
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
        float frame = motion_player.get_frame();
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
                    this->breath->start_breath_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1C));
                }
            }

            action_step++;
        }

        break;
    case 1:
        records = (Battle345D60Object3*)((s32)action_data[action] + 0x20);
        float frame2 = motion_player.get_frame();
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

    enemy_update_action();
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
        float frame = motion_player.get_frame();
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
                    this->breath->start_breath_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1B));
                }
            }

            action_step++;
        }

        break;
    case 1:
        records = (Battle345F80Object3*)((s32)action_data[action] + 0x20);
        float frame2 = motion_player.get_frame();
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

    enemy_update_action();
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
            BattleActionTiming* target4 = &action_data[action]->timings[0];

            if (!(motion_player.get_frame() < (float)(u32)target4->start_frame))
            {
                Battle3461A0Object4* shot_node = this->shot_node;

                if (shot_node != 0)
                {
                    if (shot_node->unk61 == 0)
                    {
                        shot_node->func_slot60();
                    }

                    muzzle_position = func_004DA6F0(this->shot_node);
                    lib_matrix_to_quaternion((FieldVec4B*)&rotation, (const LibMatrix44Value*)&sound_emitter->transform);
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&forward);
                    shoot_dragon_zombie_flight((Battle345B10Object3*)D_3E1E40, &muzzle_position, &forward, &rotation, 700.0f);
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
            BattleActionTiming* timing = &action_data[action2]->timings[0];

            if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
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
                        this->breath->start_breath_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1C));
                    }
                }

                action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action2]->timings[0];

            if (!(motion_player.get_frame() < (float)(u32)timing2->end_frame))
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

    enemy_update_action();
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
    splash_dragon_zombie_attacker((BattleDragonZombieActor*)this, (BattleActor*)attacker);
    record_enemy_damage((BattleEnemyActor*)this, (BattleActor*)attacker, unused, unused2, hp_damage, mp_damage, unused3);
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

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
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

    shot_node = (Battle3461A0Object4*)lib_find_named_entry((LibEntryManager*)model, g_dummy_box23_text);
    find_model_joints((Battle2A1390Object4*)this);
}
