#include "overlays/3253-00/effects/magic_charge_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/effects/tail_line_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle3A1B60Object4;
class Battle3A1B60Object;
class Battle3A1D70Object3;
class Battle3A1D70Object4;
class Battle3A1D70Object5;
class Battle3A1D70Object6;
class Battle3A1D70Object7;
class Battle3A1D70Object8;
class Battle3A1D70Object9;
class Battle3A2630Object10;
class Battle3A2630Object11;
class Battle3A2630Object3;
class Battle3A2630Object4;
class Battle3A2630Object5;
class Battle3A2630Object7;
class Battle3A2630Object;
class Battle3A3200Object6;
class Battle3A3200Object;
class Battle3A3460Object;
class BattleActor;
struct Battle262920Object;
struct Battle2631D0Object2;
struct Battle2631D0Object3;
struct Battle3A1B60Object3;
struct Battle3A1D70Object10;
struct Battle3A1D70Object2;
struct Battle3A2630Object19;
struct Battle3A2630Object6;
struct Battle3A3200Object8;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

struct Battle3A1B60Object2
{
    u8 unk00[0x2C];
    Battle3A1B60Object* unk2c;
    s32 unk30;
    u8 unk34[0x10];
    Battle3A1B60Object3* unk44;
    u8 unk48[0x21];
    s8 unk65;
    u8 unk66;
};

class Battle3A1B60Object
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

struct Battle3A1B60Object3
{
    Battle3A1B60Object4* unk00;
};

class Battle3A1B60Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* object0);
};

/**
 * @brief End the magic charge effect.
 * @param self Charge effect to work on.
 */
void end_magic_charge(Battle3A1B60Object2* self)
{
    FieldVec4A position;
    self->unk65 = 3;
    void* sequencer = (void*)self->unk30;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->unk30 = 0;
    }

    if (self->unk66 != 0 && self->unk44 != 0)
    {
        LibTransform* node = (LibTransform*)self->unk2c;

        if (!node->matrix_ready)
        {
            node->update_transform_matrix();
        }

        position.x = node->transform.m[0][3];
        position.y = node->transform.m[1][3];
        position.z = node->transform.m[2][3];
        position.w = 1.0f;
        self->unk44->unk00->func_slot20(&position);
    }
}

extern u8 D_16E370[];
extern u8 D_1681DC[];
extern u8 D_168220[];
extern u8 D_168790[];
extern u8 D_16EE50[];
extern u8 D_168CBC[];
extern u8 D_168D00[];
extern u8 D_16F240[];
extern u8 D_16909C[];
extern u8 D_1690E0[];
extern Battle3A2630Object11* D_1B6650;

void* func_00394BC0(Battle39B340Object* self);

struct Battle3A1C20Object2
{
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2c[0x8];
    s32 unk34;
    u8 unk38[0x2C];
    s32 unk60;
    u8 unk64[0x1];
    s8 unk65;
    u8 unk66;
};

struct Battle3A1C20Object
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    s32 unk50;
    u8 unk54[0xC];
};

struct Battle3A1C20ObjectInit : Battle3A1C20Object
{
    Battle3A1C20ObjectInit()
    {
    }

    ~Battle3A1C20ObjectInit();
};

struct Battle3A1C20ObjectMade : Battle3A1C20ObjectInit
{
    Battle3A1C20ObjectMade()
    {
        unk44 = (s32)D_16BB00;
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
        unk44 = (s32)D_16D650;
    }
};

/**
 * @brief Start the release phase of the magic charge effect.
 * @param self Charge effect to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void release_magic_charge(Battle3A1C20Object2* self)
{
    Battle3A1C20Object* line;
    self->unk65 = 2;

    if (self->unk66 != 0 && self->unk34 != 0)
    {
        line = new (646, D_3E9EE0) Battle3A1C20ObjectMade;

        if (line != 0)
        {
            line->unk50 = self->unk34;
            void* actor = (void*)self->unk28;

            if (get_actor_side((BattleActor*)actor) == 0)
            {
                line->unk00 = 32.0f;
                line->unk04 = 32.0f;
                line->unk08 = 128.0f;
                line->unk0c = 128.0f;
                line->unk10 = 32.0f;
                line->unk14 = 32.0f;
                line->unk18 = 128.0f;
                line->unk1c = 0;
            }
            else
            {
                line->unk00 = 128.0f;
                line->unk04 = 32.0f;
                line->unk08 = 32.0f;
                line->unk0c = 128.0f;
                line->unk10 = 128.0f;
                line->unk14 = 32.0f;
                line->unk18 = 32.0f;
                line->unk1c = 0;
            }

            line->unk20 = 15.0f;
            line->unk24 = 3.0f;
            line->unk28 = 0x12;
            self->unk60 = add_tail_line(g_battle->app->tail_lines->unk00, (Battle3BE670Object2*)line);
        }
    }
}

class Battle3A1D70Object16
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x28];
    Battle3A1D70Object4* unk2c;
    Battle3A1D70Object2* unk30;
    Battle3A1D70Object6* unk34;
    Battle3A1D70Object5* unk38;
    Battle3A1D70Object8* unk3c[2];
    Battle3A1D70Object3* unk44;
    Battle3A1D70Object7* unk48;
    float step_time;
    float unk50;
    float unk54;
    float unk58;
    float step_interval;
    float scale_step;
    s32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
};

struct Battle3A1D70Object2
{
    u8 unk00[0x1F6];
    s8 unk1fa;
    s8 unk1fb;
};

class Battle3A1D70Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x228];
    float unk22c;
};

class Battle3A1D70Object3
{
public:
    Battle3A1D70Object9* unk00;
    u8 unk04[0x8];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual u8 func_slot18();
};

class Battle3A1D70Object9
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

    virtual void func_slotFC();

    u8 unk04[0xA7C];
    Battle3A1D70Object10* unka80;
    u8 unka84[0x94];
    float unkb18;
    float unkb1c;
    u8 unkb20[0xC];
    s32 unkb2c;
    u8 unkb30[0x68];
    float unkb98;
};

class Battle3A1D70Object4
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

class Battle3A1D70Object5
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

    virtual void func_slot44(void* value0);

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

    u8 unk04[0x55C];
    FieldVec4A unk560;
    FieldVec4A unk570;
    FieldVec4A unk580;
    u8 unk590[0x290];
    u8 unk820[1];
};

class Battle3A1D70Object6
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

    virtual void func_slot44(void* value0);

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

    u8 unk04[0x2C];
    u8 unk30[1328];
    FieldVec4A unk560;
    FieldVec4A unk570;
    FieldVec4A unk580;
    u8 unk590[0x290];
    u8 unk820[1];
};

class Battle3A1D70Object8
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

    virtual void func_slot44(void* value0);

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

    u8 unk04[0x55C];
    FieldVec4A unk560;
    FieldVec4A unk570;
    FieldVec4A unk580;
    u8 unk590[0x290];
    u8 unk820[1];
};

struct Battle3A3200Object3
{
    s32 unk00;
    s8 unk04;
};

struct Battle3A1D70Object17
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle3A1D70Object18
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle3A1D70Object10
{
    u8 unk00[0x50];
    FieldVec4A unk50;
    u8 unk60[40];
    float unk88;
    u8 unk8c[0x17];
    s8 unka3;
    bool unka4;
    bool unka5;
    bool unka6;
};

class Battle3A1D70Object13
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A1D70Object14
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A1D70Object15
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Set the start and the step of a turning effect and note which axes it moves on.
 * @param target Effect data to change.
 * @param value Start and step.
 * @param scale Factor of the step.
 */
static inline void set_turn(Battle3A1D70Object10* target, FieldVec4A* value, float scale)
{
    float half = scale;
    target->unk50 = *value;
    vu0_load_vf1(value);
    vu0_set_vf2(half);

    if (value->x != 0.0f || value->x != 0.0f)
    {
        target->unka4 = 1;
    }

    if (value->y != 0.0f || value->y != 0.0f)
    {
        target->unka5 = 1;
    }

    if (value->z != 0.0f || value->z != 0.0f)
    {
        target->unka6 = 1;
    }

    vu0_mulx_xyz_vf1_vf1_vf2x();

    if (target->unka4 || target->unka5 || target->unka6)
    {
        target->unka3 = 1;
    }
    else
    {
        target->unka3 = 0;
    }

    vu0_store_grid_frame_vector(target->unk60);
}

/**
 * @brief Update the ball of light that grows while a spell is cast. It appears, grows, follows the hand of the caster, and at the end bursts into sparks while
 * its parts grow and fade.
 * @param self Charge effect to update.
 * @param unused Not used.
 * @param unused2 Not used.
 */
void update_magic_charge(Battle3A1D70Object16* self, s32 unused, s32 unused2)
{
    FieldVec4A position;
    Battle3A1D70Object17 spark_velocity;
    Battle3A1D70Object18 spark_acceleration;
    FieldVec4A spin_range;
    FieldVec4A scale_vector;
    FieldVec4A faded_color;
    FieldVec4A flicker_scale;
    FieldVec4A turned_angles;
    FieldVec4A old_angles;
    FieldVec4A angles;

    if (g_battle->status->pause_flags == 0)
    {
        u8 state = self->unk65;
        float scale = self->unk50;

        switch (state)
        {
        case 0:
            self->func_slot1C();
            self->unk65 = 1;

            if (self->unk30 != 0)
            {
                self->unk30->unk1fb = 1;
            }

            break;
        case 1:
            if (self->unk48 != 0 && self->unk64 == 0)
            {
                float brightness = 0.083333336f * self->unk58;
                brightness = ee_min(brightness, 1.0f);
                self->unk58 += D_1B66B4;
                self->unk48->unk22c = brightness;

                if (!(brightness < 1.0f))
                {
                    self->unk58 = 0.0f;
                    self->unk64++;
                }
            }

            self->step_time += g_frame_ticks;

            if (!(self->step_time < self->step_interval))
            {
                self->step_time = 0.0f;
                scale += self->scale_step;
                scale = ee_min(scale, 1.0f);
            }

            self->unk50 = scale;
            Battle3A1D70Object3* emitter = self->unk44;

            if (emitter != 0)
            {
                emitter->unk00->func_slotFC();
            }

            break;
        case 2:
            if (self->unk66 != 0)
            {
                Battle3A1D70Object4* node = self->unk2c;

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                position.x = node->unk9c;
                position.y = node->unkac;
                position.z = node->unkbc;
                position.w = 1.0f;
                Battle3A1D70Object5* glow = self->unk38;

                if (glow != 0)
                {
                    glow->func_slot20(&position);
                }

                Battle3A1D70Object6* orb = self->unk34;

                if (orb != 0)
                {
                    orb->func_slot20(&position);
                }

                Battle3A1D70Object7* light = self->unk48;

                if (light != 0)
                {
                    light->func_slot20(&position);
                }

                s32 ring_index = 0;

                while (ring_index < 2)
                {
                    Battle3A1D70Object8* ring = self->unk3c[ring_index];

                    if (ring != 0)
                    {
                        ring->func_slot20(&position);
                    }

                    ring_index++;
                }
            }

            break;
        case 3:
            Battle3A1D70Object3* spark_emitter = self->unk44;

            if (spark_emitter != 0)
            {
                Battle3A1D70Object9* spark_model = spark_emitter->unk00;
                spark_model->unkb1c = 30.0f;
                spark_model->unkb18 = 15.0f;
                spark_model->unkb2c = 0;
                spark_model->unkb98 = 2.0f;
                spark_velocity.unk00 = 800.0f;
                spark_velocity.unk04 = 800.0f;
                spark_velocity.unk08 = 800.0f;
                spark_acceleration.unk00 = -500.0f;
                spark_acceleration.unk04 = -500.0f;
                spark_acceleration.unk08 = -500.0f;
                set_spark_velocity((Battle39C3A0Object*)spark_model, (FieldVec4A*)&spark_velocity, &spark_acceleration, 0);
                Battle3A1D70Object10* spark_grid = spark_model->unka80;
                clear_vector((LibVector4*)&spin_range);
                set_turn(spark_grid, &spin_range, 0.5f);
                spark_grid->unk88 = -1.0f;
                spark_emitter->unk00->func_slotFC();
            }

            self->unk65 = 4;
            Battle3A1D70Object2* sequencer = self->unk30;

            if (sequencer != 0)
            {
                sequencer->unk1fa = 1;
            }

            if (self->unk60 >= 0)
            {
                Battle3A3200Object3* tail_line =
                    (Battle3A3200Object3*)(g_battle->app->tail_lines->unk04->unk14 + (self->unk60 << 7) + 120);
                tail_line->unk04 = 1;
                tail_line->unk00 = 0;
                self->unk60 = -1;
            }

            break;
        case 4:
            if (self->unk48 != 0)
            {
                float brightness2 = 1.0f - 0.125f * self->unk58;
                brightness2 = ee_max(brightness2, 0.0f);
                self->unk58 += D_1B66B4;
                self->unk48->unk22c = brightness2;

                if (brightness2 <= 0.0f)
                {
                    Battle3A1D70Object7* old_light = self->unk48;

                    if (old_light != 0)
                    {
                        old_light->func_slot10();
                        self->unk48 = 0;
                    }
                }
            }

            bool is_faded = 0;
            s32 ticks = (s32)D_1B66B4;

            for (s32 i = 0; i < ticks; i++)
            {
                scale *= 1.05f;
            }

            self->unk50 = scale;
            scale_vector.x = scale;
            scale_vector.y = scale;
            scale_vector.z = scale;
            float new_alpha = self->unk54;
            new_alpha -= 0.125f * D_1B66B4;
            float alpha = new_alpha;
            alpha = ee_max(alpha, 0.0f);
            self->unk54 = alpha;
            faded_color.x = 1.0f;
            faded_color.y = 1.0f;
            faded_color.z = 1.0f;
            faded_color.w = alpha;

            if (alpha <= 0.0f)
            {
                is_faded = 1;
            }

            Battle3A1D70Object5* fading_glow = self->unk38;

            if (fading_glow != 0)
            {
                fading_glow->func_slot44(&scale_vector);
                fading_glow->unk570 = faded_color;
                vu0_multiply_xyzw(&fading_glow->unk580, &fading_glow->unk560, &fading_glow->unk570);

                if (is_faded)
                {
                    ((Battle3A1D70Object13*)fading_glow->unk820)->func_slot0C();
                    self->unk38 = 0;
                }
            }

            Battle3A1D70Object6* fading_orb = self->unk34;

            if (fading_orb != 0)
            {
                fading_orb->func_slot44(&scale_vector);
                fading_orb->unk570 = faded_color;
                vu0_multiply_xyzw(&fading_orb->unk580, &fading_orb->unk560, &fading_orb->unk570);

                if (is_faded)
                {
                    ((Battle3A1D70Object14*)fading_orb->unk820)->func_slot0C();
                    self->unk34 = 0;
                }
            }

            s32 ring_index2 = 0;

            while (ring_index2 < 2)
            {
                Battle3A1D70Object8* fading_ring = self->unk3c[ring_index2];

                if (fading_ring != 0)
                {
                    fading_ring->func_slot44(&scale_vector);
                    fading_ring->unk570 = faded_color;
                    vu0_multiply_xyzw(&fading_ring->unk580, &fading_ring->unk560, &fading_ring->unk570);

                    if (is_faded)
                    {
                        ((Battle3A1D70Object15*)fading_ring->unk820)->func_slot0C();
                        self->unk3c[ring_index2] = 0;
                    }
                }

                ring_index2++;
            }

            if (self->unk48 == 0 && is_faded)
            {
                self->unk65 = 5;
            }

            break;
        default:
            Battle3A1D70Object3* last_emitter = self->unk44;

            if (last_emitter == 0 || !(last_emitter->func_slot18() & 0xFF))
            {
                self->func_slot20();
            }

            break;
        }

        if (self->unk65 <= 2)
        {
            scale *= 0.95f + 0.099999964f * battle_random_fraction();
            flicker_scale.x = scale;
            flicker_scale.y = scale;
            flicker_scale.z = scale;
            Battle3A1D70Object5* scaled_glow = self->unk38;

            if (scaled_glow != 0)
            {
                scaled_glow->func_slot44(&flicker_scale);
            }

            Battle3A1D70Object6* scaled_orb = self->unk34;

            if (scaled_orb != 0)
            {
                scaled_orb->func_slot44(&flicker_scale);
                void* matrix = self->unk34->unk30;
                ((LibVector4*)&angles)->func_004CDA40((const LibVector4*)matrix);
                turned_angles = angles;
                old_angles = angles;
                turned_angles.x += 0.02617994f;
                turned_angles.z += 0.05235988f;
                func_004E8EE0(matrix, &turned_angles);
            }

            s32 ring_index3 = 0;

            while (ring_index3 < 2)
            {
                Battle3A1D70Object8* scaled_ring = self->unk3c[ring_index3];

                if (scaled_ring != 0)
                {
                    scaled_ring->func_slot44(&flicker_scale);
                }

                ring_index3++;
            }
        }
    }
}

struct Battle3A2630Object12
{
    u8 unk00[0x28];
    s32 unk28;
    Battle3A2630Object* unk2c;
    u8 unk30[0x4];
    Battle3A2630Object4* unk34;
    Battle3A2630Object5* unk38;
    Battle3A2630Object7* unk3c[2];
    Battle3A2630Object3* unk44;
    Battle3A2630Object10* unk48;
    u8 unk4c[0xC];
    s32 unk58;
    u8 unk5c[0xC];
    s8 unk64;
    u8 unk65[0x2];
    u8 unk67;
};

class Battle3A2630Object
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

class Battle3A2630Object3
{
public:
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

struct Battle3A2630Object4Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3A2630Object4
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

    virtual void func_slot44(void* value0);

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

    virtual s32 func_slot108();

    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x52F];
    union
    {
        u8 unk59d;
        Battle3A2630Object4Bits59d unk59d_bits;
    };
    u8 unk59e[0xA2];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x10];
    s32 unk838;
    u8 unk83c[0xE8];
    s32 unk924;
    u8 unk928[0x10];
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    s8 unk946;
    u8 unk947[0x3];
    s8 unk94a;
    u8 unk94b[0xD];
    float unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    s8 unk962;
    s8 unk963;
};

struct Battle3A2630Object14
{
    u8 unk00[0x4];
    Battle3A2630Object19* unk04;
};

struct Battle3A2630Object19
{
    u8 unk00[0x260];
    s32 unk260;
    s32 unk264;
};

class Battle3A2630Object5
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

    virtual void func_slot44(void* value0);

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

    virtual s32 func_slot108();

    u8 unk04[0x6A];
    s16 unk6e;
    u8 unk70[0x5D0];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x10];
    s32 unk838;
    u8 unk83c[0xE4];
    Battle3A2630Object6* unk920;
    u8 unk924[0x14];
    s32 unk938;
    u8 unk93c[0xB];
    s8 unk947;
    u8 unk948[0x2];
    s8 unk94a;
    u8 unk94b[0x5];
    float unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

struct Battle3A2630Object6
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x22];
    s8 unk3c;
    s8 unk3d;
};

class Battle3A2630Object7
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

    virtual void func_slot44(void* value0);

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

    virtual void func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    float unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x18];
    s32 unk938;
    u8 unk93c[0xE];
    s8 unk94a;
    u8 unk94b[0x5];
    float unk950;
    float unk954;
    s32 unk958;
    float unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s8 unk96c;
    u8 unk96d[0x3];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
    u8 unk9c0[0x30];
    FieldVec4A unk9f0;
    u8 unka00[1];
};

struct Battle3A2630Object8
{
    u8 unk00[0x10];
    u8 unk10[32];
    float unk30;
    float unk34;
};

struct Battle3A2630Object9
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

class Battle3A2630Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x21C];
    float unk220;
    float unk224;
    float unk228;
    s32 unk22c;
    u8 unk230[16];
    u8 unk240[16];
    u8 unk250[16];
    float unk260;
    s32 unk264;
    float unk268;
    u8 unk26c[0x8];
    s32 unk274;
    float unk278;
    float unk27c;
    float unk280;
    u8 unk284[0x4];
    s8 unk288;
    s8 unk289;
    s8 unk28a;
    u8 unk28b;
    s8 unk28c;
    s8 unk28d;
    s8 unk28e;
    s8 unk28f;
    s8 unk290;
    s8 unk291;
    u8 unk292[0x2];
    s32 unk294;
    s32 unk298;
};

class Battle3A2630Object11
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

    virtual void func_slot24(void* value0, s32 value1);
};

struct Battle3A2630Object13
{
    u8 unk00[0x8];
};
struct Battle3A2630Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x4];
    float unk50;
    float unk54;
    u8 unk58[0x28];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x48];
};

struct Battle3A2630Object5Layout
{
    s32 unk00;
    u8 unk04[0x6A];
    s16 unk6e;
    u8 unk70[0x5D0];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x10];
    s32 unk838;
    u8 unk83c[0xE4];
    Battle3A2630Object6* unk920;
    u8 unk924[0x14];
    s32 unk938;
    u8 unk93c[0xB];
    s8 unk947;
    u8 unk948[0x2];
    s8 unk94a;
    u8 unk94b[0x5];
    float unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

struct Battle3A2630Object6Init : Battle3A2630Object6
{
    Battle3A2630Object6Init()
    {
        func_0047B8A0(this);
    }

    ~Battle3A2630Object6Init();
};

struct Battle3A2630Object6Made : Battle3A2630Object6Init
{
    Battle3A2630Object6Made()
    {
        unk00 = (s32)D_16BC50;
        unk00 = (s32)D_16EE20;
        unk19 = 1;
        unk0f = 0x84;
        unk3c = 0;
        unk3d = 0;
    }
};

struct Battle3A2630Object5LayoutInit2 : Battle3A2630Object5Layout
{
    Battle3A2630Object5LayoutInit2()
    {
        func_00394BC0((Battle39B340Object*)this);
    }

    ~Battle3A2630Object5LayoutInit2();
};

struct Battle3A2630Object5LayoutMade2 : Battle3A2630Object5LayoutInit2
{
    Battle3A2630Object5LayoutMade2()
    {
        unk00 = (s32)D_16F240;
        unk640 = (s32)D_16909C;
        unk838 = (s32)D_1690E0;
        *(s32*)&unk950 = 0;
        unk954 = 0;
        unk958 = 0;
        unk95c = 0x10;
        unk00 = (s32)D_16EE50;
        unk640 = (s32)D_168CBC;
        unk838 = (s32)D_168D00;
        unk6e = 0x5004;
        Battle3A2630Object6* target4 = new (35, D_3E9F40) Battle3A2630Object6Made;

        unk920 = target4;
        unk947 = 5;
    }
};

/** Part object that create_magic_charge_parts fills with the constructor below. */
struct Battle3A2630Object4Layout
{
    s32 unk00;
    u8 unk04[0x6A];
    s16 unk6e;
    u8 unk70[0x5D0];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x11C];
    float unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    s8 unk962;
    s8 unk963;
    u8 unk964[0xC];
};

struct Battle3A2630Object4LayoutInit : Battle3A2630Object4Layout
{
    Battle3A2630Object4LayoutInit()
    {
        func_00394BC0((Battle39B340Object*)this);
    }

    ~Battle3A2630Object4LayoutInit();
};

struct Battle3A2630Object4LayoutMade : Battle3A2630Object4LayoutInit
{
    Battle3A2630Object4LayoutMade()
    {
        unk00 = (s32)D_16E370;
        unk640 = (s32)D_1681DC;
        unk838 = (s32)D_168220;
        unk6e = 0x5009;
        *(s32*)&unk958 = 0;
        unk95c = 0;
        unk960 = 0x10;
        unk961 = 6;
        unk963 = 0;
    }
};

/**
 * @brief Test whether an object is on the player's side.
 * @param object Object.
 * @return Whether it is.
 */
static inline bool is_player_side(void* object)
{
    if (get_actor_side((BattleActor*)object) == 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Create the parts of a magic charge: sparks that fly inward, a sphere, a glow, two spinning rings and a light. The colors differ between the two sides.
 * @param self Charge effect that keeps the parts.
 * @return Always one.
 */
s32 create_magic_charge_parts(Battle3A2630Object12* self)
{
    Battle3A2630Object13 file_list;
    Battle3A2630Object14 layout;
    Battle3A2630Object* node = self->unk2c;
    s32 texture = (int)g_battle->app->clut_changer->unk00->unk220;

    if (node->unk61 == 0)
    {
        node->func_slot60();
    }

    FieldVec4A position;
    position.x = node->unk9c;
    position.y = node->unkac;
    position.z = node->unkbc;
    position.w = 1.0f;
    s32 is_player = is_player_side((void*)self->unk28);
    Battle3A2630Object3* emitter = (Battle3A2630Object3*)new (166, D_3E9EE0) BattleSparkEmitter;

    if (emitter != 0)
    {
        Battle3A2630Params params;
        emitter->func_slot10(&params);
        params.unk00 = position;
        params.unk80 = texture;
        params.unk88 = 2;
        params.unk8c = 0.8f;
        params.unk90 = 0.4f;
        params.unk94 = 3;
        params.unk9c = 200.0f;

        if (is_player != 0)
        {
            params.unka0 = 4;
        }
        else
        {
            params.unka0 = 0xD;
        }

        params.unk30 = -400.0f;
        params.unk34 = -400.0f;
        params.unk38 = -400.0f;
        params.unk40 = -50.0f;
        params.unk44 = -50.0f;
        params.unk48 = -50.0f;
        params.unkb4 = -200.0f;
        params.unkb8 = -350.0f;
        params.unkbc = 2.0f;
        params.unkc0 = 2.0f;
        params.unk50 = -1.5707964f;
        params.unk54 = 2.5132742f;
        params.unkd8 = 188.0f;
        params.unkd0 = 3;
        params.unkd4 = 0.5f;
        params.unkdc = 40;
        params.unke0 = 3;

        if (emitter->func_slot0C(&params) != 0)
        {
            self->unk44 = emitter;
        }
        else
        {
            if (emitter != 0)
            {
                emitter->func_slot08(1);
            }

            emitter = 0;
            func_0013DAA0(0);
        }
    }

    if (emitter == 0)
    {
        battle_show_debug_text(new (204, D_3E9EE0) BattleDebugText, D_3E9F00);
    }

    FieldVec4A rotation;
    clear_vector((LibVector4*)&rotation);
    Battle3A2630Object4* orb = (Battle3A2630Object4*)new (215, D_3E9EE0) Battle3A2630Object4LayoutMade;

    if (orb != 0)
    {
        orb->func_slot44(&rotation);
        orb->func_slot20(&position);
        orb->unk938 = 2;

        if (is_player != 0)
        {
            orb->unk958 = 22.0f;
            orb->unk95c = 0x40A0A0A0;
        }
        else
        {
            orb->unk958 = 22.0f;
            orb->unk95c = 0xA05018A0;
        }

        orb->unk960 = 10;
        orb->unk961 = 5;
        orb->unk962 = 5;
        orb->unk924 = (int)g_battle->app->clut_changer->unk00->unk220;
        set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
        func_00456D60(&layout, (void*)battle_get_indexed_entry((BattleIndexedData*)&file_list, 3));
        Battle3A2630Object19* layout_view = layout.unk04;
        orb->unk93c = layout_view->unk260;
        orb->unk940 = layout_view->unk264;
        orb->unk946 = 7;
        orb->unk59d_bits.bit1 = 0;
        orb->unk59d_bits.bit0 = 1;
        bool is_added = 0;

        if (orb->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, orb, 0, 2);

            if (slot >= 0)
            {
                orb->unk94a = 0;
                orb->unk820 = 2;
                is_added = 1;
                orb->unk824 = slot;
                self->unk34 = orb;
            }
        }

        if (!is_added)
        {
            orb->func_slot10();
            orb = 0;
            func_0013DAA0(0);
        }
    }

    if (orb == 0)
    {
        battle_show_debug_text(new (244, D_3E9EE0) BattleDebugText, D_3E9F20);
    }

    Battle3A2630Object5* glow = (Battle3A2630Object5*)new (247, D_3E9EE0) Battle3A2630Object5LayoutMade2;

    if (glow != 0)
    {
        glow->func_slot44(&rotation);
        glow->func_slot20(&position);

        if (is_player != 0)
        {
            glow->unk950 = 80.0f;
            glow->unk954 = 0x80FFB060;
            glow->unk958 = 0;
        }
        else
        {
            glow->unk950 = 80.0f;
            glow->unk954 = 0x8060B0FF;
            glow->unk958 = 0;
        }

        glow->unk938 = 1;
        glow->unk95c = 0xC;
        bool is_added = 0;

        if (glow->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, glow, 0, 2);

            if (slot >= 0)
            {
                glow->unk94a = 0;
                glow->unk820 = 2;
                is_added = 1;
                glow->unk824 = slot;
                self->unk38 = glow;
            }
        }

        if (!is_added)
        {
            glow->func_slot10();
            glow = 0;
            func_0013DAA0(0);
        }
    }

    if (glow == 0)
    {
        battle_show_debug_text(new (274, D_3E9EE0) BattleDebugText, D_3E9F60);
    }

    FieldVec4A scale;
    clear_vector((LibVector4*)&scale);

    for (s32 i = 0; i < 2; i++)
    {
        Battle3A2630Object7* ring = (Battle3A2630Object7*)new (281, D_3E9EE0) BattleShockWaveModel;

        if (ring != 0)
        {
            ring->func_slot44(&rotation);
            ring->func_slot20(&position);
            ring->unk96c = 0x12;
            ring->unk938 = 1;
            ring->unk950 = 37.0f;
            ring->unk958 = 0x5060FFB0;
            ring->unk954 = 80.0f;
            ring->unk95c = 33.0f;
            Battle3A2630Object8* outer = (Battle3A2630Object8*)&ring->unk970;
            ring->unk964 = 0;
            ring->unk960 = 0;
            ring->unk968 = 0;
            ring->unk828 = 1;
            ring->unk82c = 1000.0f;
            ring->unk970 = scale;
            vu0_scale_xyz(outer->unk10, &scale, 0.5f);
            Battle3A2630Object9* inner = (Battle3A2630Object9*)&ring->unk9b0;
            outer->unk30 = 0.0f;
            outer->unk34 = 0.0f;
            outer->unk34 *= 0.5f;
            inner->unk00 = scale;
            vu0_scale_xyz(inner->unk10, &scale, 0.5f);
            inner->unk30 = 0.0f;
            inner->unk34 = 0.0f;
            inner->unk34 *= 0.5f;

            if (i == 0)
            {
                FieldVec4A angle;
                clear_vector((LibVector4*)&angle);
                angle.x = 4.712389f;
                angle.y = 4.712389f;
                ring->unk9f0 = angle;
                vu0_scale_xyz(ring->unka00, &scale, 0.5f);
                FieldVec4A direction;
                clear_vector((LibVector4*)&direction);
                direction.w = 1.0f;
                direction.y = -1.0f;
                direction.z = 0.5f;
                ring->unk910 = direction;
            }
            else
            {
                FieldVec4A angle;
                clear_vector((LibVector4*)&angle);
                angle.y = 4.712389f;
                angle.z = 4.712389f;
                ring->unk9f0 = angle;
                vu0_scale_xyz(ring->unka00, &scale, 0.5f);
                FieldVec4A direction;
                clear_vector((LibVector4*)&direction);
                direction.w = 1.0f;
                direction.x = 1.0f;
                direction.y = 0.5f;
                ring->unk910 = direction;
            }

            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, ring, 0, 2);

            if (slot >= 0)
            {
                ring->unk94a = 0;
                ring->unk820 = 2;
                ring->unk824 = slot;
                ring->func_slot108();
                self->unk3c[i] = ring;
            }
            else
            {
                ring->func_slot10();
                ring = 0;
                func_0013DAA0(0);
            }
        }

        if (ring == 0)
        {
            battle_show_debug_text(new (328, D_3E9EE0) BattleDebugText, D_3E9F80);
        }
    }

    if (self->unk67 != 0)
    {
        Battle3A2630Object10* light = (Battle3A2630Object10*)new (339, D_3E9EE0) LibLight;

        if (light != 0)
        {
            self->unk48 = light;
            self->unk58 = 0;
            self->unk64 = 0;
            light->func_slot20(&position);
            light->unk294 = 5;
            light->unk28b = 2;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float range = light->unk268;
                float cutoff = light->unk27c;
                light->unk280 = range * range / (cutoff * cutoff);
                break;
            }

            if (is_player != 0)
            {
                light->unk220 = 0.1254902f;
                light->unk224 = 0.2509804f;
                light->unk228 = 1.0f;
            }
            else
            {
                light->unk220 = 1.0f;
                light->unk224 = 0.2509804f;
                light->unk228 = 0.1254902f;
            }

            light->unk22c = 0;
            light->unk268 = 200.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float range = light->unk268;
                float cutoff = light->unk27c;
                light->unk280 = range * range / (cutoff * cutoff);
                break;
            }

            light->unk298 = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->unk28d = 1;
            light->unk27c = 500.0f;

            switch (light->unk28b)
            {
            case 0:
            case 1:
                light->unk280 = light->unk268 / light->unk27c;
                break;
            case 2:
                float range = light->unk268;
                float cutoff = light->unk27c;
                light->unk280 = range * range / (cutoff * cutoff);
                break;
            }

            D_1B6650->func_slot24(light, -1);
        }
    }

    return 1;
}

struct Battle3A3200Object7
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3A3200Object8* unk1c;
    s32 unk20;
    u8 unk24[0x10];
    s32 unk34;
    s32 unk38;
    s32 unk3c[2];
    Battle3A3200Object* unk44;
    Battle3A3200Object6* unk48;
    u8 unk4c[0x18];
    s32 unk60;
};

struct Battle3A3200ObjectBase
{
    u8 unk00[0xC];
};

class Battle3A3200Object : public Battle3A3200ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A3200Object2Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object2 : public Battle3A3200Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3A3200Object4Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object4 : public Battle3A3200Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3A3200Object5Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object5 : public Battle3A3200Object5Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A3200Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3A3200Object8
{
    s32 unk00[1];
};

/**
 * @brief Destroy a magic charge with all its parts and stop its sounds.
 * @param self Charge effect to destroy.
 * @param flags Positive to also free the memory.
 * @return The charge effect.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039D190(Battle3A3200Object7* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168790;
        Battle3A3200Object* emitter = self->unk44;

        if (emitter != 0)
        {
            if (emitter != 0)
            {
                emitter->func_slot08(1);
            }

            self->unk44 = 0;
        }

        s32 orb = self->unk34;

        if (orb != 0)
        {
            ((Battle3A3200Object2*)(orb + 0x820))->func_slot0C();
            self->unk34 = 0;
            s32 tail_line_index = self->unk60;

            if (tail_line_index >= 0)
            {
                Battle3A3200Object3* tail_line =
                    (Battle3A3200Object3*)(g_battle->app->tail_lines->unk04->unk14 + (tail_line_index << 7) + 120);
                tail_line->unk04 = 1;
                tail_line->unk00 = 0;
                self->unk60 = -1;
            }
        }

        s32 glow = self->unk38;

        if (glow != 0)
        {
            ((Battle3A3200Object4*)(glow + 0x820))->func_slot0C();
            self->unk38 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            s32 ring = self->unk3c[i];

            if (ring != 0)
            {
                ((Battle3A3200Object5*)(ring + 0x820))->func_slot0C();
                self->unk3c[i] = 0;
            }
        }

        Battle3A3200Object6* light = self->unk48;

        if (light != 0)
        {
            light->func_slot10();
            self->unk48 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 j = 0; j < self->unk20; j++)
                {
                    s32 sound = self->unk1c->unk00[j];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[j] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_157610;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_157600;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_1575F0;
                    }
                }
            }
        }

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3A3460Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0x2];
    BattleActor* unk28;
    s32 unk2c;
    Battle3A3460Object* unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    float unk54;
    float unk58;
    float step_interval;
    float scale_step;
    s32 unk60;
    u8 unk64[0x1];
    s8 unk65;
    s8 unk66;
    s8 unk67;
};

struct Battle3A3460ObjectBase
{
    u8 unk00[0x8];
    BattleActor* unk08;
    u8 unk0c[0x1F0];
};

class Battle3A3460Object : public Battle3A3460ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Create the sequencer of a magic charge and add it to the sequencer manager.
 * @param actor Actor the commands work on.
 * @param data Sequence data. Null creates nothing.
 * @return The sequencer, or null when there is no data or no free slot.
 */
static inline Battle3A3460Object* start_charge_sequencer(BattleActor* actor, void* data)
{
    if (data == 0)
    {
        return 0;
    }

    Battle3A3460Object* sequencer = (Battle3A3460Object*)operator new(0x200, 910, D_3E9FA0);

    if (sequencer != 0)
    {
        sequencer = (Battle3A3460Object*)construct_battle_sequencer(sequencer);
    }

    if (sequencer != 0)
    {
        set_sequencer_data((Battle2631D0Object2*)sequencer, (Battle2631D0Object3*)data);
        sequencer->unk08 = actor;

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
 * @brief Create the magic charge effect of an actor.
 * @param self Charge effect to work on.
 * @param actor Actor that casts.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039D3F0(Battle3A3460Object2* self, BattleActor* actor)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk00 = (s32)D_168790;
    self->unk28 = actor;
    s32 joint = (s32)actor->control_joint2;

    if (joint == 0)
    {
        func_115C20(62, D_3E9EE0, 0x18A88, 0, 0, 0, 0);
    }

    self->unk2c = joint;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 0;
    self->unk48 = 0;
    self->unk4c = 0;
    self->unk50 = 0;
    self->unk54 = 1.0f;
    self->step_interval = 10.0f;
    self->scale_step = 0.1f;
    self->unk60 = -1;
    self->unk65 = 0;
    self->unk66 = 1;
    self->unk67 = 1;
    self->unk30 = start_charge_sequencer(actor, (void*)battle_get_indexed_entry(g_battle->status->common_models, 0));

    if (self->unk30 == 0)
    {
        battle_show_debug_text(new (89, D_3E9EE0) BattleDebugText, D_3E9FC0);
    }

    return self;
}
