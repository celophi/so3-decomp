#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "vu0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/lib/height_grid.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/3253-00/characters/debug_reports.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/effects/shape_lines.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/lib/ground.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/render_channels.h"

/** @brief Take the stage out of the list and delete it. */
void BattleStageHolder::destroy_stage()
{
    if (stage != 0)
    {
        lib_object_detach_owner(stage);
        stage->destroy();
        stage = 0;
    }
}

/**
 * @brief Add a stage to the list and remember it as the current one.
 * @param new_stage New stage.
 */
void BattleStageHolder::set_stage(BattleStage* new_stage)
{
    append_node(new_stage, -1);
    stage = new_stage;
}

/** @brief Start without a stage. */
BattleStageHolder::BattleStageHolder()
{
    stage = 0;
}

struct BattleIndexedData;
class LibTransform;

struct BattleIndexedDataBlock;
struct BattleMotionPlayer;

struct Battle1F8D00Object2;
struct Battle265100Object2;
struct Battle265590Object4;
struct Battle265780Object10;
struct Battle265780Object7;
struct Battle2658E0Object2;
class Battle265A50Object3;
struct Battle265BD0Object2;
struct Battle265BD0Object8;
class Battle265F20Object3;
class Battle270B40Object6;
struct Battle3B1BB0Object7;

extern u8 D_15EED0[];
extern u8 D_15EEE0[];
extern u8 D_1B60D8[8];
extern s16 D_1B60E0[4];
extern s8 D_1B6228;
extern BattleGridCollider g_battle_grid_collider;
extern float D_3DDBC0[];
extern const char g_gnd_top_text[];
extern const char g_bend_text[];
extern const char g_updn_text[];
extern u8 func_4DAC70[];
extern u8 func_4DAD90[];

void* func_00201DF0(Battle1F8D00Object2* self);

s32 func_004A0980(void* object0);

struct Battle265100Object2
{
    s32 unk00[1];
};

/**
 * @brief Fade out the background sounds of the stage and free their emitters.
 * @param self Stage.
 */
void stop_stage_sounds(BattleStage* self)
{
    LibTransform* emitter = self->sound_emitters;
    Battle265100Object2* sound = ((Battle265100Object2*)self->sound_handles);

    for (s32 i = 0; i < self->sound_count; i++, emitter++, sound++)
    {
        if (sound->unk00[0] != -1)
        {
            resident_sound_iclear_target(g_sound, (LibTransform*)emitter);
            resident_sound_stop(g_sound, sound->unk00[0], (s32) * &g_battle->status->end_fade_time + 10);
        }
    }

    func_00146E80((s32)self->sound_emitters, func_4DAC70);
    self->sound_emitters = 0;
    operator delete[](((Battle265100Object2*)self->sound_handles));
    self->sound_handles = (s32*)(0);
    self->sounds_stopped = 1;
}

extern const s64 D_4FC550;
extern s32 D_3DDBF0[];
extern const char D_3DDC20[][4];

/**
 * @brief Read the height of the ground at a position.
 * @param self Stage.
 * @param position Position to test.
 * @param height Receives the height, or 0 without a height grid.
 * @return Whether the position lies on the height grid.
 */
static inline bool sample_ground(const BattleStage* self, const FieldVec4A* position, float& height)
{
    height = 0.0f;
    LibHeightGridTransform* grid = self->height_grid;

    if (grid == 0)
    {
        return false;
    }

    height = lib_height_grid_sample(grid, (const LibVector4*)position);

    if (grid->out_of_range == 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Project a point to the screen.
 * @param screen Receives the screen position.
 * @param point Point in the world.
 */
static inline void project_point(FieldVec4A* screen, const FieldVec4A* point)
{
    const BattleState* state = g_battle;
    vu0_load_matrix(&state->app->screen_matrix);
    vu0_start_microprogram_vf5(point);
    vu0_wait_microprogram();
    vu0_read_vf6(screen);
}

/** Screen position in pixels and shifted depth, packed for a drawing packet. */
#define PACK_VERTEX(x, y, depth) ((depth) | ((s64)(s32)(16.0f * (x)) | (s64)(s32)(16.0f * (y)) << 16))

/**
 * @brief Draw the areas and the numbered points of the stage with their names, for debugging.
 * @param self Battle field.
 */
void draw_stage_areas(BattleStage* self)
{
    BattleIndexedData files;
    GsGifTag tag;
    FieldVec4A corners[5];
    LibPacketBuffer* packet = self->packet_buffer;
    resident_packet_rewind(packet);
    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, D_4FC550);
    init_flat_quad_tag(&tag);
    s16* data = (s16*)self->floor_sounds;
    s32 area_count = data[0];

    // The first area is never drawn.
    data += 6;

    if (area_count >= 2)
    {
        s32 last_area = area_count - 1;

        for (s32 i = 0; i < last_area; i++)
        {
            s32 outside = 0;

            for (s32 j = 0; j < 5; j++)
            {
                FieldVec4A place;

                if (j != 4)
                {
                    place.x = data[j % 2 * 2];
                    place.y = 0.0f;
                    place.z = data[j / 2 * 2 + 1];
                }
                else
                {
                    place.x = data[0] + (data[2] - data[0]) / 2;
                    place.y = 0.0f;
                    place.z = data[1] - (data[1] - data[3]) / 2;
                }

                place.w = 1.0f;
                float height;

                if (!sample_ground(self, &place, height))
                {
                    height = -10.0f;
                }
                else
                {
                    height -= 30.0f;
                }

                place.y = height;
                project_point(&corners[j], &place);

                float x = corners[j].x - 2048.0f;
                float y = corners[j].y - 2048.0f;

                if (x > 256.0f || x < -256.0f || y > 208.0f || y < -208.0f || corners[j].z < 0.0f)
                {
                    if (j != 4)
                    {
                        outside++;
                    }
                }
            }

            if (outside < 4)
            {
                char name[16];
                char text[128];
                u64* cursor = (u64*)resident_packet_reserve(packet, 3);
                *cursor++ = tag.tag;
                *cursor++ = tag.registers;
                *cursor++ = 0x24C;

                if (data[2] > data[0] && data[1] > data[3])
                {
                    *(u32*)cursor = 0x4058A0D0;
                    cursor++;
                }
                else
                {
                    *(u32*)cursor = 0x40D0A058;
                    cursor++;
                }

                *cursor++ = PACK_VERTEX(corners[0].x, corners[0].y, (u64)corners[0].z << 32);
                *cursor++ = PACK_VERTEX(corners[1].x, corners[1].y, (u64)corners[1].z << 32);
                *cursor++ = PACK_VERTEX(corners[2].x, corners[2].y, (u64)corners[2].z << 32);
                *cursor++ = PACK_VERTEX(corners[3].x, corners[3].y, (u64)corners[3].z << 32);
                resident_packet_align_cursor(packet, (u8*)cursor);
                s32 kind;

                for (kind = 0; D_3DDBF0[kind] != -1; kind++)
                {
                    if (data[4] == D_3DDBF0[kind])
                    {
                        strcpy(name, D_3DDC20[kind]);
                        break;
                    }
                }

                if (D_3DDBF0[kind] == -1)
                {
                    strcpy(name, D_3E1428);
                }

                sprintf(text, g_number_format_7, name, i);
                s32 width = g_screen_text->measure(text);
                g_screen_text->set_position((s32)(256.0f + corners[4].x - (float)(width / 2) - 2048.0f), (s32)(208.0f + corners[4].y - 2048.0f));
                g_screen_text->print(text);
            }

            data += 5;
        }
    }

    set_indexed_data(&files, (BattleIndexedDataBlock*)self->file);
    s16* data2 = (s16*)battle_get_indexed_entry((BattleIndexedData*)&files, 4);
    s32 point_count = *data2++;

    if (data2[3] != -1)
    {
        for (s32 i = 0; i < point_count; i++)
        {
            FieldVec4A place;
            FieldVec4A screen;
            char text[128];
            place.x = *data2++;
            place.z = *data2++;
            place.y = *(s8*)data2++ << 4;
            place.w = 1.0f;
            s32 number = (s16)*data2;
            data2 += 2;
            project_point(&screen, &place);

            float x = screen.x - 2048.0f;
            float y = screen.y - 2048.0f;

            if (!(x > 256.0f || x < -256.0f || y > 208.0f || y < -208.0f || screen.z < 0.0f))
            {
                u64* cursor = (u64*)resident_packet_reserve(packet, 3);
                u32 color = 0x80000000;
                u64 depth = (u64)0xFFFFFE << 32;
                *cursor++ = tag.tag;
                *cursor++ = tag.registers;
                color |= battle_random() % 0xFFFFFF;
                *cursor++ = 0x24C;
                *(u32*)cursor = color;
                cursor++;
                *cursor++ = PACK_VERTEX(screen.x, screen.y, depth);
                *cursor++ = PACK_VERTEX(8.0f + screen.x, screen.y, depth);
                *cursor++ = PACK_VERTEX(screen.x, 8.0f + screen.y, depth);
                *cursor++ = PACK_VERTEX(8.0f + screen.x, 8.0f + screen.y, depth);
                resident_packet_align_cursor(packet, (u8*)cursor);
                sprintf(text, g_seno_format, i, number);
                s32 width = g_screen_text->measure(text);
                g_screen_text->set_position((s32)(256.0f + screen.x - (float)(width / 2) - 2048.0f), (s32)(208.0f + (screen.y - 16.0f) - 2048.0f));
                g_screen_text->print(text);
            }
        }
    }

    resident_packet_submit(packet, 0);
}

/** @brief Advance the motion of the stage and fade its brightness. */
void BattleStage::update()
{
    if (is_ready != 0)
    {
        if (shape_lines != 0 && g_battle->status->phase >= 8)
        {
            if (shape_lines != 0)
            {
                lib_object_detach_owner(shape_lines);
                shape_lines->release();
                shape_lines = 0;
            }

            delete packet_buffer;
            packet_buffer = 0;
        }

        motion_player->advance(0, 0, 1.0f);
        float step = g_battle->frame_step;

        if (is_dimmed != 0)
        {
            FieldVec4A color = this->color;
            bool is_changing = false;
            color.x -= 0.015f * step;
            color.y -= 0.015f * step;
            color.z -= 0.015f * step;

            if (color.x < 0.5f)
            {
                color.x = 0.5f;
            }
            else
            {
                is_changing = true;
            }

            if (color.y < 0.5f)
            {
                color.y = 0.5f;
            }
            else
            {
                is_changing = true;
            }

            if (color.z < 0.5f)
            {
                color.z = 0.5f;
            }
            else
            {
                is_changing = true;
            }

            if (is_changing)
            {
                battle_effect_body_set_color((Battle270810Object6*)this, &color);
                u32 packed_color = clear_color;
                g_battle->app->display->set_clear_color(((float)(u32)(packed_color & 0xFF) * color.x),
                              ((float)(u32)((packed_color >> 8) & 0xFF) * color.y), ((float)(u32)((packed_color >> 0x10) & 0xFF) * color.z),
                              (packed_color >> 0x18) & 0xFF);
            }
        }
        else
        {
            FieldVec4A color = this->color;
            bool is_changing = false;
            color.x += 0.015f * step;
            color.y += 0.015f * step;
            color.z += 0.015f * step;

            if (color.x > 1.0f)
            {
                color.x = 1.0f;
            }
            else
            {
                is_changing = true;
            }

            if (color.y > 1.0f)
            {
                color.y = 1.0f;
            }
            else
            {
                is_changing = true;
            }

            if (color.z > 1.0f)
            {
                color.z = 1.0f;
            }
            else
            {
                is_changing = true;
            }

            if (is_changing)
            {
                battle_effect_body_set_color((Battle270810Object6*)this, &color);
                u32 packed_color = clear_color;
                g_battle->app->display->set_clear_color(((float)(u32)(packed_color & 0xFF) * color.x),
                              ((float)(u32)((packed_color >> 8) & 0xFF) * color.y), ((float)(u32)((packed_color >> 0x10) & 0xFF) * color.z),
                              (packed_color >> 0x18) & 0xFF);
            }
        }

        if (shape_lines != 0)
        {
            if (g_battle->app->shows_movement_shapes == 0)
            {
                shape_lines->visible = false;
            }
            else
            {
                shape_lines->visible = true;
            }
        }

        if (g_battle->app->shows_sound_info != 0)
        {
            draw_stage_areas(this);
        }

        if (sounds_stopped == 0 && g_battle->status->phase >= 8)
        {
            stop_stage_sounds(this);
        }

        if (model != 0)
        {
            LibTransform* root = sound_emitter;

            if (root != 0)
            {
                root->set_orientation((const LibVector4*)&rotation);
                sound_emitter->set_scale_vector((const LibVector4*)&model_scale);
                sound_emitter->set_translation_vector((const LibVector4*)&position);
            }
        }
    }
}

/**
 * @brief Ask for a dark battle field, or take the request back.
 *
 * The field gets bright again once every request has been taken back.
 *
 * @param is_dimmed Nonzero to darken it.
 */
void BattleStage::set_field_dimmed(s8 is_dimmed)
{
    if (!!is_dimmed)
    {
        this->is_dimmed = is_dimmed;
        dim_request_count++;
        return;
    }

    dim_request_count--;

    if (dim_request_count <= 0)
    {
        dim_request_count = 0;
        this->is_dimmed = is_dimmed;
    }
}

struct Battle265590Object2
{
    u8 unk00[0x190];
    Battle265590Object4* unk190;
};

struct Battle265590Object4
{
    s16 unk00;
    u8 unk02[0x8];
    s16 unk0a;
    u8 unk0c[1];
};

/**
 * @brief Find the footstep sound for the ground at a position.
 * @param self Stage.
 * @param position Position on the ground.
 * @return Sound of the first area that holds the position, or the default sound of the stage.
 */
s32 get_footstep_sound(Battle265590Object2* self, FieldVec4A* position)
{
    const s16* areas = (const s16*)self->unk190;
    s16 count = areas[0];
    s32 sound = areas[5];
    areas += 6;

    if (count > 1)
    {
        s16 x = position->x;
        s16 y = position->z;

        for (s32 i = 0; i < count - 1; i++)
        {
            if (x >= areas[0] && y <= areas[1] && x <= areas[2] && y >= areas[3])
            {
                sound = areas[4];
                break;
            }

            areas += 5;
        }
    }

    return sound;
}

struct Battle265660Object3
{
    float unk00;
};

/**
 * @brief Read the height of the ground at a position.
 * @param position Position to test.
 * @param height Receives the height, or 0 without a height grid.
 * @return 1 if the position lies on the height grid, otherwise 0.
 */
u8 BattleStage::sample_ground_height(void* position, Battle265660Object3* height)
{
    height->unk00 = 0.0f;
    LibHeightGridTransform* grid = height_grid;

    if (grid == 0)
    {
        return 0;
    }

    height->unk00 = lib_height_grid_sample(grid, (LibVector4*)position);
    return grid->out_of_range == 0;
}

struct Battle2656C0Object4
{
    u8 unk00[0xC];
};

struct Battle2656C0Object
{
    Battle2656C0Object4 unk00[1];
};

struct Battle2656C0Object2
{
    float unk00;
    u8 unk04[0x4];
    float unk08;
};

/**
 * @brief Take the limits of the stage from the two marker nodes of its model.
 */
void BattleStage::read_stage_limits()
{
    float min_x;
    float unset_min_x;
    float min_z;
    float unset_min_z;
    float max_x;
    float unset_max_x;
    float max_z;
    float unset_max_z;
    void* model;
    s32 i;
    max_z = unset_max_z;
    min_z = unset_min_z;
    max_x = unset_max_x;
    min_x = unset_min_x;
    model = (void*)(s32)this->model;

    for (i = 0; i < 2; i++)
    {
        s32 entry = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)(((s32)((Battle2656C0Object*)g_gnd_top_text) + i * 0xC)));
        Battle2656C0Object2* corner = (Battle2656C0Object2*)(entry + 0x20);
        Battle2656C0Object2* corner_copy = corner;

        if (entry != 0)
        {
            if (i == 0)
            {
                min_x = corner->unk00;
                max_z = corner_copy->unk08;
            }
            else
            {
                max_x = corner->unk00;
                min_z = corner_copy->unk08;
            }
        }

        if (entry == 0)
        {
            debug_report_error(455, g_field_cpp_name, 0x186CB, 0, 0, 0, 0);
            debug_show_errors(g_display);
        }
    }

    this->min_x = min_x;
    this->max_x = max_x;
    this->min_z = min_z;
    this->max_z = max_z;
}

struct Battle265780Object5
{
    u8 unk00[0x50];
    BattleScene* unk50;
    u8 unk54[0x84];
    u8 unkd8[64];
    u8 unk118[0x8C];
    s32 unk1a4;
    s32 unk1a8;
};

struct Battle265780Object4
{
    u8 unk00;
    u8 unk01[0x7];
    s32 unk08;
    Battle265780Object10* unk0c;
};

struct Battle265780Object7
{
    Battle265780Object4 unk00[1];
};

struct Battle265780Object10
{
    u8 unk00[0xF];
    u8 unk0f;
};

struct Battle265780Object6
{
    u8 unk00[0x20];
};

/**
 * @brief Collect the parts of the stage model that can bend and those that can move up and down.
 * @param self Stage.
 */
void collect_moving_stage_parts(Battle265780Object5* self)
{
    Battle265780Object6 name;
    BattleScene* model = self->unk50;
    s32* bend_part = (s32*)self->unkd8;
    s32* up_down_part = (s32*)self->unk118;
    s32 bend_count = 0;
    s32 up_down_count = 0;
    s32 entry_count = model->header->count;

    for (s32 i = 0; i < entry_count; i++)
    {
        lib_copy_entry_name(model, i, (char*)&name);
        Battle265780Object4* entry = &((Battle265780Object7*)model->entries)->unk00[i];
        s32 kind = entry->unk0c->unk0f;

        if (entry->unk00 == 0)
        {
            if (kind == 1 || kind == 8)
            {
                if (lib_compare_bounded_strings((const char*)&name, g_bend_text, 4) == 0)
                {
                    if (bend_count >= 16)
                    {
                        debug_report_error(397, g_field_cpp_name, 0x186CC, 0, 0, 0, 0);
                        debug_show_errors(g_display);
                    }

                    bend_count++;
                    *bend_part = ((Battle265780Object7*)model->entries)->unk00[i].unk08;
                    bend_part++;
                }
                else if (lib_compare_bounded_strings((const char*)&name, g_updn_text, 4) == 0)
                {
                    if (up_down_count >= 24)
                    {
                        debug_report_error(408, g_field_cpp_name, 0x186CD, 0, 0, 0, 0);
                        debug_show_errors(g_display);
                    }

                    up_down_count++;
                    *up_down_part = ((Battle265780Object7*)model->entries)->unk00[i].unk08;
                    up_down_part++;
                }
            }
        }
    }

    self->unk1a4 = bend_count;
    self->unk1a8 = up_down_count;
}

struct Battle2658E0Object6
{
    s16 unk00;
    s16 unk02;
    s8 unk04;
    s8 unk05;
    s16 unk06;
    s16 unk08;
};

struct Battle2658E0Object
{
    Battle2658E0Object6 unk00[1];
};

struct Battle2658E0Object5
{
    u8 unk00[0x198];
    Battle2658E0Object2* unk198;
    s32* unk19c;
    s32 unk1a0;
};

struct Battle2658E0Object7
{
    u8 unk00[0x210];
};

struct Battle2658E0Object2
{
    Battle2658E0Object7 unk00[1];
};

class Battle2658E0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C(float value0, float value1, float value2);
};

/**
 * @brief Create the emitters for the background sounds of the stage and start the sounds.
 * @param self Stage.
 * @param sound_data Number of sounds, then position, volume, sound and pitch of each.
 */
void start_stage_sounds(Battle2658E0Object5* self, Battle2658E0Object* sound_data)
{
    const s16* values = (const s16*)sound_data;
    s32 count = *values++;

    if (values[3] != -1)
    {
        self->unk1a0 = count;
        Battle2658E0Object2* emitters =
            (Battle2658E0Object2*)func_00147180((s32) operator new[](count * 0x210 + 0x10, 337, g_field_cpp_name), func_4DAD90, func_4DAC70, 0x210, count);
        s32* sounds = new (338, g_field_cpp_name) s32[count];
        self->unk198 = emitters;
        self->unk19c = sounds;

        for (s32 i = 0; i < count; i++)
        {
            const s8* height;
            float x = values[0];
            height = (const s8*)values + 4;
            float z = values[1];
            s32 y = *height * 0x10;
            s32 volume = height[1];
            s32 sound = values[3];
            s32 pitch = values[4];
            values += 5;
            ((Battle2658E0Object4*)&emitters->unk00[i])->func_slot1C(x, y, z);
            sounds[i] = resident_sound_play_at(g_sound, sound, (LibTransform*)&emitters->unk00[i], 0, 0x2D, volume, pitch);
        }
    }
}

class Battle265A50Object3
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
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x190];
    LibHeightGrid* unk250;
};

struct Battle265A50Object2
{
    s16 unk00;
};

struct Battle265A50Object6
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x8];
};

/**
 * @brief Find the highest and the lowest point of the ground.
 *
 * The y axis points down, so the highest point has the smallest value.
 *
 * @param self Stage.
 */
void measure_stage_heights(BattleStage* self)
{
    FieldVec4A origin;
    Battle265A50Object6 scales;
    s32 count;
    Battle265A50Object2* sample;
    s32 index = 0;
    s32 min_sample = 0x7FFE;
    s32 max_sample = -0x7FFF;
    LibHeightGrid* grid = ((Battle265A50Object3*)self->height_grid)->unk250;
    sample = (Battle265A50Object2*)grid->heights;
    count = grid->stride * grid->rows;

    while (index < count)
    {
        s16 height = sample->unk00;

        if (height != 0x7FFF)
        {
            if (height < (s16)min_sample)
            {
                min_sample = height;
            }

            s16 next_height = sample->unk00;

            if ((s16)max_sample < next_height)
            {
                max_sample = next_height;
            }
        }

        index++;
        sample++;
    }

    Battle265A50Object3* transform = (Battle265A50Object3*)self->height_grid;

    if (transform->unk61 == 0)
    {
        transform->func_slot60();
    }

    Battle265A50Object3* origin_transform = (Battle265A50Object3*)self->height_grid;
    origin.x = origin_transform->unk9c;
    origin.y = origin_transform->unkac;
    origin.z = origin_transform->unkbc;
    origin.w = 1.0f;
    vu0_start_microprogram_7f0_rows(((Battle265A50Object3*)self->height_grid)->unk90);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);

    self->ground_top = origin.y + min_sample * scales.unk04;
    self->ground_bottom = origin.y + max_sample * scales.unk04;
    g_ground_top = self->ground_top;

    float high;
    float low;
    low = self->ground_bottom;
    high = self->ground_top;
    BattleState* battle = g_battle;
    battle->ground_y = high;
    battle->ground_max_y = low;
}

struct Battle265BD0Object5
{
    u8 unk00[0x50];
    void* unk50;

    void* get_unk50() const
    {
        return unk50;
    }

    u8 unk54[0x124];
    void* unk178;
    BattleMotionPlayer* unk17c;
    Battle265BD0Object8* unk180;
    Battle265BD0Object2* unk184;
    FieldShapeResource* unk188;
    s32 unk18c;
    s32 unk190;
    s32 unk194;
    u8 unk198[0x14];
    u32 unk1ac;
    u8 unk1b0[0x24];
    s32 unk1d4;
    BattleShapeLines* unk1d8;
};

class Battle265BD0Object6
{
public:
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);
};

struct Battle265BD0Object2
{
    u8 unk00[0x94];
    s32 unk94;
};

struct Battle265BD0Object8
{
    s32 unk00;
    s32 unk04;
    LibListSentinel* unk08;
    u8 unk0c[0x90];
    float unk9c;
    u8 unka0[0x10];
    u8 unkb0[48];
    void* unke0;
    u8 unke4[0xC];
    void* unkf0;
    u8 unkf4[0x20];
    float unk114;
    u8 unk118;
    u8 unk119[0x5];
    s8 unk11e;
    u8 unk11f[0xEB];
    s8 unk20a;
    u8 unk20d;
    u8 unk20c_old[0x4];
};

u8 create_battle_model(BattleStage* self, void* object, void* object2, LibLightList* object3, void* object4, Battle270B40Object6* object5, u8 value,
                       s32 value2, u8 value3);

s32 func_004A0470(void* object0, s32 value1);

/**
 * @brief Give a motion new motion data and let it animate a model.
 * @param self Motion.
 * @param data Motion data, or 0 to keep the current data.
 * @param model Model to animate.
 */
static inline void set_motion_data(Battle265BD0Object8* self, s32 data, void* model)
{
    if (data != 0)
    {
        if (self->unkf0 != 0)
        {
            lib_animation_release_channels((LibAnimation*)self->unkb0);
            operator delete[](self->unkf0);
        }

        self->unk11e = 0;

        if (self->unk118 == 0)
        {
            operator delete(self->unke0);
        }

        self->unk118 = 1;
        self->unke0 = (void*)data;

        u8 is_bound = ((BattleMotion*)self)->bind_model((LibEntryManager*)model);

        if (is_bound)
        {
            self->unk9c = self->unk114;
        }
    }
}

/**
 * @brief Build the stage from its file: model, ground collision, height grid, motion, sounds and limits.
 * @param self Stage.
 * @param file Loaded stage file.
 * @param display Display the stage is drawn on.
 * @param update_list Update list for the model.
 * @param lights Lights of the scene.
 * @param display_manager Display manager.
 * @param renderer Renderer the parts are added to.
 */
void func_0026D350(Battle265BD0Object5* self, s32 file, s32 display, s32 update_list, s32 lights, s32 display_manager, Battle265BD0Object6* renderer)
{
    BattleIndexedData entries;
    self->unk18c = file;
    set_indexed_data(&entries, (BattleIndexedDataBlock*)file);
    u32 clear_color = get_indexed_entry_header(&entries, 0);
    g_battle->app->display->set_clear_color(clear_color & 0xFF, (clear_color >> 8) & 0xFF, (clear_color >> 0x10) & 0xFF, (clear_color >> 0x18) & 0xFF);
    self->unk1ac = clear_color;
    load_model_data((Battle270F90Object2*)self, (void*)battle_get_indexed_entry(&entries, 0), 1);
    create_battle_model((BattleStage*)self, (void*)display, (void*)update_list, (LibLightList*)lights, (void*)display_manager,
                        (Battle270B40Object6*)renderer, 0, 0, 0);
    g_battle->app->unk100 = renderer->unk04;
    Battle265BD0Object2* pass = (Battle265BD0Object2*)operator new(0xB0, 192, g_field_cpp_name);

    if (pass != 0)
    {
        pass = (Battle265BD0Object2*)func_00201DF0((Battle1F8D00Object2*)pass);
    }

    pass->unk94 = display;
    renderer->func_slot24((s32)pass, -1);
    self->unk184 = pass;
    void* model = self->get_unk50();
    s32 ground = func_004A0980(model);
    self->unk194 = ground;
    s32 ground_count = 0;

    while (ground != 0)
    {
        ground_count++;
        ground = func_004A0470(model, ground);
    }

    if (ground_count == 0 || ground_count > 1)
    {
        debug_report_error(212, g_field_cpp_name, 0x186A0, ground_count, 0, 0, 0);
        debug_show_errors(g_display);
    }

    measure_stage_heights((BattleStage*)self);
    self->unk188 = new (224, g_field_cpp_name) FieldShapeResource;

    u8 is_bound = bind_shape_resource(self->unk188, (void*)battle_get_indexed_entry(&entries, 1));

    if (!is_bound)
    {
        debug_report_error(230, g_field_cpp_name, 0x186A8, 0, 0, 0, 0);
        debug_show_errors(g_display);
    }

    if (*(u8*)self->unk188->data != 2)
    {
        debug_report_error(237, g_field_cpp_name, 0x186AB, 0, 0, 0, 0);
        debug_show_errors(g_display);
    }

    bind_shape_transforms(self->unk188, (LibScene*)self->get_unk50());
    self->unk1d8 = new (248, g_field_cpp_name) BattleShapeLines(self->unk188);
    battle_show_shape_lines(self->unk1d8);
    void* motion_model = self->get_unk50();
    set_motion_data(self->unk180, battle_get_indexed_entry(&entries, 2), motion_model);
    ((BattleStage*)self)->motion_player->start_motion(((BattleStage*)self)->motion, 1, 0, 0.0f);
    self->unk180->unk20a = 1;
    start_stage_sounds((Battle2658E0Object5*)self, (Battle2658E0Object*)(void*)battle_get_indexed_entry(&entries, 4));
    self->unk190 = battle_get_indexed_entry(&entries, 3);
    collect_moving_stage_parts((Battle265780Object5*)self);
    void* modifier = operator new(0x40, 267, g_field_cpp_name);

    if (modifier != 0)
    {
        modifier = (void*)func_003AC6F0((Battle3B1BB0Object7*)modifier);
    }

    self->unk178 = modifier;
    g_battle->app->effects->add_without_leak_check(self->unk178, 1, 2);
    ((BattleStage*)self)->read_stage_limits();
    self->unk1d4 = battle_get_indexed_entry(&entries, 5);
}

struct Battle265F20Object3Base
{
    u8 unk00[0xC];
};

/** Ground of a stage, with its virtual table pointer at 0x0C. */
class Battle265F20Object3 : public Battle265F20Object3Base
{
public:
    virtual ~Battle265F20Object3();
};

// TODO: only matches with this inline depth; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)
/** @brief Free the motion, the ground and the file of the stage, then destroy the object. */
BattleStage::~BattleStage()
{
    operator delete(motion_player);
    motion_player = 0;
    delete motion;
    motion = 0;

    if (clear_pass != 0)
    {
        clear_pass->destroy();
        clear_pass = 0;
    }

    delete (Battle265F20Object3*)ground;
    ground = 0;
    operator delete(file);
    file = 0;
    FlushCache(0);
}
#pragma pop

/** @brief Construct the battle field and make it the ground that everything stands on. */
BattleStage::BattleStage()
{
    s32* bending_part = bending_parts;

    for (s32 i = 0; i < 16; i++)
    {
        *bending_part++ = 0;
    }

    s32* up_down_part = up_down_parts;

    for (s32 i = 0; i < 24; i++)
    {
        *up_down_part++ = 0;
    }

    // TODO: This should be a plain new, but only the separate allocation matches. My guess is that the class had another
    // constructor.
    BattleMotionPlayer* new_motion_set;

    if ((new_motion_set = (BattleMotionPlayer*)operator new(sizeof(BattleMotionPlayer), 77, g_field_cpp_name)) != 0)
    {
        new_motion_set->start();
    }

    motion_player = new_motion_set;
    motion = new (78, g_field_cpp_name) BattleMotion;
    height_grid = 0;
    D_1B6228 = 4;
    g_screen_step_enabled = 1;
    g_screen_step = 4;
    g_shadow_model_ground = this;
    g_particle_step_ground = this;
    g_battle_ground = this;
    g_ground_top = 0.0f;
    g_grid_collider = &g_battle_grid_collider;
    g_link_ground = this;
    clear_pass = 0;
    sound_emitters = 0;
    sound_handles = 0;
    is_ready = 0;
    is_dimmed = 0;
    dim_request_count = 0;
    ground = 0;
    sounds_stopped = 0;
    sound_count = 0;
    ground_top = 0.0f;
    ground_bottom = 0.0f;
    shape_lines = 0;
    packet_buffer = new (120, g_field_cpp_name) LibPacketBuffer(0x280);
    FlushCache(0);
}
