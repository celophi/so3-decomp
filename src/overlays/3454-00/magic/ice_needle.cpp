#include "overlays/3454-00/magic/ice_needle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/magic/ice_needle_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class Battle387B00Object2;
class Battle387B00Object3;
class Battle388210Object2;
struct Battle39DE90Object;
class Battle3ACD10Object2;
struct Battle3B3AB0Object3;

float func_004CCBE0(void* object0, void* object1);

/** @brief Destroy the object. */
BattleIceNeedleEffect::~BattleIceNeedleEffect()
{
}

struct Battle387B00Object9Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle387B00Object9
{
    Battle3852B0Object9 unk00[2];
    u8 unk10[0x5];
    u8 unk15;
    u8 unk16[0x3E];
    BattleActor* unk54;
    BattleActorBody* unk58;
    u8 unk5c[0x7A];
    union
    {
    u8 unkd6;
    Battle387B00Object9Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[10];
    Battle387B00Object3* unk130;
    s16 unk134;
    s16 unk136;
    Battle387B00Object2* unk138;
    s16 unk13c;
    s16 unk13e;
    u8 unk140[0xA0];
    FieldVec4A unk1e0;
};

class Battle387B00Object2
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

class Battle387B00Object3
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

class Battle387B00Object4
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
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x88];
    BattleActorBody* unk174;
    BattleActor* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0xC];
    s8 unk1ac;
    u8 unk1ad[0x27];
    float unk1d4;
    u8 unk1d8[0x58];
    Battle387B00Object2* unk230;
    s8 unk234;
};

class Battle387B00Object6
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

class Battle387B00Object7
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

struct Battle387B00Object10
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

static inline void set_slot(BattleMagicScriptEffect* slot, s32 value, s32 kind)
{
    slot->slot = value;
    slot->pool = kind;
}

/**
 * @brief Shoot the next needle. The first one flies straight at the target and brings the particles for all; the others stray a little.
 * @param self Spell script.
 */
void create_ice_needle(Battle387B00Object9* self)
{
    FieldVec4A position;
    FieldVec4A angles;
    FieldVec4A direction;
    Battle387B00Object10 sine_cosine;
    FieldVec4A goal;

    if (g_battle->status->phase <= 5)
    {
        u8 needle_index = self->unk15;
        void* file_index = self->unkd8;

        if (needle_index == 0)
        {
            Battle387B00Object2* allocated_tail = (Battle387B00Object2*)func_00100AC0(0x240, 0);

            if (allocated_tail != 0)
            {
                allocated_tail = (Battle387B00Object2*)func_0039DE90((Battle39DE90Object*)allocated_tail);
            }

            Battle387B00Object2* tail = allocated_tail;

            if (tail != 0)
            {
                bool tail_failed = 1;

                if (tail->func_slot50(battle_get_indexed_entry((BattleIndexedData*)file_index, 2), 0, 0) & 0xFF)
                {
                    s32 tail_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), tail, 1, 2);

                    if (tail_slot >= 0)
                    {
                        self->unk13c = tail_slot;
                        tail_failed = 0;
                        self->unk13e = 2;
                    }
                }

                if (tail_failed)
                {
                    tail->func_slot10();
                    tail = 0;
                    func_00121FE0(0);
                }
            }

            self->unk138 = tail;
        }

        if (!(needle_index & 0xFF))
        {
            Battle387B00Object3* allocated_hit = (Battle387B00Object3*)func_00100AC0(0x240, 0);

            if (allocated_hit != 0)
            {
                allocated_hit = (Battle387B00Object3*)func_0039DE90((Battle39DE90Object*)allocated_hit);
            }

            Battle387B00Object3* hit_particles = allocated_hit;

            if (hit_particles != 0)
            {
                bool hit_failed = 1;

                if (hit_particles->func_slot50(battle_get_indexed_entry((BattleIndexedData*)file_index, 3), 0, 0) & 0xFF)
                {
                    s32 hit_slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), hit_particles, 1, 0);

                    if (hit_slot >= 0)
                    {
                        self->unk134 = hit_slot;
                        hit_failed = 0;
                        self->unk136 = 0;
                    }
                }

                if (hit_failed)
                {
                    hit_particles->func_slot10();
                    hit_particles = 0;
                    func_00121FE0(0);
                }
            }

            self->unk130 = hit_particles;
        }

        Battle387B00Object4* made = (Battle387B00Object4*)new (0) BattleIceNeedleEffect;
        Battle387B00Object4* needle = made;

        if (needle != 0)
        {
            BattleActorBody* target_actor = self->unk58;
            needle->unk174 = target_actor;
            needle->unk178 = self->unk54;
            ((Battle387B00Object6*)needle->unkd0)->func_slot2C();
            needle->unk198 = 0;
            needle->unk19c = 5;
            Battle387B00Object7* hand = (Battle387B00Object7*)self->unk54->control_joint2;

            if (hand->unk61 == 0)
            {
                hand->func_slot60();
            }

            position.x = hand->unk9c;
            position.y = hand->unkac;
            position.z = hand->unkbc;
            position.w = 1.0f;
            clear_vector((LibVector4*)&angles);

            if (needle_index & 0xFF)
            {
                direction = self->unk1e0;
                float yaw = battle_get_angle_between(&angles, &direction, 0);
                yaw += 0.017453292f * (15.0f - 30.0f * battle_random_fraction());
                func_004CC2D0(yaw, &sine_cosine);
                direction.x = sine_cosine.unk08;
                direction.z = sine_cosine.unk0c;
                float pitch = battle_get_angle_between(&angles, &direction, 1);
                pitch += 0.017453292f * (5.0f - 10.0f * battle_random_fraction());
                direction.y = func_004CC690(pitch);
                func_004CF5E0(&direction);
            }
            else
            {
                func_004CCBE0(((u8*)&self->unk54->rotation), &direction);
                goal = target_actor->position;
                float distance = vector_distance(&position, &goal);
                goal.x = position.x + direction.x * distance;
                float height = target_actor->height;
                goal.y -= 0.75f * height;
                goal.z = position.z + direction.z * distance;
                void* out = &direction;
                vu0_subtract_xyz(out, &goal, &position);
                func_004CF5E0(&direction);
                self->unk1e0 = direction;
            }

            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(needle->unk90, &angles);
            vu0_move_along_xyz(&position, &position, &direction, 20.0f);
            needle->unk60 = position;
            s32 shape_entry = battle_get_indexed_entry((BattleIndexedData*)file_index, 1);
            s32 shape_data = battle_copy_aligned(shape_entry, battle_get_indexed_entry((BattleIndexedData*)file_index, 2) - shape_entry);
            bool has_failed = 1;

            if (needle->func_slot50(battle_get_indexed_entry((BattleIndexedData*)file_index, 0), shape_data, 1) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), needle, 1, 2);

                if (slot >= 0)
                {
                    if (self->unkd6_bits.bit6 != 0)
                    {
                        u32 chain_bonus = self->unk54->get_chain_bonus() & 0xFF;
                        needle->unk1d4 = 0.0625f * chain_bonus;
                    }

                    needle->unk230 = self->unk138;
                    set_slot(&self->unke0[needle_index & 0xFF], slot, 2);
                    has_failed = 0;
                    start_model_effect_sequencer((BattleFireBoltEffect*)(Battle3B3AB0Object3*)needle,
                                                 (void*)battle_get_indexed_entry((BattleIndexedData*)file_index, 4), 1);
                }
            }

            if (has_failed)
            {
                needle->func_slot10();
                needle = 0;
                func_00121FE0(0);
            }
        }

        self->unke0[needle_index & 0xFF].effect = (BattleEffect*)needle;
    }
}

struct Battle388210Object4Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle388210Object4
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0x1];
    float unk18;
    float unk1c;
    float unk20;
    u8 unk24[0x24];
    s32 unk48;
    u8 unk4c[0x4];
    s32 unk50;
    BattleActor* unk54;
    u8 unk58[0x7E];
    union
    {
    u8 unkd6;
    Battle388210Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[10];
    Battle388210Object2* unk130;
    s16 unk134;
    s16 unk136;
    s32 unk138;
    s16 unk13c;
    s16 unk13e;
};

struct Battle388210Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x16D];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[20];
    u8 unk234;
};

class Battle388210Object2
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

    virtual void func_slot5C(void* value0, s32 value1);
};

class Battle388210Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);
};

/**
 * @brief Run the spell Ice Needles: shoot 5 to 10 needles by the level of the spell, show where they break and end when all are gone.
 * @param self Spell script.
 */
void update_ice_needle_spell(Battle388210Object4* self)
{
    if (g_battle->status->pause_flags == 0)
    {
        switch (self->unk14)
        {
        case 0:
            create_magic_start_rings((BattleMagicScript*)self, 0, 1.0f);
            self->unk48 = 0;
            self->unk14 = 1;
            s32 level = self->unk54->get_ability_mastery(5);

            if (level < 0)
            {
                level = -level;
            }

            switch (level)
            {
            case 0:
                self->unk16 = 0;
                break;
            case 3:
            case 2:
            case 1:
                self->unk16 = 5;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                self->unk16 = 7;
                break;
            default:
                self->unk16 = 10;
                break;
            }
        case 1:
            s32 needle_count = self->unk16;

            if (self->unk15 < needle_count)
            {
                float delay = self->unk1c - g_frame_ticks;
                self->unk1c = delay;

                if (delay <= 0.0f)
                {
                    create_ice_needle((Battle387B00Object9*)self);
                    self->unk15++;
                    self->unk1c = 5.0f;
                }
            }

            bool all_finished = 1;

            for (s32 index = 0; index < needle_count; index++)
            {
                Battle388210Object* needle = (Battle388210Object*)self->unke0[index].effect;

                if (needle != 0)
                {
                    if (needle->unk1dd != 0)
                    {
                        battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unke0[index].pool, self->unke0[index].slot);
                        self->unke0[index].effect = 0;

                        if (needle->unk234 != 0 && g_battle->status->phase < 6)
                        {
                            Battle388210Object2* hit_particles = self->unk130;

                            if (hit_particles != 0)
                            {
                                hit_particles->func_slot5C(needle->unk220, 4);
                            }

                            Battle388210Object3* hit_place = (Battle388210Object3*)operator new(0x210, 0);

                            if (hit_place != 0)
                            {
                                hit_place = (Battle388210Object3*)func_004DAD90(hit_place);
                            }

                            if (hit_place != 0)
                            {
                                FieldVec4A position = needle->unk60;
                                hit_place->func_slot20(&position);
                                void* sequencer = start_transform_sequencer((Battle3ACD10Object2*)hit_place,
                                                                            (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, 5), 1);

                                if (sequencer != 0)
                                {
                                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                                }
                            }
                        }
                    }
                    else
                    {
                        all_finished = 0;
                    }
                }
            }

            if ((all_finished && self->unk15 >= needle_count) || g_battle->status->phase >= 6)
            {
                self->unk14 = 2;
            }

            break;
        case 2:
            if (!(self->unk20 < 120.0f))
            {
                self->unk14 = 3;

                if (self->unk130 != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk136, self->unk134);
                    self->unk130 = 0;
                }

                if (self->unk138 != 0)
                {
                    battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->unk13e, self->unk13c);
                    self->unk138 = 0;
                }
            }

            self->unk20 += g_frame_ticks;
            break;
        case 3:
            if (self->unkd6_bits.bit1 != 0)
            {
                self->unkd6_bits.bit4 = 1;
                self->unk50 = 0;
                self->unkd6_bits.bit0 = 0;
            }

            break;
        default:
            self->unk14 = 3;
            break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float time = self->unk18;
            time += g_frame_ticks;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = time;
        }
    }
}
