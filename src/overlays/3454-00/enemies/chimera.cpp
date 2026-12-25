#include "overlays/3454-00/enemies/chimera.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleChimeraActor;
class BattleEnemyActor;
struct BattlePartSet;

struct Battle272A10Object;
struct Battle341C20Object5;
struct Battle342F80Object2;

extern u8 D_3E1F30[];
extern u8 D_3E1F40[];
extern u8 D_3E1F50[];
extern FieldVec4A D_3E1F60[];
extern u8 D_3E3E10[];

class Battle341C20Object
{
public:
    s32 unk00;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    s8 unk07;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    float unk18;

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

    virtual void func_slotA0(s32 value0);

    u8 unk20[88];
    ResidentSoundEmitter* unk78;
    u8 unk7c[0x4];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x30];
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    float unkfc;
    u8 unk100[0x8];
    s32 unk108;
    u8 unk10c[0x88];
    s32 unk194;
    Battle341C20Object5* unk198;
    u8 unk19c[0x1C];
    s32 unk1b8;
    s32 unk1bc;
    u8 unk1c0[0x3A];
    s8 unk1fa;
    u8 unk1fb[0x45];
    FieldVec4A unk240;
    u8 unk250[0x85];
    s8 unk2d5;
    u8 unk2d6[0xA];
    s32 unk2e0;
};

struct Battle341C20Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle341C20Object3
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

struct Battle341C20Object7
{
    FieldVec4A unk00;
};

struct Battle341C20Object8
{
    FieldVec4A unk00;
};

struct Battle341C20Object6
{
    s32 unk00;
    s32 unk04;
};

class Battle341C20Object4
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
};

// TODO: this one only matches with copy propagation off; I haven't worked out what the original did.
#pragma push
#pragma opt_propagation off
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
/**
 * @brief Shoot a fireball.
 * @param actor Enemy that shoots.
 * @param file_data Record numbers of the model and the shape.
 * @param position_data Start of the fireball.
 * @param rotation_data Rotation.
 * @param duration Life time in ticks.
 */
void shoot_chimera_fireball(void* actor, void* file_data, void* position_data, void* rotation_data, float duration)
{
    Battle341C20Object5* self = (Battle341C20Object5*)actor;
    Battle341C20Object6* files = (Battle341C20Object6*)file_data;
    Battle341C20Object7* position = (Battle341C20Object7*)position_data;
    Battle341C20Object8* rotation = (Battle341C20Object8*)rotation_data;
    Battle341C20Object* flight = (Battle341C20Object*)new (0) BattleFollowUpFlightModel;

    if (flight != 0)
    {
        flight->unk00 = (s32)D_3E1F50;
        flight->unk06 = 1;
        flight->unk08 = 0x1B7;
        flight->unk0c = 0x7F;
        flight->unk10 = 0;
        flight->unk14 = 0;
        flight->unk18 = 38.0f;
        flight->unk194 = self->unkb88;
        flight->unk198 = self;
        ((Battle341C20Object3*)&flight->unkf0)->func_slot2C();
        s32 action = self->unk561;
        flight->unk1b8 = 1;
        flight->unk1bc = action;
        set_flight_homing((Battle3C9A30Object*)&flight->unk240, 0, 0, 0.0f);
        void* records = self->unkcc0;
        flight->unkf8 = 1;
        flight->unkfc = duration;
        flight->unk2d5 = 1;
        flight->unk240 = D_3E1F60[0];
        flight->unk80 = position->unk00;
        flight->unkb0 = rotation->unk00;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0)
        {
            if (((Battle341C20Object4*)flight->unk20)->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) &
                0xFF)
            {
                Battle341C20Object* flight_effect = flight;

                if (flight != 0)
                {
                    flight_effect = (Battle341C20Object*)((u8*)flight_effect + 0x20);
                }

                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flight_effect, 1, 2);

                if (slot >= 0)
                {
                    flight->unk1fa = 1;
                    flight->unkf0 = 2;
                    flight->unkf4 = slot;
                    resident_sound_play_at(g_sound, 0x1D9, flight->unk78, 0, 0, 0x7F, 0);
                    has_failed = 0;
                }
            }
        }

        if (has_failed)
        {
            if (flight != 0)
            {
                flight->func_slotA0(1);
            }

            FlushCache(0);
        }
    }
}
#pragma pop

class Battle341F00Object2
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

    virtual float func_slot38(s32 value0, s32 value1);
};

/** @brief Run skill 6: land. */
void BattleChimeraActor::update_skill_6()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    clear_vector((LibVector4*)&velocity);
    velocity.w = 1.0f;

    switch (action_step)
    {
    case 0:
        set_motion(0xE9, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 6.0f))
        {
            action_step++;
            vertical_speed = 0.1f * (((Battle341F00Object2*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0) - position.y - 50.0f);
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 16.0f))
        {
            action_step++;
            return;
        }

        velocity.y = vertical_speed;
        break;
    default:
        velocity.y = ((Battle341F00Object2*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0) - position.y;

        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            start_landing(this);
            flight_switch_delay = 1200.0f;
        }

        break;
    }
}

/** @brief Run skill 5: take off. */
void BattleChimeraActor::update_skill_5()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        set_motion(0xE8, 0.0f, 0, 0);
        action_step++;
        return;
    case 1:
        if (battle_get_part_frame(&part_set) < 10.0f)
        {
            return;
        }

        action_step++;
        vertical_speed = -0.1f * default_flight_height;
        return;
    default:
        if (!(battle_get_part_frame(&part_set) < 20.0f))
        {
            vertical_speed = 0.0f;
        }

        if (!battle_part_is_finished(&part_set))
        {
            clear_vector((LibVector4*)&velocity);
            velocity.w = 1.0f;
            velocity.y = vertical_speed;
            is_on_ground = 0;
            is_falling = 0;
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        start_flying(this);
        flight_switch_delay = 1200.0f;
        break;
    }
}

/** @brief Run skill 4, which has its own knockback. */
void BattleChimeraActor::update_skill_4()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < timing->start_frame - 2))
        {
            unk541_bits.touches_ground = 1;
            unk542_bits.ignores_invincibility = 1;
            unk542_bits.silent_hit = 1;
            unk542_bits.overrides_silent_hit = 1;
            knockback_forward = 50.0f;
            knockback_up = 50.0f;
            knockback_power = (void*)0x20;
            unk5c8 = 0xFF;
            knockback_resistance = 0;
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle342340Object3
{
    u8 unk00[0x203];
    s8 unk203;
};

/** @brief Run skill 2: go on with skill 4 if an opponent was hit. */
void BattleChimeraActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            void* next_opponent = 0;
            s32 i = 0;
            BattleCharacterManager* characters = g_battle->app->characters;
            void* member;
            BattleChimeraActor* self2 = this;
        loop_7:
            member = characters->actors[0];

            if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0 && self2->hit_counts != 0)
            {
                next_opponent = member;
            }
            else
            {
                i++;
                characters = (BattleCharacterManager*)((u8*)characters + 4);
                self2 = (BattleChimeraActor*)((u8*)self2 + 4);

                if (i < 0xB)
                {
                    goto loop_7;
                }
            }

            if (next_opponent != 0)
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                set_action(0x15);
                begin_skill(0);
                BattlePartSet* current_part = (BattlePartSet*)part_set.parts;
                current_part = (BattlePartSet*)((s32)current_part + part_set.index * 4);
                ((Battle342340Object3*)*(s32*)((u8*)current_part))->unk203 = 0;
                battle_actor_turn_to_actor(this, (BattleActor*)next_opponent, 0.06666667f);
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Begin a skill if it fits: some need the chimera in the air, others on the ground.
 * @param self Enemy.
 * @param announces Nonzero to show the name of the skill.
 * @param unused Unused.
 */
void begin_chimera_skill(BattleChimeraActor* self, s32 announces, s32 unused)
{
    if (self->action == 0x12 == ((self->flight_height == 0.0f) & 0xFF))
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

    self->BattleEnemyActor::begin_skill(announces);
}

struct Battle342510Object6
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x3C];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x106];
    float unk678;
    u8 unk67c[0x50C];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[1];
};

struct Battle342510Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle342510Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle342510Object4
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

struct Battle342510Object7
{
    u8 unk00[0x10];
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run skill 1: turn a head to the target and shoot three fireballs. */
void BattleChimeraActor::update_skill_1()
{
    Battle342510Object6* self = (Battle342510Object6*)this;
    FieldVec4A joint_position;
    FieldVec4A angle;
    FieldVec4A sine_cosine;
    Battle342510Object7 rotation;
    FieldVec4A angles;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        Battle342510Object2* timing = (Battle342510Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02 - 10.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.16666667f);
            self->unk570++;
        }

        break;
    case 1:
        Battle342510Object3* timing2 = (Battle342510Object3*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk02))
        {
            self->unk571 = 3;
            self->unk570++;
        case_0:
            float turn_time = self->unk678;

            if (turn_time <= 0.0f)
            {
                Battle342510Object4* head_node = (Battle342510Object4*)func_00473390(self->unk50, D_3E3E10);

                if (head_node->unk61 == 0)
                {
                    head_node->func_slot60();
                }

                joint_position.x = head_node->unk9c;
                joint_position.y = head_node->unkac;
                joint_position.z = head_node->unkbc;
                joint_position.w = 1.0f;
                BattleActor* opponent = self->unkb88;
                const FieldVec4A* from = &joint_position;
                float x_distance = opponent->position.x - from->x;
                float y_distance = opponent->position.y - from->y;
                float sine_cosine2 = opponent->position.z - from->z;
                y_distance -= 0.5f * opponent->height;
                func_004CC2D0(-func_00142148(x_distance, sine_cosine2), &sine_cosine);
                float angle2 = -func_00142148(y_distance, x_distance * -sine_cosine.w + sine_cosine2 * sine_cosine.z);
                angle.x = angle2;

                if (angle2 <= -1.0471976f)
                {
                    angle.x = -1.0471976f;
                }

                float* yaw = &angle.y;
                func_004CDA40(&angles, self->unk90);
                *yaw = angles.y;
                angle.z = 0.0f;
                angle.w = 1.0f;
                angle.x += 0.17453292f * func_0010C8E0() - 0.08726646f;
                *yaw += 0.5235988f * func_0010C8E0() - 0.2617994f;
                func_004CE4C0(&rotation, &angle);
                shoot_chimera_fireball(self, D_3E1F40, &joint_position, &rotation, 1500.0f);
                turn_time = 3.0f;
                u8 shots_left = self->unk571 - 1;
                self->unk571 = shots_left;

                if (!(shots_left & 0xFF))
                {
                    self->unk570++;
                }
            }

            turn_time -= D_1B6688;
            self->unk678 = turn_time;
        }

        break;
    case 2:
        goto case_0;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle342890Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleChimeraActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run the second special attack: breathe. */
void BattleChimeraActor::update_special_attack_2()
{
    Battle342890Object5 settings;
    void* records;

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

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame < hit_frame))
        {
            s32 joint = (s32)control_joint3;
            records = &effect_records;

            if (joint != 0)
            {
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 40), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x27);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, joint, 1, 1, 350.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((Battle3B6630Object*)this->breath, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2B));
                }
            }

            action_step++;
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];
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

    battle_enemy_update_action(this);
}

/** @brief Run the long attack. */
void BattleChimeraActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1F30, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3870);
            }

            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 40.0f))
            {
                resident_sound_play_at(g_sound, 0x211, body_joint, 0, 0, 0x7F, 0);
                action_step++;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Clear up after the last action, and roll whether a weak chimera takes off or lands.
 *
 * The chance exists only below 20 percent HP and is larger in the air.
 *
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleChimeraActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleBreathObject* breath;
    BattleGeneralAttack* attack;
    s32 hp;
    s32 max_hp;
    float chance;
    breath = this->breath;

    if (breath != 0)
    {
        breath->stop();
        this->breath = 0;
    }

    attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    if (previous_state == 0xC)
    {
        unk541_bits.touches_ground = 0;
        unk542_bits.ignores_invincibility = 0;
        unk542_bits.silent_hit = 0;
        unk542_bits.overrides_silent_hit = 0;
    }

    if (g_battle->status->phase == 4)
    {
        hp = character_hp(record);
        max_hp = character_max_hp(record);

        if ((float)hp / (float)max_hp < 0.2f && flight_switch_delay <= 0.0f && wants_to_switch_flight == 0)
        {
            if (flight_height != 0.0f)
            {
                chance = 0.3f;
            }
            else
            {
                chance = 0.2f;
            }

            if (resident_random_fraction() < chance)
            {
                wants_to_switch_flight = 1;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}
#pragma pop

struct Battle342F80Object4
{
    Battle342F80Object2* unk00[12];
};

struct Battle342F80Object2
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle342F80Object7
{
    u8 unk00[0x20];
};

struct Battle342F80Object5
{
    Battle342F80Object7 unk00[11];
};

struct Battle342F80Object6
{
    u8 unk00[0x30];
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s8 value5, u8 value6, s8 value7, void* value8, void* value9,
                        s32 value10, u8 value11, u8 value12);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit opponents the body touches, and update the height and the wish to take off or land.
 *
 * Each opponent can be hit again only after a delay.
 *
 */
void BattleChimeraActor::update()
{
    Battle342F80Object4 hit_actors;
    Battle342F80Object5 hit_positions;
    Battle342F80Object6 hit_directions;

    if (unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            s32 phase = status->phase;

            if (phase <= 8)
            {
                if (phase == 4)
                {
                    BattleActionData* timing = action_data[5];
                    s32 hit_count = find_attack_targets((Battle272A10Object*)owner, this, 0, &hit_actors, 8, 1, 1, &hit_positions, &hit_directions, 0, 0, 1);

                    for (s32 j = 0; j < hit_count; j++)
                    {
                        Battle342F80Object2* hit_actor = hit_actors.unk00[j];
                        BattleChimeraActor* self2 = this;
                        self2 = (BattleChimeraActor*)((s32)self2 + hit_actor->unk558 * 4);

                        if (*(float*)((u8*)self2 + 0x2FAC) <= 0.0f)
                        {
                            unk541_bits.ignores_gravity = 1;
                            hit_sound = action_data[5]->hit_sound;
                            battle_apply_attack_hit(this, hit_actor, &hit_positions.unk00[j], 1, 5, 0, 0x100, 0, 0);
                            unk541_bits.ignores_gravity = 0;
                            *(float*)((u8*)self2 + 0x2FAC) = (float)(s32)timing->hit_interval;
                        }
                    }

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        float hit_delay = *(float*)((u8*)this + i * 4 + 0x2FAC);

                        if (!(hit_delay <= 0.0f))
                        {
                            *(float*)((u8*)this + i * 4 + 0x2FAC) = hit_delay - g_frame_ticks;
                        }
                    }

                    if (wants_to_switch_flight != 0 && state == 0 && unk545_bits.slows_in_air == 0)
                    {
                        wants_to_switch_flight = 0;

                        if (is_flying == 0)
                        {
                            this->flight_switch_delay = 1200.0f;
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(0x16);
                        }
                        else if (!(flight_height < 0.5f * default_flight_height))
                        {
                            this->flight_switch_delay = 1200.0f;
                            battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                            set_action(0x17);
                        }
                    }
                }

                float flight_switch_delay = this->flight_switch_delay;

                if (!(flight_switch_delay <= 0.0f))
                {
                    this->flight_switch_delay = flight_switch_delay - g_frame_ticks;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number and clear the effects. */
void BattleChimeraActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x19:
        variant = 0;
        break;
    case 0xDA:
        variant = 1;
        break;
    case 0xDB:
        variant = 2;
        break;
    case 220:
        variant = 3;
        break;
    case 0xDD:
        variant = 4;
        break;
    case 0x25F:
    case 0x264:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
