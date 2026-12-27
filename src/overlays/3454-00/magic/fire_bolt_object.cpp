#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_tail_line.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/faint_light_object.h"
#include "overlays/3454-00/effects/inline_methods.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"

/**
 * @brief Move the time of a flying bolt far enough that it stops following its target.
 */
void BattleFireBoltEffect::fade_out_fire_bolt()
{
    if (state == 2)
    {
        timer = 200.0f;
    }
}

class BattleActor;

class Battle38C870Object2;
class BattleBurstEffect;

struct Battle3CA3C0Object;
extern u8 D_170350[];
extern u8 D_170370[];
extern const char g_sp_ptcl01_text[];
extern const char g_sp_ptcl02_text[];
extern const char g_sp_ptcl03_text[];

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

struct Battle38C870Object5
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle38C870Object6
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

struct Battle38C870Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    u8 unk44[0x8];
    s8 unk4c;
};

static inline float to_radians(const float& degrees)
{
    return 0.017453292f * degrees;
}

static inline float lowered(float height, float size)
{
    return height - 0.75f * size;
}

static inline void lower(FieldVec4A& place, float size)
{
    place.y -= 0.75f * size;
}

static inline float part(const float& size)
{
    return 0.75f * size;
}

static inline float part2(const float& size, float ratio)
{
    return ratio * size;
}

struct Battle38C870Object7Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0xF1];
    s8 unk1dd;
    u8 unk1de[0x42];
    s32 unk220;
};

struct Battle38C870Object7LayoutInit : Battle38C870Object7Layout
{
    Battle38C870Object7LayoutInit()
    {
    construct_battle_model_object(this);
    }

    ~Battle38C870Object7LayoutInit();
};

struct Battle38C870Object7LayoutMade : Battle38C870Object7LayoutInit
{
    Battle38C870Object7LayoutMade()
    {
    func_003B60D0((Battle3B60D0Object2*)&unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    unk00 = (s32)D_170350;
    unke8 = (s32)D_170370;
    unk220 = 0;
    }
};

struct Battle38C870Object8Init2 : Battle38C870Object8
{
    Battle38C870Object8Init2()
    {
    }

    ~Battle38C870Object8Init2();
};

struct Battle38C870Object8Made2 : Battle38C870Object8Init2
{
    Battle38C870Object8Made2()
    {
    unk00 = (s32)D_15BE40;
    unk00 = (s32)D_15BE50;
    unk04 = 0;
    unk08 = 0;
    unk00 = (s32)D_15FA70;
    unk24 = 0;
    unk30 = 0;
    unk40 = 0;
    unk4c = 0;
    }
};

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

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();

    if (this->state <= 3)
    {
        Battle38C870Object2* target2 = (Battle38C870Object2*)glow;

        if (target2 != 0)
        {
            target2->func_slot20((s32)&position);
        }

        LibLight* target3 = light;

        if (target3 != 0)
        {
            target3->set_translation_vector((const LibVector4*)((s32)&position));
        }
    }

    u8 value1ac = this->state;
    float scale2 = timer;

    switch (value1ac)
    {
    case 1:
        if (!(scale2 < 60.0f))
        {
            is_finished = 1;
        }

        break;
    case 0:
        float result = 0.083333336f * scale2;
        result = ee_min_tied(result, 1.0f);
        vector.x = result;
        vector.y = result;
        vector.z = result;
        vector.w = result;
        battle_effect_body_set_color((BattleModelObject*)this, &vector);

        if ((Battle38C870Object2*)glow != 0)
        {
            u8 alpha = (u8)(90.0f * result);
            set_faint_light_color((u8*)(Battle38C870Object2*)glow, alpha << 24, 0x81);
        }

        LibLight* target12 = light;

        if (target12 != 0)
        {
            target12->color.w = result;
        }

        if (!(result < 1.0f))
        {
            this->state = 2;
            scale2 = 0.0f;
            ((BattleModelObject*)this)->set_model_render_mode((u8)0);
        }

        break;
    case 2:
        void* state3 = &position;
        vu0_load_vf1(state3);
        vector2 = direction;

        if (scale2 <= 100.0f)
        {
            vector3 = ((BattleActor*)this->target)->position;
            vector3.y = lowered(vector3.y, ((BattleActor*)this->target)->height);
            float scale = to_radians(0.1f * scale2 * g_frame_ticks);
            turn_direction_by_yaw_pitch(state3, &vector3, (FieldVec4A*)&vector2, scale, 1.5f * scale);
            clear_vector((LibVector4*)&vector4);
            lib_direction_angles_xz((LibVector4*)&vector4, (const LibVector4*)&vector2, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&vector4);
            direction = vector2;
        }

        vu0_advance_vf1(&vector2, 35.0f, g_frame_ticks);
        vu0_store_grid_frame_vector(&vector5);
        data.unk0c = 1;
        data.unk0d = 1;
        data.unk0e = 1;
        data.unk0f = 1;
        data.unk11 = 4;
        data.unk00 = (s32)&vector5;
        data.unk04 = (s32)&hit_position;
        data.unk08 = (s32)&state;

        void* finder = (u8*)&pool;

        switch (find_effect_hit((BattleEffectOwner*)finder, &data))
        {
        case 0:
            this->state = 3;
            battle_apply_attack_hit(attacker, state, &hit_position, attack_kind, attack_index, &vector5, (s32)(power_rate * power), 0, 0);
            break;
        case 1:
        case 2:
            this->state = 3;

            if (battle_get_side((BattleActor*)this->target, attacker) == 0)
            {
                BattleTrophies* valuef0 = g_battle->status->trophies;

                if (valuef0 != 0)
                {
                    count_avoided_fire_bolt(valuef0, &vector5);
                }
            }

            break;
        case 3:
            vector5.y = 10000.0f;
            LibLight* target6 = light;

            if (target6 != 0)
            {
                target6->color.w = 0.0f;
            }

            this->state = 1;
            scale2 = 0.0f;

            if (battle_get_side((BattleActor*)this->target, attacker) == 0)
            {
                BattleTrophies* valuef02 = g_battle->status->trophies;

                if (valuef02 != 0)
                {
                    count_avoided_fire_bolt(valuef02, &vector5);
                }
            }

            break;
        }

        position = vector5;
        break;
    case 3:
        ((BattleModelObject*)this)->set_model_render_mode((u8)2);
        clear_vector((LibVector4*)&vector6);
        battle_effect_body_set_color((BattleModelObject*)this, &vector6);
        Battle38C870Object4* target7 = (Battle38C870Object4*)model->find_emitter(g_sp_ptcl01_text);

        if (target7 != 0)
        {
            target7->unk3ec = 0;
        }

        Battle38C870Object5* target8 = (Battle38C870Object5*)model->find_emitter(g_sp_ptcl02_text);

        if (target8 != 0)
        {
            target8->unk3ec = 0;
        }

        Battle38C870Object6* target9 = (Battle38C870Object6*)model->find_emitter(g_sp_ptcl03_text);

        if (target9 != 0)
        {
            target9->unk3ec = 0;
        }

        BattleBurstEffect* target10 = (BattleBurstEffect*)new (0) Battle38C870Object7LayoutMade;

        BattleBurstEffect* target14 = target10;

        if (target14 != 0)
        {
            clear_vector((LibVector4*)&vector7);
            vector7.w = 1.0f;
            target14->position = vector7;
            bool state2 = 1;

            if (target14->load((void*)explosion_data, 0, 0) & 0xFF)
            {
                s32 result3 = g_battle->app->effects->add(target14, 1, 2);

                if (result3 >= 0)
                {
                    target14->pool = 2;
                    target14->slot = result3;
                    ((BattleBurstEffect*)target14)->set_burst_particle_sizes(4.0f, 2.0f);
                    Battle38C870Object8* target11 = new (0) Battle38C870Object8Made2;

                    if (target11 != 0)
                    {
                        target11->unk10 = hit_position;
                        target11->unk20 = 8.0f;
                        target11->unk2c = 1.0f;
                        target11->unk28 = 1;
                        target11->unk34 = 1;
                        target11->unk38 = 30.0f;
                        target11->unk3c = 25.0f;
                        ((BattleBurstEffect*)target14)->add_burst((Battle3CA3C0Object*)target11);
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

        explosion = (void*)target14;
        ((BattleFireBoltEffect*)this)->start_model_effect_sequencer((void*)explosion_sequence, 1);
        LibLight* target5 = light;

        if (target5 != 0)
        {
            target5->set_range(250.0f);

            BattleLightMapModel* target15 = unk238;

            if (target15 != 0)
            {
                target15->brightness_rate = 1.2f;
            }
        }

        Battle38C870Object2* target4 = (Battle38C870Object2*)glow;

        if (target4 != 0)
        {
            set_faint_light_color((u8*)target4, 0x800040C0, 0xF1);
        }

        scale2 = 0.0f;
        this->state = 4;
        break;
    case 4:
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&vector8);
        vu0_load_vf1_advanced(&vector8, &position, 35.0f, g_frame_ticks, 0.05f);
        vu0_store_grid_frame_vector(&vector9);
        position = vector9;
        BattleBurstEffect* target = (BattleBurstEffect*)explosion;

        if (target != 0 && !(scale2 <= 30.0f))
        {
            target->is_finished = 1;
            explosion = 0;
        }

        float result2 = 1.0f - 0.012f * scale2;
        result2 = ee_max_tied(result2, 0.0f);

        if ((Battle38C870Object2*)glow != 0)
        {
            u8 alpha = (u8)(90.0f * result2);
            set_faint_light_color((u8*)(Battle38C870Object2*)glow, alpha << 24, 0x81);
        }

        LibLight* target13 = light;

        if (target13 != 0)
        {
            target13->color.w = result2;
        }

        if (!(scale2 < 100.0f))
        {
            this->state++;
            is_finished = 1;
        }

        break;
    default:
        is_finished = 1;
        break;
    }

    scale2 += g_frame_ticks;
    timer = scale2;
}

/**
 * @brief Load the bolt and make its glow and its light.
 * @param self Bolt to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the bolt frees the hit shape.
 * @return One if the bolt was loaded, zero otherwise.
 */
s32 load_fire_bolt(BattleFireBoltEffect* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    bool was_added;

    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    ((BattleModelObject*)self)->set_model_render_mode(2);
    FieldVec4A color;
    clear_vector((LibVector4*)&color);
    battle_effect_body_set_color((BattleModelObject*)self, &color);
    BattleDiscModel* glow = (BattleDiscModel*)operator new(0x960, 0);

    if (glow != 0)
    {
        glow = (BattleDiscModel*)func_003AAC80((Battle3AAC80Object2*)glow);
    }

    if (glow != 0)
    {
        glow->set_translation_vector((const LibVector4*)&self->position);
        glow->radius = 140.0f;
        glow->center_color = 0x40A0;
        glow->edge_color = 0;
        glow->blend_mode = 1;
        glow->segment_count = 0xC;
        was_added = 0;

        if (glow->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(glow, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                glow->pool = 2;
                glow->slot = slot;
                self->glow = (void*)glow;
            }
        }

        if (!was_added)
        {
            glow->destroy();
            FlushCache(0);
        }
    }

    LibLight* light = new (0) LibLight;

    if (light != 0)
    {
        self->light = (LibLight*)light;
        light->set_translation_vector((const LibVector4*)&self->position);
        light->kind = 5;
        light->set_falloff(2);

        light->color.x = 0.8f;
        light->color.y = 0.4f;
        light->color.z = 0.0f;
        light->color.w = 0.0f;
        light->set_range(200.0f);

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(500.0f);

        g_light_list->append_node(light, -1);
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

    BattleLightMapModel* target2 = unk238;

    if (target2 != 0)
    {
        target2->light = 0;
        ((Battle38D570Object3*)&(unk238)->pool)->func_slot0C();
        unk238 = 0;
    }

    LibLight* target = light;

    if (target != 0)
    {
        target->destroy();
        light = 0;
    }
}
