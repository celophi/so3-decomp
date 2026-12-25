#include "overlays/3454-00/skills/fairy_arts_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/peppita.h"

class Battle2B2050Object;
class BattleEffect;
class LibTransform;

struct BattlePartSet;

struct Battle2BCD40Object;
struct Battle2BD0D0Object4;
struct Battle39EEB0Object;
struct Battle3B5870Object;

extern u8 D_15FF60[];
extern u8 D_15FF84[];
extern float D_3E0540[];
extern float D_3E0544[];
extern u8 D_3E0800[];
extern u8 D_3E0810[];
extern u8 D_3E0820[];

struct Battle2BCCD0Object
{
    u8 unk00[0x368];
    float unk368;
    u8 unk36c[0x1];
    s8 unk36d;
    u8 unk36e[0x102];
    s8 unk470;
};

/**
 * @brief Cancel the attack. It leaves at the next of three exit times, or runs on to its end if all have passed.
 * @param self Fairy effect.
 */
void cancel_fairy_arts(Battle2BCCD0Object* self)
{
    self->unk470 = 1;

    for (s32 i = 0; i < 3; i++)
    {
        s32 row = i * 2;

        if (!!(self->unk368 <= D_3E0540[row]))
        {
            self->unk36d = i;
            return;
        }
    }

    self->unk36d = 100;
}

struct Battle2BCD40Object
{
    u8 unk00[0x541];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    union
    {
    u8 unk542;
    BattleFlagBits unk542_bits;
    };
    u8 unk543[0x81];
    s32 unk5c4;
    s32 unk5c8;
    u8 unk5cc[0x168];
    float unk734;
    float unk738;
};

// TODO: this one only matches with copy propagation off; I haven't worked out what the original did.
#pragma push
#pragma opt_propagation off
/**
 * @brief Hit an actor. The step of the attack decides how far the actor is thrown.
 * @param self Fairy effect.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_fairy_arts(BattleFairyArtsEffect* self, void* origin, void* point, void* hit_actor)
{
    Battle2BCD40Object* owner = (Battle2BCD40Object*)self->unk338;
    owner->unk542_bits.overrides_silent_hit = 1;
    owner->unk5c4 = 0x20;
    s32 state = self->state;

    if (state == 0xB)
    {
        owner->unk541_bits.touches_ground = 1;
        owner->unk542_bits.silent_hit = 1;
        owner->unk734 = 15.0f;
        owner->unk738 = 25.0f;
        owner->unk5c8 = 0xFF;
    }
    else if (state == 3)
    {
        owner->unk541_bits.touches_ground = 1;
        owner->unk542_bits.silent_hit = 1;
        *(s32*)&owner->unk734 = 0;
        owner->unk738 = 45.0f;
        owner->unk5c8 = 0xFF;
    }

    battle_apply_attack_hit(owner, hit_actor, point, self->attack_kind, self->attack_index, origin, (s32)(self->power_rate * self->power), 0, 0);
    owner->unk541_bits.touches_ground = 0;
    owner->unk542_bits.overrides_silent_hit = 0;
    owner->unk542_bits.silent_hit = 0;
}
#pragma pop

/** @brief Find the fairy and the two impact points in the model. */
void BattleFairyArtsEffect::on_model_created()
{
    void* model = this->model;
    fairy_node = (void*)func_00473940(model, (const char*)D_3E0800);
    impact_node = (void*)func_00473940(model, (const char*)D_3E0810);
    second_impact_node = (void*)func_00473940(model, (const char*)D_3E0820);
}

class Battle2BCF30Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0, void* value1);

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

    virtual s32 func_slot108(s32 value0);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x20];
    float unk95c;
    float unk960;
    u8 unk964[0x4];
    s32 unk968;
    float unk96c;
    s8 unk970;
    u8 unk971;
    s8 unk972;
    u8 unk973[0x1];
    s8 unk974;
};

/**
 * @brief Create the effect on the ground below the fairy.
 * @param self Fairy effect.
 */
void create_fairy_arts_ring(BattleFairyArtsEffect* self)
{
    FieldVec4A position;

    if (g_battle->status->phase <= 5)
    {
        Battle2BCF30Object* ring = (Battle2BCF30Object*)operator new(0x980, 0);

        if (ring != 0)
        {
            ring = (Battle2BCF30Object*)func_0039EEB0((Battle39EEB0Object*)ring);
        }

        if (ring != 0)
        {
            LibTransform* transform = (LibTransform*)self->fairy_node;

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            Battle2B2050Object* fairy_node = (Battle2B2050Object*)self->fairy_node;
            position.x = fairy_node->unk9c;
            position.y = fairy_node->unkac;
            position.z = fairy_node->unkbc;
            position.w = 1.0f;
            position.y = 0.0f;
            ring->func_slot20(&position, fairy_node);
            ring->unk972 = 1;
            ring->unk960 = 5.0f;
            ring->unk972 = 1;
            ring->unk95c = 7.0f;
            ring->unk968 = 0x80000000;
            ring->unk970 = 0x18;
            ring->unk971 = 7;
            ring->unk96c = ring->unk971 - 1;
            bool is_registered = 0;
            ring->unk974 = 0;
            ring->unk938 = 0;

            if (ring->func_slot108(1) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

                if (slot >= 0)
                {
                    is_registered = 1;
                    ring->unk820 = 2;
                    ring->unk824 = slot;
                }
            }

            if (!is_registered)
            {
                ring->func_slot10();
                ring = 0;
                FlushCache(0);
            }
        }

        self->ground_ring = (BattleEffect*)ring;
    }
}

struct Battle2BD0D0Object9
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    u8 unk2b0[160];
    float unk350;
    u8 unk354[0x14];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0xF2];
    Battle2B2050Object* unk460;
    Battle2BD0D0Object4* unk464;
    Battle2B2050Object* unk468;
    Battle2B2050Object* unk46c;
    u8 unk470;
};

class Battle2BD0D0Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle2BD0D0Object4
{
    u8 unk00[0x820];
    u8 unk820[320];
    float unk960;
    u8 unk964[0xE];
    s8 unk972;
};

class Battle2BD0D0Object5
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
 * @brief Update the fairy.
 *
 * It appears on the ground, hits in four phases with different hit shapes and leaves again.
 *
 */
void BattleFairyArtsEffect::update()
{
    Battle2BD0D0Object9* self = (Battle2BD0D0Object9*)this;
    float ground;
    FieldVec4A position;
    FieldVec4A hit_position;
    FieldVec4A hit_position2;
    FieldVec4A hit_position3;
    FieldVec4A hit_position4;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    Battle2B2050Object* fairy_node = self->unk460;

    if (fairy_node->unk61 == 0)
    {
        fairy_node->func_slot60();
    }

    Battle2B2050Object* fairy_node2 = self->unk460;
    BattleState* battle = g_battle;
    position.x = fairy_node2->unk9c;
    position.y = fairy_node2->unkac;
    position.z = fairy_node2->unkbc;
    position.w = 1.0f;
    battle_sample_ground_height(battle->app->stage_holder->stage, &position, (Battle265660Object3*)&ground);
    position = self->unk60;
    position.y = ground;
    self->unk60 = position;
    func_003B2750((Battle3B2750Object11*)self);
    u8 state = self->unk36c;
    float time = self->unk368;

    switch (state)
    {
    case 0:
        if (self->unk470 != 0)
        {
            ((Battle2BD0D0Object3*)self->unk290)->func_slot0C();
        }
        else if (!(time < 70.0f))
        {
            self->unk36c = 1;
            create_fairy_arts_ring((BattleFairyArtsEffect*)self);
        }

        break;
    case 1:
        if (self->unk464 != 0)
        {
            float level = 100.0f * (0.1f * (time - 70.0f));
            level = ee_min(level, 100.0f);
            Battle2BD0D0Object4* effect = self->unk464;
            effect->unk960 = level;
            effect->unk972 = 1;
        }

        if (!(time < 80.0f))
        {
            self->unk36c = 2;
        }

        break;
    case 2:
        if (!(time < 100.0f))
        {
            self->unk36c = 3;
            self->unk350 = 30.0f;
        }

        break;
    case 3:
        hit_position = self->unk60;
        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position, 0xF, 0x20);

        if (!(time < 145.0f))
        {
            self->unk36c = 4;
        }

        break;
    case 4:
        if (!(time < 112.0f))
        {
            self->unk36c = 5;
        }

        break;
    case 5:
        if (self->unk464 != 0)
        {
            float level = 100.0f * (1.0f - 0.1f * (time - 112.0f));
            level = ee_max(level, 0.0f);
            Battle2BD0D0Object4* effect = self->unk464;
            effect->unk960 = level;
            effect->unk972 = 1;
        }

        if (!(time < 122.0f))
        {
            self->unk36c = 6;
            Battle2BD0D0Object4* ring = self->unk464;

            if (ring != 0)
            {
                ((Battle2BD0D0Object5*)ring->unk820)->func_slot0C();
                self->unk464 = 0;
            }
        }

        break;
    case 6:
        if (!(time < 258.0f))
        {
            self->unk36c = 7;
        }

        break;
    case 7:
        Battle2B2050Object* impact_node = self->unk468;

        if (impact_node != 0)
        {
            if (impact_node->unk61 == 0)
            {
                impact_node->func_slot60();
            }

            hit_position2.x = impact_node->unk9c;
            hit_position2.y = impact_node->unkac;
            hit_position2.z = impact_node->unkbc;
            hit_position2.w = 1.0f;
        }
        else
        {
            hit_position2 = self->unk60;
            hit_position2.y -= 120.0f;
        }

        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position2, 0xF, 4);

        if (!(time < 280.0f))
        {
            self->unk36c = 8;
        }

        break;
    case 8:
        if (!(time < 314.0f))
        {
            self->unk36c = 9;
        }

        break;
    case 9:
        Battle2B2050Object* impact_node2 = self->unk46c;

        if (impact_node2 != 0)
        {
            if (impact_node2->unk61 == 0)
            {
                impact_node2->func_slot60();
            }

            hit_position3.x = impact_node2->unk9c;
            hit_position3.y = impact_node2->unkac;
            hit_position3.z = impact_node2->unkbc;
            hit_position3.w = 1.0f;
        }
        else
        {
            hit_position3 = self->unk60;
            hit_position3.y -= 50.0f;
        }

        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position3, 0xF, 8);

        if (!(time < 325.0f))
        {
            self->unk36c = 10;
        }

        break;
    case 10:
        if (!(time < 366.0f))
        {
            self->unk36c = 0xB;
            self->unk350 = 10.0f;
        }

        break;
    case 0xB:
        hit_position4 = self->unk60;
        hit_position4.y -= 150.0f;
        test_effect_hit((Battle3B5870Object*)self->unk290, &hit_position4, 0xF, 0x10);

        if (!(time < 420.0f))
        {
            self->unk36c = 0xC;
        }

        break;
    case 0xC:
        if (!(time < 555.0f))
        {
            self->unk36c = 0xD;
            create_fairy_arts_ring((BattleFairyArtsEffect*)self);
        }

        break;
    case 0xD:
        if (self->unk464 != 0)
        {
            float level = 150.0f * (0.1f * (time - 555.0f));
            level = ee_min(level, 150.0f);
            Battle2BD0D0Object4* effect = self->unk464;
            effect->unk960 = level;
            effect->unk972 = 1;
        }

        if (!(time < 565.0f))
        {
            self->unk36c = 0xE;
        }

        break;
    case 0xE:
        if (!(time < 590.0f))
        {
            self->unk36c = 0xF;
        }

        break;
    case 0xF:
        if (self->unk464 != 0)
        {
            float level = 150.0f * (1.0f - 0.1f * (time - 590.0f));
            level = ee_max(level, 0.0f);
            Battle2BD0D0Object4* effect = self->unk464;
            effect->unk960 = level;
            effect->unk972 = 1;
        }

        if (!(time < 600.0f))
        {
            self->unk36c = 0x10;
            Battle2BD0D0Object4* ring2 = self->unk464;

            if (ring2 != 0)
            {
                ((Battle2BD0D0Object5*)ring2->unk820)->func_slot0C();
                self->unk464 = 0;
            }
        }

        break;
    case 0x10:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            ((Battle2BD0D0Object3*)self->unk290)->func_slot0C();
        }

        break;
    }

    if (self->unk470 != 0)
    {
        s32 kind = self->unk36d;

        switch (kind)
        {
        case 0:
        case 1:
        case 2:
            kind = (u8)(kind * 2);

            if (time >= D_3E0540[kind])
            {
                if (self->unk36d == 0)
                {
                    vu0_move_against_xyzw(&self->unk60, &self->unk60, self->unk2b0, 71.0f);
                }

                self->unk36c = 0xC;
                self->unk36d = 100;
                skip_motion_movement((BattlePartSet*)self->unk1f0);
                time = D_3E0544[(u8)kind];
                battle_set_part_frame((BattlePartSet*)self->unk1f0, time);
                time -= D_1B6688;
            }

            break;
        }
    }

    time += D_1B6688;
    self->unk368 = time;
}
#pragma pop

struct Battle2BD890ObjectBase
{
    u8 unk00[0x18];
};

class Battle2BD890Object : public Battle2BD890ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Destroy the fairy and release its effect on the ground. */
BattleFairyArtsEffect::~BattleFairyArtsEffect()
{
    s32 ring = (s32)ground_ring;

    if (ring != 0)
    {
        ((Battle2BD890Object*)(ring + 0x820))->func_slot0C();
    }
}

struct Battle2BD950Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0xF7];
    s32 unk464;
    u8 unk468[0x8];
    s8 unk470;
};

/**
 * @brief Create the fairy effect.
 * @param self Effect to set up.
 * @return The effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002BD950(Battle2BD950Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_15FF60;
    self->unk2a8 = (s32)D_15FF84;
    self->unk36c = 0;
    self->unk464 = 0;
    self->unk470 = 0;
    return self;
}

/**
 * @brief Stop the ability and let the fairy leave at its next exit time.
 * @param self Peppita.
 */
void stop_fairy_arts(BattlePeppitaActor* self)
{
    self->ability_active = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2BCCD0Object* effect = (Battle2BCCD0Object*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded)
            {
                s32 i = 0;
                effect->unk470 = 1;
                sequencer = 0;
            loop_6:

                if (!!(effect->unk368 <= ((float*)D_3E0540)[(s32)sequencer]))
                {
                    effect->unk36d = i;
                }
                else
                {
                    i++;
                    sequencer = (u8*)sequencer + 2;

                    if (i >= 3)
                    {
                        effect->unk36d = 100;
                    }
                    else
                    {
                        goto loop_6;
                    }
                }
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}
