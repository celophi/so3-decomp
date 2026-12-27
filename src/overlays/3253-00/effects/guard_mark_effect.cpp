#include "overlays/3253-00/effects/guard_mark_effect.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/skills/might_discharge_object.h"
#include "overlays/3253-00/system/character_classes_create.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_spark_settings.h"

class Battle3A9DD0Object3;
class Battle3AA370Object2;
class Battle3AA370Object;
class BattleActor;
struct Battle3A9DD0Object13;
struct Battle3AA370Object4;
struct BattleIndexedData;
struct BattleIndexedDataBlock;
struct BattleVector4View;
struct RecordF5C;

union BattleQuaternionView;
extern u8 D_168BB0[];

struct Battle3A9DD0Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    FieldVec4A unk40;
    BattleMultiWaveModel* unk50;
    Battle3A9DD0Object3* unk54;
    LibLight* unk58;
};

struct Battle3A9DD0Object8
{
    u8 unk00[0x4];
    Battle3A9DD0Object13* unk04;
};

struct Battle3A9DD0Object13
{
    u8 unk00[0x1B0];
    s32 unk1b0;
    s32 unk1b4;
    u8 unk1b8[0x4];
    u8 unk1bc;
};

class Battle3A9DD0Object3
{
public:
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];

    virtual void func_slot08(s32 value0);

    virtual s32 func_slot0C(BattleSparkSettings* params);

    virtual void func_slot10(BattleSparkSettings* params);
};

struct Battle3A9DD0Object3Layout
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
    u8* unk0c;
};

struct Battle3A9DD0Object4Layout
{
    s32 unk00;
    u8 unk04[0x21C];
    float unk220;
    float unk224;
    float unk228;
    float unk22c;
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
    u8 unk29c[0x4];
};

struct Battle3A9DD0Object4LayoutInit2 : Battle3A9DD0Object4Layout
{
    Battle3A9DD0Object4LayoutInit2()
    {
        func_002C5FA0(this);
    }

    ~Battle3A9DD0Object4LayoutInit2();
};

struct Battle3A9DD0Object4LayoutMade2 : Battle3A9DD0Object4LayoutInit2
{
    Battle3A9DD0Object4LayoutMade2()
    {
        unk00 = (s32)D_17F4E0;
        fill_vector((BattleVector4View*)&unk220, 1.0f);
        func_001FCD80((RecordF5C*)unk230);
        func_001FCD80((RecordF5C*)unk240);
        func_001FCD80((RecordF5C*)unk250);
        unk260 = 40.0f;
        unk264 = 0;
        unk268 = 480.0f;
        unk274 = 0;
        unk278 = 44.0f;
        unk27c = 1.0f;
        unk288 = 0;
        unk289 = 0;
        unk28a = 0;
        unk28b = 0;
        unk28c = 0;
        unk28d = 0;
        unk28e = 0;
        unk28f = 0;
        unk290 = 0;
        unk291 = 0;
        unk294 = 0;
        unk298 = 7;
        ((LibTransformOwner*)this)->set_type_id(3);
        set_identity_quaternion((BattleQuaternionView*)unk250);
    }
};

/**
 * @brief Set up an empty part list.
 * @param parts The list.
 */
static inline void construct_parts(Battle3A9DD0Object3Layout* parts)
{
    parts->unk0c = D_15EDA0;
    parts->unk00 = 0;
    parts->unk04 = 0;
    parts->unk08 = 0;
    parts->unk0c = D_16E590;
}

/**
 * @brief Create the waves, the sparks and the light of a guard mark.
 * @param object Guard mark that keeps the parts.
 * @return One, or zero when the waves could not be made.
 */
s32 create_guard_mark_parts(Battle3A9DD0Object6* object)
{
    BattleIndexedData file_list;
    Battle3A9DD0Object8 layout;
    Battle3A9DD0Object3* spark_emitter;
    s32 texture;
    Battle3A9DD0Object6* self;
    BattleMultiWaveModel* waves;
    texture = g_battle->app->effect_textures->model->texture;
    // TODO: My guess is that the function got its object in another type; the registers only fit when self is set after the texture.
    self = (Battle3A9DD0Object6*)(s32)object;
    waves = (BattleMultiWaveModel*)operator new(0xA60, 139, g_guard_mark_effect_cpp_name);

    if (waves != 0)
    {
        waves = (BattleMultiWaveModel*)(s32)func_0039B6A0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        waves->segment_count = 0x20;
        bool is_added = false;

        if (waves->allocate_waves(3) != 0)
        {
            waves->set_translation_vector((const LibVector4*)&self->unk30);
            waves->facing = self->unk40;
            waves->blend_mode = 2;
            waves->end_mode = 1;
            waves->end_limit = 0.2f;
            waves->texture = (void*)(g_battle->app->effect_textures->model->texture);
            set_indexed_data(&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
            func_00456D60(&layout, (void*)battle_get_indexed_entry(&file_list, 3));
            Battle3A9DD0Object13* layout_view = layout.unk04;
            waves->uv_start = layout_view->unk1b0;
            waves->uv_end = layout_view->unk1b4;
            waves->unk946 = layout_view->unk1bc;

            if (waves->owner_slot08())
            {
                s32 slot = g_battle->app->effects->add(waves, 0, 2);

                if (slot >= 0)
                {
                    is_added = true;
                    waves->pool = 2;
                    waves->slot = slot;
                    self->unk50 = waves;
                }
            }
        }

        if (!is_added)
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (164, g_guard_mark_effect_cpp_name) BattleDebugText, g_general_ripple_laser_multi_wave_text);
    }

    if (waves == 0)
    {
        return 0;
    }

    if ((spark_emitter = (Battle3A9DD0Object3*)operator new(0x10, 173, g_guard_mark_effect_cpp_name)) != 0)
    {
        construct_parts((Battle3A9DD0Object3Layout*)spark_emitter);
    }

    if (spark_emitter != 0)
    {
        BattleSparkSettings params;
        spark_emitter->func_slot10(&params);
        params.position = self->unk30;
        params.emission_rate = 30.0f;
        params.offscreen_emission_rate = 15.0f;
        params.start_radius = 20.0f;
        params.primitive = 3;
        params.emission_flags = 3;
        params.image_file = texture;
        params.image_index = 1;
        params.velocity_spread = 0.5f;
        FieldVec4A speed;
        clear_vector((LibVector4*)&speed);
        speed.y = -0.5f;
        params.velocity.x = 250.0f;
        params.velocity.y = 250.0f;
        params.velocity.z = 250.0f;
        params.alpha_speed = -80.0f;
        params.alpha_acceleration = -120.0f;
        params.gravity = 0.7f;
        params.color.x = 192.0f;
        params.color.y = 128.0f;
        params.color.z = 48.0f;
        params.color.w = 128.0f;
        params.trail_kind = 3;
        params.trail_step = 1.0f;
        params.trail_length = 3;
        params.width = 0.6f;
        params.height = 0.6f;
        params.spark_count = 40;
        params.position_range = speed;

        if (spark_emitter->func_slot0C(&params) != 0)
        {
            self->unk54 = spark_emitter;
        }
        else
        {
            if (spark_emitter != 0)
            {
                spark_emitter->func_slot08(1);
            }

            spark_emitter = 0;
            FlushCache(0);
        }
    }

    if (spark_emitter == 0)
    {
        battle_show_debug_text(new (211, g_guard_mark_effect_cpp_name) BattleDebugText, g_cguard_mark_effect_spark_text);
    }

    LibLight* light = (LibLight*)new (217, g_guard_mark_effect_cpp_name) Battle3A9DD0Object4LayoutMade2;

    if (light != 0)
    {
        self->unk58 = light;
        light->set_translation_vector((const LibVector4*)((s32)&self->unk30));
        light->kind = 5;
        light->set_falloff(2);

        light->color.x = 1.0f;
        light->color.y = 1.0f;
        light->color.z = 1.0f;
        light->color.w = 1.0f;
        light->set_range(250.0f);

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(600.0f);

        g_light_list->append_node(light, -1);
    }

    return 1;
}

struct Battle3AA370Object3
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3AA370Object4* unk1c;
    s32 unk20;
    u8 unk24[0x30];
    Battle3AA370Object* unk54;
    Battle3AA370Object2* unk58;
};

struct Battle3AA370ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AA370Object : public Battle3AA370ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle3AA370Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3AA370Object4
{
    s32 unk00[1];
};

/**
 * @brief Destroy a guard mark with its sparks, light and sounds.
 * @param self Guard mark to destroy.
 * @param flags Positive to also free the memory.
 * @return The guard mark.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5120(Battle3AA370Object3* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_168BB0;
        Battle3AA370Object* spark_emitter = self->unk54;

        if (spark_emitter != 0)
        {
            if (spark_emitter != 0)
            {
                spark_emitter->func_slot08(1);
            }

            self->unk54 = 0;
            FlushCache(0);
        }

        Battle3AA370Object2* light = self->unk58;

        if (light != 0)
        {
            light->func_slot10();
            self->unk58 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 sound = self->unk1c->unk00[i];

                    if (sound >= 0 && resident_sound_is_active(g_sound, sound) != 0)
                    {
                        resident_sound_stop(g_sound, sound, 0);
                        self->unk1c->unk00[i] = -1;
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

struct Battle3AA510Object2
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
    u8 unk26[0xA];
    u8 unk30[16];
    u8 unk40[16];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s8 unk60;
};

/**
 * @brief Construct a guard mark in front of an actor, on the side where the hit came from.
 * @param self Guard mark to construct.
 * @param target Actor that was attacked.
 * @param hit_point Where the hit landed.
 * @return The guard mark.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_003AA510(Battle3AA510Object2* self, BattleActor* target, s32 hit_point)
{
    FieldVec4A direction;
    FieldVec4A center;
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
    self->unk00 = (s32)D_168BB0;
    float height = target->height;
    float radius = target->radius;
    float half_height = 0.5f * height;
    float distance = ee_max(half_height, radius);
    vu0_load_vf1((void*)hit_point);
    FieldVec4A* target_position = (FieldVec4A*)&target->position;
    center = (*target_position);
    center.y -= half_height;
    vu0_subtract_from_vf1_xyz(&direction, &center);
    lib_normalize_vector3((float*)&direction);
    vu0_load_vf1_direction_and_scale(&direction, 30.0f + distance);
    vu0_store_vf2_moved_along_vf1(self->unk30);
    vu0_store_opposite_vf1(self->unk40);
    self->unk60 = 0;
    self->unk5c = 0.0f;
    self->unk50 = 0;
    self->unk54 = 0;
    self->unk58 = 0;
    return (s32)self;
}
