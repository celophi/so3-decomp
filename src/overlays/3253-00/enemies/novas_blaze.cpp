#include "overlays/3253-00/enemies/novas_blaze.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/flight_inlines.h"

class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

class Battle33F880Object;
struct Battle33F880Object3;

extern const char D_3E7720[];
extern FieldVec4A D_3E5C10[];
extern u8 D_3E5C20[];

class Battle33EAB0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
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
    BattleNovasBlazeActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2E];
    s8 unk39a;
    u8 unk39b[0xC1];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0xC];
    BattleNovasBlazeActor* unk510;
    s32 unk514;
};

class Battle33EAB0Object2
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

class Battle33EAB0Object3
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

struct Battle33EAB0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle33EAB0Object* unk0c;
};

/**
 * @brief Create a fireball above the enemy. It grows before it is thrown.
 * @param self Enemy.
 * @param handle Receives slot and serial of the shot, or null.
 * @return The shot, or zero if it could not be made.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 create_novas_blaze_shot(BattleNovasBlazeActor* self, Battle33EAB0Object4* handle)
{
    FieldVec4A joint_position;
    bool has_failed = 1;
    Battle33EAB0Object* shot = (Battle33EAB0Object*)new (364, D_3E7708) BattleNovasBlazeShot;
    Battle33EAB0Object* shot2 = shot;

    s32 slot = -1;
    s32 serial = -1;

    if (shot2 != 0)
    {
        shot2->unk334 = (s32)self->target;
        shot2->unk338 = self;
        ((Battle33EAB0Object2*)&shot2->unk290)->func_slot2C();
        s32 action = self->action;
        shot2->unk358 = 1;
        shot2->unk35c = action;
        init_flight_homing((FlightHoming*)&shot2->unk460, 0, 0, 0.0f);
        shot2->unk4f5 = 1;
        shot2->unk298 = 1;
        shot2->unk29c = 0x44BB8000;
        set_hit_flash((Battle3B4160Object*)&shot2->unk290, 0x21, 0);
        Battle33EAB0Object3* body_joint = (Battle33EAB0Object3*)self->body_joint;

        if (body_joint == 0)
        {
            func_115C20(378, D_3E7708, 0x18A9A, 0, 0, 0, 0);
        }

        if (body_joint->unk61 == 0)
        {
            body_joint->func_slot60();
        }

        void* records = &((BattleEnemyActor*)self)->effect_records;
        joint_position.x = body_joint->unk9c;
        joint_position.y = body_joint->unkac;
        joint_position.z = body_joint->unkbc;
        joint_position.w = 1.0f;
        joint_position.y -= 80.0f;
        shot2->unk60 = joint_position;
        shot2->unk90 = self->rotation;
        clear_vector((LibVector4*)&joint_position);
        shot2->unk70 = joint_position;
        shot2->unk460 = joint_position;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, 20);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, 0x15) - record_entry);
        s32 record_entry3 = battle_get_indexed_entry((BattleIndexedData*)records, 0x12);

        if (shot2->func_slot54(record_entry3, battle_get_indexed_entry((BattleIndexedData*)records, 0x13), record_entry2, 1) != 0)
        {
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, shot2, 1, 2);

            if (slot >= 0)
            {
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                shot2->unk290 = 2;
                shot2->unk294 = slot;
                shot2->unk39a = 1;
                shot2->unk510 = self;
                shot2->unk4f8 = 0;
                has_failed = 0;
                resident_sound_play_at(g_sound, 352, (ResidentSoundEmitter*)body_joint, 0, 0, 0x7F, -0x3E8);
            }
        }
    }

    if (has_failed)
    {
        if (shot2 != 0)
        {
            shot2->func_slot08(1);
        }

        shot2 = 0;
        FlushCache(0);
        self->action_step = 100;
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = 2;
        handle->unk0c = shot2;
    }

    return (s32)shot2;
}

/** @brief Destroy the object. */
BattleNovasBlazeShot::~BattleNovasBlazeShot()
{
}

/** @brief Run skill 2: attack. */
void BattleNovasBlazeActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5C20, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 15.0f);

        void* effect = (void*)(s32)attack.get();

        if (is_other_object(effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x21), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33F000Object2
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x230];
    FieldVec4A unk2b0;
    u8 unk2c0[0xA0];
    s32 unk360;
    u8 unk364[0x32];
    s8 unk3a2;
    u8 unk3a3[0x5];
    s8 unk3a9;
    u8 unk3aa[0xB3];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

/** @brief Run skill 1: make three fireballs grow and throw them. */
void BattleNovasBlazeActor::update_skill_1()
{
    FieldVec4A shot_scale;
    FieldVec4A direction;
    FieldVec4A full_scale;

    if (g_battle->status->phase >= 5)
    {
        this->shot = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame - 30.0f))
        {
            this->shot = (Battle33F000Object2*)create_novas_blaze_shot(this, (Battle33EAB0Object4*)&shot_slot);
            action_step++;
        }

        break;
    case 1:
    case 2:
    case 3:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->start_frame + 12.0f * (action_step - 1)))
        {
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, shot_pool, shot_slot, shot_serial) == 0)
            {
                shot_slot = -1;
                shot_serial = -1;
                shot_pool = -1;
                this->shot = 0;
            }

            Battle33F000Object2* target = this->shot;

            if (is_other_object(target, 0) != 0)
            {
                target->unk460 = D_3E5C10[0];
                (this->shot)->unk4f8 = 1;
            }

            if (action_step != 3)
            {
                this->shot = (Battle33F000Object2*)create_novas_blaze_shot(this, (Battle33EAB0Object4*)&shot_slot);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, shot_pool, shot_slot, shot_serial) == 0)
                {
                    shot_slot = -1;
                    shot_serial = -1;
                    shot_pool = -1;
                    this->shot = 0;
                }

                if (is_other_object(this->shot, 0) != 0)
                {
                    full_scale.x = 1.5f;
                    full_scale.y = 1.5f;
                    full_scale.z = 1.5f;
                    full_scale.w = 1.0f;
                    (this->shot)->unk70 = full_scale;
                }
            }
            else
            {
                this->shot = 0;
            }

            action_step++;
        }
        else
        {
            ResidentSoundEmitter* node = body_joint;

            if (node == 0)
            {
                func_115C20(305, D_3E7708, 0x18A9A, 0, 0, 0, 0);
            }

            get_direction_between_nodes(this, (Battle27C5C0Object*)node, (Battle27C5C0Object2*)this->target->sound_emitter, &direction);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, shot_pool, shot_slot, shot_serial) == 0)
            {
                shot_slot = -1;
                shot_serial = -1;
                shot_pool = -1;
                this->shot = 0;
            }

            Battle33F000Object2* shot = this->shot;

            if (is_other_object(shot, 0) != 0)
            {
                shot->unk2b0 = direction;
                shot->unk3a2 = 0;

                if (action_step == 1)
                {
                    float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);
                    float start_frame = (float)(u32)timing2->start_frame;
                    float size = 1.5f * ((30.0f - (start_frame - frame)) / 30.0f);
                    shot_scale.w = 1.0f;
                    shot_scale.x = size;
                    shot_scale.y = size;
                    shot_scale.z = size;
                    (this->shot)->unk70 = shot_scale;
                }
            }

            direction.y = 0.0f;
            battle_actor_turn_to(this, &direction, 0.1f);
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle33F3F0Object2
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
};

struct Battle33F3F0Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleNovasBlazeActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run the special attack: two breaths from one joint. */
void BattleNovasBlazeActor::update_special_attack_1()
{
    Battle33F3F0Object6 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        Battle33F3F0Object2* breath2 = this->breath2;

        if (breath2 != 0)
        {
            breath2->func_slot28();
            this->breath2 = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        float start_frame = (float)(u32)timing->start_frame;

        if (!(frame < start_frame))
        {
            BattleIndexedData* records = &effect_records;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, 0x1F), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, 0x1B);
            settings.unk124 = this;
            settings.unk128 = 1;
            settings.unk12c = action;

            for (s32 i = 0; i < 2; i++)
            {
                BattleBreathObject* target4 = battle_create_breath(this, &settings, (s32)(&control_joint4)[i], 2, 1, 300.0f);

                if (target4 != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)target4, (void*)battle_get_indexed_entry(records, 0x20));
                }

                (&this->breath)[i] = target4;

                if (target4 == 0)
                {
                    battle_show_debug_text(new (224, D_3E7708) BattleDebugText, D_3E7720);
                }
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            for (s32 i = 0; i < 2; i++)
            {
                BattleBreathObject* breath = (&this->breath)[i];

                if (breath != 0)
                {
                    breath->stop();
                    (&this->breath)[i] = 0;
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33F660Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleNovasBlazeActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run the attacks. The long one is a breath. */
void BattleNovasBlazeActor::update_attack()
{
    Battle33F660Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 6)
    {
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
                BattleIndexedData* records = &effect_records;

                if (joint == 0)
                {
                    func_115C20(129, D_3E7708, 0x18A89, 0, 0, 0, 0);
                }

                memcpy(&settings, (void*)battle_get_indexed_entry(records, 30), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, 0x1B);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = this->action;
                BattleBreathObject* target3 = battle_create_breath(this, &settings, joint, 2, 1, 300.0f);

                if (target3 != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)target3, (void*)battle_get_indexed_entry(records, 0x20));
                }

                this->breath = target3;

                if (target3 == 0)
                {
                    battle_show_debug_text(new (149, D_3E7708) BattleDebugText, D_3E7720);
                }

                action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];
            float frame2 = battle_get_part_frame(&part_set);
            u16 end_frame = timing2->end_frame;
            float last_hit_frame = (float)(u32)end_frame;

            if (!(frame2 < last_hit_frame))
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

struct Battle33F880Object4 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    Battle33F880Object* unk2f94[2];
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    Battle33F880Object3* unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
    s32 unk2fb4;
    Battle33F000Object2* unk2fb8;
};

class Battle33F880Object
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
};

struct Battle33F880Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x38];
    s8 unk3a9;
};

/**
 * @brief End the breaths and fade out the shot and the attack.
 * @param self Enemy.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void reset_novas_blaze_on_state_change(Battle33F880Object4* self, u8 new_state, u8 previous_state)
{
    for (s32 i = 0; i < 2; i++)
    {
        Battle33F880Object* breath = self->unk2f94[i];

        if (breath != 0)
        {
            breath->func_slot28();
            self->unk2f94[i] = 0;
        }
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fb4, self->unk2fac, self->unk2fb0) == 0)
    {
        self->unk2fac = -1;
        self->unk2fb0 = -1;
        self->unk2fb4 = -1;
        self->unk2fb8 = 0;
    }

    Battle33F000Object2* shot = self->unk2fb8;

    if (is_other_object(shot, 0) != 0)
    {
        shot->unk3a9 = 1;
        shot->unk360 = 0x3D124925;
        self->unk2fb8 = 0;
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4, self->unk2f9c, self->unk2fa0) == 0)
    {
        self->unk2f9c = -1;
        self->unk2fa0 = -1;
        self->unk2fa4 = -1;
        self->unk2fa8 = 0;
    }

    Battle33F880Object3* attack = self->unk2fa8;

    if (is_other_object(attack, 0) != 0)
    {
        attack->unk3a9 = 1;
        attack->unk360 = 0x3D124925;
        self->unk2fa8 = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)self, new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the breaths. */
void BattleNovasBlazeActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x39:
        variant = 0;
        break;
    case 0x16E:
        variant = 1;
        break;
    case 0x16F:
        variant = 2;
        break;
    case 0x170:
        variant = 3;
        break;
    case 0x171:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
