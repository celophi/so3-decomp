#include "overlays/3454-00/enemies/enemy_adray.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/adray_chaos_tide.h"
#include "overlays/3454-00/skills/adray_sea_gate.h"
#include "overlays/3454-00/skills/adray_shot.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2F13A0Object;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

class Battle249560Object;
class Battle2F9920Object2;
class Battle2FA500Object;
class Battle2FABD0Object;
class Battle2FABD0Object4;
class Battle2FABD0Object7;
struct Battle2FB0C0Object;
struct Battle2FB560Object2;
struct Battle3ACC50Object;
struct Battle3ACC50Object2;
struct Battle3B4160Object;
struct Battle3B4160Object2;
struct Battle3C80E0Object2;

extern u8 D_3E38C8[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2F95C0Object3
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
    BattleEnemyAdrayActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Sirocco: create the attack, move it onto the ground behind him just before it starts to hit, and let it
 *        hit faster near the end.
 */
void BattleEnemyAdrayActor::update_skill_4()
{
    Battle2F95C0Object3 settings;
    FieldVec4A position;
    FieldVec4A direction;

    switch (action_step)
    {
    case 0:
        stop_enemy_adray_placed_skill(this);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x3B));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 50;
        settings.unk08 = 0x34;
        settings.unk0c = 0x33;
        settings.unk10 = (s32) & this->position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk20 = 8;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 193.0f, 267.0f);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, 4, 268.0f, 285.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 30.0f, 40.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x17A);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 191.0f))
        {
            BattleGeneralAttack* skill_effect = this->skill_effect.object;

            if (skill_effect != 0)
            {
                position = this->position;
                func_004CCBE0(&rotation, &direction);
                position.x -= 571.048f * direction.x;
                position.z -= 571.048f * direction.z;
                position.y = get_ground_height(&position);
                skill_effect->position = position;
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 268.0f))
        {
            BattleGeneralAttack* skill_effect2 = this->skill_effect.object;

            if (skill_effect2 != 0)
            {
                skill_effect2->hit_interval = 10.0f;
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

struct Battle2F9920Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyAdrayActor* unk20;
    BattleEnemyAdrayActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

class Battle2F9920Object2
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
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    BattleEnemyAdrayActor* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x4A];
    s8 unk3aa;
    u8 unk3ab[0x259];
    s32 unk604;
    s32 unk608;
};

class Battle2F9920Object3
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

void battle_set_part_frame(BattlePartSet* object, float value);

s32 func_00100AC0(u32 value0, s32 value1);

/** @brief Run Sea Gate: put the gate on the ground where the target stands. */
void BattleEnemyAdrayActor::update_skill_3()
{
    float marker;
    Battle2F9920Object5 settings;
    FieldVec4A position;

    switch (action_step)
    {
    case 0:
        stop_enemy_adray_placed_skill(this);
        loop_motion_section(this, (s32)5, (s32)1, (s32)1, (s32)0);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* records = &effect_records;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x38));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x2D;
        settings.unk08 = 0x2E;
        settings.unk0c = (s32) & this->position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this;
        void* effect = create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            loop_motion_section((BattleActor*)effect, (s32)5, (s32)1, (s32)1, (s32)0);
            skill_effect.pool = settings.unk2a;
            skill_effect.slot = settings.unk28;
            skill_effect.serial = settings.unk2c;
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)30.0f);
            Battle2F9920Object2* effect2 = (Battle2F9920Object2*)new (0) BattleSeaGateEffect;
            Battle2F9920Object2* effect3 = effect2;

            if (effect3 != 0)
            {
                effect3->unk334 = this->target;
                effect3->unk338 = this;
                ((Battle2F9920Object3*)&effect3->unk290)->func_slot2C();
                s32 index = action;
                effect3->unk358 = 1;
                effect3->unk35c = index;
                position = this->target->position;
                position.y = get_ground_height(&position);
                void* records2 = &effect_records;
                effect3->unk60 = position;
                s32 entry = battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x31);
                s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records2, (s32)50) - entry);
                bool has_failed = 1;

                if (entry_copy != 0)
                {
                    if (effect3->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x2F),
                                             battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x30), entry_copy, 1) &
                        0xFF)
                    {
                        s32 slot;
                        s32 window;
                        void* effects = (void*)(s32)g_battle->app->effects;
                        slot = battle_add_effect((Battle243E90Object3*)effects, effect3, 1, 2);

                        if (slot >= 0)
                        {
                            effect3->unk290 = 2;
                            has_failed = 0;
                            effect3->unk294 = slot;
                            effect3->unk3aa = 1;
                            effect3->unk33c = func_00473390(effect3->unk50, D_3E3870);
                            effect3->unk350 = 60.0f;
                            add_attack_window((Battle3C8390Object2*)effect3, 4, 42.0f, 140.0f);
                            window = add_attack_window((Battle3C8390Object2*)effect3, 8, 50.0f, 75.0f);
                            s32 window2 = add_attack_window((Battle3C8390Object2*)effect3, 8, 130.0f, 160.0f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect3, window, (float)0.5f);
                            set_attack_window_power_rate((Battle3C80E0Object2*)effect3, window2, (float)0.5f);
                            s32 entry2 = battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x3A);
                            effect3->unk604 = battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x39);
                            effect3->unk608 = entry2;
                            sea_gate_effect.object = (BattleEffect*)effect3;
                            sea_gate_effect.pool = 2;
                            sea_gate_effect.slot = slot;
                            sea_gate_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                        }
                    }
                }

                if (has_failed)
                {
                    effect3->func_slot10();
                    effect3 = 0;
                    func_00121FE0(0);
                }
            }

            sea_gate_effect.object = (BattleEffect*)effect3;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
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

struct Battle2F9DA0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyAdrayActor* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0x7];
};

struct Battle2F9DA0Object6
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
    BattleEnemyAdrayActor* unk24;
    BattleActor* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2F9DA0Object5
{
    u8 unk00[0x10];
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Run Titan Fist: place the attack 840 away from the target in a random direction and shake the camera at frame
 *        144.
 */
void BattleEnemyAdrayActor::update_skill_2()
{
    Battle2F9DA0Object4 settings;
    FieldVec4A angles;
    FieldVec4A attack_position;
    Battle2F9DA0Object5 turn;
    FieldVec4A direction;
    Battle2F9DA0Object6 settings2;
    FieldVec4A shake;

    switch (action_step)
    {
    case 0:
        stop_enemy_adray_placed_skill(this);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* records = &effect_records;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x36));
        s32 first = 0x28;
        s32 last = 0x29;
        settings.unk00 = (s32)records;
        settings.unk04 = first;
        settings.unk08 = last;
        settings.unk0c = (s32)&position;
        settings.unk14 = (s32)&rotation;
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk30 = 0;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this->target;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            skill_effect.pool = settings.unk2a;
            skill_effect.slot = settings.unk28;
            skill_effect.serial = settings.unk2c;
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 108.0f))
        {
            s32 frames = get_ability_level(0x6C);

            if (frames < 0)
            {
                frames = -frames;
            }

            clear_vector((LibVector4*)&angles);
            angles.w = 1.0f;
            angles.x = 0.5f - battle_random_fraction();
            angles.z = 0.5f * battle_random_fraction();
            func_004CF5E0(&angles);
            vu0_load_bounds_vf1_vf2((u8*)&this->target->position, &angles);
            vu0_set_vf3(840.0f + this->target->radius);
            vu0_end_move_along_xyz(&attack_position);
            clear_vector((LibVector4*)&direction);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(&turn, (const void*)&angles);
            void* records2 = &effect_records;
            settings2.unk04 = 0x2A;
            settings2.unk20 = 0;
            settings2.unk08 = 0x2C;
            settings2.unk1c = 0;
            settings2.unk0c = 0x2B;
            settings2.unk14 = 0;
            settings2.unk10 = (s32)&attack_position;
            settings2.unk00 = (s32)records2;
            settings2.unk18 = (s32)&turn;
            settings2.unk24 = this;
            settings2.unk28 = this->target;
            settings2.unk2c = 1;
            settings2.unk30 = action;
            settings2.unk34 = 20.0f;
            BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings2);

            if (attack != 0)
            {
                add_attack_window((Battle3C8390Object2*)attack, 4, 25.0f, 42.0f);
                start_effect_sequencer((BattleGeneralAttack*)attack, (void*)battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x37), 0);
                this->titan_fist_attack.pool = settings2.unk3a;
                this->titan_fist_attack.slot = settings2.unk38;
                this->titan_fist_attack.serial = settings2.unk3c;
            }

            this->titan_fist_attack.object = attack;
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 144.0f))
        {
            BattleEffect* titan_fist_attack = this->titan_fist_attack.object;

            if (titan_fist_attack != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->titan_fist_attack.pool,
                                                         (s32)this->titan_fist_attack.slot, this->titan_fist_attack.serial);

                if (is_loaded)
                {
                    void* node = (void*)func_00473390(titan_fist_attack->model, D_3E38C8);

                    if (node != 0)
                    {
                        shake.w = 1.0f;
                        shake.x = 30.0f;
                        shake.y = 30.0f;
                        shake.z = 30.0f;
                        start_battle_camera_shake_at(g_battle->app->camera, &shake, (Battle249560Object*)node, 20.0f, 1.0f);
                    }
                }
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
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

/**
 * @brief End the charge of Chaos Tide: slide on in the charge direction, let the motion run on and take the charge
 *        effect off his body.
 * @param self Enemy that acts.
 * @param distance Distance he still moves per tick.
 */
void end_enemy_adray_charge(BattleEnemyAdrayActor* self, float distance)
{
    FieldVec4A velocity = self->charge_direction;
    velocity.y = 0.0f;
    velocity.x *= distance;
    velocity.z *= distance;
    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
    set_motion_hold(&self->part_set, 0);
    resume_motion(&self->part_set);
    BattleEffect* charge_effect = self->charge_effect.object;

    if (charge_effect != 0)
    {
        bool is_loaded = self->charge_effect.is_registered();

        if (is_loaded != 0)
        {
            charge_effect->follows_owner_position = 0;
            charge_effect->follows_owner_rotation = 0;
            charge_effect->follows_owner_direction = 0;
            set_motion_hold(&charge_effect->part_set, 0);
            resume_motion(&charge_effect->part_set);
        }

        self->charge_effect.clear();
    }
}

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent within 120 of a point and remember the place of the impact.
 * @param self Enemy that acts.
 * @param point Center of the area.
 * @return Whether anybody was hit. It is also set once the battle is over.
 */
u8 hit_enemies_near_enemy_adray(BattleEnemyAdrayActor* self, FieldVec4A* point)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A hit_position;
    s32 hit_flags;
    bool has_hit = 0;

    if (g_battle->status->phase <= 4)
    {
        BattleCharacterManager* characters = g_battle->app->characters;
        s32 side = battle_get_side(self->target, self) & 0xFF;
        s32 index = 0;

        while (index < 0xB)
        {
            BattleActor* actor = characters->actors[index];

            if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, self) & 0xFF) && !battle_actor_is_down(actor) &&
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
                self->impact_position = hit_position;

                if (self->action_counter2 == 0)
                {
                    hit_flags = 0x100;
                }
                else
                {
                    hit_flags = 0x180;
                }

                battle_apply_attack_hit(self, actor, &hit_position, 1, self->action, 0, hit_flags, 0, 0);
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

struct Battle2FA500Object3 : public BattleEnemyActor
{
    s32 unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    Battle2FA500Object* unk2f9c;
    s16 unk2fa0;
    s16 unk2fa2;
    s32 unk2fa4;
    u8 unk2fa8[0x48];
    FieldVec4A unk2ff0;
    FieldVec4A unk3000;
    float unk3010;
};

struct Battle2FA500Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2FA500Object3* unk20;
    Battle2FA500Object3* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2FA500Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle2FA500Object3* unk334;
    Battle2FA500Object3* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0xB0];
    s8 unk458;
    u8 unk459[0xF];
    float unk468;
    float unk46c;
    float unk470;
};

class Battle2FA500Object2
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

struct Battle2FA500Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2FA500Object3* unk20;
    Battle2FA500Object3* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Run Chaos Tide: charge forward until he hits somebody, gets stuck or 30 ticks have passed. One of eight uses
 *        is the strong version.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleEnemyAdrayActor::update_skill_1()
{
    Battle2FA500Object3* self = (Battle2FA500Object3*)this;
    Battle2FA500Object4 settings;
    FieldVec4A position;
    FieldVec4A impact_position;
    FieldVec4A velocity;
    FieldVec4A position2;
    FieldVec4A velocity2;
    Battle2FA500Object5 settings2;
    s32 motion_entry;
    s32 model_entry;

    switch (self->action_step)
    {
    case 0:
        stop_enemy_adray_placed_skill((BattleEnemyAdrayActor*)self);
        set_motion_hold((BattlePartSet*)self->part_set.parts, 1);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* records = (void*)((s32)self + 0xCC0);
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x35));

        if ((resident_next_random_word() & 0xFF) >= 0x20)
        {
            self->action_counter2 = 0;
            motion_entry = 0x22;
            model_entry = 0x23;
        }
        else
        {
            motion_entry = 0x24;
            model_entry = 0x25;
            self->action_counter2 = 1;
        }

        settings.unk0c = (s32)&self->position;
        settings.unk04 = motion_entry;
        settings.unk08 = model_entry;
        settings.unk14 = (s32)&self->rotation;
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk30 = 0;
        settings.unk00 = (s32)records;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            self->unk2f96 = settings.unk2a;
            self->unk2f94 = settings.unk28;
            self->unk2f98 = settings.unk2c;
        }

        self->unk2f90 = effect;
        Battle2FA500Object* effect2 = (Battle2FA500Object*)new (0) BattleChaosTideEffect;
        Battle2FA500Object* effect3 = effect2;

        if (effect3 != 0)
        {
            effect3->unk334 = self;
            effect3->unk338 = self;
            ((Battle2FA500Object2*)&effect3->unk290)->func_slot2C();

            effect3->unk60 = self->position;
            effect3->unk90 = self->rotation;
            bool has_failed = 1;
            effect3->unk458 = 0;
            effect3->unk39f = 1;
            effect3->unk3a1 = 1;
            effect3->unk3a5 = 1;
            effect3->unk3a6 = 0;
            effect3->unk3a7 = 0;

            if (effect3->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0x20), battle_get_indexed_entry((BattleIndexedData*)records, 0x21),
                                     0, 0) &
                0xFF)
            {
                void* effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect3, 1, 2);

                if (slot >= 0)
                {
                    effect3->unk290 = 2;
                    effect3->unk294 = slot;
                    effect3->unk298 = 3;
                    effect3->unk29c = 0;
                    set_motion_hold((BattlePartSet*)effect3->unk1f0, 1);
                    self->unk2fa2 = 2;
                    has_failed = 0;
                    self->unk2fa0 = slot;
                    self->unk2fa4 = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                }
            }

            if (has_failed)
            {
                if (effect3 != 0)
                {
                    effect3->func_slot08(1);
                }

                effect3 = 0;
                FlushCache(0);
            }
        }

        self->unk2f9c = effect3;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->part_set.parts) < 20.0f))
        {
            self->unk2ff0 = self->position;
            func_004CCBE0(&self->rotation, &self->unk3000);
            self->unk3010 = 0.0f;
            self->action_step++;
        }

        break;
    case 2:
        position = self->position;
        impact_position = self->unk2ff0;
        self->unk2ff0 = position;
        velocity = self->unk3000;
        velocity.x *= 36.0f;
        velocity.y = 0.0f;
        velocity.z *= 36.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        vu0_move_along_xyz(&position2, &position, &self->unk3000, 50.0f);
        s32 has_hit = hit_enemies_near_enemy_adray((BattleEnemyAdrayActor*)self, &position2) & 0xFF;
        bool is_blocked = 0;

        if (has_hit == 0)
        {
            if (vector_distance(&position, &impact_position) < 25.0f && self->unk3010 != 0.0f)
            {
                is_blocked = 1;
                self->unk2ff0 = self->position;
                self->unk2ff0.x += 115.0f * self->unk3000.x;
                self->unk2ff0.y -= 112.0f;
                self->unk2ff0.z += 115.0f * self->unk3000.z;
            }
        }
        else
        {
            clear_vector((LibVector4*)&velocity2);
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity2, 0, 1);
        }

        if (has_hit != 0 || is_blocked)
        {
            settings2.unk00 = (s32)self + 0xCC0;
            settings2.unk1c = 0;
            settings2.unk04 = 0x26;
            settings2.unk18 = 0;
            settings2.unk08 = 0x27;
            settings2.unk10 = 0;
            settings2.unk0c = (s32)&self->unk2ff0;
            settings2.unk30 = 0;
            settings2.unk14 = (s32)&self->rotation;
            settings2.unk20 = self;
            settings2.unk24 = self;
            create_effect_from_settings((Battle3AC3F0Object5*)&settings2);
            end_enemy_adray_charge((BattleEnemyAdrayActor*)self, 0.0f);
            self->action_step++;
            return;
        }

        float time = self->unk3010 + g_frame_ticks;
        self->unk3010 = time;

        if (!(time < 30.0f))
        {
            end_enemy_adray_charge((BattleEnemyAdrayActor*)self, 16.0f);
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->unk2f90 = 0;
            self->unk2f9c = 0;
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

/**
 * @brief Stop Titan Fist or Sea Gate: release the sequence and let the attack and the gate fade.
 * @param self Enemy that acts.
 */
void stop_enemy_adray_placed_skill(BattleEnemyAdrayActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    self->titan_fist_attack.release(0.035714287f);

    self->sea_gate_effect.release(0.083333336f);
}

struct Battle2FABD0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8960];
    Battle2FABD0Object* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
    Battle2FABD0Object4* unk2fcc;
    s16 unk2fd0;
    s16 unk2fd2;
    s32 unk2fd4;
};

class Battle2FABD0Object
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
    Battle2FABD0Object6* unk334;
    Battle2FABD0Object6* unk338;
    u8 unk33c[0x63];
    s8 unk39f;
    u8 unk3a0[0x5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0xB8];
    Battle2FABD0Object7* unk460;
};

class Battle2FABD0Object2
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

class Battle2FABD0Object4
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
    u8 unk2ac[0x88];
    s32 unk334;
    Battle2FABD0Object6* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0xC5];
    FieldVec4A unk460;
    u8 unk470[0x80];
    s8 unk4f0;
    u8 unk4f1[0x4];
    s8 unk4f5;
    s8 unk4f6;
    u8 unk4f7[0x1];
    s8 unk4f8;
    u8 unk4f9[0x7];
    s32 unk500;
    u8 unk504[0x14];
    s32 unk518;
    s32 unk51c;
    s32 unk520;
    u8 unk524[0xC];
    FieldVec4A unk530;
    s32 unk540;
    Battle2FABD0Object* unk544;
    s32 unk548;
    s32 unk54c;
    s32 unk550;
};

class Battle2FABD0Object5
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

class Battle2FABD0Object7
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
 * @brief Run the heavy attack for the far distance: charge up, hold a homing flight and let it go at frame 77.
 * @param self Enemy that acts.
 */
void update_enemy_adray_far_heavy_attack(Battle2FABD0Object6* self)
{
    Battle2FABD0Object* flight;
    Battle2FABD0Object4* flight2;

    bool has_failed;
    void* records;
    void* effects;
    s32 entry;
    bool has_failed2;
    void* records2;
    Battle2FABD0Object7* homing;
    FieldVec4A position;
    Battle2FABD0Object* effect;
    s32 slot2;
    Battle2FABD0Object4* effect2;
    s32 entry_copy;
    s32 slot3;
    void* effects2;
    FieldVec4A flight_speed;
    FieldVec4A node_position;

    switch (self->unk570)
    {
    case 0:
        effect = (Battle2FABD0Object*)new (0) BattleAdrayCharge;
        flight = effect;

        if (flight != 0)
        {
            flight->unk334 = self;
            flight->unk338 = self;
            ((Battle2FABD0Object2*)&flight->unk290)->func_slot2C();
            flight->unk3a5 = 0;
            has_failed = 1;
            flight->unk3a6 = 1;
            records2 = self->unkcc0;
            flight->unk3a7 = 1;
            position = self->unk60;
            flight->unk60 = position;
            flight->unk90 = self->unk90;

            if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x1B),
                                    battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x1C), 0, 0) &
                0xFF)
            {
                effects = (void*)(s32)g_battle->app->effects;
                slot2 = battle_add_effect((Battle243E90Object3*)effects, flight, 1, 2);

                if (slot2 >= 0)
                {
                    flight->unk39f = 1;
                    has_failed = 0;
                    flight->unk298 = 3;
                    flight->unk29c = 0;
                    flight->unk290 = 2;
                    flight->unk294 = slot2;
                    self->unk2fc6 = 2;
                    self->unk2fc4 = slot2;
                    self->unk2fc8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot2);
                }
            }

            if (has_failed)
            {
                flight->func_slot10();
                flight = 0;
                func_00121FE0(0);
            }
        }

        self->unk2fc0 = flight;

        if (flight != 0)
        {
            effect2 = (Battle2FABD0Object4*)new (0) BattleAdrayShot;
            flight2 = effect2;

            if (flight2 != 0)
            {
                flight2->unk334 = (s32)self->unkb88;
                flight2->unk338 = self;
                ((Battle2FABD0Object5*)&flight2->unk290)->func_slot2C();
                s32 index = self->unk561;
                flight2->unk358 = 1;
                flight2->unk35c = index;
                set_flight_homing((Battle3C9A30Object*)&flight2->unk460, (s32)0, (Battle3C9A30Object2*)0, (float)0.0f);
                clear_vector((LibVector4*)&flight_speed);
                flight2->unk460 = flight_speed;
                flight2->unk298 = 1;
                flight2->unk29c = 1000.0f;
                flight2->unk4f5 = 1;
                homing = flight->unk460;

                if (homing->unk61 == 0)
                {
                    homing->func_slot60();
                }

                records = self->unkcc0;
                node_position.x = homing->unk9c;
                node_position.y = homing->unkac;
                node_position.z = homing->unkbc;
                node_position.w = 1.0f;
                flight2->unk60 = node_position;
                flight2->unk90 = self->unk90;
                entry = battle_get_indexed_entry((BattleIndexedData*)records, (s32)30);
                entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1F) - entry);
                has_failed2 = 1;

                if (entry_copy != 0)
                {
                    if (flight2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1D),
                                             battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x1F), entry_copy, 1) &
                        0xFF)
                    {
                        effects2 = (void*)(s32)g_battle->app->effects;
                        slot3 = battle_add_effect((Battle243E90Object3*)effects2, flight2, 1, 2);

                        if (slot3 >= 0)
                        {
                            s32 id = self->unk2fc8;
                            s32 slot = self->unk2fc4;
                            s32 pool = self->unk2fc6;
                            flight2->unk544 = flight;
                            flight2->unk548 = pool;
                            flight2->unk54c = slot;
                            flight2->unk550 = id;
                            flight2->unk4f0 = 7;
                            flight2->unk39a = 1;
                            flight2->unk290 = 2;
                            flight2->unk294 = slot3;
                            set_hit_flash((Battle3B4160Object*)&flight2->unk290, (s8)0x26, (Battle3B4160Object2*)0);
                            flight2->unk4f8 = 0;
                            flight2->unk4f6 = 0;
                            self->unk2fd2 = 2;
                            has_failed2 = 0;
                            self->unk2fd0 = slot3;
                            self->unk2fd4 = battle_get_effect_serial((Battle243E00Object2*)effects2, (s32)2, slot3);
                        }
                    }
                }

                if (has_failed2)
                {
                    flight2->func_slot10();
                    flight2 = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2fcc = flight2;
        }

        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 65.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.1f);
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 77.0f))
        {
            self->unk2fcc = 0;
            self->unk570++;
        }

        break;
    }
}

struct Battle2FB0C0Object5 : public BattleEnemyActor
{
    u8 unk2f90[0x30];
    Battle2FB0C0Object* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
};

struct Battle2FB0C0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle2FB0C0Object5* unk20;
    Battle2FB0C0Object5* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

struct Battle2FB0C0Object
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

class Battle2FB0C0Object2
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
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    Battle2FB0C0Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
};

class Battle2FB0C0Object3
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

/**
 * @brief Run the light attack for the middle distance: turn to the target and shoot a flight from the hand.
 * @param self Enemy that acts.
 */
void update_enemy_adray_middle_light_attack(Battle2FB0C0Object5* self)
{
    s32 marker;
    Battle2FB0C0Object6 settings;
    FieldVec4A flight_speed;
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A angles;

    switch (self->action_step)
    {
    case 0:
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)self + 0xCC0;
        settings.unk04 = 0x16;
        settings.unk08 = 0x17;
        settings.unk0c = (s32)&self->position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&self->rotation;
        settings.unk20 = self;
        settings.unk24 = self;
        Battle2FB0C0Object* effect = (Battle2FB0C0Object*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            effect->unk3a5 = 0;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2fc6 = settings.unk2a;
            self->unk2fc4 = settings.unk28;
            self->unk2fc8 = settings.unk2c;
        }

        self->unk2fc0 = effect;
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 35.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 2:
        if (get_motion_marker((BattlePartSet*)((void*)((s32)self + 0x1F0)), (float*)&marker))
        {
            Battle2FB0C0Object2* flight = (Battle2FB0C0Object2*)new (0) BattleGeneralFlight;

            if (flight != 0)
            {
                flight->unk334 = self->target;
                flight->unk338 = self;
                ((Battle2FB0C0Object3*)&flight->unk290)->func_slot2C();
                s32 action = self->action;
                flight->unk358 = 1;
                flight->unk35c = action;
                set_flight_homing((Battle3C9A30Object*)&flight->unk460, 0, 0, 0.0f);
                flight_speed.y = 0.0f;
                flight_speed.x = 45.0f;
                flight_speed.z = 45.0f;
                flight_speed.w = 0.0f;
                flight->unk460 = flight_speed;
                flight->unk298 = 1;
                flight->unk29c = 1000.0f;
                flight->unk4f5 = 1;
                LibTransform* joint = (LibTransform*)self->control_joint2;

                if (!joint->matrix_ready)
                {
                    joint->update_transform_matrix();
                }

                node_position.x = joint->transform.m[0][3];
                node_position.y = joint->transform.m[1][3];
                node_position.z = joint->transform.m[2][3];
                node_position.w = 1.0f;
                func_004CCBE0(&self->rotation, &direction);
                node_position.x += 30.0f * direction.x;
                node_position.z += 30.0f * direction.z;
                flight->unk60 = node_position;
                position = self->target->position;
                position.y -= 0.5f * self->target->height;
                turn_direction_by_yaw_pitch(&node_position, &position, (Battle3AE190Object*)&direction, 0.0f, 0.20943952f);
                flight->unk2b0 = direction;
                flight->unk3a2 = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)flight->unk90, (float*)&angles);
                void* records = (void*)((s32)self + 0xCC0);
                s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x19);
                s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, 0x1A) - entry);
                bool has_failed = 1;

                if (entry_copy != 0)
                {
                    if (flight->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0x18),
                                            battle_get_indexed_entry((BattleIndexedData*)records, 0x1A), entry_copy, 1) &
                        0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight, 1, 2);

                        if (slot >= 0)
                        {
                            flight->unk39a = 1;
                            flight->unk290 = 2;
                            flight->unk294 = slot;
                            set_hit_flash((Battle3B4160Object*)&flight->unk290, 20, 0);
                            has_failed = 0;
                            resident_sound_play_at(g_sound, 530, self->sound_emitter, 0, 0, 0x7F, 0x1F40);
                        }
                    }
                }

                if (has_failed)
                {
                    flight->func_slot10();
                    FlushCache(0);
                }
            }

            self->unk2fc0 = 0;
            self->action_step++;
        }

        break;
    }
}

/** @brief Run the current attack. */
void BattleEnemyAdrayActor::update_attack()
{
    switch (action)
    {
    case 1:
        update_enemy_adray_middle_light_attack((Battle2FB0C0Object5*)this);
        break;
    case 8:
        update_enemy_adray_far_heavy_attack((Battle2FABD0Object6*)this);
        break;
    }

    this->BattleEnemyActor::update_attack();
}

struct Battle2FB560Object3
{
    Battle2FB560Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2FB560Object : public BattleEnemyActor
{
    Battle2FB560Object3 unk2f90[1];
};

struct Battle2FB560Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

/**
 * @brief Stop a skill: release the sequence and let the first effects fade.
 * @param self Enemy that acts.
 * @param count Number of effects to fade.
 */
void stop_enemy_adray_skill(Battle2FB560Object* self, s32 count)
{
    void* sequencer = self->sequencer;
    Battle2FB560Object* self2 = self;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self2->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        for (s32 i = 0; i < count; i++)
        {
            Battle2FB560Object2* effect = self2->unk2f90[i].unk00;

            if (effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self2->unk2f90[i].unk06, self2->unk2f90[i].unk04,
                                                         self2->unk2f90[i].unk08);

                if (is_loaded)
                {
                    effect->unk3a5 = 0;
                    effect->unk3a6 = 0;
                    effect->unk3a7 = 0;
                    effect->unk3a9 = 1;
                    effect->unk360 = 0x3D124925;
                }

                self2->unk2f90[i].unk00 = 0;
                self2->unk2f90[i].unk06 = -1;
                self2->unk2f90[i].unk04 = -1;
                self2->unk2f90[i].unk08 = -1;
            }
        }
    }
    else
    {
        s32 index = 0;

        while (index < count)
        {
            self2->unk2f90[index].unk00 = 0;
            index++;
        }
    }
}

/**
 * @brief Clean up the running skill or attack when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyAdrayActor::on_state_change(u8 new_state, u8 previous_state)
{
    u8 action = this->action;

    if (action >= 0x12)
    {
        s32 new_state2 = new_state;

        if ((u32)(new_state2 - 6) > 1)
        {
            if (new_state2 == 0x10)
            {
                goto block_4;
            }

            goto block_11;
        }

    block_4:

        switch (action)
        {
        case 0x12:
            stop_enemy_adray_skill((Battle2FB560Object*)this, 2);
            break;
        default:
            stop_enemy_adray_skill((Battle2FB560Object*)this, 1);
            break;
        }
    }
    else
    {
    block_11:

        if (previous_state == 5 && g_battle->status->phase <= 5)
        {
            attack_charge_effect.release(0.06666667f);

            void* attack_flight = this->attack_flight.object;

            if (attack_flight != 0)
            {
                bool is_loaded = this->attack_flight.is_registered();

                if (is_loaded)
                {
                    end_adray_shot((Battle2F13A0Object*)attack_flight);
                }

                this->attack_flight.clear();
            }
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyAdrayActor::BattleEnemyAdrayActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    charge_effect.object = 0;
    charge_effect.slot = -1;
    charge_effect.pool = -1;
    charge_effect.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
    attack_charge_effect.object = 0;
    attack_flight.object = 0;
    titan_fist_attack.object = 0;
    sea_gate_effect.object = 0;
}
