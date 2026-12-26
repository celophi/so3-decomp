#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/animation_kernel.h"
#include "overlays/3253-00/characters/animation_manager.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/battle_field_modifier.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Destroy the current stage.
 * @param self Stage holder.
 */
void destroy_current_stage(BattleStageHolder* self)
{
    BattleStage* stage = self->stage;

    if (stage != 0)
    {
        lib_object_detach_owner(stage);
        self->stage->destroy();
        self->stage = 0;
    }
}

struct Battle265080ObjectBase
{
    u8 unk00[0x10];
};

class Battle265080Object : public Battle265080ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);

    u8 unk14[0x64];
    s32 unk78;
};

/**
 * @brief Add the stage to the update list of the holder and remember it as the current one.
 * @param self Stage holder.
 * @param stage New stage.
 */
void set_current_stage(Battle265080Object* self, s32 stage)
{
    self->func_slot24(stage, -1);
    self->unk78 = stage;
}

/**
 * @brief Construct a stage holder without a stage.
 * @param memory Object to construct.
 * @return The object.
 */
void* construct_stage_holder(void* memory)
{
    N59Receiver78_0025DFE0* holder = (N59Receiver78_0025DFE0*)memory;
    func_4D9140(memory);
    holder->vtable = D_157590;
    holder->unk78 = 0;
    return memory;
}

class BattleActor;
struct BattleIndexedData;
struct ResidentSoundEmitter;

struct BattleIndexedDataBlock;
struct BattlePartSet;

struct Battle1F8D00Object2;
struct Battle265100Object;
struct Battle265100Object2;
struct Battle265100Object3;
class Battle2651E0Object2;
struct Battle265590Object4;
struct Battle265780Object10;
struct Battle265780Object3;
struct Battle265780Object7;
struct Battle265780Object8;
struct Battle2658E0Object2;
struct Battle2658E0Object3;
struct Battle265A50Object;
class Battle265A50Object3;
struct Battle265BD0Object2;
class Battle265BD0Object4;
struct Battle265BD0Object8;
class Battle265F20Object;
class Battle265F20Object2;
class Battle265F20Object3;
struct Battle266080Object;
class Battle270B40Object4;
class Battle270B40Object6;
struct Battle2B0140Object3;
class Battle2B1410Object;
struct Battle3B1BB0Object7;

extern u8 D_15EED0[];
extern u8 D_15EEE0[];
extern u8 D_15EF90[];
extern u8 D_15A640[];
extern u8 D_15A64C[];
extern u8 D_1B60D8[8];
extern s16 D_1B60E0[4];
extern s8 D_1B6228;
extern u8 D_1B64A0[4];
extern float D_3DDBC0[];
extern u8 D_3DDBD0[];
extern u8 D_3E1458[];
extern u8 D_3E1460[];
extern u8 func_4DAC70[];
extern u8 func_4DAD90[];

void* func_00201DF0(Battle1F8D00Object2* self);

s32 func_004A0980(void* object0);

s32 func_004DAAB0(void* object0, void* object1, s32 value2);

struct Battle265100Object3
{
    u8 unk00[0x198];
    Battle265100Object* unk198;
    Battle265100Object2* unk19c;
    s32 unk1a0;
    u8 unk1a4[0xC];
    s8 unk1b0;
};

struct Battle265100Object4
{
    u8 unk00[0x210];
};

struct Battle265100Object
{
    Battle265100Object4 unk00[1];
};

struct Battle265100Object2
{
    s32 unk00[1];
};

/**
 * @brief Fade out the background sounds of the stage and free their emitters.
 * @param self Stage.
 */
void stop_stage_sounds(Battle265100Object3* self)
{
    Battle265100Object* emitter = self->unk198;
    Battle265100Object2* sound = self->unk19c;

    for (s32 i = 0; i < self->unk1a0; i++, emitter++, sound++)
    {
        if (sound->unk00[0] != -1)
        {
            resident_sound_iclear_target(g_sound, (ResidentSoundEmitter*)emitter);
            resident_sound_stop(g_sound, sound->unk00[0], (s32) * (float*)&g_battle->status->end_fade_time + 10);
        }
    }

    func_00146E80((s32)self->unk198, func_4DAC70);
    self->unk198 = 0;
    operator delete[](self->unk19c);
    self->unk19c = 0;
    self->unk1b0 = 1;
}

struct Battle2651E0Object3
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    s32 unk50;
    u8 unk54[0x8];
    Battle2651E0Object2* unk58;
    u8 unk60[16];
    u8 unk70[32];
    u8 unk90[236];
    BattlePartSet* unk17c;
    u8 unk180[0x2C];
    u32 unk1ac;
    u8 unk1b0;
    u8 unk1b1[0x1F];
    float unk1d0;
    float unk1d4;
    float unk1d8;
    u8 unk1dc[0x4];
    float unk1e0;
    u8 unk1f0;
    u8 unk1f1;
    u8 unk1e6_old[0x1A];
};

struct Battle2651E0Object
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x38];
    float unk54;

    float get_unk54() const
    {
        return unk54;
    }

    u8 unk58[0x10];
    BattleStatus* unk68;
};

class Battle2651E0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(s32 value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(s32 value0);
};

void func_004F6F40(void* object0, u32 value1, u32 value2, u32 value3, u32 value4);

/**
 * @brief Update the model of the battle field and fade its brightness.
 * @param self Battle field.
 */
void update_battle_field(Battle2651E0Object3* self)
{
    FieldVec4A color;
    FieldVec4A old_color;

    if (self->unk1f0 != 0)
    {
        advance_motion(self->unk17c, 0, 0, 1.0f);

        if (self->unk1f1 != 0)
        {
            self->unk1e0 -= 0.015f * (float)((Battle2651E0Object*)g_battle)->unk54;

            if (self->unk1e0 < 0.5f)
            {
                self->unk1e0 = 0.5f;
            }
        }
        else
        {
            self->unk1e0 += 0.015f * (float)((Battle2651E0Object*)g_battle)->unk54;

            if (!(self->unk1e0 <= 1.0f))
            {
                self->unk1e0 = 1.0f;
            }
        }

        color.x = self->unk1d0 * self->unk1e0;
        color.y = self->unk1d4 * self->unk1e0;
        color.z = self->unk1d8 * self->unk1e0;
        color.w = 1.0f;
        old_color = self->unk40;

        if (color.x != old_color.x || color.y != old_color.y || color.z != old_color.z)
        {
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&color);
            u32 clear_color = self->unk1ac;
            s32 red = clear_color & 0xFF;
            float brightness = self->unk1e0;
            func_004F6F40(((Battle2651E0Object*)g_battle)->unk18->display, (u32)((float)(u32)red * brightness),
                          (u32)((float)(u32)((clear_color >> 8) & 0xFF) * brightness), (u32)((float)(u32)((clear_color >> 0x10) & 0xFF) * brightness),
                          (clear_color >> 0x18) & 0xFF);
        }

        if (self->unk1b0 == 0 && ((Battle2651E0Object*)g_battle)->unk68->phase >= 8)
        {
            stop_stage_sounds((Battle265100Object3*)self);
        }

        if (self->unk50 != 0)
        {
            Battle2651E0Object2* root = self->unk58;

            if (root != 0)
            {
                root->func_slot34((s32)self->unk90);
                self->unk58->func_slot44((s32)self->unk70);
                self->unk58->func_slot20((s32)self->unk60);
            }
        }
    }
}

/**
 * @brief Ask for a dark battle field, or take the request back.
 *
 * The field gets bright again once every request has been taken back.
 *
 * @param self Battle field.
 * @param is_dimmed Nonzero to darken it.
 */
void set_field_dimmed(BattleStage* self, s8 is_dimmed)
{
    if (!!is_dimmed)
    {
        self->is_dimmed = is_dimmed;
        self->dim_request_count++;
        return;
    }

    self->dim_request_count--;

    if (self->dim_request_count <= 0)
    {
        self->dim_request_count = 0;
        self->is_dimmed = is_dimmed;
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
 * @param self Stage.
 * @param position Position to test.
 * @param height Receives the height, or 0 without a height grid.
 * @return 1 if the position lies on the height grid, otherwise 0.
 */
u8 battle_sample_ground_height(BattleStage* self, void* position, Battle265660Object3* height)
{
    height->unk00 = 0.0f;
    LibHeightGridTransform* grid = self->height_grid;

    if (grid == 0)
    {
        return 0;
    }

    height->unk00 = lib_height_grid_sample(grid, (LibVector4*)position);
    return grid->out_of_range == 0;
}

struct Battle2656C0Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x160];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
};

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
 * @param self Stage.
 */
void read_stage_limits(Battle2656C0Object3* self)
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
    model = (void*)self->unk50;

    for (i = 0; i < 2; i++)
    {
        s32 entry = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)(((s32)((Battle2656C0Object*)D_3DDBD0) + i * 0xC)));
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
    }

    self->unk1b4 = min_x;
    self->unk1b8 = max_x;
    self->unk1bc = min_z;
    self->unk1c0 = max_z;
}

struct Battle265780Object5
{
    u8 unk00[0x50];
    Battle265780Object3* unk50;
    u8 unk54[0x84];
    u8 unkd8[64];
    u8 unk118[0x90];
    s32 unk1a4;
    s32 unk1a8;
};

struct Battle265780Object3
{
    u8 unk00[0x18];
    Battle265780Object7* unk18;
    u8 unk1c[0x4];
    Battle265780Object8* unk20;
};

struct Battle265780Object8
{
    u8 unk00[0x4];
    s32 unk04;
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
    Battle265780Object3* model = self->unk50;
    s32* bend_part = (s32*)self->unkd8;
    s32* up_down_part = (s32*)self->unk118;
    s32 bend_count = 0;
    s32 up_down_count = 0;
    s32 entry_count = model->unk20->unk04;

    for (s32 i = 0; i < entry_count; i++)
    {
        lib_copy_entry_name((LibEntryManager*)model, i, (char*)&name);
        Battle265780Object4* entry = &model->unk18->unk00[i];
        s32 kind = entry->unk0c->unk0f;

        if (entry->unk00 == 0)
        {
            if (kind == 1 || kind == 8)
            {
                if (func_004DAAB0(&name, D_3E1458, 4) == 0)
                {
                    bend_count++;
                    *bend_part = model->unk18->unk00[i].unk08;
                    bend_part++;
                }
                else if (func_004DAAB0(&name, D_3E1460, 4) == 0)
                {
                    up_down_count++;
                    *up_down_part = model->unk18->unk00[i].unk08;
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
    Battle2658E0Object3* unk19c;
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

struct Battle2658E0Object3
{
    s32 unk00[1];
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
            (Battle2658E0Object2*)func_00147180((s32) operator new[](count * 0x210 + 0x10, 337, D_3E1448), func_4DAD90, func_4DAC70, 0x210, count);
        Battle2658E0Object3* sounds = (Battle2658E0Object3*)operator new[](count * 4, 338, D_3E1448);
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
            sounds->unk00[i] = resident_sound_play_at(g_sound, sound, (ResidentSoundEmitter*)&emitters->unk00[i], 0, 0x2D, volume, pitch);
        }
    }
}

struct Battle265A50Object5
{
    u8 unk00[0x194];
    Battle265A50Object3* unk194;
    u8 unk198[0x2C];
    float unk1e4;
    float unk1e8;
};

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
    Battle265A50Object* unk250;
};

struct Battle265A50Object
{
    u8 unk00[0x8];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x10];
    u8 unk20[1];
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
void measure_stage_heights(Battle265A50Object5* self)
{
    FieldVec4A origin;
    Battle265A50Object6 scales;
    s32 count;
    Battle265A50Object2* sample;
    s32 index = 0;
    s32 min_sample = 0x7FFE;
    s32 max_sample = -0x7FFF;
    Battle265A50Object* grid = self->unk194->unk250;
    sample = (Battle265A50Object2*)grid->unk20;
    count = grid->unk08 * grid->unk0c;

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

    Battle265A50Object3* transform = self->unk194;

    if (transform->unk61 == 0)
    {
        transform->func_slot60();
    }

    Battle265A50Object3* origin_transform = self->unk194;
    origin.x = origin_transform->unk9c;
    origin.y = origin_transform->unkac;
    origin.z = origin_transform->unkbc;
    origin.w = 1.0f;
    vu0_start_microprogram_7f0_rows(self->unk194->unk90);
    vu0_wait_microprogram();
    vu0_read_vf6(&scales);

    self->unk1e4 = origin.y + min_sample * scales.unk04;
    self->unk1e8 = origin.y + max_sample * scales.unk04;
    g_ground_top = self->unk1e4;

    float high;
    float low;
    low = self->unk1e8;
    high = self->unk1e4;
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
    BattlePartSet* unk17c;
    Battle265BD0Object8* unk180;
    Battle265BD0Object2* unk184;
    FieldShapeResource* unk188;
    s32 unk18c;
    s32 unk190;
    s32 unk194;
    u8 unk198[0x14];
    u32 unk1ac;
    u8 unk1b0[0x24];
    s32 unk1f4;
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
    Battle265BD0Object4* unk08;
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

class Battle265BD0Object4
{
public:
    u8 unk00[0xC];

    virtual void func_slot08(s32 value0);
};

struct Battle265BD0Object7
{
    u8 unk00[0x8];
};

void func_004F6F40(void* object0, u32 value1, u32 value2, u32 value3, u32 value4);

u8 create_battle_model(Battle270B40Object4* self, void* object, void* object2, LibLightList* object3, void* object4, Battle270B40Object6* object5, u8 value,
                       s32 value2, u8 value3);

void* func_00100E70(s32 size, s32 line, const char* file);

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
    Battle265BD0Object7 entries;
    Battle265BD0Object8* body_part;
    s32 is_bound;
    self->unk18c = file;
    set_indexed_data((CachedDescriptorF2520*)&entries, (BattleIndexedDataBlock*)file);
    u32 clear_color = get_indexed_entry_header((BattleIndexedData*)&entries, 0);
    func_004F6F40(g_battle->app->display, clear_color & 0xFF, (clear_color >> 8) & 0xFF, (clear_color >> 0x10) & 0xFF, (clear_color >> 0x18) & 0xFF);
    self->unk1ac = clear_color;
    load_model_data((Battle270F90Object2*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)&entries, 0), 1);
    create_battle_model((Battle270B40Object4*)self, (void*)display, (void*)update_list, (LibLightList*)lights, (void*)display_manager,
                        (Battle270B40Object6*)renderer, 0, 0, 0);
    g_battle->app->unk100 = renderer->unk04;
    Battle265BD0Object2* pass = (Battle265BD0Object2*)func_00100E70(0xB0, 192, D_3E1448);

    if (pass != 0)
    {
        pass = (Battle265BD0Object2*)func_00201DF0((Battle1F8D00Object2*)pass);
    }

    pass->unk94 = display;
    renderer->func_slot24((s32)pass, -1);
    self->unk184 = pass;
    self->unk194 = func_004A0980(self->get_unk50());
    measure_stage_heights((Battle265A50Object5*)self);
    self->unk188 = new (224, D_3E1448) FieldShapeResource;
    func_0046E860(self->unk188, (void*)battle_get_indexed_entry((BattleIndexedData*)&entries, 1));
    func_0046E760(self->unk188, self->get_unk50());
    void* model = self->get_unk50();
    s32 motion = battle_get_indexed_entry((BattleIndexedData*)&entries, 2);
    body_part = self->unk180;

    if (motion != 0)
    {
        if (body_part->unkf0 != 0)
        {
            func_0048DD00(body_part->unkb0);
            func_00100CB0(body_part->unkf0);
        }

        body_part->unk11e = 0;

        if (body_part->unk118 == 0)
        {
            func_00100D60(body_part->unke0);
        }

        body_part->unk118 = 1;
        body_part->unke0 = (void*)motion;

        if (model == 0)
        {
            is_bound = 0;
        }
        else if (body_part == 0)
        {
            is_bound = 0;
        }
        else
        {
            if (body_part->unk20d != 0)
            {
                Battle265BD0Object4* old_track = body_part->unk08;

                if (old_track != 0)
                {
                    old_track->func_slot08(1);
                }

                body_part->unk08 = 0;
                func_0048DBF0((s32)body_part->unkb0);
            }

            s32 bound = func_002B5070(body_part->unkb0, model);
            body_part->unk00 = (s32)model;
            body_part->unk04 = func_004A0B70(model, D_3E1BF8);
            is_bound = bound & 0xFF & 0xFF;
            body_part->unk20d = 1;
        }

        if (is_bound != 0)
        {
            body_part->unk9c = body_part->unk114;
        }
    }

    start_blended_motion(self->unk17c, self->unk180, 1, 0, 0.0f);
    self->unk180->unk20a = 1;
    start_stage_sounds((Battle2658E0Object5*)self, (Battle2658E0Object*)(void*)battle_get_indexed_entry((BattleIndexedData*)&entries, 4));
    self->unk190 = battle_get_indexed_entry((BattleIndexedData*)&entries, 3);
    collect_moving_stage_parts((Battle265780Object5*)self);
    void* modifier = func_00100E70(0x40, 267, D_3E1448);

    if (modifier != 0)
    {
        modifier = (void*)func_003AC6F0((Battle3B1BB0Object7*)modifier);
    }

    self->unk178 = modifier;
    battle_add_effect_entry(g_battle->app->effects, self->unk178, 1, 2);
    read_stage_limits((Battle2656C0Object3*)self);
    self->unk1f4 = battle_get_indexed_entry((BattleIndexedData*)&entries, 5);
}

struct Battle265F20Object4
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0xA4];
    void* unk17c;
    Battle265F20Object* unk180;
    Battle265F20Object2* unk184;
    Battle265F20Object3* unk188;
    void* unk18c;
};

struct Battle265F20ObjectBase
{
    u8 unk00[0x210];
};

class Battle265F20Object : public Battle265F20ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle265F20Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle265F20Object3Base
{
    u8 unk00[0xC];
};

class Battle265F20Object3 : public Battle265F20Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Free the motion, the ground and the file of the stage, then destroy the object.
 * @param self Stage, or null.
 * @param should_free Positive to free the object as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_battle_field(Battle265F20Object4* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EF90;
        self->unkd0 = (s32)D_15A640;
        self->unkd4 = (s32)D_15A64C;
        operator delete(self->unk17c);
        self->unk17c = 0;
        Battle265F20Object* body_part = self->unk180;

        if (body_part != 0)
        {
            body_part->func_slot08(1);
        }

        self->unk180 = 0;
        Battle265F20Object2* pass = self->unk184;

        if (pass != 0)
        {
            pass->func_slot10();
            self->unk184 = 0;
        }

        Battle265F20Object3* ground = self->unk188;

        if (ground != 0)
        {
            ground->func_slot08(1);
        }

        self->unk188 = 0;
        operator delete(self->unk18c);
        self->unk18c = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15F5F0;
            release_battle_model((BattleModelObject*)self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15EEF0;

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
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle266080Object2Base
{
    s32 unk00;
    u8 unk04[0xCC];
};

struct Battle266080Object2Based0
{
    s32 unkd0;
};

struct Battle266080Object2Based4
{
    s32 unkd4;
    s32 unkd8[16];
    s32 unk118[25];
    Battle266080Object* unk17c;
    s32 unk180;
    s32 unk184;
    s32 unk188;
    u8 unk18c[0x8];
    s32 unk194;
    s32 unk198;
    s32 unk19c;
    s32 unk1a0;
    u8 unk1a4[0xC];
    s8 unk1b0;
    u8 unk1b1[0x1F];
    float unk1d0;
    float unk1d4;
    float unk1d8;
    u8 unk1dc[0x4];
    float unk1e0;
    s32 unk1e4;
    s32 unk1e8;
    s32 unk1ec;
    s8 unk1f0;
    s8 unk1f1;
};

struct Battle266080Object2 : public Battle266080Object2Base, public Battle266080Object2Based0, public Battle266080Object2Based4
{
};

struct Battle266080Object
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x1A];
    s8 unk22;
    s8 unk23;
};

/**
 * @brief Construct the battle field and make it the ground that everything stands on.
 * @param self Battle field to construct.
 * @return The battle field.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 construct_battle_height_grid(Battle266080Object2* self)
{
    construct_battle_model_object(self);
    self->unkd0 = (s32)D_15EEE0;
    self->unkd4 = (s32)D_15EED0;
    self->unk00 = (s32)D_15EF90;
    self->unkd0 = (s32)D_15A640;
    self->unkd4 = (s32)D_15A64C;

    s32* bending_part = self->unkd8;

    for (s32 i = 0; i < 0x10; i++)
    {
        *bending_part++ = 0;
    }

    s32* up_down_part = self->unk118;

    for (s32 j = 0; j < 0x18; j++)
    {
        *up_down_part++ = 0;
    }

    Battle266080Object* part_set;

    if ((part_set = (Battle266080Object*)operator new(0x24, 77, D_3E1448)) != 0)
    {
        part_set->unk22 = 1;
        part_set->unk23 = 0;
        part_set->unk00 = 0;
        part_set->unk04 = 0;
        release_motion_set((Battle2AF540Object3*)part_set);
    }

    self->unk17c = part_set;
    void* body_part = operator new(0x220, 78, D_3E1448);

    if (body_part != 0)
    {
        body_part = (void*)(s32)construct_motion((Battle2B0140Object3*)body_part);
    }

    self->unk180 = (s32)body_part;
    self->unk194 = 0;
    D_1B6228 = 4;
    g_screen_step_enabled = 1;
    g_screen_step = 4;
    D_1B65C4 = (s32)(Battle266080Object2Based0*)self;
    g_particle_step_ground = (LibGridGround*)(s32)(Battle266080Object2Based0*)self;
    D_1B64A4 = (Battle2B1410Object*)(Battle266080Object2Based0*)self;
    (*(s32*)&g_ground_top) = 0;
    g_grid_collider = (LibGridCollider*)(s32)D_1B64A0;
    g_link_ground = (s32)(Battle266080Object2Based4*)self;
    self->unk184 = 0;
    self->unk198 = 0;
    self->unk19c = 0;
    self->unk1f0 = 0;
    self->unk1f1 = 0;
    self->unk1ec = 0;
    self->unk188 = 0;
    self->unk1b0 = 0;
    self->unk1a0 = 0;
    self->unk1e4 = 0;
    self->unk1e8 = 0;
    self->unk1e0 = 5.693801e-39f;
    self->unk1d0 = 5.693801e-39f;
    self->unk1d4 = 5.693801e-39f;
    self->unk1d8 = 5.693801e-39f;
    FlushCache(0);
    return (s32)self;
}
