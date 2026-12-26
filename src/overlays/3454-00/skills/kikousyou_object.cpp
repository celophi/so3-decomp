#include "overlays/3454-00/skills/kikousyou_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/spark_object.h"

/**
 * @brief End the flight of the shot the first time it is asked to fade.
 */
void BattleKikousyouEffect::fade_out_kikousyou()
{
    if (fade_timer == 0.0f)
    {
        state = 1;
        timer = 34.0f;
    }

    fade_timer += g_frame_ticks;
}

class Battle2E3160Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual float func_slot0C();
};

class Battle2E3160Object3
{
public:
    Battle2E3160Object11* unk00;
    u8 unk04[0x8];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(void* params);

    virtual void func_slot10(void* value0);

    virtual void func_slot14();

    virtual s32 func_slot18();
};

class Battle2E3160Object11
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

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();
};

struct Battle2E3160Object4
{
    u8 unk00[0x6A];
    s16 unk6a;
};

struct Battle2E3160Object6
{
    u8 unk00[0x6A];
    s16 unk6a;
};

struct Battle2E3160Params
{
    FieldVec4A unk00;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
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
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

/** @brief Update the shot: move it, test it for hits, then show a burst of sparks and let it fade. */
void BattleKikousyouEffect::update()
{
    BattleKikousyouEffect* self = (BattleKikousyouEffect*)this;
    void* hit_actor;
    Battle2E3160Params params;
    FieldVec4A slow_position;
    FieldVec4A faded_color;
    FieldVec4A position;
    Battle2B8E30Object8 hit_test;

    if (!has_missing_bits(g_battle->status->pause_flags, self->effect_pause_mask))
    {
        func_003B2750((Battle3B2750Object11*)self);

        if (self->is_finished != 0 || g_battle->status->phase >= 7)
        {
            ((Battle2E3160Object2*)&self->pool)->func_slot0C();
        }
        else
        {
            u8 state = self->state;
            float time = self->timer;

            switch (state)
            {
            case 3:
            case 2:
                void* burst_memory = (void*)func_00100AC0(0x10, 0);

                if (burst_memory != 0)
                {
                    burst_memory = (void*)(s32)func_0039C290((FieldArgumentStore12*)burst_memory);
                }

                Battle2E3160Object3* burst = (Battle2E3160Object3*)burst_memory;

                if (burst != 0)
                {
                    burst->func_slot10(&params);
                    BattleState* battle = g_battle;
                    params.unk00 = self->position;
                    params.unk88 = 3;
                    params.unk8c = 20.0f;
                    params.unk90 = 10.0f;
                    params.unk94 = 3;
                    params.unk9c = 15.0f;
                    params.unk80 = get_effect_texture(battle->app->clut_changer);
                    params.unka0 = 20;
                    params.unka8 = 1.4f;
                    params.unk30 = 600.0f;
                    params.unk34 = 600.0f;
                    params.unk38 = 600.0f;
                    params.unk40 = -400.0f;
                    params.unk44 = -400.0f;
                    params.unk48 = -400.0f;
                    params.unkb4 = -200.0f;
                    params.unkb8 = -350.0f;
                    params.unkbc = 2.0f;
                    params.unkc0 = 2.0f;
                    params.unkd0 = 3;
                    params.unkd4 = 1.0f;
                    params.unkdc = 20;
                    params.unke0 = 3;

                    if (burst->func_slot0C(&params) != 0)
                    {
                        burst->unk00->func_slotFC();
                        self->burst = (Battle2E37F0Object*)burst;
                    }
                    else
                    {
                        if (burst != 0)
                        {
                            burst->func_slot08(1);
                        }

                        func_00121FE0(0);
                    }
                }

                if (self->state == 2)
                {
                    self->state = 4;
                }
                else
                {
                    self->state = 5;
                }
            case 4:
                const void* point = &self->position;
                const void* direction = (u8*)&self->direction;
                vu0_move_along_xyz_scale_first(&slow_position, point, direction, 4.4117646f * D_1B6688);
                self->position = slow_position;
            case 5:
                float fade = 1.0f - 0.05f * time;

                if ((Battle2B5C60Object*)self->light != 0)
                {
                    fade = ee_min(fade, 1.0f);
                    ((Battle2B5C60Object*)self->light)->unk22c = self->light_strength * fade;
                }

                const FieldVec4A* color = &self->scale;
                faded_color = *color;
                float alpha = 0.75f * fade;
                alpha = ee_min(faded_color.w, alpha);
                faded_color.w = alpha;
                battle_effect_body_set_color((Battle270810Object6*)self, &faded_color);

                if (!(time < 20.0f))
                {
                    self->light = 0;
                    Battle2E3160Object3* running_burst = (Battle2E3160Object3*)self->burst;

                    if (running_burst == 0 || running_burst->func_slot18() == 0)
                    {
                        Battle2E3160Object3* finished_burst = (Battle2E3160Object3*)self->burst;

                        if (finished_burst != 0)
                        {
                            finished_burst->func_slot08(1);
                        }

                        self->burst = 0;
                        ((Battle2E3160Object2*)&self->pool)->func_slot0C();
                    }
                }

                break;
            case 1:
                if (battle_part_is_finished((BattlePartSet*)&self->part_set))
                {
                    ((Battle2E3160Object2*)&self->pool)->func_slot0C();
                }
            case 0:
                const void* point2 = &self->position;
                const void* direction2 = (u8*)&self->direction;
                vu0_move_along_xyz_scale_first(&position, point2, direction2, 14.705882f * D_1B6688);
                self->position = position;

                if (time < 34.0f)
                {
                    u8 one = 1;
                    hit_test.unk0c = one;
                    hit_test.unk0f = one;
                    hit_test.unk11 = 4;
                    hit_test.unk00 = (s32)&position;
                    hit_test.unk04 = (s32)self->hit_point;
                    hit_test.unk08 = (s32)&hit_actor;
                    hit_test.unk0d = 0;
                    hit_test.unk0e = 0;
                    s32 hit_kind = find_effect_hit((BattleEffectOwner*)&self->pool, &hit_test);

                    if (hit_kind == 0)
                    {
                        battle_apply_attack_hit(self->attacker, hit_actor, self->hit_point, self->attack_kind, self->attack_index, &position,
                                                (s32)(self->power_rate * self->power), 0, 0);
                        Battle2E3160Object4* palm_model = (Battle2E3160Object4*)func_00473940(self->model, (const char*)D_3E0E00);

                        if (palm_model != 0)
                        {
                            palm_model->unk6a = 1;
                        }

                        stop_effect_emitters(&self->pool);
                        self->light = (void*)((Battle2B5C60Object*)func_004737E0((s32)self->model, D_3E06D8));
                        Battle2B5C60Object* light = (Battle2B5C60Object*)self->light;

                        if (light != 0)
                        {
                            self->light_strength = light->unk22c;
                        }

                        self->advances_motion = 0;
                        time = 0.0f;
                        self->state = 2;
                    }
                    else if (hit_kind == 3)
                    {
                        ((Battle2E3160Object2*)&self->pool)->func_slot0C();
                    }
                    else if (self->end_mode == 0 && !(time < self->unk2a0))
                    {
                        Battle2E3160Object6* palm_model2 = (Battle2E3160Object6*)func_00473940(self->model, (const char*)D_3E0E00);

                        if (palm_model2 != 0)
                        {
                            palm_model2->unk6a = 1;
                        }

                        stop_effect_emitters(&self->pool);
                        self->light = (void*)((Battle2B5C60Object*)func_004737E0((s32)self->model, D_3E06D8));
                        Battle2B5C60Object* light2 = (Battle2B5C60Object*)self->light;

                        if (light2 != 0)
                        {
                            self->light_strength = light2->unk22c;
                        }

                        self->advances_motion = 0;
                        time = 0.0f;
                        self->state = 3;
                    }
                }
                else
                {
                    self->state = 1;
                }

                break;
            default:
                self->is_finished = 1;
                ((Battle2E3160Object2*)&self->pool)->func_slot0C();
                break;
            }

            time += D_1B6688;
            self->timer = time;
        }
    }
}

/**
 * @brief Load the shot and work out how long it can fly before it reaches an obstacle.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_kikousyou_effect(BattleKikousyouEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    float distance = cast_battle_ray(&self->position, &self->direction, self->hit_point, 0, 0, 1, 500.0f, 100.0f);

    if (!(distance < 0.0f))
    {
        self->unk2a0 = 0.068f * distance;
        self->end_mode = 0;
    }
    else
    {
        self->unk2a0 = 34.0f;
        self->end_mode = 1;
    }

    return 1;
}
