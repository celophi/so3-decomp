#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"

class BattleActor;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
class BattlePlayerActor;
struct ObjAAAA0;
struct ObjAE500;
struct ObjAE810;

struct Battle2A8B40Object10;
class Battle2A8B40Object11;
struct Battle2A8B40Object3;
class Battle2A8B40Object4;
struct Battle2A8B40Object9;
class Battle2A91D0Object2;
class Battle2A9520Object2;
struct Battle2A9520Object3;
struct Battle2A9520Object4;
struct Battle2A9F80Object;
struct Battle2A9F80Object2;
struct Battle2AA4B0Object2;
struct Battle2AA4B0Object3;
struct Battle2AAB30Object;
struct Battle2AAB30Object3;
struct Battle2AB490Object2;
class Battle2AB980Object;
class Battle2ABCA0Object;
struct Battle2AC310ObjectItem;
struct Battle2AD5D0Object16;
struct Battle2AD5D0Object4;
struct Battle2AD5D0Object7;
struct Battle2AE610Object;
class Battle2AE610Object2;
struct Battle2AE7A0Object2;
class Battle2AE820Object2;
struct Battle37B590Object2;

extern ItemCreationAllocationRecord* D_1B6578;
extern u16 D_3DD11C[];
extern u32 D_3DD240[];
extern s8 D_3DD250[];
extern s8 D_3DD251[];
extern u8 D_3E1BB0[];
extern Battle26BD50Contact D_51DEB0;

u32 func_0010D570(s32 value0);

s32 func_0010DA50();

s32 func_0041E0D0(void* object0, s32 value1);

s32 func_0041E160(void* object0, s32 value1, s32 value2);

s32 func_0041E4B0(void* object0, s32 value1, s32 value2);

s32 func_0041E650(void* object0, s32 value1);

s32 func_0041E6E0(void* object0, s32 value1);

s32 func_0041E790(void* object0, void* object1, s32 value2);

s32 func_0041E960(void* object0, void* object1, s32 value2);

s32 func_0041EAD0(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_0041FCB0(void* object0, s32 value1);

s32 func_0041FD10(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_0041FEB0(void* object0, s32 value1, s32 value2);

void func_004904D0(s32 value0, s32 value1);

float func_004E7600(void* object0, void* object1);

struct Battle2A8B40Object
{
    u8 unk00[0xC];
    Battle2A8B40Object9* unk0c;
    Battle2A8B40Object10* unk10;
    u8 unk14[0x4];
    Battle2A8B40Object11* unk18;
};

struct Battle2A8B40Object2
{
    u8 kind : 4;
    u8 bit4 : 4;
};

struct Battle2A8B40Object10
{
    u8 unk00[0xC];
    Battle2A8B40Object2 unk0c;
    u8 unk0d[3];
    FieldVec4A unk10;
};

class Battle2A8B40Object11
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
};

struct Battle2A8B40Object9
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x14];
    float unk1c;
};

struct Battle2A8B40Object8
{
    FieldVec4A unk00;
};

struct Battle2A8B40Object6
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x48];
    Battle2A8B40Object4* unk58;
    u8 unk5c[0x40];
    FieldVec4A unka0;
    FieldVec4A unkb0;
    u8 unkc0[0x130];
    Battle2A8B40Object3* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x80];
    u8 unk294[0xC];
};

struct Battle2A8B40Object3
{
    u8 unk00[0x206];
    u8 unk206;
};

struct Battle2A8B40Object4Bits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle2A8B40Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(FieldVec4A* value0);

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
        Battle2A8B40Object4Bits20e unk20e_bits;
    };
};

struct Battle2A8B40Object7
{
    FieldVec4A unk00;
};

/**
 * @brief Count the actors that an actor touches at its place.
 * @param grid Character manager.
 * @param object Actor to test.
 * @param first_option Passed on.
 * @param second_option Passed on.
 * @return Number of touched actors, 0 if the place is free.
 */
static inline u8 is_free(void* grid, void* object, s32 first_option, s32 second_option)
{
    s32 hits = 0;
    return find_touching_actors(grid, object, &hits, first_option, second_option);
}

/**
 * @brief Multiply the first three components of a vector by those of another.
 * @param vector Vector to change.
 * @param factor Factors.
 */
static inline void multiply_vector(FieldVec4A* vector, const FieldVec4A& factor)
{
    vector->x *= factor.x;
    vector->y *= factor.y;
    vector->z *= factor.z;
}

/**
 * @brief Add an impulse to a velocity and take a share of the sum away.
 * @param out Receives the velocity.
 * @param impulse Push away from the obstacle.
 * @param previous Velocity before.
 * @param across Share for the ground directions.
 * @param down Share for the height.
 * @param falloff Factor for both shares.
 */
// TODO: only "- -speed" gives the order of the last add; I haven't worked out what the original wrote.
static inline void damp(FieldVec4A* out, const FieldVec4A& impulse, const FieldVec4A& previous, float across, float down, float falloff)
{
    out->x = across * falloff * (impulse.x + previous.x) - -(impulse.x + previous.x);
    out->y = down * falloff * (impulse.y + previous.y) - -(impulse.y + previous.y);
    out->z = across * falloff * (impulse.z + previous.z) - -(impulse.z + previous.z);
    out->w = 1.0f;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Bend the movement of a flying actor away from the ground it runs into.
 *
 * It tries four times. If the actor still touches something, its movement is cleared.
 *
 * @param self Actor that moves.
 * @param origin Position before the movement.
 * @param velocity Movement to change.
 * @return 1 if a free movement was found, otherwise 0.
 */
s32 push_out_of_contact(Battle2A8B40Object6* self, Battle2A8B40Object7* origin, Battle2A8B40Object8* velocity)
{
    FieldVec4A nearest;
    FieldVec4A delta;
    FieldVec4A corner;
    FieldVec4A position;
    FieldVec4A centre;
    FieldVec4A impulse;
    FieldVec4A previous;
    FieldVec4A place;
    bool failed = false;

    for (s32 attempt = 0; attempt < 4; attempt++)
    {
        func_004713A0(&nearest);
        Battle2A8B40Object* contact = (Battle2A8B40Object*)&D_51DEB0;
        Battle2A8B40Object2* surface = &contact->unk10->unk0c;
        bool grounded = false;

        if (contact->unk18->unk61 == 0)
        {
            contact->unk18->func_slot60();
        }

        contact->unk18->func_slot60();
        corner = contact->unk10->unk10;
        corner.w = 1.0f;
        vu0_dot_matrix_rows((void*)contact->unk18->func_slot64(), &corner, &position);

        if (surface->kind & 1)
        {
            delta = nearest;
            delta.x -= position.x;
            delta.y -= position.y;
            delta.z -= position.z;
            func_004EA000(&delta);
        }
        else
        {
            float half = 0.5f * contact->unk0c->unk04;
            centre = position;
            centre.y += half;

            if (nearest.y - (centre.y - half) < 2.0f)
            {
                grounded = true;
                nearest.x = position.x;
                nearest.z = position.z;
            }

            delta = nearest;
            delta.x -= centre.x;
            delta.y -= centre.y;
            delta.z -= centre.z;
            func_004EA000(&delta);
        }

        float size = contact->unk0c->unk1c;
        FieldVec4A extent;
        extent.x = size;
        extent.y = size;
        extent.z = size;
        extent.w = 1.0f;
        FieldVec4A scaled = extent;
        multiply_vector(&scaled, delta);
        impulse = scaled;
        float falloff = 1.0f - 0.05f * attempt;

        for (s32 step = 0; step < 1; step++)
        {
            previous = velocity->unk00;

            if (surface->kind & 1)
            {
                Battle2A8B40Object3* motion = self->unk1f0[self->unk213];

                if (motion == 0 ? false : motion->unk206)
                {
                    damp(&velocity->unk00, impulse, previous, -0.985f, -0.965f, falloff);
                }
                else
                {
                    damp(&velocity->unk00, impulse, previous, -0.9f, -0.94f, falloff);
                }
            }
            else if (grounded)
            {
                damp(&velocity->unk00, impulse, previous, -0.55f, -1.0f, falloff);
            }
            else
            {
                damp(&velocity->unk00, impulse, previous, -0.95f, -1.0f, falloff);
            }
        }

        Battle2A8B40Object4* body = self->unk58;
        place = origin->unk00;
        place.x += velocity->unk00.x;
        place.y += velocity->unk00.y;
        place.z += velocity->unk00.z;
        body->func_slot20(&place);
        body->func_slot60();
        body->unk20e_bits.bit0 = 1;
        body->unk20e_bits.bit1 = 0;
        ee_transpose_matrix(body->unk150, body->unk90);
        g_shape_test_mask = 0xFF;
        (*(s8*)&g_second_shape_test_mask) = 0x12;

        if (func_00472C80(self->unk294, g_battle->app->stage_holder->stage->ground))
        {
            if (attempt >= 3)
            {
                failed = true;
                break;
            }
        }
        else
        {
            if (is_free(self->unk10, self, 0, 0) == 0)
            {
                break;
            }

            if (attempt >= 3)
            {
                failed = true;
                break;
            }
        }
    }

    if (failed)
    {
        clear_vector((LibVector4*)&velocity->unk00);
        self->unka0 = velocity->unk00;
        clear_vector((LibVector4*)&self->unkb0);
        return 0;
    }

    return 1;
}
#pragma pop

struct Battle2A91D0Object4
{
    FieldVec4A unk00;
};

struct Battle2A91D0Object2Bits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle2A91D0Object2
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
        Battle2A91D0Object2Bits20e unk20e_bits;
    };
};

struct Battle2A91D0Object6
{
    FieldVec4A unk00;
};

struct Battle2A91D0Object7
{
    s32 unk00;
};

/**
 * @brief Look left and right of a blocked direction for one that is free.
 * @param self Actor that moves.
 * @param shape Ground shape of the actor.
 * @param obstacle Shape in the way.
 * @param position Position before the movement.
 * @param movement Blocked movement.
 * @param slide_out Receives the free movement.
 * @param hits Receives the actors that are touched.
 * @return 1 if a free direction was found, otherwise 0.
 */
s32 find_way_around(BattleActor* self, s32 shape, s32 obstacle, Battle2A91D0Object4* position, Battle2A8B40Object8* movement, Battle2A91D0Object6* slide_out,
                    Battle2A91D0Object7* hits)
{
    FieldVec4A slide;
    FieldVec4A direction;
    FieldVec4A place;
    s32 is_blocked;
    float test_angle;

    if (g_battle->app->stage_holder->stage == 0)
    {
        return 0;
    }

    float length = movement->unk00.z * movement->unk00.z + movement->unk00.x * movement->unk00.x;

    if (length == 0.0f)
    {
        return 0;
    }

    length = ee_sqrt(length);
    float angle = func_00133158(movement->unk00.z, movement->unk00.x);
    clear_vector((LibVector4*)&slide);
    float offset = 0.0f;
    slide.w = 1.0f;

    while (offset < 1.4835298f)
    {
        s32 side = 0;
        offset += 0.17453292f;

        while (side < 2)
        {
            if (side == 0)
            {
                test_angle = angle + offset;

                if (!(test_angle < 6.2831855f))
                {
                    test_angle -= 6.2831855f;
                }
            }
            else
            {
                test_angle = angle - offset;

                if (test_angle <= 0.0f)
                {
                    test_angle += 6.2831855f;
                }
            }

            func_004E6CF0(test_angle, &direction);
            slide.x = direction.z * length;
            slide.z = direction.w * length;
            place = position->unk00;
            place.x += slide.x;
            place.y += slide.y;
            place.z += slide.z;
            Battle2A91D0Object2* model = (Battle2A91D0Object2*)self->sound_emitter;
            model->func_slot20((s32)&place);
            model->func_slot60();
            model->unk20e_bits.bit0 = 1;
            model->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(model->unk150, model->unk90);
            is_blocked = func_00472C80((void*)shape, (void*)obstacle) & 0xFF;

            if (is_blocked == 0)
            {
                g_shape_test_mask = 0xFF;
                g_second_shape_test_mask = 0x12;
                is_blocked = func_00472C80((void*)shape, g_battle->app->stage_holder->stage->ground) & 0xFF;

                if (is_blocked == 0)
                {
                    slide_out->unk00 = slide;
                    break;
                }
            }

            side++;
        }

        if (is_blocked == 0)
        {
            break;
        }
    }

    if (is_blocked != 0)
    {
        return 0;
    }

    void* grid = self->owner;
    hits->unk00 = 0;

    if (find_touching_actors((Battle273070Object*)grid, self, hits, 0, 0) != 0)
    {
        return 0;
    }

    return 1;
}

struct Battle2A9520Object5
{
    u8 unk00[0x10];
    Battle2A9520Object3* unk10;
    u8 unk14[0x48];
    Battle2A9520Object2* unk58;
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
    u8 unkb0[0x1E4];
    u8 unk294[668];
    u8 unk530;
    s8 unk531;
    s8 unk532;
    u8 unk533[0x34];
    u8 unk55e;
    u8 unk55f[0x28];
    s16 unk588;
    u8 unk58a[0x63A];
    Battle2A9520Object4* unkbcc[52];
    u8 unkc9c_old[0x14];
    Battle2A8B40Object8* unkc9c;
    u8 unkca0[0x4];
    s32 unkca4;
    u8 unkca8[0x4];
    u8 unkcac;
};

struct Battle2A9520Object2Bits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle2A9520Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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
        Battle2A9520Object2Bits20e unk20e_bits;
    };
};

struct Battle2A9520Object3
{
    u8 unk00[0x130];
    s32 unk130;
};

struct Battle2A9520Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4F7];
    u8 unk55e;
};

void find_free_place(BattleActor* self, void* object, s8 value, s32 value2, s32 value3, s32 value4, float amount);

/**
 * @brief Subtract one vector from another.
 * @param first Vector to subtract from.
 * @param second Vector to subtract.
 * @return The difference.
 */
static inline FieldVec4A subtracted_vector(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A difference = first;
    difference.x -= second.x;
    difference.y -= second.y;
    difference.z -= second.z;
    return difference;
}

/**
 * @brief Add two vectors.
 * @param first First vector.
 * @param second Second vector.
 * @return The sum.
 */
static inline FieldVec4A added_vector(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A sum = first;
    sum.x += second.x;
    sum.y += second.y;
    sum.z += second.z;
    return sum;
}

/** @brief Return the lower x limit of the stage. */
static inline float min_x(const BattleStage* ground)
{
    return ground->unk1b4;
}

/** @brief Return the upper x limit of the stage. */
static inline float max_x(const BattleStage* ground)
{
    return ground->unk1b8;
}

/** @brief Return the lower z limit of the stage. */
static inline float min_z(const BattleStage* ground)
{
    return ground->unk1bc;
}

/** @brief Return the upper z limit of the stage. */
static inline float max_z(const BattleStage* ground)
{
    return ground->unk1c0;
}

/**
 * @brief Test the movement stored in an actor against the ground, the other actors and the limits of the stage.
 *
 * Unless it only tests, it also corrects the movement: the actor slides along, is pushed out, or pushes others away
 * when it is thrown.
 *
 * @param self Actor that moves.
 */
void test_movement_now(Battle2A9520Object5* self)
{
    Battle2A8B40Object8* motion;
    BattleStage* ground;
    FieldVec4A position;

    motion = self->unkc9c;
    u8 flags = self->unkcac;

    self->unkca4 = 0;

    if (g_battle->app->unk1f4 == 0)
    {
        return;
    }

    ground = g_battle->app->stage_holder->stage;

    if (ground == 0)
    {
        return;
    }

    position = self->unk60;
    Battle2A9520Object2* model = self->unk58;

    FieldVec4A moved = position;
    moved.x += motion->unk00.x;
    moved.y += motion->unk00.y;
    moved.z += motion->unk00.z;
    model->func_slot20(&moved);
    model->func_slot60();
    model->unk20e_bits.bit0 = 1;
    model->unk20e_bits.bit1 = 0;
    ee_transpose_matrix(model->unk150, model->unk90);

    g_shape_test_mask = 0xFF;
    g_second_shape_test_mask = 0xFF;
    Battle2A9520Object3* characters = self->unk10;
    self->unk588 = find_touching_actors(characters, self, self->unkbcc, 1, 0);
    s32 surface = characters->unk130;
    u8 is_touching;

    if (self->unk588 <= 0)
    {
        g_shape_test_mask = 0xFF;
        g_second_shape_test_mask = 0x12;
        is_touching = func_00472C80(self->unk294, ground->ground);
        surface = (s32)ground->ground;

        if ((flags & 1) && is_touching)
        {
            self->unkca4 = 2;
            goto finish;
        }
    }
    else
    {
        is_touching = 1;

        if (flags & 1)
        {
            self->unkca4 = 1;
            goto finish;
        }

        if (self->unk55e == 6 || self->unk55e == 7)
        {
            s32 count = self->unk588;

            for (s32 i = 0; i < count; i++)
            {
                Battle2A9520Object4* other = self->unkbcc[i];

                if (other->unk55e == 7 || other->unk55e == 0 || other->unk55e == 0xB)
                {
                    FieldVec4A push = subtracted_vector(other->unk60, added_vector(position, motion->unk00));
                    func_004EA000(&push);
                    float length = vector_length(&motion->unk00);

                    if (!(length < 4.5f))
                    {
                        if (!(length < 10.0f))
                        {
                            length = 10.0f;
                        }

                        push.x *= length;
                        push.z *= length;
                        push.w = 1.0f;
                        battle_actor_set_state((Battle2A0720Object4*)other, (s32)7);
                        knock_back_actor((Battle2928D0Object2*)other, (Battle2928D0Object3*)&push, 3, 1);
                    }
                }
            }
        }
    }

    self->unk531 = 0;

    {
        u8 blocked = 0;

        if (self->unk530 == 0)
        {
            if (is_touching)
            {
                if (push_out_of_contact((Battle2A8B40Object6*)self, (Battle2A8B40Object7*)&position, motion) != 0)
                {
                    self->unka0 = motion->unk00;
                    self->unk531 = 1;
                    goto finish;
                }

                self->unk531 = 1;
            }

            s32 one = 1;
            self->unk532 = one;

            if (!is_touching)
            {
                goto finish;
            }

            blocked = one & 0xFF;
        }

        if (is_touching)
        {
            FieldVec4A slide = motion->unk00;

            if (!blocked && find_way_around((BattleActor*)self, (s32)((void*)(s32)self->unk294), surface, (Battle2A91D0Object4*)&position, motion,
                                            (Battle2A91D0Object6*)&slide, (Battle2A91D0Object7*)self->unkbcc) != 0)
            {
                motion->unk00 = slide;
            }
            else
            {
                FieldVec4A pushed;
                find_free_place((BattleActor*)self, (void*)&pushed, (s32)0, (s32)0, (s32)((void*)motion), (s32)1, (float)10.0f);
                pushed.x -= position.x;
                pushed.y -= position.y;
                pushed.z -= position.z;
                pushed.w = 1.0f;
                motion->unk00 = pushed;
            }
        }
    }

finish:
    FieldVec4A result = added_vector(position, motion->unk00);

    if (result.x < min_x(ground) || !(result.x <= max_x(ground)) || result.z < min_z(ground) || !(result.z <= max_z(ground)))
    {
        self->unkca4 = 3;
    }

    Battle2A9520Object2* moved_model = self->unk58;
    moved_model->func_slot20(&position);
    moved_model->func_slot60();
}

/**
 * @brief Run the movement test with the stack in the scratchpad.
 * @param self Actor that moves.
 */
void test_movement_on_scratchpad(s32 self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    test_movement_now((Battle2A9520Object5*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 1420, D_3E1BA0, 9);
}

/**
 * @brief Test a movement of an actor against the ground and the other actors.
 * @param self Actor that moves.
 * @param movement Movement to test.
 * @param only_tests Nonzero to test only, 0 to also correct the movement.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return 0 if the way is free, 1 for an actor in the way, 2 for the ground.
 */
s32 test_movement(BattleActor* self, void* movement, s8 only_tests, s32 uses_scratchpad)
{
    u8 state;
    self->tested_movement = movement;
    self->only_tests_movement = only_tests;

    if (uses_scratchpad != 0 && (state = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        test_movement_on_scratchpad((s32)self);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        test_movement_now((Battle2A9520Object5*)self);
    }

    return self->contact_result;
}

struct Battle2A9B80Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Find a free place in reach of the target, or test the stored destination if there is no target.
 *
 * The places around the target are tried from the actor's side outward.
 *
 * @param self Actor that moves.
 */
void find_reachable_place_now(BattleActor* self)
{
    float ground_y;
    FieldVec4A direct_movement;
    FieldVec4A target_position;
    FieldVec4A place;
    FieldVec4A movement;
    Battle2A9B80Object3* place_out;
    float test_angle;
    place_out = self->reachable_output;
    self->is_reachable = 1;
    BattleActor* target = self->target;

    if (target == 0)
    {
        direct_movement = self->destination;
        direct_movement.x -= self->position.x;
        direct_movement.y -= self->position.y;
        direct_movement.z -= self->position.z;

        if (test_movement(self, &direct_movement, 1, 0) == 0)
        {
            place_out->unk00 = self->destination;
            return;
        }

        goto block_24;
    }

    float distance = self->max_reach + (self->radius + target->radius);
    target_position = target->position;

    if (self->is_flying != 0 && !(self->flight_height <= 0.0f))
    {
        BattleStageHolder* stage_holder = g_battle->app->stage_holder;

        if (stage_holder != 0)
        {
            void* stage = stage_holder->stage;

            if (stage != 0 && battle_sample_ground_height((BattleStage*)(Battle265660Object2*)stage, &target_position, (Battle265660Object3*)&ground_y))
            {
                target_position.y = ground_y - self->flight_height;
            }
        }
    }

    float offset = 0.0f;
    float angle = atan2f(self->position.z - target_position.z, self->position.x - target_position.x);

    while (1)
    {
        float left_angle = angle + offset;
        float right_angle = angle - offset;

        for (s32 i = 0; i < 2; i++)
        {
            if (i == 0)
            {
                test_angle = left_angle;

                if (!(left_angle < 6.2831855f))
                {
                    test_angle -= 6.2831855f;
                }

                if (offset == 0.0f)
                {
                    i = 2;
                }
            }
            else
            {
                test_angle = right_angle;

                if (right_angle <= 0.0f)
                {
                    test_angle += 6.2831855f;
                }
            }

            func_004E6CF0(test_angle, &place);
            movement.x = target_position.x + place.z * distance;
            movement.y = target_position.y;
            movement.z = target_position.z + place.w * distance;
            movement.w = 1.0f;
            place = movement;
            movement.x -= self->position.x;
            movement.y -= self->position.y;
            movement.z -= self->position.z;

            if (test_movement(self, &movement, 1, 0) == 0)
            {
                place_out->unk00 = place;
                return;
            }
        }

        offset += 0.5235988f;

        if (!(offset < 3.1415927f))
        {
        block_24:
            self->is_reachable = 0;
            return;
        }
    }
}

/**
 * @brief Run the search for a reachable place with the stack in the scratchpad.
 * @param self Actor that moves.
 */
void find_reachable_place_on_scratchpad(s32 self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    find_reachable_place_now((BattleActor*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 1299, D_3E1BA0, 8);
}

/**
 * @brief Find a place an actor can reach near its target.
 * @param self Actor that moves.
 * @param position Output place.
 * @param use_scratchpad Nonzero to run on the scratchpad.
 * @return Nonzero if one was found.
 */
u8 find_reachable_place(BattleActor* self, void* position, s32 use_scratchpad)
{
    u8 state;
    self->reachable_output = (Battle2A9B80Object3*)position;

    if (use_scratchpad != 0 && (state = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        find_reachable_place_on_scratchpad((s32)self);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        find_reachable_place_now(self);
    }

    return self->is_reachable;
}

struct Battle2A9F80Object3
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x4F2];
    u8 unk559;
    u8 unk55a[0x14D];
    float unk6a8;
    u8 unk6ac[0x5F4];
    Battle2A9F80Object* unkc94;
    u8 unkc98[0x8];
    Battle2A9F80Object2* unkca0;
    u8 unkca4[0x4];
    float unkca8;
    u8 unkcac[0x2];
    u8 unkcae;
    u8 unkcaf[0x1];
    s32 unkcb0;
    u8 unkcb4[0x25C];
    u8 unkf14;
};

struct Battle2A9F80Object
{
    FieldVec4A unk00;
};

struct Battle2A9F80Object2
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle2A9F80Object4
{
    u8 unk00[0x30];
};

/**
 * @brief Add a vector to another.
 * @param vector Vector to change.
 * @param other Vector to add.
 */
static inline void add_vector(FieldVec4A* vector, const FieldVec4A* other)
{
    vector->x += other->x;
    vector->y += other->y;
    vector->z += other->z;
}

/**
 * @brief Find a free place around the stored center, ring by ring, with eight places on each ring.
 *
 * In mode 2 the place must also keep away from other actors. The limits of the stage are never left.
 *
 * @param self Actor to place.
 */
void find_free_place_now(Battle2A9F80Object3* self)
{
    FieldVec4A offset;
    Battle2A9F80Object4 nearby;
    FieldVec4A position;
    float height;
    Battle2A9F80Object* place_out = self->unkc94;
    u8 on_ground = self->unkcae;
    s32 mode;
    Battle2A9F80Object2* center = self->unkca0;
    float radius = self->unkca8;
    mode = self->unkcb0;
    clear_vector((LibVector4*)&offset);
    offset.w = 1.0f;
    bool stay;

    if (test_movement((BattleActor*)self, center, 1, 0) == 0)
    {
        stay = true;
    }
    else
    {
        stay = false;
    }

    void* characters = (void*)self->unk10;

    if (stay && mode == 2)
    {
        if (find_actors_nearby((Battle272D30Object*)characters, (BattleActor*)self, (Battle272D30Object2*)&nearby, 0, 2.8f) > 0)
        {
            stay = false;
        }
        else
        {
            stay = true;
        }
    }

    if (stay)
    {
        place_out->unk00 = self->unk60;
        return;
    }

    BattleStage* ground = g_battle->app->stage_holder->stage;
    float max_x = ground->unk1b4;
    float min_x = ground->unk1b8;
    float max_z = ground->unk1bc;
    float min_z = ground->unk1c0;
    u8 keep_height = 0;
    s32 one = 1;

    if (mode == 1 && self->unk559 == 1 && self->unkf14 != 0)
    {
        keep_height = one & 0xFF;
    }

    for (s32 ring = 0;; ring++)
    {
        if (ring == 5 || ring == 10)
        {
            radius += 30.0f;
        }

        float distance = radius * ring;
        distance += distance * (0.3f + ee_abs(0.19999999f) * resident_random_fraction());

        for (s32 i = 0; i < 8; i++)
        {
            offset.x = center->unk00 + distance * D_3DD250[i * 2];
            offset.y = center->unk04;
            offset.z = center->unk08 + distance * D_3DD251[i * 2];
            position = self->unk60;
            add_vector(&position, &offset);

            if (position.x > max_x && position.x < min_x && position.z > max_z && position.z < min_z)
            {
                if (!keep_height)
                {
                    battle_sample_ground_height(ground, &position, (Battle265660Object3*)&height);

                    if (mode == 1 && self->unk6a8 > 0.0f)
                    {
                        height -= self->unk6a8;
                    }

                    if (on_ground || position.y > height)
                    {
                        float difference = height - position.y;
                        position.y = height;
                        offset.y = difference;
                    }
                }

                if (test_movement((BattleActor*)self, &offset, 1, 0) == 0)
                {
                    stay = true;
                }
                else
                {
                    stay = false;
                }

                if (stay && mode == 2)
                {
                    FieldVec4A previous = self->unk60;
                    self->unk60 = position;

                    if (find_actors_nearby((Battle272D30Object*)characters, (BattleActor*)self, (Battle272D30Object2*)&nearby, 0, 2.8f) > 0)
                    {
                        stay = false;
                    }
                    else
                    {
                        stay = true;
                    }

                    self->unk60 = previous;
                }

                if (stay)
                {
                    place_out->unk00 = position;
                    return;
                }
            }
        }
    }
}

/**
 * @brief Run the search for a free place with the stack in the scratchpad.
 * @param self Actor to place.
 */
void find_free_place_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    find_free_place_now((Battle2A9F80Object3*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 1130, D_3E1BA0, 7);
}

/**
 * @brief Find a free place for an actor around a center.
 * @param self Actor to place.
 * @param position Output place.
 * @param on_ground Nonzero to put it on the ground.
 * @param mode 2 to also keep away from the other actors.
 * @param center Offset of the center, or 0.
 * @param use_scratchpad Nonzero to run on the scratchpad.
 * @param radius Distance between the tested rings.
 */
void find_free_place(BattleActor* self, void* position, s8 on_ground, s32 mode, s32 center, s32 use_scratchpad, float radius)
{
    FieldVec4A vector;
    self->place_output = position;
    self->places_on_ground = on_ground;
    self->place_mode = mode;
    self->place_radius = radius;

    if (center == 0)
    {
        clear_vector((LibVector4*)&vector);
        vector.w = 1.0f;
        self->place_center = &vector;
    }
    else
    {
        self->place_center = (void*)center;
    }

    if (use_scratchpad != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            find_free_place_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }
    }

    find_free_place_now((Battle2A9F80Object3*)self);
}
