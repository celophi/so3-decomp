#include "overlays/3454-00/magic/gremlin_lair_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/effects/tail_line_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle38C150Object9;
class BattleActor;
class BattleEffect;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattlePartSet;

struct Battle270410Object;
struct Battle270480Object4;
struct Battle270F90Object2;
struct Battle2AEAA0Object;
struct Battle389DD0Object11;
struct Battle389DD0Object3;
class Battle389DD0Object4;
struct Battle38A980Object2;
struct Battle38AE30Object12;
struct Battle38AE30Object3;
class Battle38AE30Object4;
struct Battle38BBC0Object2;
struct Battle3AD460Object;
struct Battle3AD460Object2;
struct Battle3B5A00Object;
struct Battle3BCBE0Object2;
struct Battle3BCBE0Object3;
class Battle3BE670Object2;

extern u8 D_3E4100[];
extern u8 D_3E4108[];

s32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Find the joints of the rabbit in its new model.
 * @param self Rabbit to work on.
 */
void find_gremlin_rabbit_joints(BattleEffect* self)
{
    void* model = self->model;

    if (model != 0)
    {
        self->position_joint = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E4100);
        self->body_joint = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E4108);
        self->BattleEffectBody::on_model_created();
    }
}

class Battle389DD0Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x8];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[156];
    Battle389DD0Object4* unk28c;
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x8];
    Battle389DD0Object3* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x21];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC6];
    Battle389DD0Object11* unk464;
    float unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    s32 unk490;
};

class Battle389DD0Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

struct Battle389DD0Object11
{
    u8 unk00;
};

struct Battle389DD0Object3
{
    s32 unk00[1];
};

class Battle389DD0Object4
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

struct Battle389DD0Object7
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
    Battle389DD0Object4* unk50;
    u8 unk54[0x1C];
};

struct Battle389DD0Object7Init : Battle389DD0Object7
{
    Battle389DD0Object7Init()
    {
    }

    ~Battle389DD0Object7Init();
};

struct Battle389DD0Object7Made : Battle389DD0Object7Init
{
    Battle389DD0Object7Made()
    {
    unk44 = (s32)D_16BB00;
    unk2c = 0;
    unk2d = 0;
    unk2e = 0;
    unk34 = 0;
    unk3c = 1.0f;
    unk40 = 1.0f;
    unk30 = 0;
    unk44 = (s32)D_16BAE0;
    }
};

/**
 * @brief Update the rabbit. It drops out of the gate, looks around, runs to its target, jumps at it once, runs on and fades away.
 * @param self Rabbit to work on.
 */
void update_gremlin_rabbit(Battle389DD0Object8* self)
{
    float scale;
    float scale2;
    float scale3;
    float scale4;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    FieldVec4A vector7;
    FieldVec4A vector8;
    FieldVec4A vector9;
    FieldVec4A vector10;
    FieldVec4A vector11;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (self->unk39d != 0)
        {
            ((Battle389DD0Object2*)self->unk290)->func_slot0C();
            self->unk464->unk00--;
            return;
        }

        u8 value36c = self->unk36c;
        float scale11 = self->unk368 + D_1B6688;

        switch (value36c)
        {
        case 0:
            scale11 += D_1B6688;
            float scale8 = 0.016666668f * scale11;
            float value474 = self->unk474;
            vector2 = self->unk2b0;
            vector = self->unk60;
            vector.x += vector2.x * value474;
            vector.y += 100.0f * scale8 * scale8;
            vector.z += vector2.z * value474;
            float value468 = self->unk468;

            if (!(vector.y < value468))
            {
                vector.y = value468;
                self->unk36c = 1;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector, 1, 3.0f);
                s32 result = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                if (result >= 0)
                {
                    s32 result2 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0);
                    Battle389DD0Object3* target2 = self->unk344;

                    if (target2 != 0)
                    {
                        target2->unk00[result] = result2;
                    }
                }
            }

            self->unk60 = vector;
            break;
        case 1:
            Battle389DD0Object4* target8 = self->unk28c;

            if (target8->unk61 == 0)
            {
                target8->func_slot60();
            }

            BattleState* battle = g_battle;
            vector3.x = target8->unk9c;
            vector3.y = target8->unkac;
            vector3.z = target8->unkbc;
            vector3.w = 1.0f;
            battle_sample_ground_height(battle->app->stage_holder->stage, &vector3, (Battle265660Object3*)&scale);
            vector3.y = scale;
            self->unk60 = vector3;

            if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->func_slot20(1, 0.0f, 1, 0);
                set_motion_hold((BattlePartSet*)self->unk1f0, 1);
                self->unk36c = 2;
            }

            break;
        case 2:
            if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
            {
                s32 state2 = battle_random() & 0xFF;

                if (state2 <= 0x54)
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 0.0f);
                }
                else if (state2 <= 0xA9)
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 120.0f);
                }
                else
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 210.0f);
                }

                resume_motion((BattlePartSet*)self->unk1f0);
            }

            if (!(scale11 < self->unk470))
            {
                self->func_slot20(2, 6.0f, 1, 1);
                set_motion_hold((BattlePartSet*)self->unk1f0, 0);
                scale11 = 0.0f;
                self->unk36c = 3;
            }

            break;
        case 3:
            BattleActor* target5 = self->unk334;

            if (battle_actor_is_down(target5) || is_out_of_battle((const BattleObjectB84*)target5) || g_battle->status->phase >= 6)
            {
                self->unk36c = 5;
            }
            else
            {
                vector4 = self->unk60;
                vector5 = self->unk334->position;
                vector6 = self->unk2b0;
                turn_direction_by_yaw_pitch(&vector4, &vector5, (Battle3AE190Object*)&vector6, self->unk48c, 0.0f);
                self->unk2b0 = vector6;
                clear_vector((LibVector4*)&vector7);
                func_004CEE30(&vector7, &vector6, 0.0f);
                func_004CE4C0(self->unk90, &vector7);
                float scale5 = self->unk47c + 0.2f * D_1B6688;
                scale5 = ee_min(scale5, self->unk478);
                self->unk47c = scale5;
                vu0_move_along_xyz(&vector4, &vector4, &vector6, scale5);
                battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector4, (Battle265660Object3*)&scale2);
                vector4.y = scale2;
                self->unk60 = vector4;

                if (!(scale11 < 5.0f))
                {
                    scale11 = 0.0f;
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector4, 2, 3.0f);
                }

                self->unk488 += D_1B6688;
                bool state3 = false;

                if (!(self->unk488 < 300.0f))
                {
                    state3 = 1;
                }
                else
                {
                    vector5.y = vector4.y;

                    BattleActor* goal = self->unk334;
                    float radius = goal->radius;

                    if (vector_distance(&vector4, &vector5) <= 200.0f + radius &&
                        battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->unk334) <= 0.34906584f)
                    {
                        state3 = 1;
                    }
                }

                if (state3)
                {
                    self->unk36c = 4;
                    scale11 = 0.0f;
                    self->unk46c = vector4.y;
                    s32 result3 = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                    if (result3 >= 0)
                    {
                        s32 result4 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0x1964);
                        Battle389DD0Object3* target3 = self->unk344;

                        if (target3 != 0)
                        {
                            target3->unk00[result3] = result4;
                        }
                    }

                    if (g_battle->status->phase < 6)
                    {
                        BattleData_18_c0* target = g_battle->app->tail_lines;

                        if (target != 0)
                        {
                            Battle389DD0Object7* target7 = new (0) Battle389DD0Object7Made;

                            if (target7 != 0)
                            {
                                target7->unk50 = self->unk28c;
                                target7->unk00 = 64.0f;
                                target7->unk04 = 64.0f;
                                target7->unk08 = 64.0f;
                                target7->unk0c = 96.0f;
                                target7->unk10 = 64.0f;
                                target7->unk14 = 64.0f;
                                target7->unk18 = 64.0f;
                                target7->unk1c = 0;
                                target7->unk20 = 10.0f;
                                target7->unk24 = 3.0f;
                                target7->unk28 = 0x12;
                                self->unk490 = add_tail_line(target->unk00, (Battle3BE670Object2*)target7);
                            }
                        }
                    }
                }
            }

            break;
        case 4:
            vu0_move_along_xyz(&vector8, &self->unk60, &self->unk2b0, 10.0f);
            float scale10 = 0.016666668f * scale11;
            vector8.y = self->unk46c - self->unk480 * scale10 + 490.0f * scale10 * scale10;
            battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector8, (Battle265660Object3*)&scale3);

            if (!(vector8.y < scale3))
            {
                vector8.y = scale3;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector8, 1, 3.0f);
                self->unk36c = 5;
                s32 result5 = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                if (result5 >= 0)
                {
                    s32 result6 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0);
                    Battle389DD0Object3* target4 = self->unk344;

                    if (target4 != 0)
                    {
                        target4->unk00[result5] = result6;
                    }
                }

                s32 value490 = self->unk490;

                if (value490 >= 0)
                {
                    BattleData_18_c0* target9 = g_battle->app->tail_lines;

                    if (target9 != 0)
                    {
                        fade_tail_line((u8*)target9->unk04, value490);
                    }

                    self->unk490 = -1;
                }
            }
            else if (g_battle->status->phase <= 4 && self->unk36d == 0)
            {
                BattleActor* target6 = self->unk334;

                if (!battle_actor_is_down(target6) && !is_out_of_battle((const BattleObjectB84*)target6) && is_actor_in_range(&vector8, target6, 20.0f))
                {
                    vector9 = target6->position;
                    float height = target6->height;

                    if ((!(vector9.y < vector8.y) && vector9.y - height <= 20.0f + vector8.y) || (!(vector8.y <= vector9.y) && vector8.y - 20.0f <= vector9.y))
                    {
                        battle_apply_attack_hit(self->unk338, target6, &vector8, self->unk358, self->unk35c, &vector8, (s32)(self->unk394 * self->unk390), 0,
                                                0);
                        self->unk36d++;
                    }
                }
            }

            self->unk60 = vector8;
            break;
        case 6:
        case 5:
            vu0_move_along_xyz(&vector10, &self->unk60, &self->unk2b0, self->unk478);
            s32 state = battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector10, (Battle265660Object3*)&scale4) & 0xFF;
            vector10.y = scale4;
            self->unk60 = vector10;

            if (state != 0)
            {
                float scale12 = self->unk484 + D_1B6688;

                if (self->unk36e == 0)
                {
                    if (!(scale12 < 45.0f))
                    {
                        set_model_render_mode((Battle270480Object4*)self, 2);
                        scale12 = 0.0f;
                        self->unk36e++;
                    }
                }
                else
                {
                    const FieldVec4A* colour = &self->unk40;
                    vector11 = *colour;
                    float scale7 = 1.0f - 0.022222223f * scale12;
                    scale7 = ee_max(scale7, 0.0f);
                    vector11.w = scale7;
                    battle_effect_body_set_color((Battle270810Object6*)self, &vector11);

                    if (scale7 <= 0.0f)
                    {
                        ((Battle389DD0Object2*)self->unk290)->func_slot0C();
                        self->unk464->unk00--;
                    }
                }

                self->unk484 = scale12;
            }
            else
            {
                ((Battle389DD0Object2*)self->unk290)->func_slot0C();
                self->unk464->unk00--;
            }

            if (!(scale11 < 5.0f))
            {
                scale11 = 0.0f;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector10, 2, 3.0f);
            }

            break;
        }

        self->unk368 = scale11;
    }
}

/** @brief Free the ring of delayed positions of the tail line. */
BattleTailLineSource::~BattleTailLineSource()
{
    s32 value30 = (s32)delayed_positions;

    if (value30 != 0)
    {
        operator delete[]((void*)(value30 - 0x10));
    }

    delayed_positions = 0;
}

class Battle38A980Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[32];
    u8 unk2b0[132];
    Battle38A980Object2* unk334;
    u8 unk338[0x58];
    s32 unk390;
    u8 unk394[0xE];
    u8 unk3a2;
    u8 unk3a3;
    u8 unk3a4[0xBC];
    s32 unk460;
    u8 unk464[0x4];
    u8 unk468[12];
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    u8 unk484[0x8];
    float unk48c;
};

struct Battle38A980Object2
{
    u8 unk00[0x698];
    float unk698;
};

u8 create_battle_model(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, s32 value6, s32 value7, s32 value8);

u8 load_motion(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

/**
 * @brief Load the rabbit with its three animations and give it a random speed. The jump depends on the height of the target.
 * @param rabbit Rabbit to work on.
 * @param model_data Model file.
 * @return One if the rabbit was loaded, zero otherwise.
 */
s32 load_gremlin_rabbit(void* rabbit, void* model_data)
{
    FieldVec4A start_position;
    FieldVec4A position;
    Battle38A980Object* self = (Battle38A980Object*)rabbit;
    load_model_data((Battle270F90Object2*)self, model_data, 1);

    void* world = g_battle->app->display;

    if (create_battle_model(self, world, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    start_position = self->unk60;
    start_position.y += 138.849f;
    self->unk60 = start_position;

    if (allocate_motions((BattleEffectBody*)(Battle2AEAA0Object*)self, 3) == 0)
    {
        return 0;
    }

    void* file_index = (void*)self->unk460;

    if (load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, 10), 0, 0, 1) == 0 ||
        load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, 9), 1, 1, 1) == 0 ||
        load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, 0xB), 2, 2, 1) == 0)
    {
        return 0;
    }

    self->unkeb = 1;
    self->func_slot20(0, 0.0f, 0, 0);
    set_model_fog((BattleEffectBody*)(Battle270410Object*)self, self->unk3a3);

    if (self->unk3a2 != 0)
    {
        func_004CCBE0(self->unk90, self->unk2b0);
    }

    position = self->unk60;
    battle_sample_ground_height((BattleStage*)(Battle265660Object2*)(g_battle->get_unk18()->stage_holder->stage), &position,
                                (Battle265660Object3*)self->unk468);
    self->unk474 = 6.0f * battle_random_fraction();
    self->unk47c = 5.0f + 5.0f * battle_random_fraction();
    self->unk478 = 5.0f + self->unk47c;

    if (!(self->unk334->unk698 < 180.0f))
    {
        self->unk480 = 600.0f;
    }
    else
    {
        self->unk480 = ee_max(3.3333333f * self->unk334->unk698, 300.0f);
    }

    allocate_sound_slots((Battle3B5AC0Object2*)self->unk290, 2);
    self->unk48c += 0.10471976f * resident_random_fraction();
    self->unk390 = 0x300;
    return 1;
}

struct Battle38ACD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

/** First 0x34 bytes of BattleClass16C5F0: its data ahead of the vtable pointer. */
struct BattleClass16C5F0Data
{
    void* unk460;
    void* unk464;
    float unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    s32 unk490;
};

/** Handle of a tail line that is released with its owner, with vtable D_16C5F0 in main data. */
class BattleClass16C5F0 : public BattleClass16C5F0Data
{
public:
    BattleClass16C5F0()
    {
    unk484 = 0.0f;
    unk488 = 0.0f;
    unk490 = -1;
    unk48c = 0.06981317f;
    }

    virtual ~BattleClass16C5F0()
    {
    if (unk490 >= 0)
    {
        BattleData_18_c0* target = g_battle->app->tail_lines;

        if (target != 0)
        {
            fade_tail_line((u8*)((void*)*(s32*)&target->unk04), unk490);
        }

        unk490 = -1;
    }
    }
};

/** One of the two summoned beasts, with vtable D_16C580 in main data. */
class BattleClass16C580 : public BattleEffect, public BattleClass16C5F0
{
public:
    BattleClass16C580()
    {
    state = 0;
    unk490 = -1;
    }

    virtual ~BattleClass16C580();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    float unk498;
    u8 unk49c;
    u8 unk49d;
};

/** One of the two summoned beasts, with vtable D_16C510 in main data. */
class BattleClass16C510 : public BattleEffect, public BattleClass16C5F0
{
public:
    BattleClass16C510()
    {
    state = 0;
    }

    virtual ~BattleClass16C510();

    virtual void update();

    virtual void on_model_created();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    float unk498;
    u8 unk49c;
    u8 unk49d;
};

/** @brief Release the tail line, then the effect. */
BattleClass16C510::~BattleClass16C510()
{
}

/** @brief Find the joints of the hamster in its new model. */
void BattleClass16C580::on_model_created()
{
    void* model = this->model;

    if (model != 0)
    {
        position_joint = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E4100);
        body_joint = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E4108);
        this->BattleEffectBody::on_model_created();
    }
}

class Battle38AE30Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x8];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[156];
    Battle38AE30Object4* unk28c;
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    void* unk338;
    u8 unk33c[0x8];
    Battle38AE30Object3* unk344;
    u8 unk348[0x10];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x8];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x21];
    s32 unk390;
    float unk394;
    u8 unk398[0x5];
    u8 unk39d;
    u8 unk39e[0xC6];
    Battle38AE30Object12* unk464;
    float unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    s32 unk490;
    u8 unk494[0x4];
    float unk498;
    u8 unk49c;
    u8 unk49d;
};

class Battle38AE30Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

struct Battle38AE30Object12
{
    u8 unk00;
};

struct Battle38AE30Object3
{
    s32 unk00[1];
};

class Battle38AE30Object4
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

struct Battle38AE30Object9
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle38AE30Object7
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
    Battle38AE30Object4* unk50;
    u8 unk54[0x1C];
};

struct Battle38AE30Object7Init : Battle38AE30Object7
{
    Battle38AE30Object7Init()
    {
    }

    ~Battle38AE30Object7Init();
};

struct Battle38AE30Object7Made : Battle38AE30Object7Init
{
    Battle38AE30Object7Made()
    {
    unk44 = (s32)D_16BB00;
    unk2c = 0;
    unk2d = 0;
    unk2e = 0;
    unk34 = 0;
    unk3c = 1.0f;
    unk40 = 1.0f;
    unk30 = 0;
    unk44 = (s32)D_16BAE0;
    }
};

/**
 * @brief Update the hamster. It drops out of the gate, looks around, runs to its target, some of them weaving, jumps at it, runs on and fades away.
 */
void BattleClass16C580::update()
{
    Battle38AE30Object8* self = (Battle38AE30Object8*)this;
    float scale;
    float scale2;
    float scale3;
    float scale4;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    FieldVec4A vector6;
    FieldVec4A vector7;
    Battle38AE30Object9 data;
    FieldVec4A vector8;
    FieldVec4A vector9;
    FieldVec4A vector10;
    FieldVec4A vector11;
    FieldVec4A vector12;
    FieldVec4A vector13;

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (self->unk39d != 0)
        {
            ((Battle38AE30Object2*)self->unk290)->func_slot0C();
            self->unk464->unk00--;
            return;
        }

        u8 value36c = self->unk36c;
        float scale9 = self->unk368 + D_1B6688;

        switch (value36c)
        {
        case 0:
            scale9 += D_1B6688;
            float scale6 = 0.016666668f * scale9;
            float value474 = self->unk474;
            vector2 = self->unk2b0;
            vector = self->unk60;
            vector.x += vector2.x * value474;
            vector.y += 80.0f * scale6 * scale6;
            vector.z += vector2.z * value474;
            float value468 = self->unk468;

            if (!(vector.y < value468))
            {
                vector.y = value468;
                set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 30.0f);
                self->unk36c = 1;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector, 1, 3.0f);
                s32 result3 = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                if (result3 >= 0)
                {
                    s32 result4 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0);
                    Battle38AE30Object3* target2 = self->unk344;

                    if (target2 != 0)
                    {
                        target2->unk00[result3] = result4;
                    }
                }
            }

            self->unk60 = vector;
            break;
        case 1:
            Battle38AE30Object4* target8 = self->unk28c;

            if (target8->unk61 == 0)
            {
                target8->func_slot60();
            }

            BattleState* battle = g_battle;
            vector3.x = target8->unk9c;
            vector3.y = target8->unkac;
            vector3.z = target8->unkbc;
            vector3.w = 1.0f;
            battle_sample_ground_height(battle->app->stage_holder->stage, &vector3, (Battle265660Object3*)&scale);
            vector3.y = scale;
            self->unk60 = vector3;

            if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                if (self->unk36d == 0)
                {
                    self->func_slot20(1, 0.0f, 1, 0);
                    set_motion_hold((BattlePartSet*)self->unk1f0, 1);
                    self->unk36c = 2;
                }
                else
                {
                    self->func_slot20(2, 6.0f, 1, 1);
                    self->unk36c = 5;
                }
            }

            break;
        case 2:
            if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
            {
                if ((battle_random() & 0xFF) <= 0xBF)
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 0.0f);
                }
                else
                {
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, 36.0f);
                }

                resume_motion((BattlePartSet*)self->unk1f0);
            }

            if (!(scale9 < self->unk470))
            {
                self->func_slot20(2, 6.0f, 1, 1);
                set_motion_hold((BattlePartSet*)self->unk1f0, 0);
                self->unk36c = 3;
                scale9 = 0.0f;

                if ((battle_random() & 0xFF) <= 0xBF)
                {
                    self->unk49c = 0;
                }
                else
                {
                    self->unk49c = 1;
                    self->unk498 = 6.2831855f * battle_random_fraction();
                }
            }

            break;
        case 3:
            BattleActor* target5 = self->unk334;

            if (battle_actor_is_down(target5) || is_out_of_battle((const BattleObjectB84*)target5) || g_battle->status->phase >= 6)
            {
                self->unk36c = 5;
            }
            else
            {
                vector4 = self->unk60;
                vector5 = self->unk334->position;
                vector6 = self->unk2b0;
                turn_direction_by_yaw_pitch(&vector4, &vector5, (Battle3AE190Object*)&vector6, self->unk48c, 0.0f);
                self->unk2b0 = vector6;

                if (self->unk49c == 1)
                {
                    clear_vector((LibVector4*)&vector7);
                    float result9 = battle_get_angle_between(&vector7, &vector6, 0);
                    result9 += 0.7853982f * func_004CC690(self->unk498);
                    func_004CC2D0(result9, &data);
                    vector6.x = data.unk08;
                    vector6.z = data.unk0c;
                    func_004CF5E0(&vector6);
                    self->unk498 += 0.10471976f * D_1B6688;
                }

                clear_vector((LibVector4*)&vector8);
                func_004CEE30(&vector8, &vector6, 0.0f);
                func_004CE4C0(self->unk90, &vector8);
                float result = ee_min(self->unk47c + 0.2f * D_1B6688, self->unk478);
                self->unk47c = result;
                vu0_move_along_xyz(&vector4, &vector4, &vector6, result);
                battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector4, (Battle265660Object3*)&scale2);
                vector4.y = scale2;
                self->unk60 = vector4;

                if (!(scale9 < 5.0f))
                {
                    scale9 = 0.0f;
                    func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector4, 2, 3.0f);
                }

                self->unk488 += D_1B6688;
                bool state2 = false;

                if (!(self->unk488 < 300.0f))
                {
                    state2 = 1;
                }
                else
                {
                    vector5.y = vector4.y;

                    BattleActor* goal = self->unk334;
                    float radius = goal->radius;

                    if (vector_distance(&vector4, &vector5) <= 150.0f + radius &&
                        battle_get_angle_to((Battle3AD460Object*)self, (Battle3AD460Object2*)self->unk334) <= 0.34906584f)
                    {
                        state2 = 1;
                    }
                }

                if (state2)
                {
                    self->unk36c = 4;
                    scale9 = 0.0f;
                    self->unk46c = vector4.y;
                    s32 result5 = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                    if (result5 >= 0)
                    {
                        s32 result6 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0x1964);
                        Battle38AE30Object3* target3 = self->unk344;

                        if (target3 != 0)
                        {
                            target3->unk00[result5] = result6;
                        }
                    }

                    if (g_battle->status->phase < 6)
                    {
                        BattleData_18_c0* target = g_battle->app->tail_lines;

                        if (target != 0)
                        {
                            Battle38AE30Object7* target7 = new (0) Battle38AE30Object7Made;

                            if (target7 != 0)
                            {
                                target7->unk50 = self->unk28c;
                                target7->unk00 = 128.0f;
                                target7->unk04 = 100.0f;
                                target7->unk08 = 80.0f;
                                target7->unk0c = 96.0f;
                                target7->unk10 = 128.0f;
                                target7->unk14 = 100.0f;
                                target7->unk18 = 80.0f;
                                target7->unk1c = 0;
                                target7->unk20 = 6.0f;
                                target7->unk24 = 2.0f;
                                target7->unk28 = 0x10;
                                self->unk490 = add_tail_line(target->unk00, (Battle3BE670Object2*)target7);
                            }
                        }
                    }
                }
            }

            break;
        case 4:
            vu0_move_along_xyz(&vector9, &self->unk60, &self->unk2b0, 8.0f);
            float scale8 = 0.016666668f * scale9;
            vector9.y = self->unk46c - self->unk480 * scale8 + 490.0f * scale8 * scale8;
            battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector9, (Battle265660Object3*)&scale3);

            if (!(vector9.y < scale3))
            {
                vector9.y = scale3;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector9, 1, 3.0f);
                self->unk36c = 5;
                s32 result7 = find_free_sound_slot((Battle3B5A00Object*)self->unk290);

                if (result7 >= 0)
                {
                    s32 result8 = resident_sound_play_at(g_sound, 0x235, self->unk58, 0, 0, 0x7F, 0);
                    Battle38AE30Object3* target4 = self->unk344;

                    if (target4 != 0)
                    {
                        target4->unk00[result7] = result8;
                    }
                }

                s32 value490 = self->unk490;

                if (value490 >= 0)
                {
                    BattleData_18_c0* target9 = g_battle->app->tail_lines;

                    if (target9 != 0)
                    {
                        fade_tail_line((u8*)target9->unk04, value490);
                    }

                    self->unk490 = -1;
                }
            }
            else if (g_battle->status->phase <= 4 && self->unk36d == 0)
            {
                BattleActor* target6 = self->unk334;

                if (!battle_actor_is_down(target6) && !is_out_of_battle((const BattleObjectB84*)target6) && is_actor_in_range(&vector9, target6, 20.0f))
                {
                    vector10 = target6->position;
                    float height = target6->height;

                    if ((!(vector10.y < vector9.y) && vector10.y - height <= 20.0f + vector9.y) ||
                        (!(vector9.y <= vector10.y) && vector9.y - 20.0f <= vector10.y))
                    {
                        battle_apply_attack_hit(self->unk338, target6, &vector9, self->unk358, self->unk35c, &vector9, (s32)(self->unk394 * self->unk390), 0,
                                                0);
                        self->unk36d++;

                        if (self->unk49d != 0)
                        {
                            self->unk36c = 0;
                            self->func_slot20(0, 0.0f, 0, 0);
                            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                            self->unk468 = scale3;
                            s32 value4902 = self->unk490;

                            if (value4902 >= 0)
                            {
                                BattleData_18_c0* target10 = g_battle->app->tail_lines;

                                if (target10 != 0)
                                {
                                    fade_tail_line((u8*)target10->unk04, value4902);
                                }

                                self->unk490 = -1;
                            }
                        }
                    }
                }
            }

            self->unk60 = vector9;
            break;
        case 5:
            clear_vector((LibVector4*)&vector11);
            func_004CEE30(&vector11, &self->unk2b0, 0.0f);
            func_004CE4C0(self->unk90, &vector11);
            scale9 = 0.0f;
            self->unk36c = 6;
        case 6:
            vu0_move_along_xyz(&vector12, &self->unk60, &self->unk2b0, self->unk478);
            s32 state = battle_sample_ground_height(g_battle->app->stage_holder->stage, &vector12, (Battle265660Object3*)&scale4) & 0xFF;
            vector12.y = scale4;
            self->unk60 = vector12;

            if (state != 0)
            {
                float scale10 = self->unk484 + D_1B6688;

                if (self->unk36e == 0)
                {
                    if (!(scale10 < 45.0f))
                    {
                        set_model_render_mode((Battle270480Object4*)self, 2);
                        scale10 = 0.0f;
                        self->unk36e++;
                    }
                }
                else
                {
                    const FieldVec4A* colour = &self->unk40;
                    vector13 = *colour;
                    float result2 = 1.0f - 0.022222223f * scale10;
                    result2 = ee_max(result2, 0.0f);
                    vector13.w = result2;
                    battle_effect_body_set_color((Battle270810Object6*)self, &vector13);

                    if (result2 <= 0.0f)
                    {
                        ((Battle38AE30Object2*)self->unk290)->func_slot0C();
                        self->unk464->unk00--;
                    }
                }

                self->unk484 = scale10;
            }
            else
            {
                ((Battle38AE30Object2*)self->unk290)->func_slot0C();
                self->unk464->unk00--;
            }

            if (!(scale9 < 5.0f))
            {
                scale9 = 0.0f;
                func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&vector12, 2, 3.0f);
            }

            break;
        }

        self->unk368 = scale9;
    }
}

class Battle38BBC0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[32];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle38BBC0Object2* unk334;
    u8 unk338[0x6A];
    u8 unk3a2;
    u8 unk3a3;
    u8 unk3a4[0xBC];
    s32 unk460;
    u8 unk464[0x4];
    u8 unk468[12];
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    u8 unk484[0x8];
    float unk48c;
    u8 unk490[0xD];
    s8 unk49d;
};

struct Battle38BBC0Object2
{
    u8 unk00[0x698];
    float unk698;
};

/**
 * @brief Load the hamster with its three animations and give it a random speed. A quarter of them bounce off the target and attack again.
 * @param self Hamster to work on.
 * @param model_data Model file.
 * @return One if the hamster was loaded, zero otherwise.
 */
s32 load_gremlin_hamster(Battle38BBC0Object* self, s32 model_data)
{
    FieldVec4A raised_position;
    FieldVec4A start_position;
    FieldVec4A direction;
    FieldVec4A position;
    s32 drop_animation;
    load_model_data((Battle270F90Object2*)self, (void*)model_data, 1);

    void* world = g_battle->app->display;

    if (create_battle_model(self, world, g_update_list, g_light_list, g_display_manager, g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (allocate_motions((BattleEffectBody*)(Battle2AEAA0Object*)self, 3) == 0)
    {
        return 0;
    }

    if ((battle_random() & 0xFF) <= 0xBF)
    {
        self->unk49d = 0;
        drop_animation = 6;
        raised_position = self->unk60;
        raised_position.y += 50.0f;
        self->unk60 = raised_position;
    }
    else
    {
        drop_animation = 5;
        self->unk49d = 1;
        start_position = self->unk60;
        direction = self->unk2b0;
        start_position.x -= 10.765f * direction.x;
        start_position.z -= 10.765f * direction.z;
        self->unk60 = start_position;
    }

    void* file_index = (void*)self->unk460;

    if (load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, drop_animation), 0, 0, 1) == 0 ||
        load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, 4), 1, 1, 1) == 0 ||
        load_motion(self, battle_get_indexed_entry((BattleIndexedData*)file_index, 7), 2, 2, 1) == 0)
    {
        return 0;
    }

    self->unkeb = 1;
    self->func_slot20(0, 0.0f, 0, 0);
    set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
    set_model_fog((BattleEffectBody*)(Battle270410Object*)self, self->unk3a3);

    if (self->unk3a2 != 0)
    {
        func_004CCBE0(self->unk90, &self->unk2b0);
    }

    position = self->unk60;
    battle_sample_ground_height((BattleStage*)(Battle265660Object2*)(g_battle->get_unk18()->stage_holder->stage), &position,
                                (Battle265660Object3*)self->unk468);
    self->unk474 = 6.0f * battle_random_fraction();
    self->unk47c = 5.0f + 5.0f * battle_random_fraction();
    self->unk478 = 5.0f + self->unk47c;

    if (!(self->unk334->unk698 < 100.0f))
    {
        self->unk480 = 320.0f;
    }
    else
    {
        self->unk480 = ee_max(3.2f * self->unk334->unk698, 160.0f);
    }

    allocate_sound_slots((Battle3B5AC0Object2*)self->unk290, 2);
    self->unk48c += 0.10471976f * resident_random_fraction();
    return 1;
}

struct Battle38BFD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

/** @brief Release the tail line, then the effect. */
BattleClass16C580::~BattleClass16C580()
{
}

struct Battle38C0C0Object
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
};

class Battle38C150Object2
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
    u8 unk70[0x20];
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    s32 unk460;
    Battle38C150Object9* unk464;
    u8 unk468[0x8];
    float unk470;
    u8 unk474[0x10];
    s32 unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494;
};

class Battle38C150Object3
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

struct Battle38C150Object9
{
    u8 unk00;
};

struct Battle38C150Object2Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    s32 unk460;
    Battle38C150Object9* unk464;
    u8 unk468[0x8];
    float unk470;
    u8 unk474[0x10];
    s32 unk484;
    s32 unk488;
    s32 unk48c;
    s32 unk490;
    s32 unk494;
};

/**
 * @brief Set the two values that a debris piece hands on.
 * @param target Piece to change.
 * @param first First value.
 * @param second Second value.
 */
static inline void set_piece_values(Battle38C150Object2* target, s32 first, s32 second)
{
    target->unk358 = first;
    target->unk35c = second;
}

/**
 * @brief Let one creature out of the gate in a random direction. The last ones have a small chance to be a rabbit, all others are hamsters.
 * @param self Gate to work on.
 */
void release_gremlin(BattleGremlinLairGate* self)
{
    void* hamster_file_index;
    bool rabbit_failed;
    bool hamster_failed;
    FieldVec4A position;
    FieldVec4A angles;
    FieldVec4A direction;

    if (g_battle->status->phase <= 5)
    {
        position = self->position;
        clear_vector((LibVector4*)&direction);
        direction.w = 1.0f;
        direction.x = 1.0f - 2.0f * battle_random_unit();
        direction.z = 1.0f - 2.0f * battle_random_fraction();
        func_004CF5E0(&direction);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        float run_delay = 215.0f - 5.0f * self->unk36d;
        self->unk36d++;

        if (self->unk36d < self->creature_count || (u8)func_0010CF80() < 0xE0U)
        {
            Battle38C150Object2* hamster = (Battle38C150Object2*)new (0) BattleClass16C580;

            if (hamster != 0)
            {
                hamster->unk334 = (s32)self->target;
                hamster->unk338 = (s32)self->unk338;
                ((Battle38C150Object3*)&hamster->unk290)->func_slot2C();
                set_piece_values(hamster, self->attack_kind, self->attack_index);
                hamster->unk60 = position;
                func_004CE4C0(hamster->unk90, &angles);
                hamster->unk2b0 = direction;
                hamster->unk3a2 = 0;
                hamster->unk470 = run_delay;
                hamster_file_index = (void*)self->file_index;
                hamster->unk460 = (s32)hamster_file_index;
                hamster->unk464 = self->living_count;
                (self->living_count)->unk00++;
                s32 model_index = (u8)func_0010CF80() < 0x80U ? 2 : 3;
                hamster_failed = 1;

                if (hamster->func_slot54(battle_get_indexed_entry((BattleIndexedData*)hamster_file_index, model_index), 0, 0, 0) & 0xFF)
                {
                    s32 hamster_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, hamster, (s32)1, (s32)2);

                    if (hamster_slot >= 0)
                    {
                        hamster_failed = 0;
                        hamster->unk394 = self->power_rate;
                        hamster->unk290 = 2;
                        hamster->unk294 = hamster_slot;
                    }
                }

                if (hamster_failed)
                {
                    hamster->func_slot10();
                    func_00121FE0(0);
                }
            }
        }
        else
        {
            Battle38C150Object2* rabbit = (Battle38C150Object2*)new (0) BattleClass16C510;

            if (rabbit != 0)
            {
                rabbit->unk334 = (s32)self->target;
                rabbit->unk338 = (s32)self->unk338;
                ((Battle38C150Object3*)&rabbit->unk290)->func_slot2C();
                set_piece_values(rabbit, self->attack_kind, self->attack_index);
                rabbit->unk60 = position;
                func_004CE4C0(rabbit->unk90, &angles);
                rabbit_failed = 1;
                rabbit->unk2b0 = direction;
                rabbit->unk3a2 = 0;
                rabbit->unk470 = run_delay;
                void* rabbit_file_index = (void*)self->file_index;
                rabbit->unk460 = (s32)rabbit_file_index;
                rabbit->unk464 = self->living_count;
                (self->living_count)->unk00++;

                if (rabbit->func_slot54(battle_get_indexed_entry((BattleIndexedData*)rabbit_file_index, (s32)8), 0, 0, 0) & 0xFF)
                {
                    s32 rabbit_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, rabbit, (s32)1, (s32)2);

                    if (rabbit_slot >= 0)
                    {
                        rabbit_failed = 0;
                        rabbit->unk394 = self->power_rate;
                        rabbit->unk290 = 2;
                        rabbit->unk294 = rabbit_slot;
                    }
                }

                if (rabbit_failed)
                {
                    rabbit->func_slot10();
                    func_00121FE0(0);
                }
            }
        }
    }
}

struct Battle38C660ObjectBase
{
    u8 unk00[0x18];
};

class Battle38C660Object : public Battle38C660ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Let creatures out one after another while the gate is open and remove the gate with the end of its animation.
 */
void BattleGremlinLairGate::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003B2750((Battle3B2750Object11*)this);

        switch (state)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 10.0f))
            {
                state++;
                return;
            }

            break;
        case 1:
            float delay = timer - g_frame_ticks;

            if (delay <= 0.0f)
            {
                delay = release_interval;
                release_gremlin(this);
            }

            timer = delay;

            if (!(battle_get_part_frame(&part_set) < 50.0f))
            {
                state++;
                return;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set))
            {
                ((Battle38C660Object*)&unk290)->func_slot0C();
                (living_count)->unk00--;
            }

            break;
        }
    }
}

/** @brief Destroy the object. */
BattleGremlinLairGate::~BattleGremlinLairGate()
{
}
