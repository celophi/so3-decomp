#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/actor_path.h"
#include "overlays/3253-00/characters/animation_manager.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/effects/guts_guard_effect.h"
#include "overlays/3253-00/effects/magic_charge_effect.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/enemies/giant_bat.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/interface/ghost_trail.h"
#include "overlays/3253-00/magic/magic_kernel.h"
#include "overlays/3253-00/system/battle_app.h"

class BattleActor;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;

struct Battle259E20Object10;
struct Battle25A7A0Object;
struct Battle29F140Object;
class Battle29F140Object2;
class Battle29F7F0Object;
struct Battle29FD90Object5;
struct Battle2A06A0Object2;
struct Battle2A0720Object2;
struct Battle2A0720Object7;
struct Battle2A0C90Object3;
struct Battle2A1180Object;
class Battle2A1390Object2;
struct Battle2A1520Object11;
class Battle2A1520Object7;
struct Battle2A1520Object8;
class Battle2A1520Object9;
struct Battle2A2070Object2;
struct Battle2A2070Object4;
struct Battle2A2220Object;
class Battle2A2220Object2;
class Battle2A2220Object4;
struct Battle2AB980Object2;
class Battle3A9850Object;

extern u8 D_1B60A8[8];
extern u8 D_1B60B0[4];
extern u8 D_1B60B4[4];
extern u8 D_1B60B8[4];
extern u8 D_1B60BC[4];
extern float D_3DD260[];
extern u8 D_3E1B68[];

u32 func_0010D570(s32 value0);

s32 func_0010DA50();

s32 func_0010EE80(s32 value0, s32 value1, float value2);

float func_0045FDA0(void* object0, void* object1, void* object2);

float func_004683D0(void* object0, float value1);

void func_004E9350(void* object0, void* object1);

void func_004EA060(void* object0);

void func_004DC940(void* object0);

#pragma pop

struct ObjAAAA0
{
    u8 unk00[0x598];
    s16 unk590;
    u8 unk592[0x136];
    float unk6C8;
    u8 unk6CC[0x2C];
    float unk6FC;
    float unk700;
    u8 unk704[0xC];
    float unk710;
};

struct ObjAE500
{
    u8 unk00[0xE8];
    u8 unkE8;
    u8 unkE9;
    u8 unkEA[2];
    u8 unkEC;
};

struct ObjAE810
{
    u8 unk00[0x1F8];
    void* unk1F8;
};

struct SelectedChildParent23
{
    void* children[8];
    u8 pad20[3];
    u8 selector;
};

class Battle29F140Object6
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

    virtual s32 func_slot8C(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x9C];
    float unka0;
    float unka4;
    float unka8;
    u8 unkac[0x144];
    Battle29F140Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31C];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x1];
    s8 unk533;
    u8 unk534[0x13];
    u8 flag547;
    u8 unk548[0x20];
    u8 unk568;
    u8 unk569[0xB];
    u8 unk574;
    u8 unk575[0x1];
    u8 unk576;
    u8 unk577[0xED];
    float unk664;
    u8 unk668[0x8];
    float unk670;
    u8 unk674[0x3C];
    float unk6b0;
    u8 unk6b4[0x30];
    float unk6e4;
    u8 unk6e8[0x58];
    float unk740;
    u8 unk744[0x24];
    float unk768;
    u8 unk76c[0x420];
    Battle29F140Object2* unkb8c;
};

struct Battle29F140Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x80];
    float unk90;
    u8 unk94[0x4];
    float unk98;
    u8 unk9c[0x8];
    s32 unka4;
    u8 unka8[0x15B];
    u8 unk203;
};

class Battle29F140Object2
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78(s32 value0);
};

struct Battle29F140Object4
{
    u8 unk00[0x4];
    float unk04;
};

struct Battle29F140Object5Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle29F140Object5
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle29F140Object5Bits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
};

struct Battle29F140Player
{
    Battle29F140Object* unk00[8];
    u8 unk20[0x3];
    u8 unk23;
};

/**
 * @brief Return the fifth section of the current motion, where the actor lies on the ground.
 * @param player Motions to read.
 * @return Section, or 0 if the motion has fewer sections.
 */
static inline const Battle29F140Object4* motion_range(const Battle29F140Player* player)
{
    Battle29F140Object* const* motions = player->unk00;
    const Battle29F140Object* motion = motions[player->unk23];

    if (motion->unka4 <= 4)
    {
        return 0;
    }

    return (const Battle29F140Object4*)(motion->unk0c + 0x20);
}

/**
 * @brief Set the frame of the current motion.
 * @param self Actor to change.
 * @param frame Frame to go to.
 */
static inline void set_frame(Battle29F140Object6* self, float frame)
{
    Battle29F140Object* motion = self->unk1f0[self->unk213];

    if (motion != 0)
    {
        motion->unk90 = frame;
    }
}

/**
 * @brief Advance an actor that was launched: it falls, lies on the ground and gets up again.
 *
 * An item thief takes one of its items when it lands. A defeated actor stays down.
 *
 * @param self Actor to update.
 * @return 1 once it stands, otherwise 0.
 */
s32 update_actor_launch(Battle29F140Object6* self)
{
    float marker;
    u8 is_over;

    switch (self->unk576)
    {
    case 0:
        Battle29F140Object* launch_motion = self->unk1f0[self->unk213];

        if (launch_motion != 0)
        {
            marker = launch_motion->unk98;
        }

        if (!(marker < 1.9f))
        {
            self->unk670 = 0.0f;
        }

        if (self->flag547 != 0 || self->unk531 != 0)
        {
            if (self->unk670 != 0.0f)
            {
                Battle29F140Object* landing_motion = self->unk1f0[self->unk213];

                if (landing_motion != 0)
                {
                    landing_motion->unk90 = 20.0f;
                }
            }

            float fall_speed = self->unka4;
            s32 fall_steps = 1;

            while (fall_speed < 0.0f)
            {
                fall_steps++;
                fall_speed += 0.98f;
            }

            self->unk670 = 10.0f / fall_steps;
            self->unk740 = (float)(u32)self->unk574;
            Battle29F140Object2* thief = self->unkb8c;

            if (thief != 0)
            {
                if (self->func_slot8C(0, 1, 1) != 0)
                {
                    thief->func_slot78(0x73);
                    printf(D_3E1B58);
                }
            }

            self->unk576++;
        }

        break;
    case 1:
        Battle29F140Object* fall_motion = self->unk1f0[self->unk213];

        if (fall_motion != 0)
        {
            marker = fall_motion->unk98;
        }

        if (!(marker < 4.9f))
        {
            self->unk670 = 0.0f;
            float frame = motion_range((const Battle29F140Player*)self->unk1f0)->unk04;
            Battle29F140Object* motion = self->unk1f0[self->unk213];

            if (motion != 0)
            {
                motion->unk90 = frame;
            }

            self->unk6e4 = 1000.0f;
            self->unk576++;
        }

        break;
    case 2:
        float speed_x = ee_abs(self->unka0);
        float speed_z = ee_abs(self->unka8);

        if (!(speed_x < 0.1f) || !(speed_z < 0.1f) || self->unk530 == 0)
        {
            if (self->unk531 != 0)
            {
                goto block_46;
            }
        }
        else
        {
        block_46:

            if (self->unk568 != 8)
            {
                self->unk576++;
            }
            else
            {
                const Battle29F140Object4* section = motion_range((const Battle29F140Player*)self->unk1f0);
                set_frame(self, section->unk04);

                self->unk768 = section->unk04;
                self->func_slot28();
            }
        }

        break;
    case 3:
        self->unk740 -= ((Battle29F140Object5*)g_battle)->unk58;

        if (self->unk740 <= 0.0f)
        {
            self->unk670 = 1.0f;
            self->unk664 = 1.0f;
            self->unk576++;
        }

        break;
    default:
        Battle29F140Object* rise_motion = self->unk1f0[self->unk213];

        if (rise_motion == 0)
        {
            is_over = 1 & 0xFF;
        }
        else
        {
            is_over = rise_motion->unk203;
        }

        if ((is_over & 0xFF) == 1)
        {
            if (!(self->unk6b0 <= 0.0f))
            {
                self->unk533 = 1;
            }

            return 1;
        }

        break;
    }

    return 0;
}

/** @brief A plain actor has no next state to enter. */
void BattleActor::start_next_state()
{
}

/**
 * @brief Members of the party drop no items.
 * @return Always 0.
 */
s32 BattleActor::drop_item()
{
    return 0;
}

/**
 * @brief Advance the reaction of an actor to a hit.
 * @param actor Actor that was hit.
 * @return Nonzero once it is over.
 */
u8 update_hit_reaction(BattleActor* actor)
{
    u32 state2;
    u8 state;

    switch (actor->reaction_step)
    {
    case 0:
        BattleBodyPart* motion = actor->part_set.parts[actor->part_set.index];

        if (motion == 0)
        {
            state2 = 0;
        }
        else
        {
            state2 = motion->is_held;
        }

        if (state2 != 0)
        {
            *(s32*)&actor->reaction_motion_speed = 0;
            BattleBodyPart* motion2 = actor->part_set.parts[actor->part_set.index];

            if (motion2 != 0)
            {
                motion2->is_held = 0;
            }
        }

        float result = ee_abs(actor->velocity.x);
        float result2 = ee_abs(actor->velocity.z);

        if ((result < 0.5f && result2 < 0.5f && (actor->is_on_ground != 0 || actor->is_flying != 0)) || actor->is_blocked != 0)
        {
            BattleBodyPart* motion3 = actor->part_set.parts[actor->part_set.index];

            if (motion3 != 0)
            {
                motion3->holds_at_section_end = 0;
            }

            actor->reaction_motion_speed = 1.0f;
            actor->motion_speed = 1.0f;
            actor->reaction_step++;
        }

        break;
    default:
        BattleBodyPart* motion4 = actor->part_set.parts[actor->part_set.index];

        if (motion4 == 0)
        {
            state = 1;
        }
        else
        {
            state = motion4->is_finished;
        }

        if ((state & 0xFF) == 1)
        {
            return 1;
        }

        break;
    }

    return 0;
}

struct Battle29F7F0Object2
{
    u8 unk00[0x5C];
    Battle29F7F0Object* unk58;
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;

    float get_unk520() const
    {
        return unk520;
    }

    u8 unk524[0x4B];
    s8 unk566;
    u8 unk567[0x4B0];
    FieldVec4A unka20;
    u8 unka30[0x10];
    FieldVec4A unka40;
    u8 unka50[0x50];
    u8 unkaa0[64];
    FieldVec4A unkae0;
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
};

struct Battle29F7F0Object4
{
    FieldVec4A unk00;
};

struct Battle29F7F0ObjectBits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle29F7F0Object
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

    u8 unk04[0x8C];
    u8 unk90[192];
    u8 unk150[190];
    union
    {
        u8 unk20e;
        Battle29F7F0ObjectBits20e unk20e_bits;
    };
};

void find_free_place(BattleActor* self, void* object, s8 value, s32 value2, s32 value3, s32 value4, float amount);

/**
 * @brief Move an actor along the path to its destination.
 *
 * The path state becomes 0 while it goes on, 1 on arrival and 2 when there is no way.
 *
 * @param self Actor to move.
 * @param movement Movement of the motion in this frame.
 * @param position_out Receives the destination.
 */
void follow_path(Battle29F7F0Object2* self, FieldVec4A* movement, Battle29F7F0Object4* position_out)
{
    FieldVec4A destination;
    FieldVec4A current_position;
    FieldVec4A last_position;
    FieldVec4A step;
    FieldVec4A free_place;
    s32 path_result;

    if (find_reachable_place((BattleActor*)self, &destination, 1) == 0)
    {
        self->unk566 = 2;
        return;
    }

    s32 attempt_count = 0;
    position_out->unk00 = destination;
    last_position = self->unka20;
    last_position.y -= 10.0f + self->get_unk520();
loop_4:
    current_position = self->unk60;
    current_position.y -= 10.0f + self->get_unk520();
    self->unkae0 = last_position;
    self->unkaf0 = current_position;
    self->unkb00 = destination;
    float height = movement->y;
    movement->y = 0.0f;
    float speed = vector_length(movement);
    movement->y = height;
    float ticks_scale = 60.0f / g_frame_ticks;
    speed *= ticks_scale;
    height *= ticks_scale;

    if (!(speed < 0.5f))
    {
        path_result = follow_path_points((Battle271FE0Object*)self->unkaa0, &step, speed, height);

        if (path_result == 2)
        {
            find_free_place((BattleActor*)self, &free_place, 0, 0, 0, 1, 6.0f);

            if (attempt_count <= 3)
            {
                Battle29F7F0Object* model = self->unk58;
                model->func_slot20((s32)&free_place);
                model->func_slot60();
                model->unk20e_bits.bit0 = 1;
                model->unk20e_bits.bit1 = 0;
                ee_transpose_matrix(model->unk150, model->unk90);
                attempt_count++;
                self->unk60 = free_place;
                goto loop_4;
            }

            path_result = 0;
        }
    }
    else
    {
        path_result = 0;
    }

    if (path_result == 0)
    {
        step.y = 0.0f;
        self->unka40 = step;
        self->unk566 = 0;
        return;
    }

    if (path_result == 1)
    {
        self->unk60 = destination;
        self->unk566 = 1;
        return;
    }

    self->unk566 = 2;
}

/**
 * @brief Start the path to an actor's destination.
 * @param self Actor to move.
 */
void start_path_to_destination(BattleEnemyActor* self)
{
    FieldVec4A vector;
    vu0_difference_xyz(&vector, &self->path_target, &self->path_start);
    self->unkaac = 0.0f;
    self->path_angle = atan2f(vector.z, vector.x);
    self->unkab4 = self->unkab8;
    *(s32*)&self->unkac0 = 0;
    self->path_radius = self->radius - 4.0f;
    self->path_state = 0;
}

struct Battle29FB00Object
{
    u8 unk00[0xAA0];
    s32 unkaa0;
    u8 unkaa4[0x4];
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[32];
    u8 unkb20[8];
    float unkb28;
    float unkb2c;
    float unkb30;
    float unkb34;
    s32 unkb38;
    u8 unkb3c[0x4];
    Battle29FB00Object* unkb40;
};

/**
 * @brief Set up the path of an actor inside the limits of the stage.
 * @param self Actor to set up.
 */
void set_up_ground_path(Battle29FB00Object* self)
{
    FieldVec4A direction;
    BattleStage* stage = g_battle->app->stage_holder->stage;
    vu0_difference_xyz(&direction, self->unkaf0, self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = atan2f(direction.z, direction.x);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa0 = (s32)self->unkb20;
    self->unkb40 = self;
    float x, z, y, w;
    w = stage->unk1c0;
    y = stage->unk1b8;
    z = stage->unk1bc;
    x = stage->unk1b4;
    self->unkb28 = x;
    self->unkb30 = z;
    self->unkb2c = y;
    self->unkb34 = w;
    self->unkb38 = (s32)stage->ground;
}

/**
 * @brief Choose a random reachable place near an actor.
 * @param self Actor to move.
 * @param range Largest distance on each axis beyond 100.
 * @return 1 if one was found, otherwise 0.
 */
s32 choose_random_destination(BattleActor* self, float range)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;
    clear_vector((LibVector4*)&vector);
    clear_vector((LibVector4*)&vector2);

    for (s32 i = 10; i > 0; i--)
    {
        vector.x = 100.0f + range * resident_random_fraction();
        vector.z = 100.0f + range * resident_random_fraction();

        if ((u16)resident_next_random_word() > 0x8000)
        {
            vector.x = -vector.x;
        }

        if ((u16)resident_next_random_word() > 0x8000)
        {
            vector.z = -vector.z;
        }

        vector2 = self->position;
        vector2.x += vector.x;
        vector2.y += vector.y;
        vector2.z += vector.z;
        BattleStageHolder* target = g_battle->app->stage_holder;

        if (target != 0)
        {
            void* value78 = target->stage;

            if (value78 != 0 && !!battle_sample_ground_height((BattleStage*)(Battle265660Object2*)value78, &vector2, (Battle265660Object3*)&scale))
            {
                if (self->is_flying != 0)
                {
                    float value6a8 = self->flight_height;

                    if (!(value6a8 <= 0.0f))
                    {
                        scale -= value6a8;
                    }
                }

                vector2.y = scale;
            }
        }

        self->destination = vector2;
        self->target = 0;

        if (find_reachable_place(self, &vector2, 1))
        {
            return 1;
        }
    }

    return 0;
}

class Battle29FD90Object2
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
    u8 unkc0[0x150];
    FieldVec4A unk210[4];
    s8 unk250;
};

struct Battle29FD90Object5
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Return a row of a model's joint matrix.
 * @param model Model to read.
 * @param row Row number.
 * @return The row.
 */
static inline FieldVec4A& model_row(Battle29FD90Object2* model, s32 row)
{
    return model->unk210[row];
}

/**
 * @brief Bring the matrix of a joint up to date if it is not.
 * @param model Joint to update.
 */
static inline void update_model(Battle29FD90Object2* model)
{
    if (model->unk61 == 0)
    {
        model->func_slot60();
    }
}

/**
 * @brief Set the rotation of a joint from three angles.
 * @param model Joint to turn.
 * @param angles Angles to set.
 */
static inline void set_model_rotation(Battle29FD90Object2* model, FieldVec4A* angles)
{
    FieldVec4A rotation;
    func_004E8EE0(&rotation, angles);
    vu0_start_microprogram_720_vf5(&rotation);
    model_row(model, 3).x = 0.0f;
    model_row(model, 3).y = 0.0f;
    model_row(model, 3).z = 0.0f;
    model_row(model, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(model->unk210);
    model->unk250 = 1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Turn the head of an actor toward its target or the nearest actor, a little in every frame.
 *
 * The head looks ahead when the target is too near, too far or behind. In two battles everyone looks at the enemy.
 *
 * @param self Actor to update.
 */
void update_head_tracking(BattleActor* self)
{
    if (g_battle->status->phase > 3 && g_battle->app->tutorial == 0)
    {
        if (battle_actor_is_down(self) || self->state == 0x10)
        {
            return;
        }

        Battle29FD90Object2* model = (Battle29FD90Object2*)self->head_joint;

        if (model == 0)
        {
            return;
        }

        BattleActor* target = 0;
        bool tracking = true;
        float near_distance;
        float far_distance;

        switch (self->state)
        {
        case 4:
        case 0:
        case 0x11:
        case 2:
        case 3:
        case 5:
        case 10:
            if ((self->state == 5 || self->state == 10) && (self->is_enemy == 1 || self->record->character_id != 3))
            {
                tracking = false;
            }
            else
            {
                Battle29FD90Object5* party = (Battle29FD90Object5*)self->owner;
                find_nearest_actor((BattleCharacterManager*)party, (Battle273110Object4*)self, (Battle273110Object5*)&target,
                                   (u8)(self->state == 0x11 ? 2 : 0));

                if (target == 0 || self->part_index == 0xB)
                {
                    tracking = false;
                }
                else
                {
                    near_distance = 10.0f;
                    far_distance = 1000.0f;
                }
            }

            break;
        case 1:
        case 0xD:
            if (self->target != 0)
            {
                target = self->target;
                near_distance = 15.0f;
                far_distance = 1400.0f;
            }
            else
            {
                tracking = false;
            }

            break;
        default:
            tracking = false;
            break;
        }

        if (target != 0 && (g_battle->status->battle_id == 0xF6 || g_battle->status->battle_id == 0xF5))
        {
            Battle29FD90Object5* party = (Battle29FD90Object5*)self->owner;

            for (s32 i = 0; i < 0xB; i++)
            {
                BattleActor* member = party->unk78[i];

                if (member != 0 && member->is_enemy == 1)
                {
                    near_distance = 5.0f;
                    far_distance = 9000.0f;
                    target = member;
                    break;
                }
            }
        }

        FieldVec4A look;
        clear_vector((LibVector4*)&look);
        look.w = 1.0f;
        Battle29FD90Object2* target_model = 0;

        if (target != 0)
        {
            target_model = (Battle29FD90Object2*)target->head_joint;
        }

        if (target_model == 0)
        {
            tracking = false;
        }

        FieldVec4A position;
        FieldVec4A offset;

        if (tracking)
        {
            update_model(target_model);
            offset.x = target_model->unk9c;
            offset.y = target_model->unkac;
            offset.z = target_model->unkbc;
            offset.w = 1.0f;
            update_model(model);
            position.x = model->unk9c;
            position.y = model->unkac;
            position.z = model->unkbc;
            position.w = 1.0f;
            offset.x -= position.x;
            offset.y -= position.y;
            offset.z -= position.z;
            float distance = vector_length(&offset);

            if (distance > far_distance || distance < near_distance)
            {
                look.z += 100.0f;
            }
            else
            {
                FieldVec4A matrix[4];
                func_004E9350(matrix, &self->rotation);
                vu0_start_microprogram_2d0_vf1_vf4(matrix);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(matrix);
                func_0045FDA0(matrix, &offset, &offset);

                if (offset.z <= 0.0f)
                {
                    look.z += 100.0f;
                    self->unk540_bits.ignores_invincibility = false;
                }
                else
                {
                    float yaw;

                    if (offset.x >= 0.00001f || offset.x <= -0.00001f)
                    {
                        yaw = func_00132768(offset.z / offset.x);
                    }
                    else
                    {
                        yaw = 0.0f;
                    }

                    float pitch;

                    if (offset.y >= 0.00001f || offset.y <= -0.00001f)
                    {
                        pitch = func_00132768(offset.x / offset.y);
                    }
                    else
                    {
                        pitch = 0.0f;
                    }

                    yaw = ee_abs(yaw);
                    pitch = ee_abs(pitch);

                    if (yaw >= self->head_yaw_limit && pitch >= self->head_pitch_limit)
                    {
                        self->unk540_bits.ignores_invincibility = true;
                    }
                    else
                    {
                        self->unk540_bits.ignores_invincibility = false;
                    }

                    if (self->unk540 & 1)
                    {
                        look = offset;
                    }
                    else
                    {
                        look.z += 100.0f;
                    }
                }
            }

            look.x *= -1.0f;
            look.y *= -1.0f;
            look.z *= -1.0f;
            look.w = 1.0f;
        }
        else
        {
            look.z += 100.0f;
            self->unk540_bits.ignores_invincibility = false;
        }

        func_004EA060(&look);
        look.w = 1.0f;
        position = look;
        position.x -= self->look_direction.x;
        position.y -= self->look_direction.y;
        position.z -= self->look_direction.z;
        float scale = 0.1f / vector_length(&position);
        position.x *= scale;
        position.y *= scale;
        position.z *= scale;
        position.w *= scale;
        Battle29FD90Object2* second = self->neck_joint;
        look = self->look_direction;
        look.x += position.x;
        look.y += position.y;
        look.z = 0.0f;

        if (second == 0 || self->unk543_bits.touches_ground == 0)
        {
            set_model_rotation(model, &look);
        }
        else
        {
            FieldVec4A angles = look;
            angles.x *= 0.85f;
            set_model_rotation(model, &angles);
            angles = look;
            angles.x *= 0.3f;
            angles.y = 0.0f;
            set_model_rotation(second, &angles);
        }

        self->look_direction = look;
    }
}
#pragma pop

struct Battle2A06A0Object3
{
    u8 unk00[0x220];
};

struct Battle2A06A0Object2
{
    Battle2A06A0Object3 unk00[1];
};

/**
 * @brief Play a motion of an actor.
 * @param self Actor to change.
 * @param motion Motion number.
 * @param blend_frames Frames to blend over.
 * @param is_looping True to repeat it.
 * @param keeps_time Nonzero to go on at the frame the old motion had reached.
 */
void set_actor_motion(BattleActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    self->motion_speed = 1.0f;

    if (self->part_index != motion)
    {
        s8 valueed = self->motion_slots[motion];

        if (valueed >= 0)
        {
            start_blended_motion(&self->part_set, &((Battle2A06A0Object2*)self->parts)->unk00[valueed], is_looping, keeps_time, blend_frames);
            self->is_section_looping = 0;
            self->is_section_loop_done = 0;
            self->loops_endlessly = 0;
        }
    }

    self->part_index = motion;
}

class Battle2A0720Object4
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

    virtual void func_slot38(u8 value0, u8 value1);

    u8 unk04[0xA0];
    s32 unka4;
    u8 unka8[0x488];
    s8 unk530;
    u8 unk531[0x2];
    s8 unk533;
    u8 unk534[0xE];
    union
    {
        u8 unk542;
        BattleFlagBits unk542_bits;
    };
    u8 unk543[0x2];
    u8 flag545;

    u8 flag546;

    u8 flag547;

    u8 flag548;

    u8 flag549;

    u8 flag54a;

    u8 flag54b;

    u8 flag54c;

    u8 flag54d;

    u8 flag54e;

    u8 flag54f;

    u8 flag550;
    u8 unk546[0x14];
    s8 unk55c;
    s8 unk55d;
    u8 unk55e;
    u8 unk55f[0x1];
    u8 unk560;
    u8 unk561[0x2];
    s8 unk563;
    u8 unk564[0xA];
    s8 unk56e;
    u8 unk56f[0x1];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    u8 unk573;
    u8 unk574[0x11];
    s16 unk586;
    u8 unk588[0x44];
    s32 unk5cc;
    u8 unk5d0[0xA8];
    s32 unk678;
    s32 unk67c;
    s32 unk680;
    s32 unk684;
    u8 unk688[0x40];
    float unk6c8;
    u8 unk6cc[0x10];
    s32 unk6dc;
    u8 unk6e0[0x8];
    float unk6ec;
    float unk6f0;
    u8 unk6f4[0x48C];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x4];
    s32 unkb8c;
    s32 unkb90;
    s32 unkb94;
    u8 unkb98[0x8];
    s32 unkba0;
};

struct Battle2A0720Object2
{
    u8 unk00[0x10];
    s32 unk10;
    Battle258B80Object3* unk14;
    u8 unk18[0x74];
    Battle2A0720Object7* unk8c[6];
    u8 unka4[0xC];
    s32 unkb0[6];
};

struct Battle2A0720Object7Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle2A0720Object7
{
    u8 unk00[0xD6];
    union
    {
        u8 unkd6;
        Battle2A0720Object7Bitsd6 unkd6_bits;
    };
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the status flags of a record.
 * @param record Record to read.
 * @return Status flags; defeated and petrified if the checksum is wrong.
 */
static inline s32 decoded_flags(const LibCharacterRecord* record)
{
    if ((s32)record->flags_experience_checksum !=
        ((s32)record->checksum_salt ^ ((s32)record->encoded_experience ^ ((s32)record->encoded_flags + (s32)record->checksum_salt))))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Put an actor into another state.
 *
 * This ends what the old state left behind: a cast, its effect, timers and counters. A disabled actor keeps its state
 * until it is free.
 *
 * @param self Actor to change.
 * @param state State to enter.
 */
void battle_actor_set_state(Battle2A0720Object4* self, u8 state)
{
    s32 cast_slot;
    Battle2A0720Object2* magic;
    s32 next = state;
    self->flag550 = 1;

    if (self->unk55e != next)
    {
        self->unk542_bits.has_experience_bonus = 0;
        u8 current_state = self->unk55e;

        if (current_state != 6 || next != 7)
        {
            if (current_state == 0x10)
            {
                s32 disable_flags = self->unk5cc;

                if (disable_flags & 6)
                {
                    self->unk5cc = disable_flags & ~6;
                    self->unk542_bits.slows_in_air = 0;
                    self->unk542_bits.touches_ground = 0;
                }
                else if (!battle_actor_is_down((BattleActor*)self))
                {
                    LibCharacterRecord* record = self->unkb84;

                    if (decoded_flags(record) & 0x26 || self->unk5cc & 0x1F)
                    {
                        if (!(character_flags(record) & 1))
                        {
                            return;
                        }
                    }
                }
            }

            if (next == 0x10)
            {
                if (character_flags(self->unkb84) & 1)
                {
                    return;
                }

                self->unka4 = 0;
                self->unk533 = 0;
                self->unk530 = 0;
            }

            if (next == 0x10 || next == 8)
            {
                void* eyelid = (void*)self->unkb90;

                if (eyelid != 0)
                {
                    func_004683D0(eyelid, 100.0f);
                    self->unk56e = 2;
                }
            }

            self->unkb8c = 0;
            float recovery_delay = 0.0f;
            self->unk560 = self->unk55e;
            self->unk55e = state;
            self->unk55d = 0;
            self->unk6dc = 0;
            self->unk6ec = self->unk6f0;

            u8 previous = self->unk560;

            if (next == 0)
            {
                if (previous == 5 || previous == 0xC || previous == 0xD || previous == 10)
                {
                    recovery_delay = 35.0f;
                }
                else if (previous == 1)
                {
                    recovery_delay = 15.0f;
                }
                else if (recovery_delay <= 15.0f)
                {
                    recovery_delay = 15.0f;
                }
            }

            if (!(recovery_delay <= self->unk6c8))
            {
                self->unk6c8 = recovery_delay;
            }

            self->func_slot38(state, self->unk560);

            if ((u32)(next - 6) <= 2 || next == 0xE || next == 0x10 || next == 0xFF || next == 0)
            {
                cast_slot = self->unk586;

                if (cast_slot != -1 && self->unk560 == 0xB && self->unk573 <= 4)
                {
                    magic = (Battle2A0720Object2*)g_battle->app->magic;

                    if (cast_slot < 6)
                    {
                        if (cast_slot >= 0)
                        {
                            u8* slot_state = (u8*)(cast_slot + (s32)magic) + 0xA4;
                            u8 slot_step = *slot_state;

                            if (slot_step == 1)
                            {
                                if (g_battle->status->phase == 4)
                                {
                                    cancel_file_read(magic->unk14, magic->unkb0[cast_slot]);
                                }
                            }
                            else if (slot_step == 2)
                            {
                                end_magic_script((Battle3806E0Object*)magic->unk8c[cast_slot]);
                            }

                            if (cast_slot < 6 && cast_slot >= 0 && magic->unk10 != 0)
                            {
                                magic->unk8c[cast_slot]->unkd6_bits.bit2 = 0;
                                *slot_state = 0;
                            }
                        }
                    }

                    self->unk586 = -1;
                    self->unk563 = 0;
                }

                void* cast_effect = (void*)self->unkba0;

                if (cast_effect != 0)
                {
                    end_magic_charge((Battle3A1B60Object2*)cast_effect);
                    self->unkba0 = 0;
                }
            }

            if (next == 4 || next == 1)
            {
                self->unk55c = 0;

                if (!(0.0625f * self->unkb84->scaled_fury < 100.0f))
                {
                    battle_actor_use_fury((BattleActor*)self, 1.0f);
                }
            }

            if (next == 0xE)
            {
                void* face = (void*)self->unkb94;

                if (face != 0)
                {
                    func_004683D0(face, 100.0f);
                }
            }

            self->unk570 = 0;
            self->unk678 = 0;
            self->unk571 = 0;
            self->unk67c = 0;
            self->unk572 = 0;
            self->unk680 = 0;
            self->unk573 = 0;
            self->unk684 = 0;
            func_00278300((BattleEffectBody*)self, 0, 0);
        }
    }
}
#pragma pop

/** @brief A plain actor does nothing when its state changes. */
void BattleActor::on_state_change(u8, u8)
{
}

/**
 * @brief Set the action an actor performs and the reach that belongs to it.
 * @param self Actor to change.
 * @param action Action number; values from 0x24 are ignored.
 */
void set_actor_action(BattleActor* self, u8 action)
{
    self->previous_action = self->action;
    self->action = action;
    BattleActionData* data = self->action_data[action];

    if (data != 0)
    {
        self->max_reach = data->max_range * 8;
        self->min_reach = data->min_range * 8;
    }
}

class Battle2A0C90Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0xD0];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle2A0C90Object3* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31F];
    u8 unk533;
    u8 unk534[0x11];
    u8 flag545;

    u8 flag546;

    u8 flag547;

    u8 flag548;

    u8 flag549;

    u8 flag54a;

    u8 flag54b;

    u8 flag54c;

    u8 flag54d;

    u8 flag54e;

    u8 flag54f;

    u8 flag550;
    u8 unk546[0xC];
    u8 unk554;
    u8 unk555[0x4];
    u8 unk559;
    u8 unk55a[0x2];
    u8 unk55c;
    u8 unk55d;
    u8 unk55e;
    u8 unk55f[0x1];
    u8 unk560;
    u8 unk561[0x13A];
    float unk69c;
    u8 unk6a0[0x8];
    float unk6a8;
    u8 unk6ac[0x4D0];
    LibCharacterRecord* unkb84;
};

struct Battle2A0C90Object3
{
    u8 unk00[0x203];
    u8 unk203;
};

/**
 * @brief Return whether a motion is over.
 * @param motion Motion to read, or null.
 * @return Nonzero if it is, or without a motion.
 */
static inline u8 motion_state(const Battle2A0C90Object3* motion)
{
    if (motion == 0)
    {
        return 1 & 0xFF;
    }

    return motion->unk203 & 0xFF;
}

/**
 * @brief Choose the motion of an actor that stands or moves.
 * @param self Actor to update.
 * @return True if a new step started.
 */
bool update_actor_movement_motion(Battle2A0C90Object5* self)
{
    float speed = self->unk69c;
    bool can_advance = true;

    if (self->flag54c != 0)
    {
        align_actor_to_model((Battle2AB980Object2*)self);
        speed = 0.0f;
        self->flag54c = 0;
        can_advance = false;
    }

    bool started = false;

    if (g_battle->status->phase <= 3)
    {
        return 0;
    }

    if (self->unk55e == 4 || self->unk55e == 1 || self->unk55e == 0xF)
    {
        switch (self->unk55d)
        {
        case 0:
            if (self->unk554 == 1)
            {
                const u8* motions;

                if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
                {
                    motions = D_1B60B8;
                }
                else
                {
                    motions = D_1B60B0;
                }

                self->func_slot20(motions[self->unk55c], 0.0f, 0, 0);

                if (motion_state(self->unk1f0[self->unk213]) == 1)
                {
                    self->unk55c++;

                    if (motions[self->unk55c] == 0xFE)
                    {
                        self->unk55c = 1;
                    }

                    self->func_slot20(motions[self->unk55c], 0.0f, 0, 0);
                    started = true;
                }
            }
            else
            {
                s32 motion;

                if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
                {
                    motion = 0x1B;
                }
                else
                {
                    motion = 1;
                }

                self->func_slot20(motion, speed, 1, 1);
                self->unk55d++;
            }

            break;
        }
    }
    else if (self->unk55e == 0)
    {
        switch (self->unk55d)
        {
        case 0:
        {
            s32 motion;

            float rate = speed;

            if (character_fury(self->unkb84) <= 30.0f && self->unk559 == 0 && can_advance)
            {
                motion = 0xB;
                rate = 1.1f * speed;
            }
            else if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
            {
                motion = 0x1A;
            }
            else
            {
                motion = 0;
            }

            if (self->unk554 == 1 && (self->unk560 == 4 || self->unk560 == 1))
            {
                u8 step = self->unk55c;

                if (step == 0)
                {
                    self->func_slot20(motion, rate, 1, 1);
                    self->unk55d = 0xFF;
                }
                else
                {
                    const u8* motions;

                    if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
                    {
                        motions = D_1B60BC;
                    }
                    else
                    {
                        motions = D_1B60B4;
                    }

                    self->func_slot20(motions[step & 0xFF], 0.0f, 0, 0);

                    if (can_advance)
                    {
                        self->unk55d++;
                    }
                }
            }
            else
            {
                self->func_slot20(motion, rate, 1, 1);

                if (can_advance)
                {
                    self->unk55d++;
                }
            }

            break;
        }
        case 1:
            if (motion_state(self->unk1f0[self->unk213]) == 1)
            {
                s32 motion;
                float rate;

                if (character_fury(self->unkb84) <= 10.0f && self->unk559 == 0)
                {
                    motion = 0xB;
                    rate = 1.1f * speed;
                }
                else
                {
                    if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
                    {
                        motion = 0x1A;
                    }
                    else
                    {
                        motion = 0;
                    }

                    if (self->unkd4 == 0xB)
                    {
                        rate = 0.8f * speed;
                    }
                    else
                    {
                        rate = 0.0f;
                    }
                }

                self->func_slot20(motion, rate, 1, 1);
                self->unk55d++;
            }

            break;
        }
    }

    return started;
}

struct Battle2A1180Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x150];
    Battle2A1180Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x353];
    u8 unk55e;
    u8 unk55f[0x4D8];
    float unka40;
    float unka44;
    float unka48;
};

struct Battle2A1180Object3
{
    FieldVec4A unk00;
};

struct Battle2A1180Object
{
    u8 unk00[0x206];
    u8 unk206;
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Turn the movement of a motion into the direction an actor faces or walks.
 * @param actor Actor that moves.
 * @param movement Movement to turn.
 * @param unused Not used.
 */
void rotate_movement_to_actor(void* actor, void* movement, void* unused)
{
    FieldVec4A rotation;
    FieldVec4A local_movement;
    FieldVec4A matrix[4];
    FieldVec4A angles;
    s32 sets_height;
    s32 sets_height2;
    Battle2A1180Object2* self = (Battle2A1180Object2*)actor;
    Battle2A1180Object3* movement_vector = (Battle2A1180Object3*)movement;
    s32 state3 = self->unk55e;

    if (state3 == 4 || state3 == 1)
    {
        if (self->unka40 || self->unka44 || self->unka48)
        {
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &self->unka40, 0.0f);
            func_004E8EE0(&rotation, &angles);
        }
        else
        {
            rotation = self->unk90;
        }
    }
    else
    {
        rotation = self->unk90;
    }

    local_movement = movement_vector->unk00;
    float distance_x = ee_abs(local_movement.x);
    float distance_y = ee_abs(local_movement.y);
    float distance_z = ee_abs(local_movement.z);

    if (distance_x < 0.0008f)
    {
        if (!(distance_y < 0.0008f))
        {
            Battle2A1180Object* motion = self->unk1f0[self->unk213];

            if (motion == 0)
            {
                sets_height = 0;
            }
            else
            {
                sets_height = motion->unk206;
            }

            if (sets_height == 0)
            {
                goto block_16;
            }
        }
        else
        {
        block_16:

            if (distance_z < 0.0008f)
            {
                return;
            }
        }
    }

    func_004E9350(matrix, &rotation);
    Battle2A1180Object* current_motion = self->unk1f0[self->unk213];

    if (current_motion == 0)
    {
        sets_height2 = 0;
    }
    else
    {
        sets_height2 = current_motion->unk206;
    }

    if (sets_height2 == 0)
    {
        local_movement.y = 0.0f;
    }

    vu0_dot_matrix_rows(matrix, &local_movement, movement_vector);
}

struct Battle2A1390Object5
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle2A1390Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x1C0];
    s32 unk214[11];
    Battle2A1390Object5 unk240[7];
    s32 unk278;
    u8 unk27c[0x2A4];
    float unk520;
    u8 unk524[0x3D];
    u8 unk561;
    u8 unk562;
    u8 unk563[0x621];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x34];
    Battle2A1390Object2* unkbbc[1];
};

struct Battle2A1390Object7
{
    u8 unk00[0x11];
};

struct Battle2A1390Object
{
    Battle2A1390Object7 unk00[1];
};

extern Battle2A1390Object D_3DD280[];

class Battle2A1390Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

void* func_00100E70(s32 size, s32 line, const char* file);

struct Battle2A1390Part
{
    u8 unk00[0x8];
    Battle2A1390Part* next;
    u8 unk0c[0x1];
    u8 unk0d;
    u8 unk0e[0x1];
    u8 unk0f;
    u8 unk10[0x8];
    u8 unk18;
};

struct Battle2A1390Mesh
{
    u8 unk00[0x5A4];
    Battle2A1390Part parts;
};

/**
 * @brief Return whether a part of a mesh is drawn.
 * @param part Part to read.
 * @return True if it is.
 */
static inline bool is_part_drawn(const Battle2A1390Part* part)
{
    return part->unk0d != 0 && part->unk18 != 0;
}

/**
 * @brief Count the drawn parts of an enemy's model for the debug display.
 * @param self Enemy to read.
 */
static inline void count_model_parts(Battle2A1390Object4* self)
{
    if (self->unk50 != 0)
    {
        Battle2A1390Mesh* mesh = (Battle2A1390Mesh*)func_004A1120((void*)self->unk50, 0);
        s32 count = 0;

        while (mesh != 0)
        {
            const Battle2A1390Part* head = &mesh->parts;
            const Battle2A1390Part* part = head;

            while (true)
            {
                part = part->next;

                if (head == part)
                {
                    break;
                }

                if (part->unk0f == 1 && is_part_drawn(part))
                {
                    count++;
                }
            }

            mesh = (Battle2A1390Mesh*)lib_find_next_renderable_entry((LibEntryManager*)self->unk50, mesh);
        }

        if (count != 0)
        {
            g_battle->app->physique_modifiers[self->unk561] = count;
            g_battle->app->physique_character_ids[self->unk561] = self->unkb84->character_id;
        }
    }
}

/**
 * @brief Look up the joints of an actor's model and create its trails.
 * @param self Actor to set up.
 */
void find_model_joints(Battle2A1390Object4* self)
{
    void* value50 = (void*)self->unk50;

    if (value50 != 0)
    {
        s32* table = self->unk214;

        for (s32 i = 0; i < 31; i++)
        {
            table[i] = func_004A0B70(value50, (void*)((s32)D_3DD280 + i * 0x11));
        }

        if (self->unk278 == 0)
        {
            self->unk278 = func_004A0B70(value50, D_3E1B68);
        }

        float scale = 700.0f + 2.0f * self->unk520;

        if (self->unk562 == 0 && self->unkb84->character_id == 6)
        {
            scale += 700.0f;
        }

        for (s32 j = 0; j < 4; j++)
        {
            self->unkbbc[j] = 0;

            if (self->unk240[j].unk00 != 0)
            {
                Battle2A1390Object2* target = (Battle2A1390Object2*)func_00100E70(0x80, 2545, D_3E1B48);

                if (target != 0)
                {
                    target = (Battle2A1390Object2*)construct_ghost_trail((Battle25A7A0Object*)target, self);
                }

                if (target != 0)
                {
                    if ((set_up_ghost_trail((Battle259E20Object10*)target, scale) & 0xFF) == 1)
                    {
                        g_update_list->append_node(target, -1);
                        self->unkbbc[j] = target;
                    }
                    else
                    {
                        target->func_slot10();
                    }
                }
            }
        }

        if (self->unk562 == 1)
        {
            count_model_parts(self);
        }
    }
}

struct Battle2A1520Object11Bits9
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle2A1520Object11
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0x7];
    union
    {
        u8 unk09;
        Battle2A1520Object11Bits9 unk09_bits;
    };
};

struct Battle2A1520Object5
{
    u8 unk00[0x64];
    float unk64;
    u8 unk68[0x188];
    Battle2A1520Object8* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    Battle2A1520Object7* unk214[199];
    u8 unk530;
    u8 unk531[0x2];
    u8 unk533;
    u8 unk534[0x1D];
    u8 unk547[6];
    u8 unk54d[0xB];
    u8 unk559;
    u8 unk55a[0x4];
    u8 unk55e;
    u8 unk55f[0x1D];
    s8 unk57c;
    u8 unk57d[0x14];
    u16 unk592;
    u8 unk594[0x1A8];
    float unk740[8];
    float unk760;
    u8 unk764[0x41C];
    LibCharacterRecord* unkb84;
};

struct Battle2A1520Object3
{
    u8 unk00;
};

struct Battle2A1520Object4
{
    u8 unk00;
};

class Battle2A1520Object7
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2A1520Object8
{
    u8 unk00[0x50];
    Battle2A1520Object9* unk50[16];
    float unk90;
};

class Battle2A1520Object9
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

    virtual float func_slot50(s32 value0, float value1);
};

/**
 * @brief Read a channel of a motion at its current frame.
 * @param motion Motion to read.
 * @param channel Channel number.
 * @return Value, or zero without the channel.
 */
static inline float channel_value(Battle2A1520Object8* motion, s32 channel)
{
    float result = 0.0f;

    if (channel <= 0xF && channel >= 0)
    {
        Battle2A1520Object9* track = motion->unk50[channel];

        if (track != 0)
        {
            track->func_slot50((s32)&result, motion->unk90);
        }
    }

    return result;
}

/**
 * @brief Play the sounds and the dust of an actor's steps, and shake the camera for a heavy one.
 * @param self Actor to update.
 * @param movement Movement of this frame.
 */
void update_actor_footsteps(Battle2A1520Object5* self, void* movement)
{
    u8 actor_state;
    s32 dust_kind;
    s32 character;
    s32 sound_offset;
    Battle2A1520Object3* is_down;
    BattleStageHolder* stage_holder;
    Battle2A1520Object4* was_down;
    void* stage;
    s32 foot;
    Battle2A1520Object7* joint;
    Battle2A1520Object8* motion;
    float foot_contact;
    float random_part;
    s32 pitch;
    s32 step_sound;
    float dust_size;
    s8 weight;
    float shake_strength;
    float shake_time;
    void* camera;
    FieldVec4A foot_position;
    FieldVec4A giant_shake;
    FieldVec4A large_shake;
    FieldVec4A shake;
    bool is_soft_step;
    s32 volume;

    if (((Battle2A1520Object11*)g_battle->status)->unk01 > 3)
    {
        if (self->unk530 != 0 || self->unk533 != 0)
        {
            if (vector_length(movement) < 0.85f || (actor_state = self->unk55e, actor_state == 0x10) || actor_state == 8)
            {
                return;
            }

            float seconds = g_battle->frame_step;

            float* timer = self->unk740;

            for (s32 slot = 0; slot < 6; slot++)
            {
                *timer -= seconds;

                if (*timer < 0.0f)
                {
                    *timer = 0.0f;
                }

                timer++;
            }

            is_soft_step = 0;
            dust_kind = 1;

            if (self->unk559 == 0)
            {
                character = self->unkb84->character_id;

                if (character == 1 && ((Battle2A1520Object11*)g_battle->status)->unk09_bits.bit3 != 0)
                {
                    sound_offset = 16;
                }
                else
                {
                    if (character == 8 || character == 1)
                    {
                        is_soft_step = 1;
                    }

                    if (character == 10)
                    {
                        sound_offset = 6;
                    }
                    else
                    {
                        sound_offset = (character - 1) * 2;
                    }
                }
            }
            else if (self->unk592 == 0)
            {
                sound_offset = 16;
            }

            if (self->unk55e != 0)
            {
                dust_kind = 2;
                sound_offset++;
            }

            is_down = (Battle2A1520Object3*)self->unk547;
            stage_holder = g_battle->app->stage_holder;
            was_down = (Battle2A1520Object4*)self->unk54d;

            if (stage_holder != 0)
            {
                stage = (void*)(s32)stage_holder->stage;
                foot = 0;

                if (stage != 0)
                {
                    while (foot < 6)
                    {
                        joint = self->unk214[D_1B60A8[foot]];
                        was_down->unk00 = is_down->unk00;

                        if (joint != 0)
                        {
                            func_004DC940(joint);

                            if (joint->unk61 == 0)
                            {
                                joint->func_slot60();
                            }

                            foot_position.x = joint->unk9c;
                            foot_position.y = joint->unkac;
                            foot_position.z = joint->unkbc;
                            foot_position.w = 1.0f;
                            motion = self->unk1f0[self->unk213];

                            if (motion == 0)
                            {
                                foot_contact = 0.0f;
                            }
                            else
                            {
                                foot_contact = channel_value(motion, foot + 10);
                            }

                            if (!(foot_contact < 0.1f))
                            {
                                if (!(foot_contact < 1.1f))
                                {
                                    is_down->unk00 = 1;
                                }
                                else
                                {
                                    is_down->unk00 = 0;
                                }
                            }
                            else if (!(foot_position.y <= self->unk64 - 5.0f))
                            {
                                is_down->unk00 = 1;
                            }
                            else
                            {
                                is_down->unk00 = 0;
                            }
                        }
                        else
                        {
                            is_down->unk00 = 0;
                        }

                        if (is_down->unk00 == 1 && was_down->unk00 == 0 && self->unk740[foot] <= 0.0f)
                        {
                            if (((Battle2A1520Object11*)g_battle->status)->unk01 <= 6)
                            {
                                union
                                {
                                    u32 bits;
                                    float value;
                                } data;

                                battle_random();
                                data.bits = (g_random_seed & 0x7FFFFF) | 0x3F800000;
                                random_part = data.value - 1.0f;
                                volume = 0x7F - (s32)(48.0f * random_part);

                                if (!is_soft_step)
                                {
                                    pitch = 0x600 - (s32)(3072.0f * random_part);
                                }
                                else
                                {
                                    pitch = 0xC0 - (s32)(384.0f * random_part);
                                }

                                step_sound = self->unk592;

                                if (step_sound == 0)
                                {
                                    s32 sound = get_footstep_sound((Battle265590Object2*)stage, &foot_position);
                                    play_emitter_sound((ResidentSoundEmitter*)joint, sound + sound_offset, volume, pitch);
                                }
                                else
                                {
                                    play_emitter_sound((ResidentSoundEmitter*)joint, step_sound, volume, pitch);
                                }
                            }

                            self->unk740[foot] = 10.0f;

                            if (self->unk533 == 0)
                            {
                                if (((Battle2A1520Object11*)g_battle->status)->unk01 <= 8)
                                {
                                    dust_size = self->unk760;

                                    if (!(dust_size <= 0.0f))
                                    {
                                        func_003B7F70((Battle3BCBE0Object2*)(g_battle->app->unkf0), (Battle3BCBE0Object3*)&foot_position, dust_kind & 0xFF,
                                                      7.0f + dust_size);
                                    }
                                }

                                weight = self->unk57c;

                                if (weight > 0)
                                {
                                    shake_strength = 4.0f + weight * 2;

                                    if (!(shake_strength <= 40.0f))
                                    {
                                        shake_strength = 40.0f;
                                    }

                                    if (!(shake_strength <= 18.0f))
                                    {
                                        shake_time = 12.0f;
                                    }
                                    else
                                    {
                                        shake_time = 8.0f;
                                    }

                                    camera = (void*)(s32)g_battle->app->camera;

                                    if (self->unkb84->character_id == 0x4C || self->unkb84->character_id == 0x1BA || self->unkb84->character_id == 0x1BB ||
                                        self->unkb84->character_id == 0x1BC || self->unkb84->character_id == 0x1BD)
                                    {
                                        giant_shake.x = 20.0f;
                                        giant_shake.y = 80.0f;
                                        giant_shake.z = 20.0f;
                                        giant_shake.w = 1.0f;
                                        start_battle_camera_shake_at(camera, &giant_shake, (Battle249560Object*)joint, 40.0f, 0.9f);
                                        start_pad_motor_fade(g_battle->pads, 0, 1, 0xF5, 0, 0x19);
                                    }
                                    else if (self->unkb84->character_id == 0x33 || self->unkb84->character_id == 0x156 || self->unkb84->character_id == 0x156 ||
                                             self->unkb84->character_id == 0x158 || self->unkb84->character_id == 0x159)
                                    {
                                        large_shake.x = 8.0f;
                                        large_shake.y = 38.0f;
                                        large_shake.z = 8.0f;
                                        large_shake.w = 1.0f;
                                        start_battle_camera_shake_at(camera, &large_shake, (Battle249560Object*)joint, 18.0f, 0.9f);
                                        start_pad_motor_fade(g_battle->pads, 0, 1, 0xD7, 0, 0xF);
                                    }
                                    else
                                    {
                                        shake.x = 0.2f * shake_strength;
                                        shake.y = shake_strength;
                                        shake.z = 0.2f * shake_strength;
                                        shake.w = 1.0f;
                                        start_battle_camera_shake_at(camera, &shake, (Battle249560Object*)joint, shake_time, 0.9f);
                                    }
                                }
                            }
                        }

                        was_down++;
                        is_down++;
                        foot++;
                    }
                }
            }
        }
    }
}

struct Battle2A1CA0Object2
{
    u8 unk00[0x50];
    float unk50;

    float get_unk50() const
    {
        return unk50;
    }
};

struct Battle2A1CA0Object4
{
    u8 unk00[0x50];
    float unk50;

    float get_unk50() const
    {
        return unk50;
    }
};

/**
 * @brief Let an actor blink, and move its mouth with the voices it plays.
 * @param self Actor to update.
 */
void update_face(BattleActor* self)
{
    s32 state2 = self->state;
    s32 ticks = g_battle->frame_ticks;

    if (self->eyelid_shape != 0)
    {
        switch (self->blink_step)
        {
        case 0:
            self->blink_timer -= ticks;

            if (self->blink_timer < 0 || state2 == 6 || state2 == 8 || state2 == 0x10)
            {
                self->eyelid_weight = 0.0f;
                self->blink_step++;
            }

            break;
        case 1:
            float seconds = g_battle->frame_step;
            self->eyelid_weight += 8.6f * seconds;
            Battle2A1CA0Object2* eyelid = self->eyelid_shape;
            float closing_weight = self->eyelid_weight + eyelid->get_unk50();
            func_004683D0(eyelid, closing_weight);

            if (!(closing_weight < 100.0f))
            {
                if ((func_0010DA50() & 0x7F) <= 0xE)
                {
                    self->blink_timer = func_0010D710(6, 8);
                }
                else
                {
                    self->blink_timer = func_0010D710(0, 2);
                }

                self->blink_step++;
            }

            break;
        case 2:
            s32 time_left = self->blink_timer;

            if (time_left > 0)
            {
                self->blink_timer = time_left - ticks;
            }

            if (self->blink_timer <= 0)
            {
                self->eyelid_weight = 0.0f;

                if (state2 != 6 && state2 != 8 && state2 != 0x10)
                {
                    self->blink_step++;
                }
            }

            break;
        default:
            float seconds2 = g_battle->frame_step;
            self->eyelid_weight -= 5.9f * seconds2;
            Battle2A1CA0Object2* eyelid2 = self->eyelid_shape;
            float opening_weight = self->eyelid_weight + eyelid2->get_unk50();
            func_004683D0(eyelid2, opening_weight);

            if (opening_weight <= 0.0f)
            {
                self->blink_count++;

                if (self->blink_count > 4)
                {
                    self->blink_count = 4;
                }

                if (func_0010D570(100) <= 0x18 && self->blink_count >= 4)
                {
                    self->blink_timer = func_0010D710(20, 60);
                    self->blink_count = 0;
                }
                else
                {
                    self->blink_timer = func_0010D710(150, 270);
                }

                self->blink_step = 0;
            }

            break;
        }
    }

    if (self->mouth_shape != 0 && state2 != 8 && state2 != 0x10)
    {
        float mouth_goal = 0.0f;
        s32 voice = 0;

        while (voice < 2)
        {
            s32 level = 0;
            s32 handle = self->voice_handles[voice];

            if (handle >= 0)
            {
                level = func_0010EE80(D_1B6624, handle, 0.0f);
            }

            float voice_weight = D_3DD260[level];

            if (!(voice_weight <= mouth_goal))
            {
                mouth_goal = voice_weight;
            }

            voice++;
        }

        float mouth_weight = (self->mouth_shape)->get_unk50();

        if (!(mouth_weight <= mouth_goal))
        {
            mouth_weight -= (10.0f + ee_abs(6.0f) * func_0010D3B0());

            if (mouth_weight < mouth_goal)
            {
                mouth_weight = mouth_goal;
            }
        }
        else
        {
            mouth_weight += (18.0f + ee_abs(6.0f) * func_0010D3B0());

            if (!(mouth_weight <= mouth_goal))
            {
                mouth_weight = mouth_goal;
            }
        }

        func_004683D0(self->mouth_shape, mouth_weight);
    }

    if (self->state == 0xE)
    {
        void* face = (void*)self->face_shape;

        if (face != 0)
        {
            func_004683D0(face, 100.0f);
        }
    }
}

struct Battle2A2070Object3
{
    Battle2A2070Object2* unk00;
    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x523];
    s8 unk56e;
    s8 unk56f;
    u8 unk570[0x3B];
    s32 unk5ac;
    u8 unk5b0[0x5D8];
    s32 unkb90;
    Battle2A2070Object2* unkb94;
    Battle2A2070Object2* unkb98;
};

struct Battle2A2070Object
{
    u8 unk00[0x5A4];
    u8 unk5a4[8];
    Battle2A2070Object2* unk5ac;
};

struct Battle2A2070Object2
{
    u8 unk00[0x8];
    Battle2A2070Object2* unk08;
    u8 unk0c[0x3];
    u8 unk0f;
    u8 unk10[0x20];
    Battle2A2070Object4* unk30;
};

struct Battle2A2070Object4
{
    s32 unk00;
};

s32 func_004A1120(void* object0, const char* name);

/**
 * @brief Return whether a node is the end of a list.
 * @param list List to read.
 * @param node Node to test.
 * @return True if it is.
 */
static inline bool is_list_end(const void* list, const void* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Look up the blendable face parts of an actor's model.
 * @param self Actor to set up.
 */
void find_face_parts(Battle2A2070Object3* self)
{
    s32 count = 0;
    void* list = (void*)self->unk50;

    for (Battle2A2070Object* node = (Battle2A2070Object*)func_004A1120(list, 0); node != 0; node = (Battle2A2070Object*)func_004A0690(list, node))
    {
        Battle2A2070Object2* item = node->unk5ac;
        const void* head = node->unk5a4;

        while (!is_list_end(head, item))
        {
            if (item->unk0f == 2)
            {
                s32 kind = item->unk30->unk00;

                if (kind == 0)
                {
                    self->unkb90 = (s32)item;
                    count++;
                }
                else if (kind == 1)
                {
                    self->unkb98 = item;
                    count++;
                }
                else if (kind == 2)
                {
                    self->unkb94 = item;
                    count++;
                }

                if (count >= 3)
                {
                    goto found;
                }
            }

            item = item->unk08;
        }
    }

found:
    void* valueb90 = (void*)self->unkb90;

    if (valueb90 != 0)
    {
        func_004683D0(valueb90, 100.0f);
        self->unk5ac = (func_0010DA50() & 0x1F) + 30;
        self->unk56e = 0;
        self->unk56f = 0;
    }
}

struct Battle2A2190Object
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x14];
    s32 unk5c;
};

struct Battle2A2190Object2
{
    u8 unk00[0x52C];
    s32 unk52c;
    u8 unk530[0x66C];
    Battle2A2190Object* unkb9c;
};

/**
 * @brief Create the aura effect of an actor and keep the shape that touches others.
 * @param self Actor to set up.
 */
void create_actor_aura(Battle2A2190Object2* self)
{
    Battle2A2190Object* effect = (Battle2A2190Object*)operator new(112, 2094, D_3E1B48);

    if (effect != 0)
    {
        effect = (Battle2A2190Object*)func_003A4470((Battle3A9850Object*)effect, self);
    }

    if (effect != 0)
    {
        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 1, 2);

        if (slot >= 0)
        {
            effect->unk14 = 2;
            effect->unk18 = slot;
            self->unk52c = effect->unk5c + 0x110;
        }
    }

    self->unkb9c = effect;
}

struct Battle2A2220Object5
{
    u8 unk00[0x1F0];
    Battle2A2220Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x353];
    u8 unk55e;
    u8 unk55f[0x654];
    s32 unkbbc[1];
};

struct Battle2A2220Object
{
    u8 unk00[0x60];
    Battle2A2220Object2* unk60[12];
    float unk90;
};

class Battle2A2220Object2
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

    virtual void func_slot50(void* value0, float value1);
};

struct Battle2A2220Object3
{
    Battle2A2220Object4* unk00;
};

class Battle2A2220Object4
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

struct Battle2A2220Object7
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle2A2220Object6
{
    Battle2A2220Object7 unk00[2];
    u8 unk20[0xC];
};

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Feed the trails of an attack with the places of their two joints.
 * @param self Actor to update.
 */
void update_trails(Battle2A2220Object5* self)
{
    float channel_result;
    Battle2A2220Object6 points;
    float width;

    for (s32 j = 0; j < 4; j++)
    {
        Battle2A2220Object* motion = self->unk1f0[self->unk213];

        if (motion == 0)
        {
            width = 0.0f;
        }
        else
        {
            s32 channel = j + 4;
            channel_result = 0.0f;

            if (channel <= 0xF && channel >= 0)
            {
                Battle2A2220Object2* track = motion->unk60[j];

                if (track != 0)
                {
                    track->func_slot50(&channel_result, motion->unk90);
                }
            }

            width = channel_result;
        }

        s32 state2 = self->unk55e;

        if (self->unkbbc[j] != 0 && !(width < 0.0f) && (state2 == 5 || state2 == 10 || state2 == 0xD || state2 == 0xC))
        {
            for (s32 i = 0; i < 2; i++)
            {
                Battle2A2220Object3* joint_entry = (Battle2A2220Object3*)((s32)self + (i + 0xB + j * 2) * 4 + 0x214);
                LibTransform* joint = (LibTransform*)joint_entry->unk00;

                if (!joint->matrix_ready)
                {
                    joint->update_transform_matrix();
                }

                points.unk00[i].unk00 = joint->transform.m[0][3];
                points.unk00[i].unk04 = joint->transform.m[1][3];
                points.unk00[i].unk08 = joint->transform.m[2][3];
                points.unk00[i].unk0c = 1.0f;
            }

            set_ghost_trail_edge(self->unkbbc[j], &points, width);
        }
    }
}
#pragma pop

/**
 * @brief Turn an actor toward another one.
 * @param self Actor to turn.
 * @param target Actor to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void battle_actor_turn_to_actor(BattleActor* self, BattleActor* target, float ticks)
{
    FieldVec4A direction;
    FieldVec4A angles;

    if (target != 0 && (void*)target != (void*)self)
    {
        direction = target->position;
        direction.x = self->position.x - direction.x;
        direction.y = self->position.y - direction.y;
        direction.z = self->position.z - direction.z;
        func_004EA000(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&angles);

        if (ticks == 0.0f)
        {
            self->turn_ticks = 0.0f;
            self->rotation = self->turn_target_rotation;
            return;
        }

        self->turn_start_rotation = self->rotation;
        self->turn_ticks = ticks;
        self->turn_elapsed = 0.0f;
    }
}

/**
 * @brief Turn an actor to an angle.
 * @param self Actor to turn.
 * @param angle Angle to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void turn_actor_to_angle(BattleGiantBatActor* self, float angle, float ticks)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    func_004E6CF0(angle, &vector2);
    vector.y = 0.0f;
    FieldVec4A vector3;
    clear_vector((LibVector4*)&vector3);
    vector.x = vector2.w;
    vector.z = vector2.z;
    func_004E9850(&vector3, &vector, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&vector3);

    if (ticks == 0.0f)
    {
        self->turn_ticks = 0.0f;
        self->rotation = self->turn_target_rotation;
        return;
    }

    self->turn_start_rotation = self->rotation;
    self->turn_ticks = ticks;
    self->turn_elapsed = 0.0f;
}

/**
 * @brief Turn an actor to a direction.
 * @param self Actor to turn.
 * @param direction Direction to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void battle_actor_turn_to(BattleActor* self, void* direction, float ticks)
{
    FieldVec4A angles;
    clear_vector((LibVector4*)&angles);
    func_004E9850(&angles, direction, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&angles);

    if (ticks == 0.0f)
    {
        self->turn_ticks = 0.0f;
        self->rotation = self->turn_target_rotation;
        return;
    }

    self->turn_start_rotation = self->rotation;
    self->turn_ticks = ticks;
    self->turn_elapsed = 0.0f;
}

struct Battle2A2610Object4
{
    u8 unk00[0x5C];
    void* unk58;
    u8 unk60[4];
    float unk64;
    u8 unk68[0x28];
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0x140];
    Battle2A1180Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x30C];
    float unk520;
    u8 unk524[0xC];
    u8 unk530;
    u8 unk531[0x1];
    u8 unk532;
    u8 unk533;
    u8 unk534[0x11];
    u8 flag545;
    u8 unk546[0x1];
    u8 flag547;
    u8 unk548[0x19];
    u8 unk561;
    u8 unk562[0x5];
    u8 unk567;
    u8 unk568[0x1D];
    s8 unk585;
    u8 unk586[0x10A];
    float unk690;
    float unk694;
    u8 unk698[0x368];
    FieldVec4A unka00;
    u8 unka10[372];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Return whether the current motion of an actor sets its height.
 * @param self Actor to read.
 * @return Nonzero if it does.
 */
static inline s32 motion_sets_height(Battle2A2610Object4* self)
{
    Battle2A1180Object* motion = self->unk1f0[self->unk213];

    if (motion == 0)
    {
        return 0;
    }

    return motion->unk206;
}

/**
 * @brief Keep an actor on the ground, slow its knockback down and advance its turn.
 *
 * A landing plays a sound, raises dust and shakes the camera with the force of the fall.
 *
 * @param self Actor to update.
 */
void update_ground_contact(Battle2A2610Object4* self)
{
    float ground_y;
    float shake_strength;
    BattleStageHolder* stage_holder = g_battle->app->stage_holder;

    if (stage_holder != 0)
    {
        void* stage = (void*)(s32)stage_holder->stage;

        if (stage != 0)
        {
            if (battle_sample_ground_height((BattleStage*)stage, self->unk60, (Battle265660Object3*)&ground_y) == 1)
            {
                self->flag547 = 0;
                BattleState* state = g_battle;
                float ticks = state->frame_step;
                s32 step_count = ticks;
                s32 stopped = self->unk530;

                if (step_count <= 0)
                {
                    step_count = 1;
                }

                if (self->unk530 != 0 || (self->unk532 != 0 && !(self->unk64 <= ground_y)))
                {
                    bool has_landed = 0;

                    if (self->unk533 == 0)
                    {
                        self->unk64 = ground_y;
                    }

                    self->flag547 = 1;
                    float bounce_speed = -(0.1f * self->unka0.y);
                    self->unka0.y = bounce_speed;
                    float bounce_size = ee_abs(bounce_speed);

                    if (bounce_size < 0.6f * ticks)
                    {
                        self->unk530 = 1;
                    }

                    if (stopped == 0 && self->unka0.y <= -0.4f)
                    {
                        LibCharacterRecord* record = self->unkb84;
                        u8 kind = self->unk567;
                        s32 dust_kind = -1;
                        s32 weight_class = (character_knockback_resistance(record) - 0x1A) / 3;

                        if (weight_class < 0)
                        {
                            weight_class = 0;
                        }
                        else if (weight_class > 3)
                        {
                            weight_class = 3;
                        }

                        if (g_battle->status->phase >= 4)
                        {
                            s32 weight = self->unk585;

                            if (weight > 0)
                            {
                                shake_strength = 5.0f + weight * 4;
                                dust_kind = 2;
                            }
                            else
                            {
                                shake_strength = 0.0f;
                            }

                            if ((kind & 0xFF) == 2 || (kind & 0xFF) == 3)
                            {
                                if (record->stat_limit_type == 0)
                                {
                                    play_emitter_sound((ResidentSoundEmitter*)self->unk58, record->character_id + 0x109, 0x7F, 0);
                                }
                                else
                                {
                                    play_emitter_sound((ResidentSoundEmitter*)self->unk58, 0x112, 0x7F, 0);
                                }

                                dust_kind = 2;
                            }
                            else
                            {
                                float fall_speed = self->unka0.y;

                                if (fall_speed < -3.5f)
                                {
                                    dust_kind = 0;
                                    shake_strength += 2.0f + 7.5f * bounce_size;
                                }
                                else if (fall_speed < -1.0f)
                                {
                                    dust_kind = 2;
                                    shake_strength += 2.0f + 4.0f * bounce_size;
                                }
                            }

                            has_landed = 1;

                            if (g_battle->status->phase <= 8 && dust_kind != -1)
                            {
                                func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)self->unk60, dust_kind & 0xFF, self->unk520);
                            }

                            if (shake_strength > 0.0f)
                            {
                                if (shake_strength < 10.0f)
                                {
                                    play_emitter_sound((ResidentSoundEmitter*)self->unk58, weight_class * 3 + 0x15A, 0x7F, 0);
                                }
                                else
                                {
                                    play_emitter_sound((ResidentSoundEmitter*)self->unk58, weight_class * 3 + 0x159, 0x7F, 0);
                                }

                                if (shake_strength < 4.0f)
                                {
                                    shake_strength = 4.0f;
                                }
                                else if (!(shake_strength <= 45.0f))
                                {
                                    shake_strength = 45.0f;
                                }

                                FieldVec4A strength;
                                void* camera = g_battle->app->camera;
                                void* position = self->unk58;
                                FieldVec4A* shake = &strength;
                                strength.x = 4.0f;
                                strength.y = shake_strength;
                                strength.z = 4.0f;
                                strength.w = 1.0f;
                                start_battle_camera_shake_at(camera, shake, (Battle249560Object*)position, 16.0f, 0.7f);
                            }
                        }
                    }

                    if (self->unk530 != 0)
                    {
                        float ground_drag_rate = 1.0f;
                        self->unka0.y = 0.0f;

                        if (has_landed)
                        {
                            ground_drag_rate *= 4.5f;
                        }

                        s32 ground_step = 0;
                        float ground_drag = 2.28f * ground_drag_rate;

                        while (ground_step < step_count)
                        {
                            if (self->unka0.x > 0.0f)
                            {
                                self->unka0.x -= ground_drag;

                                if (self->unka0.x < 0.0f)
                                {
                                    self->unka0.x = 0.0f;
                                }
                            }
                            else
                            {
                                self->unka0.x += ground_drag;

                                if (self->unka0.x > 0.0f)
                                {
                                    self->unka0.x = 0.0f;
                                }
                            }

                            if (self->unka0.z > 0.0f)
                            {
                                self->unka0.z -= ground_drag;

                                if (self->unka0.z < 0.0f)
                                {
                                    self->unka0.z = 0.0f;
                                }
                            }
                            else
                            {
                                self->unka0.z += ground_drag;

                                if (self->unka0.z > 0.0f)
                                {
                                    self->unka0.z = 0.0f;
                                }
                            }

                            ground_step++;
                        }
                    }
                }
                else if (self->flag545 != 0 || self->unk533 != 0)
                {
                    float air_drag_rate = 1.0f;

                    if (self->unk533 != 0)
                    {
                        air_drag_rate *= 2.92f;
                    }

                    float air_drag = 0.78f * air_drag_rate;
                    float fall_acceleration = 0.1f * air_drag_rate;
                    s32 air_step = 0;

                    while (air_step < step_count)
                    {
                        if (self->unka0.x > 0.0f)
                        {
                            self->unka0.x -= air_drag;

                            if (self->unka0.x < 0.0f)
                            {
                                self->unka0.x = 0.0f;
                            }
                        }
                        else
                        {
                            self->unka0.x += air_drag;

                            if (self->unka0.x > 0.0f)
                            {
                                self->unka0.x = 0.0f;
                            }
                        }

                        if (self->unka0.z > 0.0f)
                        {
                            self->unka0.z -= air_drag;

                            if (self->unka0.z < 0.0f)
                            {
                                self->unka0.z = 0.0f;
                            }
                        }
                        else
                        {
                            self->unka0.z += air_drag;

                            if (self->unka0.z > 0.0f)
                            {
                                self->unka0.z = 0.0f;
                            }
                        }

                        if (!motion_sets_height(self) && self->unk533 == 0)
                        {
                            self->unka0.y -= fall_acceleration;
                        }

                        air_step++;
                    }
                }

                self->unka0.w = 1.0f;
            }
            else
            {
                clear_vector((LibVector4*)&self->unka0);
                self->unka0.w = 1.0f;
            }
        }
    }

    if (self->unk561 == 0)
    {
        self->unk64 += g_battle->app->levitation_height;
    }

    if (self->unk690 > 0.0f)
    {
        self->unk694 += frame_step(g_battle) * D_1B66BC;
        func_004E7DC0(&self->unk90, self->unka10, &self->unka00, self->unk694 / self->unk690);

        if (!(self->unk694 < self->unk690))
        {
            self->unk690 = 0.0f;
            self->unk90 = self->unka00;
        }
    }
}

