#include "overlays/3454-00/enemies/enemy_maria.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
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
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/gravity_bullet.h"
#include "overlays/3454-00/skills/gravity_bullet_object.h"
#include "overlays/3454-00/skills/laser_emission.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle27F800Object4;
struct Battle2D85C0Object;
struct Battle2D89B0Object;
struct Battle2D8E80Object4;
struct Battle2D9510Object;
class Battle305C10Object3;
struct Battle306290Object;
struct Battle306290Object5;
class Battle306920Object;
struct Battle306ED0Object3;
class Battle307380Object;
struct Battle3ADD30Object;
struct Battle3C7DA0Object;

extern u8 D_3E3610[];
extern u8 D_3E3A40[];

float func_004CCBE0(void* object0, void* object1);

/** @brief Find the joints and the two hands in the new model. */
void BattleEnemyMariaActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    right_hand_node = lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3A30);
    left_hand_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3A40);
}

/**
 * @brief Stop Laser Blast: release the sequence and end the effect.
 * @param self Enemy that acts.
 */
void stop_enemy_maria_laser_blast(BattleEnemyMariaActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* skill_effect = self->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                cancel_laser_emission((Battle2D85C0Object*)skill_effect);
            }

            self->skill_effect.clear();
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Triple Kick: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_maria_triple_kick(BattleEnemyMariaActor* self)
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

class Battle305C10Object3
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

class Battle305C10Object4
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
    BattleEnemyMariaActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
    u8 unk1e3[0x75];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

class Battle305C10Object5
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

struct Battle305C10Object7
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle305C10Object8
{
    float unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Pick a random value around zero.
 * @param range Largest distance from zero.
 * @return A value between -range and range.
 */
static inline float random_spread(float range)
{
    return range - 2.0f * range * battle_random_fraction();
}

/** @brief Run Scatter Beam: aim with both hands and shoot twelve lasers that spread around the aim. */
void BattleEnemyMariaActor::update_skill_4()
{
    s32 marker;
    FieldVec4A node_position;
    FieldVec4A aim_direction;
    FieldVec4A zero;
    FieldVec4A direction;
    Battle305C10Object7 quaternion;
    FieldVec4A angles;
    FieldVec4A position;
    Battle305C10Object8 flash_color;
    u8 step = action_step;

    switch (step)
    {
    case 0:
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        BattleGeneralAttack* skill_attack = this->skill_attack.object;

        if (skill_attack != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->skill_attack.pool, this->skill_attack.slot,
                                                     this->skill_attack.serial);

            if (is_loaded)
            {
                skill_attack->is_fading = 1;
                skill_attack->fade_rate = 0.035714287f;
            }

            this->skill_attack.object = 0;
            this->skill_attack.pool = -1;
            this->skill_attack.slot = -1;
            this->skill_attack.serial = -1;
        }

        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x2B));
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 8.0f))
        {
            action_step++;
            is_aiming = 1;
            aim_flags = 0x11;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            action_step = step + 1;
            return;
        }

        is_aiming = 1;
        aim_flags = 0x11;

        if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            action_step++;
            Battle305C10Object3* joint = (Battle305C10Object3*)control_joint3;

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            node_position.x = joint->unk9c;
            node_position.y = joint->unkac;
            node_position.z = joint->unkbc;
            node_position.w = 1.0f;
            aim_direction = this->aim_direction;
            resident_sound_play_at(g_sound, 0x162, sound_emitter, 0, 0, 0x7F, 0);
            void* records = &effect_records;
            clear_vector((LibVector4*)&zero);
            float yaw = battle_get_angle_between(&zero, &aim_direction, 0);
            float pitch = battle_get_angle_between(&zero, &aim_direction, 1);

            for (s32 index = 0; index < 0xC; index++)
            {
                void* memory = (void*)func_00100AC0(640, 0);

                if (memory != 0)
                {
                    memory = (void*)(s32)func_003C7DA0((Battle3C7DA0Object*)memory);
                }

                Battle305C10Object4* laser = (Battle305C10Object4*)memory;

                if (laser != 0)
                {
                    laser->unk174 = (s32)this->target;
                    laser->unk178 = this;
                    ((Battle305C10Object5*)&laser->unkd0)->func_slot2C();
                    u8 part = action;
                    laser->unk198 = 1;
                    laser->unk19c = part;
                    laser->unk276 = 1;
                    laser->unk264 = 800.0f;
                    laser->unk268 = 0x3AA3D70A;
                    laser->unk260 = 400.0f;
                    set_hit_flash((Battle3B4160Object*)&laser->unkd0, 0x11, 0);
                    laser->unk270 = 3;
                    laser->unk25c = 2000.0f;
                    float distance = 150.0f;
                    distance += random_spread(10.0f);
                    laser->unk258 = distance;

                    if (index != 0)
                    {
                        direction = aim_direction;
                        func_004CC2D0(yaw + 0.017453292f * random_spread(30.0f), &quaternion);
                        direction.x = quaternion.unk08;
                        direction.z = quaternion.unk0c;
                        direction.y = func_004CC690(pitch + 0.017453292f * random_spread(6.0f));
                        func_004CF5E0(&direction);
                    }
                    else
                    {
                        direction = aim_direction;
                    }

                    laser->unkf0 = direction;
                    laser->unk1e2 = 0;
                    clear_vector((LibVector4*)&angles);
                    func_004CEE30(&angles, &direction, 0.0f);
                    func_004CE4C0(laser->unk90, (const void*)&angles);
                    vu0_move_along_xyz(&position, &node_position, &direction, 60.0f);
                    bool has_failed = true;
                    laser->unk60 = position;

                    if (laser->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, 0x26), 0, 0) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

                        if (slot >= 0)
                        {
                            has_failed = false;
                            laser->unkd0 = 2;
                            laser->unkd4 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        laser->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }

            flash_color.unk00 = 255.0f;
            flash_color.unk04 = 0;
            flash_color.unk0c = 128.0f;
            flash_color.unk08 = 0;
            create_enemy_maria_muzzle_flash(this, (Battle306ED0Object3*)&flash_color);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle306290Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle306290Object5
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/** @brief Run Laser Blast: create the beam effect at the right frame and wait for the motion to end. */
void BattleEnemyMariaActor::update_skill_3()
{
    switch (action_step)
    {
    case 0:
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        Battle306290Object* skill_attack = (Battle306290Object*)this->skill_attack.object;

        if (skill_attack != 0)
        {
            bool is_loaded = this->skill_attack.is_registered();

            if (is_loaded)
            {
                skill_attack->unk3a9 = 1;
                skill_attack->unk360 = 0x3D124925;
            }

            this->skill_attack.object = 0;
            this->skill_attack.pool = -1;
            this->skill_attack.slot = -1;
            this->skill_attack.serial = -1;
        }

        void* records = (void*)((s32)this + 0xCC0);
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2A));
        BattleGeneralAttack* memory = (BattleGeneralAttack*)operator new(0x480, 0);

        if (memory != 0)
        {
            memory = (BattleGeneralAttack*)func_002D89B0((Battle2D89B0Object*)memory);
        }

        if (memory != 0)
        {
            memory->target = this->target;
            memory->unk338 = this;
            static_cast<BattleEffectOwner&>(*memory).link_owner();
            s32 action = this->action;
            memory->attack_kind = 1;
            memory->attack_index = action;
            memory->unk458[0] = 0;
            ((Battle306290Object5*)memory->model)->unk7c = (s32)model;
            FieldVec4A position = this->position;
            memory->position = position;
            FieldVec4A rotation = this->rotation;
            memory->rotation = rotation;
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x24);
            s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, 0x25) - entry);
            bool has_failed = 1;

            if (entry_copy != 0)
            {
                if (memory->load((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x23),
                                 battle_get_indexed_entry((BattleIndexedData*)records, 0x25), entry_copy, 1) &
                    0xFF)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, memory, 1, 4);

                    if (slot >= 0)
                    {
                        memory->hit_mode = 2;
                        memory->unk290 = 4;
                        has_failed = 0;
                        memory->unk294 = slot;
                        skill_effect.pool = 4;
                        skill_effect.slot = slot;
                        skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
                    }
                }
            }

            if (has_failed)
            {
                memory->destroy();
                memory = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = memory;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 300);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle306560Object7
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
    BattleEnemyMariaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle306560Object4
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle306560Object4 D_3E3640[];

/**
 * @brief Run Triple Kick: create one attack with a hit window for each kick, and turn to the target before two of
 *        them.
 */
void BattleEnemyMariaActor::update_skill_2()
{
    Battle306560Object7 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        BattleGeneralAttack* skill_attack = this->skill_attack.object;

        if (skill_attack != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_attack.pool, (s32)this->skill_attack.slot,
                                                     this->skill_attack.serial);

            if (is_loaded)
            {
                skill_attack->is_fading = 1;
                skill_attack->fade_rate = 0.035714287f;
            }

            this->skill_attack.object = 0;
            this->skill_attack.pool = -1;
            this->skill_attack.slot = -1;
            this->skill_attack.serial = -1;
        }

        void* records = &effect_records;
        action_step++;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x20;
        settings.unk08 = 0x22;
        settings.unk0c = 0x21;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E3A50);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 4, 14.0f, 22.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)attack, 4, 50.0f, 59.0f);
            s32 window3 = add_attack_window((Battle3C8390Object2*)attack, 4, 83.0f, 96.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, (float)20.0f, (float)45.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window, (u32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window2, (float)40.0f, (float)50.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window2, (u32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (float)70.0f, (float)35.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, window3, (u32)0x20);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = attack;
        break;
    case 1:
    case 3:
        Battle306560Object4* row = &D_3E3640[step != 1];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < row->unk00))
        {
            battle_actor_turn_to_actor(this, this->target, row->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        s32 index2 = step == 2 ? 0 : 1;
        float time = battle_get_part_frame((BattlePartSet*)part_set.parts);
        Battle306560Object4* row2 = &D_3E3640[index2];

        if (!(time < row2->unk08))
        {
            BattleEffect* skill_effect = this->skill_effect.object;

            if (skill_effect != 0)
            {
                skill_effect->rotation = rotation;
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
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

class Battle306920Object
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x18];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleEnemyMariaActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    s32 unk360;
    u8 unk364[0x4];
    s32 unk368;
    u8 unk36c[0x1];
    s8 unk36d;
    u8 unk36e[0x32];
    s8 unk3a0;
    u8 unk3a1[0x1];
    s8 unk3a2;
    u8 unk3a3[0x6];
    s8 unk3a9;
    u8 unk3aa[0xAE];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    s32 unk474;
};

class Battle306920Object2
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

struct Battle306920Object5
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/** @brief Run Gravity Bullet: shoot the slow bullet with a flash at the gun. */
void BattleEnemyMariaActor::update_skill_1()
{
    s32 entry;
    s32 slot;
    void* effects;
    void* records;
    Battle306920Object* effect;
    s32 entry2;
    bool has_failed;
    Battle306920Object* skill_attack;
    LibTransform* joint;
    float marker;
    FieldVec4A direction;
    FieldVec4A node_position;
    FieldVec4A position;
    Battle306920Object5 flash_color;

    switch (action_step)
    {
    case 0:
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        skill_attack = (Battle306920Object*)this->skill_attack.object;

        if (skill_attack != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->skill_attack.pool, this->skill_attack.slot,
                                                     this->skill_attack.serial);

            if (is_loaded)
            {
                skill_attack->unk3a9 = 1;
                skill_attack->unk360 = 0x3D124925;
            }

            this->skill_attack.object = 0;
            this->skill_attack.pool = -1;
            this->skill_attack.slot = -1;
            this->skill_attack.serial = -1;
        }

        records = (void*)((s32)this + 0xCC0);
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x27));
        effect = (Battle306920Object*)operator new(0x480, 0);

        if (effect != 0)
        {
            effect = (Battle306920Object*)func_002D9510((Battle2D9510Object*)effect);
        }

        if (effect != 0)
        {
            effect->unk334 = (s32)this->target;
            effect->unk338 = this;
            ((Battle306920Object2*)&effect->unk290)->func_slot2C();
            s32 action = this->action;
            effect->unk358 = 1;
            effect->unk35c = action;
            effect->unk3a0 = 1;
            func_004CCBE0((void*)((s32)sound_emitter + 0x30), &direction);
            effect->unk2b0 = direction;
            effect->unk3a2 = 0;
            joint = (LibTransform*)control_joint3;

            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            node_position.x = joint->transform.m[0][3];
            node_position.y = joint->transform.m[1][3];
            node_position.z = joint->transform.m[2][3];
            node_position.w = 1.0f;
            position = this->position;
            node_position.y = position.y - 122.0f;
            node_position.x += 60.0f * direction.x;
            node_position.z += 60.0f * direction.z;
            effect->unk60 = node_position;
            entry2 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1D);
            s32 entry_copy = battle_copy_aligned(entry2, battle_get_indexed_entry((BattleIndexedData*)records, 30) - entry2);
            has_failed = 1;

            if (entry_copy != 0)
            {
                effect->unk458 = 0;
                entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x1F);
                effect->unk470 = battle_get_indexed_entry((BattleIndexedData*)records, 30);
                effect->unk474 = entry;

                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0x1B),
                                        battle_get_indexed_entry((BattleIndexedData*)records, 0x1C), entry_copy, 1) &
                    0xFF)
                {
                    effects = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->unk290 = 2;
                        has_failed = 0;
                        effect->unk294 = slot;
                        start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 40), 0);
                        this->skill_attack.pool = 2;
                        this->skill_attack.slot = slot;
                        this->skill_attack.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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

        this->skill_attack.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)((s32)this + 0x1F0)), &marker);

        if (!(marker < 1.0f))
        {
            Battle306920Object* skill_attack2 = (Battle306920Object*)this->skill_attack.object;

            if (skill_attack2 != 0)
            {
                skill_attack2->unk36d = 1;
                skill_attack2->unk368 = 0;
                create_gravity_bullet_rings((Battle2D8E80Object4*)skill_attack2);
            }

            action_step++;
            flash_color.unk00 = 200.0f;
            flash_color.unk04 = 32.0f;
            flash_color.unk0c = 128.0f;
            flash_color.unk08 = 200.0f;
            create_enemy_maria_muzzle_flash(this, (Battle306ED0Object3*)&flash_color);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

class Battle306D60Object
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
    s32 unk58;

    s32 get_unk58() const
    {
    return unk58;
    }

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
    u8 unk532[0x3E];
    u8 unk570;
    u8 unk571[0xEB];
    float unk65c;
    u8 unk660[0x8];
    float unk668;
    u8 unk66c[0x424];
    u8 unka90[9563];
    u8 unk2feb;
};

/**
 * @brief Run the hop to the side.
 * @param self Enemy that acts.
 * @return 1 when the hop is over, 0 while it lasts.
 */
s32 update_enemy_maria_dodge(Battle306D60Object* self)
{
    float marker;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkd4 = -1;
        self->func_slot20(self->unk2feb, 0.0f, 0, 0);
        resident_sound_play_at(g_sound, 0x14E, (ResidentSoundEmitter*)self->get_unk58(), 0, 0, 0x68, 0x5DC);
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
        float x = ee_abs(self->unka0);
        float z = ee_abs(self->unka8);

        if (x <= 1.0f && z <= 1.0f && (self->unk530 != 0 || self->unk531 != 0))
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

struct Battle306ED0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyMariaActor* unk20;
    s32 unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

class Battle306ED0Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle306ED0Object2
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

struct Battle306ED0Object3
{
    FieldVec4A unk00;
};

struct Battle306ED0Object5
{
    u8 unk00[0x10];
};

/**
 * @brief Show the flash at the gun.
 * @param self Enemy that acts.
 * @param color Color of the flash.
 */
void create_enemy_maria_muzzle_flash(BattleEnemyMariaActor* self, Battle306ED0Object3* color)
{
    Battle306ED0Object4 settings;
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A angles;
    Battle306ED0Object5 rotation;
    settings.unk00 = (s32)self + 0xCC0;
    settings.unk1c = 0;
    settings.unk04 = 0x19;
    settings.unk18 = 0;
    settings.unk08 = 0x1A;
    settings.unk10 = 0;
    settings.unk14 = 0;
    settings.unk30 = 0;
    Battle306ED0Object* joint = (Battle306ED0Object*)self->control_joint3;

    if (joint->unk61 == 0)
    {
        joint->func_slot60();
    }

    node_position.x = joint->unk9c;
    node_position.y = joint->unkac;
    float named25 = joint->unkbc;
    clear_vector((LibVector4*)&angles);
    node_position.z = named25;
    node_position.w = 1.0f;
    settings.unk0c = (s32)&node_position;
    angles.y = -1.0f;
    vu0_dot_matrix_rows((void*)joint->func_slot64(), &angles, &direction);
    settings.unk10 = (s32)&direction;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, &direction, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&angles);
    settings.unk20 = self;
    settings.unk14 = (s32)&rotation;
    settings.unk24 = (s32)self->target;
    self = (BattleEnemyMariaActor*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);
    s32 index = 0;

    if (self != 0)
    {
        while (index < 2)
        {
            Battle306ED0Object2* emitter = (Battle306ED0Object2*)get_effect_emitter((u8*)&self->body_shape, index & 0xFF);

            if (emitter != 0)
            {
                emitter->unk270 = color->unk00;
            }

            index++;
        }
    }
}

class Battle307090Object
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
    BattleEnemyMariaActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x42];
    s8 unk1e2;
    u8 unk1e3[0x75];
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    float unk268;
    u8 unk26c[0x4];
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
};

class Battle307090Object2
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

class Battle307090Object3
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

struct Battle307090Object4
{
    FieldVec4A unk00;
};

/**
 * @brief Shoot a laser from the gun.
 * @param self Enemy that acts.
 * @param hit_count Number of actors the laser can hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param speed Speed of the laser.
 * @param range Distance over which the laser grows.
 * @param length Largest length of the laser.
 * @param attack_index Action number of the attack.
 * @param direction Direction to shoot in. Null to shoot where she looks.
 * TODO: My guess is that hit_count limits how many actors one laser can hit.
 */
void shoot_enemy_maria_laser(BattleEnemyMariaActor* self, s32 hit_count, s32 attack_kind, float speed, float range, float length, s32 attack_index,
                             Battle307090Object4* direction)
{
    FieldVec4A position;
    FieldVec4A direction2;
    float unused;
    FieldVec4A angles;
    s32 slot;
    Battle307090Object* laser;
    Battle307090Object3* joint;
    void* memory = operator new(640, 0);

    if (memory != 0)
    {
        memory = func_003C7DA0((Battle3C7DA0Object*)memory);
    }

    laser = (Battle307090Object*)memory;

    if (laser != 0)
    {
        laser->unk174 = (s32)self->target;
        laser->unk178 = self;
        ((Battle307090Object2*)&laser->unkd0)->func_slot2C();
        laser->unk198 = attack_kind;
        laser->unk19c = attack_index;
        laser->unk276 = 1;
        laser->unk264 = range;

        laser->unk268 = range != 0.0f ? 1.0f / range : 1.0f;
        set_hit_flash((Battle3B4160Object*)&laser->unkd0, 20, 0);
        laser->unk258 = speed;
        laser->unk25c = length;
        laser->unk260 = 0.2f * length;
        laser->unk270 = hit_count;
        joint = (Battle307090Object3*)self->control_joint3;

        if (joint->unk61 == 0)
        {
            joint->func_slot60();
        }

        position.x = joint->unk9c;
        position.y = joint->unkac;
        position.z = joint->unkbc;
        position.w = 1.0f;

        if (direction != 0)
        {
            direction2 = direction->unk00;
        }
        else
        {
            func_004CCBE0((void*)((s32)self->sound_emitter + 0x30), &direction2);
            laser->unkf0 = direction2;
            laser->unk1e2 = 0;
        }

        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction2, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)laser->unk90, (float*)&angles);
        vu0_move_along_xyz(&position, &position, &direction2, 80.0f);
        bool has_failed = true;
        laser->unk60 = position;

        if (laser->func_slot50(battle_get_indexed_entry((BattleIndexedData*)((void*)((s32)self + 0xCC0)), 0x18), 0, 0) != 0)
        {
            slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                laser->unkd0 = 2;
                laser->unkd4 = slot;
            }
        }

        if (has_failed)
        {
            laser->func_slot10();
            FlushCache(0);
        }
    }

    resident_sound_play_at(g_sound, 0x162, self->sound_emitter, 0, 0, 0x7F, 0);
}

struct FieldByte2FE8
{
    u8 unk00[0x2FE8];
    u8 value;
};

/** @brief Forget the hits of the attack and that she has fired. */
void BattleEnemyMariaActor::clear_attack_hits()
{
    FieldByte2FE8* flags = (FieldByte2FE8*)this;
    clear_actor_attack_hits(this);
    flags->value = 0;
}

class Battle307380Object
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

struct Battle307380Object3
{
    float unk00;
};

struct Battle307380Object5
{
    u8 unk00[0x10];
};

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/**
 * @brief Bend the gun arm so that it points at the target, and keep the direction. The aim sways a little unless that
 *        is turned off, and the other hand can be put to the gun.
 * @param self Enemy that acts.
 */
void aim_enemy_maria_gun(BattleEnemyMariaActor* self)
{
    FieldVec4A node_position;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A axis;
    Battle307380Object5 random_direction;
    FieldVec4A node_position2;
    LibTransform* right_hand_node = (LibTransform*)self->right_hand_node;

    if (!right_hand_node->matrix_ready)
    {
        right_hand_node->update_transform_matrix();
    }

    Battle307380Object* right_hand_node2 = (Battle307380Object*)self->right_hand_node;
    node_position.x = right_hand_node2->unk9c;
    node_position.y = right_hand_node2->unkac;
    node_position.z = right_hand_node2->unkbc;
    node_position.w = 1.0f;
    LibTransform* body_node = (LibTransform*)self->target->body_joint;

    if (!body_node->matrix_ready)
    {
        body_node->update_transform_matrix();
    }

    position.x = body_node->transform.m[0][3];
    position.y = body_node->transform.m[1][3];
    position.z = body_node->transform.m[2][3];
    position.w = 1.0f;
    func_004CCBE0((void*)((s32)self->sound_emitter + 0x30), &direction);
    turn_direction_by_yaw_pitch(&node_position, &position, (Battle3AE190Object*)&direction, 0.034906585f, 0.55850536f);

    if (!(self->aim_flags & 0x10) && g_battle->status->pause_flags == 0)
    {
        clear_vector((LibVector4*)&axis);
        Battle307380Object3* component = (Battle307380Object3*)&random_direction;
        s32 index = 0;

        while (index < 3)
        {
            index++;
            component->unk00 = 1.0f - 2.0f * battle_random_fraction();
            component++;
        }

        turn_direction_toward(&axis, &random_direction, (Battle3ADD30Object*)&direction, 0.034906585f * battle_random_fraction(), 0);
    }

    self->aim_direction = direction;
    vu0_move_along_xyz(&position, &node_position, &direction, vector_distance(&node_position, &position));
    lib_solve_ik_chain((LibTransform*)self->right_hand_node, (LibVector4*)&position, 3, 3, 0, 0.33333334f);

    if (self->aim_flags & 1)
    {
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        Battle307380Object* right_hand_node3 = (Battle307380Object*)self->right_hand_node;
        node_position2.x = right_hand_node3->unk9c;
        node_position2.y = right_hand_node3->unkac;
        node_position2.z = right_hand_node3->unkbc;
        node_position2.x -= 14.0f * direction.z;
        node_position2.z += 14.0f * direction.x;
        node_position2.w = 1.0f;
        lib_solve_ik_chain(self->left_hand_node, (LibVector4*)&node_position2, 3, 3, 0, 0.33333334f);
    }
}

struct Battle307700Object4
{
    float unk00;
    u8 unk04[0x4];
};

struct Battle307700Object
{
    Battle307700Object4 unk00[1];
};

struct Battle307700Object3
{
    s32 unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/**
 * @brief Run one shot: turn to the target, aim, flash and shoot a laser.
 * @param self Enemy that acts.
 * @param shot_index Entry of the table with the frames of the shot.
 */
void update_enemy_maria_shot(BattleEnemyMariaActor* self, s32 shot_index)
{
    Battle307700Object3 flash_color;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < ((Battle307700Object*)D_3E3610)[0].unk00[shot_index].unk00 - 6.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->is_aiming = 1;
            self->aim_flags = 0;
            self->action_step++;
        }

        break;
    case 1:
        self->is_aiming = 1;
        self->aim_flags = 0;
        float frame = battle_get_part_frame((BattlePartSet*)self->part_set.parts);
        shot_index *= 8;
        float shot_frame = *(float*)((u8*)((Battle307700Object*)D_3E3610) + shot_index + 4);

        if (!(frame < shot_frame))
        {
            self->has_fired = 1;
            shoot_enemy_maria_laser(self, 5, 1, 150.0f, 800.0f, 2500.0f, self->action, (Battle307090Object4*)&self->aim_direction);
            self->action_step++;
            return;
        }

        if (!(frame < shot_frame - 1.0f))
        {
            flash_color.unk04 = 255.0f;
            flash_color.unk08 = 255.0f;
            flash_color.unk00 = 0;
            flash_color.unk0c = 128.0f;
            create_enemy_maria_muzzle_flash(self, (Battle306ED0Object3*)&flash_color);
            return;
        }

        break;
    default:
        self->BattleEnemyActor::update_attack();
        break;
    }
}

class Battle307890Object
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

    u8 unk04[0x53F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x2];
    union
    {
    u8 unk546;
    BattleFlagBits unk546_bits;
    };
    u8 unk547[0x18];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    u8 unk573;
    u8 unk574[0x140];
    float unk6b4;
    u8 unk6b8[0x3D8];
    FieldVec4A unka90;
    u8 unkaa0[0xE8];
    BattleActor* unkb88;
    u8 unkb8c[0x245F];
    s8 unk2feb;
};

/**
 * @brief Run the light attack for the close distance. In 5 percent of the cases, or when the target attacks in her
 *        direction, she hops aside and shoots instead.
 * @param self Enemy that acts.
 */
void update_enemy_maria_close_light_attack(Battle307890Object* self)
{
    FieldVec4A side_velocity;
    bool dodges;
    BattleActor* target_actor;
    s32 state;
    s32 flags;

    switch (self->unk573)
    {
    case 0:
        dodges = 0;

        if (resident_random_fraction() <= 0.05f)
        {
            dodges = 1;
        }
        else
        {
            target_actor = self->unkb88;
            state = target_actor->state;

            if (state == 5 || state == 10)
            {
                if (battle_get_angle_to((Battle3AD460Object*)target_actor, (Battle3AD460Object2*)self) <= 0.43633232f)
                {
                    dodges = 1;
                }
            }
        }

        if (dodges)
        {
            if (choose_open_side(self, &side_velocity, 1.9198622f) == 0)
            {
                self->unk2feb = 0xD;
            }
            else
            {
                self->unk2feb = 0xE;
            }

            self->unk573 = 100;
            side_velocity.x *= 25.0f;
            side_velocity.y = -8.5f;
            side_velocity.z *= 25.0f;
            self->unka90 = side_velocity;

            if (self->unk6b4 < 120.0f)
            {
                self->unk6b4 = 120.0f;
                self->unk546_bits.overrides_silent_hit = 0;
            }

            self->unk570 = 0;
            return;
        }

        self->unk573++;
        break;
    case 100:
        if (update_enemy_maria_dodge((Battle306D60Object*)self) != 0)
        {
            self->unk561 = 1;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            battle_actor_turn_to_actor((BattleActor*)(Battle2A23E0Object*)self, (BattleActor*)(Battle2A23E0Object2*)self->unkb88, 0.1f);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            func_002709E0((BattleEffectBody*)self, 0, 0);
            self->unk570 = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
        }

        return;
    }

    ((BattleEnemyActor*)self)->BattleEnemyActor::update_attack();
}

/**
 * @brief Run the current attack. When the target is high above her she shoots up to four times upward, as long as the
 *        shots go off.
 */
void BattleEnemyMariaActor::update_attack()
{
    FieldVec4A position;
    FieldVec4A position2;

    switch (action)
    {
    case 0:
        update_enemy_maria_close_light_attack((Battle307890Object*)this);
        break;
    case 1:
    case 2:
        if (action_counter4 == 0)
        {
            position = this->position;
            position2 = target->position;

            if (!(position.y - position2.y < 150.0f))
            {
                action = 2;
                battle_actor_set_state((Battle2A0720Object4*)this, 5);
                s32 flags = unk543;
                unk543_bits.slows_in_air = 0;
                clear_attack_hits();
                battle_actor_turn_to_actor(this, target, 0.0f);
                set_motion(action * 8 + 40, 0.0f, 0, 0);
                next_state = 0;
                func_002709E0(this, 0, 0);
                action_counter4 = 100;
                return;
            }

            if (action == 2)
            {
                action = 1;
                battle_actor_set_state((Battle2A0720Object4*)this, 5);
                s32 flags2 = unk543;
                unk543_bits.slows_in_air = 0;
                clear_attack_hits();
                set_motion(action * 8 + 40, 0.0f, 0, 0);
                next_state = 0;
                func_002709E0(this, 0, 0);
            }

            action_counter4 = 1;
        }

        if (action_counter4 <= 0x63)
        {
            update_enemy_maria_shot(this, 0);
            return;
        }

        if (action_counter2 == 0)
        {
            action_counter2 = 2;
        }

        update_enemy_maria_shot(this, action_counter2);

        if (has_fired != 0 && action_counter2 <= 4)
        {
            action_step = 0;
            action_counter2++;
            has_fired = 0;
        }

        break;
    case 7:
        update_enemy_maria_shot(this, 1);
        break;
    default:
        this->BattleEnemyActor::update_attack();
        break;
    }
}

/** @brief Walk up to the target. Now and then she hops to the open side on the way. */
void BattleEnemyMariaActor::update_approach()
{
    s32 best_distance;
    s32 side;
    s32 index;
    BattleCharacterManager* characters;
    void* nearest;
    FieldVec4A side_velocity;

    if (g_battle->status->phase <= 6 && (resident_next_random_word() & 0xFFFF) <= 0x1FF)
    {
        if (choose_open_side(this, &side_velocity, 1.9198622f) == 0)
        {
            dodge_motion = 0xD;
        }
        else
        {
            dodge_motion = 0xE;
        }

        action_counter4 = 100;
        side_velocity.x *= 25.0f;
        side_velocity.y = -8.5f;
        side_velocity.z *= 25.0f;
        dodge_velocity = side_velocity;

        if (brief_invincibility_timer < 120.0f)
        {
            brief_invincibility_timer = 120.0f;
            unk546_bits.overrides_silent_hit = 0;
        }

        action_step = 0;
        action = 0;
        this->state = 5;
        next_state = 0;

        if (this->target == 0)
        {
            best_distance = 0x3E8;
            characters = g_battle->app->characters;
            side = battle_get_side(this, this) & 0xFF;
            index = 0;

            do
            {
                nearest = characters->actors[0];

                if (nearest != 0 && side != (battle_get_side((BattleActor*)nearest, this) & 0xFF) && !battle_actor_is_down((BattleActor*)nearest) &&
                    !is_out_of_battle((const BattleObjectB84*)nearest))
                {
                    s32 roll = battle_random() & 0xFF;

                    if (best_distance > 0xFF || roll < best_distance)
                    {
                        this->target = (BattleActor*)nearest;
                        best_distance = roll;
                    }
                }

                index++;
                characters = (BattleCharacterManager*)((u8*)characters + 4);
            } while (index < 0xB);
        }

        return;
    }

    this->BattleEnemyActor::update_approach();
}

/**
 * @brief Clean up the running skill when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyMariaActor::on_state_change(u8 new_state, u8 previous_state)
{
    u32 sequencer;
    u8 action = this->action;

    if (action >= 0x12 && ((sequencer = new_state, sequencer - 6 <= 1) || sequencer == 0x10))
    {
        switch (action)
        {
        case 0x12:
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }

            if (g_battle->status->phase < 6 && action_step < 2)
            {
                BattleGeneralAttack* skill_attack = this->skill_attack.object;

                if (skill_attack != 0)
                {
                    skill_attack->advances_motion = 0;
                    skill_attack->is_finished = 1;
                    this->skill_attack.object = 0;
                }
            }

            break;
        case 0x13:
            stop_enemy_maria_triple_kick(this);
            break;
        case 20:
            stop_enemy_maria_laser_blast(this);
            break;
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Update her once per frame. The gun arm is aimed first when an attack asked for it. */
void BattleEnemyMariaActor::update()
{
    if (unk544_bits.is_countered != 0)
    {
        if (is_aiming != 0)
        {
            aim_enemy_maria_gun(this);
        }

        if (!(g_battle->status->pause_flags & 0x13))
        {
            is_aiming = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyMariaActor::BattleEnemyMariaActor()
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
    skill_attack.object = 0;
    is_aiming = 0;
}
