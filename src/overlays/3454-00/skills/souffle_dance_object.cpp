#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_owner.h"

class BattleActor;

struct Battle2AB240Object2;
struct Battle2B7510Object3;
struct Battle2B7510Object7;
class Battle2B7510Object8;
struct Battle2B7820Object15;
struct Battle2B7820Object16;
class Battle2B7820Object3;
struct Battle2B7820Object4;
struct Battle2B7820Object6;
struct Battle2B7820Object8;
struct Battle2B7820Object9;
class Battle2B7B60Object2;
struct Battle3B24E0Object6;

extern u8 D_3E0560[];

struct Battle2B7510Object
{
    float unk00;
    float unk04;
};

struct Battle2B7510Object2
{
    Battle2B7510Object7* unk00;
    Battle2B7510Object3* unk04;
    float unk08;
    u8 unk0c;
    u8 unk0d[0x3];
};

struct Battle2B7510Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle2B7510Object3
{
    u8 unk00[0x58];
    Battle2B7510Object8* unk58;
    u8 unk5c[0x74];
    u8 unkd0[1];
};

class Battle2B7510Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

struct Battle2B7510Object4
{
    u8 unk0[0x270];
    FieldVec4A unk270;
    u8 unk280[0x16C];
    float unk3ec;
};

class Battle2B7510Object5
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Update the dance. It works on everybody inside its circle at a fixed interval, and shows an effect on them.
 */
void BattleSouffleDanceEffect::update()
{
    FieldVec4A center;
    FieldVec4A position;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);

    if (is_ending == 0)
    {
        center = this->center;
        Battle2B7510Object* timing = (Battle2B7510Object*)((s32)D_3E0560 + dance_kind * 0xC);
        s32 is_dancing = battle_get_part_frame(&part_set) < timing->unk00;
        s32 member_count = this->member_count;
        Battle2B7510Object2* member = (Battle2B7510Object2*)&unk470;
        s32 i = 0;

        while (i < member_count)
        {
            position = member->unk00->unk60;
            Battle2B7510Object3* member_effect = member->unk04;

            if (member_effect != 0)
            {
                member_effect->unk58->func_slot20((s32)&position);
            }

            if (is_dancing != 0)
            {
                if (!battle_actor_is_down((BattleActor*)member->unk00) && !is_out_of_battle((const BattleObjectB84*)member->unk00))
                {
                    position.x -= center.x;
                    position.z -= center.z;
                    float distance = ee_sqrt(position.x * position.x + position.z * position.z);
                    distance -= member->unk00->unk520;

                    if (distance <= timing->unk04)
                    {
                        if (member->unk0c == 0)
                        {
                            Battle2B7510Object3* member_effect2 = member->unk04;

                            if (member_effect2 != 0)
                            {
                                Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter(member_effect2->unkd0, 0);

                                if (emitter != 0)
                                {
                                    emitter->unk3ec = 15.0f;
                                }

                                member->unk0c = 1;
                            }
                        }

                        float timer = member->unk08 - g_frame_ticks;
                        member->unk08 = timer;

                        if (timer <= 0.0f)
                        {
                            member->unk08 = interval;
                            apply_dance_ability((Battle2AB240Object2*)member->unk00, (BattleActor*)unk338, attack_index);
                        }
                    }
                    else if (member->unk0c != 0)
                    {
                        Battle2B7510Object3* member_effect3 = member->unk04;

                        if (member_effect3 != 0)
                        {
                            stop_effect_emitters(member_effect3->unkd0);
                        }

                        member->unk0c = 0;
                    }
                }
            }
            else if (member->unk0c != 0)
            {
                Battle2B7510Object3* member_effect4 = member->unk04;

                if (member_effect4 != 0)
                {
                    stop_effect_emitters(member_effect4->unkd0);
                }

                member->unk0c = 0;
            }

            member++;
            i++;
        }
    }
    else
    {
        fade_out_effect((Battle3B24E0Object6*)this);

        if (is_finished != 0)
        {
            ((Battle2B7510Object5*)&unk290)->func_slot0C();
            return;
        }
    }

    if (battle_part_is_finished(&part_set) && !has_live_particles((Battle3B5CC0Object7*)&unk290))
    {
        ((Battle2B7510Object5*)&unk290)->func_slot0C();
    }
}

class Battle2B7820Object12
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

    virtual void func_slot44(s32 value0);
};

struct Battle2B7820Object
{
    s32 unk00;
    Battle2B7820Object3* unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
};

struct Battle2B7820Object4
{
    u8 unk00[0x78];
    s32 unk78;
};

class Battle2B7820Object3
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    s32 unk174;
};

struct Battle2B7820Object5
{
    u8 unk00[0x3E4];
    Battle2B7820Object6* unk3e4;
};

struct Battle2B7820Object6
{
    u8 unk00[0xA80];
    Battle2B7820Object15* unka80;
};

struct Battle2B7820Object15
{
    u8 unk00[0xB4];
    Battle2B7820Object16* unkb4;
};

struct Battle2B7820Object16
{
    u8 unk00[0xC];
    float unk0c;
};

struct Battle2B7820Object7
{
    u8 unk00[0x3E4];
    Battle2B7820Object8* unk3e4;
};

struct Battle2B7820Object8
{
    u8 unk00[0xA80];
    Battle2B7820Object9* unka80;
};

struct Battle2B7820Object9
{
    u8 unk00[0x30];
    float unk30;
    u8 unk34[0x18];
    s8 unk4c;
};

struct Battle2B7820Object17
{
    float unk00;
    u8 unk04[0x8];
};

struct Battle2B7820Object10
{
    u8 unk00[0x8];
    Battle2B7820Object17 unk08[1];
};

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Get one actor from the list of all actors.
 * @param manager List of the actors.
 * @param index Slot number.
 * @return The actor, or null.
 */
static inline void* get_actor(const Battle2B7820Object4* manager, s32 index)
{
    return (void*)(&manager->unk78)[index];
}

/**
 * @brief Load the dance, list the actors it works on and create an effect for each of them.
 *
 * The dance with number 3 works on the opponents, the others on the own side. A higher level works more often.
 *
 * @param self Dance effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_souffle_dance(BattleSouffleDanceEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    float height;
    FieldVec4A size;
    FieldVec4A position;
    float interval_rate;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&size);
    size.w = 1.0f;
    size.x = 1.4f;
    size.z = 1.4f;
    self->model_scale = size;
    ((Battle2B7820Object12*)self->sound_emitter)->func_slot44((s32)&size);
    s32 count = 0;
    Battle2B7820Object* entry = (Battle2B7820Object*)&self->unk470;
    s32 i;
    Battle2B7820Object3* member_effect;
    s32 side = self->dance_kind == 3;
    void* actor2;
    Battle2B7820Object4* manager = (Battle2B7820Object4*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        actor2 = get_actor(manager, i);

        if (actor2 != 0 && side == (battle_get_side((BattleActor*)actor2, (BattleActor*)self->unk338) & 0xFF))
        {
            entry->unk00 = (s32)actor2;
            entry->unk08 = 0;
            entry->unk0c = 0;

            if (self->unk500 != 0)
            {
                member_effect = (Battle2B7820Object3*)new (0) BattleModelEffect;

                if (member_effect != 0)
                {
                    member_effect->unk174 = (s32)actor2;

                    if (member_effect->func_slot50(self->unk500, 0, 0) != 0)
                    {
                        stop_effect_emitters(member_effect->unkd0);
                    }
                    else
                    {
                        if (member_effect != 0)
                        {
                            member_effect->func_slot08(1);
                        }

                        member_effect = 0;
                        func_00121FE0(0);
                    }
                }

                entry->unk04 = member_effect;
            }
            else
            {
                entry->unk04 = 0;
            }

            entry++;
            count++;
        }
    }

    self->member_count = count;

    if (self->dance_kind == 1)
    {
        position = self->position;
        height = position.y - 50.0f;
        Battle2B7820Object5* emitter = (Battle2B7820Object5*)get_effect_emitter((u8*)&self->unk290, 3);

        if (emitter != 0)
        {
            Battle2B7820Object6* shape = emitter->unk3e4;

            if (shape != 0)
            {
                shape->unka80->unkb4->unk0c = height;
            }
        }

        Battle2B7820Object7* emitter2 = (Battle2B7820Object7*)get_effect_emitter((u8*)&self->unk290, 1);

        if (emitter2 != 0)
        {
            Battle2B7820Object8* shape2 = emitter2->unk3e4;

            if (shape2 != 0)
            {
                Battle2B7820Object9* emitter_shape = shape2->unka80;
                emitter_shape->unk4c = 5;
                emitter_shape->unk30 = height;
            }
        }
    }

    s32 level = ((BattleActor*)self->unk338)->get_ability_level(self->attack_index);

    if (level < 0)
    {
        level = -level;
    }

    switch (level)
    {
    case 0:
        interval_rate = 100.0f;
        break;
    case 3:
    case 2:
    case 1:
        interval_rate = 1.0f;
        break;
    case 7:
    case 6:
    case 5:
    case 4:
        interval_rate = 0.5f;
        break;
    default:
        interval_rate = 0.25f;
        break;
    }

    float interval = *(float*)((u8*)((Battle2B7820Object10*)D_3E0560) + self->dance_kind * 12 + 8);
    interval *= interval_rate;
    self->interval = interval;

    if (!get_emitter_position((Battle3B5BE0Object3*)&self->unk290, &self->center, 0))
    {
        self->center = self->position;
    }

    return 1;
}
#pragma pop

struct Battle2B7B60Object4
{
    Battle2B7B60Object2* unk00;
    u8 unk04[0xC];
};

struct Battle2B7B60Object
{
    u8 unk00[0x4];
    Battle2B7B60Object4 unk04[1];
};

class Battle2B7B60Object2
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Destroy the object. */
BattleSouffleDanceEffect::~BattleSouffleDanceEffect()
{
    Battle2B7B60Object* parts = (Battle2B7B60Object*)&unk470;
    bool state = 0;
    s32 count = member_count;

    for (s32 i = 0; i < count; i++)
    {
        Battle2B7B60Object2* target = parts->unk04[i].unk00;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            parts->unk04[i].unk00 = 0;
            state = 1;
        }
    }

    if (state)
    {
        FlushCache(0);
    }
}
