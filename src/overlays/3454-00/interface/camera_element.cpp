#include "overlays/3454-00/interface/camera_element.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/camera.h"

class BattleActor;
class LibTransform;

class Battle244780Object;
struct Battle244930Object;
class Battle244930Object2;
struct Battle244BB0Object2;
struct Battle244BB0Object4;
struct Battle2458F0Object2;
struct Battle2458F0Object3;
struct Battle2458F0Object6;
struct Battle2458F0Object7;
struct Battle2458F0Object8;
struct Battle245E50Object2;
struct Battle245E50Object3;
struct Battle245E50Object5;
struct Battle245E50Object7;
struct Battle245E50Object8;
struct Battle2462E0Object2;
class Battle2462E0Object3;
struct Battle2462E0Object4;
struct Battle2462E0Object6;
struct Battle2462E0Object7;
struct Battle24A850Object7;
struct Battle24CBA0Object2;
struct Battle24CE20Object4;
struct Battle24D7A0Object2;
struct Battle24D940Object4;
struct Battle24DBF0Object;
struct Battle265660Object2;
struct Battle265660Object3;

extern u8 D_1B60C0[8];
extern u8 D_1B60C8[4];
extern u8 D_1B60CC[4];
extern u8 D_1B60D0[8];
extern u8 D_1B60D8[8];
extern u8 D_1B60E0[4];
extern u8 D_1B60E4[4];
extern u8 D_1B60E8[4];
extern u8 D_1B60EC[4];
extern s8 D_1B6470;
extern s8 D_1B6474;
extern float D_1B6478;
extern float D_1B647C;
extern void* D_1B6650;
extern u8 D_3DC690[];
extern float D_3DC8A8[];
extern float D_3DC8B8[];
extern FieldVec4B D_3E65F0;
extern FieldVec4B D_3E6600;

s32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

void func_004CE980(void* object0, const void* object1);

void func_004CF6C0(void* object0, const void* object1, const void* object2);

void func_004CFF80(void* object0);

s32 func_004E29E0(void* object0, void* object1);

float sinf_guess(float value0);

/**
 * @brief Pass the position, target, roll and scales of the battle camera on to the renderer's camera and the display.
 * Also steps the filter that is switched on while actors are hidden.
 */
void BattleCamera::apply_camera_state()
{
    LibCamera* camera = this->camera;

    if (camera != 0)
    {
        camera->width_scale = distance_scale;
        camera->copy_translation((const LibVector4*)&position);
        FieldVec4A orientation = position;
        func_004CEE30(&orientation, &target, roll);
        camera->convert_rotation((const LibVector4*)&orientation);
    }

    float display_scale = this->display_scale;

    if (!(display_scale < 1.0f))
    {
        if (is_display_scaled != 0)
        {
            LibDisplay* display = g_battle->app->display;
            display->blend_enabled = 0;
            display->blend_alpha = 1.0f;
            ((LibDisplay*)g_battle->app->display)->refresh_scaled_packets();
            is_display_scaled = 0;
        }
    }
    else
    {
        LibDisplay* scaled_display = g_battle->app->display;
        scaled_display->blend_enabled = 1;
        scaled_display->blend_alpha = display_scale;
        ((LibDisplay*)g_battle->app->display)->refresh_scaled_packets();
        is_display_scaled = 1;
    }

    LibClass1727E0* filter = hidden_actor_filter;

    if (filter != 0)
    {
        switch (filter_step)
        {
        case 0:
            break;
        case 1:
            filter->unk96 = 1;
            filter->unk99 = 1;
            filter->unk97 = 0;
            g_renderer_extra_enabled = 1;
            filter_time_left = 100.0f;
            filter_step++;
            break;
        case 2:
            break;
        case 3:
            float time_left = g_battle->frame_ticks;
            time_left = filter_time_left - time_left;
            filter_time_left = time_left;

            if (time_left <= 0.0f)
            {
                LibClass1727E0* finished_filter = hidden_actor_filter;
                finished_filter->unk96 = 0;
                finished_filter->unk99 = 0;
                g_renderer_extra_enabled = 0;
                filter_step = 0;
            }

            break;
        }
    }
}

// TODO: My guess is that this was written in the class; the battle camera's destructor contains a copy of it.
#pragma push
#pragma auto_inline on
/** @brief Switch the filter off, release the renderer's camera and take the object off its list. */
BattleCameraElement::~BattleCameraElement()
{
    LibClass1727E0* filter = hidden_actor_filter;

    if (filter != 0)
    {
        filter->unk96 = 0;
        filter->display = 0;
        g_renderer_extra_enabled = 0;
    }

    if (camera != 0)
    {
        camera->destroy();
        camera = 0;
    }
}
#pragma pop

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Set the screen area and depth range a camera draws to.
 * @param target Camera.
 * @param x Left edge.
 * @param y Top edge.
 * @param near_plane Near plane distance.
 * @param near_scale Near plane scale.
 * @param width Screen width.
 * @param height Screen height.
 * @param far_plane Far plane distance.
 * @param far_scale Far plane scale.
 */
static inline void set_viewport(LibCamera* target, float x, float y, float near_plane, float near_scale, float width, float height, float far_plane,
                                float far_scale)
{
    target->screen_min.x = x;
    target->screen_min.y = y;
    target->screen_min.z = near_plane;
    target->screen_min.w = near_scale;
    target->screen_max.x = width;
    target->screen_max.y = height;
    target->screen_max.z = far_plane;
    target->screen_max.w = far_scale;
}

/**
 * @brief Create the renderer's camera for a display and give it the battle's viewport, clip planes and field of view.
 * @param display Display the camera draws to.
 */
BattleCameraElement::BattleCameraElement(void* display)
{
    BattleCameraElement* self = (BattleCameraElement*)this;
    LibCamera* camera = (LibCamera*)func_00100AC0(0x880, 0);

    if (camera != 0)
    {
        camera = (LibCamera*)func_004E29E0(camera, display);
    }

    clear_vector((LibVector4*)&self->position);
    clear_vector((LibVector4*)&self->target);
    self->roll = 0.0f;
    self->distance_scale = 1.0f;
    self->display_scale = 1.0f;
    self->filter_step = 0;
    self->hidden_actor_filter = 0;
    self->is_display_scaled = 0;
    set_viewport(camera, ((BattleState*)g_battle)->viewport_left, ((BattleState*)g_battle)->viewport_top, 70.0f, 1.0f, ((BattleState*)g_battle)->viewport_right,
                 ((BattleState*)g_battle)->viewport_bottom, 50000.0f, 1.0f);
    camera->far_plane_z = 100;
    camera->near_plane_z = 0xFFEE6B;
    camera->near_from_projection = 1;
    camera->centre_x = 2048.0f;
    camera->centre_y = 2048.0f;

    if (((BattleState*)g_battle)->status->unk08 & 1)
    {
        camera->pixel_aspect = 1.7777778f * ((BattleState*)g_battle)->get_aspect_ratio() / 1.3333334f;
        camera->horizontal_fov = 1.1124729f;
    }
    else
    {
        camera->pixel_aspect = ((BattleState*)g_battle)->aspect_ratio;
        camera->horizontal_fov = 0.87266463f;
    }

    camera->centre_depth_scale = 0.4f;
    self->camera = camera;
}
