#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/shock_wave_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattleIndexedDataBlock;

struct Battle39FAD0Object3;
struct Battle39FAD0Object5;
struct Battle39FF00Object;
struct Battle3A0000Actors;
struct Battle3A05E0Actors;
struct Battle3A05E0Object17;
class Battle3A1B60Object;
struct Battle3A1B60Object3;
class Battle3A1B60Object4;
struct Battle3AA650Object;

extern u8 D_3A1960[];
extern u8 D_3A1970[];

s32 func_00100B00(u32 value0, s32 value1);

class Battle39FAD0Object
{
public:
    virtual void func_slot08(s32 value0);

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
    u8 unk830[0xF4];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
    u8 unk947[0xA9];
    s32 unk9f0;
    s32 unk9f4;
    s32 unk9f8;
    float unk9fc;
    float unka00;
    u8 unka04[0x38];
    Battle39FAD0Object5* unka3c;
    Battle39FAD0Object3* unka40;
    u8 unka44[0x10];
    s8 unka54;
    u8 unka55[0x1];
    s8 unka56;
    s8 unka57;
    u8 unka58[0x1];
    s8 unka59;
};

struct Battle39FAD0Object6
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
    u8 unk98[0x8];
    u8 unka0[16];
    s32 unkb0;
    s16 unkb4;
    s16 unkb6;
    s32 unkb8;
    float unkbc;
};

struct Battle39FAD0Object9
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle39FAD0Object2
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x4];
    u8 unk0c;
};

struct Battle39FAD0Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
    float unk10;
};

struct Battle39FAD0Object3
{
    FieldVec4A unk00;
    s32 unk10;
    s8 unk14;
    s8 unk15;
};

struct Battle39FAD0Object4
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
    u8 unk90[0x4];
    s32 unk94;
};

struct Battle39FAD0Object5
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[0x48];
    float unk90;
    u32 unk94;
};

struct Battle39FAD0Object8
{
    u8 unk00[0x8];
};

/**
 * @brief Create a wave model with one running wave from the settings and add it to the effect manager.
 * @param settings Settings of the wave: two circles, place, texture and end.
 * @param follows_ground Nonzero to lay the wave on the ground.
 * @param hit_settings Attack that the wave carries, or null when it is only for show.
 * @return The wave model, or null when it could not be made.
 */
void* battle_create_multi_wave(Battle39FAD0Object6* settings, s8 follows_ground, Battle39FAD0Object7* hit_settings)
{
    Battle39FAD0Object8 file_list;
    Battle39FAD0Object9 layout;
    Battle39FAD0Object* waves = (Battle39FAD0Object*)operator new(0xA60, 0);

    if (waves != 0)
    {
        waves = (Battle39FAD0Object*)func_003A1AD0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        bool is_added = 0;
        waves->unka54 = settings->unkb0;

        if (allocate_waves((Battle3A16D0Object3*)waves, 1) != 0)
        {
            s16 image_index = settings->unkb4;

            if (settings->unkb4 >= 0)
            {
                s16 texture_setting = settings->unkb6;
                waves->unk924 = (s32)g_battle->app->clut_changer->unk00->unk220;
                set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
                ((LibChunkData*)&layout)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry((BattleIndexedData*)&file_list, 3));
                Battle39FAD0Object2* image_region = (Battle39FAD0Object2*)(layout.unk04 + (s16)image_index * 0x10);
                waves->unk93c = image_region->unk00;
                waves->unk940 = image_region->unk04;

                if ((s16)texture_setting >= 0)
                {
                    waves->unk946 = texture_setting;
                }
                else
                {
                    waves->unk946 = image_region->unk0c;
                }
            }

            waves->func_slot20(settings->unka0);
            float end_limit = settings->unkbc;
            waves->unk828 = settings->unkb8;
            waves->unk82c = end_limit;
            waves->unka57 = follows_ground;

            if (hit_settings != 0)
            {
                waves->unk9f0 = hit_settings->unk00;
                waves->unk9f4 = hit_settings->unk04;
                waves->unk9f8 = hit_settings->unk08;
                waves->unk9fc = hit_settings->unk0c;
                waves->unka00 = hit_settings->unk10;
                waves->unka59 = 1;
            }

            if (waves->func_slot108() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    waves->unk820 = 2;
                    waves->unk824 = slot;
                    Battle39FAD0Object3* wave = waves->unka40;
                    is_added = 1;

                    if (wave != 0)
                    {
                        clear_vector((LibVector4*)&wave->unk00);
                        wave->unk00.w = 1.0f;
                        wave->unk10 = 0;
                        wave->unk14 = 0;
                        wave->unk15 = 1;
                    }

                    Battle39FAD0Object4* ring = (Battle39FAD0Object4*)reset_wave_ring((Battle39FE80Object2*)waves, 0);
                    ring->unk30 = settings->unk30;
                    ring->unk34 = settings->unk34;
                    ring->unk38 = settings->unk38;
                    ring->unk3c = settings->unk3c;
                    ring->unk44 = settings->unk44;
                    ring->unk00 = settings->unk00;
                    ring->unk10 = settings->unk10;
                    ring->unk80 = settings->unk80;
                    ring->unk84 = settings->unk84;
                    ring->unk88 = settings->unk88;
                    ring->unk8c = settings->unk8c;
                    ring->unk94 = settings->unk94;
                    ring->unk50 = settings->unk50;
                    ring->unk60 = settings->unk60;
                    waves->unka40->unk14 = 1;
                    Battle39FAD0Object5* ring_colors = waves->unka3c;
                    ring_colors->unk40 = (float)(ring_colors->unk44 >> 0x18);
                    ring_colors->unk90 = (float)(ring_colors->unk94 >> 0x18);
                    waves->unka56 = 1;
                }
            }
        }

        if (!is_added)
        {
            if (waves != 0)
            {
                waves->func_slot08(1);
            }

            waves = 0;
            FlushCache(0);
        }
    }

    return waves;
}

struct Battle39FE30Object2
{
    u8 unk00[0xA40];
    s32 unka40;
};

struct Battle39FE30Object
{
    FieldVec4A unk00;
    s32 unk10;
    s8 unk14;
    s8 unk15;
};

/**
 * @brief Clear the state of a wave so that it can be filled in.
 * @param self Effect that owns the waves.
 * @param index Wave.
 * @return The wave, or null.
 */
void* reset_wave(Battle39FE30Object2* self, s32 index)
{
    Battle39FE30Object* wave = (Battle39FE30Object*)(self->unka40 + (index << 5));

    if (wave != 0)
    {
        clear_vector((LibVector4*)&wave->unk00);
        wave->unk00.w = 1.0f;
        wave->unk10 = 0;
        wave->unk14 = 0;
        wave->unk15 = 1;
        return wave;
    }

    return 0;
}

struct Battle39FE80Object2
{
    u8 unk00[0xA3C];
    s32 unka3c;
};

struct Battle39FE80Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
};

/**
 * @brief Clear a pair of wave rings so that it can be filled in.
 * @param self Effect that owns the waves.
 * @param index Wave.
 * @return The first ring of the pair, or null.
 */
void* reset_wave_ring(Battle39FE80Object2* self, s32 index)
{
    Battle39FE80Object* ring = (Battle39FE80Object*)(self->unka3c + index * 160);

    if (ring != 0)
    {
        clear_vector((LibVector4*)&ring->unk00);
        clear_vector((LibVector4*)&ring->unk10);
        clear_vector((LibVector4*)&ring->unk20);
        ring->unk30 = 0;
        ring->unk34 = 0;
        ring->unk38 = 0;
        ring->unk3c = 0;
        ring->unk40 = 0;
        ring->unk44 = 0;
        clear_vector((LibVector4*)&ring->unk50);
        clear_vector((LibVector4*)&ring->unk60);
        clear_vector((LibVector4*)&ring->unk70);
        ring->unk80 = 0;
        ring->unk84 = 0;
        ring->unk88 = 0;
        ring->unk8c = 0;
        ring->unk90 = 0;
        ring->unk94 = 0;
        return ring;
    }

    return 0;
}

struct Battle39FF00Object2
{
    u8 unk00[0xA40];
    Battle39FF00Object* unka40;
    u8 unka44[0xC];
    s32 unka50;
};

struct Battle39FF00Object3
{
    u8 unk00;
    u8 unk01[0x1F];
};

struct Battle39FF00Object
{
    u8 unk00[0x14];
    Battle39FF00Object3 unk14[1];
};

/**
 * @brief Find a wave that is not in use.
 * @param self Effect that owns the waves.
 * @return Index of the wave, or minus one if all are running.
 */
s32 find_free_wave(Battle39FF00Object2* self)
{
    Battle39FF00Object* waves = self->unka40;
    s32 wave_count = self->unka50;

    if (0 < wave_count)
    {
        s32 index = 0;

        do
        {
            if (waves->unk14[index].unk00 == 0)
            {
                return index;
            }

            index++;
        } while (index < wave_count);
    }

    return -1;
}

struct Battle39FF50Object3
{
    u8 unk00[0xA3C];
    struct Battle39FF50Object2* unka3c;
    struct Battle39FF50Object* unka40;
};

struct Battle39FF50Object
{
    u8 unk00[0x14];
    s8 unk14;
    u8 unk15[0xB];
};

struct Battle39FF50Object2
{
    u8 unk00[0x40];
    float unk40;
    u32 unk44;
    u8 unk48[8];
};

/**
 * @brief Start a wave that has been filled in.
 * @param self Effect that owns the waves.
 * @param wave Wave.
 */
void start_wave(Battle39FF50Object3* self, s32 wave)
{
    self->unka40[wave].unk14 = 1;
    s32 ring_index = wave * 2;
    Battle39FF50Object2* ring = &self->unka3c[ring_index];
    ring->unk40 = (float)(ring->unk44 >> 24);
    (ring + 1)->unk40 = (float)((ring + 1)->unk44 >> 24);
}

struct Battle3A0000Actor
{
    u8 unk00[0x10];
    Battle3A0000Actors* unk10;
    u8 unk14[0x280];
    u8 unk294[0x4];
};

struct Battle3A0000Actors
{
    u8 unk00[0x78];
    Battle3A0000Actor* unk78[11];
};

struct Battle3A0000Timers
{
    Battle3A0000Actor* unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
    float unk10;
    float unk14;
    u8 unk18[0x4];
    float unk1c[12];
};

struct Battle3A0000Object
{
    u8 unk00[0x970];
    u8 unk970[0x40];
    u8 unk9b0[0x40];
    Battle3A0000Timers unk9f0;
};

/**
 * @brief Hit every actor that touches a wave and whose hit timer has run out.
 * @param self Wave model that carries the attack.
 * @param index Wave to test. Its two circles are still loaded in the vector unit.
 */
void hit_actors_with_wave(Battle3A0000Object* self, s32 index)
{
    Battle3A0000Timers* hit_data = &self->unk9f0;
    Battle3968D0Bounds bounds;
    FieldVec4A corner;
    corner.x = 1.0f;
    corner.y = 0.0f;
    corner.z = 1.0f;
    corner.w = 1.0f;
    vu0_load_vf1(&corner);
    corner.x = -1.0f;
    vu0_load_vf3(&corner);
    corner.x = 0.0f;
    corner.y = 1.0f;
    vu0_load_vf2(&corner);
    corner.y = -1.0f;
    vu0_load_vf4(&corner);
    FieldVec4A points[8];
    FieldVec4A* point = points;
    vu0_store_inner_ring_corner_vf1(point);
    point++;
    vu0_store_inner_ring_corner_vf2(point);
    point++;
    vu0_store_inner_ring_corner_vf3(point);
    point++;
    vu0_store_inner_ring_corner_vf4(point);
    point++;
    vu0_store_outer_ring_corner_vf1(point);
    point++;
    vu0_store_outer_ring_corner_vf2(point);
    point++;
    vu0_store_outer_ring_corner_vf3(point);
    point++;
    vu0_store_outer_ring_corner_vf4(point);
    point++;
    FieldVec4A min;
    clear_vector((LibVector4*)&min);
    min.w = 1.0f;
    FieldVec4A max;
    clear_vector((LibVector4*)&max);
    max.w = 1.0f;
    point = points;

    for (s32 i = 0; i < 8; i++)
    {
        float min_x = min.x;
        min.x = ee_min(min_x, point->x);
        float min_y = min.y;
        min.y = ee_min(min_y, point->y);
        float min_z = min.z;
        min.z = ee_min(min_z, point->z);
        float max_x = max.x;
        max.x = ee_max(max_x, point->x);
        float max_y = max.y;
        max.y = ee_max(max_y, point->y);
        float max_z = max.z;
        max.z = ee_max(max_z, point->z);
        point++;
    }

    min.z -= 5.0f;
    max.z += 5.0f;
    set_vector(&bounds.unk00, &min);
    set_vector(&bounds.unk10, &max);
    get_box_center_and_radius(&bounds, &bounds.unk20);
    get_box_half_extent(&bounds, &bounds.unk30);
    Battle3A0000Actors* actors = hit_data->unk00->unk10;
    g_shape_test_mask = true;
    g_second_shape_test_mask = true;
    float* timer = self->unk9f0.unk1c;

    for (s32 i = 0; i < 11; i++)
    {
        if (*timer < 0.0f)
        {
            Battle3A0000Actor* actor = actors->unk78[i];

            if (func_0045DA90(actor->unk294, &bounds, self->unk970, self->unk9b0, self->unk9f0.unk14) & 0xFF)
            {
                *timer = hit_data->unk0c;
                FieldVec4A hits[2];
                s32 hit_count = func_0045DCC0(hits);
                const FieldVec4A* center = &bounds.unk20;
                FieldVec4A position = *center;
                s32 nearest_hit = find_nearest_point(&position, hits, hit_count, 0);
                battle_apply_attack_hit(hit_data->unk00, actor, &hits[nearest_hit], hit_data->unk04, hit_data->unk08, &position,
                                        (s32)(256.0f * hit_data->unk10), 0, 0);
            }
        }

        timer++;
    }
}

struct Battle3A0330Object3
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    u8 unk38[0x8];
    float unk40;
    u32 unk44;
    u8 unk48[0x8];
};

struct Battle3A0330Object
{
    FieldVec4A unk00;
    float unk10;
    s8 unk14;
    u8 unk15[0xB];
};

/**
 * @brief Replace the alpha of a packed color.
 * @param target Object with the color.
 * @param alpha New alpha.
 */
static inline void set_alpha(Battle3A0330Object3* target, u32 alpha)
{
    target->unk44 = (alpha & 0xFF) << 24 | (target->unk44 & 0xFFFFFF);
}

/**
 * @brief Advance the two circles of a wave and stop the wave at its end: after a time, at a size, or once it is transparent.
 * @param self Wave model to work on.
 * @param index Wave to advance.
 */
void advance_wave(BattleMultiWaveModel* self, s32 index)
{
    float age;
    float seconds;
    float seconds_squared;
    float outer_alpha;
    float inner_alpha;
    float end_limit;
    Battle3A0330Object3* inner;
    Battle3A0330Object3* outer;
    Battle3A0330Object* wave;
    s32 end_mode;
    wave = &((Battle3A0330Object*)self->waves)[index];
    age = wave->unk10 + g_frame_ticks;
    wave->unk10 = age;
    index *= 2;
    outer = &((Battle3A0330Object3*)self->rings)[index];
    seconds = 0.016666668f * age;
    seconds_squared = seconds * seconds;
    FieldVec4A* velocity = &outer->unk10;
    vu0_load_vf1(outer);
    vu0_set_vf3_vf4(seconds, seconds_squared);
    vu0_load_vf2(velocity);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    outer_alpha = outer->unk40 + (outer->unk30 * seconds + outer->unk34 * seconds_squared);
    vu0_store_grid_frame_vector(&outer->unk20);
    inner = outer + 1;
    vu0_load_bounds_vf1_vf2(inner, &inner->unk10);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    inner_alpha = inner->unk40 + (inner->unk30 * seconds + inner->unk34 * seconds_squared);
    vu0_store_grid_frame_vector(&inner->unk20);
    end_mode = self->unk298;
    end_limit = self->unk29c;

    switch (end_mode)
    {
    case 1:
        if (!(age < 60.0f * end_limit))
        {
            wave->unk14 = 0;
        }

        break;
    case 2:
        if (!(outer->unk20.x < end_limit) || !(outer->unk20.y < end_limit) || !(outer->unk20.z < end_limit) || !(inner->unk20.x < end_limit) ||
            !(inner->unk20.y < end_limit) || !(inner->unk20.z < end_limit))
        {
            wave->unk14 = 0;
        }

        break;
    case 0:
        if (outer_alpha <= end_limit && inner_alpha <= end_limit)
        {
            wave->unk14 = 0;
        }

        break;
    default:
        wave->unk14 = 0;
        break;
    }

    float outer_alpha_low = outer_alpha;
    outer_alpha_low = ee_max(outer_alpha_low, 0.0f);
    float outer_alpha_limited = outer_alpha_low;
    outer_alpha_limited = ee_min(outer_alpha_limited, 255.0f);
    u32 alpha = (u32)outer_alpha_limited & 0xFF;
    u32 color = outer->unk44;
    color = (alpha & 0xFF) << 24 | (color & 0xFFFFFF);
    outer->unk44 = color;
    float inner_alpha_low = inner_alpha;
    inner_alpha_low = ee_max(inner_alpha_low, 0.0f);
    float inner_alpha_limited = inner_alpha_low;
    inner_alpha_limited = ee_min(inner_alpha_limited, 255.0f);
    set_alpha(inner, (u32)inner_alpha_limited);
}

struct Battle3A05E0Actor
{
    u8 unk00[0x10];
    Battle3A05E0Actors* unk10;
};

struct Battle3A05E0Actors
{
    u8 unk00[0x78];
    Battle3A05E0Actor* unk78[11];
};

struct Battle3A05E0Timers
{
    Battle3A05E0Actor* unk00;
    u8 unk04[0x18];
    float unk1c[12];
};

struct Battle3A05E0Ring
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x8];
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    u32 unk44;
    u8 unk48[0x8];
};

struct Battle3A05E0Entry
{
    FieldVec4A unk00;
    u8 unk10[0x4];
    u8 unk14;
    u8 unk15;
    u8 unk16[0xA];
};

struct Battle3A05E0Object17Bits797
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle3A05E0Object17
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x6F8];
    s8 unk728[107];
    u8 unk793;
    u8 unk794[0x1];
    s8 unk795;
    u8 unk796[0x1];
    union
    {
    u8 unk797;
    Battle3A05E0Object17Bits797 unk797_bits;
    };
    u8 unk798[0xA4];
    u8 unk83c[232];
    void* unk924;
    u8 unk928[0x10];
    s32 unk938;
    u32 unk93c;
    u32 unk940;
    u8 unk944[2];
    u8 unk946;
    u8 unk947;
    u8 unk948;
    u8 unk949[0xA7];
    Battle3A05E0Timers unk9f0;
    Battle3A05E0Ring* unka3c;
    Battle3A05E0Entry* unka40;
    float* unka44;
    float* unka48;
    FieldVec4A* unka4c;
    s32 unka50;
    u8 unka54;
    u8 unka55[0x2];
    u8 unka57;
    u8 unka58[0x1];
    u8 unka59;
};

/**
 * @brief Set the four components of a vector.
 * @param out Vector to set.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
static inline void set_vector(FieldVec4A* out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/**
 * @brief Set an extent from a ring.
 * @param out Receives the extent.
 * @param ring The ring.
 */
static inline void set_size(FieldVec4A* out, const Battle3A05E0Ring* ring)
{
    float radius = ring->unk38;
    float height = ring->unk3c;
    out->z = height;
    out->x = radius;
    out->y = radius;
}

/**
 * @brief Append one corner of a quad to a draw buffer.
 * @param buffer Buffer.
 * @param position Position.
 * @param normal Normal.
 * @param texcoords Texture coordinates of the corners.
 * @param colors Colors of the corners.
 * @param corner Number of the corner.
 */
static inline void add_corner(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, const u32* texcoords, const u32* colors, u8 corner)
{
    u32 texcoord = texcoords[corner];
    u32 color = colors[corner];
    add_vertex(buffer, position, normal, texcoord, color);
}

/**
 * @brief Advance and draw all running waves. A wave on the ground takes the height of each point from the ground grid. When a hit timer has run out the waves
 * are also tested against the actors.
 * @param self Wave model to draw.
 * @return Number of waves that are still running.
 */
s32 draw_waves(Battle3A05E0Object17* self)
{
    LibDrawBuffer* buffer = (LibDrawBuffer*)self->unk83c;
    void* texture = self->unk924;
    lib_draw_buffer_begin(buffer, self->unk947, 1);
    LibDrawSettings settings;
    init_quad_settings(&settings);
    settings.prim |= 0x40;
    settings.blend_mode = self->unk938;
    settings.unk06 = self->unk948;
    settings.unk05 = 1;

    for (s32 i = 0; i < 2; i++)
    {
        (&settings.unk19)[i] = self->unk944[i];
    }

    if (texture != 0)
    {
        settings.prim |= 0x10;
        settings.unk04 = self->unk946;
    }

    lib_draw_buffer_apply_settings(buffer, &settings);
    u32 uv_start = self->unk93c;
    u32 uv_end = self->unk940;
    u32 texcoords[4] = {(uv_end & 0xFFFF) | (uv_start & 0xFFFF0000), uv_start, uv_end, (uv_start & 0xFFFF) | (uv_end & 0xFFFF0000)};
    FieldVec4A bounds;
    clear_vector((LibVector4*)&bounds);
    vu0_load_bounds(&bounds, &bounds);
    vu0_load_vf24(&self->unk20);
    bool follows_ground;
    bool can_hit_someone = false;
    follows_ground = !(!self->unka57);
    void* unused = g_battle->app->stage_holder->stage;

    if (self->unka59 && g_battle->status->phase <= 4)
    {
        Battle3A05E0Timers* hit_data = &self->unk9f0;
        u8 other_side = (battle_get_side((BattleActor*)hit_data->unk00, hit_data->unk00) & 0xFF) == 0 ? 1 : 0;
        float* timer = self->unk9f0.unk1c;
        Battle3A05E0Actors* actors = hit_data->unk00->unk10;

        for (s32 i = 0; i < 11; i++)
        {
            Battle3A05E0Actor* actor = actors->unk78[i];

            if (actor == 0 || other_side != battle_get_side((BattleActor*)actor, hit_data->unk00) || battle_actor_is_down((BattleActor*)actor) ||
                is_out_of_battle((const BattleObjectB84*)actor))
            {
                timer++;
            }
            else
            {
                *timer -= D_1B6688;

                if (*timer <= 0.0f)
                {
                    can_hit_someone = true;
                }

                timer++;
            }
        }
    }

    s32 vertex_count = self->unka54 * 2 + 2;
    s32 entry_count = self->unka50;
    s32 running_count = 0;
    Battle3A05E0Entry* entry = self->unka40;

    for (s32 i = 0; i < entry_count; i++, entry++)
    {
        if (entry->unk14 != 0)
        {
            running_count++;
            advance_wave((BattleMultiWaveModel*)self, i);
            s32 index = i * 2;
            Battle3A05E0Ring* inner = &self->unka3c[index];
            Battle3A05E0Ring* outer = inner + 1;
            u32 inner_color = inner->unk44;
            u32 outer_color = outer->unk44;
            FieldVec4A inner_size;
            set_size(&inner_size, inner);
            FieldVec4A outer_size;
            set_size(&outer_size, outer);
            vu0_load_vf1(&entry->unk00);

            if (!entry->unk15)
            {
                vu0_sub_xyz_vf1_vf1_vf24();
            }

            FieldVec4A center;
            vu0_store_grid_frame_vector(&center);
            swap_yz(&center);
            vu0_load_ring_frame(&inner_size, &inner->unk20, &outer_size, &outer->unk20, &center);
            u32 colors[4] = {inner_color, outer_color, inner_color, outer_color};
            s32 vertex_index = 0;
            s32 last_vertex_pair = vertex_count - 2;
            float* sine = self->unka44;
            float* cosine = self->unka48;

            while (vertex_index < vertex_count)
            {
                s32 count = vertex_count - vertex_index;

                if (count > 0x27)
                {
                    count = 0x27;
                }

                lib_draw_buffer_begin_primitive(buffer, count);

                if (texture != 0)
                {
                    FieldVec4A normal;
                    clear_vector((LibVector4*)&normal);
                    normal.z = 1.0f;
                    FieldVec4A* points = self->unka4c;
                    u8 first_corner = vertex_index & 3;

                    for (s32 j = 0; j < count; j++)
                    {
                        u8 corner = vertex_index & 3;

                        if (!(corner & 1))
                        {
                            if (vertex_index >= last_vertex_pair)
                            {
                                sine = self->unka44;
                                cosine = self->unka48;
                            }

                            FieldVec4A point;
                            set_vector(&point, *cosine, *sine, 1.0f, 1.0f);
                            vu0_load_vf1(&point);
                            vu0_mulaw_xyz_acc_vf25_one();
                            vu0_madd_xyz_vf1_vf28_vf1();
                        }
                        else
                        {
                            FieldVec4A point;
                            set_vector(&point, *cosine, *sine, 1.0f, 1.0f);
                            vu0_load_vf1(&point);
                            vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf1_vf29_vf1();
                            sine++;
                            cosine++;
                        }

                        FieldVec4A position;
                        vu0_store_grid_frame_vector(&position);
                        position.w = 1.0f;

                        if (follows_ground)
                        {
                            FieldVec4A swapped = position;
                            swapped.y = position.z;
                            swapped.z = position.y;
                            *points = swapped;
                            points++;
                        }
                        else
                        {
                            add_corner(buffer, position, normal, texcoords, colors, corner);
                            vu0_extend_bounds_vf1();
                        }

                        vertex_index++;
                    }

                    if (follows_ground)
                    {
                        FieldVec4A* lines = self->unka4c;
                        set_points_on_ground(&self->unk20, (LibVector4*)lines, count, 2);
                        u8 corner = first_corner;

                        for (s32 j = 0; j < count; j++)
                        {
                            FieldVec4A position = *lines;
                            position.y = lines->z;
                            position.z = lines->y;
                            vu0_load_vf1(&position);
                            add_corner(buffer, position, normal, texcoords, colors, corner);
                            corner++;
                            corner %= 4u;
                            lines++;
                            vu0_extend_bounds_vf1();
                        }
                    }
                }
                else
                {
                    FieldVec4A* points = self->unka4c;
                    u8 first_corner = vertex_index & 3;

                    for (s32 j = 0; j < count; j++)
                    {
                        u8 corner = vertex_index & 3;

                        if (!(corner & 1))
                        {
                            if (vertex_index >= last_vertex_pair)
                            {
                                sine = self->unka44;
                                cosine = self->unka48;
                            }

                            FieldVec4A point;
                            set_vector(&point, *cosine, *sine, 1.0f, 1.0f);
                            vu0_load_vf1(&point);
                            vu0_mulaw_xyz_acc_vf25_one();
                            vu0_madd_xyz_vf1_vf28_vf1();
                        }
                        else
                        {
                            FieldVec4A point;
                            set_vector(&point, *cosine, *sine, 1.0f, 1.0f);
                            vu0_load_vf1(&point);
                            vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf1_vf29_vf1();
                            sine++;
                            cosine++;
                        }

                        FieldVec4A position;
                        vu0_store_grid_frame_vector(&position);
                        position.w = 1.0f;

                        if (follows_ground)
                        {
                            FieldVec4A swapped = position;
                            swapped.y = position.z;
                            swapped.z = position.y;
                            *points = swapped;
                            points++;
                        }
                        else
                        {
                            add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, colors[corner]);
                            vu0_extend_bounds_vf1();
                        }

                        vertex_index++;
                    }

                    if (follows_ground)
                    {
                        FieldVec4A* lines = self->unka4c;
                        set_points_on_ground(&self->unk20, (LibVector4*)lines, count, 2);
                        u8 corner = first_corner;

                        for (s32 j = 0; j < count; j++)
                        {
                            FieldVec4A position = *lines;
                            position.y = lines->z;
                            position.z = lines->y;
                            vu0_load_vf1(&position);
                            add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, colors[corner]);
                            corner++;
                            corner %= 4u;
                            lines++;
                            vu0_extend_bounds_vf1();
                        }
                    }
                }

                if (vertex_index < vertex_count)
                {
                    sine--;
                    cosine--;
                    vertex_index -= 2;
                }
            }

            if (can_hit_someone)
            {
                hit_actors_with_wave((Battle3A0000Object*)self, i);
            }
        }
        else
        {
            u32 texcoord = self->unk93c;
            s32 vertex_index = 0;
            FieldVec4A position;
            clear_vector((LibVector4*)&position);
            position.w = 1.0f;
            position.z = 50.0f;

            while (vertex_count - vertex_index >= 3)
            {
                s32 count = vertex_count - vertex_index;

                if (count > 0x27)
                {
                    count = 0x27;
                }

                lib_draw_buffer_begin_primitive(buffer, count);

                if (texture != 0)
                {
                    FieldVec4A normal;
                    clear_vector((LibVector4*)&normal);
                    normal.z = 1.0f;

                    for (s32 j = 0; j < count; j++)
                    {
                        add_vertex(buffer, position, normal, texcoord, 0);
                        vertex_index++;
                    }
                }
                else
                {
                    for (s32 j = 0; j < count; j++)
                    {
                        add_vertex(buffer, position, *(const FieldVec4A*)0x50CAD0, 0, 0);
                        vertex_index++;
                    }
                }

                vertex_index -= 2;
            }
        }
    }

    FieldVec4A near_distance;
    FieldVec4A far_distance;
    vu0_store_bounds_distances(&near_distance, &far_distance);
    float near_x = near_distance.x;
    float far_x = far_distance.x;
    float radius = ee_max(near_x, far_x);
    radius += 50.0f;
    lib_draw_buffer_end(buffer, 1, radius, 0);

    if (self->unk793 <= 3)
    {
        self->unk793++;
    }

    self->unk795 = 1;

    for (s32 i = 0; i < 32; i++)
    {
        self->unk728[i] = 0;
    }

    self->unk797_bits.bit1 = 1;
    return running_count;
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

struct Battle3AA650Object;

class Battle3A1210Object3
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

    virtual void func_slot2C(void* value0);

    u8 unk04[0x2C];
    u8 unk30[58];
    u16 unk6a;
    u8 unk6c[0x7B4];
    u8 unk820[20];
    u8 unk834;
    u8 unk835[0xDB];
    u8 unk910[32];
    float unk930;
    float unk934;
    u8 unk938[0x11];
    u8 unk949;
    u8 unk94a[0x6];
    u8 unk950[16];
    u8 unk960[16];
    u8 unk970[64];
    u8 unk9b0[84];
    float unka04;
    u8 unka08[0x4D];
    u8 unka55;
    u8 unka56;
    u8 unka57[0x1];
    u8 unka58;
    u8 unka59;
};

class Battle3A1210Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/** @brief Update a wave model: draw its waves, spin it, and remove it once no wave runs and it was told to end. */
void BattleMultiWaveModel::update()
{
    Battle3A1210Object3* self = (Battle3A1210Object3*)this;
    FieldVec4A start_angles;
    FieldVec4A angles;

    if (!(self->unk6a & 1))
    {
        if (!has_missing_bits(g_battle->status->pause_flags, self->unk834))
        {
            func_0039B180((Battle39B180Object2*)self);
            s32 running_count = draw_waves((Battle3A05E0Object17*)self);

            if (self->unka55 != 0)
            {
                if (self->unk949 != 0)
                {
                    const LibVector4* rotation = (const LibVector4*)self->unk30;
                    ((LibVector4*)&start_angles)->func_004CDA40(rotation);
                    vu0_load_vf1(&start_angles);
                }
                else
                {
                    vu0_load_vf1(self->unk910);
                }

                float time_offset = self->unk934;
                float seconds = self->unk930;
                seconds = 0.016666668f * (D_1B6688 + (seconds + time_offset));
                vu0_load_scaled_pair(self->unk950, self->unk960, seconds, seconds * seconds);
                vu0_mulaw_xyz_acc_vf1_one_maddax_xyz_acc_vf2_vf4x_maddx_xyz_vf1_vf3_vf5x();
                vu0_store_grid_frame_vector(&angles);

                if (angles.z < 0.0f)
                {
                    angles.z += 6.2831855f;
                }
                else if (6.2831855f < angles.z)
                {
                    angles.z -= 6.2831855f;
                }

                self->func_slot2C(&angles);

                if (self->unka59 != 0)
                {
                    self->unka04 = func_0045DAC0(self, self->unk970, self->unk9b0);
                }

                self->unk930 += D_1B6688;
            }

            if (self->unka56 != 0 && running_count == 0)
            {
                ((Battle3A1210Object2*)self->unk820)->func_slot0C();
            }

            if (self->unka58 != 0)
            {
                self->unka58 = 0;
                self->unk6a |= 1;
            }
        }
    }
}

struct Battle3A1420ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3A1420Object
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

    virtual void func_slot2C(void* value0);

    u8 unk04[0x66];
    u16 unk6a;
    u8 unk6c[0x524];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
    u8 unk59d;
    Battle3A1420ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[212];
    FieldVec4A unk910;
    u8 unk920[0x4];
    s32 unk924;
    u8 unk928[0x21];
    u8 unk949;
    u8 unk94a[0x6];
    float unk950;
    float unk954;
    float unk958;
    u8 unk95c[0x4];
    float unk960;
    float unk964;
    float unk968;
    u8 unk96c[0x4];
    u8 unk970[64];
    u8 unk9b0[84];
    float unka04;
    u8 unka08[0x4];
    float unka0c[1];
    s32 unka10;
    s32 unka14;
    s32 unka18;
    s32 unka1c;
    u8 unka20[0x18];
    s32 unka38;
    u8 unka3c[0x10];
    s32 unka4c;
    s32 unka50;
    u8 unka54;
    u8 unka55;
    u8 unka56[0x1];
    u8 unka57;
    u8 unka58[0x1];
    u8 unka59;
};

struct Battle3A1420Object2
{
    float unk00;
};

s32 BattleMultiWaveModel::owner_slot08()
{
    Battle3A1420Object* self = (Battle3A1420Object*)this;
    FieldVec4A vector;
    FieldVec4A vector2;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (func_004D6380(self, self->unk83c) == 0)
    {
        return 0;
    }

    u8 valuea54 = self->unka54;
    void* state3 = self->unk83c;
    s32 state2 = 0x1000;

    if (valuea54 > 0x10)
    {
        state2 += (valuea54 - 0x10) << 8;
    }

    if (self->unk924 != 0)
    {
        state2 += state2 >> 1;
    }

    state2 *= self->unka50;

    if (func_00455EB0(state3, 2, state2, 2, 8) == 0)
    {
        return 0;
    }

    void* value924 = (void*)self->unk924;

    if (value924 != 0 && func_00455040(state3, value924) < 0)
    {
        return 0;
    }

    if (self->unk950 != 0.0f || self->unk954 != 0.0f || self->unk958 != 0.0f || self->unk960 != 0.0f || self->unk964 != 0.0f || self->unk968 != 0.0f)
    {
        self->unka55 = 1;
    }

    if (self->unk949 == 0)
    {
        clear_vector((LibVector4*)&vector);
        vector2 = self->unk910;
        func_004CEE30(&vector, &vector2, 0.0f);

        if (self->unka55 == 0)
        {
            self->func_slot2C(&vector);

            if (self->unka59 != 0)
            {
                self->unka04 = func_0045DAC0(self, self->unk970, self->unk9b0);
            }
        }
        else
        {
            self->unk910 = vector;
        }
    }
    else
    {
        self->unk6a |= 0x380;
    }

    if (self->unka57 != 0)
    {
        self->unka4c = func_00142F10(func_00100B00(640, 0), D_1F5DD0, 0, 0x10, 0x27);

        if (self->unka4c == 0)
        {
            return 0;
        }
    }

    draw_waves((Battle3A05E0Object17*)self);
    self->unka38 = 0;
    s32 state = 0;
    Battle3A1420Object* target = self;

    do
    {
        Battle3A1420Object2* target2 = (Battle3A1420Object2*)target->unka0c;
        target2->unk00 = 0.0f;
        target->unka10 = 0;
        state += 5;
        target->unka14 = 0;
        target->unka18 = 0;
        target->unka1c = 0;
        target = (Battle3A1420Object*)((u8*)target + 20);
    } while (state < 6);

    self->unka0c[state] = 0.0f;
    return 1;
}

struct Battle3A16D0Object
{
    u8 unk00[0x14];
    s8 unk14;
    u8 unk15[0xB];
};

struct Battle3A16D0Object3
{
    u8 unk00[0xA3C];
    void* unka3c;
    Battle3A16D0Object* unka40;
    float* unka44;
    float* unka48;
    u8 unka4c[0x4];
    s32 unka50;
    u8 unka54;
};

/**
 * @brief Reserve the waves and the circle tables they are drawn with.
 * @param self Effect that owns the waves.
 * @param wave_count Number of waves.
 * @return One if the memory could be reserved, zero otherwise.
 */
s32 allocate_waves(Battle3A16D0Object3* self, s32 wave_count)
{
    self->unka50 = wave_count;
    s32 ring_count = wave_count * 2;
    self->unka3c = (void*)func_00142F10((s32) operator new[](ring_count * 0x50 + 0x10, 0), D_3A1970, 0, 0x50, ring_count);

    if (self->unka3c == 0)
    {
        return 0;
    }

    self->unka40 = (Battle3A16D0Object*)func_00142F10((s32) operator new[](wave_count * 32 + 0x10, 0), D_3A1960, 0, 0x20, wave_count);
    Battle3A16D0Object* entry = self->unka40;

    if (entry != 0)
    {
        for (s32 i = 0; i < wave_count; i++, entry++)
        {
            entry->unk14 = 0;
        }
    }
    else
    {
        return 0;
    }

    u8 segment_count = self->unka54;
    s32 size = segment_count * 4;
    float* values = (float*)(s32) operator new[](size, 0);

    if (values != 0)
    {
        self->unka44 = values;
    }
    else
    {
        return 0;
    }

    values = (float*)operator new[](size, 0);

    if (values != 0)
    {
        self->unka48 = values;
    }
    else
    {
        return 0;
    }

    float* sines = self->unka44;
    float* cosines = self->unka48;

    float step = 6.2831855f / segment_count;
    *sines = 0.0f;
    *cosines = 1.0f;
    float angle = step;

    for (s32 i = 1; i < (segment_count & 0xFF); i++)
    {
        FieldVec4A sine_cosine;
        func_004CC2D0(angle, &sine_cosine);
        sines++;
        cosines++;
        *sines = sine_cosine.w;
        *cosines = sine_cosine.z;
        angle += step;
    }

    return 1;
}

/**
 * @brief Return the object that was passed in.
 * @param object Any pointer.
 * @return The same pointer.
 */
void* func_003A1960(void* object)
{
    return object;
}

/**
 * @brief Return the object that was passed in.
 * @param object Any pointer.
 * @return The same pointer.
 */
void* func_003A1970(void* object)
{
    return object;
}

/** @brief Destroy the wave model and free its rings, waves and tables. */
BattleMultiWaveModel::~BattleMultiWaveModel()
{
    delete[] rings;
    rings = 0;
    delete[] waves;
    waves = 0;
    delete[] sines;
    sines = 0;
    delete[] cosines;
    cosines = 0;
    delete[] ground_points;
    ground_points = 0;
    FlushCache(0);
}

/** @brief Construct a wave model with 16 segments and no waves. */
BattleMultiWaveModel::BattleMultiWaveModel()
{
    texture = 0;
    rings = 0;
    waves = 0;
    sines = 0;
    cosines = 0;
    ground_points = 0;
    clear_vector((LibVector4*)&spin_velocity);
    clear_vector((LibVector4*)&spin_acceleration);
    unka08 = 0;
    segment_count = 0x10;
    is_spinning = 0;
    ends_when_idle = 0;
    follows_ground = 0;
    hides_next = 0;
    hits_actors = 0;
}
