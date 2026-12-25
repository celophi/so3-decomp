#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/interface/battle_interface_input.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_sequencer.h"

class Battle3B6750Object3;
class BattleActor;
class LibImageModel;

struct Battle243E90Object3;
class Battle295C00Object2;
class Battle3ACD10Object2;
struct Battle3ADD30Object;
struct Battle3B6750Object2;
class Battle3B6750Object4;
struct Battle3B6750Object5;
struct Battle3B6750Object7;
struct Battle3B6750Object8;
struct Battle3B6B80Object8;
struct Battle3B6B80Settings;
class Battle3B7710Object3;
struct Battle3B7850Object3;
struct Battle3B79D0Object3;
struct Battle3B79D0Object4;
struct Battle3B7A90Object2;
struct Battle3B7BF0Object11;
struct Battle3B7BF0Object6;
struct Battle3B9A40Object;
struct BattleObjectB84;

extern u8 D_16CD40[];
extern u8 D_16CE04[];
extern u8 D_16CE20[];
extern u8 D_16CEE4[];
extern u8 D_16F6D0[];
extern u8 D_16F794[];
extern u8 D_16F7B0[];
extern u8 D_16F850[];
extern u8 D_16F860[];
extern u8 D_16F878[];
extern u8 D_16F898[];

void func_003D3510(s32 value0, s32 value1);

float func_004CCBE0(void* object0, void* object1);

class Battle3B62B0Object3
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3B62B0Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0xF4];
    s32 unk124;
};

class Battle3B62B0Object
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

    virtual s32 func_slot48(s32 value0);

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x3];
    s32 unk3c;
    s32 unk40;
    Battle3B62B0Object3* unk44;
    s32 unk48;
    u8 unk4c[0x11];
    s8 unk5d;
};

/**
 * @brief Create a breath that leaves a node of the caster and add it to the effect manager.
 * @param owner Not used.
 * @param settings Settings of the breath. Position, direction and hit center are filled in here.
 * @param node Node the breath comes from.
 * @param start_mode 0 to put the hit center on the node, 1 to move it along the facing of the attacker, 2 along the breath.
 * @param uses_vertical_axis Nonzero when the node points along its vertical axis.
 * @param distance How far the hit center is moved.
 * @return The breath, or null when it could not be made.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
BattleBreathObject* battle_create_breath(void* owner, void* settings, s32 node, u8 start_mode, u16 uses_vertical_axis, float distance)
{
    FieldVec4A direction;
    FieldVec4A node_axis;
    FieldVec4A facing;
    Battle3B62B0Object* made;
    Battle3B62B0Object* breath;
    bool has_failed;
    s32 slot;
    Battle3B62B0Object2* settings_view = (Battle3B62B0Object2*)settings;
    Battle3B62B0Object3* node_view = (Battle3B62B0Object3*)node;

    if (node_view->unk61 == 0)
    {
        node_view->func_slot60();
    }

    settings_view->unk00.x = node_view->unk9c;
    settings_view->unk00.y = node_view->unkac;
    settings_view->unk00.z = node_view->unkbc;
    settings_view->unk00.w = 1.0f;
    clear_vector((LibVector4*)&node_axis);

    if (!(uses_vertical_axis & 0xFF))
    {
        node_axis.x = 1.0f;
    }
    else
    {
        node_axis.y = -1.0f;
    }

    vu0_dot_matrix_rows((void*)node_view->func_slot64(), &node_axis, &direction);
    settings_view->unk10 = direction;

    switch (start_mode)
    {
    case 0:
        settings_view->unk20 = settings_view->unk00;
        break;
    case 1:
        func_004CCBE0((void*)(settings_view->unk124 + 0x90), &facing);
        vu0_move_along_xyz(&settings_view->unk20, settings_view, &facing, distance);
        break;
    default:
        vu0_move_along_xyz(&settings_view->unk20, settings_view, &settings_view->unk10, distance);
        break;
    }

    made = (Battle3B62B0Object*)new (0) BattleBreathObject;

    breath = made;

    if (breath != 0)
    {
        has_failed = 1;

        if (breath->func_slot48((s32)settings_view) != 0)
        {
            slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, breath, 1, 2);

            if (slot >= 0)
            {
                breath->unk44 = node_view;
                breath->unk5d = uses_vertical_axis;
                has_failed = 0;
                breath->unk14 = 2;
                breath->unk18 = slot;
            }
        }

        if (has_failed)
        {
            breath->func_slot10();
            breath = 0;
            FlushCache(0);
        }
    }

    return (BattleBreathObject*)breath;
}

/** @brief Stop a breath. Its last particles still fly on. */
void BattleBreathObject::stop()
{
    is_ending = 1;
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        sequencer->signal7 = 1;
        BattleSequencer* released_sequencer = this->sequencer;

        if (released_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, released_sequencer, 20);
            this->sequencer = 0;
        }
    }
}

struct Battle3B6630Object
{
    u8 unk00[0x40];
    s32 unk40;
    Battle3ACD10Object2* unk44;
};

/**
 * @brief Start a sequence at the node the breath comes from.
 * @param self Breath to work on.
 * @param data Sequence data.
 */
void start_breath_sequencer(Battle3B6630Object* self, void* data)
{
    self->unk40 = (s32)start_transform_sequencer(self->unk44, data, 0);
}

struct Battle3B6660Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    s32 unk90;
    s32 unk94;
    s8 unk98;
    s8 unk99;
    s8 unk9a;
    s8 unk9b;
    s8 unk9c;
    s8 unk9d;
    u8 unk9e[0x2];
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    float unkc4;
    s32 unkc8;
    u8 unkcc[0x4];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    float unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    u8 unkf8[0x8];
    float unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    u8 unk124[0xD];
    s8 unk131;
    s8 unk132;
    u8 unk133[0x7];
    s8 unk13a;
};

void BattleBreathObject::set_default_settings(void* settings)
{
    Battle3B6660Object* object = (Battle3B6660Object*)settings;
    clear_vector((LibVector4*)&object->unk00);
    clear_vector((LibVector4*)&object->unk10);
    clear_vector((LibVector4*)&object->unk30);
    clear_vector((LibVector4*)&object->unk40);
    clear_vector((LibVector4*)&object->unk50);
    clear_vector((LibVector4*)&object->unk60);
    clear_vector((LibVector4*)&object->unk70);
    clear_vector((LibVector4*)&object->unk80);
    object->unka0 = 1.0f;
    object->unka4 = 0.0f;
    object->unka8 = object->unka0;
    object->unkac = object->unka4;
    object->unkb0 = object->unka0;
    object->unkb4 = object->unka4;
    object->unk90 = 0;
    object->unk94 = 0;
    object->unk98 = 0;
    object->unk99 = 1;
    object->unk9a = 0;
    object->unk9b = 1;
    object->unk9c = 0;
    object->unk9d = 1;
    object->unkb8 = 0;
    object->unkbc = 0;
    object->unkc0 = 0;
    object->unkc4 = 1.0f;
    object->unkc8 = 0;
    object->unkd0 = 2;
    object->unkd4 = 0;
    object->unkd8 = 0;
    object->unkdc = 0;
    object->unke0 = 200.0f;
    object->unke4 = 0;
    object->unke8 = 0;
    object->unkec = 0;
    object->unkf0 = 0;
    object->unkf4 = 0;
    object->unk100 = 128.0f;
    object->unk104 = 0;
    object->unk108 = 0;
    object->unk10c = 0;
    object->unk114 = 0;
    object->unk118 = 0;
    object->unk11c = 0;
    object->unk120 = 0;
    object->unk110 = 100;
    object->unk131 = 0;
    object->unk132 = 0;
    object->unk13a = 0;
}

struct Battle3B6750Object
{
    u8 unk00[0x18];
    Battle3B6750Object7* unk18;
    u8 unk1c[0x4C];
    Battle3B6750Object8* unk68;
};

struct Battle3B6750Object8
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
};

class Battle3B6750Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual float func_slot1C();

    virtual s32 func_slot20();

    virtual void func_slot24();

    u8 unk04[0x18];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c;
    u8 unk2d[0x1];
    u8 unk2e;
    u8 unk2f[0x1];
    Battle3B6750Object5* unk30;
    u8 unk34[0xC];
    Battle3B6750Object2* unk40;
    Battle3B6750Object4* unk44;
    Battle3B6750Object3* unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    u8 unk5c;
    u8 unk5d;
};

struct Battle3B6750Object2
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle3B6750Object7
{
    u8 unk00[0xB8];
    void* unkb8;
};

class Battle3B6750Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x228];
    float unk22c;
};

class Battle3B6750Object4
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle3B6750Object5
{
    u8 unk00[0x20];
    u8 unk20[2848];
    FieldVec4A unkb40;
    FieldVec4A unkb50;
};

/** @brief Update a breath: fade its light in and out, follow the node, emit at its interval, and release it once it has ended and no particle is left. */
void BattleBreathObject::update()
{
    Battle3B6750Object6* self = (Battle3B6750Object6*)this;
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A node_axis;
    FieldVec4A offset;
    float level;

    if (!has_missing_bits(((Battle3B6750Object*)g_battle)->unk68->unk02, self->unk2c))
    {
        if (((Battle3B6750Object*)g_battle)->unk68->unk01 >= 5)
        {
            Battle3B6750Object2* sequencer = self->unk40;

            if (sequencer != 0)
            {
                sequencer->unk1fb = 1;
                Battle3B6750Object2* released_sequencer = self->unk40;

                if (released_sequencer != 0)
                {
                    schedule_sequencer_release(((Battle3B6750Object*)g_battle)->unk18->unkb8, released_sequencer, 20);
                    self->unk40 = 0;
                }
            }

            if (self->unk5c <= 1)
            {
                self->unk5c = 100;
                self->unk58 = 0.0f;
            }
        }

        if (self->unk48 != 0)
        {
            switch (self->unk5c)
            {
            case 0:
                self->unk58 += D_1B6688;
                level = self->unk50 * self->unk58;

                if (!(level < self->unk4c))
                {
                    level = self->unk4c;
                    self->unk5c++;
                }

                self->unk48->unk22c = level;

                if (self->unk2e != 0)
                {
                    self->unk5c = 2;
                    self->unk58 = 0.0f;
                    self->unk4c = level;
                }

                break;
            case 1:
                if (self->unk2e != 0)
                {
                    self->unk5c = 2;
                    self->unk58 = 0.0f;
                }

                break;
            default:
                self->unk58 += D_1B6688;
                float brightness = self->unk4c * (1.0f - self->unk54 * self->unk58);
                brightness = ee_max(brightness, 0.0f);
                self->unk48->unk22c = brightness;

                if (brightness <= 0.0f)
                {
                    Battle3B6750Object3* old_light = self->unk48;

                    if (old_light != 0)
                    {
                        old_light->func_slot10();
                        self->unk48 = 0;
                    }
                }

                break;
            }
        }

        Battle3B6750Object4* node = self->unk44;

        if (node != 0)
        {
            if (node->unk61 == 0)
            {
                node->func_slot60();
            }

            node_position.x = node->unk9c;
            node_position.y = node->unkac;
            node_position.z = node->unkbc;
            node_position.w = 1.0f;
            clear_vector((LibVector4*)&node_axis);

            if (self->unk5d == 0)
            {
                node_axis.x = 1.0f;
            }
            else
            {
                node_axis.y = -1.0f;
            }

            vu0_dot_matrix_rows((void*)node->func_slot64(), &node_axis, &direction);
            func_004CF5E0(&direction);
            Battle3B6750Object5* breath_model = self->unk30;
            vu0_difference_xyz_vf1(&offset, breath_model->unk20, &node_position);
            breath_model->unkb40 = offset;
            Battle3B6750Object5* breath_model2 = self->unk30;
            breath_model2->unkb50 = direction;
        }

        if (!has_missing_bits(((Battle3B6750Object*)g_battle)->unk68->unk02, self->unk2c))
        {
            if (self->unk2e == 0)
            {
                if (((Battle3B6750Object*)g_battle)->unk68->unk01 < 5)
                {
                    level = self->unk28 - D_1B6688;
                    self->unk28 = level;

                    if (level <= 0.0f)
                    {
                        self->unk28 = level + self->unk24;
                        self->func_slot1C();
                    }

                    if (!(self->unk1c < 0.0f))
                    {
                        float age = self->unk20 + D_1B6688;
                        self->unk20 = age;

                        if (!(age < self->unk1c))
                        {
                            self->unk2e = 1;
                        }
                    }
                }
                else
                {
                    self->unk2e = 1;
                }
            }
            else if (self->func_slot20() != 0)
            {
                self->func_slot24();
            }
        }
    }
}

/** Registration state an object keeps after its other data. */
class Battle3B6B80Task
{
public:
    Battle3B6B80Task()
    {
    unk00 = -1;
    unk04 = -1;
    unk08 = 0;
    unk0c = 0.0f;
    unk10 = -1.0f;
    unk14 = 0;
    unk15 = 0;
    }

    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
    float unk10;
    s8 unk14;
    s8 unk15;

    virtual ~Battle3B6B80Task();

    virtual void func_slot0C();
};
class Battle3B6B80Model : public LibClass173A28
{
public:
    Battle3B6B80Model();

    virtual ~Battle3B6B80Model();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(Battle3B6B80Settings* settings);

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

    u8 unk04[0x66];
    u16 unk6a;
    u8 unk6c[0xA84];
    s32 unkaf0;
    s32 unkaf4;
    u8 unkaf8[0x14];
    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    float unkb18;
    float unkb1c;
    u8 unkb20[0x4];
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
    FieldVec4A unkb30;
    u8 unkb40[0x10];
    FieldVec4A unkb50;
    float unkb60;
    float unkb64;
    u8 unkb68[0x4];
    float unkb6c;
    float unkb70;
    float unkb74;
    float unkb78;
    u8 unkb7c[0x4];
    s32 unkb80;
    float unkb84;
    u8 unkb88[0x1];
    s8 unkb89;
    s8 unkb8a;
    s8 unkb8b;
    s8 unkb8c;
    s8 unkb8d;
    s8 unkb8e;
    u8 unkb8f;

    void set_scales(float first, float second)
    {
    unkb1c = first;
    unkb18 = second;
    }

    void set_images(s32 first, s32 second)
    {
    unkb0c = first;
    unkb10 = second;
    }

    void set_velocity(const FieldVec4A& velocity, float speed)
    {
    unkb50 = velocity;
    unkb60 = speed;

    if (speed != 0.0f)
    {
        unkb89 = 1;
    }
    }

    void set_spin(const FieldVec4A& spin, float speed)
    {
    unkb30 = spin;
    unkb64 = speed;

    if (speed != 0.0f)
    {
        unkb8a = 1;
    }
    }

    void set_growth(float start, float speed)
    {
    unkb6c = start;
    unkb70 = speed;

    if (speed != 0.0f)
    {
        unkb8b = 1;
    }
    }

    void set_fades(float in, float out)
    {
    unkb74 = in;
    unkb78 = out;

    if (in != 0.0f)
    {
        unkb8c = 1;
    }

    if (out != 0.0f)
    {
        unkb8d = 1;
    }
    }

    void set_frames(s32 count, float rate)
    {
    unkb80 = count;
    unkb84 = rate;

    if (count > 0)
    {
        unkb8e = 1;
    }
    }
};
/** Particle grid with its cells and trail elements. */
class BattleBreathGridRoot : public LibClass173A28
{
public:
    BattleBreathGridRoot();

    virtual ~BattleBreathGridRoot();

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

    virtual void resize(s32 cells, s32 columns);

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

    virtual s32 func_slotC0();

    u8 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    void* unk14;
    void* unk18;
    void* unk1c;
    void* unk20;
    void* unk24;
};
class BattleBreathGridTask : public BattleBreathGridRoot, public Battle3B6B80Task
{
public:
    BattleBreathGridTask()
    {
    unk44 = 0;
    }

    virtual ~BattleBreathGridTask();

    s32 unk44;
};
class BattleBreathGridBase : public BattleBreathGridTask
{
public:
    BattleBreathGridBase()
    {
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    }

    virtual ~BattleBreathGridBase();

    s32 unk48;
    s32 unk4c;
    s8 unk50;
    u8 unk51[0xF];
};
class BattleBreathGrid : public BattleBreathGridBase
{
public:
    BattleBreathGrid()
    {
    BattleBreathGridRoot::unk04 = 1;
    unk179 = 0;
    unk17a = 1;
    unk17c = 0;
    }

    virtual ~BattleBreathGrid();

    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3;
    u8 unke4;
    u8 unke5;
    u16 unke6;
    float unke8;
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    u8 unk110[0x69];
    s8 unk179;
    s8 unk17a;
    u8 unk17b;
    s8 unk17c;
    u8 unk17d[0x3];

    void set_motion(const FieldVec4A& motion, float speed, float limit)
    {
    unk60 = motion;
    unkfc = speed;
    unk100 = limit;

    if (speed != 0.0f)
    {
        unk179 = 1;

        if (speed < 0.0f)
        {
            unk17a = 0;
        }
    }
    }

    void set_sources(s32 first, s32 second, s32 third)
    {
    unk104 = first;
    unk108 = second;
    unk10c = third;
    }

    void set_draw_order(s32 order, float depth)
    {
    Battle3B6B80Task::unk08 = order;
    Battle3B6B80Task::unk0c = depth;
    }

    void set_lifetime(float lifetime, float fade_in, float fade_out)
    {
    unkec = lifetime;
    unkf0 = lifetime / fade_in;
    unkf4 = lifetime / fade_out;
    }
};
struct Battle3B6B80Object6
{
    u8 unk00[0x24];
    float unk24;
    u8 unk28[0x8];
    Battle3B6B80Model* unk30;
    BattleBreathGrid* unk34;
    s8 unk38;
    u8 unk39[0xF];
    LibLight* unk48;
    float unk4c;
    float unk50;
    float unk54;
    s32 unk58;
    s8 unk5c;
};
struct Battle3B6B80Settings
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    float unk90;
    float unk94;
    u8 unk98;
    u8 unk99;
    u8 unk9a;
    u8 unk9b;
    u8 unk9c;
    u8 unk9d;
    u16 unk9e;
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    s32 unkd0;
    float unkd4;
    s32 unkd8;
    float unkdc;
    float unke0;
    float unke4;
    float unke8;
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    s32 unk11c;
    float unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130;
    u8 unk131;
    u8 unk132;
    u8 unk133[0x7];
    u8 unk13a;
    u8 unk13b;
    float unk13c;
    float unk140;
    float unk144;
    float unk148;
    float unk14c;
    FieldVec4A unk150;
};
struct Battle3B6B80Object3
{
    u8 unk00[0x18];
    Battle3B6B80Object8* unk18;
};
struct Battle3B6B80Object8
{
    u8 unk00[0xB4];
    void* unkb4;
};
class Battle3B6B80Object5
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

/**
 * @brief Set the color of a light, with no fourth component.
 * @param light The light.
 * @param color New color.
 */
static inline void set_light_color(LibLight* light, const FieldVec4A& color)
{
    FieldVec4A copy = *(FieldVec4A*)& light->color = color;
    light->color.w = 0.0f;
}

/**
 * @brief Set how a light fades with distance and refresh its attenuation.
 */
static inline void update_attenuation(LibLight* light)
{
    switch (light->falloff)
    {
    case 0:
    case 1:
        light->cutoff_attenuation = light->range / light->cutoff_distance;
        break;
    case 2:
        light->cutoff_attenuation = light->range * light->range / (light->cutoff_distance * light->cutoff_distance);
        break;
    }
}

s32 BattleBreathObject::create_model(const void* value)
{
    Battle3B6B80Object6* self = (Battle3B6B80Object6*)this;
    Battle3B6B80Settings* settings = (Battle3B6B80Settings*)value;
    FieldVec4A position;
    FieldVec4A direction;
    Battle3B6B80Model* model = new (0) Battle3B6B80Model;

    if (model != 0)
    {
        self->unk38 = 1;
        BattleBreathGrid* new_grid = new (0) BattleBreathGrid;

        if (new_grid != 0)
        {
            self->unk34 = new_grid;
        }
        else
        {
            delete model;
            func_00121FE0(0);
            return 0;
        }
    }
    else
    {
        return 0;
    }

    self->unk24 = settings->unkcc;
    BattleBreathGrid* grid = self->unk34;

    if (settings->unk114 != 0.0f)
    {
        collect_breath_targets((Battle3B79D0Object4*)grid, settings->unk130);
        grid->set_motion(settings->unk20, settings->unk114, settings->unk118);
        grid->set_sources(settings->unk124, settings->unk128, settings->unk12c);
    }

    grid->set_draw_order(settings->unkd8, settings->unkdc);
    grid->unk70 = settings->unk40;
    grid->unk80 = settings->unk50;
    grid->unkc0 = settings->unka0;
    grid->unkc4 = settings->unka4;
    grid->unkc8 = settings->unka8;
    grid->unkcc = settings->unkac;
    grid->unkd0 = settings->unkb0;
    grid->unkd4 = settings->unkb4;
    grid->unkc4 = 1.0f / settings->unkac;
    float scale = settings->unkb4 - settings->unkac;

    if (scale == 0.0f)
    {
        scale = 1.0f;
    }

    grid->unkd4 = 1.0f / scale;
    grid->unkd8 = settings->unk90;
    grid->unkdc = settings->unk94;
    grid->unke0 = settings->unk98;
    grid->unke1 = settings->unk99;
    grid->unke2 = settings->unk9a;
    grid->unke3 = settings->unk9b;
    grid->unke4 = settings->unk9c;
    grid->unke5 = settings->unk9d;
    grid->unke6 = settings->unk9e;
    grid->unk90 = settings->unk60;
    grid->unka0 = settings->unk70;
    grid->unkb0 = settings->unk80;
    grid->unk90.w = 1.0f / settings->unk70.w;
    float scale2 = settings->unk80.w - settings->unk70.w;

    if (scale2 == 0.0f)
    {
        scale2 = 1.0f;
    }

    grid->unkb0.w = 1.0f / scale2;
    grid->unk17b = settings->unk131;
    grid->unke8 = settings->unkec;
    grid->set_lifetime(settings->unk100, settings->unk104, settings->unk108);
    grid->resize(settings->unk110, 1);
    float field10c = settings->unk10c;

    if (field10c <= 0.0f)
    {
        calculate_breath_fade_start(grid, &settings->unk30, &settings->unk10, settings->unke0);
    }
    else
    {
        grid->unkf8 = field10c;
    }

    s32 slot = -1;

    if (grid->func_slotC0() != 0)
    {
        model->func_slot20(settings);
        model->unkb14 = settings->unkc0;
        model->set_scales(settings->unkc4, settings->unkc8);
        model->unkb24 = 3;
        model->unkb28 = settings->unkd0;
        model->unkb2c = settings->unkd4;
        model->set_images(settings->unkb8, settings->unkbc);
        model->set_velocity(settings->unk10, settings->unke4);
        model->set_spin(settings->unk30, settings->unke8);
        model->set_growth(settings->unkf0, settings->unkf4);
        model->set_fades(settings->unkf8, settings->unkfc);
        model->set_frames(settings->unk11c, settings->unk120);

        if (settings->unk132 != 0)
        {
            model->unk6a |= 0x1000;
        }

        slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, model, 0, 3);
    }

    if (slot >= 0)
    {
        func_0046B480(model, grid);
        model->unkaf0 = 3;
        model->unkaf4 = slot;
        model->func_slotF8();
        self->unk30 = model;
    }
    else
    {
        delete model;
        delete grid;
        self->unk34 = 0;
        func_00121FE0(0);
        return 0;
    }

    if (settings->unk13a != 0)
    {
        LibLight* light = new (0) LibLight;

        if (light != 0)
        {
            self->unk48 = light;
            self->unk4c = settings->unk13c;
            self->unk50 = settings->unk13c / settings->unk140;
            self->unk54 = 1.0f / settings->unk144;
            self->unk58 = 0;
            self->unk5c = 0;

            switch (settings->unk13b)
            {
            case 0:
                position = settings->unk00;
                break;
            case 1:
                func_004CCBE0((void*)(settings->unk124 + 0x90), &direction);
                vu0_move_along_xyz(&position, settings, &direction, settings->unk14c);
                break;
            default:
                vu0_move_along_xyz(&position, settings, &settings->unk10, settings->unk14c);
                break;
            }

            light->set_translation_vector((const LibVector4*)&position);
            float range = settings->unk148;
            light->kind = 5;
            light->falloff = 2;
            update_attenuation(light);
            set_light_color(light, settings->unk150);
            light->range = range;
            update_attenuation(light);
            light->mask = 3;
            light->unk289 = 1;
            light->unk288 = 1;
            light->unk28e = 1;
            light->has_cutoff = 1;
            light->cutoff_distance = 2.5f * range;
            update_attenuation(light);
            g_light_list->append_node(light, -1);
        }
    }

    return 1;
}

struct Battle3B7530Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the base part of a breath grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B7530(Battle3B7530Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CD40;
        self->unk40 = (s32)D_16CE04;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CE20;
            self->unk40 = (s32)D_16CEE4;
            func_003D3510((s32)self, 0);
        }

        if (flags > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3B75C0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

/**
 * @brief Destroy the task part of a breath grid.
 * @param self Grid part to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid part.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B75C0(Battle3B75C0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CE20;
        self->unk40 = (s32)D_16CEE4;
        func_003D3510((s32)self, 0);

        if (flags > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

/**
 * @brief Test whether the cells of a breath grid could be allocated.
 * @return One when the grid has cells.
 */
s32 BattleBreathGridRoot::func_slotC0()
{
    u8* self = (u8*)this;
    return *(u32*)(self + 0x14) != 0;
}

BattleBreathModel::~BattleBreathModel()
{
}

struct Battle3B7710Object4
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    Battle3B7710Object3* unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x8];
    Battle3B6750Object3* unk48;
};

struct Battle3B7710Object2Base
{
    u8 unk00[0x18];
};

class Battle3B7710Object2 : public Battle3B7710Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3B7710Object3
{
public:
    virtual void func_slot08(s32 value0);
};

/** @brief Destroy the breath with its light, model and grid. */
BattleBreathObject::~BattleBreathObject()
{
    Battle3B6750Object3* light = this->light;

    if (light != 0)
    {
        light->func_slot10();
        this->light = 0;
    }

    LibImageModel* breath_model = model;

    if (breath_model != 0)
    {
        lib_image_model_release(breath_model);
        ((Battle3B7710Object2*)((u8*)model + 0xAF0))->func_slot0C();
    }

    Battle3B7710Object3* grid = (Battle3B7710Object3*)this->grid;

    if (grid != 0)
    {
        grid->func_slot08(1);
    }

    this->grid = 0;
    FlushCache(0);
}

struct Battle3B7850Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x8C];
    float unkfc;
    u8 unk100[0x18];
    u8 unk118[96];
    u8 unk178;
    u8 unk179[0x1];
    u8 unk17a;
};

struct Battle3B7850Object
{
    Battle3B7850Object3* unk00;
    float unk04;
    s8 unk08;
    u8 unk09[0x3];
};

struct Battle3B7850Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

/**
 * @brief Mark the targets that the breath may hit in this frame.
 * @param self Breath grid with the targets.
 * @return One when there is such a target.
 */
u8 choose_breath_victims(Battle3B7850Object2* self)
{
    FieldVec4A center;
    FieldVec4A offset;

    if (g_battle->status->phase >= 6)
    {
        return 0;
    }

    float reach = self->unkfc;
    Battle3B7850Object* victim = (Battle3B7850Object*)self->unk118;
    u8 victim_count;
    bool has_victim = 0;
    center = self->unk60;
    victim_count = self->unk178;
    u32 has_reach = self->unk17a;
    s32 i = 0;

    while (i < (victim_count & 0xFF))
    {
        float time_left = victim->unk04;
        bool can_be_hit = 0;

        if (time_left <= 0.0f)
        {
            if (!battle_actor_is_down((BattleActor*)victim->unk00) && !is_out_of_battle((const BattleObjectB84*)victim->unk00))
            {
                if (has_reach != 0)
                {
                    offset = victim->unk00->unk60;
                    offset.x -= center.x;
                    offset.z -= center.z;
                    float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
                    distance -= victim->unk00->unk520;

                    if (distance <= reach)
                    {
                        can_be_hit = 1;
                        has_victim = 1;
                    }
                }
                else
                {
                    can_be_hit = 1;
                    has_victim = 1;
                }
            }
        }
        else
        {
            victim->unk04 = time_left - g_frame_ticks;
        }

        victim->unk08 = can_be_hit;
        victim++;
        i++;
    }

    return has_victim;
}

struct Battle3B79D0Object4
{
    u8 unk00[0x104];
    void* unk104;
    u8 unk108[0x10];
    u8 unk118[96];
    s8 unk178;
};

struct Battle3B79D0Object
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x4];
};

struct Battle3B79D0Object3
{
    u8 unk00[0x78];
    s32 unk78[1];
};

/**
 * @brief Collect the actors of a side as targets of the breath.
 * @param self Breath grid that keeps the targets.
 * @param side Side to hit, seen from the attacker.
 */
void collect_breath_targets(Battle3B79D0Object4* self, u8 side)
{
    Battle3B79D0Object* victim = (Battle3B79D0Object*)self->unk118;
    s32 victim_count = 0;
    s32 i;
    Battle3B79D0Object3* actors = (Battle3B79D0Object3*)g_battle->app->characters;

    for (i = 0; i < 0xB; i++)
    {
        void* actor = (void*)actors->unk78[i];

        if (actor != 0 && side == (battle_get_side((BattleActor*)actor, self->unk104) & 0xFF))
        {
            victim->unk00 = (s32)actor;
            victim->unk04 = 0;
            victim_count = (victim_count + 1) & 0xFF;
            victim++;
        }
    }

    self->unk178 = victim_count;
}

struct Battle3B7A90Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3B7A90Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x20];
    u8 unk38;
    u8 unk39[0x57];
    FieldVec4A unk90;
    u8 unka0[0x20];
};

struct Battle3B7A90Object3
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    Battle3B7A90Object2* unk14;
    u8 unk18[0x2C];
    s32 unk44;
};

/**
 * @brief Fill in angle, size and picture of every live breath particle of a batch.
 * @param self Grid to read.
 * @param limit Largest number of particles to fill.
 * @param vertex Vertices to fill.
 */
void fill_breath_sizes(Battle3B7A90Object3* self, s32 limit, Battle3B7A90Object* vertex)
{
    s32 index = self->unk44;
    s32 cell_count = self->unk0c;
    s32 vertex_count = 0;
    Battle3B7A90Object2* cell = self->unk14 + index;

    while (vertex_count < limit && index < cell_count)
    {
        if (cell->unk38 != 0)
        {
            vertex_count++;
            vertex->unk20 = cell->unk90;
            vertex++;
        }

        index++;
        cell++;
    }
}

class Battle3B7B00Object4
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

    u8 unk04[0x8];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    u8 unk18[0x2C];
    s32 unk44;
};

struct Battle3B7B00Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
};

struct Battle3B7B00Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[24];
    u8 unk38;
    u8 unk39[0x87];
};

struct Battle3B7B00Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Write position and color of every live breath particle.
 * @param self Grid to read.
 * @param limit Largest number of vertices to write.
 * @param vertices Vertices to write.
 * @return Number of vertices written.
 */
s32 fill_breath_vertices(Battle3B7B00Object4* self, s32 limit, Battle3B7B00Object* vertices)
{
    s32 index = self->unk44;
    s32 cell_count = self->unk0c;
    self->func_slot30();
    s32 vertex_count = 0;
    Battle3B7B00Object* vertex = vertices;
    Battle3B7B00Object2* cell = (Battle3B7B00Object2*)(self->unk14 + index * 0xC0);

    while (vertex_count < limit && index < cell_count)
    {
        if (cell->unk38 != 0)
        {
            const FieldVec4A* position = &cell->unk10;
            vu0_load_vf1(position);
            vertex_count++;
            vertex->unk00 = *position;
            Battle3B7B00Object3* color = (Battle3B7B00Object3*)cell->unk20;
            vertex->unk10 = color->unk00;
            vertex++;
            vu0_extend_bounds_vf1();
        }

        index++;
        cell++;
    }

    self->unk44 = index;
    return vertex_count;
}

/**
 * @brief Get the set of cells that are in use.
 * @param self Grid to read.
 * @return The bit set.
 */
u32 get_live_breath_cells(u8* self)
{
    return *(u32*)(self + 0x1C);
}

struct Battle3B7BF0Pair
{
    float unk00;
    float unk04;
};

struct Battle3B7BF0FrameRange
{
    u8 base;
    u8 count;
};

struct Battle3B7BF0Frames
{
    float unk00;
    float unk04;
    Battle3B7BF0FrameRange unk08;
    Battle3B7BF0FrameRange unk0a;
    Battle3B7BF0FrameRange unk0c;
};

struct Battle3B7BF0View
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3B7BF0Object9
{
    BattleActor* unk00;
    float unk04;
    u8 unk08;
    u8 unk09[0x3];
};

struct Battle3B7BF0Object12
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    Battle3B7BF0Object6* unk14;
    u8 unk18[0x4];
    BattleSlotMask* unk1c;
    u8 unk20[0x1C];
    u8 unk3c;
    u8 unk3d[0x7];
    s32 unk44;
    u8 unk48[0x28];
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    float unkd0;
    float unkd4;
    Battle3B7BF0Frames unkd8;
    float unke8;
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    u8 unkfc[0x4];
    float unk100;
    Battle3B7BF0Object11* unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    Battle3B7BF0Object9 unk118[8];
    u8 unk178;
    u8 unk179;
    u8 unk17a[0x1];
    u8 unk17b;
};

struct Battle3B7BF0Object6
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    u8 unk34[0x4];
    s8 unk38;
    u8 unk39[0x37];
    u8 unk70[16];
    FieldVec4A unk80;
    float unk90;
    float unk94;
    float unk98;
    s32 unk9c;
    float unka0;
    float unka4;
    float unka8;
    u8 unkac;
    u8 unkad;
    u8 unkae;
    u8 unkaf;
    u8 unkb0;
    u8 unkb1;
    u8 unkb2[0xE];
};

struct Battle3B7BF0Object11Bits543
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle3B7BF0Object11
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4D3];
    union
    {
    u8 unk543;
    Battle3B7BF0Object11Bits543 unk543_bits;
    };
};

/**
 * @brief Picks a random frame of a range.
 * @param base The first frame.
 * @param range The number of frames.
 * @return The frame.
 */
static inline s32 pick_frame(const Battle3B7BF0FrameRange* range)
{
    s32 frame = range->base;
    frame += (s32)((float)(u32)range->count * battle_random_fraction());
    s32 end = range->base + range->count;
    return ee_movn(frame, end - 1, frame >= end);
}

/**
 * @brief Loads the three colors of the emitter into vf20 to vf22 and its origin into vf25.
 * @param self The emitter.
 * @param axis The third color.
 * @param view The view with the origin.
 */
static inline void load_axes(Battle3B7BF0Object12* self, const FieldVec4A* axis, const Battle3B7BF0View* view)
{
    const void* first = &self->unk90;
    const void* second = &self->unka0;
    const void* third = axis;
    const void* origin = &view->unk20;
    vu0_light_load_axis(first, second, third);
    vu0_load_vf25(origin);
}

/**
 * @brief Get a target's height.
 * @param target The target.
 * @return Its height.
 */
static inline float get_height(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Get a target's radius.
 * @param target The target.
 * @return Its radius.
 */
static inline float body_radius(const BattleActor* target)
{
    return target->radius;
}

/**
 * @brief Get the reciprocal of a number.
 * @param value The number.
 * @return 1 divided by it.
 */
static inline float reciprocal(s32 value)
{
    return 1.0f / value;
}

/**
 * @brief Advance all breath particles. Speed, color, size and picture change in up to three phases. Particles slide on the ground or end there, and those that
 * can hit are tested against the marked targets.
 * @param self Grid to advance.
 * @param model Breath model that owns the grid.
 */
void advance_breath_particles(Battle3B7BF0Object12* self, Battle3B7BF0View* model)
{
    self->unk44 = 0;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk3c))
    {
        return;
    }

    s32 index = 0;
    s32 count = self->unk0c;
    FieldVec4A second_motion = self->unk70;
    FieldVec4A third_motion = self->unk80;
    FieldVec4A last_color = self->unkb0;
    load_axes(self, &last_color, model);
    float first_color_rate = self->unk90.w;
    float second_color_start = self->unka0.w;
    Battle3B7BF0Pair start;
    Battle3B7BF0Pair middle;
    Battle3B7BF0Pair end;
    start.unk00 = self->unkc0;
    start.unk04 = self->unkc4;
    middle.unk00 = self->unkc8;
    middle.unk04 = self->unkcc;
    end.unk00 = self->unkd0;
    end.unk04 = self->unkd4;
    Battle3B7BF0Frames frames = self->unkd8;
    float opacity = self->unkec;
    float fade_in = self->unkf0;
    float fade_out = self->unkf4;
    float fade_start = self->unkf8;

    LibHeightGridTransform* ground_object = g_battle->app->stage_holder->stage->height_grid;
    LibMatrix44Value world_to_local;
    FieldVec4A translation;
    FieldVec4A scales;

    if (!ground_object->matrix_ready)
    {
        ground_object->update_transform_matrix();
    }

    func_004CEFD0((void*)ground_object->get_transform_matrix(), &world_to_local);
    const LibMatrix44Value* matrix = &ground_object->transform;
    const float* first_row = ground_object->transform.m[0];
    const float* second_row = ground_object->transform.m[1];
    const float* third_row = ground_object->transform.m[2];
    translation.x = first_row[3];
    translation.y = second_row[3];
    translation.z = third_row[3];
    translation.w = 1.0f;
    vu0_start_microprogram_7f0_rows(matrix);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);
    s16* heights = ground_object->grid->heights;
    LibHeightGrid* grid = ground_object->grid;
    float min_x = grid->min_x;
    float min_z = grid->min_z;
    float max_x = grid->max_x;
    float max_z = grid->max_z;
    float columns = reciprocal(grid->cell_width);
    float rows = reciprocal(grid->cell_depth);
    s32 stride = grid->stride;
    BattleState* battle = g_battle;
    float max_height = battle->ground_max_y;
    float ground = battle->ground_y;
    float ground_distance = self->unke8;
    bool ends_on_ground = 0;

    if (ground_distance < 0.0f)
    {
        ground_distance = -ground_distance;
        ends_on_ground = 1;
    }

    s32 step_count = D_1B6688;
    float last_step = D_1B6688 - step_count;
    bool has_part_step = 0;

    if (last_step != 0.0f)
    {
        step_count++;
        has_part_step = 1;
    }

    s32 victim_count;
    u8 can_hit = self->unk179;

    if (can_hit)
    {
        can_hit = choose_breath_victims((Battle3B7850Object2*)self);
        victim_count = self->unk178;
    }

    u8 bounce_mode = self->unk17b;
    float elapsed = D_1B6688;
    Battle3B7BF0Object6* particle = self->unk14;

    while (index < count)
    {
        if (is_slot_used(self->unk1c, index))
        {
            float age = particle->unk30;
            float alpha;

            switch (particle->unkaf)
            {
            case 0:
                alpha = fade_in * age;

                if (!(alpha < opacity))
                {
                    alpha = opacity;
                    particle->unkaf = 2;
                }

                break;
            case 1:
                alpha = opacity - fade_out * (age - fade_start);

                if (alpha <= 0.0f)
                {
                    particle->unk38 = 0;
                    clear_slot_used(self->unk1c, index);
                    index++;
                    particle++;
                    continue;
                }

                break;
            default:
                alpha = opacity;

                if (!(age < fade_start))
                {
                    particle->unkaf = 1;
                }

                break;
            }

            FieldVec4A color;

            switch (particle->unkae)
            {
            case 0:
                float blend = first_color_rate * age;

                if (!(blend < 1.0f))
                {
                    particle->unkae = 1;
                    blend = 1.0f;
                }

                vu0_set_vf1(blend);
                vu0_subx_w_vf2_vf0_vf1x();
                vu0_store_blend_vf20_vf21(&color);
                break;
            case 1:
                float blend2 = last_color.w * (age - second_color_start);

                if (!(blend2 < 1.0f))
                {
                    particle->unkae = 2;
                    blend2 = 1.0f;
                }

                vu0_set_vf1(blend2);
                vu0_subx_w_vf2_vf0_vf1x();
                vu0_store_blend_vf21_vf22(&color);
                break;
            case 2:
                color = last_color;
                break;
            case 3:
                color = self->unk90;
                particle->unkae = 4;
                break;
            default:
                color = particle->unk20;
                color.x *= 0.98f;
                color.y *= 0.98f;
                color.z *= 0.98f;
                break;
            }

            color.w = alpha;
            const void* from = &particle->unk10;
            const void* speed = particle->unk70;
            FieldVec4A* particle_color = &particle->unk20;
            *particle_color = color;
            vu0_load_bounds_vf1_vf2(from, speed);
            u8 kind = particle->unkac;
            u8 motion_phase = kind;

            for (s32 i = 0; i < step_count; i++)
            {
                FieldVec4A motion = particle->unk80;

                switch (motion_phase)
                {
                case 0:
                    if (!(age < second_motion.w))
                    {
                        particle->unkac = 1;
                        motion_phase = 1;
                        *(s64*)&motion.z = *(s64*)&second_motion;
                    }

                    break;
                case 1:
                    if (!(age < third_motion.w))
                    {
                        particle->unkac = 2;
                        motion_phase = 2;
                        *(s64*)&motion.z = *(s64*)&third_motion;
                    }

                    break;
                }

                if (!has_part_step || i < step_count - 1)
                {
                    motion.x += motion.z;
                    motion.y += motion.w;
                    particle->unk80 = motion;
                }
                else
                {
                    motion.x += motion.z * last_step;
                    motion.y += motion.w * last_step;
                    particle->unk80 = motion;
                    motion.x *= last_step;
                    motion.y *= last_step;
                }

                if (motion.y < 0.0f)
                {
                    if (bounce_mode == 1)
                    {
                        FieldVec4A direction;
                        vu0_store_decoded_quaternion_second(&direction);

                        if (direction.y < 0.0f)
                        {
                            direction.y = -direction.y;
                            vu0_load_vf2(&direction);
                        }
                    }
                    else if (bounce_mode == 2)
                    {
                        FieldVec4A direction;
                        vu0_store_decoded_quaternion_second(&direction);

                        if (!(direction.y <= 0.0f))
                        {
                            direction.y = -direction.y;
                            vu0_load_vf2(&direction);
                        }
                    }
                }

                motion.z = motion.x;
                vu0_load_vf3(&motion);
                vu0_mulaw_xyz_acc_vf1_one_madd_xyz_vf1_vf2_vf3();
            }

            FieldVec4A position;
            FieldVec4A world;
            vu0_store_point_and_world(&position, &world);

            if (ground < world.y)
            {
                FieldVec4A local;
                float height;
                vu0_dot_matrix_rows(&world_to_local, &world, &local);

                if (!(local.x < min_x) && local.x < max_x && !(local.z < min_z) && local.z < max_z)
                {
                    s32 column = columns * (local.x - min_x);
                    s32 row = rows * (local.z - min_z);
                    s16 sample = heights[column + row * stride];

                    if (sample != LIB_HEIGHT_GRID_HOLE)
                    {
                        height = translation.y + scales.y * sample;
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

                height -= ground_distance;

                if (!(world.y <= height))
                {
                    position.y -= world.y - height;

                    if (ends_on_ground)
                    {
                        particle->unk38 = 0;
                        u32 word = (u32)index >> 6;
                        BattleSlotMask* mask = self->unk1c;
                        u32 bit = index & 63;
                        mask->words[word] &= ~((u64)1 << bit);
                        index++;
                        particle++;
                        continue;
                    }
                }
            }

            particle->unk10 = position;

            switch (particle->unkad)
            {
            case 0:
                float ratio = start.unk04 * age;

                if (!(ratio < 1.0f))
                {
                    particle->unkad = 1;
                    ratio = 1.0f;
                }

                float scale = start.unk00 * (1.0f - ratio) + middle.unk00 * ratio;
                scale *= particle->unka0;
                particle->unk94 = particle->unk98 = scale;
                break;
            case 1:
                float ratio2 = end.unk04 * (age - middle.unk04);

                if (!(ratio2 < 1.0f))
                {
                    ratio2 = 1.0f;
                    particle->unkad = 2;
                }

                float scale2 = middle.unk00 * (1.0f - ratio2) + end.unk00 * ratio2;
                scale2 *= particle->unka0;
                particle->unk94 = particle->unk98 = scale2;
                break;
            }

            particle->unk90 += particle->unka4 * D_1B6688;

            switch (particle->unkb0)
            {
            case 0:
                particle->unkb0 = 1;
                particle->unk9c = pick_frame(&frames.unk08);
                break;
            case 1:
                if (!(age < frames.unk00))
                {
                    particle->unkb0 = 2;
                    particle->unk9c = pick_frame(&frames.unk0a);
                }

                break;
            case 2:
                if (!(age < frames.unk04))
                {
                    particle->unkb0 = 3;
                    particle->unk9c = pick_frame(&frames.unk0c);
                }

                break;
            }

            if (can_hit && particle->unkb1)
            {
                FieldVec4A center;
                FieldVec4A offset;
                FieldVec4A origin;
                vu0_load_vf1(&particle->unk10);
                float radius = particle->unka8;
                vu0_store_world_point(&center);
                Battle3B7BF0Object9* victim = self->unk118;

                for (s32 i = 0; i < victim_count; i++)
                {
                    if (victim->unk08)
                    {
                        offset = victim->unk00->position;
                        offset.x -= center.x;
                        offset.z -= center.z;

                        float distance = ee_sqrt(offset.x * offset.x + offset.z * offset.z);
                        distance -= body_radius(victim->unk00);

                        if (distance <= radius)
                        {
                            float height = victim->unk00->height;

                            if ((!(offset.y < center.y) && offset.y - height <= center.y + radius) ||
                                (!(center.y <= offset.y) && center.y - radius <= offset.y))
                            {
                                victim->unk04 = self->unk100;
                                victim->unk08 = 0;
                                Battle3B7BF0Object11* attacker = self->unk104;
                                attacker->unk543_bits.bit1 = 1;
                                attacker->unk543_bits.bit2 = 1;

                                if (self->unk108 >= 0)
                                {
                                    battle_apply_attack_hit(attacker, victim->unk00, &center, self->unk108, self->unk10c, 0, 0x100, 0, 0);
                                }
                                else
                                {
                                    origin = attacker->unk60;
                                    apply_item_hit((Battle295C00Object2*)attacker, victim->unk00, 0x40, self->unk110, self->unk114, &origin, &center);
                                }

                                attacker->unk543_bits.bit1 = false;
                                load_axes(self, &last_color, model);
                            }
                        }
                    }

                    victim++;
                }
            }

            particle->unk30 = age + elapsed;
        }

        index++;
        particle++;
    }
}

/**
 * @brief Find the time a breath needs to reach its length. The particles start to fade then.
 * @param self Grid that receives the time.
 * @param speed Horizontal and vertical speed, followed by their change per tick.
 * @param direction Direction of the breath.
 * @param reach Length of the breath.
 */
void calculate_breath_fade_start(BattleBreathGrid* self, const FieldVec4A* speed, const FieldVec4A* direction, float reach)
{
    FieldVec4A first_motion = *speed;
    first_motion.z = speed->x;
    FieldVec4A motion_change;
    motion_change.x = speed->z;
    motion_change.y = speed->w;
    motion_change.z = speed->z;
    vu0_begin_scaled_walk(&first_motion, &motion_change, direction);

    float time = 0.0f;

    while (true)
    {
        FieldVec4A distance;
        vu0_battle_step110();
        vu0_store_length_vf24(&distance);

        if (!(distance.x < reach))
        {
            self->unkf8 = time;
            break;
        }

        time += 1.0f;
    }
}

/**
 * @brief Reallocate the pool's cells and bit set for a new size.
 * @param self Pool.
 * @param cell_count Cell count.
 * @param columns Column count to record; the pool has no rows.
 */
void resize_breath_grid(BattlePool<BattlePoolCell3B8FD0>* self, s32 cell_count, s32 columns)
{
    resize_pool_cells(self, cell_count, columns);
}

BattlePoolCell3B8FD0::BattlePoolCell3B8FD0()
{
}

BattlePoolCell3B8FD0::~BattlePoolCell3B8FD0()
{
}

struct Battle3B90B0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC0];
    s32 unk104;
    u8 unk108[0x74];
    u8 unk17c;
    u8 unk17d;
};

/**
 * @brief Destroy a breath grid. A breath that hit nobody counts as a miss for the trophies.
 * @param self Grid to destroy.
 * @param flags Positive to also free the memory.
 * @return The grid.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B90B0(Battle3B90B0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F6D0;
        self->unk40 = (s32)D_16F794;

        if (self->unk17c != 0 && self->unk17d == 0)
        {
            BattleTrophies* trophies = g_battle->status->trophies;

            if (trophies != 0)
            {
                func_00234420(trophies, self->unk104);
            }

            self->unk17c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16CD40;
            self->unk40 = (s32)D_16CE04;

            if (self != 0)
            {
                self->unk00 = (s32)D_16CE20;
                self->unk40 = (s32)D_16CEE4;
                func_003D3510((s32)self, 0);
            }
        }

        if (flags > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3B91A0Object2
{
    u8 unk00[0x20];
    u8 unk20[2804];
    s32 unkb14;
    float unkb18;
    float unkb1c;
    float unkb20;
    u8 unkb24[0x8];
    float unkb2c;
    FieldVec4A unkb30;
    u8 unkb40[16];
    FieldVec4A unkb50;
    float unkb60;
    float unkb64;
    u8 unkb68[0x4];
    float unkb6c;
    float unkb70;
    float unkb74;
    float unkb78;
    s32 unkb7c;
    s32 unkb80;
    float unkb84;
    u8 unkb88;
    u8 unkb89;
    u8 unkb8a;
    u8 unkb8b;
    u8 unkb8c;
    u8 unkb8d;
    u8 unkb8e;
};

struct Battle3B91A0Object3
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x27];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    float unka0;
    float unka4;
    float unka8;
    s8 unkac;
    s8 unkad;
    u8 unkae;
    s8 unkaf;
    s8 unkb0;
    s8 unkb1;
};

/**
 * @brief Start a particle with its age, turn and states cleared.
 * @param target The particle.
 */
static inline void reset_states(Battle3B91A0Object3* target)
{
    target->unk30 = 0;
    target->unk34 = 0;
    clear_vector((LibVector4*)&target->unk90);
    target->unka0 = 1.0f;
    target->unkac = 0;
    target->unkad = 0;
    target->unkae = 0;
    target->unkaf = 0;
    target->unkb0 = 0;
    target->unkb1 = 0;
    target->unk38 = 1;
}

/**
 * @brief Let a particle hit actors.
 * @param target The particle.
 * @param radius The radius of the hit.
 */
static inline void set_hit(Battle3B91A0Object3* target, float radius)
{
    target->unka8 = radius;
    target->unkb1 = 1;
}

/**
 * @brief Set the kind of a particle.
 * @param target The particle.
 * @param kind The kind.
 */
static inline void set_kind(Battle3B91A0Object3* target, u8 kind)
{
    target->unkae = kind;
}

/**
 * @brief Set the angle of a particle.
 * @param target The particle.
 * @param angle The angle.
 */
static inline void set_angle(Battle3B91A0Object3* target, float angle)
{
    target->unk90.x = angle;
}

/**
 * @brief Emit the breath particles that are due in this frame. Only every few of them can hit, which keeps the hit test cheap.
 * @param self Breath model that emits.
 */
void emit_breath_particles(Battle3B91A0Object2* self)
{
    Battle3B91A0Object3* particle = 0;
    s32 cell_index = 0;
    float emission_rate = self->unkb1c;

    if (self->unkb14 & 2 && is_off_screen((BattleState*)((*(s32*)&g_battle)), (const FieldVec4A*)((s32)self->unk20)) == 1)
    {
        emission_rate = self->unkb18;
    }

    if (!(self->unkb14 & 1))
    {
        emission_rate *= D_1B6688;
    }

    float emission_count = self->unkb20;
    float next_emission_count = emission_count + emission_rate;
    self->unkb20 = next_emission_count;
    s32 count = (s32)next_emission_count - (s32)emission_count;
    u8 has_spread = self->unkb89;
    u8 has_speed_spread = self->unkb8a;
    u8 has_spin_spread = self->unkb8b;
    u8 has_size_spread = self->unkb8c;
    u8 has_random_angle = self->unkb8d;
    u8 can_hit = self->unkb8e;
    float start_distance = self->unkb2c;
    float spread_angle = self->unkb60;
    float speed_spread = self->unkb64;
    float spin_spread = self->unkb70;
    float size_spread = self->unkb74;
    float angle_range = self->unkb78;
    float radius;
    s32 hit_interval;
    s32 hit_counter;

    if (can_hit)
    {
        radius = self->unkb84;
        hit_interval = self->unkb80;
        hit_counter = self->unkb7c;
    }

    FieldVec4A axis = self->unkb50;
    FieldVec4A motion = self->unkb30;
    vu0_load_grid_color_limit(self->unkb40);

    for (s32 i = 0; i < count; i++)
    {
        FieldVec4A direction = axis;

        if (has_spread)
        {
            FieldVec4A random;
            float* component = &random.x;

            for (s32 j = 0; j < 3; j++)
            {
                *component = battle_random_fraction();
                component++;
            }

            vu0_signed_fractions(&random, &random);

            if (spread_angle < 5.934119f)
            {
                FieldVec4A origin;
                clear_vector((LibVector4*)&origin);
                turn_direction_toward(&origin, &random, (Battle3ADD30Object*)&direction, spread_angle * battle_random_fraction(), 0);
            }
            else
            {
                direction = random;
                func_004CF5E0(&direction);
            }
        }

        FieldVec4A position;
        float step = start_distance * battle_random_fraction();
        vu0_move_vf29_along_xyz(&position, &direction, step);
        func_00468900(self, &position, &particle, &cell_index);

        if (particle != 0)
        {
            clear_vector((LibVector4*)&particle->unk60);
            particle->unk70 = direction;
            reset_states(particle);
            set_kind(particle, self->unkb88);
            FieldVec4A motion_now = motion;

            if (has_speed_spread)
            {
                float range = motion_now.x * speed_spread;
                motion_now.x += 0.5f * range - range * battle_random_fraction();
                range = motion_now.y * speed_spread;
                motion_now.y += 0.5f * range - range * battle_random_fraction();
            }

            particle->unk80 = motion_now;
            float spin = self->unkb6c;

            if (direction.x < 0.0f)
            {
                spin = -spin;
            }

            if (has_spin_spread)
            {
                float range = spin * spin_spread;
                spin += 0.5f * range - range * battle_random_fraction();
            }

            particle->unka4 = spin;

            if (has_random_angle)
            {
                set_angle(particle, angle_range * battle_random_fraction());
            }

            if (has_size_spread)
            {
                particle->unka0 = 1.0f + size_spread * battle_random_fraction();
            }

            if (can_hit)
            {
                hit_counter++;

                if (hit_counter >= hit_interval)
                {
                    hit_counter = 0;
                    set_hit(particle, radius);
                }
            }
        }
    }

    if (can_hit)
    {
        self->unkb7c = hit_counter;
    }
}

/**
 * @brief Emit breath particles with the stack on the scratchpad.
 * @param self Breath model that emits.
 */
void emit_breath_on_scratchpad(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    emit_breath_particles((Battle3B91A0Object2*)self);
    ee_restore_stack(stack);
}

/**
 * @brief Emit the particles of a breath if its grid is ready. The scratchpad holds the stack when it is free.
 * @param self Breath model to update.
 */
void update_breath_emission(BattleBreathModel* self)
{
    LibGridBase* grid = self->reference;

    if (grid != 0 && grid->func_slotc0() != 0)
    {
        if (g_battle->unk2c_bits.bit3 == 0)
        {
            g_battle->unk2c_bits.bit3 = 1;
            emit_breath_on_scratchpad(self);
            g_battle->unk2c_bits.bit3 = 0;
            return;
        }

        emit_breath_particles((Battle3B91A0Object2*)self);
    }
}

struct Battle3B99D0Object
{
    u8 unk00[0x6C];
    s16 unk6c;
    u8 unk6e[0xA36];
    float unkaa4;
    u8 unkaa8[0x14];
    s32 unkabc;
    u8 unkac0[0x1F];
    s8 unkadf;
    s8 unkae0;
    u8 unkae1[0x2B];
    void* unkb0c;
    s32 unkb10;
    u8 unkb14[0x10];
    s32 unkb24;
    s32 unkb28;
};

/**
 * @brief Set the primitive, blend mode and image of a breath model.
 * @param self Breath model to set up.
 */
void set_up_breath_model(Battle3B99D0Object* self)
{
    self->unk6c = 0x5105;
    func_00468E50(self, self->unkb24, 0, self->unkb28, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    func_0046AE20(self, self->unkb0c, (void*)self->unkb10);
}

struct Battle3B9A40Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x540];
    s32 unkaf0;
    s32 unkaf4;
    s32 unkaf8;
    s32 unkafc;
    float unkb00;
    s8 unkb04;
    s8 unkb05;
    u8 unkb06[0x2];
    s32 unkb08;
    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    s32 unkb18;
    float unkb1c;
    s32 unkb20;
    s32 unkb24;
    s32 unkb28;
    s32 unkb2c;
    u8 unkb30[0x10];
    FieldVec4A unkb40;
    u8 unkb50[0x24];
    s32 unkb74;
    s32 unkb78;
    s32 unkb7c;
    u8 unkb80[0x8];
    s8 unkb88;
    s8 unkb89;
    s8 unkb8a;
    s8 unkb8b;
    s8 unkb8c;
    s8 unkb8d;
    s8 unkb8e;
};

/**
 * @brief Construct a breath model without spread, spin and hits.
 * @param self Breath model to construct.
 * @return The breath model.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B9A40(Battle3B9A40Object* self)
{
    func_0046B620(self);
    self->unkb08 = (s32)D_16F670;
    self->unkaf0 = -1;
    self->unkaf4 = -1;
    self->unkaf8 = 0;
    self->unkafc = 0;
    self->unkb00 = -1.0f;
    self->unkb04 = 0;
    self->unkb05 = 0;
    self->unk00 = (s32)D_16DD20;
    self->unk5a0 = (s32)D_16DDC0;
    self->unk5a8 = (s32)D_16DDD0;
    self->unk5ac = (s32)D_16DDE8;
    self->unkb08 = (s32)D_16DE08;
    self->unkb14 = 0;
    self->unkb18 = 0;
    self->unkb1c = 1.0f;
    self->unkb20 = 0;
    self->unkb24 = 0;
    self->unkb28 = 2;
    self->unkb2c = 0;
    self->unkb0c = 0;
    self->unkb10 = 0;
    self->unk00 = (s32)D_16F7B0;
    self->unk5a0 = (s32)D_16F850;
    self->unk5a8 = (s32)D_16F860;
    self->unk5ac = (s32)D_16F878;
    self->unkb08 = (s32)D_16F898;
    clear_vector((LibVector4*)&self->unkb40);
    self->unkb40.w = 1.0f;
    self->unkb74 = 0;
    self->unkb78 = 0;
    self->unkb7c = 0;
    self->unkb88 = 0;
    self->unkb89 = 0;
    self->unkb8a = 0;
    self->unkb8b = 0;
    self->unkb8c = 0;
    self->unkb8d = 0;
    self->unkb8e = 0;
    return self;
}
