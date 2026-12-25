#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle3AC3F0Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x4C];
    Battle3AC3F0Object6* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x10];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0xB5];
    u8 unk458;
};

struct Battle3AC3F0Object5
{
    void* unk00;
    s32 unk04;
    s32 unk08;
    Battle3AC3F0Object7* unk0c;
    Battle3AC3F0Object3* unk10;
    Battle3AC3F0Object4* unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    u8 unk30;
};

struct Battle3AC3F0Object2Base
{
    u8 unk00[0x18];
};

class Battle3AC3F0Object2 : public Battle3AC3F0Object2Base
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
};

struct Battle3AC3F0Object7
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object3
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object4
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Create an effect, load it and add it to the effect manager. The slot, pool and serial number are written back to the settings.
 * @param self Settings of the new object. They also receive its slot.
 * @return The effect, or null if it could not be made.
 */
void* create_effect_from_settings(Battle3AC3F0Object5* self)
{
    s32 model_data;
    s32 animation_data;
    Battle3AC3F0Object* effect = (Battle3AC3F0Object*)operator new(0x460, 0);

    if (effect != 0)
    {
        effect = (Battle3AC3F0Object*)func_003B3430(effect);
    }

    if (effect != 0)
    {
        effect->unk334 = self->unk24;
        effect->unk338 = self->unk20;
        ((Battle3AC3F0Object2*)&effect->unk290)->func_slot2C();
        effect->unk60 = self->unk0c->unk00;
        Battle3AC3F0Object3* direction = self->unk10;

        if (direction != 0)
        {
            effect->unk2b0 = direction->unk00;
            effect->unk3a2 = 0;
        }

        Battle3AC3F0Object4* rotation = self->unk14;

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        s32 emitter_count = self->unk1c;

        if (emitter_count > 0)
        {
            effect->unk399 = emitter_count;
        }

        s32 parent = self->unk18;
        s32 pool = 2;

        if (parent != 0)
        {
            pool = 4;
            effect->unk50->unk7c = parent;
        }

        void* data = self->unk00;

        if (data != 0)
        {
            model_data = battle_get_indexed_entry((BattleIndexedData*)data, self->unk04);
            animation_data = battle_get_indexed_entry((BattleIndexedData*)self->unk00, self->unk08);
        }
        else
        {
            model_data = self->unk04;
            animation_data = self->unk08;
        }

        u8 loops = self->unk30;
        effect->unk458 = loops;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        u8 failed = 1;

        if (effect->func_slot54(model_data, animation_data, 0, 0, loops) & 0xFF)
        {
            void* manager = g_battle->app->effects;
            s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk298 = 3;
                effect->unk29c = 0;
                effect->unk290 = pool;
                failed = 0;
                effect->unk294 = slot;
                self->unk2a = pool;
                self->unk28 = slot;
                self->unk2c = battle_get_effect_serial((Battle243E00Object2*)manager, pool, slot);
            }
        }

        if (!!failed)
        {
            effect->func_slot10();
            effect = 0;
            FlushCache(0);
        }
    }

    return effect;
}

class Battle3AC5F0Object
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
    Battle3AC5F0Object6* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x39];
    s8 unk399;
    u8 unk39a[0x8];
    s8 unk3a2;
    u8 unk3a3[0x24D];
    s32 unk5f0;
    u8 unk5f4[0x1];
    s8 unk5f5;
    s8 unk5f6;
    s8 unk5f7;
    s8 unk5f8;
    s8 unk5f9;
};

struct Battle3AC5F0Object5
{
    BattleIndexedData* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    Battle3AC5F0Object7* unk10;
    Battle3AC5F0Object3* unk14;
    Battle3AC5F0Object4* unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

class Battle3AC5F0Object2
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

struct Battle3AC5F0Object7
{
    FieldVec4A unk00;
};

struct Battle3AC5F0Object3
{
    FieldVec4A unk00;
};

struct Battle3AC5F0Object4
{
    FieldVec4A unk00;
};

struct Battle3AC5F0Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

/**
 * @brief Create a general attack, load it and add it to the effect manager. The slot, pool and serial number are written back to the settings.
 * @param self Settings of the new object. They also receive its slot.
 * @return The attack, or zero if it could not be made.
 */
s32 create_attack_from_settings(Battle3AC5F0Object5* self)
{
    void* made = operator new(0x600, 0);
    Battle3AC5F0Object* attack = (Battle3AC5F0Object*)made;

    if (made != 0)
    {
        func_003B3430(attack);
        *(s32*)attack = (s32)D_170160;
        attack->unk2a8 = (s32)D_170184;
        set_attack_windows_enabled((Battle3C8350Object*)attack, 0);
        attack->unk5f0 = 0;
        attack->unk5f5 = 0;
        attack->unk5f6 = 0;
        attack->unk5f7 = 0;
        attack->unk5f8 = 1;
        attack->unk5f9 = 1;
    }

    if (attack != 0)
    {
        attack->unk334 = self->unk28;
        attack->unk338 = self->unk24;
        ((Battle3AC5F0Object2*)&attack->unk290)->func_slot2C();
        s32 attack_index = self->unk30;
        attack->unk358 = self->unk2c;
        attack->unk35c = attack_index;
        attack->unk60 = self->unk10->unk00;
        Battle3AC5F0Object3* direction = self->unk14;

        if (direction != 0)
        {
            attack->unk2b0 = direction->unk00;
            attack->unk3a2 = 0;
        }

        Battle3AC5F0Object4* rotation = self->unk18;

        if (rotation != 0)
        {
            attack->unk90 = rotation->unk00;
        }

        s32 emitter_count = self->unk20;

        if (emitter_count > 0)
        {
            attack->unk399 = emitter_count;
        }

        s32 buffer = self->unk1c;
        s32 pool = 2;

        if (buffer != 0)
        {
            pool = 4;
            attack->unk50->unk7c = buffer;
        }

        s32 shape_data = battle_get_indexed_entry(self->unk00, self->unk0c);
        s32 shape_size = battle_get_indexed_entry(self->unk00, self->unk0c + 1) - shape_data;
        buffer = (s32) operator new[](shape_size + 0x80, 0);

        if (buffer != 0)
        {
            memcpy((void*)((buffer + 0x7F) & ~0x7F), (void*)shape_data, shape_size);
        }

        bool failed = 1;

        if (buffer != 0)
        {
            if (attack->func_slot54(battle_get_indexed_entry(self->unk00, self->unk04), battle_get_indexed_entry(self->unk00, self->unk08), buffer, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, attack, 1, pool);

                if (slot >= 0)
                {
                    attack->unk290 = pool;
                    attack->unk294 = slot;
                    failed = 0;
                    attack->unk350 = self->unk34;
                    self->unk3a = pool;
                    self->unk38 = slot;
                    self->unk3c = battle_get_effect_serial((Battle243E00Object2*)manager, pool, slot);
                }
            }
        }

        if (failed)
        {
            attack->func_slot10();
            attack = 0;
            FlushCache(0);
        }
    }

    return (s32)attack;
}

/**
 * @brief Report whether a player controls the actor.
 * @param self Actor to work on.
 * @return True for a player, false for the computer.
 * TODO: My guess is that the other control kind is the computer, because versus battles compare it with that one value only.
 */
bool func_003AC860(BattleActor* self)
{
    bool controlled;

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        if (self->controller == 2)
        {
            goto off;
        }

        controlled = true;
        goto end;
    off:
        controlled = false;
    }
    else
    {
        controlled = self->is_player_controlled() != 0;
    }
end:
    return controlled;
}

struct Battle3AC8D0Object
{
    FieldVec4A unk00;
};

struct Battle3AC8D0Object2
{
    u8 unk00[0x10];
};

struct Battle3AC8D0Object3
{
    u8 unk00[0x10];
};

/**
 * @brief Find out on which side of an actor there is more room.
 * @param actor Actor in the middle.
 * @param side_direction Receives the direction of the chosen side, or null.
 * @param angle Angle between the actor's facing and each side.
 * @return One or zero for the chosen side.
 */
s32 choose_open_side(void* actor, void* side_direction, float angle)
{
    FieldVec4A start;
    Battle3AC8D0Object2 facing;
    FieldVec4A right;
    FieldVec4A left;
    FieldVec4A reference;
    FieldVec4A sine_cosine;
    Battle3AC8D0Object3 hit_point;
    s32 side;
    BattleActor* self = (BattleActor*)actor;
    Battle3AC8D0Object* chosen = (Battle3AC8D0Object*)side_direction;
    start = self->position;
    start.y -= 0.25f * self->height;
    func_004CCBE0(&self->rotation, &facing);
    clear_vector((LibVector4*)&reference);
    float facing_angle = battle_get_angle_between((FieldVec4A*)((void*)&reference), (FieldVec4A*)((void*)&facing), (s32)0);
    func_004CC2D0(facing_angle - angle, &sine_cosine);
    clear_vector((LibVector4*)&right);
    right.x = sine_cosine.z;
    right.z = sine_cosine.w;
    func_004CF5E0(&right);
    func_004CC2D0(facing_angle + angle, &sine_cosine);
    clear_vector((LibVector4*)&left);
    left.x = sine_cosine.z;
    left.z = sine_cosine.w;
    func_004CF5E0(&left);
    g_ground_test_radius = 5.0f;
    float right_distance = cast_battle_ray(&start, &right, &hit_point, 1, self, 1, 500.0f, 100.0f);
    float left_distance = cast_battle_ray(&start, &left, &hit_point, 1, self, 1, 500.0f, 100.0f);
    *(s32*)&g_ground_test_radius = 0;

    if (right_distance == left_distance)
    {
        if ((battle_random() & 0xFF) < 0x80)
        {
            side = 1;
        }
        else
        {
            side = 0;
        }
    }
    else if (right_distance == -1.0f)
    {
        side = 1;
    }
    else if (left_distance == -1.0f)
    {
        side = 0;
    }
    else if (right_distance > left_distance)
    {
        side = 1;
    }
    else
    {
        side = 0;
    }

    if (chosen != 0)
    {
        if (side == 0)
        {
            chosen->unk00 = left;
        }
        else
        {
            chosen->unk00 = right;
        }
    }

    return side;
}

/**
 * @brief Report whether an actor's edge is within range, ignoring height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_range(FieldVec4A* self, BattleActor* actor, float range)
{
    FieldVec4A offset = actor->position;
    offset.x -= self->x;
    offset.z -= self->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= *(float*)((u8*)actor + 0x520);

    if (distance <= range)
    {
        return 1;
    }

    return 0;
}

struct Battle3ACB90Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

/**
 * @brief Report whether an actor's edge is within range on the ground and in height.
 * @param self Center of the range.
 * @param actor Actor to test.
 * @param range Distance on the ground.
 * @param height_range Largest height difference.
 * @return One if the actor is in range, zero otherwise.
 */
u8 is_actor_in_cylinder(FieldVec4A* self, Battle3ACB90Object2* actor, float range, float height_range)
{
    FieldVec4A offset = actor->unk60;
    offset.x -= self->x;
    offset.z -= self->z;
    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    distance -= actor->unk520;

    if (distance <= range)
    {
        float height = actor->unk698;

        if ((!(offset.y < self->y) && offset.y - height <= self->y + height_range) || (!(self->y <= offset.y) && self->y - height_range <= offset.y))
        {
            return 1;
        }
    }

    return 0;
}

struct Battle3ACC50Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle3ACC50Object
{
    float unk00;
    float unk04;

    float get_unk04() const
    {
    return unk04;
    }

    float unk08;
};

/**
 * @brief Test whether a point is within a distance of an actor. The actor counts as an upright cylinder.
 * @param point Point to test.
 * @param actor Actor to test.
 * @param distance Largest distance from the cylinder.
 * @return One when the point is near the actor.
 */
u8 battle_point_near_actor(Battle3ACC50Object* point, Battle3ACC50Object2* actor, float distance)
{
    FieldVec4A offset = actor->unk60;
    offset.x -= point->unk00;
    offset.z -= point->unk08;
    float gap = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
    gap -= actor->unk520;

    if (gap <= distance)
    {
        float height = actor->unk698;

        if ((!(offset.y < point->unk04) && offset.y - height <= point->unk04 + distance) ||
            (!(point->unk04 <= offset.y) && point->unk04 - distance <= offset.y))
        {
            return 1;
        }
    }

    return 0;
}

class LibTransform;

class BattleEnemyActor;

struct Battle272C90Object;
struct Battle3AD010Object;
struct Battle3AD010Object3;
class Battle3AD010Object5;
struct Battle3AD110Object3;
struct Battle3AD110Object4;
struct Battle3AD110Object5;

u8 func_0045BD20(void* object0, void* object1, void* object2);

float func_004CCBE0(void* object0, void* object1);

class Battle3ACD10Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Start a sequence at a transform.
 * @param self Transform the sequence follows, or null.
 * @param data Sequence data.
 * @param owns_transform Nonzero to delete the transform with the sequence.
 * @return The sequencer, or null if it could not start.
 */
BattleSequencer* start_transform_sequencer(Battle3ACD10Object2* self, void* data, s32 owns_transform)
{
    if (data == 0)
    {
        if (owns_transform != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
        return 0;
    }

    BattleSequencer* sequencer = (BattleSequencer*)operator new(0x204, 0);

    if (sequencer != 0)
    {
        sequencer = (BattleSequencer*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);

        if (self != 0)
        {
            sequencer->transform = (LibTransform*)self;
            sequencer->owns_transform = owns_transform;
        }
        else
        {
            sequencer->transform = 0;
            sequencer->owns_transform = 0;
        }

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, sequencer) == 0)
        {
            delete sequencer;

            sequencer = 0;
            FlushCache(0);
        }
    }
    else
    {
        if (owns_transform != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
    }

    return sequencer;
}

struct Battle3ACE50ObjectBase
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
    u8 unk1fd[0x3];
};

class Battle3ACE50Object : public Battle3ACE50ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Start a sequence at an actor.
 * @param self Actor to work on.
 * @param data Sequence data.
 * @return The sequencer, or null if it could not start.
 */
void* start_actor_sequencer(BattleEnemyActor* self, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    Battle3ACE50Object* sequencer = (Battle3ACE50Object*)operator new(0x204, 0);

    if (sequencer != 0)
    {
        sequencer = (Battle3ACE50Object*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);

        if (self != 0)
        {
            sequencer->unk0c = (s32)self->sound_emitter;
            sequencer->unk1fc = 0;
        }
        else
        {
            sequencer->unk0c = 0;
            sequencer->unk1fc = 0;
        }

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, (BattleSequencer*)sequencer) == 0)
        {
            if (sequencer != 0)
            {
                sequencer->func_slot0C(1);
            }

            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

/**
 * @brief Create a sequencer for an actor and add it to the sequencer manager.
 * @param actor Actor the commands work on.
 * @param data Sequence data. Null creates nothing.
 * @return The sequencer, or null when there is no data or no free slot.
 */
BattleSequencer* battle_start_sequencer(void* actor, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    BattleSequencer* sequencer = (BattleSequencer*)operator new(0x204, 0);

    if (sequencer != 0)
    {
        sequencer = (BattleSequencer*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);
        sequencer->actor = (s32)actor;

        if (add_sequencer((Battle262920Object*)g_battle->app->sequencers, sequencer) == 0)
        {
            delete sequencer;

            sequencer = 0;
            FlushCache(0);
        }
    }

    return sequencer;
}

struct Battle3AD010Object4
{
    u8 unk00[0x3E4];
    Battle3AD010Object* unk3e4;
};

struct Battle3AD010Object
{
    u8 unk00[0xA80];
    Battle3AD010Object5* unka80;
};

class Battle3AD010Object5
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

    virtual s32 func_slot30();
};

struct Battle3AD010Object2
{
    u8 unk00[0x4];
    s32 unk04;
    Battle3AD010Object3* unk08;
};

struct Battle3AD010Object3
{
    s64 unk00;
};

/**
 * @brief Report whether an emitter still shows particles.
 * @param self Emitter to test, or null.
 * @return One if a particle is alive, zero otherwise.
 */
s32 has_emitter_particles(Battle3AD010Object4* self)
{
    if (self != 0)
    {
        Battle3AD010Object* particles = self->unk3e4;

        if (particles != 0)
        {
            Battle3AD010Object2* cells = (Battle3AD010Object2*)particles->unka80->func_slot30();

            if (cells != 0)
            {
                s32 count = cells->unk04;
                Battle3AD010Object3* cell = cells->unk08;
                s32 index = 0;

                if (0 < count)
                {
                loop_4:

                    if (cell->unk00 != 0)
                    {
                        return 1;
                    }

                    index++;
                    cell++;

                    if (index >= count)
                    {
                        goto block_8;
                    }

                    goto loop_4;
                }
            }
        }
    }

block_8:
    return 0;
}

/**
 * @brief Copy data into a new block. The copy starts at the first address in the block that is a multiple of 128.
 * @param data Data to copy.
 * @param size Size of the data in bytes.
 * @return The new block, or zero when memory ran out.
 */
s32 battle_copy_aligned(s32 data, s32 size)
{
    s32 copy = (s32) operator new[](size + 0x80, 0);

    if (copy != 0)
    {
        memcpy((void*)((copy + 0x7F) & ~0x7F), (void*)data, size);
    }

    return copy;
}

struct Battle3AD110Object2
{
    Battle3AD110Object3* unk00;
    Battle3AD110Object4* unk04;
    Battle3AD110Object5* unk08;
    s32 unk0c;
    float unk10;
    float unk14;
    float unk18;
    u8 unk1c;
};

struct Battle3AD110Object4
{
    FieldVec4A unk00;
};

struct Battle3AD110Object3
{
    FieldVec4A unk00;
};

struct Battle3AD110Object5
{
    FieldVec4A unk00;
};

/**
 * @brief Walk along a ray and store the first hit point and its distance. The distance is minus one when nothing was hit.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray(Battle3AD110Object2* query)
{
    float length;
    float step_length;
    void* ground_shape;
    s32 caster;
    s32 hit_actor;
    float distance;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A end;
    FieldVec4A next_position;
    FieldVec4A hits[2];
    s32 has_hit;
    BattleState* battle = g_battle;
    direction = query->unk04->unk00;
    position = query->unk00->unk00;
    ground_shape = (void*)(s32)battle->app->stage_holder->stage->ground;
    g_shape_test_mask = 1;
    g_second_shape_test_mask = 1;
    step_length = query->unk14;
    length = query->unk10;

    if (step_length == 0.0f)
    {
        step_length = 100.0f;
    }

    if (query->unk1c == 0)
    {
        vu0_move_along_xyz_vf2(&end, &position, &direction, length);

        if ((bool)!func_0045BD20(ground_shape, &position, &end))
        {
            query->unk18 = -1.0f;
            return;
        }
    }

    caster = query->unk0c;
    s32 step_count = (s32)(length / step_length);

    for (s32 i = 0; i < step_count; i++)
    {
        vu0_move_along_xyz_vf2(&next_position, &position, &direction, step_length);

        if (query->unk1c)
        {
            has_hit =
                find_actor_on_segment((Battle272C90Object*)(g_battle->app->characters), (void*)caster, &position, &next_position, &hit_actor, 0, 1, -1) & 0xFF;

            if (has_hit == 0)
            {
                has_hit = func_0045BD20(ground_shape, &position, &next_position) & 0xFF;
            }
        }
        else
        {
            has_hit = func_0045BD20(ground_shape, &position, &next_position) & 0xFF;
        }

        if (has_hit != 0)
        {
            if (func_0045DCC0(hits) > 1)
            {
                s32 nearest_hit = find_nearest_point(query->unk00, hits, 2, &distance);
                query->unk08->unk00 = hits[nearest_hit];
                query->unk18 = distance;
                return;
            }

            vu0_load_bounds_vf1_vf2(query->unk00, &hits[0]);
            query->unk08->unk00 = hits[0];
            vu0_sub_xyz_vf2_vf2_vf1_mul_xyz_vf2_vf2_vf2();
            vu0_link_ones_vf25();
            vu0_adday_x_acc_vf2_vf2y_maddz_x_vf2_vf25_vf2z_sqrt_q_vf2x();
            vu0_link_wait_q();
            vu0_addq_x_vf2_vf0_q();
            query->unk18 = vu0_get_vf2();
            return;
        }

        position = next_position;
    }

    query->unk18 = -1.0f;
}

/**
 * @brief Trace a ray with the stack on the scratchpad.
 * @param query Ray with start, direction, length and step.
 */
void trace_battle_ray_on_scratchpad(void* query)
{
    u32 stack = ee_use_scratchpad_stack();
    trace_battle_ray((Battle3AD110Object2*)query);
    ee_restore_stack(stack);
}

struct Battle3AD3C0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    float unk10;
    float unk14;
    float unk18;
    s8 unk1c;
    u8 unk1d[0x3];
};

/**
 * @brief Follow a ray until it hits something.
 * @param self Start of the ray.
 * @param direction Direction of the ray.
 * @param hit_point Receives the position of the hit.
 * @param hits_actors Nonzero to stop at actors too.
 * @param ignored_actor Actor the ray passes through, or null.
 * @param uses_scratchpad Nonzero to allow the fast stack.
 * @param length Longest distance.
 * @param step Distance between two tests.
 * @return Distance to the hit, or minus one if nothing was hit.
 */
float cast_battle_ray(void* self, void* direction, void* hit_point, s32 hits_actors, void* ignored_actor, s32 uses_scratchpad, float length, float step)
{
    Battle3AD3C0Object query;
    s32 flags;
    query.unk00 = (s32)self;
    query.unk10 = length;
    query.unk04 = (s32)direction;
    query.unk14 = step;
    query.unk08 = (s32)hit_point;
    query.unk0c = (s32)ignored_actor;
    query.unk1c = hits_actors != 0;

    if (uses_scratchpad != 0 && (flags = g_battle->unk2c, g_battle->unk2c_bits.bit3 == 0))
    {
        g_battle->unk2c_bits.bit3 = 1;
        trace_battle_ray_on_scratchpad(&query);
        g_battle->unk2c_bits.bit3 = 0;
    }
    else
    {
        trace_battle_ray((Battle3AD110Object2*)&query);
    }

    return query.unk18;
}

struct Battle3AD460Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[1];
};

struct Battle3AD460Object2
{
    u8 unk00[0x60];
    u8 unk60[1];
};

/**
 * @brief Get the angle between where an actor looks and where another object is, seen from above.
 * @param self Actor that looks.
 * @param other Object to look at.
 * @return Angle in radians.
 */
float battle_get_angle_to(Battle3AD460Object* self, Battle3AD460Object2* other)
{
    FieldVec4A facing;
    FieldVec4A direction;
    func_004CCBE0(self->unk90, &facing);
    vu0_horizontal_difference_xyz(&direction, other->unk60, self->unk60);
    func_004CF5E0(&direction);
    return func_004CD010(facing.x * direction.x + facing.y * direction.y + facing.z * direction.z);
}

struct Battle3AD4F0Object
{
    float unk00;
};

/**
 * @brief Find the point that is closest to a position.
 * @param self Position to start from.
 * @param points Points to compare.
 * @param count Number of points.
 * @param distance Receives the distance to the point, or null.
 * @return Index of the point.
 */
s32 find_nearest_point(void* self, void* points, s32 count, void* distance)
{
    void* point = points;

    if (count <= 1)
    {
        return 0;
    }

    s32 nearest_index = 0;
    float nearest_distance = 1000000.0f;
    vu0_load_vf30(self);
    s32 index = 0;

    while (index < count)
    {
        vu0_load_vf31(point);
        vu0_sub_xyz_vf31_vf31_vf30();
        point = (u8*)point + 0x10;
        vu0_mul_xyz_vf31_vf31_vf31();
        vu0_link_ones_vf25();
        vu0_adday_x_acc_vf31_vf31y_maddz_x_vf31_vf25_vf31z_sqrt_q_vf31x();
        vu0_link_wait_q();
        vu0_addq_x_vf31_vf0_q();
        float point_distance = vu0_get_vf31();

        if (point_distance < nearest_distance)
        {
            nearest_distance = point_distance;
            nearest_index = index;
        }

        index++;
    }

    if (distance != 0)
    {
        ((Battle3AD4F0Object*)distance)->unk00 = nearest_distance;
    }

    return nearest_index;
}

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle2440D0Object3;
struct Battle270480Object4;
struct Battle270810Object6;
struct Battle3AE2A0Object2;
struct Battle3AE2A0Object3;
struct Battle3AE2A0Object4;
struct Battle3AE2A0Object5;
class Battle3AF290Object4;
class Battle3AF3F0Object;
struct Battle3AFB60Object;
struct Battle3B3C00Object2;
struct CachedDescriptorF2520;
extern u8 D_16F230[];

/**
 * @brief Get the height of the ground below a position.
 * @param self Position to start from.
 * @return Height of the ground, or zero outside the stage.
 */
float get_ground_height(void* self)
{
    LibHeightGridTransform* object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    LibVector4 local;
    LibVector4 translation;
    LibVector4 scales;

    if (!object->matrix_ready)
    {
        object->update_transform_matrix();
    }

    func_004CEFD0((void*)object->get_transform_matrix(), &world_to_local);
    LibHeightGrid* grid = object->grid;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    vu0_dot_matrix_rows(&world_to_local, self, &local);

    if (local.x < min_x || !(local.x < max_x) || local.z < min_z || !(local.z < max_z))
    {
        return 0.0f;
    }

    float cell_width = grid->cell_width;
    float cell_depth = grid->cell_depth;
    s32 column = (local.x - min_x) / cell_width;
    s32 row = (local.z - min_z) / cell_depth;
    s32 left = min_x + (float)(column * grid->cell_width);
    s32 top = min_z + (float)(row * grid->cell_depth);
    // TODO: Neither offset inside the cell is read.
    float offset_x = local.x - left;
    float offset_z = local.z - top;
    const float* row0 = object->transform.m[0];
    const float* row1 = object->transform.m[1];
    const float* row2 = object->transform.m[2];
    translation.x = row0[3];
    translation.y = row1[3];
    translation.z = row2[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&object->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    s16* heights = object->grid->heights;
    s16 height = heights[column + row * grid->stride];

    if ((s16)height == LIB_HEIGHT_GRID_HOLE)
    {
        return translation.y;
    }

    float base = translation.y;
    float scale = scales.y;
    float level = height;
    level *= scale;
    return base + level;
}

/**
 * @brief Move a list of points to the height of the ground.
 * @param self Not used.
 * @param points Points to move.
 * @param count Number of points.
 * @param mode Zero to replace the height, one to add the ground to it, two to subtract the ground from it.
 */
void set_points_on_ground(void* self, LibVector4* points, s32 count, u8 mode)
{
    LibHeightGridTransform* object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    LibVector4 translation;
    LibVector4 scales;

    if (!object->matrix_ready)
    {
        object->update_transform_matrix();
    }

    func_004CEFD0((void*)object->get_transform_matrix(), &world_to_local);
    const float* row0 = object->transform.m[0];
    const float* row1 = object->transform.m[1];
    const float* row2 = object->transform.m[2];
    translation.x = row0[3];
    translation.y = row1[3];
    translation.z = row2[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(&object->transform);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);

    LibHeightGrid* grid = object->grid;
    s16* heights = object->grid->heights;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    s32 left = min_x;
    s32 top = min_z;
    s32 cell_width = grid->cell_width;
    s32 cell_depth = grid->cell_depth;
    s32 stride = grid->stride;
    float width = cell_width;
    float depth = cell_depth;
    float inverse_width = 1.0f / width;
    float inverse_depth = 1.0f / depth;
    float inverse_area = inverse_width * inverse_depth;
    LibMatrix44Value* rows = &world_to_local;
    vu0_particle_load_force(self);
    vu0_particle_load_color(rows);
    vu0_load_vf7_vf8_vf9_at_10(rows);

    for (s32 i = 0; i < count; i++)
    {
        LibVector4 local;
        LibVector4* target;
        s16 near_left;
        s32 row;
        s32 cell;
        s16 near_right;
        s32 other;
        s16 far_left;
        s32 column;
        float height;
        s16 far_right;
        target = &local;
        vu0_load_vf1(points);
        vu0_add_xz_vf1_vf1_vf10();
        vu0_set_vf31_one();
        vu0_battle_step97();
        vu0_store_vf5(target);

        if (min_x <= local.x && local.x < max_x && min_z <= local.z && local.z < max_z)
        {
            column = inverse_width * (local.x - min_x);
            row = inverse_depth * (local.z - min_z);
            cell = left + column * cell_width;
            other = top + row * cell_depth;
            column += row * stride;
            near_left = heights[column];
            column++;
            float offset_x = local.x - (float)cell;
            near_right = heights[column];
            column += stride;
            far_right = heights[column];
            column--;
            far_left = heights[column];
            float offset_z = local.z - (float)other;

            if (near_left == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_right < LIB_HEIGHT_GRID_HOLE)
                {
                    near_left = near_right;
                }
                else if (far_left < LIB_HEIGHT_GRID_HOLE)
                {
                    near_left = far_left;
                }
            }

            if (near_right == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_left < LIB_HEIGHT_GRID_HOLE)
                {
                    near_right = near_left;
                }
                else if (far_right < LIB_HEIGHT_GRID_HOLE)
                {
                    near_right = far_right;
                }
            }

            if (far_left == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_left < LIB_HEIGHT_GRID_HOLE)
                {
                    far_left = near_left;
                }
                else if (far_right < LIB_HEIGHT_GRID_HOLE)
                {
                    far_left = far_right;
                }
            }

            if (far_right == LIB_HEIGHT_GRID_HOLE)
            {
                if (near_right < LIB_HEIGHT_GRID_HOLE)
                {
                    far_right = near_right;
                }
                else if (far_left < LIB_HEIGHT_GRID_HOLE)
                {
                    far_right = far_left;
                }
            }

            s32 near_pair = near_left << 16 | near_right;
            s32 far_pair = far_left << 16 | far_right;

            if (near_pair != 0x7FFF7FFF && far_pair != 0x7FFF7FFF)
            {
                float near_left_height = near_left;
                float near_right_height = near_right;
                float far_left_height = far_left;
                float far_right_height = far_right;
                float rest_x = width - offset_x;
                float rest_z = depth - offset_z;
                float total = inverse_area * (near_left_height * (rest_x * rest_z) + near_right_height * (offset_x * rest_z) +
                                              far_left_height * (rest_x * offset_z) + far_right_height * (offset_x * offset_z));
                height = translation.y + total * scales.y;
            }
            else
            {
                height = translation.y;
            }
        }
        else
        {
            height = 0.0f;
        }

        switch (mode)
        {
        case 0:
            points->y = height;
            break;
        case 1:
            points->y += height;
            break;
        case 2:
            points->y -= height;
            break;
        }

        points++;
    }
}

struct Battle3ADD30Object
{
    FieldVec4A unk00;
};

struct Battle3ADD30Object2
{
    u8 unk00[0x10];
};

/**
 * @brief Turn a direction toward a goal.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param max_angle Largest turn.
 * @param always_turns Nonzero to turn by the full angle even past the goal.
 */
void turn_direction_toward(void* self, void* goal, Battle3ADD30Object* direction, float max_angle, s32 always_turns)
{
    FieldVec4A old_direction;
    FieldVec4A goal_direction;
    Battle3ADD30Object2 sine_cosine;
    FieldVec4A axis;
    FieldVec4A side;
    float angle;
    vu0_particle_load_radius_acceleration(goal);
    vu0_particle_load_angle_velocity(self);
    old_direction = direction->unk00;
    vu0_store_difference_vf12_vf13(&goal_direction);
    func_004CF5E0(&goal_direction);

    if (always_turns == 0)
    {
        angle = func_004CD010(old_direction.x * goal_direction.x + old_direction.y * goal_direction.y + old_direction.z * goal_direction.z);

        if (angle != 0.0f)
        {
            angle = -ee_min(angle, max_angle);
            goto block_4;
        }
    }
    else
    {
        angle = -max_angle;
    block_4:
        func_004CC2D0(angle, &sine_cosine);
        vu0_cross_xyz_unit_w(&axis, &old_direction, &goal_direction);
        vu0_cross_xyz_unit_w(&side, &old_direction, &axis);
        vu0_turn_about_axis_vf12(&side, &old_direction, &axis, axis.z * old_direction.z + (axis.x * old_direction.x + axis.y * old_direction.y));
        vu0_store_vf12(direction);
        func_004CF5E0(direction);
    }
}

/**
 * @brief Get the angle of the line from one point to another.
 * @param start First point.
 * @param end Second point.
 * @param is_vertical 1 for the angle above the ground, 0 for the angle around the up axis.
 * @return Angle in radians.
 */
float battle_get_angle_between(FieldVec4A* start, FieldVec4A* end, u8 is_vertical)
{
    float run = end->x - start->x;
    float rise = end->z - start->z;

    if (is_vertical == 1)
    {
        run = ee_sqrt_in_place(run * run + rise * rise);
        rise = end->y - start->y;
    }

    if (run == 0.0f)
    {
        run = 0.0001f;
    }

    float angle = func_00141938(rise / run);

    if (0.0f < run)
    {
        if (is_vertical == 0 && angle < 0.0f)
        {
            angle += 6.2831855f;
        }
    }
    else
    {
        angle += 3.1415927f;
    }

    return angle;
}

/**
 * @brief Turn the pitch of a direction toward a goal.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Current direction.
 * @param max_angle Largest turn in radians.
 * @return Sine of the new pitch, which is the height of the direction.
 */
float turn_pitch_toward(void* start, void* goal, void* direction, float max_angle)
{
    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    float pitch = battle_get_angle_between(&origin, (FieldVec4A*)direction, 1);
    float goal_pitch = battle_get_angle_between((FieldVec4A*)start, (FieldVec4A*)goal, 1);

    if (!(goal_pitch <= pitch))
    {
        pitch += max_angle;
        pitch = ee_min(pitch, goal_pitch);
    }
    else
    {
        pitch -= max_angle;
        pitch = ee_max(pitch, goal_pitch);
    }

    return func_004CC690(pitch);
}

/**
 * @brief Turn a direction around the up axis toward a goal. It takes the shorter way.
 * @param start Where the direction starts.
 * @param goal Point to turn to.
 * @param direction Direction to turn.
 * @param max_angle Largest turn in radians.
 */
void turn_yaw_toward(void* start, void* goal, FieldVec4A* direction, float max_angle)
{
    FieldVec4A origin;
    FieldVec4A sine_and_cosine;
    clear_vector((LibVector4*)&origin);
    float yaw = battle_get_angle_between(&origin, direction, 0);
    float goal_yaw = battle_get_angle_between((FieldVec4A*)start, (FieldVec4A*)goal, 0);

    if (!(goal_yaw <= yaw))
    {
        if (goal_yaw - yaw < 3.1415927f)
        {
            yaw += max_angle;
            yaw = ee_min(yaw, goal_yaw);
        }
        else
        {
            yaw -= max_angle;
            yaw = ee_max(yaw, goal_yaw - 6.2831855f);
        }
    }
    else if (yaw - goal_yaw < 3.1415927f)
    {
        yaw -= max_angle;
        yaw = ee_max(yaw, goal_yaw);
    }
    else
    {
        yaw += max_angle;
        goal_yaw += 6.2831855f;
        yaw = ee_min(yaw, goal_yaw);
    }

    func_004CC2D0(yaw, &sine_and_cosine);
    direction->x = sine_and_cosine.z;
    direction->z = sine_and_cosine.w;
}

struct Battle3AE190Object
{
    FieldVec4A unk00;
};

/**
 * @brief Turn a direction toward a goal with separate limits for sideways and up.
 * @param self Position to start from.
 * @param goal Position to turn to.
 * @param direction Direction to change.
 * @param yaw_step Largest sideways turn.
 * @param pitch_step Largest turn up or down.
 */
void turn_direction_by_yaw_pitch(void* self, void* goal, Battle3AE190Object* direction, float yaw_step, float pitch_step)
{
    FieldVec4A new_direction = direction->unk00;
    turn_yaw_toward(self, goal, &new_direction, yaw_step);
    new_direction.y = turn_pitch_toward(self, goal, direction, pitch_step);
    func_004CF5E0(&new_direction);
    direction->unk00 = new_direction;
}
