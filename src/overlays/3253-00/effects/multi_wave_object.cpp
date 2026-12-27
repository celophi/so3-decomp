#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/shock_wave_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/shape.h"

class BattleActor;
struct Battle3A0000Actors;
struct Battle3A05E0Actors;
struct Battle3A05E0Object17;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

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
    u8 unka00[0x38];
    BattleWaveRing* unka3c;
    BattleWave* unka40;
    u8 unka44[0x10];
    s8 unka54;
    u8 unka55[0x1];
    s8 unka56;
    s8 unka57;
    u8 unka58[0x1];
    s8 unka59;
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

/**
 * @brief Create a wave model with one running wave from the settings and add it to the effect manager.
 * @param settings Settings of the wave: two circles, place, texture and end.
 * @param follows_ground Nonzero to lay the wave on the ground.
 * @param hit_settings Attack that the wave carries, or null when it is only for show.
 * @return The wave model, or null when it could not be made.
 */
BattleMultiWaveModel* battle_create_multi_wave(BattleMultiWaveSettings* settings, s8 follows_ground, BattleWaveHitSettings* hit_settings)
{
    BattleIndexedData file_list;
    Battle39FAD0Object9 layout;
    Battle39FAD0Object* waves = (Battle39FAD0Object*)operator new(0xA60, 1234, g_multi_wave_object_cpp_name);

    if (waves != 0)
    {
        waves = (Battle39FAD0Object*)func_0039B6A0((BattleEffectBody*)waves);
    }

    if (waves != 0)
    {
        bool is_added = 0;
        waves->unka54 = settings->segment_count;

        if (((BattleMultiWaveModel*)waves)->allocate_waves(1) != 0)
        {
            s16 image_index = settings->texture_region;

            if (settings->texture_region >= 0)
            {
                s16 texture_setting = settings->texture_setting;
                waves->unk924 = g_battle->app->effect_textures->model->texture;
                set_indexed_data(&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
                ((LibChunkData*)&layout)->func_00456D60((LibResourceChunkHeader*)battle_get_indexed_entry(&file_list, 3));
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

            waves->func_slot20(&settings->position);
            float end_limit = settings->end_limit;
            waves->unk828 = settings->end_mode;
            waves->unk82c = end_limit;
            waves->unka57 = follows_ground;

            if (hit_settings != 0)
            {
                waves->unk9f0 = (s32)hit_settings->attacker;
                waves->unk9f4 = hit_settings->attack_kind;
                waves->unk9f8 = hit_settings->attack_index;
                waves->unk9fc = hit_settings->interval;
                waves->unka59 = 1;
            }

            if (waves->func_slot108() != 0)
            {
                s32 slot = g_battle->app->effects->add(waves, 0, 2);

                if (slot >= 0)
                {
                    waves->unk820 = 2;
                    waves->unk824 = slot;
                    BattleWave* wave = waves->unka40;
                    is_added = 1;

                    if (wave != 0)
                    {
                        clear_vector((LibVector4*)&wave->center);
                        wave->center.w = 1.0f;
                        wave->age = 0;
                        wave->is_running = 0;
                        wave->is_local = 1;
                    }

                    BattleWaveRing* ring = ((BattleMultiWaveModel*)waves)->reset_wave_ring(0);
                    ring->alpha_speed = settings->rings[0].alpha_speed;
                    ring->alpha_acceleration = settings->rings[0].alpha_acceleration;
                    ring->radius = settings->rings[0].radius;
                    ring->height = settings->rings[0].height;
                    ring->color = settings->rings[0].color;
                    ring->velocity = settings->rings[0].velocity;
                    ring->acceleration = settings->rings[0].acceleration;
                    ring[1].alpha_speed = settings->rings[1].alpha_speed;
                    ring[1].alpha_acceleration = settings->rings[1].alpha_acceleration;
                    ring[1].radius = settings->rings[1].radius;
                    ring[1].height = settings->rings[1].height;
                    ring[1].color = settings->rings[1].color;
                    ring[1].velocity = settings->rings[1].velocity;
                    ring[1].acceleration = settings->rings[1].acceleration;
                    waves->unka40->is_running = 1;
                    BattleWaveRing* ring_colors = waves->unka3c;
                    ring_colors->alpha = (float)(ring_colors->color >> 0x18);
                    ring_colors[1].alpha = (float)(ring_colors[1].color >> 0x18);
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

    if (waves == 0)
    {
        battle_show_debug_text(new (1289, g_multi_wave_object_cpp_name) BattleDebugText, g_multi_wave_shock_wave_ground_text);
    }

    return (BattleMultiWaveModel*)waves;
}

/**
 * @brief Clear the state of a wave so that it can be filled in.
 * @param index Wave.
 * @return The wave, or null.
 */
BattleWave* BattleMultiWaveModel::reset_wave(s32 index)
{
    BattleWave* wave = &waves[index];

    if (wave != 0)
    {
        clear_vector((LibVector4*)&wave->center);
        wave->center.w = 1.0f;
        wave->age = 0;
        wave->is_running = 0;
        wave->is_local = 1;
        return wave;
    }

    return 0;
}

/**
 * @brief Clear a pair of wave rings so that it can be filled in.
 * @param index Wave.
 * @return The first ring of the pair, or null.
 */
BattleWaveRing* BattleMultiWaveModel::reset_wave_ring(s32 index)
{
    BattleWaveRing* ring = &rings[index * 2];

    if (ring != 0)
    {
        clear_vector((LibVector4*)&ring->velocity);
        clear_vector((LibVector4*)&ring->acceleration);
        clear_vector((LibVector4*)&ring->growth);
        ring->alpha_speed = 0;
        ring->alpha_acceleration = 0;
        ring->radius = 0;
        ring->height = 0;
        ring->alpha = 0;
        ring->color = 0;
        clear_vector((LibVector4*)&ring[1].velocity);
        clear_vector((LibVector4*)&ring[1].acceleration);
        clear_vector((LibVector4*)&ring[1].growth);
        ring[1].alpha_speed = 0;
        ring[1].alpha_acceleration = 0;
        ring[1].radius = 0;
        ring[1].height = 0;
        ring[1].alpha = 0;
        ring[1].color = 0;
        return ring;
    }

    return 0;
}

/**
 * @brief Find a wave that is not in use.
 * @return Index of the wave, or minus one if all are running.
 */
s32 BattleMultiWaveModel::find_free_wave()
{
    BattleWave* wave = waves;

    for (s32 index = 0; index < wave_count; index++, wave++)
    {
        if (!wave->is_running)
        {
            return index;
        }
    }

    printf(g_multi_wave_does_not_have_text);
    return -1;
}

/**
 * @brief Start a wave that has been filled in.
 * @param wave Wave.
 */
void BattleMultiWaveModel::start_wave(s32 wave)
{
    waves[wave].is_running = 1;
    s32 ring_index = wave * 2;
    BattleWaveRing* ring = &rings[ring_index];
    ring->alpha = (float)(ring->color >> 24);
    ring[1].alpha = (float)(ring[1].color >> 24);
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

            if (collision_hits_box(actor->unk294, (const LibVector4*)&bounds, self->unk970, self->unk9b0, self->unk9f0.unk14) & 0xFF)
            {
                *timer = hit_data->unk0c;
                FieldVec4A hits[2];
                s32 hit_count = shape_hit_contact_points((LibVector4*)hits);
                const FieldVec4A* center = &bounds.unk20;
                FieldVec4A position = *center;
                s32 nearest_hit = find_nearest_point(&position, hits, hit_count, 0);
                battle_apply_attack_hit(hit_data->unk00, actor, &hits[nearest_hit], hit_data->unk04, hit_data->unk08, &position,
                                        256, 0, 0);
            }
        }

        timer++;
    }
}

/**
 * @brief Replace the alpha of a packed color.
 * @param target Object with the color.
 * @param alpha New alpha.
 */
static inline void set_alpha(BattleWaveRing* target, u32 alpha)
{
    target->color = (alpha & 0xFF) << 24 | (target->color & 0xFFFFFF);
}

/**
 * @brief Advance the two circles of a wave and stop the wave at its end: after a time, at a size, or once it is transparent.
 * @param index Wave to advance.
 */
void BattleMultiWaveModel::advance_wave(s32 index)
{
    float age;
    float seconds;
    float seconds_squared;
    float outer_alpha;
    float inner_alpha;
    float end_limit;
    BattleWaveRing* inner;
    BattleWaveRing* outer;
    BattleWave* wave;
    s32 end_mode;
    wave = &waves[index];
    age = wave->age + g_frame_ticks;
    wave->age = age;
    index *= 2;
    outer = &rings[index];
    seconds = 0.016666668f * age;
    seconds_squared = seconds * seconds;
    FieldVec4A* acceleration = &outer->acceleration;
    vu0_load_vf1(&outer->velocity);
    vu0_set_vf3_vf4(seconds, seconds_squared);
    vu0_load_vf2(acceleration);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    outer_alpha = outer->alpha + (outer->alpha_speed * seconds + outer->alpha_acceleration * seconds_squared);
    vu0_store_grid_frame_vector(&outer->growth);
    inner = outer + 1;
    vu0_load_bounds_vf1_vf2(&inner->velocity, &inner->acceleration);
    vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x();
    inner_alpha = inner->alpha + (inner->alpha_speed * seconds + inner->alpha_acceleration * seconds_squared);
    vu0_store_grid_frame_vector(&inner->growth);
    end_mode = this->end_mode;
    end_limit = this->end_limit;

    switch (end_mode)
    {
    case 1:
        if (!(age < 60.0f * end_limit))
        {
            wave->is_running = 0;
        }

        break;
    case 2:
        if (!(outer->growth.x < end_limit) || !(outer->growth.y < end_limit) || !(outer->growth.z < end_limit) || !(inner->growth.x < end_limit) ||
            !(inner->growth.y < end_limit) || !(inner->growth.z < end_limit))
        {
            wave->is_running = 0;
        }

        break;
    case 0:
        if (outer_alpha <= end_limit && inner_alpha <= end_limit)
        {
            wave->is_running = 0;
        }

        break;
    default:
        wave->is_running = 0;
        break;
    }

    float outer_alpha_low = outer_alpha;
    outer_alpha_low = ee_max(outer_alpha_low, 0.0f);
    float outer_alpha_limited = outer_alpha_low;
    outer_alpha_limited = ee_min(outer_alpha_limited, 255.0f);
    u32 alpha = (u32)outer_alpha_limited & 0xFF;
    u32 color = outer->color;
    color = (alpha & 0xFF) << 24 | (color & 0xFFFFFF);
    outer->color = color;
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
    u8 unk04[0x14];
    float unk1c[12];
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
    BattleWaveRing* unka3c;
    BattleWave* unka40;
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
static inline void set_size(FieldVec4A* out, const BattleWaveRing* ring)
{
    float radius = ring->radius;
    float height = ring->height;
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
        u8 other_side = (get_actor_side((BattleActor*)hit_data->unk00)) == 0 ? 1 : 0;
        float* timer = self->unk9f0.unk1c;
        Battle3A05E0Actors* actors = hit_data->unk00->unk10;

        for (s32 i = 0; i < 11; i++)
        {
            Battle3A05E0Actor* actor = actors->unk78[i];

            if (actor == 0 || other_side != get_actor_side((BattleActor*)actor) || ((BattleActor*)actor)->is_down() ||
                is_out_of_battle((const BattleObjectB84*)actor))
            {
                timer++;
            }
            else
            {
                *timer -= g_frame_ticks;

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
    BattleWave* entry = self->unka40;

    for (s32 i = 0; i < entry_count; i++, entry++)
    {
        if (entry->is_running)
        {
            running_count++;
            ((BattleMultiWaveModel*)self)->advance_wave(i);
            s32 index = i * 2;
            BattleWaveRing* inner = &self->unka3c[index];
            BattleWaveRing* outer = inner + 1;
            u32 inner_color = inner->color;
            u32 outer_color = outer->color;
            FieldVec4A inner_size;
            set_size(&inner_size, inner);
            FieldVec4A outer_size;
            set_size(&outer_size, outer);
            vu0_load_vf1(&entry->center);

            if (!entry->is_local)
            {
                vu0_sub_xyz_vf1_vf1_vf24();
            }

            FieldVec4A center;
            vu0_store_grid_frame_vector(&center);
            swap_yz(&center);
            vu0_load_ring_frame(&inner_size, &inner->growth, &outer_size, &outer->growth, &center);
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
                            add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0, colors[corner]);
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
                            add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0, colors[corner]);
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
                        add_vertex(buffer, position, *(const FieldVec4A*)0x51DE50, 0, 0);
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
    u8 unk30[60];
    u16 unk6a;
    u8 unk6c[0x7B2];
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
    u8 unk9b0[80];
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
            ((BattleBufferedModel*)self)->BattleBufferedModel::update();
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
                seconds = 0.016666668f * (g_frame_ticks + (seconds + time_offset));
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
                    self->unka04 = shape_transform_matrices((LibTransform*)self, (LibMatrix44Value*)self->unk970, (LibMatrix44Value*)self->unk9b0);
                }

                self->unk930 += g_frame_ticks;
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

    u8 unk04[0x68];
    u16 unk6a;
    u8 unk6c[0x522];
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
    u8 unk9b0[80];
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

/**
 * @brief Set the draw flags and the default draw mode, and give the model its buffer.
 * @return Whether the model could be set up.
 */
bool BattleMultiWaveModel::owner_slot08()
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

    if (((LibModelBase*)self)->LibModelBase::set_resource((LibResourceBuffer*)self->unk83c) == 0)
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

    if (((LibDrawBuffer*)state3)->allocate_storage(2, state2, 2, 8) == 0)
    {
        return 0;
    }

    void* value924 = (void*)self->unk924;

    if (value924 != 0 && lib_draw_buffer_add_texture((LibDrawBuffer*)state3, (const LibImageResource*)value924) < 0)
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
        lib_direction_angles_xz((LibVector4*)&vector, (const LibVector4*)&vector2, 0.0f);

        if (self->unka55 == 0)
        {
            self->func_slot2C(&vector);

            if (self->unka59 != 0)
            {
                self->unka04 = shape_transform_matrices((LibTransform*)self, (LibMatrix44Value*)self->unk970, (LibMatrix44Value*)self->unk9b0);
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
        self->unka4c = func_00147180((s32)operator new[](640, 247, g_multi_wave_object_cpp_name), D_1FCD80, 0, 0x10, 0x27);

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

/**
 * @brief Reserve the waves and the circle tables they are drawn with.
 * @param wave_count Number of waves.
 * @return One if the memory could be reserved, zero otherwise.
 */
s32 BattleMultiWaveModel::allocate_waves(s32 wave_count)
{
    this->wave_count = wave_count;
    s32 ring_count = wave_count * 2;
    rings = new (105, g_multi_wave_object_cpp_name) BattleWaveRing[ring_count];

    if (rings == 0)
    {
        return 0;
    }

    waves = new (111, g_multi_wave_object_cpp_name) BattleWave[wave_count];
    BattleWave* wave = waves;

    if (wave != 0)
    {
        for (s32 i = 0; i < wave_count; i++, wave++)
        {
            wave->is_running = 0;
        }
    }
    else
    {
        return 0;
    }

    u8 segment_count = this->segment_count;
    s32 size = segment_count * 4;
    float* values = (float*)(s32) operator new[](size, 126, g_multi_wave_object_cpp_name);

    if (values != 0)
    {
        this->sines = values;
    }
    else
    {
        return 0;
    }

    values = (float*)operator new[](size, 135, g_multi_wave_object_cpp_name);

    if (values != 0)
    {
        this->cosines = values;
    }
    else
    {
        return 0;
    }

    float* sines = this->sines;
    float* cosines = this->cosines;

    float step = 6.2831855f / segment_count;
    *sines = 0.0f;
    *cosines = 1.0f;
    float angle = step;

    for (s32 i = 1; i < (segment_count & 0xFF); i++)
    {
        FieldVec4A sine_cosine;
        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
        sines++;
        cosines++;
        *sines = sine_cosine.w;
        *cosines = sine_cosine.z;
        angle += step;
    }

    return 1;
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
