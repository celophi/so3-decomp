#include "overlays/3454-00/skills/frozen_dagger_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/interface/effect_manager.h"

class Battle2B8E30Object5;
class BattleActor;

struct BattlePartSet;

struct Battle2B8B90Object2;
class Battle2B8B90Object3;
class Battle2B8E30Object12;
class Battle2B8E30Object6;
struct Battle3977D0Object;
struct Battle39B040Object2;
struct Battle3AE190Object;
struct Battle3AE210Object;
struct Battle3B5210Object;
struct Battle3B5AC0Object2;

extern u8 D_15FD40[];

struct Battle2B8B90Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle2B8B90Object2* unk1c;
    s32 unk20;
    u8 unk24[0x48];
    Battle2B8B90Object3* unk6c[4];
    s32 unk7c[1];
};

class Battle2B8B90Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle2B8B90Object2
{
    s32 unk00[1];
};

/**
 * @brief Destroy the group of daggers and stop its sounds.
 * @param self Group to destroy.
 * @param flags Above zero to free the memory too.
 * @return The group.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B8B90(Battle2B8B90Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FD40;

        for (s32 i = 0; i < 4; i++)
        {
            if (self->unk6c[i] != 0)
            {
                resident_sound_stop(g_sound, self->unk7c[i], 0);
                self->unk6c[i]->func_slot10();
                self->unk6c[i] = 0;
            }
        }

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
                self->unk00 = (s32)D_15BE60;
                lib_object_detach_owner(self);

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE50;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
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

struct Battle2B8D30Object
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
    u8 unk26[0xE];
    s32 unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x4];
    s32 unk4c;
    u8 unk50[0x4];
    s32 unk54;
    u8 unk58[0x4];
    s32 unk5c;
    u8 unk60[0x4];
    s32 unk64;
    u8 unk68[0x4];
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    u8 unk7c[0x14];
    s32 unk90;
    s8 unk94;
    s8 unk95;
};

/**
 * @brief Create an empty group of daggers.
 * @param self Group to set up.
 * @return The group.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002B8D30(Battle2B8D30Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00 = (s32)D_15FD40;
    self->unk34 = 0;
    self->unk3c = 0;
    self->unk44 = 0;
    self->unk4c = 0;
    self->unk54 = 0;
    self->unk5c = 0;
    self->unk64 = 0;
    self->unk6c = 0;
    self->unk70 = 0;
    self->unk74 = 0;
    self->unk78 = 0;
    self->unk90 = 0;
    self->unk94 = 0;
    self->unk95 = 0;
    return self;
}

/**
 * @brief Cancel the dagger. One that is already flying fades away, one that still waits bursts.
 * @param self Dagger.
 */
void fade_out_frozen_dagger(BattleFrozenDagger* self)
{
    if (self->fade_timer == 0.0f)
    {
        self->is_canceled = 1;

        if (self->state >= 2)
        {
            self->state = 4;
        }
    }

    self->fade_timer += g_frame_ticks;
}

struct Battle2B8E30Object7
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    u8 unk90[352];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e[0x22];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    s8 unk39d;
    u8 unk39e[0xC2];
    FieldVec4A unk460;
    FieldVec4A unk470;
    Battle2B8E30Object12* unk480;
    Battle2B8E30Object6* unk484;
    Battle2B8E30Object5* unk488;
    float unk48c;
    float unk490;
    float unk494;
    float unk498;
    u8 unk49c;
    u8 unk49d;
    s8 unk49e;
    u8 unk49f;
    s8 unk4a0;
};

class Battle2B8E30Object12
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

class Battle2B8E30Object5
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

class Battle2B8E30Object2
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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    float unk82c;
    u8 unk830[0xE0];
    FieldVec4A unk910;
    u8 unk920[0x50];
    FieldVec4A unk970;
    u8 unk980[0x30];
    FieldVec4A unk9b0;
};

struct Battle2B8E30Object3
{
    FieldVec4A unk00;
    u8 unk10[32];
    float unk30;
    float unk34;
};

struct Battle2B8E30Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

class Battle2B8E30Object6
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

    virtual float func_slot5C(void* value0, s32 value1);
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update one dagger.
 *
 * It appears, floats until its turn comes and then flies at the target. It steers only for a short time and bursts on whatever it hits. A canceled or lost one
 * fades away.
 *
 */
void BattleFrozenDagger::update()
{
    Battle2B8E30Object7* self = (Battle2B8E30Object7*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);
    u8 state;
    bool blink = ((s32)self->unk368 & 1) != 0;
    state = self->unk36c;

    if (blink && state != 3 && state != 4 && self->unk480 != 0)
    {
        FieldVec4A spark;
        vu0_begin_move_along_xyz(&self->unk60, &self->unk2b0, -50.0f + 100.0f * battle_random_unit());
        vu0_end_move_along_xz(&spark);
        self->unk480->func_slot5C(&spark, 1);
    }

    switch (state)
    {
    case 3:
    {
        const FieldVec4A* source = &self->unk70;
        FieldVec4A scale = *source;
        float size = scale.x;
        size += 0.01f;
        size = ee_max(size, 1.1f);
        scale.x = size;
        scale.y = size;
        scale.z = size;
        scale.w = size;
        self->unk70 = scale;

        if (size >= 1.1f)
        {
            FieldVec4A place = self->unk60;
            self->unk470 = place;
            place.y = 10000.0f;
            self->unk60 = place;
            self->unk39d = 1;
            self->unk49e = 1;
            self->unk4a0 = 1;
        }

        break;
    }
    case 4:
    {
        const FieldVec4A* source = &self->unk40;
        FieldVec4A color = *source;
        float alpha = color.w - 0.1f * D_1B6688;
        alpha = ee_max(alpha, 0.0f);
        vu0_store_ones_xyz(&color);
        color.w = alpha;
        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        FieldVec4A place;

        if (!(alpha <= 0.0f))
        {
            vu0_move_along_xyz(&place, &self->unk60, &self->unk2b0, self->unk490 * D_1B6688);
        }
        else
        {
            place = self->unk60;
            place.y = 10000.0f;
            self->unk39d = 1;
        }

        self->unk60 = place;
        break;
    }
    case 0:
        if (self->unk488 != 0)
        {
            float level = self->unk488->unk22c;
            level += 0.026666667f * D_1B6688;
            level = ee_min(level, 0.8f);
            self->unk488->unk22c = level;
        }

        if (self->unk49f == 0)
        {
            float frame;
            get_motion_marker((BattlePartSet*)self->unk1f0, &frame);

            if (frame >= 1.0f)
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36c = 1;
            }
        }
        else
        {
            self->unk36c = 3;
        }

        break;
    case 1:
        if (self->unk49f == 0)
        {
            if (self->unk368 < self->unk48c)
            {
                float angle = self->unk498;
                float base;
                float height = 10.0f * func_004CC690(angle);
                FieldVec4A place = self->unk60;
                angle += 0.10471976f;
                base = self->unk494;
                place.y = base + height;
                self->unk60 = place;

                if (angle >= 6.2831855f)
                {
                    angle -= 6.2831855f;
                }

                self->unk498 = angle;

                if (self->unk368 >= self->unk48c - 10.0f)
                {
                    set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                }
            }
            else
            {
                self->unk460 = self->unk60;
                self->unk470 = self->unk334->position;
                float height = self->unk334->height;
                self->unk470.y -= 0.5f * height;
                self->unk36c = 2;
                self->unk368 = 0.0f;
                void* memory = (void*)func_00100AC0(0xAC0, 0);

                if (memory != 0)
                {
                    memory = func_003977D0((Battle3977D0Object*)memory);
                }

                Battle2B8E30Object2* effect = (Battle2B8E30Object2*)memory;

                if (effect != 0)
                {
                    set_shared_texture((Battle39B040Object2*)effect, 0x12, -1);
                    FieldVec4A direction = self->unk2b0;
                    FieldVec4A place;
                    vu0_begin_move_along_xyz(&self->unk60, &direction, 60.0f);
                    effect->unk910 = direction;
                    vu0_end_move_against_xz(&place);
                    effect->func_slot20(&place);
                    set_ring_shape((Battle3AE210Object*)effect, 0x80FF8060, 0x80FF8060, 40.0f, 10.0f, 0.0f);
                    effect->unk828 = 0;
                    effect->unk82c = 0.0f;
                    FieldVec4A size;
                    FieldVec4A growth;
                    clear_vector((LibVector4*)&size);
                    clear_vector((LibVector4*)&growth);
                    size.x = size.y = 200.0f;
                    growth.x = growth.y = 50.0f;
                    Battle2B8E30Object3* first = (Battle2B8E30Object3*)&effect->unk970;
                    first->unk00 = size;
                    vu0_scale_xyz(first->unk10, &growth, 0.5f);
                    first->unk30 = -500.0f;
                    first->unk34 = -300.0f;
                    first->unk34 *= 0.5f;
                    bool registered;
                    Battle2B8E30Object3* second = (Battle2B8E30Object3*)&effect->unk9b0;
                    second->unk00 = size;
                    vu0_scale_xyz(second->unk10, &growth, 0.5f);
                    second->unk30 = -500.0f;
                    second->unk34 = -300.0f;
                    second->unk34 *= 0.5f;
                    registered = false;

                    if (effect->func_slot108() != 0)
                    {
                        s32 index = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect, 0, 2);

                        if (index >= 0)
                        {
                            registered = true;
                            effect->unk820 = 2;
                            effect->unk824 = index;
                        }
                    }

                    if (!registered)
                    {
                        effect->func_slot10();
                        func_00121FE0(0);
                    }
                }
            }
        }
        else
        {
            self->unk36c = 3;
        }

        break;
    case 2:
    {
        if (self->unk36d == 0)
        {
            float frame;
            get_motion_marker((BattlePartSet*)self->unk1f0, &frame);

            if (frame >= 3.0f)
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36d = 1;
            }
        }

        FieldVec4A place = self->unk60;
        FieldVec4A direction = self->unk2b0;

        if (self->unk49d != 0)
        {
            turn_direction_by_yaw_pitch(&place, &self->unk470, (Battle3AE190Object*)&direction, 0.05235988f * D_1B6688, 0.08726646f * D_1B6688);
            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(self->unk90, &angles);
            self->unk2b0 = direction;
            u32 steps = (u32)D_1B6688;
            self->unk49c = self->unk49c + steps;

            if (self->unk49c >= 7)
            {
                self->unk49d = 0;
            }
        }

        vu0_move_along_xyz(&place, &place, &direction, self->unk490 * D_1B6688);
        FieldVec4A distance;
        vu0_load_vf2(&self->unk460);
        self->unk490 += 0.8f;
        vu0_store_distance_vf1_vf2(&distance);

        if (distance.x >= 1200.0f)
        {
            const FieldVec4A* source = &self->unk40;
            FieldVec4A color = *source;
            float alpha = color.w - 0.1f * D_1B6688;
            vu0_store_ones_xyz(&color);
            color.w = alpha;
            battle_effect_body_set_color((Battle270810Object6*)self, &color);

            if (color.w <= 0.5f)
            {
                self->unk36c = 4;
            }
        }

        void* hit;
        Battle2B8E30Object8 test;
        test.unk11 = 4;
        test.unk0c = 1;
        test.unk00 = (s32)&place;
        test.unk0d = 1;
        test.unk04 = (s32)&self->unk470;
        test.unk0e = 1;
        test.unk08 = (s32)&hit;
        test.unk0f = 1;

        switch (find_effect_hit((Battle3B5210Object*)self->unk290, &test))
        {
        case 0:
            g_battle->app->hit_marks->unk08 = 0;
            battle_apply_attack_hit(self->unk338, hit, &self->unk470, self->unk358, self->unk35c, &place, (s32)(self->unk394 * self->unk390), 0, 0);
            place.y = 10000.0f;
            self->unk49e = 1;
            self->unk39d = 1;
            self->unk36c = 100;
            break;
        case 1:
        case 2:
            place.y = 10000.0f;
            self->unk49e = 1;
            self->unk39d = 1;
            self->unk36c = 100;
            break;
        case 3:
            self->unk39d = 1;
            self->unk36c = 100;
            break;
        }

        self->unk60 = place;

        if (self->unk488 != 0)
        {
            self->unk488->func_slot20(&place);
        }

        if (blink && self->unk484 != 0)
        {
            self->unk484->func_slot5C(&place, 1);
        }

        break;
    }
    default:
        self->unk39d = 1;
        break;
    }

    self->unk368 += D_1B6688;
}
#pragma pop

/**
 * @brief Load the dagger and place it at its first floating height.
 * @param self Dagger.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_frozen_dagger(BattleFrozenDagger* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    FieldVec4A position = self->position;
    self->base_height = position.y;
    float sine = func_004CC690(self->float_angle);
    position.y += 10.0f * sine;
    self->position = position;
    allocate_sound_slots((Battle3B5AC0Object2*)&self->unk290, 1);
    return 1;
}

/** @brief Destroy the dagger and its light. */
BattleFrozenDagger::~BattleFrozenDagger()
{
    Battle2B8E30Object5* light = this->light;

    if (light != 0)
    {
        light->func_slot10();
        this->light = 0;
    }
}
