#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/tail_line_object.h"
#include "overlays/3454-00/enemies/succubus.h"
#include "overlays/3454-00/skills/sophia_attack_long_effect.h"

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * @param self Flight to work on.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void count_flight_miss(BattleGeneralFlight* self)
{
    if (self->counts_miss != 0)
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0)
        {
            func_00234420(trophies, (s32)self->unk338);
        }

        self->counts_miss = 0;
    }
}

struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle270480Object4;
struct Battle3ADD30Object;
struct Battle3B5870Object;
struct Battle3C8740Object2;
struct Battle3C8740Object3;
struct Battle3C8A10Object;
struct Battle3C8A10Object2;
struct Battle3C8A10Object3;
class Battle3C8B30Object;
struct Battle3C8B30Object3;
struct Battle3C8B30Object5;
struct Battle3C8B30Object6;
class Battle3C8B30Object7;
struct Battle3C8B30Object8;
struct Battle3C9120Object2;
struct Battle3C9120Object3;
struct Battle3C9360Object;
struct Battle3C9360Object2;
struct Battle3C9360Object3;
struct Battle3C9360Object6;
class Battle3C9480Object;
struct Battle3C9480Object3;
struct Battle3C9480Object5;
struct Battle3C9480Object6;
class Battle3C9480Object7;
struct Battle3C9480Object8;
class Battle3C9A70Object;
struct Battle3C9A70Object2;
struct Battle3C9A70Object3;
struct Battle3C9E80Object4;
struct Battle3C9E80Object5;
struct Battle3C9E80Object6;

extern u8 D_15EE20[];
extern u8 D_16CB10[];

class Battle3C8740Object
{
public:
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    Battle3C8740Object2* unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C();

    u8 unk48[0x8];
    Battle3C8740Object3* unk50;
};

struct Battle3C8740Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
};

struct Battle3C8740Object2
{
    FieldVec4A unk00[1];
};

struct Battle3C8740Object3
{
    u8 unk00[0x4EC];
    s32 unk4ec;
};

struct Battle3C8740ObjectLayout
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    Battle3C8740Object2* unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    Battle3C8740Object3* unk50;
};

struct Battle3C8740ObjectLayoutInit : Battle3C8740ObjectLayout
{
    Battle3C8740ObjectLayoutInit()
    {
    }

    ~Battle3C8740ObjectLayoutInit();
};

struct Battle3C8740ObjectLayoutMade : Battle3C8740ObjectLayoutInit
{
    Battle3C8740ObjectLayoutMade()
    {
    *(s32*)((u8*)this + 0x44) = (s32)D_16BB00;
    unk2c = 0;
    unk2d = 0;
    unk2e = 0;
    unk34 = 0;
    unk3c = 1.0f;
    unk40 = 1.0f;
    unk30 = 0;
    *(s32*)((u8*)this + 0x44) = (s32)D_16CB10;
    }
};

/**
 * @brief Make the tail line behind the flight from its settings.
 * @param self Flight.
 * @param settings Colors, widths, length and delay of the line.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003C8740(Battle3C8740Object3* self, Battle3C8740Object4* settings)
{
    Battle3C8740Object* source;
    bool has_positions;
    BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

    if (tail_pool != 0)
    {
        source = (Battle3C8740Object*)new (0) Battle3C8740ObjectLayoutMade;

        if (source != 0)
        {
            source->unk50 = self;
            source->unk00 = settings->unk00;
            source->unk10 = settings->unk10;
            source->unk20 = settings->unk20;
            source->unk24 = settings->unk24;
            source->unk28 = settings->unk28;

            if (settings->unk2c > 0)
            {
                source->unk34 = 1;
                source->unk38 = 0;
                Battle3C8740Object2* positions = (Battle3C8740Object2*)func_00142F10((s32) operator new[](0x30, 0), D_1F5DD0, 0, 0x10, 2);

                if (positions != 0)
                {
                    source->unk30 = positions;

                    for (s32 i = 0; i < 2; i++)
                    {
                        positions->unk00[i] = *(FieldVec4A*)((u8*)source->func_slot0C());
                    }

                    has_positions = 1;
                }
                else
                {
                    has_positions = 0;
                }

                if (has_positions)
                {
                    self->unk4ec = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)source);
                    return;
                }

                if (source != 0)
                {
                    source->func_slot08(1);
                }
            }
            else
            {
                self->unk4ec = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)source);
            }
        }
    }
}

struct Battle3C8900Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

/**
 * @brief Destroy the tail line source of a flight.
 * @param self Source.
 * @param delete_flag Positive to free the memory too.
 * @return The source.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C8900(Battle3C8900Object* self, s16 delete_flag)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16CB10;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 positions = self->unk30;

            if (positions != 0)
            {
                operator delete[]((void*)(positions - 0x10));
            }

            self->unk30 = 0;
        }

        if (delete_flag > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C8990Object
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0xE];
    s8 unk3ac;
    u8 unk3ad[0xC3];
    FieldVec4A unk470;
    u8 unk480[0x40];
    s32 unk4c0;
    u8 unk4c4[0x32];
    u8 unk4f6;
    u8 unk4f7[0x1];
    s8 unk4f8;
    u8 unk4f9[0x4];
    u8 unk4fd;
};

struct Battle3C8990Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_flight(Battle3C8990Object* self, s32 origin, Battle3C8990Object2* point, void* hit_actor)
{
    if (self->unk4c0 == 0)
    {
        self->unk3ac = 1;
    }

    self->unk470 = point->unk00;
    hit_actor_with_effect((Battle3B41F0Object2*)self->unk290, origin, (s32)point, (s32)hit_actor);

    if (self->unk4fd == 0)
    {
        if (self->unk4f6 != 0)
        {
            finish_flight((Battle3C8A10Object6*)self);
            return;
        }

        self->unk4f8 = 0;
        self->unk39d = 0;
        return;
    }

    self->unk39d = 0;
}

struct Battle3C8A10Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[84];
    Battle3C8A10Object* unk2e4;
    u8 unk2e8[0xB1];
    u8 unk399;
    u8 unk39a[0x3];
    s8 unk39d;
    u8 unk39e[0xD2];
    FieldVec4A unk470;
    u8 unk480[0x48];
    Battle3C8A10Object3* unk4c8;
    u8 unk4cc[0x20];
    s32 unk4ec;
    u8 unk4f0[0x5];
    u8 unk4f5;
    u8 unk4f6[0x2];
    s8 unk4f8;
    u8 unk4f9[0x3];
    s8 unk4fc;
};

struct Battle3C8A10Object
{
    Battle3C8A10Object2* unk00[1];
};

struct Battle3C8A10Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle3C8A10Object3
{
    u8 unk00[0x22C];
    s32 unk22c;
};

struct Battle3C8A10Object4
{
    s32 unk00;
    s8 unk04;
};

struct Battle3C8A10Object5Base
{
    u8 unk00[0x18];
};

class Battle3C8A10Object5 : public Battle3C8A10Object5Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 * @param self Flight to work on.
 */
void finish_flight(Battle3C8A10Object6* self)
{
    FieldVec4A hidden_position;
    s32 emitter_count;
    self->unk39d = 1;
    self->unk4f8 = 0;
    self->unk4fc = 1;
    self->unk470 = hidden_position = self->unk60;
    hidden_position.y = 10000.0f;
    self->unk60 = hidden_position;
    Battle3C8A10Object* emitters = self->unk2e4;

    if (emitters != 0)
    {
        emitter_count = self->unk399;

        for (s32 i = 0; i < emitter_count; i++)
        {
            Battle3C8A10Object2* emitter = emitters->unk00[i];

            if (emitter != 0)
            {
                emitter->unk3ec = 0;
            }
        }
    }

    Battle3C8A10Object3* trail = self->unk4c8;

    if (trail != 0)
    {
        trail->unk22c--;
        self->unk4c8 = 0;
    }

    s32 tail_index = self->unk4ec;

    if (tail_index >= 0)
    {
        BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

        if (tail_pool != 0)
        {
            Battle3C8A10Object4* tail = (Battle3C8A10Object4*)(tail_pool->unk04->unk14 + (tail_index << 7) + 120);
            tail->unk04 = 1;
            tail->unk00 = 0;
        }

        self->unk4ec = -1;
    }

    if (self->unk4f5 != 0 && !has_live_particles((Battle3B5CC0Object7*)self->unk290))
    {
        ((Battle3C8A10Object5*)self->unk290)->func_slot0C();
    }
}

struct Battle3C8B30Object4
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    u8 unk290[8];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x4];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x38];
    u8 unk2f8[60];
    Battle3C8B30Object5* unk334;
    s32 unk338;
    u8 unk33c[0x4];
    s32 unk340;
    Battle3C8B30Object6* unk344;
    s32 unk348;
    s32 unk34c;
    u8 unk350[0x18];
    float unk368;
    u8 unk36c[0x31];
    u8 unk39d;
    u8 unk39e[0xC2];
    u8 unk460[32];
    FieldVec4A unk480;
    FieldVec4A unk490;
    u8 unk4a0[36];
    Battle3C8B30Object* unk4c4;
    Battle3C8B30Object7* unk4c8;
    s32 unk4cc;
    float unk4d0;
    float unk4d4;
    u8 unk4d8[0x8];
    float unk4e0;
    float unk4e4;
    float unk4e8;
    u8 unk4ec[0x4];
    u8 unk4f0;
    u8 unk4f1;
    u8 unk4f2[0x2];
    u8 unk4f4;
    u8 unk4f5[0x2];
    u8 unk4f7;
    u8 unk4f8;
    u8 unk4f9;
    u8 unk4fa;
    u8 unk4fb;
    u8 unk4fc;
};

class Battle3C8B30Object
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

struct Battle3C8B30Object5
{
    u8 unk00[0x28C];
    Battle3C8B30Object* unk28c;
};

struct Battle3C8B30Object6
{
    s32 unk00[1];
};

struct Battle3C8B30Object2
{
    Battle3C8B30Object8* unk00;
};

struct Battle3C8B30Object8
{
    u8 unk00[0x22C];
    float unk22c;
};

class Battle3C8B30Object7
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

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0x220];
    Battle3C8B30Object3* unk224;
};

struct Battle3C8B30Object3
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

/** @brief Move the flight on, turn it toward its goal, test for hits and end it when its time, range or distance is reached. */
void BattleGeneralFlight::update()
{
    Battle3C8B30Object4* self = (Battle3C8B30Object4*)this;
    FieldVec4A new_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A faded_color;
    FieldVec4A trail_position;
    FieldVec4A distance_vector;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    if (self->unk39d == 0)
    {
        new_position = self->unk60;

        if (self->unk4f1 != 0)
        {
            goal = self->unk480;
        }
        else
        {
            Battle3C8B30Object* goal_node = self->unk4c4;
            goal_node = goal_node == 0 ? self->unk334->unk28c : goal_node;

            if (goal_node->unk61 == 0)
            {
                goal_node->func_slot60();
            }

            goal.x = goal_node->unk9c;
            goal.y = goal_node->unkac;
            goal.z = goal_node->unkbc;
            goal.w = 1.0f;
        }

        direction = self->unk2b0;

        if (self->unk4fa != 0)
        {
            move_flight((Battle3C9A70Object*)self->unk460, (Battle3C9A70Object2*)&new_position, &goal, (Battle3C9A70Object3*)&direction);
            self->unk60 = new_position;
            self->unk2b0 = direction;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
        }

        bool can_hit = 1;

        if (self->unk4f4 == 0)
        {
            switch (self->unk298)
            {
            case 1:
                if (!(self->unk4e0 < self->unk29c))
                {
                    self->unk4f4 = 1;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                }

                break;
            case 2:
                float time = self->unk368 + g_frame_ticks;
                self->unk368 = time;

                if (!(time < self->unk29c))
                {
                    self->unk4f4 = 1;
                    self->unk368 = 0.0f;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                }

                break;
            case 3:
                vu0_distance_xyz(&new_position, &distance_vector, &goal);

                float goal_distance = distance_vector.x;

                if (goal_distance <= self->unk29c)
                {
                    self->unk4f4 = 1;
                    self->unk368 = 0.0f;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                    self->unk60 = goal;
                    self->unk4fa = 0;
                }

                break;
            }

            if (self->unk4f4 != 0)
            {
                float fade_rate = self->unk4e4;

                if (fade_rate != 0.0f)
                {
                    self->unk34c = (s32)(1.0f / fade_rate);
                }
                else
                {
                    self->unk34c = 1;
                }

                void* linked_effect = (void*)self->unk340;

                if (linked_effect != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, linked_effect, 0);
                    self->unk340 = 0;
                }

                s32 sound_index = 0;

                if (self->unk344 != 0)
                {
                    while (sound_index < self->unk348)
                    {
                        s32 sound = self->unk344->unk00[sound_index];

                        if (sound >= 0)
                        {
                            resident_sound_stop(g_sound, sound, self->unk34c);
                            self->unk344->unk00[sound_index] = -1;
                        }

                        sound_index++;
                    }

                    operator delete[](self->unk344);
                    self->unk344 = 0;
                }
            }
        }
        else
        {
            float fade_time = self->unk368 + g_frame_ticks;
            self->unk368 = fade_time;
            float opacity = 1.0f - self->unk4e4 * fade_time;

            if (opacity < 0.5f)
            {
                can_hit = 0;

                if (self->unk4fb != 0)
                {
                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0)
                    {
                        func_00234420(trophies, self->unk338);
                    }

                    self->unk4fb = 0;
                }

                if (opacity <= 0.0f)
                {
                    opacity = 0.0f;
                    finish_flight((Battle3C8A10Object6*)self);
                }
            }

            faded_color = self->unk40;
            faded_color.w *= opacity;
            battle_effect_body_set_color((Battle270810Object6*)self, &faded_color);
            Battle3C8B30Object2* light = (Battle3C8B30Object2*)self->unk2f8;
            s32 light_index = 0;

            while (light_index < 4)
            {
                if (light->unk00 != 0)
                {
                    light->unk00->unk22c = ee_max(opacity * light->unk00->unk22c, 0.0f);
                }

                light++;
                light_index++;
            }
        }

        if (can_hit && self->unk4f8 != 0)
        {
            if (g_battle->status->phase <= 4)
            {
                self->unk4fc = 0;
                test_effect_hit((Battle3B5870Object*)self->unk290, &new_position, self->unk4f0, 4);

                if (self->unk4f9 != 0 && self->unk4fc == 0)
                {
                    test_effect_line_hit((Battle3B4C50Object*)self->unk290, &new_position, self->unk4a0, &new_position, self->unk4f0, self->unk4e8);
                }
            }

            if (self->unk4c8 != 0)
            {
                float trail_time = self->unk4d4 + g_frame_ticks;
                self->unk4d4 = trail_time;

                if (!(trail_time < self->unk4d0))
                {
                    self->unk4d4 = 0.0f;
                    trail_position = self->unk60;

                    if (self->unk4f7 != 0)
                    {
                        Battle3C8B30Object3* trail_emitter = self->unk4c8->unk224;

                        if (trail_emitter != 0)
                        {
                            trail_emitter->unk270 = self->unk490;
                        }
                    }

                    self->unk4c8->func_slot5C((s32)&trail_position, self->unk4cc);
                }
            }
        }
    }
    else
    {
        finish_flight((Battle3C8A10Object6*)self);
    }
}

/**
 * @brief Load the flight and make its hits silent.
 * @param self Flight.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 func_003C90A0(BattleSophiaPachinkoShot* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    self->hit_override_flags |= 0x20;
    return load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data);
}

/**
 * @brief Count the shot in the battle trophies if it ended without a hit. This happens only once.
 * @param self Flight to work on.
 * TODO: My guess is that the counter is for missed shots. Only Norton's shot raises the flag, and it is cleared in the same way for every flight.
 */
void count_model_flight_miss(BattleGeneralFlightModel* self)
{
    if (self->counts_miss != 0)
    {
        BattleTrophies* trophies = g_battle->status->trophies;

        if (trophies != 0)
        {
            func_00234420(trophies, (s32)self->unk338);
        }

        self->counts_miss = 0;
    }
}

class Battle3C9120Object
{
public:
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    Battle3C9120Object2* unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C();

    u8 unk48[0x8];
    Battle3C9120Object3* unk50;
};

struct Battle3C9120Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
};

struct Battle3C9120Object2
{
    FieldVec4A unk00[1];
};

struct Battle3C9120Object3
{
    u8 unk00[0x2AC];
    s32 unk2ac;
};

struct Battle3C9120ObjectLayout
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    Battle3C9120Object2* unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    Battle3C9120Object3* unk50;
};

struct Battle3C9120ObjectLayoutInit : Battle3C9120ObjectLayout
{
    Battle3C9120ObjectLayoutInit()
    {
    }

    ~Battle3C9120ObjectLayoutInit();
};

struct Battle3C9120ObjectLayoutMade : Battle3C9120ObjectLayoutInit
{
    Battle3C9120ObjectLayoutMade()
    {
    *(s32*)((u8*)this + 0x44) = (s32)D_16BB00;
    unk2c = 0;
    unk2d = 0;
    unk2e = 0;
    unk34 = 0;
    unk3c = 1.0f;
    unk40 = 1.0f;
    unk30 = 0;
    *(s32*)((u8*)this + 0x44) = (s32)D_16CB10;
    }
};

/**
 * @brief Make the tail line behind the flight from its settings.
 * @param self Flight.
 * @param settings Colors, widths, length and delay of the line.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003C9120(Battle3C9120Object3* self, Battle3C9120Object4* settings)
{
    Battle3C9120Object* source;
    bool has_positions;
    BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

    if (tail_pool != 0)
    {
        source = (Battle3C9120Object*)new (0) Battle3C9120ObjectLayoutMade;

        if (source != 0)
        {
            source->unk50 = self;
            source->unk00 = settings->unk00;
            source->unk10 = settings->unk10;
            source->unk20 = settings->unk20;
            source->unk24 = settings->unk24;
            source->unk28 = settings->unk28;

            if (settings->unk2c > 0)
            {
                source->unk34 = 1;
                source->unk38 = 0;
                Battle3C9120Object2* positions = (Battle3C9120Object2*)func_00142F10((s32) operator new[](0x30, 0), D_1F5DD0, 0, 0x10, 2);

                if (positions != 0)
                {
                    source->unk30 = positions;

                    for (s32 i = 0; i < 2; i++)
                    {
                        positions->unk00[i] = *(FieldVec4A*)((u8*)source->func_slot0C());
                    }

                    has_positions = 1;
                }
                else
                {
                    has_positions = 0;
                }

                if (has_positions)
                {
                    self->unk2ac = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)source);
                    return;
                }

                if (source != 0)
                {
                    source->func_slot08(1);
                }
            }
            else
            {
                self->unk2ac = add_tail_line(tail_pool->unk00, (Battle3BE670Object2*)source);
            }
        }
    }
}

struct Battle3C92E0Object
{
    u8 unk00[0xD0];
    u8 unkd0[269];
    s8 unk1dd;
    u8 unk1de[0xE];
    s8 unk1ec;
    u8 unk1ed[0x43];
    FieldVec4A unk230;
    u8 unk240[0x40];
    s32 unk280;
    u8 unk284[0x32];
    u8 unk2b6;
    u8 unk2b7[0x1];
    s8 unk2b8;
    u8 unk2b9[0x4];
    u8 unk2bd;
};

struct Battle3C92E0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor, then end the flight, stop hitting, or fly on if the flight pierces.
 * @param self Flight to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_model_flight(Battle3C92E0Object* self, s32 origin, Battle3C92E0Object2* point, void* hit_actor)
{
    if (self->unk280 == 0)
    {
        self->unk1ec = 1;
    }

    self->unk230 = point->unk00;
    hit_actor_with_effect((Battle3B41F0Object2*)self->unkd0, origin, (s32)point, (s32)hit_actor);

    if (self->unk2bd == 0)
    {
        if (self->unk2b6 != 0)
        {
            finish_model_flight((Battle3C9360Object6*)self);
            return;
        }

        self->unk2b8 = 0;
        self->unk1dd = 0;
        return;
    }

    self->unk1dd = 0;
}

struct Battle3C9360Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x60];
    u8 unkd0[84];
    Battle3C9360Object* unk124;
    u8 unk128[0xB1];
    u8 unk1d9;
    u8 unk1da[0x3];
    s8 unk1dd;
    u8 unk1de[0x52];
    FieldVec4A unk230;
    u8 unk240[0x48];
    Battle3C9360Object3* unk288;
    u8 unk28c[0x20];
    s32 unk2ac;
    u8 unk2b0[0x5];
    u8 unk2b5;
    u8 unk2b6[0x2];
    s8 unk2b8;
    u8 unk2b9[0x3];
    s8 unk2bc;
};

struct Battle3C9360Object
{
    Battle3C9360Object2* unk00[1];
};

struct Battle3C9360Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle3C9360Object3
{
    u8 unk00[0x22C];
    s32 unk22c;
};

struct Battle3C9360Object4
{
    s32 unk00;
    s8 unk04;
};

struct Battle3C9360Object5Base
{
    u8 unk00[0x18];
};

class Battle3C9360Object5 : public Battle3C9360Object5Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief End the flight. The body moves out of sight, and its trail and particles fade on their own.
 * @param self Flight to work on.
 */
void finish_model_flight(Battle3C9360Object6* self)
{
    FieldVec4A hidden_position;
    s32 emitter_count;
    self->unk1dd = 1;
    self->unk2b8 = 0;
    self->unk2bc = 1;
    self->unk230 = hidden_position = self->unk60;
    hidden_position.y = 10000.0f;
    self->unk60 = hidden_position;
    Battle3C9360Object* emitters = self->unk124;

    if (emitters != 0)
    {
        emitter_count = self->unk1d9;

        for (s32 i = 0; i < emitter_count; i++)
        {
            Battle3C9360Object2* emitter = emitters->unk00[i];

            if (emitter != 0)
            {
                emitter->unk3ec = 0;
            }
        }
    }

    Battle3C9360Object3* trail = self->unk288;

    if (trail != 0)
    {
        trail->unk22c--;
        self->unk288 = 0;
    }

    emitter_count = self->unk2ac;

    if (emitter_count >= 0)
    {
        BattleData_18_c0* tail_pool = g_battle->app->tail_lines;

        if (tail_pool != 0)
        {
            Battle3C9360Object4* tail = (Battle3C9360Object4*)(tail_pool->unk04->unk14 + (emitter_count << 7) + 120);
            tail->unk04 = 1;
            tail->unk00 = 0;
        }

        self->unk2ac = -1;
    }

    if (self->unk2b5 != 0 && !has_live_particles((Battle3B5CC0Object7*)self->unkd0))
    {
        ((Battle3C9360Object5*)self->unkd0)->func_slot0C();
    }
}

struct Battle3C9480Object4
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x4];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x38];
    u8 unk138[60];
    Battle3C9480Object5* unk174;
    s32 unk178;
    u8 unk17c[0x4];
    s32 unk180;
    Battle3C9480Object6* unk184;
    s32 unk188;
    s32 unk18c;
    u8 unk190[0x18];
    float unk1a8;
    u8 unk1ac[0x31];
    u8 unk1dd;
    u8 unk1de[0x42];
    u8 unk220[32];
    FieldVec4A unk240;
    FieldVec4A unk250;
    u8 unk260[36];
    Battle3C9480Object* unk284;
    Battle3C9480Object7* unk288;
    s32 unk28c;
    float unk290;
    float unk294;
    u8 unk298[0x8];
    float unk2a0;
    float unk2a4;
    float unk2a8;
    u8 unk2ac[0x4];
    u8 unk2b0;
    u8 unk2b1;
    u8 unk2b2[0x2];
    u8 unk2b4;
    u8 unk2b5[0x2];
    u8 unk2b7;
    u8 unk2b8;
    u8 unk2b9;
    u8 unk2ba;
    u8 unk2bb;
    u8 unk2bc;
};

class Battle3C9480Object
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

struct Battle3C9480Object5
{
    u8 unk00[0x28C];
    Battle3C9480Object* unk28c;
};

struct Battle3C9480Object6
{
    s32 unk00[1];
};

struct Battle3C9480Object2
{
    Battle3C9480Object8* unk00;
};

struct Battle3C9480Object8
{
    u8 unk00[0x22C];
    float unk22c;
};

class Battle3C9480Object7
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

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0x220];
    Battle3C9480Object3* unk224;
};

struct Battle3C9480Object3
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

/** @brief Move the flight on, turn it toward its goal, test for hits and end it when its time, range or distance is reached. */
void BattleGeneralFlightModel::update()
{
    Battle3C9480Object4* self = (Battle3C9480Object4*)this;
    FieldVec4A new_position;
    FieldVec4A goal;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A faded_color;
    FieldVec4A trail_position;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)self);

    if (self->unk1dd == 0)
    {
        new_position = self->unk60;

        if (self->unk2b1 != 0)
        {
            goal = self->unk240;
        }
        else
        {
            Battle3C9480Object* goal_node = self->unk284;
            goal_node = goal_node == 0 ? self->unk174->unk28c : goal_node;

            if (goal_node->unk61 == 0)
            {
                goal_node->func_slot60();
            }

            goal.x = goal_node->unk9c;
            goal.y = goal_node->unkac;
            goal.z = goal_node->unkbc;
            goal.w = 1.0f;
        }

        direction = self->unkf0;

        if (self->unk2ba != 0)
        {
            move_flight((Battle3C9A70Object*)self->unk220, (Battle3C9A70Object2*)&new_position, &goal, (Battle3C9A70Object3*)&direction);
            self->unk60 = new_position;
            self->unkf0 = direction;
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&angles);
        }

        bool can_hit = 1;

        if (self->unk2b4 == 0)
        {
            switch (self->unkd8)
            {
            case 1:
                if (!(self->unk2a0 < self->unkdc))
                {
                    self->unk2b4 = 1;
                    self->unk1a8 = 0.0f;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                }

                break;
            case 2:
                float time = self->unk1a8 + g_frame_ticks;
                self->unk1a8 = time;

                if (!(time < self->unkdc))
                {
                    self->unk2b4 = 1;
                    self->unk1a8 = 0.0f;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                }

                break;
            case 3:

                if (vector_distance(&new_position, &goal) <= self->unkdc)
                {
                    self->unk2b4 = 1;
                    self->unk1a8 = 0.0f;
                    set_model_render_mode((Battle270480Object4*)self, 2);
                    self->unk60 = goal;
                    self->unk2ba = 0;
                }

                break;
            }

            if (self->unk2b4 != 0)
            {
                float fade_rate = self->unk2a4;

                if (fade_rate != 0.0f)
                {
                    self->unk18c = (s32)(1.0f / fade_rate);
                }
                else
                {
                    self->unk18c = 1;
                }

                void* linked_effect = (void*)self->unk180;

                if (linked_effect != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, linked_effect, 0);
                    self->unk180 = 0;
                }

                s32 sound_index = 0;

                if (self->unk184 != 0)
                {
                    while (sound_index < self->unk188)
                    {
                        s32 sound = self->unk184->unk00[sound_index];

                        if (sound >= 0)
                        {
                            resident_sound_stop(g_sound, sound, self->unk18c);
                            self->unk184->unk00[sound_index] = -1;
                        }

                        sound_index++;
                    }

                    operator delete[](self->unk184);
                    self->unk184 = 0;
                }
            }
        }
        else
        {
            float fade_time = self->unk1a8 + g_frame_ticks;
            self->unk1a8 = fade_time;
            float opacity = 1.0f - self->unk2a4 * fade_time;

            if (opacity < 0.5f)
            {
                can_hit = 0;

                if (self->unk2bb != 0)
                {
                    BattleTrophies* trophies = g_battle->status->trophies;

                    if (trophies != 0)
                    {
                        func_00234420(trophies, self->unk178);
                    }

                    self->unk2bb = 0;
                }

                if (opacity <= 0.0f)
                {
                    opacity = 0.0f;
                    finish_model_flight((Battle3C9360Object6*)self);
                }
            }

            faded_color = self->unk40;
            faded_color.w *= opacity;
            battle_effect_body_set_color((Battle270810Object6*)self, &faded_color);
            Battle3C9480Object2* light = (Battle3C9480Object2*)self->unk138;
            s32 light_index = 0;

            while (light_index < 4)
            {
                if (light->unk00 != 0)
                {
                    light->unk00->unk22c = ee_max(opacity * light->unk00->unk22c, 0.0f);
                }

                light++;
                light_index++;
            }
        }

        if (can_hit && self->unk2b8 != 0)
        {
            if (g_battle->status->phase <= 4)
            {
                self->unk2bc = 0;
                test_effect_hit((Battle3B5870Object*)self->unkd0, &new_position, self->unk2b0, 4);

                if (self->unk2b9 != 0 && self->unk2bc == 0)
                {
                    test_effect_line_hit((Battle3B4C50Object*)self->unkd0, &new_position, self->unk260, &new_position, self->unk2b0, self->unk2a8);
                }
            }

            if (self->unk288 != 0)
            {
                float trail_time = self->unk294 + g_frame_ticks;
                self->unk294 = trail_time;

                if (!(trail_time < self->unk290))
                {
                    self->unk294 = 0.0f;
                    trail_position = self->unk60;

                    if (self->unk2b7 != 0)
                    {
                        Battle3C9480Object3* trail_emitter = self->unk288->unk224;

                        if (trail_emitter != 0)
                        {
                            trail_emitter->unk270 = self->unk250;
                        }
                    }

                    self->unk288->func_slot5C((s32)&trail_position, self->unk28c);
                }
            }
        }
    }
    else
    {
        finish_model_flight((Battle3C9360Object6*)self);
    }
}

/**
 * @brief Load the flight and make its hits silent.
 * @param self Flight.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 func_003C9A00(BattleSuccubusShot* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    self->hit_override_flags |= 0x20;
    return load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data);
}

struct Battle3C9A30Object
{
    u8 unk00[0x50];
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    u8 unk7c[0x17];
    s8 unk93;
};

struct Battle3C9A30Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Choose how the flight turns toward its goal.
 * @param self Flight to work on.
 * @param mode Zero for a straight line, one for separate turns around and up, two for a direct turn, three for random steps.
 * @param settings Turn speeds of the mode, or null to keep them.
 * @param duration Time after which the flight stops turning, or zero for no limit.
 */
void set_flight_homing(Battle3C9A30Object* self, s32 mode, Battle3C9A30Object2* settings, float duration)
{
    self->unk60 = mode;

    if (settings != 0)
    {
        self->unk50 = settings->unk00;
    }

    self->unk78 = duration;

    if (!(duration <= 0.0f))
    {
        self->unk93 = 1;
    }
}

class Battle3C9A70Object
{
public:
    FieldVec4A unk00;
    u8 unk10[0x30];
    FieldVec4A unk40;
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    float unk7c;
    float unk80;
    u8 unk84[0xF];
    u8 unk93;
    u8 unk94[0xC];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual float func_slot10(s32 value0, s32 value1, s32 value2);
};

struct Battle3C9A70Object2
{
    FieldVec4A unk00;
};

struct Battle3C9A70Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Turn a flight by its homing mode and move it on for this frame, with its acceleration.
 *
 * Mode 1 turns sideways and up at two speeds, mode 2 turns at one speed that can change, mode 3 turns by a
 * random angle now and then. Other modes are left to the flight's own function.
 *
 * @param self Flight state.
 * @param position Position, updated.
 * @param goal Point it flies to.
 * @param direction Direction, updated.
 */
void move_flight(Battle3C9A70Object* self, Battle3C9A70Object2* position, void* goal, Battle3C9A70Object3* direction)
{
    FieldVec4A turn_settings;
    FieldVec4A homing_settings;
    FieldVec4A scatter_settings;
    FieldVec4A speed;
    FieldVec4A new_direction;
    self->unk40 = position->unk00;

    if (self->unk93 != 0)
    {
        float homing_time = self->unk7c + D_1B6688;
        self->unk7c = homing_time;

        if (!(homing_time < self->unk78))
        {
            self->unk93 = 0;
        }

        switch (self->unk60)
        {
        case 1:
            turn_settings = self->unk50;
            float turn = turn_settings.x * D_1B6688;
            float lift = turn_settings.y * D_1B6688;
            new_direction = direction->unk00;
            turn_yaw_toward(position, goal, &new_direction, turn);
            new_direction.y = turn_pitch_toward(position, goal, direction, lift);
            func_004CF5E0(&new_direction);
            direction->unk00 = new_direction;
            turn_settings.x += turn_settings.z * D_1B6688;

            if (!(turn_settings.z < 0.0f))
            {
                float yaw_speed = turn_settings.x;
                turn_settings.x = ee_min(yaw_speed, turn_settings.w);
            }
            else
            {
                float falling_yaw_speed = turn_settings.x;
                turn_settings.x = ee_max(falling_yaw_speed, turn_settings.w);
            }

            self->unk50 = turn_settings;
            break;
        case 2:
            homing_settings = self->unk50;
            turn_direction_toward(position, goal, (Battle3ADD30Object*)direction, homing_settings.x * D_1B6688, 0);
            homing_settings.x += homing_settings.y * D_1B6688;

            if (!(homing_settings.y < 0.0f))
            {
                float turn_speed = homing_settings.x;
                homing_settings.x = ee_min(turn_speed, homing_settings.z);
            }
            else
            {
                float falling_turn_speed = homing_settings.x;
                homing_settings.x = ee_max(falling_turn_speed, homing_settings.z);
            }

            self->unk50 = homing_settings;
            break;
        case 3:
            scatter_settings = self->unk50;
            float scatter_time = scatter_settings.w + D_1B6688;
            scatter_settings.w = scatter_time;

            if (!(scatter_time < scatter_settings.z))
            {
                scatter_settings.w = scatter_time - scatter_settings.z;
                turn_direction_toward(position, goal, (Battle3ADD30Object*)direction,
                                      scatter_settings.x + D_1B6688 * ((scatter_settings.y - scatter_settings.x) * battle_random_fraction()), 1);
            }

            self->unk50 = scatter_settings;
            break;
        default:
            self->func_slot10((s32)position, (s32)goal, (s32)direction);
            break;
        }
    }

    speed = self->unk00;
    self->unk80 += speed.x * D_1B6688;
    vu0_move_accelerated_xyz(position, direction, &speed, D_1B6688);

    if (!(speed.y < 0.0f))
    {
        float raised_speed = speed.x;
        speed.x = ee_min(raised_speed, speed.z);
    }
    else
    {
        float lowered_speed = speed.x;
        speed.x = ee_max(lowered_speed, speed.z);
    }

    self->unk00 = speed;
}

struct Battle3C9DF0Object
{
    u8 unk00[0x64];
    s32 unk64;
    s32 unk68;
    u8 unk6c[0x8];
    s32 unk74;
    u8 unk78[0x4];
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    u8 unk88[0x4];
    s32 unk8c;
    s8 unk90;
    s8 unk91;
    u8 unk92[0x2];
    s8 unk94;
    s8 unk95;
    s8 unk96;
    s8 unk97;
    s8 unk98;
    s8 unk99;
    s8 unk9a;
    s8 unk9b;
    u8 unk9c[0x1];
    s8 unk9d;
    u8 unk9e[0x2];
    s32 unka0;
};

/**
 * @brief Set the flight defaults: no homing, no trail and no tail line.
 * @param self Flight to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C9DF0(Battle3C9DF0Object* self)
{
    self->unka0 = (s32)D_15EE20;
    self->unk68 = 0;
    self->unk64 = 0;
    self->unk74 = 0;
    self->unk7c = 0;
    self->unk80 = 0;
    self->unk84 = 0x3D088889;
    self->unk8c = -1;
    self->unk90 = 0xF;
    self->unk91 = 0;
    self->unk94 = 0;
    self->unk95 = 0;
    self->unk96 = 1;
    self->unk97 = 0;
    self->unk98 = 1;
    self->unk99 = 0;
    self->unk9a = 1;
    self->unk9b = 0;
    self->unk9d = 0;
    return self;
}

/**
 * @brief Go on to the next step if the effect has not started yet.
 * @param self Effect.
 */
void func_003C9E60(u8* self)
{
    if (self[0x36C] == 0)
    {
        self[0x36C] = 1;
    }
}

struct Battle3C9E80Object8
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0x3F];
    Battle3C9E80Object5* unk2e4;
    u8 unk2e8[0x5C];
    Battle3C9E80Object4* unk344;
    s32 unk348;
    u8 unk34c[0x20];
    u8 unk36c;
    u8 unk36d[0x2C];
    u8 unk399;
};

struct Battle3C9E80Object4
{
    s32 unk00[1];
};

struct Battle3C9E80Object5
{
    Battle3C9E80Object6* unk00[1];
};

struct Battle3C9E80Object6
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle3C9E80Object7
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Play the sound, hit everything around at frame 12 of the animation, and end with it. */
void BattleClass1702F0::update()
{
    Battle3C9E80Object8* self = (Battle3C9E80Object8*)this;
    u8 ignored_pauses = self->unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, ignored_pauses) || status->phase >= 9)
    {
        return;
    }

    func_003B2750((Battle3B2750Object11*)self);

    switch (self->unk36c)
    {
    case 0:
        s32 sound_index = find_free_sound(self->unk344, self->unk348);

        if (sound_index >= 0)
        {
            s32 sound = resident_sound_play_at(g_sound, 440, self->unk58, 0, 0, 0x7F, 0);

            if (self->unk344 != 0)
            {
                self->unk344->unk00[sound_index] = sound;
            }
        }

        self->unk36c++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 12.0f))
        {
            self->unk36c++;

            if (g_battle->status->phase <= 4)
            {
                FieldVec4A hit_origin = self->unk60;
                test_effect_hit((Battle3B5870Object*)self->unk290, &hit_origin, 3, 4);
            }
        }

        break;
    case 2:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            reset_parts(self->unk2e4, self->unk399);
            self->unk36c++;
        }

        break;
    default:
        if (!has_live_particles((Battle3B5CC0Object7*)self->unk290))
        {
            if (!has_playing_sound(self->unk344, self->unk348))
            {
                ((Battle3C9E80Object7*)self->unk290)->func_slot0C();
            }
        }

        break;
    }
}
