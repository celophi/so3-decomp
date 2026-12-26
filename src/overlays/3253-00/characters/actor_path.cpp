#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/characters/actor_path.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element.h"

struct Battle271330Object7
{
    float x;
    float y;
    float z;
    float radius;
};

struct Battle271330Object5
{
    u8 unk00[0x4];
    s8 unk04;
    u8 unk05[0x3];
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    void* unk18;
    s32 unk1c;
    s32 unk20;
};

struct Battle271330Object8
{
    FieldVec4A unk00;
};

struct Battle271330Object6
{
    FieldVec4A unk00;
};

struct Battle271330Object2
{
    u8 unk00[0x78];
    Battle271330Object3* unk78[1];
};

struct Battle271330Object3
{
    u8 unk00[0x294];
    u8 unk294[1];
};

struct Battle271330Object4
{
    u8 unk00[0x4];
    Battle271330Object10* unk04;
    u8 unk08[0x4];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
};

struct Battle271330Object10
{
    u8 unk00[0x8];
    u8 unk08;

    /** @brief Flags. */
    u8 get_flags() const
    {
        return unk08;
    }
};

/**
 * @brief Actor list of a battle.
 * @param battle Battle.
 * @return Actor list.
 */
static inline Battle271330Object2* get_manager(BattleState* battle)
{
    return (Battle271330Object2*)battle->app->characters;
}

/**
 * @brief Test whether a sphere can move along a line without a contact.
 * @param self Space the actor moves in.
 * @param start Start of the line.
 * @param end End of the line, with the radius.
 * @param contact Receives the center of what is in the way, or the point on the stage limit.
 * @return 0 if the way is free, 1 for an obstacle to walk around, 2 for the stage limit or a fixed obstacle.
 * TODO: My guess is that flag 0x10 of a shape marks a fixed obstacle.
 */
s32 test_path_segment(Battle271330Object5* self, Battle271330Object6* start, Battle271330Object7* end, Battle271330Object8* contact)
{
    bool hit;
    s32 i;
    Battle271330Object3* actor;
    Battle271330Object2* characters;
    float radius = end->radius;
    float x = end->x;

    if (x < self->unk08 - radius)
    {
        contact->unk00 = start->unk00;
        contact->unk00.x = self->unk08 + end->radius;
        return 2;
    }

    if (!(x <= self->unk0c + radius))
    {
        contact->unk00 = start->unk00;
        contact->unk00.x = self->unk0c - end->radius;
        return 2;
    }

    float z = end->z;

    if (z < self->unk10 - radius)
    {
        contact->unk00 = start->unk00;
        contact->unk00.y = self->unk10 + end->radius;
        return 2;
    }

    if (!(z <= self->unk14 + radius))
    {
        contact->unk00 = start->unk00;
        contact->unk00.y = self->unk14 - end->radius;
        return 2;
    }

    D_1B6230 = 0x12;
    g_ground_test_radius = radius;
    D_1B6234 = 0xFF;
    hit = func_0046F370(self->unk18, start, end);

    if (!hit)
    {
        D_1B6230 = 0xFF;
        D_1B6234 = 0xFF;
        characters = get_manager(g_battle);

        for (i = 0; i < 0xB; i++)
        {
            actor = characters->unk78[i];

            if (actor != 0 && !battle_actor_is_down((BattleActor*)actor) && (s32)actor != self->unk20 && func_0046F370(actor->unk294, start, end))
            {
                hit = true;
                break;
            }
        }
    }

    // TODO: this has no effect, but testing hit once more is what gives the right registers; I haven't found the original form.
    if (hit)
    {
        actor = 0;
    }

    g_ground_test_radius = 0.0f;

    if (hit)
    {
        self->unk04 = 0;
        Battle271330Object4* entry = (Battle271330Object4*)&D_51DEB0;
        self->unk1c = entry->unk0c;
        void* matrix = (void*)(entry->unk14 + 0x150);
        void* position = (void*)(self->unk1c + 0x10);
        vu0_transform_emission_point(matrix, position, contact);

        if (entry->unk04->get_flags() & 0x10)
        {
            return 2;
        }

        return 1;
    }

    return 0;
}

struct Battle2715C0Object2
{
    u8 unk00[0x18];
    void* unk18;
    u8 unk1c[0x4];
    s32 unk20;
};

struct Battle2715C0Object
{
    u8 unk00[0x294];
    u8 unk294[1];
};

/**
 * @brief Test whether a sphere touches another actor or the stage.
 * @param self Space the actor moves in.
 * @param sphere Center and radius.
 * @return Nonzero if it touches something.
 */
s32 test_path_point(Battle2715C0Object2* self, void* sphere)
{
    g_shape_test_mask = 0xFF;
    s32 index = 0;
    g_second_shape_test_mask = 0xFF;
    BattleCharacterManager* slots = g_battle->app->characters;

    do
    {
        void* actor = slots->actors[0];

        if (actor != 0 && !battle_actor_is_down((BattleActor*)actor) && (s32)actor != self->unk20 &&
            collision_hits_sphere(((Battle2715C0Object*)actor)->unk294, (LibVector4*)sphere, D_51DE70, 1.0f) != 0)
        {
            return 1;
        }

        index++;
        slots = (BattleCharacterManager*)((u8*)slots + 4);
    } while (index < 0xB);

    g_shape_test_mask = 0x12;
    g_second_shape_test_mask = 0xFF;
    return collision_hits_sphere(self->unk18, (LibVector4*)sphere, D_51DE70, 1.0f);
}

struct Battle2716B0Object2
{
    Battle2716B0Object6* unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    s32 unk24;
    float unk28;
    float unk2c;
    Battle2716B0Object* unk30;
    u8 unk34[0xC];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
};

struct Battle2716B0Object
{
    float unk00;
    float unk04;
    float unk08;
};

class Battle2716B0Object6
{
public:
    virtual s32 func_slot08(void* object0);

    virtual float func_slot0C();

    virtual s32 func_slot10(void* object0, void* object1, void* object2);
};

struct Battle2716B0Contact
{
    FieldVec4A unk00;
    FieldVec4A unk10;
};

/**
 * @brief Horizontal offset between two points.
 * @param offset Receives the offset.
 * @param from First point.
 * @param to Second point.
 */
static inline void flat_offset(FieldVec4A* offset, const FieldVec4A& from, const FieldVec4A& to)
{
    *offset = from;
    offset->x -= to.x;
    offset->y = 0.0f;
    offset->z -= to.z;
}

/**
 * @brief Take one step toward the destination and turn aside for obstacles.
 *
 * The result is 0 while it moves, 1 at the destination, 2 when it is stuck and 3 when the time is up.
 *
 * @param self Path of the actor.
 */
void step_path(Battle2716B0Object2* self)
{
    float speed = self->unk28;
    Battle2716B0Object* output = self->unk30;
    float climb = self->unk2c;
    FieldVec4A position;
    FieldVec4A push;
    Battle2716B0Contact wall;

    position = self->unk50;
    position.w = self->unk04;
    push.x = 0.0f;
    push.y = 0.0f;
    push.z = 0.0f;
    push.w = 0.0f;

    if (self->unk00->func_slot08(&position) != 0)
    {
        func_004713A0(&wall);

        float depth = vector_distance(&position, &wall.unk00) - self->unk04;

        if (depth > -3.0f && depth < 0.0f)
        {
            FieldVec4A away;

            away.x = wall.unk00.x - position.x;
            away.y = 0.0f;
            away.z = wall.unk00.z - position.z;
            func_004EA000(&away);
            push.x = 5.0f * (away.x * depth);
            push.y = 0.0f;
            push.z = 5.0f * (away.z * depth);
            self->unk50.x += push.x;
            self->unk50.z += push.z;
        }
    }

    position = self->unk60;

    if (self->unk00->func_slot08(&position) != 0)
    {
        self->unk24 = 2;

        return;
    }

    FieldVec4A travel;
    FieldVec4A size;

    vu0_load_bounds_vf1_vf2(&self->unk50, &self->unk60);
    vu0_sub_xyz_vf3_vf2_vf1_abs_xyz_vf4_vf3();

    float step = speed * g_frame_seconds;
    float rise = climb * g_frame_seconds;

    vu0_store_vf3_vf4(&travel, &size);

    FieldVec4A offset;

    flat_offset(&offset, self->unk40, self->unk50);

    float before = vector_length(&offset);

    flat_offset(&offset, self->unk50, self->unk60);

    float after = vector_length(&offset);

    if (after <= before)
    {
        self->unk24 = 1;

        return;
    }

    float remaining = vector_distance(&self->unk50, &self->unk60);
    float heading = atan2f(travel.z, travel.x);

    if (self->unk0c != 0.0f)
    {
        float change = self->unk08 - heading;

        if (!(change < 3.1415927f))
        {
            step -= 6.2831855f;
        }

        if (change <= -3.1415927f)
        {
            step += 6.2831855f;
        }

        self->unk0c += change;
        self->unk08 = heading;

        if (self->unk0c > 3.1415927f)
        {
            self->unk0c -= 6.2831855f;
        }

        if (self->unk0c <= -3.1415927f)
        {
            self->unk0c += 6.2831855f;
        }

        while (1)
        {
            float turn;

            if (self->unk0c > 0.0f)
            {
                turn = self->unk0c - self->unk10;

                if (turn <= 0.0f)
                {
                    self->unk0c = 0.0f;
                    self->unk14 = self->unk18;
                    break;
                }
            }
            else
            {
                turn = self->unk0c + self->unk10;

                if (!(turn < 0.0f))
                {
                    self->unk0c = 0.0f;
                    self->unk14 = self->unk18;
                    break;
                }
            }

            FieldVec4A probe;
            FieldVec4A direction;
            FieldVec4A contact;

            func_004E6BC0(&direction, self->unk08 + turn);

            float length = self->unk14 * step;

            length = remaining < length ? remaining : length;
            probe.x = self->unk50.x + direction.z * length;
            probe.y = self->unk50.y + rise;
            probe.z = self->unk50.z + direction.w * length;
            probe.w = self->unk04;

            if (self->unk00->func_slot10(&self->unk50, &probe, &contact) != 0)
            {
                break;
            }

            self->unk0c = turn;
        }
    }
    else
    {
        self->unk08 = heading;
    }

    self->unk20 += g_frame_seconds;

    if (self->unk20 > self->unk1c)
    {
        self->unk24 = 3;

        return;
    }

    self->unk00->func_slot0C();

    float first_turn = self->unk0c;
    bool started_blocked = false;
    float side = 0.0f;
    bool flipped = false;
    bool blocked = false;

    while (1)
    {
        FieldVec4A probe;
        FieldVec4A direction;
        FieldVec4A contact;

        func_004E6BC0(&direction, self->unk08 + self->unk0c);

        float length = self->unk14 * step;

        length = remaining < length ? remaining : length;
        probe.x = self->unk50.x + direction.z * length;
        probe.y = self->unk50.y + rise;
        probe.z = self->unk50.z + direction.w * length;
        probe.w = self->unk04;

        s32 contact_kind = self->unk00->func_slot10(&self->unk50, &probe, &contact);

        if (contact_kind == 0)
        {
            break;
        }

        if (contact_kind == 2)
        {
            blocked = true;

            if (side != 0.0f && !flipped && !started_blocked)
            {
                flipped = true;
                side *= -1.0f;
            }
        }

        if (side == 0.0f)
        {
            started_blocked = contact_kind == 2 ? true : false;
            remaining = vector_distance(&self->unk50, &contact);

            FieldVec4A reach;

            reach.x = contact.x - self->unk50.x;
            reach.y = contact.y - self->unk50.y;
            reach.z = contact.z - self->unk50.z;

            float angle = atan2f(reach.z, reach.x);

            if (angle < 0.0f)
            {
                angle += 6.2831855f;
            }

            float facing = self->unk08 + self->unk0c;

            if (facing < 0.0f)
            {
                facing += 6.2831855f;
            }

            facing -= angle;
            bool left = true;
            bool behind = false;

            if (facing < 0.0f && !(facing < -3.1415927f))
            {
                behind = true;
            }

            if (!behind && facing <= 3.1415927f)
            {
                left = false;
            }

            if (left)
            {
                side = -self->unk10;
            }
            else
            {
                side = self->unk10;
            }
        }

        self->unk0c += side;

        if (ee_abs(self->unk0c) > 3.4906585f)
        {
            if (self->unk14 <= 4.0f)
            {
                self->unk24 = 2;

                return;
            }

            self->unk14 -= 12.0f;
            self->unk14 = ee_max(self->unk14, 4.0f);
            self->unk0c = blocked ? 0.0f : first_turn;
            flipped = started_blocked = blocked = false;
            side = 0.0f;
        }
    }

    FieldVec4A direction;

    func_004E6BC0(&direction, self->unk08 + self->unk0c);

    float rate = 1.0f / g_frame_seconds;

    output->unk00 = direction.z * speed + push.x * rate;
    output->unk04 = climb;
    output->unk08 = direction.w * speed + push.z * rate;
    self->unk24 = 0;
}

/**
 * @brief Run the path step with its stack in the scratchpad.
 * @param self Path of the actor.
 */
void step_path_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    step_path((Battle2716B0Object2*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 94, D_3E15F8, 0);
}

struct Battle271FE0Object
{
    u8 unk00[0x24];
    s32 unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

/**
 * @brief Move an actor along its path for one frame.
 * @param self Path of the actor.
 * @param velocity Receives the velocity.
 * @param speed Speed over the ground per second.
 * @param climb_speed Vertical speed per second.
 * @return 0 while it moves, 1 at the destination, 2 when it is stuck, 3 when the time is up.
 */
s32 follow_path_points(Battle271FE0Object* self, void* velocity, float speed, float climb_speed)
{
    self->unk28 = speed;
    self->unk2c = climb_speed;
    self->unk30 = (s32)velocity;

    if (g_battle->unk2c_bits.bit3 == 0)
    {
        g_battle->unk2c_bits.bit3 = 1;
        step_path_on_scratchpad(self);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        step_path((Battle2716B0Object2*)self);
    }

    return self->unk24;
}

struct Battle272070Object
{
    u8 unk00[0x70];
    s32 unk70;
};

/**
 * @brief Destroy the space an actor moves in.
 * @param self Object to destroy, or null.
 * @param should_free Positive to free the object as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_actor_path(Battle272070Object* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk70 = (s32)D_15ACA8;

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Keep the actors on the stage while the battle runs.
 * @param self Object that watches over the actors.
 */
void update_actor_limits(BattleModelObject* self)
{
    if (g_battle->status->phase == 4)
    {
        keep_actors_on_stage(self->unk14);
    }
}

struct Battle272100Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0x4];
    s32 unk18;
};

/**
 * @brief Construct the object that keeps the actors on the stage.
 * @param self Object to construct.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_actor_limits(Battle272100Object* self)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ACC0;
    self->unk18 = 5;
    return self;
}

struct Battle272160Object
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle272160Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);
};

/**
 * @brief Move actors back that have left the stage or fallen through the ground.
 * @param self Character manager.
 */
void keep_actors_on_stage(Battle272160Object* self)
{
    float ground_height;
    FieldVec4A position;
    FieldVec4A no_velocity;
    BattleStageHolder* holder = g_battle->app->stage_holder;

    if (holder != 0 && !(g_battle->status->pause_flags & 0x3B))
    {
        BattleStage* stage = holder->stage;
        Battle272160Object* manager = self;

        if (stage != 0)
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                BattleActor* actor = manager->unk78[i];

                if (actor != 0 && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    position = actor->position;
                    float min_x = stage->unk1b4;

                    if (position.x <= min_x)
                    {
                        position.x = 10.0f + min_x;
                    }
                    else
                    {
                        float max_x = stage->unk1b8;

                        if (!(position.x < max_x))
                        {
                            position.x = max_x - 10.0f;
                        }
                    }

                    float min_z = stage->unk1bc;
                    float z = position.z;

                    if (z <= min_z)
                    {
                        position.z = 10.0f + min_z;
                    }
                    else
                    {
                        float max_z = stage->unk1c0;

                        if (!(z < max_z))
                        {
                            position.z = max_z - 10.0f;
                        }
                    }

                    actor->position = position;
                    ground_height = g_battle->ground_y;
                    float y = position.y;

                    if (!(y < 200.0f + g_battle->ground_max_y) || y <= -4200.0f)
                    {
                        ground_height = 0.0f;
                        battle_sample_ground_height((BattleStage*)(Battle265660Object2*)stage, &position, (Battle265660Object3*)&ground_height);
                        position.y = ground_height;
                        actor->position = position;
                        clear_vector((LibVector4*)&no_velocity);
                        no_velocity.w = 1.0f;
                        actor->velocity = no_velocity;
                    }

                    ((Battle272160Object3*)actor->sound_emitter)->func_slot20(&actor->position);
                }
            }
        }
    }
}
