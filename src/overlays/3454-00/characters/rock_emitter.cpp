#include "overlays/3454-00/characters/rock_emitter.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/falling_rock.h"

struct Battle267810Object;
struct Battle2680B0Object;
struct Battle2683E0Object;
struct Battle268550Object2;
struct Battle268550Object8;
struct Battle2686C0Object2;
struct Battle2686C0Object3;
struct Battle272A10Object;
class Battle3B2750Object11;
class Battle3B31B0Object2;

extern u8 D_15EFE0[];
extern u8 D_15F004[];
extern u8 D_15F040[];
extern u8 D_15F0C0[];
extern u8 D_15F0E4[];
extern u8 D_15F120[];
extern u8 D_15F130[];
extern u8 D_15F150[];
extern u8 D_15F15C[];
extern u8 D_15F180[];
extern u8 D_15F1A0[];
extern u8 D_15F1AC[];
extern u8 D_15F2F0[];
extern u8 D_15F314[];
extern u8 D_15F350[];
extern float D_3DD390[][3];
extern u8 D_3DD3C0[];
extern u8 D_3DD3D0[];
extern float D_3DD3E0[];
extern float D_3DD3F0[];
extern float D_3DD400[];
extern float D_3DD410[];
extern float D_3DD420[];
extern float D_3DD430[];
extern float D_3DD440[];
extern float D_3DD450[];
extern float D_3DD460[];
extern float D_3DD470[];
extern float D_3DD480[];
extern float D_3DD490[];
extern float D_3DD4A0[];
extern float D_3DD4B0[];
extern float D_3DD4C0[];
extern float D_3DD4D0[];
extern float D_3DD4E0[];
extern float D_3DD4F0[];
extern float D_3DD500[];
extern float D_3DD510[];
extern float D_3DD520[];
extern float D_3DD530[];
extern float D_3DD540[];
extern float D_3DD550[];
extern float D_3DD560[];
extern float D_3DD570[];
extern float D_3DD580[];
extern float D_3DD590[];
extern float D_3DD5A0[];

u32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

/** @brief Advance the stage and its rock emitter. */
void BattleRockyField::update()
{
    update_battle_field((Battle2651E0Object3*)this);
    ((BattleRockEmitter*)((Battle2683E0Object*)(unk0)))->BattleRockEmitter::update();
}

struct Battle266CC0Path
{
    FieldVec4B unk00;
    FieldVec4B unk10;
    u8 unk20[0x30];
    s32 unk50;
    float unk54;
    u8 unk58[0x8];
};

struct Battle266CC0Paths
{
    u8 unk00[0x20];
    Battle266CC0Path unk20[2];
    s32 unke0;
    u8 unke4[0xC];
};

struct Battle266CC0Object
{
    u8 unk00[0x1F4];
    s32 unk1f4;
    u8 unk1f8[0x8];
    Battle266CC0Paths unk200;
    s32 unk2f0;
};

/**
 * @brief Append a path to a list.
 * @param paths List to change.
 * @param start Start point.
 * @param end End point.
 */
static inline void add_path(Battle266CC0Paths& paths, const FieldVec4B& start, const FieldVec4B& end)
{
    Battle266CC0Path* path = &paths.unk20[paths.unke0];
    path->unk00.set(start);
    path->unk10.set(end);
    path->unk10 -= start;
    path->unk50 = 1;
    path->unk54 = 800.0f;
    paths.unke0++;
}

/**
 * @brief Pick one of three kinds at random.
 * @param first Chance of kind 0 in percent.
 * @param second Chance of kind 2 in percent.
 * @return 0, 2, or 1 for the rest.
 */
static inline s32 pick_kind(s32 first, s32 second)
{
    s32 roll = (u32)func_0010CF80() % 100;

    if (roll < first)
    {
        return 0;
    }

    if (roll < first + second)
    {
        return 2;
    }

    return 1;
}

/**
 * @brief Give the rock emitter the paths of this stage.
 *
 * In a versus battle the emitter is never switched off by chance.
 *
 * @param self Rocky field.
 */
void set_up_rocky_field(Battle266CC0Object* self)
{
    s32 rock_file = self->unk1f4;
    s32 quiet_chance;
    s32 busy_chance;

    if (g_battle->unk2c_bits.is_versus)
    {
        quiet_chance = 0;
        busy_chance = 75;
    }
    else
    {
        quiet_chance = 20;
        busy_chance = 10;
    }

    switch (self->unk2f0)
    {
    case 2:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD3F0, *(const FieldVec4B*)D_3DD400);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD410, *(const FieldVec4B*)D_3DD420);
        break;

    case 4:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD430, *(const FieldVec4B*)D_3DD440);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD450, *(const FieldVec4B*)D_3DD460);
        break;

    case 5:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD470, *(const FieldVec4B*)D_3DD480);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD490, *(const FieldVec4B*)D_3DD4A0);
        break;

    case 6:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD4B0, *(const FieldVec4B*)D_3DD4C0);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD4D0, *(const FieldVec4B*)D_3DD4E0);
        break;

    case 13:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD4F0, *(const FieldVec4B*)D_3DD500);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD510, *(const FieldVec4B*)D_3DD520);
        break;

    case 15:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD530, *(const FieldVec4B*)D_3DD540);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD550, *(const FieldVec4B*)D_3DD560);
        break;

    case 42:
        reset_rock_emitter((Battle267810Object*)&self->unk200, rock_file, pick_kind(quiet_chance, busy_chance));
        add_path(self->unk200, *(const FieldVec4B*)D_3DD570, *(const FieldVec4B*)D_3DD580);
        add_path(self->unk200, *(const FieldVec4B*)D_3DD590, *(const FieldVec4B*)D_3DD5A0);
        break;

    default:
        reset_rock_emitter((Battle267810Object*)&self->unk200, 0, 0);
        break;
    }
}

struct Battle267810ObjectBits4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle267810Object
{
    s32 unk00;
    union
    {
    u8 unk04;
    Battle267810ObjectBits4 unk04_bits;
    };
    u8 unk05[0x3];
    float unk08;
    float unk0c;
    float unk10;
    s32 unk14;
    u8 unk18[0xC8];
    s32 unke0;
};

/**
 * @brief Set up a rock emitter without paths.
 * @param self Rock emitter.
 * @param file Rock file of the stage.
 * @param kind 0 for no rocks, 1 for few rocks, 2 for many rocks.
 */
void reset_rock_emitter(Battle267810Object* self, s32 file, s32 kind)
{
    self->unk00 = file;
    s32 is_versus = g_battle->unk2c_bits.is_versus & 0xFF;

    switch (kind)
    {
    case 0:
        self->unk04_bits.bit0 = 1;
        break;
    case 1:
        self->unk04_bits.bit0 = 0;
        self->unk04_bits.bit1 = 0;

        if (is_versus != 0)
        {
            self->unk08 = 180.0f;
            self->unk0c = 300.0f;
        }
        else
        {
            self->unk08 = 480.0f;
            self->unk0c = 480.0f;
        }

        break;
    case 2:
        self->unk04_bits.bit0 = 0;
        self->unk04_bits.bit1 = 1;

        if (is_versus != 0)
        {
            self->unk08 = 24.0f;
            self->unk0c = 108.0f;
        }
        else
        {
            self->unk08 = 180.0f;
            self->unk0c = 300.0f;
        }

        break;
    }

    self->unk10 = 75.0f + 75.0f * resident_random_fraction();
    self->unke0 = 0;
    self->unk14 = 500;
    self->unk04_bits.bit2 = 0;
}

struct Battle267990ObjectBits490
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle267990ObjectBits4f0
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

class Battle267990Object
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

    virtual s32 func_slot7C(s32 value0, s32 value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
    u8 unk480[0x10];
    union
    {
    u8 unk490;
    Battle267990ObjectBits490 unk490_bits;
    };
    u8 unk491[0x53];
    s32 unk4e4;
    u8 unk4e8[0x8];
    union
    {
    u8 unk4f0;
    Battle267990ObjectBits4f0 unk4f0_bits;
    };
    u8 unk4f1[0x3];
    float unk4f4;
};

struct Battle267990Object5Bits4
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle267990Entry
{
    u8 unk00[0x10];
    FieldVec4A unk10[4];
    s32 unk50;
    float unk54;
    u8 unk58[0x8];
};

struct Battle267990Owner
{
    s32 unk00;
    union
    {
    u8 unk04;
    Battle267990Object5Bits4 unk04_bits;
    };
    u8 unk05[0xF];
    s32 unk14;
    u8 unk18[0x8];
    Battle267990Entry unk20[2];
    u32 unke0;
};

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Add a vector to another in place.
 * @param vector Vector to change.
 * @param other Vector to add.
 * @return The sum.
 */
static inline FieldVec4A add_vector(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    FieldVec4A copy;
    copy = vector;
    return vector;
}

/**
 * @brief Scale all four components of a vector.
 * @param vector Vector to scale.
 * @param scale Factor.
 * @return Scaled vector.
 */
static inline FieldVec4A multiply_vector(const FieldVec4A& vector, float scale)
{
    FieldVec4A result = vector;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

struct Battle267990Shot
{
    void* unk00;
    u8 unk04[0x2A4];
    void* unk2a8;
    u8 unk2ac[0x1D0];
    void* unk47c;
    u8 unk480[0x70];
    Battle267990ObjectBits4f0 unk4f0_bits;
    u8 unk4f1[0x3];
    float unk4f4;
    u8 unk4f8[0x8];
};

struct Battle267990ShotBody : Battle267990Shot
{
    Battle267990ShotBody()
    {
    construct_attack_ball(this);
    }

    ~Battle267990ShotBody();
};

struct Battle267990NewShot : Battle267990ShotBody
{
    Battle267990NewShot()
    {
    unk00 = D_15EFE0;
    unk2a8 = D_15F004;
    unk47c = D_15F040;
    unk4f0_bits.bit0 = 1;
    unk4f4 = -1.0f;
    }
};

/**
 * @brief Create a falling rock and launch it along one of the emitter's paths.
 * @param owner Rock emitter.
 * @param kind Size of the rock, from 0 to 2.
 */
void emit_falling_rock(Battle267990Owner* owner, s32 kind)
{
    FieldVec4A direction;
    float weights[4];
    Battle267990Object* shot = (Battle267990Object*)new (0) Battle267990NewShot;
    Battle267990Entry* entry = &owner->unk20[func_0010CF80() % owner->unke0];

    if (entry->unk50 != 1)
    {
        float total = 0.0f;

        for (s32 i = 0; i < entry->unk50; i++)
        {
            weights[i] = func_0010C8E0();
            total += weights[i];
        }

        clear_vector((LibVector4*)&direction);
        total = 1.0f / total;

        for (s32 i = 0; i < entry->unk50; i++)
        {
            add_vector(direction, multiply_vector(entry->unk10[i], total * weights[i]));
        }

        func_004CF5E0(&direction);
        scale_vector(direction, owner->unk20[0].unk54);
    }
    else
    {
        direction = entry->unk10[0];
        func_004CF5E0(&direction);
        float limit = 0.3f;
        direction.x += get_spread(limit);
        direction.y += get_spread(limit);
        direction.z += get_spread(limit);
        scale_vector(direction, owner->unk20[0].unk54);
    }

    scale_vector(direction, D_3DD3E0[kind]);

    if (shot != 0)
    {
        if (shot->func_slot7C(owner->unk00, kind) != 0)
        {
            launch_falling_rock((Battle2667D0Object*)shot, (const FieldVec4A*)entry, &direction);
            shot->unk4e4 = owner->unk14;

            if (owner->unk04_bits.bit2 != 0)
            {
                shot->unk490_bits.bit1 = 0;
            }

            return;
        }

        if (shot != 0)
        {
            shot->func_slot08(1);
        }
    }
}

struct Battle26B5B0Object
{
    s32 unk00;
};

/**
 * @brief Take a ball out of the table of active balls.
 * @param self Ball that goes away.
 */
inline void unregister_ball(void* self)
{
    Battle26B5B0Object* entry = (Battle26B5B0Object*)g_balls;
    s32 entries_left = 30;

    do
    {
        if (entry->unk00 == (s32)self)
        {
            entry->unk00 = 0;
            g_ball_count--;
            return;
        }

        entries_left--;
        entry++;
    } while (entries_left > 0);
}

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)
#pragma auto_inline on
/** @brief Destroy the object. */
BattleContactEffect::~BattleContactEffect()
{
}
#pragma pop

struct Battle2680B0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x1BC];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1D0];
    s32 unk47c;
};

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)

struct Battle2681E0Object2Bits490
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle2681E0Object2
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    u8 unk479[0x3];
    s32 unk47c;
    u8 unk480[0x4];
    s32 unk484;
    u8 unk488[0x8];
    union
    {
    u8 unk490;
    Battle2681E0Object2Bits490 unk490_bits;
    };
    u8 unk491[0x7];
    float unk498;
    s8 unk49c;
    u8 unk49d[0xF];
    s32 unk4ac;
    s32 unk4b0;
    s32 unk4b4;
    float unk4b8;
    s32 unk4bc;
    FieldVec4A unk4c0;
    u8 unk4d0[0x14];
    s32 unk4e4;
    s32 unk4e8;
    s32 unk4ec;
};

struct Battle2681E0Object
{
    Battle2681E0Object2* unk00;
};

/**
 * @brief Construct a ball and enter it in the table of active balls.
 *
 * The ball is marked as failed when the 30 places are taken.
 *
 * @param memory Ball to construct.
 * @return The ball.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 construct_attack_ball(void* memory)
{
    Battle2681E0Object2* self = (Battle2681E0Object2*)memory;
    (s32) func_003B3430(self);
    self->unk47c = (s32)D_15EEC0;
    self->unk478 = 2;
    self->unk00 = (s32)D_15F0C0;
    self->unk2a8 = (s32)D_15F0E4;
    self->unk47c = (s32)D_15F120;
    self->unk484 = 0;
    self->unk00 = (s32)D_15F2F0;
    self->unk2a8 = (s32)D_15F314;
    self->unk47c = (s32)D_15F350;
    self->unk490_bits.bit5 = 0;
    self->unk490_bits.bit0 = 1;
    self->unk490_bits.bit1 = 1;
    self->unk490_bits.bit2 = 1;
    self->unk490_bits.bit3 = 1;
    self->unk490_bits.bit4 = 0;
    clear_vector((LibVector4*)&self->unk4c0);
    self->unk498 = -1.0f;
    self->unk49c = 0;
    self->unk4e4 = 1;
    self->unk4e8 = 0;
    self->unk4ac = 0x3F333333;
    self->unk4b0 = 0x3ECCCCCD;
    self->unk4b4 = 0x3E4CCCCD;
    self->unk4b8 = 300.0f;
    self->unk4bc = 0;

    if (g_ball_count + 1 > 30)
    {
        self->unk490_bits.bit5 = 1;
    }
    else
    {
        self->unk4ec = 0;
        Battle2681E0Object* entry = ((Battle2681E0Object*)g_balls);
        s32 entries_left = 30;

        while (1)
        {
            if (entry->unk00 == 0)
            {
                entry->unk00 = self;
                g_ball_count++;
                break;
            }

            entries_left--;
            entry++;

            if (entries_left <= 0)
            {
                self->unk490_bits.bit5 = 2;
                break;
            }
        }
    }

    return (s32)self;
}
#pragma pop

struct Battle2683E0ObjectBits4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle2683E0Object
{
    s32 unk00;
    union
    {
    u8 unk04;
    Battle2683E0ObjectBits4 unk04_bits;
    };
    u8 unk05[0x3];
    float unk08;
    float unk0c;
    float unk10;
};

/** @brief Let rocks fall at random intervals while the battle runs. */
void BattleRockEmitter::update()
{
    Battle2683E0Object* self = (Battle2683E0Object*)this;
    s32 flags;
    s32 size;

    if (self->unk00 != 0 && (flags = self->unk04, (flags & 1) == 0))
    {
        BattleStatus* status = g_battle->status;

        if ((status->pause_flags & 0x3F) || status->phase != 4)
        {
            return;
        }

        if (self->unk10 <= 0.0f)
        {
            if (self->unk04_bits.bit1 != 0)
            {
                size = D_3DD3C0[resident_next_random_word() % 10];
            }
            else
            {
                size = D_3DD3D0[resident_next_random_word() % 10];
            }

            if (!(resident_next_random_word() & 1))
            {
                emit_falling_rock((Battle267990Owner*)self, size);
                emit_falling_rock((Battle267990Owner*)self, size);
            }
            else
            {
                emit_falling_rock((Battle267990Owner*)self, size);
            }

            self->unk10 = self->unk08 + self->unk0c * resident_random_fraction();
        }

        self->unk10 -= g_frame_ticks;
    }
}

class Battle268550Object4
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

    virtual s32 func_slot6C(s32 value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x260];
    u8 unk2d0[128];
    float unk350;
    u8 unk354[0x130];
    u8 unk484;
};

struct Battle268550Object8
{
    u8 unk00[0x70];
    void* unk70;

    void* get_unk70() const
    {
    return unk70;
    }
};

struct Battle268550Object5
{
    Battle268550Object2* unk00[12];
};

struct Battle268550Object2
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle268550Object3
{
    float unk00;
};

struct Battle268550Object6
{
    u8 unk00[0x160];
};

struct Battle268550Object7
{
    u8 unk00[0x30];
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s32 value5, s32 value6, s32 value7, void* value8, void* value9,
                        void* value10, u8 value11, u8 value12);

/**
 * @brief Find the actors an effect touches.
 * @param list Actor list to search.
 * @param vector Receives the position of the effect.
 * @param self Effect.
 * @param targets Receives up to four targets.
 * @return Number of targets.
 */
static inline s32 find_targets(void* list, FieldVec4A& vector, Battle268550Object4* self, Battle268550Object5* targets)
{
    Battle268550Object6 data2;
    Battle268550Object7 data3;
    vector = self->unk60;
    return find_attack_targets((Battle272A10Object*)list, 0, self->unk2d0, targets, 4, self->unk484, 1, &data2, &data3, &vector, 0, 1);
}

/**
 * @brief Hit the actors a ball touches, each one again only after an interval.
 * @param self Ball or other effect with a hit callback.
 */
void hit_touched_actors(Battle268550Object4* self)
{
    FieldVec4A position;
    Battle268550Object5 targets;

    for (s32 i = find_targets(((Battle268550Object8*)g_battle->app)->get_unk70(), position, self, &targets); i > 0;)
    {
        s32 index = i - 1;
        Battle268550Object2* actor = targets.unk00[index];
        s32 timer_base = (s32)self + actor->unk558 * 4;
        Battle268550Object3* hit_timer = (Battle268550Object3*)(timer_base + 0x308);

        if (hit_timer->unk00 <= 0.0f && self->func_slot6C((s32)actor) != 0)
        {
            hit_timer->unk00 = self->unk350;
        }

        i--;
    }
}

/**
 * @brief Called when the effect hits an actor; accepts the hit and does nothing else.
 * @param self Effect.
 * @return Always 1.
 */
s32 func_00268640(void* self)
{
    return 1;
}

/** @brief Advance the effect unless the battle is paused or over. */
void BattleContactEffect::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)this);
}
