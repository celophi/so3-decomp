#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/faint_light_object.h"
#include "overlays/3253-00/effects/inline_methods.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"

/**
 * @brief Move the time of a flying bolt far enough that it stops following its target.
 * @param self Bolt to work on.
 */
void fade_out_fire_bolt(BattleFireBoltEffect* self)
{
    if (self->state == 2)
    {
        self->timer = 200.0f;
    }
}

class Battle38C870Object3;
struct Battle38C870Object9;
class BattleActor;

struct Battle270480Object4;
class Battle38C870Object2;
class Battle38C870Object7;
class Battle38D1B0Object2;
struct Battle3CA3C0Object;
struct Battle3CA3C0Object3;

extern u8 D_3E8D38[];
extern u8 D_3E8D48[];
extern u8 D_3E8D58[];

float func_004E7600(void* object0, void* object1);

struct Battle38C870Object10
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[64];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    BattleActor* unk174;
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x17];
    u8 unk1c4[0xD];
    s8 unk1dd;
    u8 unk1de[0x3E];
    FieldVec4A unk220;
    Battle38C870Object2* unk230;
    Battle38C870Object3* unk234;
    Battle38C870Object9* unk238;
    Battle38C870Object7* unk23c;
    s32 unk240;
    void* unk244;
};

class Battle38C870Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

class Battle38C870Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x228];
    float unk22c;
    u8 unk230[0x38];
    float unk268;
    u8 unk26c[0x10];
    float unk27c;
    float unk280;
    u8 unk284[0x7];
    u8 unk28b;
};

struct Battle38C870Object11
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

struct Battle38C870Object4
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

class Battle38C870Object7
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
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xE5];
    s8 unk1dd;
    u8 unk1de[0x3E];
    s32 unk220;
};

struct Battle38C870Object9
{
    u8 unk0[0x820];
    u8 unk820[308];
    s32 unk954;
    u8 unk958[0x24];
    s32 unk97c;
};

/**
 * @brief Convert degrees to radians.
 * @param degrees Angle in degrees.
 * @return Angle in radians.
 */
static inline float to_radians(const float& degrees)
{
    return 0.017453292f * degrees;
}

/**
 * @brief Move a height up by three quarters of a size; up is negative.
 * @param height Height to move.
 * @param size Size of the actor.
 * @return Moved height.
 */
static inline float lowered(float height, float size)
{
    return height - 0.75f * size;
}

/**
 * @brief Take three quarters of a size.
 * @param size Size of the actor.
 * @return Three quarters of the size.
 */
static inline float part(const float& size)
{
    return 0.75f * size;
}

/**
 * @brief Update the bolt. It grows, flies, turns toward its target for the first 100 ticks and explodes on what it meets. Its light fades out after that.
 */
void BattleFireBoltEffect::update()
{
    void* state;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    Battle38C870Object11 data;
    FieldVec4A vector6;
    FieldVec4A vector7;
    FieldVec4A vector8;
    FieldVec4A vector9;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    Battle38C870Object10* self = (Battle38C870Object10*)this;

    if (self->unk1ac <= 3)
    {
        Battle38C870Object2* target2 = self->unk230;

        if (target2 != 0)
        {
            target2->func_slot20((s32)&self->unk60);
        }

        Battle38C870Object3* target3 = self->unk234;

        if (target3 != 0)
        {
            target3->func_slot20((s32)&self->unk60);
        }
    }

    u8 value1ac = self->unk1ac;
    float scale2 = self->unk1a8;

    switch (value1ac)
    {
    case 1:
        if (!(scale2 < 60.0f))
        {
            self->unk1dd = 1;
        }

        break;
    case 0:
        float result = 0.083333336f * scale2;
        result = ee_min_tied(result, 1.0f);
        vector.x = result;
        vector.y = result;
        vector.z = result;
        vector.w = result;
        battle_effect_body_set_color((Battle270810Object6*)self, &vector);

        if (self->unk230 != 0)
        {
            u8 alpha = (u8)(90.0f * result);
            set_faint_light_color((u8*)self->unk230, alpha << 24, 0x81);
        }

        Battle38C870Object3* target12 = self->unk234;

        if (target12 != 0)
        {
            target12->unk22c = result;
        }

        if (!(result < 1.0f))
        {
            self->unk1ac = 2;
            scale2 = 0.0f;
            set_model_render_mode((Battle270480Object4*)self, (u8)0);
        }

        break;
    case 2:
        void* state3 = &self->unk60;
        vu0_load_vf1(state3);
        vector2 = self->unkf0;

        if (scale2 <= 100.0f)
        {
            vector3 = self->unk174->position;
            vector3.y = lowered(vector3.y, self->unk174->height);
            float scale = to_radians(0.1f * scale2 * D_1B66B4);
            turn_direction_by_yaw_pitch(state3, &vector3, (Battle3AE190Object*)&vector2, scale, 1.5f * scale);
            clear_vector((LibVector4*)&vector4);
            func_004E9850(&vector4, &vector2, 0.0f);
            func_004E8EE0(self->unk90, &vector4);
            self->unkf0 = vector2;
        }

        vu0_advance_vf1(&vector2, 35.0f, D_1B66B4);
        vu0_store_grid_frame_vector(&vector5);
        data.unk0c = 1;
        data.unk0d = 1;
        data.unk0e = 1;
        data.unk0f = 1;
        data.unk11 = 4;
        data.unk00 = (s32)&vector5;
        data.unk04 = (s32)&self->unk220;
        data.unk08 = (s32)&state;

        void* finder = self->unkd0;

        switch (find_effect_hit((Battle3B5210Object*)finder, &data))
        {
        case 0:
            self->unk1ac = 3;

            if (self->unk178 == 0)
            {
                func_115C20(317, D_3E8D20, 0x18A97, 0, 0, 0, 0);
            }

            if (self->unk198 == -1)
            {
                func_115C20(318, D_3E8D20, 0x18A98, 0, 0, 0, 0);
            }

            if (self->unk19c == -1)
            {
                func_115C20(319, D_3E8D20, 0x18A98, 0, 0, 0, 0);
            }

            battle_apply_attack_hit(self->unk178, state, &self->unk220, self->unk198, self->unk19c, &vector5, 0x100, 0, 0);
            break;
        case 1:
        case 2:
            self->unk1ac = 3;

            if (self->unk174->is_enemy == 0)
            {
                count_avoided_fire_bolt(g_battle->status->trophies, &vector5);
            }

            break;
        case 3:
            vector5.y = 10000.0f;
            Battle38C870Object3* target6 = self->unk234;

            if (target6 != 0)
            {
                target6->unk22c = 0.0f;
            }

            self->unk1ac = 1;
            scale2 = 0.0f;

            if (self->unk174->is_enemy == 0)
            {
                count_avoided_fire_bolt(g_battle->status->trophies, &vector5);
            }

            break;
        }

        self->unk60 = vector5;
        break;
    case 3:
        set_model_render_mode((Battle270480Object4*)self, (u8)2);
        clear_vector((LibVector4*)&vector6);
        battle_effect_body_set_color((Battle270810Object6*)self, &vector6);
        Battle38C870Object4* target7 = (Battle38C870Object4*)func_00473040(self->unk50, D_3E8D38);

        if (target7 != 0)
        {
            target7->unk3ec = 0;
        }

        Battle38C870Object4* target8 = (Battle38C870Object4*)func_00473040(self->unk50, D_3E8D48);

        if (target8 != 0)
        {
            target8->unk3ec = 0;
        }

        Battle38C870Object4* target9 = (Battle38C870Object4*)func_00473040(self->unk50, D_3E8D58);

        if (target9 != 0)
        {
            target9->unk3ec = 0;
        }

        BattleClass170350* target14 = new (371, D_3E8D20) BattleClass170350;

        if (target14 != 0)
        {
            clear_vector((LibVector4*)&vector7);
            vector7.w = 1.0f;
            target14->position = vector7;
            bool state2 = 1;

            if (target14->load((void*)self->unk240, 0, 0) & 0xFF)
            {
                s32 result3 = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, target14, 1, 2);

                if (result3 >= 0)
                {
                    target14->unk290 = 2;
                    target14->unk294 = result3;
                    set_burst_particle_sizes(target14, 4.0f, 2.0f);
                    BattleClass15FA70* target11 = new (387, D_3E8D20) BattleClass15FA70;

                    if (target11 != 0)
                    {
                        target11->unk10 = self->unk220;
                        target11->unk20 = 8.0f;
                        target11->unk2c = 1.0f;
                        target11->unk28 = 1;
                        target11->unk34 = 1;
                        target11->unk38 = 30.0f;
                        target11->unk3c = 25.0f;
                        add_burst((Battle3CA3C0Object3*)target14, (Battle3CA3C0Object*)target11);
                        state2 = 0;
                    }
                }
            }

            if (state2)
            {
                target14->destroy();
                target14 = 0;
                FlushCache(0);
            }
        }

        self->unk23c = (Battle38C870Object7*)target14;

        if (target14 == 0)
        {
            battle_show_debug_text(new (405, D_3E8D20) BattleDebugText, D_3E8D70);
        }

        start_model_effect_sequencer((BattleFireBoltEffect*)self, self->unk244, 1);
        Battle38C870Object3* target5 = self->unk234;

        if (target5 != 0)
        {
            target5->unk268 = 250.0f;

            switch (target5->unk28b)
            {
            case 0:
            case 1:
                target5->unk280 = target5->unk268 / target5->unk27c;
                break;
            case 2:
                float value268 = target5->unk268;
                float value27c = target5->unk27c;
                target5->unk280 = value268 * value268 / (value27c * value27c);
                break;
            }

            Battle38C870Object9* target15 = self->unk238;

            if (target15 != 0)
            {
                target15->unk97c = 0x3F99999A;
            }
        }

        Battle38C870Object2* target4 = self->unk230;

        if (target4 != 0)
        {
            set_faint_light_color((u8*)target4, 0x800040C0, 0xF1);
        }

        scale2 = 0.0f;
        self->unk1ac = 4;
        break;
    case 4:
        func_004E7600(self->unk90, &vector8);
        vu0_load_vf1_advanced(&vector8, &self->unk60, 35.0f, D_1B66B4, 0.05f);
        vu0_store_grid_frame_vector(&vector9);
        self->unk60 = vector9;
        Battle38C870Object7* target = self->unk23c;

        if (target != 0 && !(scale2 <= 30.0f))
        {
            target->unk1dd = 1;
            self->unk23c = 0;
        }

        float result2 = 1.0f - 0.012f * scale2;
        result2 = ee_max_tied(result2, 0.0f);

        if (self->unk230 != 0)
        {
            u8 alpha = (u8)(90.0f * result2);
            set_faint_light_color((u8*)self->unk230, alpha << 24, 0x81);
        }

        Battle38C870Object3* target13 = self->unk234;

        if (target13 != 0)
        {
            target13->unk22c = result2;
        }

        if (!(scale2 < 100.0f))
        {
            self->unk1ac++;
            self->unk1dd = 1;
        }

        break;
    default:
        self->unk1dd = 1;
        break;
    }

    scale2 += D_1B66B4;
    self->unk1a8 = scale2;
}

class Battle38D1B0Object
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

    virtual s32 func_slot108();

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    u8 unk828[0x110];
    s32 unk938;
    u8 unk93c[0x14];
    float unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

struct Battle38D1B0Object4
{
    u8 unk00[0x60];
    u8 unk60[0x1C0];
    Battle38D1B0Object* unk230;
    Battle38D1B0Object2* unk234;
};

class Battle38D1B0Object2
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
    s32 unk220;
    s32 unk224;
    s32 unk228;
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

/**
 * @brief Load the bolt and make its glow and its light.
 * @param self Bolt to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the bolt frees the hit shape.
 * @return One if the bolt was loaded, zero otherwise.
 */
s32 load_fire_bolt(Battle38D1B0Object4* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    float scale;
    float scale2;
    float scale3;

    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    set_model_render_mode((Battle270480Object4*)self, 2);
    FieldVec4A color;
    clear_vector((LibVector4*)&color);
    battle_effect_body_set_color((Battle270810Object6*)self, &color);
    Battle38D1B0Object* glow = (Battle38D1B0Object*)operator new(0x960, 110, D_3E8D20);

    if (glow != 0)
    {
        glow = (Battle38D1B0Object*)func_003A5A30((Battle3AAC80Object2*)glow);
    }

    if (glow != 0)
    {
        glow->func_slot20(self->unk60);
        glow->unk950 = 140.0f;
        glow->unk954 = 0x40A0;
        glow->unk958 = 0;
        glow->unk938 = 1;
        glow->unk95c = 0xC;
        bool was_added = false;

        if (glow->func_slot108() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, glow, 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                glow->unk820 = 2;
                glow->unk824 = slot;
                self->unk230 = glow;
            }
        }

        if (!was_added)
        {
            glow->func_slot10();
            glow = 0;
            FlushCache(0);
        }
    }

    if (glow == 0)
    {
        battle_show_debug_text(new (131, D_3E8D20) BattleDebugText, D_3E8D90);
    }

    Battle38D1B0Object2* light = (Battle38D1B0Object2*)new (134, D_3E8D20) LibLight;

    if (light != 0)
    {
        self->unk234 = light;
        light->func_slot20(self->unk60);
        light->unk294 = 5;
        light->unk28b = 2;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            scale = light->unk268 / light->unk27c;
            light->unk280 = scale;
            break;
        case 2:
            float value27c = light->unk27c;
            float value268 = light->unk268;
            scale = value268 * value268 / (value27c * value27c);
            light->unk280 = scale;
            break;
        }

        light->unk220 = 0x3F4CCCCD;
        light->unk224 = 0x3ECCCCCD;
        light->unk228 = 0;
        light->unk22c = 0;
        light->unk268 = 200.0f;

        switch (light->unk28b)
        {
        case 0:
        case 1:
            scale2 = light->unk268 / light->unk27c;
            light->unk280 = scale2;
            break;
        case 2:
            float value27c2 = light->unk27c;
            float value2682 = light->unk268;
            scale2 = value2682 * value2682 / (value27c2 * value27c2);
            light->unk280 = scale2;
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
            scale3 = light->unk268 / light->unk27c;
            light->unk280 = scale3;
            break;
        case 2:
            float value27c3 = light->unk27c;
            float value2683 = light->unk268;
            scale3 = value2683 * value2683 / (value27c3 * value27c3);
            light->unk280 = scale3;
            break;
        }

        g_light_list->append_node(light, -1);
    }

    if (light == 0)
    {
        battle_show_debug_text(new (180, D_3E8D20) BattleDebugText, D_3E8DB0);
    }

    return 1;
}

struct Battle38D570ObjectBase
{
    u8 unk00[0x18];
};

class Battle38D570Object : public Battle38D570ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle38D570Object3Base
{
    u8 unk00[0x18];
};

class Battle38D570Object3 : public Battle38D570Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Let go of the glow, the wave and the light of the fire bolt. */
BattleFireBoltEffect::~BattleFireBoltEffect()
{
    s32 value230 = (s32)glow;

    if (value230 != 0)
    {
        ((Battle38D570Object*)(value230 + 0x820))->func_slot0C();
        glow = 0;
    }

    Battle38C870Object9* target2 = unk238;

    if (target2 != 0)
    {
        target2->unk954 = 0;
        ((Battle38D570Object3*)(unk238)->unk820)->func_slot0C();
        unk238 = 0;
    }

    Battle38C870Object3* target = light;

    if (target != 0)
    {
        target->func_slot10();
        light = 0;
    }
}
