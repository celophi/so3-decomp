#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleActor;

class BattleEnemyActor;

struct Battle272360Object;
struct Battle272360Object2;
struct Battle272360Object3;
struct Battle272360Object5;
struct Battle272360Object7;
struct Battle272690Object;
struct Battle272690Object2;
struct Battle272690Object3;
struct Battle272690Object4;
struct Battle272690Object5;
struct Battle272690Object9;
struct Battle272AD0Object;
struct Battle272AD0Object2;
struct Battle272D30Object3;
struct Battle272EA0Object;
struct Battle272EA0Object2;
struct Battle272EA0Object3;
class Battle273450Object5;

extern u8 D_157550[];

s32 func_004D9140(void* object0);

struct Battle272360Object6
{
    u8 unk00[0xFC];
    Battle272360Object* unkfc;
    Battle272360Object3* unk100;
    u8 unk104[0x8];
    s32 unk10c;
    u8 unk110[0x8];
    s32 unk118;
    Battle272360Object5* unk11c;
    Battle272360Object2* unk120;
    u8 unk124[0x4];
    u8 unk128;
    u8 unk129[0x1];
    u8 unk12a;
    u8 unk12b;
    u8 unk12c[0x4];
    s32 unk130;
};

struct Battle272360Object
{
    u8 unk00[0x290];
    Battle272360Object2* unk290;
    u8 unk294[0x290];
    u8 unk524;
};

struct Battle272360Object2
{
    Battle272360Object7* unk00;
};

struct Battle272360Object3
{
    u8 unk00[0x60];
    u8 unk60[560];
    s32 unk290;
    u8 unk294[652];
    float unk520;
    u8 unk524;
    u8 unk525[0x7];
    s32 unk52c;
    u8 unk530[0x170];
    float unk698;
    u8 unk69c[0x20];
    float unk6bc;
    u8 unk6c0[0x4BC];
    LibCharacterRecord* unkb84;
};

struct Battle272360Object4
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle272360Object5
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle272360Object7
{
    u8 unk00[0x4C];
    float unk4c;
};

/**
 * @brief Test the attack shape of the current request against one actor.
 * @param manager Character manager with the request.
 */
void test_attack_on_actor(s32 manager)
{
    float bottom;
    float top;
    float radius;
    Battle272360Object6* self = (Battle272360Object6*)manager;
    Battle272360Object* attacker = self->unkfc;
    Battle272360Object2* shape = self->unk120;
    Battle272360Object3* actor = self->unk100;
    u8 kind = self->unk128;
    s32 finds_points = self->unk12a;
    void* contact_points = (void*)self->unk118;
    Battle272360Object5* center = self->unk11c;
    s32 uses_ground_shape = self->unk12b;
    self->unk130 = 0;
    self->unk10c = 0;

    if (attacker != 0)
    {
        if (!(attacker->unk524 & 4))
        {
            return;
        }

        shape = attacker->unk290;
    }

    if (shape == 0)
    {
        return;
    }

    if (finds_points != 0 && contact_points == 0)
    {
        return;
    }

    if (center != 0)
    {
        float height = center->unk04;
        radius = shape->unk00->unk4c;
        top = height + radius;
        bottom = height - radius;
    }

    if (actor == 0 || (character_flags(actor->unkb84) & 1) || (void*)attacker == (void*)actor || !(actor->unk524 & 8))
    {
        return;
    }

    if (center != 0)
    {
        Battle272360Object4* actor_position = (Battle272360Object4*)actor->unk60;
        float dz = actor_position->unk08 - center->unk08;
        float dx = actor_position->unk00 - center->unk00;
        float range = radius + 1.3f * actor->unk520;

        if (!(dx * dx + dz * dz <= range * range))
        {
            return;
        }

        if (!(actor_position->unk04 - actor->unk698 <= top) || actor_position->unk04 < bottom)
        {
            return;
        }
    }

    g_shape_test_mask = kind;
    g_second_shape_test_mask = 1;

    void* actor_shape;

    if (is_aura_active(actor))
    {
        actor_shape = (void*)actor->unk52c;
    }
    else if (uses_ground_shape == 0)
    {
        actor_shape = (void*)actor->unk290;
    }
    else
    {
        actor_shape = actor->unk294;
    }

    if (actor_shape != 0 && collisions_touch(shape, actor_shape))
    {
        s32 contact_count;

        if (finds_points != 0)
        {
            contact_count = func_004713A0(contact_points);
        }
        else
        {
            contact_count = 1;
        }

        self->unk130 = (s32)actor_shape;
        self->unk10c = contact_count;
    }
}

/**
 * @brief Run the test of one actor with its stack in the scratchpad.
 * @param manager Character manager with the request.
 */
void test_attack_on_actor_on_scratchpad(s32 manager)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    test_attack_on_actor(manager);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 719, D_3E1608, 6);
}

struct Battle2725E0Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    s32 unk100;
    u8 unk104[0x8];
    s32 unk10c;
    u8 unk110[0x8];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0x4];
    s8 unk128;
    u8 unk129[0x1];
    s8 unk12a;
    u8 unk12b;
};

/**
 * @brief Test whether an attack shape touches a certain actor.
 * @param manager Character manager.
 * @param attacker Actor that attacks, or null.
 * @param shape Attack shape, or null for the body of the attacker.
 * @param actor Actor to test.
 * @param shape_mask Parts of the shape that count.
 * @param finds_points Nonzero to also compute the places of the contact.
 * @param contact_points Receives the places.
 * @param center Center for a quick distance test, or null.
 * @param uses_ground_shape Nonzero to test the ground shape of the actor instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of contact points, 1 for a contact without points, or 0.
 */
s32 get_attack_contacts(Battle2725E0Object* manager, s32 attacker, s32 shape, s32 actor, s8 shape_mask, s8 finds_points, s32 contact_points, s32 center,
                        u8 uses_ground_shape, u8 uses_scratchpad)
{
    u8 flags;
    manager->unkfc = attacker;
    manager->unk120 = shape;
    manager->unk100 = actor;
    manager->unk128 = shape_mask;
    manager->unk12a = finds_points;
    manager->unk118 = contact_points;
    manager->unk11c = center;
    manager->unk12b = uses_ground_shape;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        test_attack_on_actor_on_scratchpad((s32)manager);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        test_attack_on_actor((s32)manager);
    }

    return manager->unk10c;
}

struct Battle272690Object8
{
    u8 unk00[0x78];
    Battle272360Object3* unk78[33];
    Battle272690Object* unkfc;
    u8 unk100[0x4];
    Battle272690Object3* unk104;
    u8 unk108[0x4];
    s32 unk10c;
    u8 unk110[0x8];
    s32 unk118;
    Battle272690Object5* unk11c;
    Battle272690Object2* unk120;
    Battle272690Object4* unk124;
    u8 unk128;
    u8 unk129;
    bool unk12a;
    bool unk12b;
    u8 unk12c[0x4];
    s32 unk130;
};

struct Battle272690Object
{
    u8 unk00[0x290];
    Battle272690Object2* unk290;
    u8 unk294[0x290];
    u8 unk524;
};

struct Battle272690Object2
{
    Battle272690Object9* unk00;
};

struct Battle272690Object3
{
    Battle272360Object3* unk00;
};

struct Battle272690Object4
{
    s32 unk00;
};

struct Battle272690Object5
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle272690Object9
{
    u8 unk00[0x4C];
    float unk4c;
};

/**
 * @brief List the actors that the attack shape of the current request touches.
 * @param self Character manager with the request.
 */
void collect_attack_targets(Battle272690Object8* self)
{
    float bottom, top, radius;
    Battle272690Object* owner = self->unkfc;
    Battle272690Object2* shape;
    bool finds_points;
    bool uses_ground_shape;
    shape = self->unk120;
    Battle272690Object3* results = self->unk104;
    u8 kind = self->unk128;
    u8 side = self->unk129;
    finds_points = self->unk12a;
    u8* contact_points = (u8*)self->unk118;
    Battle272690Object4* contact_counts = self->unk124;
    Battle272690Object5* center = self->unk11c;
    uses_ground_shape = self->unk12b;
    self->unk130 = 0;
    self->unk10c = 0;

    if (owner != 0)
    {
        if (!(owner->unk524 & 4))
        {
            return;
        }

        shape = owner->unk290;
    }

    if (shape == 0)
    {
        return;
    }

    if (finds_points && (contact_counts == 0 || contact_points == 0))
    {
        return;
    }

    s32 count = 0;

    if (center != 0)
    {
        float height = center->unk04;
        radius = shape->unk00->unk4c;
        top = height + radius;
        bottom = height - radius;
    }

    g_shape_test_mask = kind;
    g_second_shape_test_mask = 1;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle272360Object3* actor = self->unk78[i];

        if (actor == 0 || (character_flags(actor->unkb84) & 1))
        {
            continue;
        }

        if (side != 0 && side != ((BattleActor*)actor)->is_enemy + 1)
        {
            continue;
        }

        if ((void*)actor == (void*)owner)
        {
            continue;
        }

        if (!(actor->unk524 & 8))
        {
            continue;
        }

        if (center != 0)
        {
            Battle272360Object4* actor_position = (Battle272360Object4*)actor->unk60;
            float dz = actor_position->unk08 - center->unk08;
            float dx = actor_position->unk00 - center->unk00;
            float range = radius + 1.3f * actor->unk520;

            if (!(dx * dx + dz * dz <= range * range))
            {
                continue;
            }

            if (!(actor_position->unk04 - actor->unk698 <= top) || actor_position->unk04 < bottom)
            {
                continue;
            }
        }

        void* actor_shape;

        if (is_aura_active(actor))
        {
            actor_shape = (void*)actor->unk52c;
        }
        else if (!uses_ground_shape)
        {
            actor_shape = (void*)actor->unk290;
        }
        else
        {
            actor_shape = actor->unk294;
        }

        if (actor_shape != 0 && func_00472C80(shape, actor_shape))
        {
            if (finds_points)
            {
                contact_counts->unk00 = func_004713A0(contact_points);
                contact_points += 0x20;
                contact_counts++;
                self->unk130 = (s32)actor_shape;
            }

            results->unk00 = actor;
            results++;
            count++;
        }
    }

    self->unk10c = count;
}

/**
 * @brief Run the search for attack targets with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void collect_attack_targets_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    collect_attack_targets((Battle272690Object8*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 560, D_3E1608, 5);
}

struct Battle272A10Object
{
    u8 unk00[0xFC];
    void* unkfc;
    u8 unk100[0x4];
    void* unk104;
    u8 unk108[0x4];
    s32 unk10c;
    u8 unk110[0x8];
    void* unk118;
    s32 unk11c;
    s32 unk120;
    void* unk124;
    s8 unk128;
    s8 unk129;
    s8 unk12a;
    u8 unk12b;
};

/**
 * @brief Find the actors that an attack shape touches.
 * @param manager Actor manager.
 * @param attacker Actor that attacks, or null.
 * @param shape Attack shape, or null for the body of the attacker.
 * @param targets Receives the actors.
 * @param shape_mask Parts of the shape that count.
 * @param side 0 for any side, or the side plus one.
 * @param finds_points Nonzero to also compute the places of the hits.
 * @param contact_points Receives up to two places for each actor.
 * @param contact_counts Receives the number of places for each actor.
 * @param center Center for a quick distance test, or null.
 * @param uses_ground_shape Nonzero to test the ground shape of the actors instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of actors found.
 */
s32 find_attack_targets(Battle272A10Object* manager, void* attacker, void* shape, void* targets, s32 shape_mask, s32 side, s32 finds_points,
                        void* contact_points, void* contact_counts, void* center, u8 uses_ground_shape, u8 uses_scratchpad)
{
    u8 flags;
    manager->unkfc = attacker;
    manager->unk120 = (s32)shape;
    manager->unk104 = targets;
    manager->unk128 = shape_mask;
    manager->unk129 = side;
    manager->unk12a = finds_points;
    manager->unk118 = contact_points;
    manager->unk124 = contact_counts;
    manager->unk11c = (s32)center;
    manager->unk12b = uses_ground_shape;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        collect_attack_targets_on_scratchpad(manager);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        collect_attack_targets((Battle272690Object8*)manager);
    }

    return manager->unk10c;
}

struct Battle272AD0Object3
{
    u8 unk00[0x78];
    Battle272AD0Object2* unk78[33];
    s32 unkfc;
    u8 unk100[0x4];
    Battle272AD0Object* unk104;
    u8 unk108[0x8];
    s32 unk110;
    s32 unk114;
    s32 unk118;
    u8 unk11c[0xF];
    u8 unk12b;
    s8 unk12c;
    u8 unk12d[0x3];
    s32 unk130;
};

struct Battle272AD0Object
{
    Battle272AD0Object2* unk00;
};

struct Battle272AD0Object2
{
    u8 unk00[0x290];
    s32 unk290;
    u8 unk294[656];
    u8 unk524;
    u8 unk525[0x65F];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Search for the first actor that the line of the current request touches.
 * @param self Character manager with the request.
 */
void search_actor_on_segment(Battle272AD0Object3* self)
{
    BattleActor* source = (BattleActor*)self->unkfc;
    void* start = (void*)self->unk114;
    void* end = (void*)self->unk118;
    Battle272AD0Object* result = self->unk104;
    u8 uses_ground_shape = self->unk12b;
    s32 side = self->unk110;
    self->unk130 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle272AD0Object2* actor = self->unk78[i];

        if (actor != 0 && (void*)actor != source && actor->unk524 & 1)
        {
            if (!(character_flags(actor->unkb84) & 1) && (side < 0 || side == source->is_enemy))
            {
                void* actor_shape = uses_ground_shape ? (void*)actor->unk294 : (void*)actor->unk290;

                if (actor_shape != 0 && collision_hits_segment(actor_shape, start, end))
                {
                    result->unk00 = actor;
                    self->unk12c = 1;
                    self->unk130 = (s32)actor_shape;
                    return;
                }
            }
        }
    }

    self->unk12c = 0;
}

/**
 * @brief Run the search along a line with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void search_actor_on_segment_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    search_actor_on_segment((Battle272AD0Object3*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 465, D_3E1608, 4);
}

struct Battle272C90Object
{
    u8 unk00[0xFC];
    void* unkfc;
    u8 unk100[0x4];
    void* unk104;
    u8 unk108[0x8];
    s32 unk110;
    void* unk114;
    void* unk118;
    u8 unk11c[0xF];
    s8 unk12b;
    u8 unk12c;
};

/**
 * @brief Find an actor that a line touches.
 * @param manager Actor manager.
 * @param source Actor to leave out, or null.
 * @param start Start of the line.
 * @param end End of the line.
 * @param result Receives the actor.
 * @param uses_ground_shape Nonzero to test the ground shape of the actors instead of the body.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @param side Side to test.
 * @return Nonzero if one was found.
 */
u8 find_actor_on_segment(Battle272C90Object* manager, void* source, void* start, void* end, void* result, s8 uses_ground_shape, s32 uses_scratchpad, s32 side)
{
    u8 flags;
    manager->unkfc = source;
    manager->unk114 = start;
    manager->unk118 = end;
    manager->unk104 = result;
    manager->unk12b = uses_ground_shape;
    manager->unk110 = side;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        search_actor_on_segment_on_scratchpad(manager);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        search_actor_on_segment((Battle272AD0Object3*)manager);
    }

    return manager->unk12c;
}

struct Battle272D30Object
{
    u8 unk00[0x78];
    Battle272D30Object3* unk78[11];
    u8 unka4[0x68];
    s32 unk10c;
    u8 unk110[0x20];
    s32 unk130;
};

struct Battle272D30Object2
{
    Battle272D30Object3* unk00;
};

struct Battle272D30Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x17C];
    float unk698;
    u8 unk69c[0x4E0];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Find the actors that stand close to another one.
 * @param manager Character manager.
 * @param actor Actor in the middle.
 * @param results Receives the actors.
 * @param finds_all 0 to stop at the first one.
 * @param radius_rate Factor for the radius of every actor.
 * @return Number of actors found.
 */
s32 find_actors_nearby(Battle272D30Object* manager, BattleActor* actor, Battle272D30Object2* results, s32 finds_all, float radius_rate)
{
    manager->unk130 = 0;

    if (actor == 0 || (character_flags(actor->record) & 1))
    {
        manager->unk10c = 0;
        return 0;
    }

    FieldVec4A position = actor->position;
    float bottom, height, radius;
    s32 count = 0;
    height = position.y;
    bottom = height - actor->height;
    radius = radius_rate * actor->radius;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle272D30Object3* other = manager->unk78[i];

        if (other == 0 || (void*)other == (void*)actor || (character_flags(other->unkb84) & 1))
        {
            continue;
        }

        FieldVec4A other_position = other->unk60;
        float y = other_position.y;
        float low = y - other->unk698;
        float dz = other_position.z - position.z;
        float dx = other_position.x - position.x;
        float range = radius + radius_rate * other->unk520;

        if (dx * dx + dz * dz <= range * range && low <= height && !(y < bottom))
        {
            results->unk00 = other;
            count++;

            if (finds_all == 0)
            {
                break;
            }

            results++;
        }
    }

    return count;
}

struct Battle272EA0Object4
{
    u8 unk00[0x78];
    Battle272EA0Object3* unk78[33];
    Battle272EA0Object* unkfc;
    u8 unk100[0x4];
    Battle272EA0Object2* unk104;
    s32 unk108;
    s32 unk10c;
    u8 unk110[0x20];
    s32 unk130;
};

struct Battle272EA0Object
{
    u8 unk00[0x294];
    u8 unk294[2288];
    LibCharacterRecord* unkb84;
};

struct Battle272EA0Object2
{
    Battle272EA0Object3* unk00;
};

struct Battle272EA0Object3
{
    u8 unk00[0x294];
    u8 unk294[656];
    u8 unk524;
    u8 unk525[0x65F];
    LibCharacterRecord* unkb84;
};

/**
 * @brief List the actors whose ground shape touches that of the current actor.
 * @param self Character manager with the request.
 */
void collect_touching_actors(Battle272EA0Object4* self)
{
    Battle272EA0Object* actor = self->unkfc;
    Battle272EA0Object2* results = self->unk104;
    s32 finds_all = self->unk108;
    self->unk130 = 0;

    if (actor == 0 || character_flags(actor->unkb84) & 1)
    {
        self->unk10c = 0;
        return;
    }

    void* shape = actor->unk294;

    if (shape == 0)
    {
        self->unk10c = 0;
        return;
    }

    s32 count = 0;

    for (s32 i = 0; i < 11; i++)
    {
        Battle272EA0Object3* other = self->unk78[i];

        if (other != 0 && (void*)other != (void*)actor && other->unk524 & 1 && !(character_flags(other->unkb84) & 1) && collisions_touch(shape, other->unk294))
        {
            results->unk00 = other;
            self->unk130 = (s32)other->unk294;
            count++;

            if (finds_all == 0)
            {
                break;
            }

            results++;
        }
    }

    self->unk10c = count;
}

/**
 * @brief Run the search for touching actors with its stack in the scratchpad.
 * @param self Character manager with the request.
 */
void collect_touching_actors_on_scratchpad(void* self)
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    collect_touching_actors((Battle272EA0Object4*)self);
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 298, D_3E1608, 3);
}

struct Battle273070Object
{
    u8 unk00[0xFC];
    s32 unkfc;
    u8 unk100[0x4];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
};

/**
 * @brief Find the actors that another one touches.
 * @param owner Character manager.
 * @param actor Actor to test.
 * @param results Receives the actors.
 * @param finds_all 0 to stop at the first one.
 * @param uses_scratchpad Nonzero to run on the scratchpad.
 * @return Number of actors found.
 */
s32 find_touching_actors(void* owner, void* actor, void* results, s32 finds_all, s32 uses_scratchpad)
{
    Battle273070Object* manager = (Battle273070Object*)owner;
    u8 flags;
    manager->unkfc = (s32)actor;
    manager->unk104 = (s32)results;
    manager->unk108 = finds_all;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        collect_touching_actors_on_scratchpad(manager);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        collect_touching_actors((Battle272EA0Object4*)manager);
    }

    return manager->unk10c;
}

struct Battle273110Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle273110Object5
{
    BattleActor* unk00;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle273110Object4* self, BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Find the actor nearest to another one that is still fighting.
 * @param self Actor manager.
 * @param actor Actor to measure from.
 * @param result Receives the nearest actor, or null.
 * @param side 0 for any side, or the side plus one.
 * @return Free distance to it, or -1 if there is none.
 */
float find_nearest_actor(BattleCharacterManager* self, Battle273110Object4* actor, Battle273110Object5* result, u8 side)
{
    float distance;
    float nearest_distance = 3.4028235e38f;
    s32 index = 0;

    while (index < 0xB)
    {
        BattleActor* other = self->actors[index];

        if (other != 0)
        {
            if ((void*)other != (void*)actor)
            {
                s32 wanted_side = side;

                if (wanted_side == 0 || wanted_side == other->is_enemy + 1)
                {
                    if (!(read_character_flags(other->record) & 1) && !is_out_of_battle((const BattleObjectB84*)other))
                    {
                        distance = get_gap(actor, other);

                        if (distance < nearest_distance)
                        {
                            result->unk00 = other;
                            nearest_distance = distance;
                        }
                    }
                }
            }
        }

        index++;
    }

    if (nearest_distance == 3.4028235e38f)
    {
        result->unk00 = 0;
        nearest_distance = -1.0f;
    }

    return nearest_distance;
}

class Battle273350Object2
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    u8 unk14[0x64];
    BattleEnemyActor* unk78[47];
    s32 unk134;
    s32 unk138;
};

/**
 * @brief Find the first free slot.
 * @param self Owner of the slots.
 * @return Slot number, or -1 if all are used.
 */
static inline s32 find_free_slot(Battle273350Object2* self)
{
    BattleEnemyActor** slots = self->unk78;

    for (s32 i = 0; i < 11; i++)
    {
        if (slots[i] == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Add an actor to the battle and count it for its side.
 * @param self Actor manager.
 * @param actor Actor to add.
 * @param side 0 for the party, otherwise the enemies.
 * @return Place of the actor, or -1 if there was none.
 */
s32 register_battle_actor(Battle273350Object2* self, BattleEnemyActor* actor, s32 side)
{
    s32 slot = find_free_slot(self);

    if (slot != -1)
    {
        if (actor == 0)
        {
            return -1;
        }

        actor->battle_slot = slot;
        self->func_slot24((s32)actor, -1);
        self->unk78[slot] = actor;
    }
    else
    {
        func_115C20(189, D_3E1608, 100001, 0, 0, 0, 0);
        func_001158F0(g_display);
    }

    if (side == 0)
    {
        self->unk134++;
    }
    else
    {
        self->unk138++;
    }

    return slot;
}

struct Battle273450Object
{
    u8 unk00[0x78];
    u8 unk78[1];
};

struct Battle273450Object2
{
    s32 unk00;
};

class Battle273450Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy the first actor that is left and release its file.
 * @param self Character manager.
 * @return 1 if there was an actor, 0 if all are gone.
 */
s32 destroy_next_actor(Battle273450Object* self)
{
    Battle273450Object2* place = (Battle273450Object2*)self->unk78;
    s32 slot = 0;

    do
    {
        if (place->unk00 != 0)
        {
            u8* entry = (u8*)self + slot * 4;
            Battle273450Object5** actor = (Battle273450Object5**)(entry + 0x78);
            void** handle = (void**)(entry + 0xD0);

            if (*actor != 0)
            {
                if (*actor != 0)
                {
                    lib_object_detach_owner(*actor);
                    (*actor)->func_slot10();
                    *actor = 0;
                }

                if (*handle != 0)
                {
                    resident_queue_allocation_release(g_resident_release_queues, *handle);
                    *handle = 0;
                }
            }

            return 1;
        }

        slot++;
        place++;
    } while (slot < 0xB);

    return 0;
}

struct Battle273500Object4
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x64];
    u8 unk78[44];
    u8 unka4[44];
    u8 unkd0[96];
    s32 unk130;
    s32 unk134;
    s32 unk138;
};

struct Battle273500Object
{
    s32 unk00;
};

struct Battle273500Object2
{
    s32 unk00;
};

struct Battle273500Object3
{
    s32 unk00;
};

/**
 * @brief Construct a character manager without actors.
 * @param memory Object to construct.
 * @return The manager.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_character_manager(void* memory)
{
    Battle273500Object4* self = (Battle273500Object4*)memory;
    func_004D9140(self);
    Battle273500Object* file = (Battle273500Object*)self->unka4;
    self->unk10 = (s32)D_157550;
    Battle273500Object2* allocation = (Battle273500Object2*)self->unkd0;
    Battle273500Object3* actor = (Battle273500Object3*)self->unk78;

    for (s32 i = 0; i < 0xB; i++)
    {
        allocation->unk00 = 0;
        file->unk00 = 0;
        actor->unk00 = 0;
        allocation++;
        file++;
        actor++;
    }

    self->unk134 = 0;
    self->unk138 = 0;
    self->unk130 = 0;
    return self;
}
