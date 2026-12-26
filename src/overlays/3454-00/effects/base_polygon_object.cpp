#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/blood_scylla_object.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"

class BattleEffect;
class BattleGeneralAttack;
class LibTransform;

struct BattlePartSet;

struct Battle3B24E0Object;
struct Battle3B24E0Object2;
struct Battle3B24E0Object5;
struct Battle3B2750Object14;
class Battle3B2750Object15;
struct Battle3B2750Object6;
struct Battle3B2750Object7;
struct Battle3B31B0Object;
struct Battle3B34B0Object;
struct Battle3B34B0Object2;
struct Battle3B3710Object10;
struct Battle3B3710Object5;
struct Battle3B3710Object6;
struct Battle3B3710Object7;
struct Battle3B3710Object8;
struct Battle3B3C00Object;
class Battle3B4460Object8;
struct ObjAE810;

extern u8 D_16F520[];
extern u8 D_16F544[];
extern u8 D_16F640[];
extern u8 D_3E4B98[];
extern u8 D_3E4BA8[];
extern u8 D_3E4BB8[];
extern u8 D_3E4BC8[];

/** @brief Update the filter effect and keep it at the node it follows. */
void BattlePolygonFilter::update()
{
    FieldVec4A node_position;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();
        LibTransform* node = this->node;

        if (node != 0)
        {
            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            node_position.x = node->transform.m[0][3];
            node_position.y = node->transform.m[1][3];
            node_position.z = node->transform.m[2][3];
            node_position.w = 1.0f;
            position = node_position;
        }
    }
}

struct Battle3B23C0Object
{
    BattlePolygonFilter* unk00;
    s32 unk04;
    u8 unk08[0xC];
    s16 unk14;
    s16 unk16;
    s32 unk18;
};

/**
 * @brief Let the child effects fade out and release the effect.
 */
void BattleBloodScyllaEffect::release_effect_with_children()
{
    if (is_released == 0)
    {
        Battle3B23C0Object* child = (Battle3B23C0Object*)&unk3e0;

        if (has_child_effects != 0)
        {
            s32 i = 0;

            do
            {
                if (child->unk00 != 0)
                {
                    child->unk04 = 0;
                    bool is_loaded = g_battle->app->effects->is_loaded(child->unk16, child->unk14, child->unk18);

                    if (is_loaded != 0)
                    {
                        BattlePolygonFilter* child_effect = child->unk00;
                        child_effect->is_fading = 1;
                        child_effect->fade_rate = 0.1f;
                        child->unk00->node = 0;
                    }

                    child->unk00 = 0;
                    child->unk16 = -1;
                    child->unk14 = -1;
                    child->unk18 = -1;
                }

                i++;
                child++;
            } while (i < 4);
        }

        if (is_released == 0)
        {
            s32 slot = this->slot;

            if (slot >= 0)
            {
                g_battle->app->effects->remove(pool, slot);
            }
            else
            {
                operator delete(&pool);
                FlushCache(0);
            }

            is_released = 1;
        }
    }
}

struct Battle3B24E0Object6
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x290];
    Battle3B24E0Object* unk2e4;
    Battle3B24E0Object2* unk2e8[4];
    Battle3B24E0Object5* unk2f8[4];
    u8 unk308[88];
    float unk360;
    float unk364;
    u8 unk368[0x31];
    u8 unk399;
    u8 unk39a[0x3];
    s8 unk39d;
    s8 unk39e;
    u8 unk39f[0x1];
    u8 unk3a0;
};

struct Battle3B24E0Object
{
    Battle3B24E0Object2* unk00[1];
};

struct Battle3B24E0Object2
{
    u8 unk00[0x28C];
    s32 unk28c;
    s32 unk290;
    u8 unk294[0x8];
    float unk29c;
    u8 unk2a0[0x1C];
    float unk2bc;
    u8 unk2c0[0x12C];
    s32 unk3ec;
};

class Battle3B24E0Object3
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

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

struct Battle3B24E0Object5
{
    u8 unk00[0x22C];
    float unk22c;
};

/**
 * @brief Fade out the effect and stop its emitters. The effect is finished once nothing is visible.
 * @param self Effect to work on.
 */
void fade_out_effect(Battle3B24E0Object6* self)
{
    stop_each_emitter((LibParticleEmitter**)self->unk2e4, self->unk399);
    self->unk39e = 0;
    float time = self->unk364;

    if (time == 0.0f)
    {
        if (time == 0.0f)
        {
            hide_each_part(self->unk2e4, self->unk399);
        }

        ((BattleModelObject*)self)->set_model_render_mode(2);
        self->unk39e = 1;
    }

    self->unk364 += g_frame_ticks;
    float scale = 1.0f - self->unk360 * self->unk364;

    if (scale <= 0.0f)
    {
        scale = 0.0f;
        self->unk39d = 1;
    }

    void* scene = (void*)self->unk50;
    Battle3B24E0Object3* mesh = (Battle3B24E0Object3*)lib_find_renderable_entry((LibEntryManager*)scene, 0);

    while (mesh != 0)
    {
        FieldVec4A color = mesh->unk570;
        color.w *= scale;
        mesh->unk570 = color;
        mesh->func_slot8C();
        mesh = (Battle3B24E0Object3*)lib_find_next_renderable_entry((LibEntryManager*)scene, mesh);
    }

    if (self->unk3a0 != 0)
    {
        Battle3B24E0Object2** filter = self->unk2e8;
        s32 index = 0;
        s32 alpha = (s32)(128.0f * scale) << 0x18;

        while (index < 4)
        {
            if (*filter != 0)
            {
                (*filter)->unk28c = ((*filter)->unk28c & 0xFFFFFF) | alpha;
                (*filter)->unk290 = ((*filter)->unk290 & 0xFFFFFF) | alpha;
            }

            filter++;
            index++;
        }
    }

    Battle3B24E0Object5** light = self->unk2f8;
    s32 light_index = 0;

    while (light_index < 4)
    {
        if (*light != 0)
        {
            (*light)->unk22c = ee_max(scale * (*light)->unk22c, 0.0f);
        }

        light++;
        light_index++;
    }
}

struct Battle3B2750Object2
{
    BattlePolygonFilter* unk00;
    LibTransform* unk04;
    Battle3B2750Object15* unk08;
    s32 unk0c;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s32 unk18;
};

class Battle3B2750Object15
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

    virtual float func_slot50(void* value0, float value1);
};

struct Battle3B2750Object5
{
    float unk00[1];
};

struct Battle3B2750Object14
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

struct Battle3B2750Object6
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3B2750Object7
{
    u8 unk00[0x40];
    FieldVec4A unk40;
};

void test_effect_hit(BattleEffectOwner* self, void* object, u8 value, u8 value2);

struct Battle3B2750Object3Layout
{
    void* unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    void* unk2a8;
    u8 unk2ac[0xB4];
    s32 unk360;
    u8 unk364[0x3B];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0x7];
    s8 unk3a9;
    u8 unk3aa[0xAE];
    s8 unk458;
    u8 unk459[0x7];
    LibTransform* unk460;
};

struct Battle3B2750Object3LayoutInit : Battle3B2750Object3Layout
{
    Battle3B2750Object3LayoutInit()
    {
    func_003B3430(this);
    }

    ~Battle3B2750Object3LayoutInit();
};

struct Battle3B2750Object3LayoutMade : Battle3B2750Object3LayoutInit
{
    Battle3B2750Object3LayoutMade()
    {
    unk00 = D_16F520;
    unk2a8 = D_16F544;
    }
};

/** @brief Update an effect: advance its animation, create and end its child effects, follow its owner, test hits, and release it when its end is reached. */
void BattleEffect::update()
{
    BattlePolygonFilter* self = (BattlePolygonFilter*)this;
    s32 can_hit;
    Battle3B2750Object2* child;
    s32 child_index;
    BattleEffectManager* effects;
    float child_marker;
    float marker;
    FieldVec4A node_position;
    FieldVec4A owner_position;
    FieldVec4A hit_position;
    FieldVec4A scale_vector;
    u8 phase;

    if (!has_missing_bits(((BattleState*)g_battle)->status->pause_flags, self->effect_pause_mask) &&
        (((BattleEffectBody*)self)->BattleEffectBody::update(), phase = ((BattleState*)g_battle)->status->phase, phase <= 8))
    {
        if (self->is_fading != 0 || phase >= 6)
        {
            self->is_fading = 1;
            self->fade_out();
        }

        child = (Battle3B2750Object2*)&self->unk3e0;

        if (self->has_child_effects != 0)
        {
            for (child_index = 0; child_index < 4; child_index++)
            {
                if (child->unk04 != 0)
                {
                    if (self->is_fading != 0 && child->unk00 != 0)
                    {
                        child->unk04 = 0;
                        bool is_loaded = ((BattleState*)g_battle)->app->effects->is_loaded((s32)child->unk16,
                                                                 (s32)child->unk14, child->unk18);

                        if (is_loaded)
                        {
                            BattlePolygonFilter* ended_child = child->unk00;
                            ended_child->is_fading = 1;
                            ended_child->fade_rate = 0.1f;
                            child->unk00->node = 0;
                        }

                        child->unk00 = 0;
                        child->unk16 = -1;
                        child->unk14 = -1;
                        child->unk18 = -1;
                        child++;
                        continue;
                    }

                    child->unk08->func_slot50(&child_marker, battle_get_part_frame((BattlePartSet*)&self->part_set));

                    if (child->unk00 == 0 && !(child_marker < 0.9f))
                    {
                        BattlePolygonFilter* new_child = (BattlePolygonFilter*)new (0) Battle3B2750Object3LayoutMade;

                        if (new_child != 0)
                        {
                            LibTransform* node = child->unk04;

                            if (node->matrix_ready == 0)
                            {
                                node->update_transform_matrix();
                            }

                            node_position.x = node->transform.m[0][3];
                            node_position.y = node->transform.m[1][3];
                            node_position.z = node->transform.m[2][3];
                            node_position.w = 1.0f;
                            new_child->position = node_position;
                            new_child->node = node;
                            new_child->unk458[0] = 0;
                            new_child->ends_itself = 1;
                            new_child->waits_for_particles = 1;
                            new_child->has_filters = 1;
                            bool has_failed = 1;

                            if (new_child->load((void*)child->unk0c, child->unk10, 0, 0) & 0xFF)
                            {
                                effects = ((BattleState*)g_battle)->app->effects;
                                s32 slot = effects->add(new_child, (s32)1, (s32)2);

                                if (slot >= 0)
                                {
                                    new_child->end_mode = 3;
                                    new_child->end_limit = 0.0f;
                                    has_failed = 0;
                                    new_child->pool = 2;
                                    new_child->slot = slot;
                                    child->unk00 = new_child;
                                    child->unk16 = 2;
                                    child->unk14 = slot;
                                    child->unk18 = effects->get_serial(2, slot);
                                }
                            }

                            if (has_failed)
                            {
                                delete new_child;

                                FlushCache(0);
                            }
                        }
                    }
                    else if (!(child_marker < 1.9f))
                    {
                        child->unk04 = 0;
                        child->unk00 = 0;
                    }
                }

                child++;
            }
        }

        can_hit = self->hit_mode != 0;
        Battle3B2750Object5* timers = (Battle3B2750Object5*)self->hit_timers;

        if (can_hit != 0)
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                float time_left = timers->unk00[i];

                if (!(time_left <= 0.0f))
                {
                    timers->unk00[i] = time_left - g_frame_ticks;
                }
            }
        }

        if (self->hit_emitter_index >= 0)
        {
            test_particle_hits((Battle3B4460Object8*)&self->pool);
        }

        if (self->follows_owner_position != 0)
        {
            self->position = owner_position = ((Battle3B2750Object14*)self->attacker)->unk60;
        }

        if (self->follows_owner_rotation != 0)
        {
            self->rotation = ((Battle3B2750Object14*)self->attacker)->unk90;

            if (self->follows_owner_direction != 0)
            {
                ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&self->direction);
            }
        }

        if (self->shape_follows_node != 0)
        {
            Battle3B2750Object6* shape_node = (Battle3B2750Object6*)self->shape_node;

            if (shape_node != 0)
            {
                Battle3B2750Object7* shape = (Battle3B2750Object7*)self->shape.data;
                float w = shape->unk40.w;
                shape->unk40 = shape_node->unk20;
                shape->unk40.w = w;
            }
        }

        if (self->ends_itself != 0)
        {
            if (can_hit != 0)
            {
                float time = self->timer;

                if (self->hit_start_time <= time && time <= self->hit_end_time)
                {
                    hit_position = self->position;
                    test_effect_hit((BattleEffectOwner*)&self->pool, (void*)&hit_position, 0xF, 4);
                }
            }

            if (self->pool >= 0 && self->slot >= 0)
            {
                if (self->is_finished == 0)
                {
                    switch (self->end_mode)
                    {
                    case 1:
                        if (!(self->timer < 60.0f * self->end_limit))
                        {
                            self->is_finished = 1;

                            if (self->waits_for_particles != 0)
                            {
                                stop_emitters(self->emitters, self->emitter_count);

                                self->advances_motion = 0;
                            }
                        }

                        break;
                    case 0:
                        scale_vector = self->scale;

                        if (scale_vector.w <= self->end_limit)
                        {
                            self->is_finished = 1;

                            if (self->waits_for_particles != 0)
                            {
                                stop_emitters(self->emitters, self->emitter_count);

                                self->advances_motion = 0;
                            }
                        }

                        break;
                    case 3:
                        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
                        {
                            if (self->waits_for_particles != 0)
                            {
                                stop_emitters(self->emitters, self->emitter_count);

                                self->advances_motion = 0;
                            }

                            float end_limit = self->end_limit;

                            if (end_limit <= 0.0f)
                            {
                                self->is_finished = 1;
                            }
                            else if (!(self->timer < 60.0f * end_limit))
                            {
                                self->is_fading = 1;
                                self->fade_rate = 0.023809524f;
                            }
                        }

                        break;
                    case 4:
                        get_motion_marker((BattlePartSet*)&self->part_set, &marker);

                        if (!(marker < self->end_limit))
                        {
                            self->is_finished = 1;
                        }

                        break;
                    default:
                        self->is_finished = 1;
                        break;
                    }
                }

                if (self->is_finished != 0)
                {
                    if (self->stops_emitters_at_end != 0)
                    {
                        stop_emitters(self->emitters, self->emitter_count);
                    }

                    if (self->waits_for_particles == 0 || ((BattleEffectOwner*)(&self->pool))->has_live_particles() == 0 || !(self->fade_timer < 180.0f))
                    {
                        ((BattleEffectOwner*)&self->pool)->release();
                        return;
                    }
                }

                self->timer += g_frame_ticks;
            }
        }
    }
}

/** @brief Destroy the object. */
BattlePolygonFilter::~BattlePolygonFilter()
{
}

struct Battle3B2F80Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[0xC];
};

struct Battle3B2F80Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0x19C];
    u8 unk1f0[500];
    Battle3B2F80Object3 unk3e4[4];
    u8 unk454[0x6];
    s8 unk45a;
};

struct Battle3B2F80Object2
{
    u8 unk00[0x10];
};

/**
 * @brief Set up a child effect that follows one of the effect's control nodes.
 * @param self Effect to work on.
 * @param index Number of the node and of the child.
 * @param model_data Model file of the child.
 * @param animation_data Animation file of the child.
 */
void attach_child_effect(Battle3B2F80Object* self, s32 index, s32 model_data, s32 animation_data)
{
    Battle3B2F80Object2 name;
    sprintf((char*)&name, (const char*)D_3E4B98, index);
    void* node = lib_find_named_entry(self->unk50, (char*)&name);

    if (node != 0)
    {
        self->unk3e4[index].unk00 = (s32)node;
        self->unk3e4[index].unk04 = (s32)lib_animation_find_channel((LibAnimation*)get_motion_animation((BattlePartSet*)self->unk1f0), node, 10, 0);
    }

    self->unk3e4[index].unk08 = model_data;
    self->unk3e4[index].unk0c = animation_data;
    self->unk45a = 1;
}

/**
 * @brief Start a sequence that belongs to the effect.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void BattleGeneralAttack::start_effect_sequencer(void* data, s32 stays_in_place)
{
    BattleSequencer* sequencer;

    if (stays_in_place == 0)
    {
        if (data == 0)
        {
            sequencer = 0;
        }
        else
        {
            sequencer = new (0) BattleSequencer;

            if (sequencer != 0)
            {
                sequencer->set_sequence((BattleSequence*)data);

                if (this != 0)
                {
                    sequencer->transform = (LibTransform*)((s32)sound_emitter);
                    sequencer->owns_transform = 0;
                }
                else
                {
                    sequencer->transform = 0;
                    sequencer->owns_transform = 0;
                }

                if (g_battle->app->sequencers->add(sequencer) == 0)
                {
                    delete sequencer;

                    sequencer = 0;
                    FlushCache(0);
                }
            }
        }

        this->sequencer = sequencer;
        return;
    }

    LibTransform* transform = new (0) LibTransform;

    if (transform != 0)
    {
        transform->set_translation_vector((const LibVector4*)&position);
        this->sequencer = start_transform_sequencer(transform, data, 1);
    }
}

class Battle3B31B0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    LibScene* unk50;
    u8 unk54[0x3C];
    u8 unk90[91];
    s8 unkeb;
    u8 unkec[0x1C4];
    u8 unk2b0[32];
    u8 unk2d0[16];
    s32 unk2e0;
    Battle3B31B0Object* unk2e4;
    s32 unk2e8[4];
    s32 unk2f8[40];
    u8 unk398[0x1];
    u8 unk399;
    u8 unk39a[0x6];
    u8 unk3a0;
    u8 unk3a1[0x1];
    u8 unk3a2;
    u8 unk3a3;
    s8 unk3a4;
    u8 unk3a5[0xB3];
    u8 unk458;
    u8 unk459;
};

struct Battle3B31B0Object
{
    s32 unk00[1];
};

struct Battle3B31B0Object3
{
    u8 unk00[0x10];
};

struct Battle3B31B0Object4
{
    u8 unk00[0x10];
};

struct Battle3B31B0Object5
{
    u8 unk00[0x10];
};

u8 create_battle_model(BattleStage* self, void* object, void* object2, LibLightList* object3, void* object4, LibRenderer* object5, u8 value,
                       s32 value2, u8 value3);

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 load_effect(Battle3B31B0Object2* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    Battle3B31B0Object3 emitter_name;
    Battle3B31B0Object4 filter_name;
    Battle3B31B0Object5 light_name;
    self->unk2e0 = shape_data;
    self->unk3a4 = owns_shape_data;
    load_model_data((BattleStage*)self, model_data, 1);

    if (create_battle_model((BattleStage*)self, g_battle->app->display, g_update_list, g_light_list, g_display_manager,
                            (LibRenderer*)g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (shape_data != 0)
    {
        bind_shape_resource((FieldShapeResource*)self->unk2d0, (void*)((shape_data + 0x7F) & ~0x7F));
        bind_shape_transforms((FieldShapeResource*)self->unk2d0, self->unk50);

        if (self->unk459 != 0)
        {
            func_002AE810((ObjAE810*)self, self->unk2d0);
        }
    }

    if (animation_data != 0)
    {
        if (((BattleEffectBody*)self)->allocate_motions(1) == 0)
        {
            return 0;
        }

        if (((BattleGeneralAttack*)self)->load_motion(animation_data, 0, 0, 1) == 0)
        {
            return 0;
        }

        self->unkeb = 1;
        self->func_slot20(0, 0.0f, self->unk458, 0);
    }

    ((BattleEffectBody*)self)->set_model_fog(self->unk3a3);
    u8 emitter_count = self->unk399;
    self->unk2e4 = (Battle3B31B0Object*)operator new[](emitter_count * 4, 0);

    if (self->unk2e4 == 0)
    {
        return 0;
    }

    for (s32 emitter_index = 0; emitter_index < (emitter_count & 0xFF); emitter_index++)
    {
        sprintf((char*)&emitter_name, (const char*)D_3E4BA8, emitter_index);
        self->unk2e4->unk00[emitter_index] = (s32)(self->unk50)->func_00473040((char*)&emitter_name);
    }

    if (self->unk3a0 != 0)
    {
        for (s32 filter_index = 0; filter_index < 4; filter_index++)
        {
            sprintf((char*)&filter_name, (const char*)D_3E4BB8, filter_index);
            self->unk2e8[filter_index] = (s32)lib_find_named_entry(self->unk50, (char*)&filter_name);
        }
    }

    for (s32 light_index = 0; light_index < 4; light_index++)
    {
        sprintf((char*)&light_name, (const char*)D_3E4BC8, light_index);
        self->unk2f8[light_index] = (s32)self->unk50->lib_find_light_entry((const char*)&light_name);
    }

    if (self->unk3a2 != 0)
    {
        ((FieldVec4B*)self->unk90)->lib_quaternion_inverse_z_direction((FieldVec4A*)self->unk2b0);
    }

    return 1;
}

struct BattleEffectSlot
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x14];
};

/** @brief Create an effect with the default settings and no model. */
BattleEffect::BattleEffect()
{
    unk458[0] = 1;
    unk458[1] = 1;
    has_child_effects = 0;

    for (s32 i = 0; i < 4; i++)
    {
        ((BattleEffectSlot*)&unk3e0)[i].unk00 = 0;
        ((BattleEffectSlot*)&unk3e0)[i].unk04 = 0;
    }
}

struct Battle3B34B0Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xD0];
    Battle3B34B0Object* unk124;
    Battle3B34B0Object2* unk128[4];
    Battle3B34B0Object* unk138[4];
    u8 unk148[88];
    float unk1a0;
    float unk1a4;
    u8 unk1a8[0x31];
    u8 unk1d9;
    u8 unk1da[0x3];
    s8 unk1dd;
    s8 unk1de;
    u8 unk1df[0x1];
    u8 unk1e0;
};

struct Battle3B34B0Object
{
    Battle3B34B0Object2* unk00[1];
    u8 unk04[0x228];
    float unk22c;
};

struct Battle3B34B0Object2
{
    u8 unk00[0x28C];
    s32 unk28c;
    u8 unk290[0xC];
    float unk29c;
    u8 unk2a0[0x1C];
    float unk2bc;
    u8 unk2c0[0x12C];
    s32 unk3ec;
};

class Battle3B34B0Object4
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

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/**
 * @brief Scale the alpha of the meshes, filters and lights of a model effect down over time and mark it as finished at zero.
 * @param self Model effect to fade.
 */
void fade_out_model_effect(Battle3B34B0Object3* self)
{
    stop_each_emitter((LibParticleEmitter**)self->unk124, self->unk1d9);
    self->unk1de = 0;
    float fade_time = self->unk1a4;

    if (fade_time == 0.0f)
    {
        if (fade_time == 0.0f)
        {
            hide_each_part(self->unk124, self->unk1d9);
        }

        ((BattleModelObject*)self)->set_model_render_mode(2);
        self->unk1de = 1;
    }

    self->unk1a4 += g_frame_ticks;
    float alpha_rate = 1.0f - self->unk1a0 * self->unk1a4;

    if (alpha_rate <= 0.0f)
    {
        alpha_rate = 0.0f;
        self->unk1dd = 1;
    }

    void* scene = (void*)self->unk50;
    Battle3B34B0Object4* entry = (Battle3B34B0Object4*)lib_find_renderable_entry((LibEntryManager*)scene, 0);

    while (entry != 0)
    {
        FieldVec4A color = entry->unk570;
        color.w *= alpha_rate;
        entry->unk570 = color;
        entry->func_slot8C();
        entry = (Battle3B34B0Object4*)lib_find_next_renderable_entry((LibEntryManager*)scene, entry);
    }

    if (self->unk1e0 != 0)
    {
        Battle3B34B0Object2** filter = self->unk128;
        s32 i = 0;
        s32 alpha = (s32)(128.0f * alpha_rate) << 0x18;

        while (i < 4)
        {
            if (*filter != 0)
            {
                (*filter)->unk28c = ((*filter)->unk28c & 0xFFFFFF) | alpha;
            }

            filter++;
            i++;
        }
    }

    Battle3B34B0Object** light = self->unk138;
    s32 j = 0;

    while (j < 4)
    {
        if (*light != 0)
        {
            (*light)->unk22c = ee_max(alpha_rate * (*light)->unk22c, 0.0f);
        }

        light++;
        j++;
    }
}

class Battle3B3710Object4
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

    virtual float func_slot54();

    u8 unk04[0x3C];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    float unkdc;
    u8 unke0[0x4];
    u8 unke4;
    u8 unke5[0xB];
    u8 unkf0[32];
    Battle3B3710Object8* unk110;
    u8 unk114[0x10];
    Battle3B3710Object7* unk124;
    u8 unk128[0x20];
    u8 unk148[48];
    Battle3B3710Object10* unk178;
    Battle3B3710Object6* unk17c;
    u8 unk180[0x24];
    float unk1a4;
    float unk1a8;
    u8 unk1ac[0x4];
    s32 unk1b0;
    u8 unk1b4[0x25];
    u8 unk1d9;
    u8 unk1da;
    u8 unk1db[0x2];
    u8 unk1dd;
    u8 unk1de[0x1];
    u8 unk1df;
    u8 unk1e0[0x1];
    u8 unk1e1;
    u8 unk1e2[0x3];
    u8 unk1e5;
    u8 unk1e6;
    u8 unk1e7;
    u8 unk1e8;
    u8 unk1e9;
    u8 unk1ea;
};

struct Battle3B3710Object2
{
    float unk00[1];
};

struct Battle3B3710Object10
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

struct Battle3B3710Object8
{
    u8 unk00[0x40];
    FieldVec4A unk40;
};

struct Battle3B3710Object6
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

struct Battle3B3710Object7
{
    Battle3B3710Object5* unk00[1];
};

struct Battle3B3710Object5
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

/** @brief Update a model effect: follow its owner, test hits, and release it when its end is reached. */
void BattleModelEffect::update()
{
    Battle3B3710Object4* self = (Battle3B3710Object4*)this;
    float time_left;
    s32 can_hit;
    Battle3B3710Object6* shape_node;
    u8 phase;
    Battle3B3710Object8* shape;
    Battle3B3710Object2* timers;
    s32 i;
    FieldVec4A owner_position;
    FieldVec4A hit_position;
    FieldVec4A scale_vector;

    if (!has_missing_bits(((BattleState*)g_battle)->status->pause_flags, self->unke4) &&
        (((BattleModelObject*)((BattleModelObject*)self))->BattleModelObject::update(), phase = ((BattleState*)g_battle)->status->phase, phase <= 8))
    {
        if (self->unk1e9 != 0 || phase >= 6)
        {
            self->unk1e9 = 1;
            self->func_slot54();
        }

        can_hit = self->unk1da != 0;
        timers = (Battle3B3710Object2*)self->unk148;

        if (can_hit != 0)
        {
            for (i = 0; i < 0xB; i++)
            {
                time_left = timers->unk00[i];

                if (!(time_left <= 0.0f))
                {
                    timers->unk00[i] = time_left - g_frame_ticks;
                }
            }
        }

        if (self->unk1e5 != 0)
        {
            self->unk60 = owner_position = self->unk178->unk60;
        }

        if (self->unk1e6 != 0)
        {
            self->unk90 = self->unk178->unk90;

            if (self->unk1e7 != 0)
            {
                ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction((FieldVec4A*)self->unkf0);
            }
        }

        if (self->unk1ea != 0)
        {
            shape_node = self->unk17c;

            if (shape_node != 0)
            {
                shape = self->unk110;
                float shape_radius = shape->unk40.w;
                shape->unk40 = shape_node->unk20;
                shape->unk40.w = shape_radius;
            }
        }

        if (self->unk1b0 >= 0)
        {
            test_particle_hits((Battle3B4460Object8*)&self->unkd0);
        }

        if (self->unk1df != 0)
        {
            if (can_hit != 0)
            {
                hit_position = self->unk60;
                test_effect_hit((BattleEffectOwner*)&self->unkd0, &hit_position, 0xF, 4);
            }

            if (self->unkd0 >= 0 && self->unkd4 >= 0)
            {
                if (self->unk1dd == 0)
                {
                    switch (self->unkd8)
                    {
                    case 1:
                        if (!(self->unk1a8 < 60.0f * self->unkdc))
                        {
                            self->unk1dd = 1;

                            if (self->unk1e1 != 0)
                            {
                                stop_emitters((LibParticleEmitter**)self->unk124, self->unk1d9);
                            }
                        }

                        break;
                    case 0:
                        scale_vector = self->unk40;

                        if (scale_vector.w <= self->unkdc)
                        {
                            self->unk1dd = 1;

                            if (self->unk1e1 != 0)
                            {
                                stop_emitters((LibParticleEmitter**)self->unk124, self->unk1d9);
                            }
                        }

                        break;
                    default:
                        self->unk1dd = 1;
                        break;
                    }
                }

                if (self->unk1dd != 0)
                {
                    if (self->unk1e8 != 0)
                    {
                        stop_emitters((LibParticleEmitter**)self->unk124, self->unk1d9);
                    }

                    if (self->unk1e1 == 0 || ((BattleEffectOwner*)(&self->unkd0))->has_live_particles() == 0 || !(self->unk1a4 < 180.0f))
                    {
                        ((BattleEffectOwner*)&self->unkd0)->release();
                        return;
                    }
                }

                self->unk1a8 += g_frame_ticks;
            }
        }
    }
}

/**
 * @brief Start a sequence that belongs to the effect.
 * @param data Sequence data.
 * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
 */
void BattleFireBoltEffect::start_model_effect_sequencer(void* data, s32 stays_in_place)
{
    BattleSequencer* sequencer;

    if (stays_in_place == 0)
    {
        if (data == 0)
        {
            sequencer = 0;
        }
        else
        {
            sequencer = new (0) BattleSequencer;

            if (sequencer != 0)
            {
                sequencer->set_sequence((BattleSequence*)data);

                if (this != 0)
                {
                    sequencer->transform = (LibTransform*)((s32)sound_emitter);
                    sequencer->owns_transform = 0;
                }
                else
                {
                    sequencer->transform = 0;
                    sequencer->owns_transform = 0;
                }

                if (g_battle->app->sequencers->add(sequencer) == 0)
                {
                    delete sequencer;

                    sequencer = 0;
                    FlushCache(0);
                }
            }
        }

        this->sequencer = sequencer;
        return;
    }

    LibTransform* transform = new (0) LibTransform;

    if (transform != 0)
    {
        transform->set_translation_vector((const LibVector4*)&position);
        this->sequencer = start_transform_sequencer(transform, data, 1);
    }
}

struct Battle3B3C00Object2
{
    u8 unk00[0x50];
    LibScene* unk50;
    u8 unk54[0x3C];
    u8 unk90[96];
    u8 unkf0[32];
    u8 unk110[16];
    s32 unk120;
    Battle3B3C00Object* unk124;
    s32 unk128[4];
    s32 unk138[40];
    u8 unk1d8[0x1];
    u8 unk1d9;
    u8 unk1da[0x6];
    u8 unk1e0;
    u8 unk1e1[0x1];
    u8 unk1e2;
    u8 unk1e3;
    s8 unk1e4;
};

struct Battle3B3C00Object
{
    s32 unk00[1];
};

struct Battle3B3C00Object3
{
    u8 unk00[0x10];
};

struct Battle3B3C00Object4
{
    u8 unk00[0x10];
};

struct Battle3B3C00Object5
{
    u8 unk00[0x10];
};

/**
 * @brief Create the effect's model and find its emitters, filters and lights by name.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
u8 load_model_effect(Battle3B3C00Object2* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    Battle3B3C00Object3 emitter_name;
    Battle3B3C00Object4 filter_name;
    Battle3B3C00Object5 light_name;
    self->unk120 = shape_data;
    self->unk1e4 = owns_shape_data;
    load_model_data((BattleStage*)self, model_data, 1);

    if (create_battle_model((BattleStage*)self, g_battle->app->display, g_update_list, g_light_list, g_display_manager,
                            (LibRenderer*)g_renderer, 1, 2, 0) == 0)
    {
        return 0;
    }

    if (shape_data != 0)
    {
        bind_shape_resource((FieldShapeResource*)self->unk110, (void*)((shape_data + 0x7F) & ~0x7F));
        bind_shape_transforms((FieldShapeResource*)self->unk110, self->unk50);
    }

    ((BattleEffectBody*)self)->set_model_fog(self->unk1e3);
    u8 emitter_count = self->unk1d9;
    self->unk124 = (Battle3B3C00Object*)operator new[](emitter_count * 4, 0);

    if (self->unk124 == 0)
    {
        return 0;
    }

    for (s32 k = 0; k < (emitter_count & 0xFF); k++)
    {
        sprintf((char*)&emitter_name, (const char*)D_3E4BA8, k);
        self->unk124->unk00[k] = (s32)(self->unk50)->func_00473040((char*)&emitter_name);
    }

    if (self->unk1e0 != 0)
    {
        for (s32 i = 0; i < 4; i++)
        {
            sprintf((char*)&filter_name, (const char*)D_3E4BB8, i);
            self->unk128[i] = (s32)lib_find_named_entry(self->unk50, (char*)&filter_name);
        }
    }

    for (s32 j = 0; j < 4; j++)
    {
        sprintf((char*)&light_name, (const char*)D_3E4BC8, j);
        self->unk138[j] = (s32)self->unk50->lib_find_light_entry((const char*)&light_name);
    }

    if (self->unk1e2 != 0)
    {
        ((FieldVec4B*)self->unk90)->lib_quaternion_inverse_z_direction((FieldVec4A*)self->unkf0);
    }

    return 1;
}
