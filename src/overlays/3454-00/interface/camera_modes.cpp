#include "overlays/3454-00/interface/camera_modes.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/interface/camera_element.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/enemy_intro_camera.h"

/**
 * @brief Run the camera's current mode, then move the camera towards the goals the mode has set.
 * @param self Battle camera.
 */
void update_camera_mode(BattleCamera* self)
{
    u8 mode = self->mode;

    if (mode != 0x12)
    {
        if (mode == 10)
        {
            update_intro_camera(self);
        }
        else if ((s32)self->followed_actor != 0)
        {
            switch (mode)
            {
            case 0x10:
                if (self->mode_step == 0)
                {
                    self->goal_position.y = self->position.y - 2500.0f;
                    self->goal_target.y = self->target.y - 3800.0f;
                    self->speed = 0.001f;
                    self->max_speed = 11.0f;
                    self->acceleration = 0.02f;
                    self->mode_step++;
                }

                break;
            case 0xE:
                update_boss_dying_camera(self);
                break;
            case 0xF:
                self->shot_time_left -= g_battle->frame_ticks;

                switch (self->mode_step)
                {
                case 0:
                    collect_closeup_players(self);
                    self->far_actor = self->followed_actor;
                    self->mode_step++;
                case 1:
                    self->near_actor = (BattleActor*)(s32)self->closeup_players[0];
                    self->goal_yaw = self->yaw;
                    self->mode_step++;
                case 2:
                    turn_camera_to_goal(self);
                    frame_closeup_actors(self, 0.0f, 1.0f);
                    break;
                }

                break;
            case 8:
                update_closeup_camera(self);
                break;
            case 9:
                update_defeat_camera(self);
                break;
            case 0x11:
                update_swinging_camera(self);
                break;
            case 0xD:
            case 7:
                update_near_camera(self);
                break;
            case 0xB:
            case 1:
                update_far_camera(self);
                break;
            case 2:
                update_group_camera(self);
                break;
            case 3:
                update_target_camera(self);
                break;
            case 5:
            case 4:
                update_action_camera(self);
                break;
            case 0xC:
            case 0:
                update_follow_camera(self);
                break;
            }
        }

        clear_vector((LibVector4*)&self->position_offset);

        s32 final_mode = self->mode;

        if (final_mode == 0 || final_mode == 1 || final_mode == 3 || final_mode == 4 || final_mode == 5 || final_mode == 6 || final_mode == 7 ||
            final_mode == 0xD || (final_mode == 2 && g_battle->unk2c_bits.is_versus != 0) || final_mode == 0x12)
        {
            avoid_camera_obstacles(self);
        }

        move_camera_to_goal(self);
        move_camera_scale_and_roll(self);
    }
}

struct Battle24A850Matrix
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

/**
 * @brief Return a random number in a range.
 * @param low Low end of the range.
 * @param high High end of the range.
 * @return Random number, or low if both ends are equal.
 */
static inline float get_random(float low, float high)
{
    float width = ee_abs(high - low);

    return high == low ? low : low + width * func_0010C8E0();
}

/**
 * @brief Return the elapsed part of a duration.
 * @param time Elapsed time.
 * @param duration Duration.
 * @return time / duration, 1 once the time is past the duration, or 0 for a duration that is not positive.
 */
static inline float get_strength(float time, float duration)
{
    if (time <= duration)
    {
        if (duration <= 0.0f)
        {
            return 0.0f;
        }

        return time / duration;
    }

    return 1.0f;
}

/**
 * @brief Set the angle of a camera, limited to 1 to 44.
 * @param camera Camera to change.
 * @param angle New angle.
 */
static inline void set_angle(LibCamera* camera, float angle)
{
    if (angle < 1.0f)
    {
        angle = 1.0f;
    }

    if (!(angle <= 44.0f))
    {
        angle = 44.0f;
    }

    camera->aperture = angle;
}

/**
 * @brief Update the battle camera: run its mode, count its timers down, apply the shake and keep it above the ground.
 * @param self Battle camera.
 */
void update_battle_camera(BattleCamera* self)
{
    float height;
    FieldVec4A rotation;
    FieldVec4A delta;
    FieldVec4A offset;
    FieldVec4A axis;
    Battle24A850Matrix view;
    Battle24A850Matrix matrix;

    if (g_battle->status->phase <= 8 && !(g_battle->status->pause_flags & 0x38))
    {
        FieldVec4A* axis_ptr = &axis;
        float angle = self->roll;
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        axis.w = angle;
        func_004CD810(&rotation, axis_ptr);
        func_004CE980(&matrix, &rotation);
        *(Battle24A850Matrix*)&self->orientation_matrix = matrix;
        view = *(Battle24A850Matrix*)&self->orientation_matrix;
        update_camera_mode(self);

        if (self->measures_target_distance != 0)
        {
            delta = self->goal_position;
            delta.x -= self->goal_target.x;
            delta.y -= self->goal_target.y;
            delta.z -= self->goal_target.z;
            self->target_distance = vector_length(&delta);
        }

        self->camera->focus_distance = self->target_distance;
        set_angle(self->camera, self->aperture);

        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 6)
        {
            if (!(self->mode_time_left <= 0.0f))
            {
                self->mode_time_left -= g_battle->frame_ticks;
            }

            if (!(self->wide_view_time <= 0.0f))
            {
                self->wide_view_time -= g_battle->frame_ticks;
            }

            if (!(self->shake_time_left <= 0.0f))
            {
                float strength = get_strength(self->shake_time_left, self->shake_duration * self->shake_falloff);

                float amount;

                if (self->shake_origin.w != 999.9f)
                {
                    offset = self->shake_origin;
                    offset.x -= self->position.x;
                    offset.y -= self->position.y;
                    offset.z -= self->position.z;
                    offset.w = 1.0f;
                    amount = vector_length(&offset);

                    if (amount < 1.0f)
                    {
                        amount = 1.0f;
                    }

                    amount = 950.0f / amount;

                    if (!(amount <= 1.3f))
                    {
                        amount = 1.3f;
                    }

                    if (amount < 0.15f)
                    {
                        amount = 0.15f;
                    }

                    strength *= amount;
                }

                amount = strength * get_random(-self->shake_amplitude.x, self->shake_amplitude.x);
                self->position.x += amount;
                self->target.x += amount;
                amount = strength * get_random(-self->shake_amplitude.y, self->shake_amplitude.y);
                self->position.y += amount;
                self->target.y += amount;
                amount = strength * get_random(-self->shake_amplitude.z, self->shake_amplitude.z);
                self->position.z += amount;
                self->target.z += amount;
                self->shake_time_left -= g_battle->frame_step;
            }
        }

        BattleStageHolder* stage = g_battle->app->stage_holder;

        if (stage != 0)
        {
            void* ground = stage->stage;

            if (ground != 0)
            {
                battle_sample_ground_height((BattleStage*)ground, &self->goal_position, (Battle265660Object3*)&height);

                if (!(self->position.y <= height - 18.0f))
                {
                    self->position.y = height - 18.0f;
                }
            }
        }

        apply_camera_state(self);
    }
}

/**
 * @brief Subtract x, y and z of a vector from another one.
 * @param vector Vector to change; w is kept.
 * @param other Vector to subtract.
 */
static inline void subtract_in_place(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x -= other.x;
    vector.y -= other.y;
    vector.z -= other.z;
    FieldVec4A copy;
    copy = vector;
}

/**
 * @brief Battle introduction that starts low behind the enemies and sweeps back to an overview of them.
 * @param self Battle camera.
 */
void update_intro_sweep(BattleCamera* self)
{
    float height;
    FieldVec4A probe;
    FieldVec4A target;
    FieldVec4A eye;
    FieldVec4A offset;
    FieldVec4A moved;
    FieldVec4A offset_copy;
    FieldVec4A moved_copy;
    float ticks = g_battle->frame_ticks;

    switch (self->mode_step)
    {
    case 0:
        self->display_scale = 0.4f;
        self->distance_scale = 1.45f;
        self->goal_distance_scale = 0.92f;
        measure_fighter_bounds(self, 2, 0.0f, 0.0f, 0.0f);

        if (self->yaw != 0.0f)
        {
            measure_fighter_bounds(self, 2, self->yaw, self->bounds_center_x, self->bounds_center_z);
        }

        if (self->intro_kind == 3)
        {
            BattleStageHolder* stage = g_battle->app->stage_holder;

            if (stage != 0)
            {
                void* ground = stage->stage;

                if (ground != 0)
                {
                    probe.x = self->bounds_center_x;
                    probe.y = 0.0f;
                    probe.z = self->bounds_center_z;
                    probe.w = 1.0f;

                    if (!battle_sample_ground_height((BattleStage*)ground, &probe, (Battle265660Object3*)&height))
                    {
                        height = -200.0f;
                    }

                    height -= 200.0f;
                    self->bounds_bottom = height;
                    self->bounds_top = height - 150.0f;
                }
            }
        }

        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        target.x = self->bounds_center_x - 0.25f * self->bounds_width;
        target.y = self->bounds_bottom;
        target.z = self->bounds_center_z + 0.5f * self->bounds_depth;
        target.w = 1.0f;
        float width = self->projection_distance * ((self->bounds_width + 0.31f * self->bounds_width) / 512.0f);
        float depth = self->camera->pixel_aspect * (self->projection_distance * ((self->bounds_depth + 0.31f * self->bounds_depth) / 416.0f));
        width = width > depth ? width : depth;
        eye.x = self->bounds_center_x - 0.1f * self->bounds_width;
        eye.y = 0.55f * self->bounds_top;
        eye.z = self->bounds_center_z - 0.35f * width;
        eye.w = 1.0f;
        offset = target;
        offset_copy = subtract_vector(offset, eye);
        float distance = vector_length(&offset);
        self->target = target;
        self->goal_target = eye;
        float zoom = self->intro_duration_scale;
        float yaw = 20.0f + 0.05f * distance;

        if (!(yaw <= 50.0f))
        {
            yaw = 50.0f;
        }

        place_on_orbit(self->position, self->target, yaw, 8.0f, 250.0f);
        place_on_orbit(self->goal_position, self->goal_target, -12.0f, 20.0f, 1000.0f - (self->bounds_top - self->bounds_bottom));
        self->goal_target.y -= 0.045f * width;
        self->move_delays[0] = 40.0f * zoom;
        self->move_delays[1] = 40.0f * zoom;
        self->scale_delays[0] = 48.0f * zoom;
        float delay = 0.0425f * distance;

        if (!(delay <= 90.0f))
        {
            delay = 90.0f;
        }

        if (delay < 9.0f)
        {
            delay = 9.0f;
        }

        self->speed = 0.1f;
        float scale = 1.0f / zoom;
        self->max_speed = delay * scale;
        self->acceleration = 5.0f * scale;
        self->mode_step++;
        break;
    case 1:
        moved = self->position;
        subtract_in_place(moved, self->goal_position);
        moved_copy = moved;
        self->mode_time += ticks;

        if (vector_length(&moved) < 95.0f && !(self->mode_time < 65.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0;
            self->mode_step = 0xFF;
        }

        break;
    }

    self->display_scale += 0.02f * ticks;

    if (!(self->display_scale < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

/**
 * @brief Battle introduction that starts far away and flies in to the enemies. Used for encounter kind 1.
 * @param self Battle camera.
 */
void update_intro_fly_in(BattleCamera* self)
{
    FieldVec4A target;
    FieldVec4A eye;
    FieldVec4A offset;
    FieldVec4A moved;
    FieldVec4A offset_copy;
    FieldVec4A moved_copy;
    float ticks = g_battle->frame_ticks;

    switch (self->mode_step)
    {
    case 0:
        self->display_scale = 0.4f;
        self->distance_scale = 0.7f;
        self->goal_distance_scale = 1.08f;
        measure_fighter_bounds(self, 2, 0.0f, 0.0f, 0.0f);

        if (self->yaw != 0.0f)
        {
            measure_fighter_bounds(self, 2, self->yaw, self->bounds_center_x, self->bounds_center_z);
        }

        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        target.x = self->bounds_center_x - 0.25f * self->bounds_width;
        target.y = self->bounds_bottom;
        target.z = self->bounds_center_z + 0.5f * self->bounds_depth;
        target.w = 1.0f;
        float width = self->projection_distance * ((self->bounds_width + 0.31f * self->bounds_width) / 512.0f);
        float depth = self->camera->pixel_aspect * (self->projection_distance * ((self->bounds_depth + 0.31f * self->bounds_depth) / 416.0f));
        width = width > depth ? width : depth;
        eye.x = self->bounds_center_x - 1.2f * self->bounds_width;
        eye.y = 0.5f * self->bounds_top;
        eye.z = self->bounds_center_z - 0.25f * width;
        eye.w = 1.0f;
        self->target = target;
        self->goal_target = eye;
        float zoom = self->intro_duration_scale;
        float yaw = -130.0f;
        place_on_orbit(self->position, self->target, yaw, 22.0f, 5300.0f);
        float distance = 1750.0f - (self->bounds_top - self->bounds_bottom);

        if (distance < 2000.0f)
        {
            distance = 2000.0f;
        }

        place_on_orbit(self->goal_position, self->goal_target, -24.0f, 19.0f, distance);
        self->target.x += 400.0f;
        self->target.z -= 900.0f;
        offset = self->target;
        subtract_in_place(offset, self->goal_target);
        offset_copy = offset;
        float length = vector_length(&offset);
        self->move_delays[0] = 30.0f * zoom;
        self->move_delays[1] = 30.0f * zoom;
        self->scale_delays[0] = 40.0f * zoom;
        float delay = 0.05f * length;

        if (!(delay <= 70.0f))
        {
            delay = 70.0f;
        }

        if (delay < 55.0f)
        {
            delay = 55.0f;
        }

        self->speed = 0.1f;
        float scale = 1.0f / zoom;
        self->max_speed = delay * scale;
        self->acceleration = 12.0f * scale;
        self->mode_step++;
        break;
    case 1:
        moved = self->position;
        subtract_in_place(moved, self->goal_position);
        moved_copy = moved;

        if (vector_length(&moved) < 90.0f)
        {
            self->is_intro_over = 1;
            self->mode_substep = 0;
            self->mode_step = 0xFF;
        }

        break;
    }

    self->display_scale += 0.01f * ticks;

    if (!(self->display_scale < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

struct Battle24B930ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle24B930Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle24B930ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
};

/**
 * @brief Battle introduction that starts behind the enemies and backs away in a straight line until all of them are visible.
 * Used for encounter kind 3. A versus battle would frame both sides.
 * @param self Battle camera.
 */
void update_intro_pull_back(BattleCamera* self)
{
    FieldVec4A target;
    FieldVec4A eye;
    FieldVec4A offset;
    FieldVec4A moved;
    FieldVec4A offset_copy;
    FieldVec4A moved_copy;
    float ticks = ((Battle24B930Object*)g_battle)->unk58;

    switch (self->mode_step)
    {
    case 0:
        u8 wide = ((Battle24B930Object*)g_battle)->unk2c_bits.bit7;
        self->display_scale = 0.4f;
        self->distance_scale = 0.75f;
        self->goal_distance_scale = 0.92f;

        if (wide)
        {
            measure_fighter_bounds(self, 0, 0.0f, 0.0f, 0.0f);

            if (self->yaw != 0.0f)
            {
                measure_fighter_bounds(self, 0, self->yaw, self->bounds_center_x, self->bounds_center_z);
            }
        }
        else
        {
            measure_fighter_bounds(self, 2, 0.0f, 0.0f, 0.0f);

            if (self->yaw != 0.0f)
            {
                measure_fighter_bounds(self, 2, self->yaw, self->bounds_center_x, self->bounds_center_z);
            }
        }

        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        target.x = self->bounds_center_x;
        target.y = self->bounds_bottom - 550.0f;
        target.z = 2300.0f + (self->bounds_center_z + 1.2f * self->bounds_depth);
        target.w = 1.0f;
        float width = self->projection_distance * ((self->bounds_width + 0.31f * self->bounds_width) / 512.0f);
        float depth = self->camera->pixel_aspect * (self->projection_distance * ((self->bounds_depth + 0.31f * self->bounds_depth) / 416.0f));
        width = width > depth ? width : depth;

        if (wide)
        {
            eye.x = self->bounds_center_x;
            eye.y = 0.3f * self->bounds_top;
            eye.z = self->bounds_center_z - 0.1f * width;
            eye.w = 1.0f;
        }
        else
        {
            eye.x = self->bounds_center_x;
            eye.y = 0.5f * self->bounds_top;
            eye.z = self->bounds_center_z - 0.25f * width;
            eye.w = 1.0f;
        }

        self->target = target;
        self->goal_target = eye;
        float zoom = self->intro_duration_scale;
        place_on_orbit(self->position, self->target, 0.0f, -10.0f, 200.0f);

        if (wide)
        {
            width = 50.0f + 1.1f * width;

            if (width < 1100.0f)
            {
                width = 1100.0f;
            }
        }
        else
        {
            width = 100.0f + 1.1f * width;

            if (width < 1750.0f)
            {
                width = 1750.0f;
            }
        }

        place_on_orbit(self->goal_position, self->goal_target, 0.0f, 20.0f, width);

        if (wide)
        {
            self->goal_target.z -= 150.0f;
        }
        else
        {
            self->goal_target.z -= 350.0f;
        }

        offset = self->target;
        subtract_in_place(offset, self->goal_target);
        offset_copy = offset;
        float distance = vector_length(&offset);
        self->move_delays[0] = 32.0f * zoom;
        self->move_delays[1] = 32.0f * zoom;
        self->scale_delays[0] = 42.0f * zoom;
        float delay = 0.019f * distance;

        if (!(delay <= 95.0f))
        {
            delay = 95.0f;
        }

        if (delay < 65.0f)
        {
            delay = 65.0f;
        }

        self->speed = 0.1f;
        float scale = 1.0f / zoom;
        self->max_speed = delay * scale;
        self->acceleration = 3.5f * scale;
        self->mode_step++;
        break;
    case 1:
        moved = self->position;
        subtract_in_place(moved, self->goal_position);
        moved_copy = moved;

        if (vector_length(&moved) < 90.0f)
        {
            self->is_intro_over = 1;
            self->mode_substep = 0;
            self->mode_step = 0xFF;
        }

        break;
    }

    self->display_scale += 0.01f * ticks;

    if (!(self->display_scale < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

struct Battle24BFB0ObjectBits545
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle24BFB0Object
{
    u8 unk00[0x545];
    u8 skips_state_update : 1;
    u8 has_vanished : 1;
    u8 unk545_2 : 1;
    u8 aligns_to_model : 1;
    u8 is_landing : 1;
    u8 fades_when_blocking_view : 1;
    u8 snaps_to_standing : 1;
    u8 was_restarted : 1;
};

/**
 * @brief Run the battle introduction, then make all actors visible and hand over to the normal camera.
 * @param self Battle camera.
 */
void update_intro_camera(BattleCamera* self)
{
    s32 i;

    if (g_battle->status->phase > 0)
    {
        switch (self->intro_kind)
        {
        case 3:
        case 0:
            update_intro_sweep(self);
            break;
        case 1:
            update_intro_fly_in(self);
            break;
        case 2:
            update_intro_pull_back(self);
            break;
        case 5:
            self->mode_step = 0xFF;
            break;
        case 4:
            update_enemy_shot(self);
            break;
        }

        if (self->mode_step == 0xFF && g_battle->status->phase >= 3)
        {
            self->display_scale = 1.0f;
            self->speed = 0.0f;
            self->max_speed = 0.0f;
            self->acceleration = 0.0f;
            self->yaw = 0.0f;
            self->distance_scale = 1.0f;
            self->goal_distance_scale = 1.0f;
            self->max_scale_speed = 0.0f;
            self->scale_acceleration = 0.0f;

            if (g_battle->unk2c_bits.is_versus != 0)
            {
                self->move_delays[0] = 10.0f;
                self->move_delays[1] = 10.0f;
                self->scale_delays[0] = 10.0f;
                self->scale_delays[1] = 10.0f;
                self->mode = 2;
                self->framed_side = 0;
                update_group_camera(self);
            }
            else
            {
                self->move_delays[0] = 30.0f;
                self->move_delays[1] = 35.0f;
                self->scale_delays[0] = 10.0f;
                self->scale_delays[1] = 10.0f;
                self->mode = 1;
                update_far_camera(self);
            }

            self->target = self->goal_target;
            self->position = self->goal_target;
            self->position.y -= 220.0f;
            self->position.z -= 500.0f;
            self->mode_step = 0;
            self->mode_substep = 0;
            self->is_shot_mirrored = 0;
            self->is_shot_random = 0;
            BattleCharacterManager* characters = g_battle->app->characters;

            for (i = 0; i < 0xB; i++)
            {
                Battle24BFB0Object* actor = (Battle24BFB0Object*)*(s32*)((u8*)characters + i * 4 + 120);

                if (actor != 0)
                {
                    actor->fades_when_blocking_view = 1;
                }
            }

            g_display_manager->set_display_effect(g_display, 0, 1, 0, 2, 0xFFFFFF);
        }
    }
}

struct Battle24C1D0Status
{
    s16 unk00;
};

struct Battle24C1D0Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4E8];
    u8 unk558;
    u8 unk559[0x13F];
    float unk698;
    u8 unk69c[0x4E8];
    Battle24C1D0Status* unkb84;
    u8 unkb88[0x14D];
    u8 unkcd5;
};

struct Battle24C1D0Lens
{
    u8 unk00[0x278];
    float unk278;
};

struct Battle24C1D0Shot
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
};

extern Battle24C1D0Shot D_3DC5F0[];

/**
 * @brief Show one actor from close by, using the shot chosen for the victory pose or the level up.
 * @param self Battle camera.
 */
void update_closeup_camera(BattleCamera* self)
{
    float ground_y;
    FieldVec4A focus;
    FieldVec4A center;
    FieldVec4A position;
    float depth;
    float yaw;
    float pitch;
    float side_yaw;
    float side_pitch;
    float distance;
    float side_distance;

    if (self->mode_step == 0)
    {
        focus = ((Battle24C1D0Actor*)self->followed_actor)->unk60;
        float height = ((Battle24C1D0Actor*)self->followed_actor)->unk698;
        s32 character_id = ((Battle24C1D0Actor*)self->followed_actor)->unkb84->unk00;
        s32 kind = self->closeup_kind;

        if (character_id == 6)
        {
            height += 30.0f;
        }
        else if (character_id == 8)
        {
            height += 15.0f;
        }

        if (kind == 5 || kind == 7)
        {
            float ratio;

            if (g_battle->unk2c_bits.is_versus && kind == 7)
            {
                if (character_id == 6 || character_id == 7)
                {
                    ratio = 0.55f;
                }
                else if (character_id == 8)
                {
                    ratio = 0.62f;
                }
                else
                {
                    ratio = 0.73f;
                }
            }
            else if (character_id == 7)
            {
                ratio = 0.7f;
            }
            else if (character_id == 2 || character_id == 3 || character_id == 5 || character_id == 10 || character_id == 9)
            {
                ratio = 0.73f;
            }
            else
            {
                ratio = 0.82f;
            }

            focus.y -= height * ratio;
        }
        else
        {
            focus.y -= 0.55f * height;
        }

        self->target = focus;
        self->goal_target = focus;
        self->speed = D_3DC5F0[kind].unk00;
        self->max_speed = D_3DC5F0[kind].unk04;
        self->acceleration = D_3DC5F0[kind].unk08;
        self->yaw = 0.0f;
        self->distance_scale = 1.0f;
        self->goal_distance_scale = D_3DC5F0[kind].unk0c;
        self->roll = 0.0f;
        self->goal_roll = 0.0f;
        depth = ((Battle24C1D0Lens*)self->camera)->unk278 * (self->projection_distance * ((height + 0.38f * height) / 416.0f));
        depth *= D_3DC5F0[kind].unk10;
        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        center = self->goal_target;

        switch (kind)
        {
        case 0:
            if ((func_0010CF80() & 0xFFFF) >= 0x8000)
            {
                yaw = 16.0f;
            }
            else
            {
                yaw = -16.0f;
            }

            pitch = 3.0f;
            distance = 550.0f;
            side_pitch = 5.5f;
            side_yaw = 0.0f;
            side_distance = 65.0f;
            break;

        case 1:
            if ((func_0010CF80() & 0xFFFF) >= 0x8000)
            {
                yaw = 35.0f;
            }
            else
            {
                yaw = -35.0f;
            }

            pitch = -14.0f;
            side_yaw = 0.0f;
            distance = 10.0f;
            side_pitch = 1.5f;
            side_distance = 75.0f;
            break;

        case 2:
            pitch = 2.5f;
            yaw = 0.0f;
            distance = 210.0f;
            side_yaw = 0.0f;
            side_distance = 65.0f;
            side_pitch = 2.5f;
            break;

        case 3:
        {
            s32 choice = func_0010CAA0(4);

            if (choice == 0)
            {
                yaw = 22.0f;
                side_yaw = -60.0f;
            }
            else if (choice == 1)
            {
                yaw = -22.0f;
                side_yaw = 60.0f;
            }
            else if (choice == 2)
            {
                yaw = -60.0f;
                side_yaw = 22.0f;
            }
            else
            {
                yaw = 60.0f;
                side_yaw = -22.0f;
            }

            pitch = -2.0f;
            side_pitch = 19.0f;
            distance = 75.0f;
            side_distance = 630.0f;
            break;
        }

        case 4:
        {
            s32 choice = func_0010CAA0(4);

            if (choice == 0)
            {
                yaw = -115.0f;
                pitch = -5.5f;
                side_pitch = 8.5f;
            }
            else if (choice == 1)
            {
                yaw = -115.0f;
                pitch = 12.0f;
                side_pitch = -4.8f;
            }
            else if (choice == 2)
            {
                yaw = 115.0f;
                pitch = -5.5f;
                side_pitch = 8.5f;
            }
            else
            {
                yaw = 115.0f;
                pitch = 12.0f;
                side_pitch = -4.8f;
            }

            distance = 340.0f;
            side_yaw = 0.0f;
            side_distance = 90.0f;

            if ((func_0010CF80() & 0xFFFF) >= 0x8000)
            {
                self->roll = 0.30543262f;

                if ((func_0010CF80() & 0xFFFF) >= 0x8000)
                {
                    self->roll = -self->roll;
                }
            }

            break;
        }

        case 5:
        case 7:
            pitch = 2.5f;
            yaw = 0.0f;

            if (kind == 7)
            {
                self->distance_scale = 1.5f;
                distance = 60.0f;
            }
            else
            {
                distance = 450.0f;
            }

            side_pitch = 2.5f;
            side_yaw = 0.0f;
            side_distance = 45.0f;
            break;

        case 6:
            if ((func_0010CF80() & 0xFFFF) >= 0x8000)
            {
                yaw = -40.0f;
                side_yaw = 44.0f;

                if ((func_0010CF80() & 0xFFFF) < 0x3E80)
                {
                    side_yaw += get_random(-24.0f, 20.0f);
                }
            }
            else
            {
                yaw = 40.0f;
                side_yaw = -44.0f;

                if ((func_0010CF80() & 0xFFFF) < 0x3E80)
                {
                    side_yaw += get_random(-20.0f, 24.0f);
                }
            }

            pitch = 3.0f;
            distance = 580.0f;
            side_pitch = -30.0f;
            side_distance = 145.0f;
            self->distance_scale = 1.1f;
            break;
        }

        place_on_orbit(self->position, center, yaw, pitch, distance + depth);
        place_on_orbit(self->goal_position, center, side_yaw, side_pitch, side_distance + depth);

        if (kind == 7)
        {
            if (g_battle->unk2c_bits.is_versus)
            {
                s32 side = ((Battle24C1D0Actor*)self->followed_actor)->unk558;

                if (side == 0)
                {
                    self->target.x += 150.0f;
                    self->position.x += 150.0f;
                }
                else if (side == 1)
                {
                    self->target.x -= 150.0f;
                    self->position.x -= 150.0f;
                }
                else
                {
                    self->target.y += 80.0f;
                    self->position.y += 80.0f;
                }

                self->max_speed = 14.0f;
                self->acceleration = 4.0f;
            }
            else
            {
                self->target.y += 60.0f;
                self->position.y += 60.0f;
            }
        }

        BattleStageHolder* ground = g_battle->app->stage_holder;

        if (ground != 0)
        {
            void* map = ground->stage;

            if (map != 0)
            {
                battle_sample_ground_height((BattleStage*)map, &self->goal_position, (Battle265660Object3*)&ground_y);

                if (!(self->goal_position.y <= ground_y - 45.0f))
                {
                    self->goal_position.y = ground_y - 45.0f;
                }
            }
        }

        self->mode_step++;
    }
    else if (self->mode_step == 1)
    {
        position = ((Battle24C1D0Actor*)self->followed_actor)->unk60;
        self->goal_target.x = position.x;
        self->goal_target.z = position.z;

        if (((Battle24C1D0Actor*)self->followed_actor)->unkcd5 != 0)
        {
            self->mode_step++;
        }
    }
}

struct Battle24CBA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Look straight down at a fallen party member and rise slowly while rolling.
 * @param self Battle camera.
 */
void update_defeat_camera(BattleCamera* self)
{
    FieldVec4A focus;
    FieldVec4A center;
    FieldVec4A start_yaw;
    FieldVec4A start_pitch;
    FieldVec4A goal_yaw;
    FieldVec4A goal_pitch;

    s32 step = self->mode_step;

    if (step == 0)
    {
        focus = ((Battle24CBA0Object2*)self->followed_actor)->unk60;
        focus.y -= 40.0f + 1.6f * ((Battle24CBA0Object2*)self->followed_actor)->unk698;
        self->target = focus;
        self->goal_target = focus;
        self->speed = 0.0025f;
        self->max_speed = 0.45f;
        self->acceleration = 0.0085f;
        self->yaw = 0.0f;
        self->distance_scale = 0.95f;
        self->goal_distance_scale = 0.9f;
        self->scale_speed = 0.0f;
        self->max_scale_speed = 0.0002f;
        self->scale_acceleration = 0.000025f;
        self->roll = 0.0f;
        self->max_roll_speed = 0.001f;
        self->roll_acceleration = 0.000005f;
        self->goal_roll = 600.0f;
        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        center = self->goal_target;
        func_004CC2D0(-1.5707964f, &start_yaw);
        func_004CC2D0(1.5446163f, &start_pitch);
        self->position.x = center.x + start_yaw.z * (50.0f * start_pitch.z);
        float start_distance = 50.0f;
        self->position.y = center.y - start_pitch.w * start_distance;
        self->position.z = center.z + start_yaw.w * (start_distance * start_pitch.z);
        func_004CC2D0(-1.5707964f, &goal_yaw);
        func_004CC2D0(1.5446163f, &goal_pitch);
        self->goal_position.x = center.x + goal_yaw.z * (950.0f * goal_pitch.z);
        float goal_distance = 950.0f;
        self->goal_position.y = center.y - goal_pitch.w * goal_distance;
        self->goal_position.z = center.z + goal_yaw.w * (950.0f * goal_pitch.z);
        self->mode_step++;    }
    else if (step == 1)
    {
        self->mode_substep++;

        if (self->mode_substep > 20)
        {
            self->speed = 0.0025f;
            self->mode_substep = 0;
            self->mode_step++;
        }
    }
}

struct Battle24CE20ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle24CE20Object
{
    u8 unk00[0x18];
    BattleApp* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle24CE20ObjectBits2c unk2c_bits;
    };
};

struct Battle24CE20Object4
{
    u8 unk00[0x278];
    float unk278;
};

/**
 * @brief Keep all actors of the chosen side on the screen, as versus battles do.
 * @param self Battle camera.
 */
void update_group_camera(BattleCamera* self)
{
    float height;
    float height2;
    FieldVec4A direction;
    self->yaw = 0.0f;
    self->goal_distance_scale = 1.0f;
    s32 kind = self->framed_side;
    measure_fighter_bounds(self, kind, 0.0f, 0.0f, 0.0f);

    if (self->yaw != 0.0f)
    {
        measure_fighter_bounds(self, kind, self->yaw, self->bounds_center_x, self->bounds_center_z);
    }

    self->goal_target.x = self->bounds_center_x;
    self->goal_target.z = self->bounds_center_z;
    self->goal_target.w = 1.0f;
    self->goal_target.y = -45.0f;
    BattleStageHolder* stage = ((Battle24CE20Object*)g_battle)->unk18->stage_holder;

    if (stage != 0)
    {
        void* ground = stage->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->goal_target, (Battle265660Object3*)&height);
            self->goal_target.y = height - 40.0f;
        }
    }

    clear_vector((LibVector4*)&self->target_offset);
    self->target_offset.w = 1.0f;
    float width = self->projection_distance * ((self->bounds_width + 0.31f * self->bounds_width) / 512.0f);
    float depth = ((Battle24CE20Object4*)self->camera)->unk278 * (self->projection_distance * ((self->bounds_depth + 0.31f * self->bounds_depth) / 416.0f));
    float distance;

    if (width > depth)
    {
        distance = width;
    }
    else
    {
        distance = depth;
    }

    if (((Battle24CE20Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        if (distance < 560.0f)
        {
            distance = 560.0f;
        }

        float rise = -self->bounds_top;
        distance += 0.1f * rise;

        if (distance < 2.4f * rise)
        {
            distance = 3.25f * rise;
        }

        self->move_delays[0] = 6.0f;
        self->move_delays[1] = 4.0f;
        float pitch = 16.0f + 0.007f * (distance - 560.0f);

        if (!(pitch < 32.0f))
        {
            pitch = 32.0f;
        }

        place_on_orbit(self->goal_position, self->goal_target, self->yaw, pitch, distance);
    }
    else
    {
        if (distance < 1100.0f)
        {
            distance = 1100.0f;
        }

        float bottom = self->bounds_top;
        float rise = -bottom;
        distance += 0.1f * rise;

        if (distance < 2.4f * rise)
        {
            distance = 3.25f * rise;
        }

        if (bottom < -800.0f)
        {
            distance += 850.0f;
        }

        if (!(distance <= 1200.0f))
        {
            self->move_delays[0] = 12.0f;
            self->move_delays[1] = 10.0f;
        }
        else
        {
            self->move_delays[0] = 18.0f;
            self->move_delays[1] = 17.0f;
        }

        place_on_orbit(self->goal_position, self->goal_target, self->yaw, 35.0f, distance);
    }

    func_004CC2D0(0.017453292f * self->yaw, &direction);
    float drop;

    if (((Battle24CE20Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        if (width > depth)
        {
            float shift = 0.1f * distance;
            self->goal_target.x += shift * direction.w;
            self->goal_target.z -= shift * direction.z;
        }
        else
        {
            float shift = 0.12f * distance;
            self->goal_target.x += shift * direction.w;
            self->goal_target.z -= shift * direction.z;
        }
    }
    else if (width > depth)
    {
        drop = -(0.25f * distance) - 50.0f;
        float shift = 0.085f * distance;
        self->goal_target.x += shift * direction.w;
        self->goal_target.z -= shift * direction.z;
    }
    else
    {
        drop = -(0.1f * distance) - 50.0f;
        float shift = 0.125f * distance;
        self->goal_target.x += shift * direction.w;
        self->goal_target.z -= shift * direction.z;
    }

    float cosine = direction.w;
    self->goal_position.x += -(0.52f * self->bounds_top) * cosine + -drop * cosine;
    float sine = direction.z;
    self->goal_position.z += 0.52f * self->bounds_top * sine + drop * sine;
    self->goal_target.y = -55.0f + 0.25f * self->bounds_top;
    BattleStageHolder* stage2 = ((Battle24CE20Object*)g_battle)->unk18->stage_holder;

    if (stage2 != 0)
    {
        void* ground = stage2->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->goal_target, (Battle265660Object3*)&height2);
            self->goal_target.y = -30.0f + 0.25f * self->bounds_top + height2;
        }
    }

    if (((Battle24CE20Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        self->sight_point = self->goal_target;
        self->sight_point.y -= 62.9f;
    }
}

/**
 * @brief Look at the followed actor from close by, as when the battle menu is open.
 * @param self Battle camera.
 */
void update_near_camera(BattleCamera* self)
{
    FieldVec4A side;
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float pitch;
    float distance;
    func_004CC2D0(0.017453292f * self->yaw, &side);
    BattleActor* actor = self->followed_actor;
    float height = actor->height;

    if (character_flags(actor->record) & 1)
    {
        height = 85.0f;
    }

    self->goal_distance_scale = 1.0f;

    if (self->mode == 7)
    {
        self->target_offset.x = 100.0f * side.w;
        self->target_offset.y = -height;
        self->target_offset.z = -100.0f * side.z;
    }
    else
    {
        self->target_offset.x = -40.0f * side.w;
        self->target_offset.y = 0.38f * -height;
        self->target_offset.z = 40.0f * side.z;
    }

    self->target_offset.w = 1.0f;
    self->goal_target = self->followed_actor->position;
    self->sight_point = self->followed_actor->position;
    self->sight_point.y -= 0.74f * self->followed_actor->height;
    center = self->goal_target;
    center.x += self->target_offset.x;
    center.y += self->target_offset.y;
    center.z += self->target_offset.z;

    if (self->mode == 7)
    {
        pitch = 16.0f;
        distance = 610.0f + 1.2f * height;
    }
    else
    {
        pitch = 7.5f;
        distance = 350.0f + 1.3f * height;
    }

    func_004CC2D0(0.017453292f * (self->yaw - 90.0f), &yaw);
    func_004CC2D0(0.017453292f * pitch, &slope);
    self->goal_position.x = center.x + yaw.z * (distance * slope.z);
    self->goal_position.y = center.y - slope.w * distance;
    self->goal_position.z = center.z + yaw.w * (distance * slope.z);
}

struct Battle24D7A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Follow the actor from far away at a fixed angle, as when nothing happens or the party escapes.
 * @param self Battle camera.
 */
void update_far_camera(BattleCamera* self)
{
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float distance;
    self->yaw = 0.0f;
    self->goal_distance_scale = 1.0f;
    self->target_offset.x = 0.0f;
    self->target_offset.y = -100.0f;
    self->target_offset.z = 200.0f;
    self->target_offset.w = 1.0f;
    self->goal_target = ((Battle24D7A0Object2*)self->followed_actor)->unk60;
    self->sight_point = ((Battle24D7A0Object2*)self->followed_actor)->unk60;
    self->sight_point.y -= 0.74f * ((Battle24D7A0Object2*)self->followed_actor)->unk698;
    center = self->goal_target;
    center.x += self->target_offset.x;
    center.y += self->target_offset.y;
    center.z += self->target_offset.z;

    if (g_battle->status->unk07_bits.is_escaping != 0)
    {
        distance = 2160.0f;
    }
    else
    {
        distance = 2400.0f;
    }

    func_004CC2D0(0.017453292f * (self->yaw - 90.0f), &yaw);
    func_004CC2D0(0.2617994f, &slope);
    self->goal_position.x = center.x + yaw.z * (distance * slope.z);
    self->goal_position.y = center.y - slope.w * distance;
    self->goal_position.z = center.z + yaw.w * (distance * slope.z);
}

struct Battle24D940Object
{
    u8 unk00[0x58];
    float unk58;

    float get_unk58() const
    {
    return unk58;
    }

    u8 unk5c[0xC];
    BattleStatus* unk68;
};

struct Battle24D940Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Watch the followed actor from high up while swinging slowly from side to side. Used by a long skill and a spell.
 * @param self Battle camera.
 */
void update_swinging_camera(BattleCamera* self)
{
    FieldVec4A start_yaw;
    FieldVec4A start_slope;
    FieldVec4A current_yaw;
    FieldVec4A current_slope;

    if (!(((Battle24D940Object*)g_battle)->unk68->pause_flags & 1))
    {
        switch (self->mode_step)
        {
        case 0:
            self->swing_time += ((Battle24D940Object*)g_battle)->get_unk58();

            if (!(self->swing_time <= 30.0f))
            {
                self->swing_time = 0.0f;
                self->yaw = -40.0f;
                self->goal_distance_scale = 0.82f;
                self->target_offset.x = 0;
                self->target_offset.y = 0;
                self->target_offset.z = 0;
                self->target_offset.w = 1.0f;
                self->goal_target = ((Battle24D940Object4*)self->followed_actor)->unk60;
                self->sight_point = ((Battle24D940Object4*)self->followed_actor)->unk60;
                self->sight_point.y -= 0.74f * ((Battle24D940Object4*)self->followed_actor)->unk698;
                float start_distance = self->swing_distance;
                func_004CC2D0(0.017453292f * (self->yaw - 90.0f), &start_yaw);
                func_004CC2D0(0.7330383f, &start_slope);
                self->goal_position.x = self->goal_target.x + start_yaw.z * (start_distance * start_slope.z);
                self->goal_position.y = self->goal_target.y - start_slope.w * start_distance;
                self->goal_position.z = self->goal_target.z + start_yaw.w * (start_distance * start_slope.z);
                self->mode_step++;
                return;
            }

            break;
        case 1:
            if (self->mode_substep == 0)
            {
                float x = 0.1f * ((Battle24D940Object*)g_battle)->get_unk58();
                x = (float)(self->yaw + x);
                self->yaw = x;

                if (!(x < 40.0f))
                {
                    self->yaw = 40.0f;
                    self->mode_substep = 1;
                }
            }
            else
            {
                float lowered_yaw = 0.1f * ((Battle24D940Object*)g_battle)->get_unk58();
                lowered_yaw = self->yaw - lowered_yaw;
                self->yaw = lowered_yaw;

                if (lowered_yaw <= -40.0f)
                {
                    self->yaw = -40.0f;
                    self->mode_substep = 0;
                }
            }

            float distance = self->swing_distance;
            func_004CC2D0(0.017453292f * (self->yaw - 90.0f), &current_yaw);
            func_004CC2D0(0.7330383f, &current_slope);
            self->goal_position.x = self->goal_target.x + current_yaw.z * (distance * current_slope.z);
            self->goal_position.y = self->goal_target.y - current_slope.w * distance;
            self->goal_position.z = self->goal_target.z + current_yaw.w * (distance * current_slope.z);
            break;
        }
    }
}

struct ByteClearOwnertext_0024DBF0
{
    u8 unk00[0x64A];
    u8 unk64a;
};

struct Battle24DBF0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4E8];
    u8 unk558;
    u8 unk559[0x5];
    u8 unk55e;
    u8 unk55f[0x14];
    u8 unk573;
    u8 unk574[0x124];
    float unk698;
    u8 unk69c[0x3B4];
    FieldVec4A unka50;
    FieldVec4A unka60;
};

/**
 * @brief Test whether a party member is the active one.
 * @param state Battle state.
 * @param member Party member number.
 * @return True if the member is active.
 */
static inline bool is_active_member(const BattleStatus* state, s32 member)
{
    return state->controlled_member == member;
}

/**
 * @brief Follow the controlled actor and look ahead in the direction it moves.
 * Distance and pitch depend on the player's camera settings.
 * @param self Battle camera.
 */
void update_follow_camera(BattleCamera* self)
{
    FieldVec4A goal;
    FieldVec4A delta;
    FieldVec4A motion;
    FieldVec4A last_motion;
    FieldVec4A step;
    self->yaw = 0.0f;
    Battle24DBF0Object* actor = (Battle24DBF0Object*)self->followed_actor;
    s32 kind = actor->unk573;

    if (g_battle->unk2c_bits.is_versus == 0 && is_active_member(g_battle->status, actor->unk558) && actor->unk55e == 0xB && kind >= 0 && kind <= 2)
    {
        self->goal_distance_scale = 0.8f;
        self->mode_substep = 0x18;
    }
    else
    {
        self->mode_substep = self->mode_substep - (s16)(s32)g_battle->frame_ticks;

        if (self->mode_substep <= 0)
        {
            self->mode_substep = 0;
            self->goal_distance_scale = 1.0f;
        }
    }

    goal = ((Battle24DBF0Object*)self->followed_actor)->unk60;
    self->sight_point = goal;
    float height = ((Battle24DBF0Object*)self->followed_actor)->unk698;
    self->sight_point.y -= 0.74f * height;

    if (self->mode == 0)
    {
        motion = ((Battle24DBF0Object*)self->followed_actor)->unka50;
        last_motion = ((Battle24DBF0Object*)self->followed_actor)->unka60;

        if (!(vector_length(&motion) <= 35.0f))
        {
            func_004CF5E0(&motion);
            motion.x *= 35.0f;
            motion.y *= 35.0f;
            motion.z *= 35.0f;
        }

        if (!(vector_length(&last_motion) <= 35.0f))
        {
            func_004CF5E0(&last_motion);
            last_motion.x *= 35.0f;
            last_motion.y *= 35.0f;
            last_motion.z *= 35.0f;
        }

        delta = motion;
        float ratio = 0.02f + 0.001f * vector_length(&delta);
        step = motion;
        delta = step;
        delta.x -= last_motion.x;
        delta.y -= last_motion.y;
        delta.z -= last_motion.z;
        float change = vector_length(&delta);

        if (!(change < 5.0f) || change <= 0.01f || ((Battle24DBF0Object*)self->followed_actor)->unk55e == 0)
        {
            step.x *= 17.5f;
            step.y *= 12.0f;
            step.z *= 17.5f;
            ratio *= 1.8f;
        }
        else
        {
            step.x *= 15.5f;
            step.y *= 10.0f;
            step.z *= 15.5f;
        }

        float ticks = g_battle->frame_step;

        if (ticks < 0.1f)
        {
            ticks = 1.0f;
        }

        float scale = 1.0f / ticks;
        step.x *= scale;
        step.y *= scale;
        step.z *= scale;
        step.x -= self->look_ahead.x;
        step.y -= self->look_ahead.y;
        step.z -= self->look_ahead.z;
        step.x *= ratio;
        step.y *= ratio;
        step.z *= ratio;
        self->look_ahead.x += step.x;
        self->look_ahead.y += step.y;
        self->look_ahead.z += step.z;
        goal.x += self->look_ahead.x;
        goal.y += self->look_ahead.y;
        goal.z += self->look_ahead.z;
    }

    clear_vector((LibVector4*)&self->target_offset);
    self->target_offset.w = 1.0f;

    if (!(g_battle->settings->battle_camera_distance & 0xFF))
    {
        self->target_offset.y = -160.0f;
        self->target_offset.z = -150.0f;
    }
    else
    {
        self->target_offset.y = -150.0f;
        self->target_offset.z = -250.0f;
    }

    delta = self->goal_target = goal;
    delta.x += self->target_offset.x;
    delta.y += self->target_offset.y;
    delta.z += self->target_offset.z;
    float distance = self->follow_distance;

    if (!(self->wide_view_time <= 0.0f))
    {
        distance = 2200.0f;
    }

    if (g_battle->settings->battle_camera_mode == 1)
    {
        distance += 350.0f;
    }

    if (!(distance <= 2200.0f))
    {
        distance = 2200.0f;
    }

    float pitch;

    if (!(g_battle->settings->battle_camera_distance & 0xFF))
    {
        pitch = 38.0f;
    }
    else
    {
        pitch = 19.0f;
    }

    place_on_orbit(self->goal_position, delta, self->yaw, pitch, distance);
}

/**
 * @brief Add x, y and z of a vector to another one.
 * @param vector Vector to change; w is kept.
 * @param other Vector to add.
 */
static inline void add_in_place(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x += other.x;
    vector.y += other.y;
    vector.z += other.z;
    FieldVec4A copy;
    copy = vector;
}

/**
 * @brief Scale x, y and z of a vector.
 * @param vector Vector to change; w is kept.
 * @param scale Factor.
 */
static inline void scale_xyz(FieldVec4A& vector, float scale)
{
    vector.x *= scale;
    vector.y *= scale;
    vector.z *= scale;
}

/**
 * @brief Add x, y and z of two vectors.
 * @param first First vector; its w is kept.
 * @param second Second vector.
 * @return Sum.
 */
static inline FieldVec4A sum_vectors(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A sum = first;
    sum.x += second.x;
    sum.y += second.y;
    sum.z += second.z;
    return sum;
}

/**
 * @brief Show the followed actor and its target, turning sideways to the line between them.
 * @param self Battle camera.
 */
void update_target_camera(BattleCamera* self)
{
    float height;
    FieldVec4A view;
    FieldVec4A motion;
    FieldVec4A target_motion;
    FieldVec4A step;
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A direction;
    FieldVec4A step_copy;
    FieldVec4A scaled_copy;
    FieldVec4A shake_copy;
    FieldVec4A position_copy;
    FieldVec4A last;
    motion = self->followed_actor->last_movement;
    target_motion = self->followed_actor->previous_movement;

    if (!(vector_length(&motion) <= 35.0f))
    {
        func_004CF5E0(&motion);
        scale_xyz(motion, 35.0f);
    }

    if (!(vector_length(&target_motion) <= 35.0f))
    {
        func_004CF5E0(&target_motion);
        scale_xyz(target_motion, 35.0f);
    }

    float ratio = 0.02f + 0.001f * vector_length(&motion);

    if (!(ratio <= 0.2f))
    {
        ratio = 0.2f;
    }

    step = motion;
    view = step;
    view.x -= target_motion.x;
    view.y -= target_motion.y;
    view.z -= target_motion.z;
    float speed = vector_length(&view);

    if (!(speed <= 90.0f))
    {
        speed = 90.0f;
    }

    if (!(speed < 5.0f) || speed <= 0.01f)
    {
        scale_xyz(step, 20.0f);
        ratio *= 1.85f;
    }
    else
    {
        scale_xyz(step, 20.0f);
    }

    float ticks = g_battle->frame_step;

    if (ticks < 0.1f)
    {
        ticks = 1.0f;
    }

    scale_xyz(step, 1.0f / ticks);
    subtract_in_place(step, self->look_ahead);
    step_copy = step;
    step.x *= ratio;
    step.y *= ratio;
    step.z *= ratio;
    step.w *= ratio;
    scaled_copy = step;
    add_in_place(self->look_ahead, step);
    shake_copy = self->look_ahead;
    position = self->followed_actor->position;
    BattleActor* target = self->followed_actor->target;

    if (target == 0)
    {
        target_position = self->followed_actor->destination;
    }
    else
    {
        target_position = target->position;
    }

    float yaw = func_00142148(target_position.z - position.z, target_position.x - position.x);
    yaw = 180.0f * yaw / 3.1415927f;

    if (yaw < -90.0f)
    {
        yaw += 180.0f;
    }
    else if (!(yaw <= 90.0f))
    {
        yaw -= 180.0f;
    }

    self->goal_yaw = yaw;
    float goal = self->goal_yaw;
    float turn = self->yaw - goal;
    float amount = ee_abs(turn);

    if (!(amount <= 25.0f))
    {
        self->turn_delay += g_battle->frame_step;

        if (self->turn_delay < 50.0f)
        {
            amount *= 0.25f;
        }
    }
    else
    {
        self->turn_delay = 0.0f;
    }

    float move = 0.1f * amount;

    if (!(move <= 2.25f))
    {
        move = 2.25f;
    }

    move *= g_battle->frame_step;

    if (!(turn <= 0.0f))
    {
        self->yaw -= move;

        if (self->yaw < goal)
        {
            self->yaw = goal;
        }
    }
    else
    {
        self->yaw += move;

        if (!(self->yaw <= goal))
        {
            self->yaw = goal;
        }
    }

    float size;

    if (target != 0 && target->height > self->followed_actor->height)
    {
        size = target->height;
    }
    else
    {
        size = self->followed_actor->height;
    }

    if (!(target_position.y <= position.y))
    {
        size += target_position.y - position.y;
        position.y = target_position.y;
    }
    else
    {
        size += position.y - target_position.y;
    }

    float distance = 2.65f * size;
    float tilt = 0.0f;
    float rise;

    if (distance < 1200.0f)
    {
        self->goal_distance_scale = 1200.0f / distance;
        distance = 1200.0f;

        if (!(self->goal_distance_scale <= 1.4634147f))
        {
            self->goal_distance_scale = 1.4634147f;
        }

        rise = -(0.42f * size);
    }
    else
    {
        rise = 0.45f * -(size - 0.35f * (distance - 1200.0f));

        if (!(rise <= -100.0f))
        {
            rise = -100.0f;
        }

        tilt += 0.0075f * (distance - 1200.0f);

        if (!(tilt <= 14.0f))
        {
            tilt = 14.0f;
        }

        self->goal_distance_scale = 1.0f;
    }

    func_004CC2D0(0.017453292f * self->yaw, &direction);
    float side = 30.0f * direction.w;
    float forward = -30.0f * direction.z;
    self->target_offset.x = side;
    self->target_offset.y = rise;
    self->target_offset.z = forward;
    self->target_offset.w = 1.0f;
    self->sight_point = position;
    float height2 = self->followed_actor->height;
    self->sight_point.y -= 0.74f * height2;
    add_in_place(position, self->look_ahead);
    position_copy = position;
    view = sum_vectors(self->goal_target = position, self->target_offset);
    last = view;
    place_on_orbit(self->goal_position, view, self->yaw, 6.0f + tilt, distance);

    BattleStageHolder* stage = g_battle->app->stage_holder;

    if (stage != 0)
    {
        void* ground = stage->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->goal_position, (Battle265660Object3*)&height);

            if (!(self->goal_position.y <= height - 30.0f))
            {
                self->goal_position.y = height - 30.0f;
            }
        }
    }
}

/**
 * @brief Keep the acting actor, its target and the focus position on the screen during a skill or a spell.
 * @param self Battle camera.
 */
void update_action_camera(BattleCamera* self)
{
    float ground_y;
    FieldVec4B near_position;
    FieldVec4B far_position;
    FieldVec4B center;
    FieldVec4B delta;
    FieldVec4A point;
    FieldVec4A turn;
    FieldVec4A side_turn;
    float turn_size;
    float width;
    float min_side;
    float max_side;
    float max_y;
    float min_y;
    float yaw;
    float distance;
    float height;
    float rise;
    float tilt;
    BattleActor* near = self->followed_actor;
    near_position.set(near->position);

    if (self->mode == 4 || self->uses_focus_position == 0)
    {
        if (near->target == 0)
        {
            far_position.set(near->destination);
        }
        else
        {
            far_position.set(near->target->position);
        }
    }
    else
    {
        far_position.set(self->focus_position);
    }

    float goal = self->goal_yaw;
    float change = self->yaw - goal;
    turn_size = ee_abs(change);
    float step = 0.1f * turn_size;

    if (!(step <= 8.0f))
    {
        step = 8.0f;
    }

    step *= g_battle->frame_step;

    if (!(change <= 0.0f))
    {
        self->yaw -= step;

        if (self->yaw < goal)
        {
            self->yaw = goal;
        }
    }
    else
    {
        self->yaw += step;

        if (!(self->yaw <= goal))
        {
            self->yaw = goal;
        }
    }

    delta.set(near_position);
    delta -= far_position;
    center = near_position - delta * 0.5f;
    min_side = 3.4028235e38f;
    max_side = -3.4028235e38f;
    min_y = 3.4028235e38f;
    max_y = -3.4028235e38f;
    yaw = func_00142148(far_position.z - near_position.z, far_position.x - near_position.x);
    func_004CC2D0(-yaw, &turn);

    for (s32 i = 0; i < 3; i++)
    {
        float bottom;
        float radius;

        if (i == 0)
        {
            point = *(FieldVec4A*)&near_position;
            radius = near->radius;
            bottom = point.y - near->height;
        }
        else if (i == 1 && (self->mode == 4 || (self->framed_objects & 1)))
        {
            BattleActor* far = near->target;

            if (far != 0)
            {
                point = far->position;
                radius = far->radius;
                bottom = point.y - far->height;
            }
            else
            {
                point = near->destination;
                radius = 0.0f;
                bottom = point.y;
            }
        }
        else if (i == 2 && self->mode != 4 && (self->framed_objects & 2))
        {
            point = self->focus_position;

            if (self->focus_shape == 1)
            {
                radius = self->focus_radius;
                bottom = point.y - self->focus_height;
            }
            else
            {
                radius = self->focus_radius;
                point.y += radius;
                bottom = point.y - 2.0f * radius;
            }
        }
        else
        {
            continue;
        }

        if (max_y < point.y)
        {
            max_y = point.y;
        }

        if (!(min_y <= bottom))
        {
            min_y = bottom;
        }

        float side = turn.z * (point.x - center.x) - turn.w * (point.z - center.z);

        if (!(min_side <= side - radius))
        {
            min_side = side - radius;
        }

        if (max_side < side + radius)
        {
            max_side = side + radius;
        }
    }

    width = max_side - min_side;
    height = max_y - min_y;
    func_004CC2D0(yaw, &turn);
    float middle = min_side + 0.5f * width;
    center.x += middle * turn.z;
    center.y = max_y;
    center.z += middle * turn.w;
    center.w = 1.0f;
    distance = self->projection_distance * ((width + 0.45f * width) / 512.0f);
    float size = 1.5f * height;
    float depth = self->camera->pixel_aspect * (self->projection_distance * ((size + 0.32f * size) / 416.0f));
    distance = distance > depth ? distance : depth;

    if (self->mode == 5)
    {
        distance += self->focus_distance;
    }

    tilt = 0.0f;

    if (distance < 1200.0f)
    {
        self->goal_distance_scale = 1200.0f / distance;
        distance = 1200.0f;

        if (!(self->goal_distance_scale <= 1.7910448f))
        {
            self->goal_distance_scale = 1.7910448f;
        }

        rise = -(0.42f * height);
    }
    else
    {
        rise = 0.48f * -(height - 0.35f * (distance - 1200.0f));

        if (!(rise <= -100.0f))
        {
            rise = -100.0f;
        }

        tilt += 0.0075f * (distance - 1200.0f);

        if (!(tilt <= 14.0f))
        {
            tilt = 14.0f;
        }

        self->goal_distance_scale = 1.1f;
    }

    if (self->mode == 5)
    {
        tilt += 6.0f;
    }

    if ((self->is_mode_new == 0 && turn_size < 3.5f && !(distance * (1.0f / self->goal_distance_scale) - self->last_distance <= 10.0f)) || !(self->last_distance_scale - self->goal_distance_scale <= 0.02f))
    {
        self->move_delays[0] = 10.0f;
        self->move_delays[1] = 10.0f;
        self->scale_delays[0] = 12.0f;
    }
    else
    {
        self->move_delays[0] = 22.0f;
        self->move_delays[1] = 22.0f;
        self->scale_delays[0] = 24.0f;
    }

    func_004CC2D0(0.017453292f * self->yaw, &side_turn);
    float side_x = 30.0f * side_turn.w;
    float side_z = -30.0f * side_turn.z;
    self->target_offset.x = side_x;
    self->target_offset.y = rise;
    self->target_offset.z = side_z;
    self->target_offset.w = 1.0f;
    self->goal_target.x = center.x;
    self->goal_target.y = center.y;
    self->goal_target.z = center.z;
    self->goal_target.w = center.w;
    self->sight_point = *(FieldVec4A*)&center;
    float target_height = self->followed_actor->height;
    self->sight_point.y -= 0.74f * target_height;
    delta = (FieldVec4B&)self->goal_target + (FieldVec4B&)self->target_offset;
    place_on_orbit(self->goal_position, delta, self->yaw, 6.0f + tilt, distance);
    self->last_distance = distance * (1.0f / self->distance_scale);
    self->last_distance_scale = self->distance_scale;
    self->is_mode_new = 0;

    BattleStageHolder* ground = g_battle->app->stage_holder;

    if (ground != 0)
    {
        void* map = ground->stage;

        if (map != 0)
        {
            battle_sample_ground_height((BattleStage*)map, &self->goal_position, (Battle265660Object3*)&ground_y);

            if (!(self->goal_position.y <= ground_y - 30.0f))
            {
                self->goal_position.y = ground_y - 30.0f;
            }
        }
    }
}

struct Battle24F440Row
{
    float x;
    float y;
    float z;
    float w;
};

struct Battle24F440Matrix
{
    Battle24F440Row rows[4];
};

/**
 * @brief Turn a direction by the camera's yaw, in place.
 * @param direction Direction to turn.
 * @return The direction.
 */
FieldVec4A* BattleCamera::turn_by_yaw(FieldVec4A* direction)
{
    FieldVec4A angles;
    FieldVec4A look_at;
    FieldVec4A turn;
    Battle24F440Matrix matrix;
    FieldVec4A copy;
    FieldVec4A result;
    look_at = target;
    angles.x = look_at.x - position.x;
    angles.z = look_at.z - position.z;
    float angle = angles.z == 0.0f ? 0.0f : func_00142148(-angles.x, angles.z);
    angles.y = angle;
    func_004CC2D0(0.5f * angle, &turn);
    float sine = turn.z;
    float cosine = turn.w;
    float length = ee_sqrt_in_place(sine * sine + cosine * cosine);

    if (length != 0.0f)
    {
        sine /= length;
        cosine /= length;
    }

    func_004CFF80(&matrix);
    float square = cosine * cosine;
    float across = 2.0f * sine * cosine;
    float along = 1.0f - 2.0f * square;
    matrix.rows[1].y = 1.0f;
    matrix.rows[0].x = along;
    matrix.rows[2].x = across;
    matrix.rows[0].z = -across;
    matrix.rows[2].z = along;
    matrix.rows[3].w = 1.0f;
    func_004CF6C0(&result, &matrix, direction);
    copy = *direction = result;
    return direction;
}

/**
 * @brief Create the battle camera in the introduction mode, without an actor to follow.
 * @param display Display the camera draws to.
 */
BattleCamera::BattleCamera(void* display) : BattleCameraElement(display)
{
    goal_position.x = 0;
    goal_position.y = -1000.0f;
    goal_position.z = -2000.0f;
    goal_position.w = 1.0f;
    clear_vector((LibVector4*)&goal_target);
    clear_vector((LibVector4*)&position_offset);
    clear_vector((LibVector4*)&target_offset);
    clear_vector((LibVector4*)&sight_point);
    clear_vector((LibVector4*)&look_ahead);
    clear_vector((LibVector4*)&shake_amplitude);
    orientation_matrix.set_identity();
    mode_step = 0;
    mode_substep = 0;
    is_shot_mirrored = 0;
    is_shot_random = 0;
    followed_actor = 0;
    aperture = 2.9f;
    LibCamera* renderer_camera = camera;
    float new_aperture = aperture;

    if (new_aperture < 1.0f)
    {
        new_aperture = 1.0f;
    }

    if (!(new_aperture <= 44.0f))
    {
        new_aperture = 44.0f;
    }

    renderer_camera->aperture = new_aperture;
    renderer_camera->track_focus_distance = 1;
    renderer_camera->focus_distance = camera->projection_distance;
    projection_distance = 0.5f * (renderer_camera->screen_max.x - renderer_camera->screen_min.x) / tanf(0.5f * renderer_camera->horizontal_fov);
    yaw = 0;
    goal_yaw = 0;
    turn_delay = 0;
    move_delays[0] = 1.0f;
    move_delays[1] = 1.0f;
    scale_delays[0] = 8.0f;
    scale_delays[1] = 8.0f;
    speed = 0;
    max_speed = 0;
    acceleration = 0;
    goal_distance_scale = 1.0f;
    scale_speed = 0;
    max_scale_speed = 0;
    scale_acceleration = 0;
    goal_roll = 0;
    roll_speed = 0;
    max_roll_speed = 0;
    roll_acceleration = 0;
    mode_time = 0;
    swing_time = 0;
    unk178 = 0;
    shake_time_left = 0;
    shake_duration = 0;
    shake_falloff = 0;
    obstacle_height = 0;
    obstacle_yaw = 0;
    mode_time_left = 0;
    intro_duration_scale = 1.0f;
    focus_distance = 0;
    swing_distance = 0;
    wide_view_time = 0;
    is_intro_over = 0;
    is_mode_new = 0;
    unk20b = 0;
    measures_target_distance = 1;
    mode = 10;
    framed_side = 0;
    closeup_kind = 0;
    intro_kind = 0;
    introduced_enemy = 0;
}
