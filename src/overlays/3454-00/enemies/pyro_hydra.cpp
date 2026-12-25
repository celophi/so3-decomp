#include "overlays/3454-00/enemies/pyro_hydra.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle32A320Object
{
    u8 unk00[0x20];
    u8 unk20[96];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x50];
    FieldVec4A unk110;
    u8 unk120[0x120];
    float unk240;
    u8 unk244[0xAC];
    float unk2f0;
};

/**
 * @brief Move the flight, let it fall and turn it along its path.
 * @param self Flight.
 */
void update_lobbed_flight(Battle32A320Object* self)
{
    FieldVec4A direction;
    FieldVec4A new_rotation;
    float path_step;
    FieldVec4A path_direction;
    BattleStatus* status;
    status = g_battle->status;

    if (status->pause_flags == 0 && status->phase < 9)
    {
        direction = self->unk80;
        direction.y += self->unk2f0;
        self->unk2f0 += 0.98f * g_frame_ticks;
        self->unk80 = direction;
        direction = self->unk110;
        path_step = self->unk240;
        direction.x *= path_step;
        direction.y *= path_step;
        direction.z *= path_step;
        direction.w *= path_step;
        path_direction = direction;
        direction.y += self->unk2f0;
        func_004CF5E0(&direction);
        func_004CCC50(&new_rotation, &direction, 0.0f);
        self->unkb0 = new_rotation;
    }

    func_003C9480((Battle3C9480Object4*)self->unk20);
}

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle32A420Object5;
struct Battle32A420Object6;
struct Battle32A420Object7;
struct Battle32A420Object8;
class Battle32A960Object7;
class Battle32B250Object;
class Battle32B2F0Object;

extern s32 D_3E27B0[];
extern u8 D_3E27C0[];
extern u8 D_3E27D0[];
extern FieldVec4A D_3E27E0[];

class Battle32A420Object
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
    s32 unk18;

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

    s32 unk20;
    u8 unk24[0x54];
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
    Battle32A420Object5* unk198;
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
    u8 unk2e4[0xC];
    float unk2f0;
};

struct Battle32A420Object5
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x626];
    s32 unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[1];
};

class Battle32A420Object3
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

struct Battle32A420Object7
{
    FieldVec4A unk00;
};

struct Battle32A420Object8
{
    FieldVec4A unk00;
};

struct Battle32A420Object6
{
    s32 unk00;
    s32 unk04;
};

class Battle32A420Object4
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

/**
 * @brief Lob a fireball.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param position Start of the fireball.
 * @param rotation Rotation, which gives the direction.
 * @param duration Life time in ticks.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void shoot_pyro_hydra_fireball(Battle32A420Object5* self, Battle32A420Object6* files, Battle32A420Object7* position, Battle32A420Object8* rotation,
                               float duration)
{
    Battle32A420Object* fireball = (Battle32A420Object*)new (0) BattleLobbedFlightModel;

    if (fireball != 0)
    {
        fireball->unk00 = (s32)D_3E27C0;
        fireball->unk06 = 1;
        fireball->unk08 = 0x1B7;
        fireball->unk0c = 0x7F;
        fireball->unk10 = 0;
        fireball->unk194 = self->unkb88;
        fireball->unk198 = self;
        ((Battle32A420Object3*)&fireball->unkf0)->func_slot2C();
        s32 action = self->unk561;
        fireball->unk1b8 = 1;
        fireball->unk1bc = action;
        set_flight_homing((Battle3C9A30Object*)&fireball->unk240, 0, 0, 0.0f);
        void* records = self->unkcc0;
        fireball->unkf8 = 1;
        fireball->unkfc = duration;
        fireball->unk2d5 = 1;
        fireball->unk240 = D_3E27E0[0];
        fireball->unk80 = position->unk00;
        fireball->unkb0 = rotation->unk00;
        s32 record_entry = battle_get_indexed_entry((BattleIndexedData*)records, files->unk04);
        s32 record_entry2 = battle_copy_aligned(record_entry, battle_get_indexed_entry((BattleIndexedData*)records, files->unk04 + 1) - record_entry);
        bool has_failed = 1;

        if (record_entry2 != 0)
        {
            if (((Battle32A420Object4*)&fireball->unk20)->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), record_entry2, 1) &
                0xFF)
            {
                u8* actor = (u8*)fireball;

                if (fireball != 0)
                {
                    actor += 0x20;
                }

                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, actor, 1, 2);

                if (slot >= 0)
                {
                    fireball->unk1fa = 1;
                    fireball->unkf0 = 2;
                    fireball->unkf4 = slot;
                    resident_sound_play_at(g_sound, 0x1D9, fireball->unk78, 0, 0, 0x7F, 0);
                    has_failed = 0;
                }
            }
        }

        if (has_failed)
        {
            if (fireball != 0)
            {
                fireball->func_slotA0(1);
            }

            FlushCache(0);
        }
    }
}

/** @brief Destroy the object. */
BattleLobbedFlightModel::~BattleLobbedFlightModel()
{
}

struct Battle32A960Data
{
    u8 unk00[0x20];
    Battle328270Entry unk20[6];
};

struct Battle32A960Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];

    u8* get_unk90()
    {
    return unk90;
    }

    u8 unk1f0[36];
    Battle32A960Object7* unk214[211];
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570[3];
    u8 unk573[0x615];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle32A960Data* unkbf8[1];
};

class Battle32A960Object7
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
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle32A960Data* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/**
 * @brief Return the distance between two points, scaled to steer the height of a throw.
 * @param start First point.
 * @param end Second point.
 * @return Scaled distance.
 */
static inline float get_scaled_distance(const FieldVec4A* start, const FieldVec4A* end)
{
    return (vector_distance(start, end) - 500.0f) / 1000.0f;
}

/**
 * @brief Return the angles of a rotation.
 * @param rotation Rotation.
 * @return Angles.
 */
static inline FieldVec4A get_angles(void* rotation)
{
    FieldVec4A angles;
    func_004CDA40(&angles, rotation);
    return angles;
}

/** @brief Run skill 3: lob one fireball at the target from each head. */
void BattlePyroHydraActor::update_skill_3()
{
    Battle32A960Object6* self = (Battle32A960Object6*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570[0] = 100;
    }

    for (s32 i = 0; i < 3; i++)
    {
        switch (self->unk570[i])
        {
        case 0:
            Battle328270Entry* timing = get_entry(self->unkbf8[self->unk561], i + 1);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
            {
                self->unk570[i]++;
                Battle32A960Object7* part = self->unk214[D_3E27B0[i]];

                if (part->unk61 == 0)
                {
                    part->func_slot60();
                }

                FieldVec4A position;
                FieldVec4A rotation;
                position = func_004DA6F0(part);
                FieldVec4B angles = get_angles(self->get_unk90());
                angles.y += 0.34906584f * (i - 1);
                const FieldVec4A* start = &self->unk60;
                const FieldVec4A* end = &self->unkb88->position;
                float angle = func_00142148(end->x - start->x, end->z - start->z);
                float difference = angle - angles.y;
                bool is_left = true;

                if (difference < 0.0f)
                {
                    difference = angles.y - angle;
                    is_left = false;
                }

                if (3.1415927f < difference)
                {
                    difference = 6.2831855f - difference;
                    is_left = !is_left;
                }

                if (!is_left)
                {
                    difference = -difference;
                }

                float size = ee_abs(difference);

                if (!(size <= 0.5235988f))
                {
                    difference *= 0.5235988f / size;
                }

                angles.y += difference;
                float height_factor = get_scaled_distance(start, end);
                angles.x = ee_min(height_factor, 1.0f);
                angles.x = 1.0f - angles.x;
                angles.x *= -0.6981317f;
                angles.x += 0.17453292f;
                func_004CE4C0(&rotation, &angles);
                shoot_pyro_hydra_fireball((Battle32A420Object5*)self, (Battle32A420Object6*)D_3E27D0, (Battle32A420Object7*)&position,
                                          (Battle32A420Object8*)&rotation, 2000.0f);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle32ACC0Object4
{
    u8 unk00[0x1F0];
    u8 unk1f0[36];
    s32 unk214[211];
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[50];
    u8 unkcc0[8916];
    BattleBreathObject* unk2f94[1];
    Battle3B6630Object* unk2f98;
    u8 unk2f9c[0x4];
    float unk2fa0;
};

struct Battle32ACC0Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle32ACC0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle32ACC0Object4* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle32ACC0Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

/** @brief Run skill 2: breathe from the three heads at once. */
void BattlePyroHydraActor::update_skill_2()
{
    Battle32ACC0Object4* self = (Battle32ACC0Object4*)this;
    Battle32ACC0Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;

        for (s32 i = 0; i < 3; i++)
        {
            BattleBreathObject* target = self->unk2f94[i];

            if (target != 0)
            {
                target->stop();
                self->unk2f94[i] = 0;
            }
        }
    }

    self->unk2fa0 = 180.0f;

    switch (self->unk570)
    {
    case 0:
        Battle32ACC0Object2* timing = (Battle32ACC0Object2*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            void* records = self->unkcc0;

            for (s32 k = 0; k < 3; k++)
            {
                s32 head_joint = self->unk214[((s32*)D_3E27B0)[k]];

                if (head_joint != 0)
                {
                    memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1B), 0x160);
                    settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x17);
                    settings.unk124 = self;
                    settings.unk128 = 1;
                    settings.unk12c = 0x13;
                    self->unk2f94[k] = battle_create_breath(self, &settings, head_joint, 1, 1, 100.0f);
                }
            }

            if (self->unk2f98 != 0)
            {
                start_breath_sequencer(self->unk2f98, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1C));
            }

            self->unk570++;
        }

        break;
    case 1:
        Battle32ACC0Object3* timing2 = (Battle32ACC0Object3*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk04))
        {
            for (s32 j = 0; j < 3; j++)
            {
                BattleBreathObject* breath = self->unk2f94[j];

                if (breath != 0)
                {
                    breath->stop();
                    self->unk2f94[j] = 0;
                }
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle32AF80Data
{
    u8 unk00[0x20];
    Battle328270Entry unk20[6];
};

struct Battle32AF80Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[36];
    s32 unk214[211];
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570[0x688];
    Battle32AF80Data* unkbf8[50];
    u8 unkcc0[8916];
    BattleBreathObject* unk2f94[3];
    float unk2fa0;
};

struct Battle32AF80Object7
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle32AF80Object2* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle32AF80Data* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 1: breathe from the three heads in turn. */
void BattlePyroHydraActor::update_skill_1()
{
    Battle32AF80Object2* self = (Battle32AF80Object2*)this;
    Battle32AF80Object7 settings;

    if (g_battle->status->phase >= 5)
    {
        self->unk570[0] = 100;

        for (s32 i = 0; i < 3; i++)
        {
            BattleBreathObject* breath = self->unk2f94[i];

            if (breath != 0)
            {
                breath->stop();
                self->unk2f94[i] = 0;
            }
        }
    }

    self->unk2fa0 = 180.0f;
    Battle32AF80Data* attack = self->unkbf8[self->unk561];

    for (s32 i = 0; i < 3; i++)
    {
        Battle328270Entry* entry = get_entry(attack, i);

        switch (self->unk570[i])
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)entry->unk02))
            {
                s32 part = self->unk214[D_3E27B0[i]];

                if (part != 0)
                {
                    void* files = self->unkcc0;
                    memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)files, (s32)0x1A), 0x160);
                    settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)files, (s32)0x17);
                    settings.unk124 = self;
                    settings.unk128 = 1;
                    settings.unk12c = 0x12;
                    BattleBreathObject* breath = battle_create_breath(self, &settings, part, 1, 1, 400.0f);

                    if (breath != 0)
                    {
                        start_breath_sequencer((Battle3B6630Object*)breath, (void*)battle_get_indexed_entry((BattleIndexedData*)files, (s32)0x1C));
                    }

                    self->unk2f94[i] = breath;
                }

                self->unk570[i]++;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)entry->unk4))
            {
                BattleBreathObject* breath = self->unk2f94[i];

                if (breath != 0)
                {
                    breath->stop();
                    self->unk2f94[i] = 0;
                }

                self->unk570[i]++;
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

class Battle32B250Object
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
};

/**
 * @brief End the breaths of the skill.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattlePyroHydraActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        for (s32 i = 0; i < 3; i++)
        {
            Battle32B250Object* breath = (Battle32B250Object*)breaths[i];

            if (breath != 0)
            {
                breath->func_slot28();
                breaths[i] = 0;
            }
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

struct Battle32B2F0Object2
{
    u8 unk00[0x214];
    Battle32B2F0Object* unk214[204];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A5B];
    float unk2fa0;
};

class Battle32B2F0Object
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
};

/** @brief Update the enemy and keep the joints of the heads current while the time runs. */
void BattlePyroHydraActor::update()
{
    Battle32B2F0Object2* self = (Battle32B2F0Object2*)this;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase < 9 && 0.0f < self->unk2fa0)
        {
            for (s32 i = 0; i < 3; i++)
            {
                Battle32B2F0Object* head_joint = self->unk214[D_3E27B0[i]];

                if (head_joint != 0)
                {
                    head_joint->func_slot60();
                }
            }

            self->unk2fa0 -= g_frame_ticks;
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

/** @brief Pick the variant from the character number and clear the breaths. */
void BattlePyroHydraActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x1A:
        variant = 0;
        break;
    case 0xDE:
        variant = 1;
        break;
    case 0xDF:
        variant = 2;
        break;
    case 0xE0:
        variant = 3;
        break;
    case 0xE1:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
