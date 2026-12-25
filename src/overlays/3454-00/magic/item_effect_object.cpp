#include "overlays/3454-00/magic/item_effect_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/item_effect_base.h"
#include "overlays/3454-00/magic/item_effects_sub.h"

class BattleActor;

struct Battle243E90Object3;
struct Battle377190Object;
struct Battle377190Object2;
struct Battle377550Object3;
struct Battle377550Object4;
struct Battle3977D0Object;
struct Battle39B040Object2;
struct Battle3AE210Object;
class Battle3B2750Object11;

extern FieldVec4A D_3DDD30[];
extern u8 D_3DDD60[];
extern float D_3DDD90[];
extern float D_3DDDA0[];
extern float D_3DDDB0[];
extern float D_3DDDC0[];
extern s32 D_3DDDD0[];
extern float D_3DDDE0[];
extern s32 D_3DDDF0[];
extern float D_3DDE00[];

struct Battle375FA0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle375FA0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle375FA0Object : public Battle375FA0ObjectBase, public Battle375FA0ObjectBase290
{
};

/**
 * @brief Update the blast and hit the actors in its reach once, 12 ticks after the start.
 * @param self Blast to work on.
 */
void update_item_status_blast(Battle375FA0Object* self)
{
    func_003B2750((Battle3B2750Object11*)self);

    if (g_battle->status->pause_flags == 0)
    {
        if (self->unk3a9 == 0)
        {
            update_item_light((Battle377550Object3*)self->unk460, (Battle377550Object4*)(Battle375FA0ObjectBase290*)self);
        }
    }

    if (g_battle->status->pause_flags == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        hit_actors_in_item_range((Battle374C70Object4*)self->unk480);
    }
}

struct Battle376050Object8
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle376050Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

struct Battle376050Object2
{
    u8 unk00[0x270];
    FieldVec4A unk270;
    FieldVec4A unk280;
};

class Battle376050Object4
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

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0xE8];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0x30];
    s8 unk96c;
    u8 unk96d[0x3];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
    u8 unk9c0[32];
    float unk9e0;
    float unk9e4;
};

struct Battle376050Object5
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

struct Battle376050Object9
{
    u8 unk00[0x10];
};

struct Battle376050Object6
{
    Battle376050Object9 unk00[1];
};

/**
 * @brief Start the blast of poison or stunning on an actor and spread a ring of light over the ground. Stunning colors the emitters differently.
 * @param blast Blast to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param actor Actor in the middle of the blast.
 * @param size Size of the blast, 0 to 2.
 * @param kind 0 to poison, 1 to stun.
 * @return One if the blast started, zero otherwise.
 */
s32 start_item_status_blast_on_actor(Battle376050Object7* blast, s32 model_data, s32 animation_data, Battle376050Object8* actor, s32 size, s32 kind)
{
    FieldVec4A center;
    FieldVec4A color;
    FieldVec4A second_color;
    FieldVec4A ring_direction;
    FieldVec4A ring_position;
    FieldVec4A start_size;
    FieldVec4A start_speed;
    s32 ring_color;
    blast->unk478 = 0;

    if (start_item_effect_on_actor((Battle377190Object*)blast, (void*)model_data, animation_data, (Battle377190Object2*)actor) == 0)
    {
        return 0;
    }

    blast->unk4a0 = 0;
    center = actor->unk60;
    float radius;
    float height;
    height = D_3DDDA0[size];
    radius = D_3DDD90[size];
    blast->unk480 = center;
    blast->unk490 = radius;
    blast->unk494 = height;
    blast->unk4a4 = kind;

    if (kind == 1)
    {
        Battle376050Object* emitter0 = (Battle376050Object*)get_effect_emitter(blast->unk290, 0);
        second_color.x = 10.0f;
        second_color.y = 50.0f;
        second_color.z = 0.0f;
        second_color.w = 0.0f;

        if (emitter0 != 0)
        {
            color.x = 192.0f;
            color.y = 110.0f;
            color.z = 11.0f;
            color.w = 115.0f;
            emitter0->unk270 = color;
        }

        Battle376050Object2* emitter1 = (Battle376050Object2*)get_effect_emitter(blast->unk290, 1);

        if (emitter1 != 0)
        {
            color.x = 98.0f;
            color.y = 55.0f;
            color.z = 6.0f;
            color.w = 115.0f;
            emitter1->unk270 = color;
            emitter1->unk280 = second_color;
        }

        Battle376050Object2* emitter2 = (Battle376050Object2*)get_effect_emitter(blast->unk290, 2);

        if (emitter2 != 0)
        {
            color.x = 73.0f;
            color.y = 57.0f;
            color.z = 11.0f;
            color.w = 115.0f;
            emitter2->unk270 = color;
            emitter2->unk280 = second_color;
        }
    }

    if (kind == 0)
    {
        ring_color = 0x8046FF46;
    }
    else
    {
        ring_color = 0x8046FFFF;
    }

    Battle376050Object4* allocated_ring = (Battle376050Object4*)operator new(0xAC0, 0);

    if (allocated_ring != 0)
    {
        allocated_ring = (Battle376050Object4*)func_003977D0((Battle3977D0Object*)allocated_ring);
    }

    Battle376050Object4* ring = allocated_ring;

    if (ring != 0)
    {
        set_shared_texture((Battle39B040Object2*)ring, 40, 0xB);
        set_ring_shape((Battle3AE210Object*)ring, ring_color, ring_color, D_3DDE00[size], 10.0f, -20.0f);
        ring->unk938 = 1;
        ring_direction.x = 0.0f;
        ring_direction.y = -1.0f;
        ring_direction.z = 0.0f;
        ring_direction.w = 1.0f;
        ring->unk910 = ring_direction;
        ring_position = actor->unk60;
        ring_position.y -= 75.0f;
        ring->func_slot20(&ring_position);
        Battle376050Object5* end_shape = (Battle376050Object5*)&ring->unk970;
        ring->unk970 = D_3DDD30[size];
        vu0_scale_xyz(end_shape->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + size * 0x10), 0.5f);
        end_shape->unk30 = -400.0f;
        end_shape->unk34 = 0.0f;
        end_shape->unk34 *= 0.5f;
        clear_vector((LibVector4*)&start_size);
        clear_vector((LibVector4*)&start_speed);
        Battle376050Object5* start_shape = (Battle376050Object5*)&ring->unk9b0;
        start_shape->unk00 = start_size;
        vu0_scale_xyz(start_shape->unk10, &start_speed, 0.5f);
        start_shape->unk30 = -400.0f;
        start_shape->unk34 = 0.0f;
        start_shape->unk34 *= 0.5f;
        bool was_added = 0;

        if (ring->func_slot108(start_shape, end_shape) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                ring->unk820 = 2;
                ring->unk824 = slot;
            }
        }

        if (!was_added)
        {
            ring->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}

struct Battle376410Object4
{
    u8 unk00[0x478];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    u8 unk498[0x8];
    s8 unk4a0;
    u8 unk4a1[0xB];
    s32 unk4ac;
};

struct Battle376410Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle376410Object2
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

/**
 * @brief Start the damaging blast on an actor and spread a ring of light over the ground. It gives no push.
 * @param blast Blast to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param actor Actor in the middle of the blast.
 * @param size Size of the blast, 0 to 2.
 * @param damage_kind 0 for HP, 1 for MP, 2 for both; chooses the color of the ring.
 * @return One if the blast started, zero otherwise.
 */
s32 start_item_blast_on_enemies_at_actor(Battle376410Object4* blast, s32 model_data, s32 animation_data, Battle376410Object5* actor, s32 size, s32 damage_kind)
{
    FieldVec4A center;
    FieldVec4A ring_direction;
    FieldVec4A ring_position;
    FieldVec4A start_size;
    FieldVec4A start_speed;
    blast->unk478 = 0;

    if (start_item_effect_on_actor((Battle377190Object*)blast, (void*)model_data, animation_data, (Battle377190Object2*)actor) == 0)
    {
        return 0;
    }

    blast->unk4a0 = 0;
    center = actor->unk60;
    float radius;
    float height;
    height = D_3DDDA0[size];
    radius = D_3DDD90[size];
    blast->unk480 = center;
    blast->unk490 = radius;
    blast->unk494 = height;
    blast->unk4ac = 0;
    s32 ring_color = D_3DDDF0[damage_kind];
    Battle376050Object4* allocated_ring = (Battle376050Object4*)operator new(0xAC0, 0);

    if (allocated_ring != 0)
    {
        allocated_ring = (Battle376050Object4*)func_003977D0((Battle3977D0Object*)allocated_ring);
    }

    Battle376050Object4* ring = allocated_ring;

    if (ring != 0)
    {
        set_shared_texture((Battle39B040Object2*)ring, 40, 0xB);
        set_ring_shape((Battle3AE210Object*)ring, ring_color, ring_color, D_3DDDE0[size], 10.0f, -20.0f);
        ring->unk938 = 1;
        ring_direction.y = -1.0f;
        ring_direction.w = 1.0f;
        ring_direction.x = 0.0f;
        ring_direction.z = 0.0f;
        ring->unk910 = ring_direction;
        ring_position = actor->unk60;
        ring_position.y -= 75.0f;
        ring->func_slot20(&ring_position);
        Battle376410Object2* end_shape = (Battle376410Object2*)&ring->unk970;
        ring->unk970 = D_3DDD30[size];
        vu0_scale_xyz(end_shape->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + size * 0x10), 0.5f);
        end_shape->unk30 = -400.0f;
        end_shape->unk34 = 0.0f;
        end_shape->unk34 *= 0.5f;
        clear_vector((LibVector4*)&start_size);
        clear_vector((LibVector4*)&start_speed);
        Battle376410Object2* start_shape = (Battle376410Object2*)&ring->unk9b0;
        start_shape->unk00 = start_size;
        vu0_scale_xyz(start_shape->unk10, &start_speed, 0.5f);
        start_shape->unk30 = -400.0f;
        start_shape->unk34 = 0.0f;
        start_shape->unk34 *= 0.5f;
        bool was_added = 0;

        if (ring->func_slot108(start_shape, end_shape) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                ring->unk820 = 2;
                ring->unk824 = slot;
            }
        }

        if (!was_added)
        {
            ring->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}

struct Battle3766F0Object
{
    u8 unk00[0x480];
    FieldVec4A unk480;
    u8 unk490[0x14];
    s32 unk4a4;
    s32 unk4a8;
    float unk4ac;
    void* unk4b0;
};

static inline float random_between(float low, float high)
{
    float range = ee_abs(high - low);

    if (high == low)
    {
        return low;
    }

    return low + range * func_0010C8E0();
}

/**
 * @brief Push an actor away from the blast and apply the item's change to it.
 * @param blast Blast that hit.
 * @param hit_actor Actor that was hit.
 */
void apply_item_blast_hit(void* blast, void* hit_actor)
{
    FieldVec4A center;
    FieldVec4A direction;
    Battle3766F0Object* self = (Battle3766F0Object*)blast;
    BattleActor* target = (BattleActor*)hit_actor;
    center = self->unk480;
    direction = target->position;
    float height = target->height;
    direction.y -= 0.5f * height;
    FieldVec4A offset;
    offset = subtract_vector(direction, center);
    func_004CF5E0(&direction);
    FieldVec4A push = scale_vector(direction, self->unk4ac);
    float spread = 0.3f * self->unk4ac;
    direction.x += random_between(-spread, spread);
    direction.z += random_between(-spread, spread);

    if (!(self->unk4ac <= 25.0f))
    {
        apply_item_change((s32)&self->unk480, target, self->unk4a4, self->unk4a8, &direction, 1, self->unk4b0);
        return;
    }

    apply_item_change((s32)&self->unk480, target, self->unk4a4, self->unk4a8, &direction, 2, self->unk4b0);
}

struct Battle3768E0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle3768E0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle3768E0Object : public Battle3768E0ObjectBase, public Battle3768E0ObjectBase290
{
};

/**
 * @brief Update the blast and hit the actors in its reach once, 12 ticks after the start.
 * @param self Blast to work on.
 */
void update_item_blast(Battle3768E0Object* self)
{
    func_003B2750((Battle3B2750Object11*)self);

    if (g_battle->status->pause_flags == 0)
    {
        if (self->unk3a9 == 0)
        {
            update_item_light((Battle377550Object3*)self->unk460, (Battle377550Object4*)(Battle3768E0ObjectBase290*)self);
        }
    }

    if (g_battle->status->pause_flags == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        hit_actors_in_item_range((Battle374C70Object4*)self->unk480);
    }
}

struct Battle376990Object5
{
    u8 unk00[0x478];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    s8 unk498;
    u8 unk499[0x7];
    s8 unk4a0;
    u8 unk4a1[0xB];
    float unk4ac;
};

struct Battle376990Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle376990Object2
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

/**
 * @brief Start the damaging blast that also hits friends, and spread a ring of light over the ground. Bigger blasts push harder.
 * @param blast Blast to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param actor Actor in the middle of the blast.
 * @param size Size of the blast, 0 to 2.
 * @param damage_kind 0 for HP, 1 for MP, 2 for both; chooses the color of the ring.
 * @return One if the blast started, zero otherwise.
 */
s32 start_item_blast_on_all_at_actor(Battle376990Object5* blast, s32 model_data, s32 animation_data, Battle376990Object6* actor, s32 size, s32 damage_kind)
{
    s32 ring_color;
    bool was_added;
    s32 slot;
    Battle376050Object4* ring;
    FieldVec4A center;
    Battle376990Object2* end_shape;
    FieldVec4A ring_direction;
    FieldVec4A ring_position;
    FieldVec4A start_size;
    FieldVec4A start_speed;
    blast->unk478 = 0;

    if (start_item_effect_on_actor((Battle377190Object*)blast, (void*)model_data, animation_data, (Battle377190Object2*)actor) == 0)
    {
        return 0;
    }

    blast->unk4a0 = 0;
    center = actor->unk60;
    float radius;
    float height;
    height = D_3DDDA0[size];
    radius = D_3DDD90[size];
    blast->unk480 = center;
    blast->unk490 = radius;
    blast->unk494 = height;
    blast->unk4ac = D_3DDDB0[size];
    blast->unk498 = 3;
    ring_color = D_3DDDD0[damage_kind];
    Battle376050Object4* allocated_ring = (Battle376050Object4*)operator new(0xAC0, 0);

    if (allocated_ring != 0)
    {
        allocated_ring = (Battle376050Object4*)func_003977D0((Battle3977D0Object*)allocated_ring);
    }

    ring = allocated_ring;

    if (ring != 0)
    {
        set_shared_texture((Battle39B040Object2*)ring, 0x12, 0xB);
        set_ring_shape((Battle3AE210Object*)ring, ring_color, ring_color, D_3DDDC0[size], 10.0f, -20.0f);
        ring->unk938 = 1;
        ring->unk96c = 0x20;
        ring_direction.y = -1.0f;
        ring_direction.w = 1.0f;
        ring_direction.x = 0.0f;
        ring_direction.z = 0.0f;
        ring->unk910 = ring_direction;
        ring_position = actor->unk60;
        ring_position.y -= 75.0f;
        ring->func_slot20(&ring_position);
        end_shape = (Battle376990Object2*)&ring->unk970;
        ring->unk970 = D_3DDD30[size];
        vu0_scale_xyz(end_shape->unk10, (void*)((s32)((Battle376050Object6*)D_3DDD60) + size * 0x10), 0.5f);
        end_shape->unk30 = -400.0f;
        end_shape->unk34 = 0.0f;
        end_shape->unk34 *= 0.5f;
        clear_vector((LibVector4*)&start_size);
        clear_vector((LibVector4*)&start_speed);
        Battle376990Object2* start_shape = (Battle376990Object2*)&ring->unk9b0;
        start_shape->unk00 = start_size;
        vu0_scale_xyz(start_shape->unk10, &start_speed, 0.5f);
        start_shape->unk30 = -400.0f;
        start_shape->unk34 = 0.0f;
        start_shape->unk34 *= 0.5f;
        was_added = 0;

        if (ring->func_slot108(start_shape, end_shape) != 0)
        {
            slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                ring->unk820 = 2;
                ring->unk824 = slot;
            }
        }

        if (!was_added)
        {
            ring->func_slot10();
            FlushCache(0);
        }
    }

    return 1;
}
