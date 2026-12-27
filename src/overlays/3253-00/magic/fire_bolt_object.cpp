#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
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
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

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

class Battle38C870Object3;
class BattleActor;

class Battle38C870Object2;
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

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
    BattleFireBoltEffect* self = (BattleFireBoltEffect*)this;

    if (self->state <= 3)
    {
        Battle38C870Object2* target2 = (Battle38C870Object2*)self->glow;

        if (target2 != 0)
        {
            target2->func_slot20((s32)&self->position);
        }

        Battle38C870Object3* target3 = self->light;

        if (target3 != 0)
        {
            target3->func_slot20((s32)&self->position);
        }
    }

    u8 value1ac = self->state;
    float scale2 = self->timer;

    switch (value1ac)
    {
    case 1:
        if (!(scale2 < 60.0f))
        {
            self->is_finished = 1;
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

        if ((Battle38C870Object2*)self->glow != 0)
        {
            u8 alpha = (u8)(90.0f * result);
            set_faint_light_color((u8*)(Battle38C870Object2*)self->glow, alpha << 24, 0x81);
        }

        Battle38C870Object3* target12 = self->light;

        if (target12 != 0)
        {
            target12->unk22c = result;
        }

        if (!(result < 1.0f))
        {
            self->state = 2;
            scale2 = 0.0f;
            ((BattleModelObject*)self)->set_model_render_mode((u8)0);
        }

        break;
    case 2:
        void* state3 = &self->position;
        vu0_load_vf1(state3);
        vector2 = self->direction;

        if (scale2 <= 100.0f)
        {
            vector3 = ((BattleActor*)self->target)->position;
            vector3.y = lowered(vector3.y, ((BattleActor*)self->target)->height);
            float scale = to_radians(0.1f * scale2 * g_frame_ticks);
            turn_direction_by_yaw_pitch(state3, &vector3, (FieldVec4A*)&vector2, scale, 1.5f * scale);
            clear_vector((LibVector4*)&vector4);
            lib_direction_angles_xz((LibVector4*)&vector4, (const LibVector4*)&vector2, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&vector4);
            self->direction = vector2;
        }

        vu0_advance_vf1(&vector2, 35.0f, g_frame_ticks);
        vu0_store_grid_frame_vector(&vector5);
        data.unk0c = 1;
        data.unk0d = 1;
        data.unk0e = 1;
        data.unk0f = 1;
        data.unk11 = 4;
        data.unk00 = (s32)&vector5;
        data.unk04 = (s32)&self->hit_position;
        data.unk08 = (s32)&state;

        void* finder = (u8*)&self->pool;

        switch (find_effect_hit((Battle3B5210Object*)finder, &data))
        {
        case 0:
            self->state = 3;

            if (self->attacker == 0)
            {
                debug_report_error(317, g_fire_bolt_object_cpp_name, 0x18A97, 0, 0, 0, 0);
            }

            if (self->attack_kind == -1)
            {
                debug_report_error(318, g_fire_bolt_object_cpp_name, 0x18A98, 0, 0, 0, 0);
            }

            if (self->attack_index == -1)
            {
                debug_report_error(319, g_fire_bolt_object_cpp_name, 0x18A98, 0, 0, 0, 0);
            }

            battle_apply_attack_hit(self->attacker, state, &self->hit_position, self->attack_kind, self->attack_index, &vector5, 0x100, 0, 0);
            break;
        case 1:
        case 2:
            self->state = 3;

            if (((BattleActor*)self->target)->is_enemy == 0)
            {
                count_avoided_fire_bolt(g_battle->status->trophies, &vector5);
            }

            break;
        case 3:
            vector5.y = 10000.0f;
            Battle38C870Object3* target6 = self->light;

            if (target6 != 0)
            {
                target6->unk22c = 0.0f;
            }

            self->state = 1;
            scale2 = 0.0f;

            if (((BattleActor*)self->target)->is_enemy == 0)
            {
                count_avoided_fire_bolt(g_battle->status->trophies, &vector5);
            }

            break;
        }

        self->position = vector5;
        break;
    case 3:
        ((BattleModelObject*)self)->set_model_render_mode((u8)2);
        clear_vector((LibVector4*)&vector6);
        battle_effect_body_set_color((Battle270810Object6*)self, &vector6);
        Battle38C870Object4* target7 = (Battle38C870Object4*)self->model->find_emitter(g_sp_ptcl01_text);

        if (target7 != 0)
        {
            target7->unk3ec = 0;
        }

        Battle38C870Object4* target8 = (Battle38C870Object4*)self->model->find_emitter(g_sp_ptcl02_text);

        if (target8 != 0)
        {
            target8->unk3ec = 0;
        }

        Battle38C870Object4* target9 = (Battle38C870Object4*)self->model->find_emitter(g_sp_ptcl03_text);

        if (target9 != 0)
        {
            target9->unk3ec = 0;
        }

        BattleBurstEffect* target14 = new (371, g_fire_bolt_object_cpp_name) BattleBurstEffect;

        if (target14 != 0)
        {
            clear_vector((LibVector4*)&vector7);
            vector7.w = 1.0f;
            target14->position = vector7;
            bool state2 = 1;

            if (target14->load((void*)self->explosion_data, 0, 0) & 0xFF)
            {
                s32 result3 = g_battle->app->effects->add(target14, 1, 2);

                if (result3 >= 0)
                {
                    target14->pool = 2;
                    target14->slot = result3;
                    target14->set_burst_particle_sizes(4.0f, 2.0f);
                    BattleParticleBurst* target11 = new (387, g_fire_bolt_object_cpp_name) BattleParticleBurst;

                    if (target11 != 0)
                    {
                        target11->unk10 = self->hit_position;
                        target11->unk20 = 8.0f;
                        target11->unk2c = 1.0f;
                        target11->unk28 = 1;
                        target11->unk34 = 1;
                        target11->unk38 = 30.0f;
                        target11->unk3c = 25.0f;
                        target14->add_burst((BattleParticleBurst*)target11);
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

        self->explosion = (void*)((BattleBurstEffect*)target14);

        if (target14 == 0)
        {
            battle_show_debug_text(new (405, g_fire_bolt_object_cpp_name) BattleDebugText, g_fire_bolt_explode_text);
        }

        ((BattleFireBoltEffect*)self)->start_model_effect_sequencer((void*)self->explosion_sequence, 1);
        Battle38C870Object3* target5 = self->light;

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

            BattleLightMapModel* target15 = self->unk238;

            if (target15 != 0)
            {
                target15->brightness_rate = 1.2f;
            }
        }

        Battle38C870Object2* target4 = (Battle38C870Object2*)self->glow;

        if (target4 != 0)
        {
            set_faint_light_color((u8*)target4, 0x800040C0, 0xF1);
        }

        scale2 = 0.0f;
        self->state = 4;
        break;
    case 4:
        ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&vector8);
        vu0_load_vf1_advanced(&vector8, &self->position, 35.0f, g_frame_ticks, 0.05f);
        vu0_store_grid_frame_vector(&vector9);
        self->position = vector9;
        BattleBurstEffect* target = (BattleBurstEffect*)self->explosion;

        if (target != 0 && !(scale2 <= 30.0f))
        {
            target->is_finished = 1;
            self->explosion = 0;
        }

        float result2 = 1.0f - 0.012f * scale2;
        result2 = ee_max_tied(result2, 0.0f);

        if ((Battle38C870Object2*)self->glow != 0)
        {
            u8 alpha = (u8)(90.0f * result2);
            set_faint_light_color((u8*)(Battle38C870Object2*)self->glow, alpha << 24, 0x81);
        }

        Battle38C870Object3* target13 = self->light;

        if (target13 != 0)
        {
            target13->unk22c = result2;
        }

        if (!(scale2 < 100.0f))
        {
            self->state++;
            self->is_finished = 1;
        }

        break;
    default:
        self->is_finished = 1;
        break;
    }

    scale2 += g_frame_ticks;
    self->timer = scale2;
}

struct Battle38D1B0Object4
{
    u8 unk00[0x60];
    u8 unk60[0x1C0];
    BattleDiscModel* unk230;
    LibLight* unk234;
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

    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    ((BattleModelObject*)self)->set_model_render_mode(2);
    FieldVec4A color;
    clear_vector((LibVector4*)&color);
    battle_effect_body_set_color((Battle270810Object6*)self, &color);
    BattleDiscModel* glow = (BattleDiscModel*)operator new(0x960, 110, g_fire_bolt_object_cpp_name);

    if (glow != 0)
    {
        glow = (BattleDiscModel*)func_003A5A30((Battle3AAC80Object2*)glow);
    }

    if (glow != 0)
    {
        glow->set_translation_vector((const LibVector4*)self->unk60);
        glow->radius = 140.0f;
        glow->center_color = 0x40A0;
        glow->edge_color = 0;
        glow->blend_mode = 1;
        glow->segment_count = 0xC;
        bool was_added = false;

        if (glow->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(glow, 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                glow->pool = 2;
                glow->slot = slot;
                self->unk230 = glow;
            }
        }

        if (!was_added)
        {
            glow->destroy();
            glow = 0;
            FlushCache(0);
        }
    }

    if (glow == 0)
    {
        battle_show_debug_text(new (131, g_fire_bolt_object_cpp_name) BattleDebugText, g_fire_bolt_faint_light_text);
    }

    LibLight* light = (LibLight*)new (134, g_fire_bolt_object_cpp_name) LibLight;

    if (light != 0)
    {
        self->unk234 = light;
        light->set_translation_vector((const LibVector4*)self->unk60);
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

    if (light == 0)
    {
        battle_show_debug_text(new (180, g_fire_bolt_object_cpp_name) BattleDebugText, g_fire_bolt_light_text);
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

    Battle38C870Object3* target = light;

    if (target != 0)
    {
        target->func_slot10();
        light = 0;
    }
}
