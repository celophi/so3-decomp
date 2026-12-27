#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/battle_field_modifier.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/lib/ground.h"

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
class LibTransform;

struct Battle265100Object2;
class BattleStage;

struct Battle265590Object4;
struct Battle265780Object10;
struct Battle265780Object7;
struct Battle2658E0Object2;
class Battle265A50Object3;
struct Battle265BD0Object2;
class FieldMotionBlend;

class BattleMotion;

class Battle265F20Object3;
extern u8 D_1B6130[8];
extern s16 D_1B6138[4];
extern s8 D_1B6294;
extern BattleGridCollider g_battle_grid_collider;
extern float D_3DD5B0[];
extern const char g_gnd_top_text[];
extern const char g_bend_text[];
extern const char g_updn_text[];
extern u8 func_4DAC70[];
extern u8 func_4DAD90[];

void* func_001F8D00(Battle1F8D00Object2* self);

s32 func_004731A0(void* object0);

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

    func_00142C10((s32)self->sound_emitters, func_4DAC70);
    self->sound_emitters = 0;
    operator delete[](((Battle265100Object2*)self->sound_handles));
    self->sound_handles = (s32*)(0);
    self->sounds_stopped = 1;
}

/** @brief Advance the motion of the stage, fade its brightness and stop its sounds at the end of the battle. */
void BattleStage::update()
{
    FieldVec4A new_color;
    FieldVec4A old_color;

    if (is_ready != 0)
    {
        motion_player->advance(0, 0, 1.0f);

        if (is_dimmed != 0)
        {
            brightness -= 0.015f * (float)g_battle->frame_step;

            if (brightness < 0.5f)
            {
                brightness = 0.5f;
            }
        }
        else
        {
            brightness += 0.015f * (float)g_battle->frame_step;

            if (!(brightness <= 1.0f))
            {
                brightness = 1.0f;
            }
        }

        new_color.x = tint_red * brightness;
        new_color.y = tint_green * brightness;
        new_color.z = tint_blue * brightness;
        new_color.w = 1.0f;
        old_color = color;

        if (new_color.x != old_color.x || new_color.y != old_color.y || new_color.z != old_color.z)
        {
            battle_effect_body_set_color((BattleModelObject*)this, &new_color);
            u32 packed_color = clear_color;
            g_battle->app->display->set_clear_color((u8)packed_color * brightness, (u8)(packed_color >> 8) * brightness, (u8)(packed_color >> 16) * brightness,
                                                    packed_color >> 24);
        }

        if (sounds_stopped == 0 && g_battle->status->phase >= 8)
        {
            stop_stage_sounds((BattleStage*)this);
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
    u8 unk118[140];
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
                    bend_count++;
                    *bend_part = ((Battle265780Object7*)model->entries)->unk00[i].unk08;
                    bend_part++;
                }
                else if (lib_compare_bounded_strings((const char*)&name, g_updn_text, 4) == 0)
                {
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

struct Battle2658E0Object2
{
    LibTransform unk00[1];
};

/**
 * @brief Create the emitters for the background sounds of the stage and start the sounds.
 * @param self Stage.
 * @param sound_data Number of sounds, then position, volume, sound and pitch of each.
 */
void start_stage_sounds(BattleStage* self, Battle2658E0Object* sound_data)
{
    const s16* values = (const s16*)sound_data;
    s32 count = *values++;

    if (values[3] != -1)
    {
        self->sound_count = count;
        Battle2658E0Object2* emitters =
            (Battle2658E0Object2*)func_00142F10((s32) operator new[](count * 0x210 + 0x10, 0), func_4DAD90, func_4DAC70, 0x210, count);
        s32* sounds = new (0) s32[count];
        self->sound_emitters = (LibTransform*)(emitters);
        self->sound_handles = sounds;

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
            ((LibTransform*)&emitters->unk00[i])->set_translation(x, y, z);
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
    BattleMotion* unk180;
    Battle265BD0Object2* unk184;
    FieldShapeResource* unk188;
    s32 unk18c;
    s32 unk190;
    s32 unk194;
    u8 unk198[0x14];
    u32 unk1ac;
    u8 unk1b0[0x44];
    s32 unk1f4;
};

struct Battle265BD0Object2
{
    u8 unk00[0x94];
    s32 unk94;
};

u8 create_battle_model(BattleStage* self, void* object, void* object2, LibLightList* object3, void* object4, LibRenderer* object5, u8 value,
                       s32 value2, u8 value3);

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
void func_00265BD0(Battle265BD0Object5* self, s32 file, s32 display, s32 update_list, s32 lights, s32 display_manager, LibRenderer* renderer)
{
    BattleIndexedData entries;
    BattleMotion* body_part;
    s32 is_bound;
    self->unk18c = file;
    set_indexed_data(&entries, (BattleIndexedDataBlock*)file);
    u32 clear_color = get_indexed_entry_header(&entries, 0);
    g_battle->app->display->set_clear_color(clear_color & 0xFF, (clear_color >> 8) & 0xFF, (clear_color >> 0x10) & 0xFF, (clear_color >> 0x18) & 0xFF);
    self->unk1ac = clear_color;
    load_model_data((BattleStage*)self, (void*)battle_get_indexed_entry(&entries, 0), 1);
    create_battle_model((BattleStage*)self, (void*)display, (void*)update_list, (LibLightList*)lights, (void*)display_manager,
                        (LibRenderer*)renderer, 0, 0, 0);
    g_battle->app->unk100 = ((s32)renderer->sentinel.previous);
    Battle265BD0Object2* pass = (Battle265BD0Object2*)operator new(0xB0, 0);

    if (pass != 0)
    {
        pass = (Battle265BD0Object2*)func_001F8D00((Battle1F8D00Object2*)pass);
    }

    pass->unk94 = display;
    renderer->append_node((void*)((s32)pass), -1);
    self->unk184 = pass;
    self->unk194 = func_004731A0(self->get_unk50());
    measure_stage_heights((BattleStage*)self);
    self->unk188 = new (0) FieldShapeResource;
    bind_shape_resource(self->unk188, (void*)battle_get_indexed_entry(&entries, 1));
    bind_shape_transforms(self->unk188, (LibScene*)self->get_unk50());
    void* model = self->get_unk50();
    s32 motion = battle_get_indexed_entry(&entries, 2);
    body_part = self->unk180;

    if (motion != 0)
    {
        if (body_part->animation.entries != 0)
        {
            lib_animation_release_channels(&body_part->animation);
            operator delete[](body_part->animation.entries);
        }

        body_part->animation.targets_bound = 0;

        if (body_part->animation.resource_is_borrowed == 0)
        {
            operator delete(body_part->animation.resource_data);
        }

        body_part->animation.resource_is_borrowed = 1;
        body_part->animation.resource_data = (void*)motion;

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
            if (body_part->is_loaded != 0)
            {
                FieldMotionBlend* old_track = body_part->blend;

                delete old_track;

                body_part->blend = 0;
                body_part->animation.lib_animation_clear_targets();
            }

            s32 bound = lib_animation_bind_targets((unsigned char*)&body_part->animation, model);
            body_part->model = (LibEntryManager*)((s32)model);
            body_part->root_node = (LibTransform*)((s32)lib_find_named_entry((const LibEntryManager*)model, g_bip01_text));
            is_bound = bound & 0xFF & 0xFF;
            body_part->is_loaded = 1;
        }

        if (is_bound != 0)
        {
            body_part->end_frame = body_part->animation.length;
        }
    }

    ((BattleStage*)self)->motion_player->start_motion(((BattleStage*)self)->motion, 1, 0, 0.0f);
    self->unk180->ignores_sections = 1;
    start_stage_sounds((BattleStage*)self, (Battle2658E0Object*)(void*)battle_get_indexed_entry(&entries, 4));
    self->unk190 = battle_get_indexed_entry(&entries, 3);
    collect_moving_stage_parts((Battle265780Object5*)self);
    void* modifier = new (0) BattleFieldModifiers;

    self->unk178 = modifier;
    g_battle->app->effects->add_without_leak_check(self->unk178, 1, 2);
    ((BattleStage*)self)->read_stage_limits();
    self->unk1f4 = battle_get_indexed_entry(&entries, 5);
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

    if ((new_motion_set = (BattleMotionPlayer*)operator new(sizeof(BattleMotionPlayer), 0)) != 0)
    {
        new_motion_set->start();
    }

    motion_player = new_motion_set;
    motion = new (0) BattleMotion;
    height_grid = 0;
    D_1B6294 = 4;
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
    brightness = 1.0f;
    tint_red = 1.0f;
    tint_green = 1.0f;
    tint_blue = 1.0f;
    FlushCache(0);
}
