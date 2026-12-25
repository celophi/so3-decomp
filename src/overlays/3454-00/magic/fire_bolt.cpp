#include "overlays/3454-00/magic/fire_bolt.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/magic/magic_start_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

float func_004CCBE0(void* object0, void* object1);

struct Battle38D680Object2Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle38D680Object2
{
    s16 unk00;
    u8 unk02[0x12];
    s8 unk14;
    s8 unk15;
    u8 unk16[0x32];
    s32 unk48;
    u8 unk4c[0x8];
    BattleActor* unk54;
    void* unk58;
    u8 unk5c[0x7A];
    union
    {
    u8 unkd6;
    Battle38D680Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    BattleMagicScriptEffect unke0[4];
};

class Battle38D680Object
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

struct Battle38D680Object7
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

/**
 * @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions.
 * @param self Spell script.
 */
void create_fire_bolts(Battle38D680Object2* self)
{
    s32 shape_entry = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)1);
    s32 shape_size = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)2) - shape_entry;
    Battle38D680Object* hand = (Battle38D680Object*)self->unk54->control_joint2;

    if (hand->unk61 == 0)
    {
        hand->func_slot60();
    }

    FieldVec4A hand_position;
    hand_position.x = hand->unk9c;
    hand_position.y = hand->unkac;
    hand_position.z = hand->unkbc;
    hand_position.w = 1.0f;
    u8 made_count = 0;
    s32 level = self->unk54->get_ability_mastery(1);

    if (level < 0)
    {
        level = -level;
    }

    s32 count;

    switch (level)
    {
    case 0:
        count = 0;
        break;
    case 2:
    case 1:
        count = 1;
        break;
    case 5:
    case 4:
    case 3:
        count = 2;
        break;
    case 8:
    case 7:
    case 6:
        count = 3;
        break;
    default:
        count = 4;
        break;
    }

    self->unk15 = count;
    void* target_actor = self->unk58;

    for (s32 index = 0; index < count; index++)
    {
        BattleFireBoltEffect* bolt = new (0) BattleFireBoltEffect;

        if (bolt != 0)
        {
            bolt->target = target_actor;
            bolt->unk338 = self->unk54;
            static_cast<BattleEffectOwner&>(*bolt).link_owner();
            bolt->attack_kind = 0;
            bolt->attack_index = 1;

            if (count == 1 || index == 3)
            {
                bolt->rotation = ((Battle38D680Object7*)self->unk54->sound_emitter)->unk30;
            }
            else
            {
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                FieldVec4A direction;
                func_004CCBE0(&((Battle38D680Object7*)self->unk54->sound_emitter)->unk30, &direction);

                if (index <= 1)
                {
                    float angle = battle_get_angle_between(&angles, &direction, (u8)0);

                    if (index == 0)
                    {
                        angle += 0.43633232f;
                    }
                    else
                    {
                        angle -= 0.43633232f;
                    }

                    FieldVec4A sine_cosine;
                    func_004CC2D0(angle, &sine_cosine);
                    direction.x = sine_cosine.z;
                    direction.z = sine_cosine.w;
                }
                else
                {
                    direction.y -= func_004CC690(0.43633232f);
                }

                func_004CF5E0(&direction);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0(&bolt->rotation, &angles);
            }

            FieldVec4A position = hand_position;
            FieldVec4A facing;
            func_004CCBE0(((u8*)&self->unk54->rotation), &facing);
            position.x += 20.0f * facing.x;
            position.z += 20.0f * facing.z;
            bolt->position = position;
            s32 shape_data = battle_copy_aligned(shape_entry, shape_size);
            bool has_failed = 1;

            if (bolt->load((void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)0), shape_data, 1) & 0xFF)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    bolt->power_rate = from_sixteenths(self->unk54->get_chain_bonus());
                }

                s32 sequence_data = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)4);
                bolt->explosion_data = battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)2);
                bolt->explosion_sequence = sequence_data;
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, bolt, (s32)1, (s32)2);

                if (slot >= 0)
                {
                    self->unke0[index].slot = slot;
                    self->unke0[index].pool = 2;
                    has_failed = 0;
                    made_count++;
                }
            }

            if (has_failed)
            {
                bolt->destroy();
                bolt = 0;
                func_00121FE0(0);
            }
        }

        self->unke0[index].effect = (BattleEffect*)bolt;
    }

    if (!(made_count & 0xFF))
    {
        self->unk14 = 3;
    }

    self->unk48 = (s32)battle_start_sequencer(self->unk54, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkd8, (s32)3));
}

struct Battle38DB70Object8Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle38DB70Object8
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16[0x2];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    BattleActor* unk54;
    u8 unk58[0x7E];
    union
    {
    u8 unkd6;
    Battle38DB70Object8Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    BattleMagicScriptEffect unke0[1];
};

struct Battle38DB70Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};
class Battle38DB70Object3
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
    s32 unk828;
    s32 unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x50];
    Battle38DB70Object5 unk970;
    Battle38DB70Object5 unk9b0;
};

class Battle38DB70Object4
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

struct Battle38DB70Object7
{
    u8 unk00[0x1DD];
    u8 unk1dd;
};

static inline void set_shape(Battle38DB70Object5* shape, const FieldVec4A& size, const FieldVec4A& half_size)
{
    shape->unk00 = size;
    vu0_scale_xyz(&shape->unk10, &half_size, 0.5f);
    shape->unk30 = -500.0f;
    shape->unk34 = -300.0f;
    shape->unk34 *= 0.5f;
}

/**
 * @brief Run the spell Fire Bolt: shoot the bolts with a wave at the hand of the caster and end when all bolts are gone.
 * @param self Spell script.
 */
void update_fire_bolt_spell(Battle38DB70Object8* self)
{
    bool all_finished;
    s32 bolt_count;
    FieldVec4A direction;
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A growth;
    BattleStatus* status = g_battle->status;

    if (status->pause_flags == 0)
    {
        switch (self->unk14)
        {
        case 0:
            self->unk14 = 1;
            create_magic_start_rings((BattleMagicScript*)self, 0, 1.0f);
            create_fire_bolts((Battle38D680Object2*)self);
            break;
        case 1:
            if (status->phase >= 6)
            {
                self->unk14 = 2;
            }
            else if (!(self->unk18 < 12.0f))
            {
                void* allocated = (void*)func_00100AC0(0xAC0, 0);

                if (allocated != 0)
                {
                    allocated = func_003977D0((Battle3977D0Object*)allocated);
                }

                Battle38DB70Object3* wave = (Battle38DB70Object3*)allocated;

                if (wave != 0)
                {
                    set_shared_texture((Battle39B040Object2*)wave, 0x12, -1);
                    func_004CCBE0((void*)((s32)self->unk54->sound_emitter + 0x30), &direction);
                    wave->unk910 = direction;
                    Battle38DB70Object4* hand = (Battle38DB70Object4*)self->unk54->control_joint2;

                    if (hand->unk61 == 0)
                    {
                        hand->func_slot60();
                    }

                    position.x = hand->unk9c;
                    position.y = hand->unkac;
                    position.z = hand->unkbc;
                    position.w = 1.0f;
                    position.x += 20.0f * direction.x;
                    position.z += 20.0f * direction.z;
                    wave->func_slot20(&position);
                    set_ring_shape((Battle3AE210Object*)wave, 0x804060FF, 0x804060FF, 80.0f, 40.0f, 0.0f);
                    wave->unk828 = 0;
                    wave->unk82c = 0;
                    clear_vector((LibVector4*)&size);
                    size.x = size.y = 500.0f;
                    clear_vector((LibVector4*)&growth);
                    growth.x = growth.y = 200.0f;
                    Battle38DB70Object5* start_shape = &wave->unk970;
                    set_shape(start_shape, size, growth);
                    Battle38DB70Object5* end_shape = &wave->unk9b0;
                    set_shape(end_shape, size, growth);
                    bool was_added = 0;

                    if (wave->func_slot108(end_shape, start_shape) != 0)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 0, 2);

                        if (slot >= 0)
                        {
                            was_added = 1;
                            wave->unk820 = 2;
                            wave->unk824 = slot;
                        }
                    }

                    if (!was_added)
                    {
                        wave->func_slot10();
                        func_00121FE0(0);
                    }
                }

                self->unk14 = 2;
            }

            break;
        case 2:
            bolt_count = self->unk15;
            all_finished = 1;
            s32 index = 0;

            while (index < bolt_count)
            {
                Battle38DB70Object7* bolt = (Battle38DB70Object7*)self->unke0[index].effect;

                if (bolt != 0)
                {
                    if (bolt->unk1dd == 0)
                    {
                        all_finished = 0;
                    }
                    else
                    {
                        s32 bolt_slot = self->unke0[index].slot;
                        battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), self->unke0[index].pool, bolt_slot);
                        self->unke0[index].effect = 0;
                    }
                }

                index++;
            }

            if (all_finished)
            {
                self->unk14 = 3;
            }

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
            float time = self->unk18 + D_1B6688;
            self->unk18 = time;

            if (!(time < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}
