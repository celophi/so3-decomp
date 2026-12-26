#include "overlays/3253-00/interface/camera_element.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/camera.h"


class Battle244780Object;
struct Battle244780Object2;
struct Battle244930Object;
class Battle244930Object2;
struct Battle244BB0Object2;
struct Battle244BB0Object4;
struct Battle2458F0Object2;
struct Battle2458F0Object3;
struct Battle2458F0Object6;
struct Battle2458F0Object7;
struct Battle2458F0Object8;
struct Battle2462E0Object2;
class Battle2462E0Object3;
struct Battle2462E0Object4;
struct Battle2462E0Object6;
struct Battle2462E0Object7;
struct Battle248AA0Object2;
struct Battle248AA0Object5;
struct Battle24A850Object7;
struct Battle265660Object2;

extern u8 D_1B6070[8];
extern u8 D_1B6078[4];
extern u8 D_1B607C[4];
extern u8 D_1B6080[8];
extern u8 D_1B6088[8];
extern u8 D_1B6090[4];
extern u8 D_1B6094[4];
extern u8 D_1B6098[4];
extern u8 D_1B609C[4];
extern s8 D_1B6454;
extern s8 D_1B6458;
extern float D_1B645C;
extern float D_1B6460;
extern void* D_1B667C;
extern u8 D_3DCDD0[];
extern float D_3DCFC8[];
extern float D_3DCFD8[];
extern FieldVec4B D_3EC560;
extern FieldVec4B D_3EC570;

s32 func_0010D570(s32 value0);

s32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

void func_004E93A0(void* object0, const void* object1);

void func_004EA0E0(void* object0, const void* object1, const void* object2);

void func_004EA9A0(void* object0);

s32 func_004F28E0(void* object0, void* object1);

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
        func_004E9850(&orientation, &target, roll);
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

s32 func_00100E70(u32 size, s32 line, const char* file);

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
    LibCamera* new_camera = (LibCamera*)func_00100E70(0x880, 39, D_3E0F00);

    if (new_camera != 0)
    {
        new_camera = (LibCamera*)func_004F28E0(new_camera, display);
    }

    clear_vector((LibVector4*)&position);
    clear_vector((LibVector4*)&target);
    roll = 0;
    distance_scale = 1.0f;
    display_scale = 1.0f;
    filter_step = 0;
    hidden_actor_filter = 0;
    is_display_scaled = 0;
    set_viewport(new_camera, ((BattleState*)g_battle)->viewport_left, ((BattleState*)g_battle)->viewport_top, 70.0f, 1.0f, ((BattleState*)g_battle)->viewport_right,
                 ((BattleState*)g_battle)->viewport_bottom, 50000.0f, 1.0f);
    new_camera->far_plane_z = 100;
    new_camera->near_plane_z = 0xFFEE6B;
    new_camera->near_from_projection = 1;
    new_camera->centre_x = 2048.0f;
    new_camera->centre_y = 2048.0f;

    if (((BattleState*)g_battle)->status->unk08 & 1)
    {
        new_camera->pixel_aspect = 1.7777778f * ((BattleState*)g_battle)->get_aspect_ratio() / 1.3333334f;
        new_camera->horizontal_fov = 1.1124729f;
    }
    else
    {
        new_camera->pixel_aspect = ((BattleState*)g_battle)->aspect_ratio;
        new_camera->horizontal_fov = 0.87266463f;
    }

    new_camera->centre_depth_scale = 0.4f;
    camera = new_camera;
}
