#include "overlays/3454-00/skills/tri_funnel_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct Battle270480Object4;
struct Battle2C0E00Object5;
struct Battle2C10A0Object3;
struct Battle2C10A0Object6;
struct Battle2C1970Object;
class Battle2C1970Object3;
class Battle2C1B80Object16;
struct Battle2C1B80Object4;
class Battle2C1B80Object5;
class Battle2C1B80Object6;
struct Battle2C2A70Params;
struct Battle2C2CA0Object3;
struct Battle3ADD30Object;
class Battle3B3710Object4;
struct Battle3B4160Object;
struct Battle3B5A00Object;
struct Battle3B60D0Object2;
struct Battle3C6640Object;
struct Battle3C7DA0Object;

extern u8 D_160120[];
extern u8 D_1702F0[];
extern u8 D_170314[];

class Battle2C0E00Object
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
    u8 unkd8[0x9C];
    s32 unk174;
    s32 unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x34];
    float unk1d4;
    u8 unk1d8[0x80];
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

struct Battle2C0E00Object6
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x234];
    u8 unk290[32];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    s32 unk338;
    u8 unk33c[0x8];
    Battle2C0E00Object5* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0xD8];
    BattleIndexedData* unk470;
    Battle2B2050Object* unk474;
};

struct Battle2C0E00Object5
{
    s32 unk00[1];
};

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(Battle2C0E00Object* effect, s32 kind, s32 index)
{
    effect->unk198 = kind;
    effect->unk19c = index;
}

/**
 * @brief Shoot a laser from the bee at an actor.
 * @param self Bee.
 * @param target Actor to shoot at.
 */
void shoot_tri_funnel_laser(Battle2C0E00Object6* self, s32 target)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A angles;
    Battle2C0E00Object* new_laser = (Battle2C0E00Object*)func_00100AC0(640, 0);

    if (new_laser != 0)
    {
        new_laser = (Battle2C0E00Object*)func_003C7DA0((Battle3C7DA0Object*)new_laser);
    }

    Battle2C0E00Object* laser = new_laser;

    if (laser != 0)
    {
        laser->unk174 = target;
        laser->unk178 = self->unk338;
        ((Battle2B2F50Object2*)&laser->unkd0)->func_slot2C();
        set_origin(laser, self->unk358, self->unk35c);
        laser->unk276 = 1;
        laser->unk264 = 400.0f;
        laser->unk268 = 0x3B23D70A;
        set_hit_flash((Battle3B4160Object*)&laser->unkd0, 1, 0);
        laser->unk258 = 100.0f;
        laser->unk25c = 800.0f;
        laser->unk260 = 160.0f;
        laser->unk270 = 2;
        Battle2B2050Object* muzzle_node = self->unk474;

        if (muzzle_node->unk61 == 0)
        {
            muzzle_node->func_slot60();
        }

        position.x = muzzle_node->unk9c;
        position.y = muzzle_node->unkac;
        position.z = muzzle_node->unkbc;
        position.w = 1.0f;
        direction = self->unk2b0;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        func_004CE4C0(laser->unk90, &angles);
        vu0_move_along_xyz(&position, &position, &direction, 80.0f);
        u8 has_failed = 1;
        laser->unk60 = position;

        if (laser->func_slot50(battle_get_indexed_entry(self->unk470, 9), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), laser, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                laser->unk1d4 = self->unk394;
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

    s32 sound_slot = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

    if (sound_slot >= 0)
    {
        s32 sound = play_emitter_sound(self->unk58, 0x1A7, 0x7F, 0);
        Battle2C0E00Object5* sounds = self->unk344;

        if (sounds != 0)
        {
            sounds->unk00[sound_slot] = sound;
        }
    }
}

struct Battle2C1060Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x23C];
    u8 unk290[484];
    s32 unk474;
};

/** @brief Find the node the bee shoots from and reserve two sounds. */
void BattleTriFunnelBee::on_model_created()
{
    Battle2C1060Object* self = (Battle2C1060Object*)this;
    self->unk474 = (s32)lib_find_named_entry(self->unk50, (char*)D_3E08F0);
    allocate_sound_slots((Battle3B5AC0Object2*)self->unk290, 2);
}

struct Battle2C10A0Object2Base
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
};

struct Battle2C10A0Object2Base290
{
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    Battle2C10A0Object3* unk338;
    u8 unk33c[0x2C];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0xF2];
    u8 unk460[24];
    float unk478;
    float unk47c;
    u8 unk480;
};

struct Battle2C10A0Object2 : public Battle2C10A0Object2Base, public Battle2C10A0Object2Base290
{
};

struct Battle2C10A0Object3
{
    u8 unk00[0x10];
    Battle2C10A0Object6* unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x4EC];
    BattleActor* unkb88;
};

struct Battle2C10A0Object6
{
    u8 unk00[0x78];
    BattleActor* unk78[11];
};

class Battle2C10A0Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Get a random number from a range.
 * @param low Lowest number.
 * @param range Size of the range.
 * @return The number.
 */
static inline float random_from(float low, float range)
{
    return low + range * battle_random_unit();
}

/**
 * @brief Get a random part of the angle an object can turn in this frame.
 * @param speed Largest angle per tick.
 * @return The angle.
 */
static inline float random_turn(float speed)
{
    return speed * D_1B6688 * battle_random_unit();
}

/**
 * @brief Return true with the given chance.
 * @param chance Chance from 0 to 1.
 * @return Whether the chance came true.
 */
static inline bool is_lucky(float chance)
{
    return battle_random_unit() < chance;
}

/**
 * @brief Compare two sides.
 * @param left First side.
 * @param right Second side.
 * @return Whether they are different.
 */
static inline bool differs(u8 left, u8 right)
{
    return left != right;
}

/**
 * @brief Get the position of an object.
 * @return Its position.
 */
static inline FieldVec4A* position_of(Battle2C10A0Object2* value)
{
    return &value->unk60;
}

/**
 * @brief Set the four parts of a color.
 * @param color Color to change.
 * @param x Red.
 * @param y Green.
 * @param z Blue.
 * @param w Opacity.
 */
static inline void set_color(FieldVec4A* color, float x, float y, float z, float w)
{
    color->x = x;
    color->y = y;
    color->z = z;
    color->w = w;
}

/**
 * @brief Get the length of a vector without its height.
 * @param vector Vector to measure.
 * @return The length.
 */
static inline float ground_length(const FieldVec4A& vector)
{
    float x = vector.x;
    float z = vector.z;
    return ee_sqrt(x * x + z * z);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the bee.
 *
 * It flies around its owner and shoots a laser at the target now and then. When its time is over it flies away and fades.
 *
 */
void BattleTriFunnelBee::update()
{
    Battle2C10A0Object2* self = (Battle2C10A0Object2*)this;
    FieldVec4A direction;

    if (g_battle->status->phase > 5 || self->unk480 != 0)
    {
        if (self->unk36c != 1)
        {
            self->unk36c = 1;
            self->unk368 = 0.0f;
            get_departure_point((s32)self->unk460, (s32)((Battle2C10A0Object2Base290*)self), (s32)position_of(self), 2000.0f, random_from(400.0f, 600.0f));
        }
    }

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    float time = self->unk368;
    self->unk368 = time + D_1B6688;

    switch (self->unk36c)
    {
    case 0:
        self->unk478 += D_1B6688;

        if (self->unk478 >= 35.0f)
        {
            bool fired = false;

            if (self->unk478 >= 75.0f || is_lucky(0.02f))
            {
                BattleActor* target;

                if (func_003AC860((BattleActor*)self->unk338) != 0 && g_battle->unk2c_bits.is_versus == 0)
                {
                    target = g_battle->app->kernel->targets;
                }
                else
                {
                    target = self->unk338->unkb88;
                }

                if (target != 0)
                {
                    FieldVec4A start = self->unk60;
                    FieldVec4A offset = target->position;
                    offset.x -= start.x;
                    offset.z -= start.z;

                    if (ground_length(offset) - target->radius <= 800.0f)
                    {
                        const FieldVec4A* position = &target->position;
                        direction = *position;
                        float height = target->height;
                        direction.y -= 0.5f * height;
                        vu0_subtract_xyz(&direction, &direction, &start);
                        func_004CF5E0(&direction);
                        self->unk2b0 = direction;
                        shoot_tri_funnel_laser((Battle2C0E00Object6*)self, (s32)target);
                        self->unk478 = 0.0f;
                        fired = true;
                    }
                }
                else
                {
                    Battle2C10A0Object3* owner = self->unk338;
                    Battle2C10A0Object6* party = owner->unk10;
                    s32 side = battle_get_side((BattleActor*)owner, owner) & 0xFF;

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        BattleActor* other = party->unk78[i];

                        if (!battle_actor_is_down(other) && !is_out_of_battle((const BattleObjectB84*)other) &&
                            differs(battle_get_side(other, self->unk338), side))
                        {
                            target = other;
                            break;
                        }
                    }

                    if (target == 0)
                    {
                        target = (BattleActor*)owner;
                    }
                }
            }

            if (!fired)
            {
                FieldVec4A goal;
                FieldVec4A origin = self->unk60;
                goal = self->unk338->unk60;
                float height = self->unk338->unk698;
                goal.y -= 100.0f + height;
                FieldVec4A away;
                away.x = goal.x - origin.x;
                away.z = goal.z - origin.z;
                away.y = 0.0f;
                func_004CF5E0(&away);
                goal.x += 400.0f * away.x;
                goal.z += 400.0f * away.z;
                direction = self->unk2b0;
                float turn = random_turn(0.20943952f);
                turn_direction_by_yaw_pitch(&self->unk60, &goal, (Battle3AE190Object*)&direction, turn, turn);
                self->unk2b0 = direction;
                FieldVec4A moved;
                const FieldVec4A* place = &self->unk60;
                vu0_move_along_xyz(&moved, place, &direction, 15.0f * D_1B6688);
                self->unk60 = moved;
            }

            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
        }

        if (time >= self->unk47c)
        {
            self->unk36c = 1;
            self->unk368 = 0.0f;
            get_departure_point((s32)self->unk460, (s32)((Battle2C10A0Object2Base290*)self), (s32)position_of(self), 2000.0f, random_from(400.0f, 600.0f));
        }

        break;
    case 1:
        FieldVec4A heading = self->unk2b0;
        float step = 0.08726646f * D_1B6688;
        turn_direction_by_yaw_pitch(&self->unk60, self->unk460, (Battle3AE190Object*)&heading, step, step);
        self->unk2b0 = heading;
        FieldVec4A rotation;
        clear_vector((LibVector4*)&rotation);
        func_004CEE30(&rotation, &heading, 0.0f);
        func_004CE4C0(self->unk90, &rotation);
        const FieldVec4A* place2 = &self->unk60;
        const FieldVec4A* direction2 = &heading;
        vu0_move_along_xyz(&self->unk60, place2, direction2, 15.0f * D_1B6688);

        switch (self->unk36d)
        {
        case 0:
            if (time >= 30.0f)
            {
                set_model_render_mode((Battle270480Object4*)self, 2);
                self->unk36d = 1;
                self->unk368 = 0.0f;
            }

            break;
        case 1:
            FieldVec4A color;
            set_color(&color, 1.0f, 1.0f, 1.0f, ee_max(1.0f - 0.033333335f * time, 0.0f));
            battle_effect_body_set_color((Battle270810Object6*)self, &color);

            if (time >= 30.0f)
            {
                ((Battle2C10A0Object4*)self->unk290)->func_slot0C();
            }

            break;
        }

        break;
    }
}
#pragma pop

/** @brief Destroy the object. */
BattleTriFunnelBee::~BattleTriFunnelBee()
{
}

struct Battle2C1970Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0x4];
    Battle2C1970Object* unk34;
    float unk38;
};

struct Battle2C1970Object
{
    u8 unk00[0x58];
    Battle2C1970Object3* unk58;
};

class Battle2C1970Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* object0);

    u8 unk04[0x1C];
    FieldVec4A unk20;
};

/**
 * @brief Let a bomb of the ball fall.
 * @param self Bomb.
 * @return Nonzero once it has reached the ground, or if it has no model.
 */
s32 update_tri_funnel_bomb(Battle2C1970Object2* self)
{
    Battle2C1970Object* model = self->unk34;

    if (model != 0)
    {
        FieldVec4A position = model->unk58->unk20;
        FieldVec4A direction = self->unk20;
        float seconds = 0.016666668f * self->unk38;
        float step = 5.0f * g_frame_ticks;
        position.x += direction.x * step;
        position.y += 50.0f * seconds * seconds;
        position.z += direction.z * step;
        self->unk10 = position;
        self->unk34->unk58->func_slot20(&position);
        self->unk38 += g_frame_ticks;
        float ground = get_ground_height(&position);

        if (position.y < ground)
        {
            self->unk10.y = ground;
            return 0;
        }
    }

    return 1;
}

class Battle2C1A90Object
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Delete the model of the bomb. */
BattleTriFunnelBomb::~BattleTriFunnelBomb()
{
    Battle2C1A90Object* model = (Battle2C1A90Object*)this->model;

    if (model != 0)
    {
        model->func_slot08(1);
    }

    this->model = 0;
    FlushCache(0);
}

/** @brief Find the node of the ball that its bombs belong to. */
void BattleTriFunnelBall::on_model_created()
{
    NestedWordResultOwnertext_002BF510* self = (NestedWordResultOwnertext_002BF510*)this;
    self->unk474 = func_473390(self->unk50, D_3E08F0);
}

struct Battle2C1B80Object2Base
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
};

struct Battle2C1B80Object2Base290
{
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0x26];
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC2];
    u8 unk460[16];
    void* unk470;
    u8 unk474[0x4];
    float unk478;
    float unk47c;
    u8 unk480;
    u8 unk481[0xF];
    FieldVec4A unk490;
    Battle2C1B80Object5* unk4a0;
};

struct Battle2C1B80Object2 : public Battle2C1B80Object2Base, public Battle2C1B80Object2Base290
{
};

struct Battle2C1B80Object4
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

class Battle2C1B80Object5
{
public:
    virtual void func_slot08(s32 value0);

    Battle2C1B80Object5* unk04;
    Battle2C1B80Object5* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    FieldVec4A unk20;
    BattleActor* unk30;
    Battle2C1B80Object6* unk34;
    s32 unk38;
    s32 unk3c;
};

class Battle2C1B80Object6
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

    virtual s32 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x54];
    Battle2C1B80Object16* unk58;
    u8 unk5c[0x74];
    u8 unkd0[24];
    s32 unke8;
};

struct Battle2C1B80Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

class Battle2C1B80Object16
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(void* object0);
};

class Battle2C1B80Object7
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
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
};

class Battle2C1B80Object9
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

struct Battle2C1B80Object5Layout
{
    void* unk00;
    Battle2C1B80Object5* unk04;
    Battle2C1B80Object5* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    FieldVec4A unk20;
    BattleActor* unk30;
    Battle2C1B80Object6* unk34;
    s32 unk38;
    s32 unk3c;
};

struct Battle2C1B80Object6Layout
{
    void* unk00;
    u8 unk04[0x54];
    Battle2C1B80Object16* unk58;
    u8 unk5c[0x74];
    u8 unkd0[24];
    void* unke8;
    u8 unkec[0x134];
};

struct Battle2C1B80Object7Layout
{
    void* unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    void* unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    BattleActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
};

struct Battle2C1B80Object5LayoutInit : Battle2C1B80Object5Layout
{
    Battle2C1B80Object5LayoutInit()
    {
    }

    ~Battle2C1B80Object5LayoutInit();
};

struct Battle2C1B80Object5LayoutMade : Battle2C1B80Object5LayoutInit
{
    Battle2C1B80Object5LayoutMade()
    {
    unk00 = D_15BE40;
    unk00 = D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = D_160120;
    unk34 = 0;
    unk38 = 0;
    }
};

struct Battle2C1B80Object6LayoutInit2 : Battle2C1B80Object6Layout
{
    Battle2C1B80Object6LayoutInit2()
    {
    construct_battle_model_object(this);
    }

    ~Battle2C1B80Object6LayoutInit2();
};

struct Battle2C1B80Object6LayoutMade2 : Battle2C1B80Object6LayoutInit2
{
    Battle2C1B80Object6LayoutMade2()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = D_16F5E0;
    unke8 = D_16F600;
    }
};

struct Battle2C1B80Object7LayoutInit5 : Battle2C1B80Object7Layout
{
    Battle2C1B80Object7LayoutInit5()
    {
    (s32) func_003B3430(this);
    }

    ~Battle2C1B80Object7LayoutInit5();
};

struct Battle2C1B80Object7LayoutMade5 : Battle2C1B80Object7LayoutInit5
{
    Battle2C1B80Object7LayoutMade5()
    {
    unk00 = D_1702F0;
    unk2a8 = D_170314;
    }
};

/**
 * @brief Store which attack an effect belongs to.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Attack or ability number.
 */
static inline void set_origin(Battle2C1B80Object7* effect, s32 kind, s32 index)
{
    effect->unk358 = kind;
    effect->unk35c = index;
}

/**
 * @brief Get the position of an object.
 * @return Its position.
 */
static inline FieldVec4A* position_of(Battle2C1B80Object2* value)
{
    return &value->unk60;
}

/**
 * @brief Get a sine wave that repeats once per second.
 * @param time Time in ticks.
 * @return Value from -1 to 1.
 */
static inline float wave(float time)
{
    s32 rounds = 0.016666668f * time;
    return func_004CC690(0.10471976f * (time - 60.0f * rounds));
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the ball and its bombs.
 *
 * It bobs above the target and drops bombs, which explode on the ground. When its time is over it flies away. With a small chance it drops four bombs at once
 * then.
 *
 */
void BattleTriFunnelBall::update()
{
    Battle2C1B80Object2* self = (Battle2C1B80Object2*)this;
    FieldVec4A base_position;
    FieldVec4A direction;
    FieldVec4A goal;
    FieldVec4A offset;
    FieldVec4A bomb_direction;
    FieldVec4A zero;
    FieldVec4A bomb_direction2;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A color;
    FieldVec4A angles;
    FieldVec4A flat_direction;
    Battle2C1B80Object11 size;
    Battle2C1B80Object11 size2;
    BattleActor* target;

    if (g_battle->status->phase > 5 || self->unk480 != 0)
    {
        if (self->unk36c != 1)
        {
            self->unk36c = 1;
            self->unk368 = 0.0f;
            get_departure_point((s32)((void*)self->unk460), (s32)((void*)((Battle2C1B80Object2Base290*)self)), (s32)((void*)(position_of(self))),
                                (random_from(400.0f, 1000.0f)), (float)1000.0f);
        }
    }

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);
        float time = self->unk368;
        self->unk368 = time + D_1B6688;
        base_position = self->unk490;
        direction = self->unk2b0;

        switch (self->unk36c)
        {
        case 0:
            if (func_003AC860(self->unk338) != 0 && g_battle->unk2c_bits.is_versus == 0)
            {
                target = g_battle->app->kernel->targets;
            }
            else
            {
                target = self->unk338->target;
            }

            bool has_target = 1;

            if (target == 0)
            {
                BattleActor* owner = self->unk338;
                Battle2C1B80Object4* characters = (Battle2C1B80Object4*)owner->owner;
                s32 side = battle_get_side(owner, owner) & 0xFF;
                s32 i = 0;

                while (i < 0xB)
                {
                    BattleActor* other = characters->unk78[i];

                    if (!battle_actor_is_down(other) && !is_out_of_battle((const BattleObjectB84*)other) && differs(battle_get_side(other, self->unk338), side))
                    {
                        target = other;
                        break;
                    }

                    i++;
                }

                if (target == 0)
                {
                    target = self->unk338;
                }

                has_target = 0;
            }

            goal = target->position;
            float height = target->height;
            goal.y -= 100.0f + height;
            turn_direction_toward((void*)&self->unk60, (void*)&goal, (Battle3ADD30Object*)&direction,
                                  (D_1B6688 * (0.08726646f + 0.05235988f * battle_random_fraction())), (s32)0);
            self->unk2b0 = direction;
            const void* current_position = &self->unk60;
            vu0_move_along_xyz(&base_position, current_position, &direction, 10.0f * D_1B6688);

            if (goal.y <= base_position.y)
            {
                direction.y = -0.1f;
                func_004CF5E0(&direction);
                self->unk2b0 = direction;
            }

            self->unk478 += D_1B6688;

            if (!(self->unk478 < 60.0f) || (!(self->unk478 < 25.0f) && is_lucky(0.02f)))
            {
                const FieldVec4A* position = &target->position;
                offset = *position;
                offset.x -= base_position.x;
                offset.z -= base_position.z;

                if (ee_sqrt(offset.x * offset.x + offset.z * offset.z) <= 350.0f && has_target)
                {
                    Battle2C1B80Object5* bomb = (Battle2C1B80Object5*)new (0) Battle2C1B80Object5LayoutMade;

                    if (bomb != 0)
                    {
                        bomb_direction = direction;
                        bomb_direction.y = 0.0f;
                        func_004CF5E0(&bomb_direction);
                        bomb->unk20 = bomb_direction;
                        bomb->unk30 = target;
                        bomb->unk10 = base_position;
                        bomb->unk3c = battle_get_indexed_entry((BattleIndexedData*)self->unk470, (s32)5);
                        Battle2C1B80Object6* bomb_model = (Battle2C1B80Object6*)new (0) Battle2C1B80Object6LayoutMade2;

                        if (bomb_model != 0 && bomb_model->func_slot50(bomb->unk3c, 0, 0) != 0)
                        {
                            bomb->unk34 = bomb_model;
                            size.unk00 = 0x3EAAAAAB;
                            size.unk0c = 1.0f;
                            size.unk04 = 0x3EAAAAAB;
                            size.unk08 = 0x3EAAAAAB;
                            bomb_model->unk58->func_slot44(&size);
                            bomb_model->unk58->func_slot20(&bomb->unk10);
                        }

                        Battle2C1B80Object5* first_bomb = self->unk4a0;

                        if (first_bomb != 0)
                        {
                            first_bomb->unk04 = bomb;
                            bomb->unk08 = self->unk4a0;
                        }

                        self->unk4a0 = bomb;
                        self->unk478 = 0.0f;
                    }
                }
            }

            if (!(time < self->unk47c))
            {
                self->unk36c = 1;
                self->unk368 = 0.0f;
                get_departure_point((s32)((void*)self->unk460), (s32)((void*)((Battle2C1B80Object2Base290*)self)), (s32)((void*)(position_of(self))),
                                    (random_from(400.0f, 1000.0f)), (float)1000.0f);

                if ((battle_random() & 0xFFFF) <= 640 && has_target)
                {
                    clear_vector((LibVector4*)&zero);
                    s32 j = 0;

                    while (j < 4)
                    {
                        Battle2C1B80Object5* bomb2 = (Battle2C1B80Object5*)new (0) Battle2C1B80Object5LayoutMade;

                        if (bomb2 != 0)
                        {
                            bomb_direction2 = direction;
                            float angle = battle_get_angle_between(&zero, &bomb_direction2, (s32)0);
                            angle += 1.5707964f * j;
                            func_004CC2D0(angle, &sine_cosine);
                            bomb_direction2.y = 0.0f;
                            bomb_direction2.x = sine_cosine.unk08;
                            bomb_direction2.z = sine_cosine.unk0c;
                            func_004CF5E0(&bomb_direction2);
                            bomb2->unk20 = bomb_direction2;
                            bomb2->unk30 = target;
                            bomb2->unk10 = base_position;
                            bomb2->unk3c = battle_get_indexed_entry((BattleIndexedData*)self->unk470, (s32)5);
                            Battle2C1B80Object6* bomb_model2 = (Battle2C1B80Object6*)new (0) Battle2C1B80Object6LayoutMade2;

                            if (bomb_model2 != 0 && bomb_model2->func_slot50(bomb2->unk3c, 0, 0) != 0)
                            {
                                bomb2->unk34 = bomb_model2;
                                size2.unk00 = 0x3EAAAAAB;
                                size2.unk0c = 1.0f;
                                size2.unk04 = 0x3EAAAAAB;
                                size2.unk08 = 0x3EAAAAAB;
                                bomb_model2->unk58->func_slot44(&size2);
                                bomb_model2->unk58->func_slot20(&bomb2->unk10);
                            }

                            Battle2C1B80Object5* first_bomb2 = self->unk4a0;

                            if (first_bomb2 != 0)
                            {
                                first_bomb2->unk04 = bomb2;
                                bomb2->unk08 = self->unk4a0;
                            }

                            self->unk4a0 = bomb2;
                        }

                        j++;
                    }
                }
            }

            break;
        case 1:
            turn_direction_toward((void*)&self->unk60, (void*)self->unk460, (Battle3ADD30Object*)&direction, (0.08726646f * D_1B6688), (s32)0);
            self->unk2b0 = direction;
            const void* current_position2 = &self->unk60;
            vu0_move_along_xyz(&base_position, current_position2, &direction, 10.0f * D_1B6688);

            switch (self->unk36d)
            {
            case 0:
                if (!(time < 30.0f))
                {
                    set_model_render_mode((Battle270480Object4*)self, 2);
                    self->unk36d = 1;
                    self->unk368 = 0.0f;
                }

                break;
            case 1:
                set_color(&color, 1.0f, 1.0f, 1.0f, ee_max(1.0f - 0.033333335f * time, 0.0f));
                battle_effect_body_set_color((Battle270810Object6*)self, &color);

                if (!(time < 30.0f))
                {
                    self->unk39d = 1;
                }

                break;
            }

            break;
        }

        clear_vector((LibVector4*)&angles);
        flat_direction = direction;
        flat_direction.y = 0.01f;
        func_004CEE30(&angles, &flat_direction, 0.0f);
        func_004CE4C0(self->unk90, &angles);
        self->unk490 = base_position;
        float height = wave(time);
        base_position.y += 10.0f * (wave(time - D_1B6688) - height);
        self->unk60 = base_position;
        s32 bomb_count;
        Battle2C1B80Object5* current_bomb = self->unk4a0;
        bomb_count = 0;
        bool has_deleted = 0;

        while (current_bomb != 0)
        {
            Battle2C1B80Object5* next_bomb = current_bomb->unk08;
            bomb_count++;

            if (update_tri_funnel_bomb((Battle2C1970Object2*)current_bomb) != 0)
            {
                Battle2C1B80Object5* previous_bomb = current_bomb->unk04;

                if (previous_bomb != 0)
                {
                    previous_bomb->unk08 = next_bomb;
                }
                else
                {
                    self->unk4a0 = next_bomb;
                }

                if (next_bomb != 0)
                {
                    next_bomb->unk04 = previous_bomb;
                }

                if (g_battle->status->phase <= 5)
                {
                    Battle2C1B80Object7* explosion = (Battle2C1B80Object7*)new (0) Battle2C1B80Object7LayoutMade5;

                    if (explosion != 0)
                    {
                        void* record = self->unk470;
                        s32 source = battle_get_indexed_entry((BattleIndexedData*)record, (s32)8);
                        source = battle_copy_aligned(source, battle_get_indexed_entry((BattleIndexedData*)record, (s32)9) - source);
                        bool has_failed = 1;

                        if (source != 0)
                        {
                            explosion->unk394 = self->unk394;
                            explosion->unk60 = current_bomb->unk10;
                            explosion->unk334 = current_bomb->unk30;
                            explosion->unk338 = self->unk338;
                            ((Battle2B2F50Object2*)&explosion->unk290)->func_slot2C();
                            set_origin(explosion, self->unk358, self->unk35c);
                            explosion->unk458 = 0;

                            if (explosion->func_slot54(battle_get_indexed_entry((BattleIndexedData*)record, (s32)6),
                                                       battle_get_indexed_entry((BattleIndexedData*)record, (s32)7), source, 1) &
                                0xFF)
                            {
                                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, explosion, (s32)1, (s32)2);

                                if (slot >= 0)
                                {
                                    has_failed = 0;
                                    explosion->unk39a = 2;
                                    explosion->unk290 = 2;
                                    explosion->unk294 = slot;
                                }
                            }
                        }

                        if (has_failed)
                        {
                            explosion->func_slot10();
                            func_00121FE0(0);
                        }
                    }
                }

                if (current_bomb != 0)
                {
                    current_bomb->func_slot08(1);
                }

                has_deleted = 1;
            }

            current_bomb = next_bomb;
        }

        if (has_deleted)
        {
            func_00121FE0(0);
        }

        if (self->unk39d != 0 && bomb_count == 0)
        {
            ((Battle2C1B80Object9*)self->unk290)->func_slot0C();
        }
    }
}
#pragma pop

class Battle2C2970Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle2C2970Object* unk08;
};

/** @brief Destroy the object. */
BattleTriFunnelBall::~BattleTriFunnelBall()
{
    Battle2C2970Object* next;
    Battle2C2970Object* part = first_bomb;

    if (part != 0)
    {
        do
        {
            next = part->unk08;

            if (part != 0)
            {
                part->func_slot08(1);
            }

            part = next;
        } while (next != 0);
    }

    first_bomb = 0;
}

class Battle2C2A70Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual s32 func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x14];
    FieldVec4A unk30;
    FieldVec4A unk40;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    float unk60;
    u8 unk64[0xC];
    u8 unk70[64];
    u8 unkb0[68];
    float unkf4;
};

struct Battle2C2A70Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

/**
 * @brief Shoot from the fish at an actor.
 * @param self Fish.
 * @param target Actor to shoot at.
 *
 * TODO: My guess is that the shot is a moving wall of light, drawn as two layers.
 */
void shoot_tri_funnel_wave(BattleTriFunnelFish* self, s32 target)
{
    Battle2C2A70Object* shot = (Battle2C2A70Object*)operator new(0x110, 0);

    if (shot != 0)
    {
        shot = (Battle2C2A70Object*)(s32)func_003C6640((Battle3C6640Object*)shot);
    }

    if (shot != 0)
    {
        shot->unk54 = target;
        shot->unk50 = (s32)self->unk338;
        s32 index = self->attack_index;
        shot->unk58 = self->attack_kind;
        shot->unk5c = index;
        shot->unk60 = 20.0f;
        shot->unk40 = self->direction;
        FieldVec4A position;
        shot->unk30 = position = self->position;
        FieldVec4A size;
        size.x = 50.0f;
        size.y = 50.0f;
        size.z = 220.0f;
        FieldVec4A offset;
        clear_vector((LibVector4*)&offset);
        Battle2C2A70Params first;
        first.unk00 = size;
        first.unk10 = offset;
        first.unk20 = -10.0f;
        first.unk24 = -80.0f;
        first.unk28 = 30.0f;
        first.unk2c = 10.0f;
        first.unk30 = 0x80808080;
        Battle2C2A70Params second;
        second.unk00 = size;
        second.unk10 = offset;
        second.unk20 = -10.0f;
        second.unk24 = -80.0f;
        second.unk28 = 15.0f;
        second.unk2c = 0.0f;
        second.unk30 = 0x80808080;
        copy_wave_layer((Battle2C2A70Params*)shot->unk70, &first);
        copy_wave_layer((Battle2C2A70Params*)shot->unkb0, &second);
        shot->unkf4 = 10.0f;
        bool has_failed = 1;

        if (shot->func_slot1C() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                shot->unk14 = 2;
                shot->unk18 = slot;
            }
        }

        if (has_failed)
        {
            shot->func_slot10();
            FlushCache(0);
        }
    }
}

/**
 * @brief Copy the settings of one layer of a shot.
 * @param self Layer to fill.
 * @param source Layer to copy.
 * @return The filled layer.
 */
void* copy_wave_layer(Battle2C2A70Params* self, Battle2C2A70Params* source)
{
    FieldVec4A size = self->unk00 = source->unk00;
    FieldVec4A offset = self->unk10 = source->unk10;
    self->unk20 = source->unk20;
    self->unk24 = source->unk24;
    self->unk28 = source->unk28;
    self->unk2c = source->unk2c;
    self->unk30 = source->unk30;
    return self;
}

/** @brief Find the node of the fish that its shots belong to. */
void BattleTriFunnelFish::on_model_created()
{
    NestedWordResultOwnertext_002BF510* self = (NestedWordResultOwnertext_002BF510*)this;
    self->unk234 = func_473390(self->unk50, D_3E08F0);
}

struct Battle2C2CA0Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x78];
    BattleActor* unk178;
    u8 unk17c[0x2C];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad;
    u8 unk1ae[0x8A];
    float unk238;
    float unk23c;
    u8 unk240;
    u8 unk241[0xF];
    float unk250;
    u8 unk254;
};

struct Battle2C2CA0Object3
{
    u8 unk00[0x78];
    BattleActor* unk78[11];
};

class Battle2C2CA0Object4
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the fish.
 *
 * It swims around its owner. When the owner enters one of the states 6, 7 and 16 it chases the target and shoots at it. When its time is over it falls down
 * spinning.
 *
 *
 * TODO: My guess is that these are the states of a hurt or helpless owner.
 */
void BattleTriFunnelFish::update()
{
    Battle2C2CA0Object5* self = (Battle2C2CA0Object5*)this;

    if (g_battle->status->phase > 5 || self->unk240 != 0)
    {
        if (self->unk1ac != 1)
        {
            self->unk1ac = 1;
            self->unk1a8 = 0.0f;
            FieldVec4A level = self->unkf0;
            level.y = 0.0f;
            func_004CF5E0(&level);
            self->unkf0 = level;
        }
    }

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)self);
    float time = self->unk1a8;
    self->unk1a8 = time + D_1B6688;

    switch (self->unk1ac)
    {
    case 0:
        self->unk238 -= D_1B6688;

        if (self->unk238 <= 30.0f)
        {
            BattleActor* target;
            float speed;
            bool chasing = false;
            FieldVec4A goal;

            if (self->unk254 == 0)
            {
                target = self->unk178;
                speed = 5.0f * D_1B6688;
                goal = target->position;
                goal.x += 250.0f - 500.0f * battle_random_fraction();
                float height = target->height;
                goal.y -= 0.5f * height;
                goal.z += 250.0f - 500.0f * battle_random_fraction();

                if (self->unk238 <= 0.0f)
                {
                    if (self->unk178->state == 6 || self->unk178->state == 7 || self->unk178->state == 0x10)
                    {
                        self->unk254 = 1;
                    }
                }
            }
            else
            {
                if (func_003AC860(self->unk178) != 0 && g_battle->unk2c_bits.is_versus == 0)
                {
                    target = g_battle->app->kernel->targets;
                }
                else
                {
                    target = self->unk178->target;
                }

                if (target != 0)
                {
                    chasing = true;
                    speed = 20.0f * D_1B6688;
                    goal = target->position;
                    float height = target->height;
                    goal.y -= 0.5f * height;
                }
                else
                {
                    BattleActor* owner = self->unk178;
                    Battle2C2CA0Object3* party = (Battle2C2CA0Object3*)owner->owner;
                    s32 side = battle_get_side(owner, owner) & 0xFF;

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        BattleActor* other = party->unk78[i];

                        if (!battle_actor_is_down(other) && !is_out_of_battle((const BattleObjectB84*)other) &&
                            differs(battle_get_side(other, self->unk178), side))
                        {
                            target = other;
                            break;
                        }
                    }

                    if (target == 0)
                    {
                        target = self->unk178;
                    }

                    speed = 5.0f * D_1B6688;
                    goal = target->position;
                    goal.x += 250.0f - 500.0f * battle_random_fraction();
                    float height = target->height;
                    goal.y -= 0.5f * height;
                    goal.z += 250.0f - 500.0f * battle_random_fraction();
                    self->unk254 = 0;
                }
            }

            FieldVec4A direction = self->unkf0;
            self->unk250 += D_1B6688;

            if (self->unk250 >= 12.0f)
            {
                self->unk250 -= 12.0f;
                turn_direction_toward((void*)&self->unk60, (void*)&goal, (Battle3ADD30Object*)&direction, (float)1.3089969f, (s32)1);
                self->unkf0 = direction;
            }

            FieldVec4A place;
            vu0_move_along_xyz(&place, &self->unk60, &direction, speed);

            if (place.y <= target->height)
            {
                direction.y = 0.1f;
                func_004CF5E0(&direction);
                self->unkf0 = direction;
            }

            float ground = get_ground_height(&place) - 20.0f;

            if (ground <= place.y)
            {
                place.y = ground;
                direction.y = -0.1f;
                func_004CF5E0(&direction);
                self->unkf0 = direction;
            }

            self->unk60 = place;

            if (chasing)
            {
                const FieldVec4A* position = &target->position;
                FieldVec4A offset = *position;
                offset.x -= place.x;
                offset.z -= place.z;

                float radius = target->radius;
                float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);

                if (distance - radius <= 200.0f)
                {
                    self->unk254 = 0;
                    self->unk238 = 60.0f;
                    vu0_subtract_xyz(&direction, &goal, &place);
                    func_004CF5E0(&direction);
                    self->unkf0 = direction;
                    shoot_tri_funnel_wave((BattleTriFunnelFish*)self, (s32)((void*)target));
                }
            }

            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
        }

        if (time >= self->unk23c)
        {
            self->unk1ac = 1;
            self->unk1a8 = 0.0f;
            FieldVec4A level = self->unkf0;
            level.y = 0.0f;
            func_004CF5E0(&level);
            self->unkf0 = level;
        }

        break;
    case 1:
        FieldVec4A place = self->unk60;
        FieldVec4A angles = place;
        float speed = 5.0f * D_1B6688;
        float seconds = 0.016666668f * time;
        FieldVec4A direction = self->unkf0;
        float drop = 6.0f - 50.0f * seconds * seconds;
        place.x += direction.x * speed;
        place.y -= drop;
        place.z += direction.z * speed;
        self->unk60 = place;
        func_004CEE30(&angles, &place, 0.0f);
        angles.z += 0.2617994f * time;
        func_004CE4C0(self->unk90, &angles);

        if (get_ground_height(&place) <= place.y - 20.0f)
        {
            ((Battle2C2CA0Object4*)self->unkd0)->func_slot0C();
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)((void*)&place), (s32)1, (float)5.0f);
            return;
        }

        switch (self->unk1ad)
        {
        case 0:
            if (time >= 30.0f)
            {
                set_model_render_mode((Battle270480Object4*)self, 2);
                self->unk1ad = 1;
            }

            break;
        case 1:
            time -= 30.0f;
            FieldVec4A color;
            color.w = ee_max(1.0f - 0.033333335f * time, 0.0f);
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);

            if (time >= 30.0f)
            {
                ((Battle2C2CA0Object4*)self->unkd0)->func_slot0C();
            }

            break;
        }

        break;
    }
}
#pragma pop

/** @brief Destroy the object. */
BattleTriFunnelFish::~BattleTriFunnelFish()
{
}

/**
 * @brief Get a point far behind an object and above it.
 * @param out Output point.
 * @param effect_owner Part of the effect whose direction is used.
 * @param position Position of the object.
 * @param distance Distance behind it.
 * @param height Height above it.
 */
void get_departure_point(s32 out, s32 effect_owner, s32 position, float distance, float height)
{
    vu0_load_pair_and_factors((void*)position, (void*)(effect_owner + 0x20), distance, height);
    vu0_mulaw_xz_acc_vf1_one_msubx_xz_vf5_vf2_vf3x_subx_y_vf5_vf1_vf4x();
    vu0_store_vf5((void*)out);
}
