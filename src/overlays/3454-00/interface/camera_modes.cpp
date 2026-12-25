#include "overlays/3454-00/interface/camera_modes.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/interface/camera_element.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/enemy_intro_camera.h"

struct Battle24A5B0Object
{
    u8 unk00[0x24];
    float unk24;
    u8 unk28[0xC];
    float unk34;
    u8 unk38[0x2C];
    float unk64;
    u8 unk68[0xC];
    float unk74;
    u8 unk78[0x8];
    FieldVec4A unk80;
    u8 unk90[0xB0];
    s16 unk140;
    u8 unk142[0x6];
    s32 unk148;
    u8 unk14c[0x18];
    float unk164;
    float unk168;
    u8 unk16c[0x28];
    s32 unk194;
    float unk198;
    s32 unk19c;
    u8 unk1a0[0x65];
    u8 unk205;
    u8 unk206[0xA];
    s32 unk210;
    u8 unk214[0x18];
    float unk22c;
    u8 unk230[0x4];
    s32 unk234;
    s32 unk238;
};

/**
 * @brief Run the camera's current mode, then move the camera towards the goals the mode has set.
 * @param self Battle camera.
 */
void update_camera_mode(Battle24A5B0Object* self)
{
    u8 mode = self->unk205;

    if (mode != 0x12)
    {
        if (mode == 10)
        {
            update_intro_camera((Battle24BFB0Object2*)self);
        }
        else if (self->unk148 != 0)
        {
            switch (mode)
            {
            case 0x10:
                if (self->unk140 == 0)
                {
                    self->unk64 = self->unk24 - 2500.0f;
                    self->unk74 = self->unk34 - 3800.0f;
                    self->unk194 = 0x3A83126F;
                    self->unk198 = 11.0f;
                    self->unk19c = 0x3CA3D70A;
                    self->unk140++;
                }

                break;
            case 0xE:
                update_boss_dying_camera((Battle248220Object2*)self);
                break;
            case 0xF:
                self->unk22c -= g_battle->frame_ticks;

                switch (self->unk140)
                {
                case 0:
                    collect_closeup_players((Battle249180Object*)self);
                    self->unk238 = self->unk148;
                    self->unk140++;
                case 1:
                    self->unk234 = self->unk210;
                    self->unk168 = self->unk164;
                    self->unk140++;
                case 2:
                    turn_camera_to_goal((Battle2484F0Object*)self);
                    frame_closeup_actors((Battle248AA0Object*)self, 0.0f, 1.0f);
                    break;
                }

                break;
            case 8:
                update_closeup_camera((Battle24C1D0Object*)self);
                break;
            case 9:
                update_defeat_camera((Battle24CBA0Object*)self);
                break;
            case 0x11:
                update_swinging_camera((Battle24D940Object2*)self);
                break;
            case 0xD:
            case 7:
                update_near_camera((Battle24D4E0Object2*)self);
                break;
            case 0xB:
            case 1:
                update_far_camera((Battle24D7A0Object*)self);
                break;
            case 2:
                update_group_camera((Battle24CE20Object3*)self);
                break;
            case 3:
                update_target_camera((Battle24E280Object2*)self);
                break;
            case 5:
            case 4:
                update_action_camera((Battle24EB80Object*)self);
                break;
            case 0xC:
            case 0:
                update_follow_camera((Battle24DBF0Object3*)self);
                break;
            }
        }

        clear_vector((LibVector4*)&self->unk80);
        u32 final_mode = self->unk205;

        if (final_mode > 1 && (final_mode - 3) > 4 && final_mode != 0xD)
        {
            if (final_mode == 2)
            {
                if (g_battle->unk2c_bits.is_versus == 0)
                {
                    goto block_35;
                }

                goto block_37;
            }

        block_35:

            if (final_mode == 0x12)
            {
                goto block_37;
            }
        }
        else
        {
        block_37:
            avoid_camera_obstacles((Battle24A140Object*)self);
        }

        move_camera_to_goal((Battle249C70Object3*)self);
        move_camera_scale_and_roll((Battle249AD0Object*)self);
    }
}

struct Battle24A850Matrix
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
};

struct Battle24A850Object4
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle24A850Object7* unk40;
    u8 unk44[0x4];
    float unk48;
    u8 unk4c[0x14];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x50];
    float unkd0;
    float unkd4;
    float unkd8;
    u8 unkdc[0x4];
    FieldVec4A unke0;
    u8 unkf0[0x10];
    Battle24A850Matrix unk100;
    u8 unk140[0x18];
    float unk158;
    u8 unk15c[0x4];
    float unk160;
    u8 unk164[0x18];
    float unk17c;
    u8 unk180[0x40];
    float unk1c0;
    float unk1c4;
    float unk1c8;
    u8 unk1cc[0xC];
    float unk1d8;
    u8 unk1dc[0x30];
    u8 unk20c;
};

struct Battle24A850Object7
{
    u8 unk00[0x244];
    float unk244;
    u8 unk248[0x4];
    float unk24c;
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
static inline void set_angle(Battle24A850Object7* camera, float angle)
{
    if (angle < 1.0f)
    {
        angle = 1.0f;
    }

    if (!(angle <= 44.0f))
    {
        angle = 44.0f;
    }

    camera->unk24c = angle;
}

/**
 * @brief Update the battle camera: run its mode, count its timers down, apply the shake and keep it above the ground.
 * @param self Battle camera.
 */
void update_battle_camera(Battle24A850Object4* self)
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
        float angle = self->unk48;
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        axis.w = angle;
        func_004CD810(&rotation, axis_ptr);
        func_004CE980(&matrix, &rotation);
        self->unk100 = matrix;
        view = self->unk100;
        update_camera_mode((Battle24A5B0Object*)self);

        if (self->unk20c != 0)
        {
            delta = self->unk60;
            delta.x -= self->unk70.x;
            delta.y -= self->unk70.y;
            delta.z -= self->unk70.z;
            self->unk160 = vector_length(&delta);
        }

        self->unk40->unk244 = self->unk160;
        set_angle(self->unk40, self->unk158);

        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 6)
        {
            if (!(self->unk17c <= 0.0f))
            {
                self->unk17c -= g_battle->frame_ticks;
            }

            if (!(self->unk1d8 <= 0.0f))
            {
                self->unk1d8 -= g_battle->frame_ticks;
            }

            if (!(self->unk1c0 <= 0.0f))
            {
                float strength = get_strength(self->unk1c0, self->unk1c4 * self->unk1c8);

                float amount;

                if (self->unke0.w != 999.9f)
                {
                    offset = self->unke0;
                    offset.x -= self->unk20.x;
                    offset.y -= self->unk20.y;
                    offset.z -= self->unk20.z;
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

                amount = strength * get_random(-self->unkd0, self->unkd0);
                self->unk20.x += amount;
                self->unk30.x += amount;
                amount = strength * get_random(-self->unkd4, self->unkd4);
                self->unk20.y += amount;
                self->unk30.y += amount;
                amount = strength * get_random(-self->unkd8, self->unkd8);
                self->unk20.z += amount;
                self->unk30.z += amount;
                self->unk1c0 -= g_battle->frame_step;
            }
        }

        BattleStageHolder* stage = g_battle->app->stage_holder;

        if (stage != 0)
        {
            void* ground = stage->stage;

            if (ground != 0)
            {
                battle_sample_ground_height((BattleStage*)ground, &self->unk60, (Battle265660Object3*)&height);

                if (!(self->unk20.y <= height - 18.0f))
                {
                    self->unk20.y = height - 18.0f;
                }
            }
        }

        apply_camera_state((Battle244780Object3*)self);
    }
}

struct Battle24AD50Object3
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle24AD50Object4* unk40;
    u8 unk44[0x8];
    float unk4c;
    float unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xA0];
    s16 unk140;
    s16 unk142;
    u8 unk144[0x18];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x8];
    float unk170;
    u8 unk174[0x10];
    float unk184;
    float unk188;
    float unk18c;
    u8 unk190[0x4];
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0x38];
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    float unk1f0;
    float unk1f4;
    u8 unk1f8[0x10];
    u8 unk208;
    s8 unk209;
};

struct Battle24AD50Object4
{
    u8 unk00[0x278];
    float unk278;
};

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
void update_intro_sweep(Battle24AD50Object3* self)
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

    switch (self->unk140)
    {
    case 0:
        self->unk50 = 0.4f;
        self->unk4c = 1.45f;
        self->unk1a0 = 0.92f;
        measure_fighter_bounds((Battle249820Object2*)self, 2, 0.0f, 0.0f, 0.0f);

        if (self->unk164 != 0.0f)
        {
            measure_fighter_bounds((Battle249820Object2*)self, 2, self->unk164, self->unk1dc, self->unk1e0);
        }

        if (self->unk208 == 3)
        {
            BattleStageHolder* stage = g_battle->app->stage_holder;

            if (stage != 0)
            {
                void* ground = stage->stage;

                if (ground != 0)
                {
                    probe.x = self->unk1dc;
                    probe.y = 0.0f;
                    probe.z = self->unk1e0;
                    probe.w = 1.0f;

                    if (!battle_sample_ground_height((BattleStage*)ground, &probe, (Battle265660Object3*)&height))
                    {
                        height = -200.0f;
                    }

                    height -= 200.0f;
                    self->unk1f0 = height;
                    self->unk1ec = height - 150.0f;
                }
            }
        }

        clear_vector((LibVector4*)&self->unk80);
        self->unk80.w = 1.0f;
        clear_vector((LibVector4*)&self->unk90);
        self->unk90.w = 1.0f;
        target.x = self->unk1dc - 0.25f * self->unk1e4;
        target.y = self->unk1f0;
        target.z = self->unk1e0 + 0.5f * self->unk1e8;
        target.w = 1.0f;
        float width = self->unk15c * ((self->unk1e4 + 0.31f * self->unk1e4) / 512.0f);
        float depth = self->unk40->unk278 * (self->unk15c * ((self->unk1e8 + 0.31f * self->unk1e8) / 416.0f));
        width = width > depth ? width : depth;
        eye.x = self->unk1dc - 0.1f * self->unk1e4;
        eye.y = 0.55f * self->unk1ec;
        eye.z = self->unk1e0 - 0.35f * width;
        eye.w = 1.0f;
        offset = target;
        offset_copy = subtract_vector(offset, eye);
        float distance = vector_length(&offset);
        self->unk30 = target;
        self->unk70 = eye;
        float zoom = self->unk1f4;
        float yaw = 20.0f + 0.05f * distance;

        if (!(yaw <= 50.0f))
        {
            yaw = 50.0f;
        }

        place_on_orbit(self->unk20, self->unk30, yaw, 8.0f, 250.0f);
        place_on_orbit(self->unk60, self->unk70, -12.0f, 20.0f, 1000.0f - (self->unk1ec - self->unk1f0));
        self->unk70.y -= 0.045f * width;
        self->unk184 = 40.0f * zoom;
        self->unk188 = 40.0f * zoom;
        self->unk18c = 48.0f * zoom;
        float delay = 0.0425f * distance;

        if (!(delay <= 90.0f))
        {
            delay = 90.0f;
        }

        if (delay < 9.0f)
        {
            delay = 9.0f;
        }

        self->unk194 = 0.1f;
        float scale = 1.0f / zoom;
        self->unk198 = delay * scale;
        self->unk19c = 5.0f * scale;
        self->unk140++;
        break;
    case 1:
        moved = self->unk20;
        subtract_in_place(moved, self->unk60);
        moved_copy = moved;
        self->unk170 += ticks;

        if (vector_length(&moved) < 95.0f && !(self->unk170 < 65.0f))
        {
            self->unk209 = 1;
            self->unk142 = 0;
            self->unk140 = 0xFF;
        }

        break;
    }

    self->unk50 += 0.02f * ticks;

    if (!(self->unk50 < 1.0f))
    {
        self->unk50 = 1.0f;
    }
}

struct Battle24B3A0Object2
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle24B3A0Object4* unk40;
    u8 unk44[0x8];
    float unk4c;
    float unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xA0];
    s16 unk140;
    s16 unk142;
    u8 unk144[0x18];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    float unk18c;
    u8 unk190[0x4];
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0x38];
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    float unk1f0;
    float unk1f4;
    u8 unk1f8[0x11];
    s8 unk209;
};

struct Battle24B3A0Object4
{
    u8 unk00[0x278];
    float unk278;
};

/**
 * @brief Battle introduction that starts far away and flies in to the enemies. Used for encounter kind 1.
 * @param self Battle camera.
 */
void update_intro_fly_in(Battle24B3A0Object2* self)
{
    FieldVec4A target;
    FieldVec4A eye;
    FieldVec4A offset;
    FieldVec4A moved;
    FieldVec4A offset_copy;
    FieldVec4A moved_copy;
    float ticks = g_battle->frame_ticks;

    switch (self->unk140)
    {
    case 0:
        self->unk50 = 0.4f;
        self->unk4c = 0.7f;
        self->unk1a0 = 1.08f;
        measure_fighter_bounds((Battle249820Object2*)self, 2, 0.0f, 0.0f, 0.0f);

        if (self->unk164 != 0.0f)
        {
            measure_fighter_bounds((Battle249820Object2*)self, 2, self->unk164, self->unk1dc, self->unk1e0);
        }

        clear_vector((LibVector4*)&self->unk80);
        self->unk80.w = 1.0f;
        clear_vector((LibVector4*)&self->unk90);
        self->unk90.w = 1.0f;
        target.x = self->unk1dc - 0.25f * self->unk1e4;
        target.y = self->unk1f0;
        target.z = self->unk1e0 + 0.5f * self->unk1e8;
        target.w = 1.0f;
        float width = self->unk15c * ((self->unk1e4 + 0.31f * self->unk1e4) / 512.0f);
        float depth = self->unk40->unk278 * (self->unk15c * ((self->unk1e8 + 0.31f * self->unk1e8) / 416.0f));
        width = width > depth ? width : depth;
        eye.x = self->unk1dc - 1.2f * self->unk1e4;
        eye.y = 0.5f * self->unk1ec;
        eye.z = self->unk1e0 - 0.25f * width;
        eye.w = 1.0f;
        self->unk30 = target;
        self->unk70 = eye;
        float zoom = self->unk1f4;
        float yaw = -130.0f;
        place_on_orbit(self->unk20, self->unk30, yaw, 22.0f, 5300.0f);
        float distance = 1750.0f - (self->unk1ec - self->unk1f0);

        if (distance < 2000.0f)
        {
            distance = 2000.0f;
        }

        place_on_orbit(self->unk60, self->unk70, -24.0f, 19.0f, distance);
        self->unk30.x += 400.0f;
        self->unk30.z -= 900.0f;
        offset = self->unk30;
        subtract_in_place(offset, self->unk70);
        offset_copy = offset;
        float length = vector_length(&offset);
        self->unk184 = 30.0f * zoom;
        self->unk188 = 30.0f * zoom;
        self->unk18c = 40.0f * zoom;
        float delay = 0.05f * length;

        if (!(delay <= 70.0f))
        {
            delay = 70.0f;
        }

        if (delay < 55.0f)
        {
            delay = 55.0f;
        }

        self->unk194 = 0.1f;
        float scale = 1.0f / zoom;
        self->unk198 = delay * scale;
        self->unk19c = 12.0f * scale;
        self->unk140++;
        break;
    case 1:
        moved = self->unk20;
        subtract_in_place(moved, self->unk60);
        moved_copy = moved;

        if (vector_length(&moved) < 90.0f)
        {
            self->unk209 = 1;
            self->unk142 = 0;
            self->unk140 = 0xFF;
        }

        break;
    }

    self->unk50 += 0.01f * ticks;

    if (!(self->unk50 < 1.0f))
    {
        self->unk50 = 1.0f;
    }
}

struct Battle24B930Object2
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle24B930Object4* unk40;
    u8 unk44[0x8];
    float unk4c;
    float unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xA0];
    s16 unk140;
    s16 unk142;
    u8 unk144[0x18];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    float unk18c;
    u8 unk190[0x4];
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0x38];
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    float unk1f0;
    float unk1f4;
    u8 unk1f8[0x11];
    s8 unk209;
};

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

struct Battle24B930Object4
{
    u8 unk00[0x278];
    float unk278;
};

/**
 * @brief Battle introduction that starts behind the enemies and backs away in a straight line until all of them are visible.
 * Used for encounter kind 3. A versus battle would frame both sides.
 * @param self Battle camera.
 */
void update_intro_pull_back(Battle24B930Object2* self)
{
    FieldVec4A target;
    FieldVec4A eye;
    FieldVec4A offset;
    FieldVec4A moved;
    FieldVec4A offset_copy;
    FieldVec4A moved_copy;
    float ticks = ((Battle24B930Object*)g_battle)->unk58;

    switch (self->unk140)
    {
    case 0:
        u8 wide = ((Battle24B930Object*)g_battle)->unk2c_bits.bit7;
        self->unk50 = 0.4f;
        self->unk4c = 0.75f;
        self->unk1a0 = 0.92f;

        if (wide)
        {
            measure_fighter_bounds((Battle249820Object2*)self, 0, 0.0f, 0.0f, 0.0f);

            if (self->unk164 != 0.0f)
            {
                measure_fighter_bounds((Battle249820Object2*)self, 0, self->unk164, self->unk1dc, self->unk1e0);
            }
        }
        else
        {
            measure_fighter_bounds((Battle249820Object2*)self, 2, 0.0f, 0.0f, 0.0f);

            if (self->unk164 != 0.0f)
            {
                measure_fighter_bounds((Battle249820Object2*)self, 2, self->unk164, self->unk1dc, self->unk1e0);
            }
        }

        clear_vector((LibVector4*)&self->unk80);
        self->unk80.w = 1.0f;
        clear_vector((LibVector4*)&self->unk90);
        self->unk90.w = 1.0f;
        target.x = self->unk1dc;
        target.y = self->unk1f0 - 550.0f;
        target.z = 2300.0f + (self->unk1e0 + 1.2f * self->unk1e8);
        target.w = 1.0f;
        float width = self->unk15c * ((self->unk1e4 + 0.31f * self->unk1e4) / 512.0f);
        float depth = self->unk40->unk278 * (self->unk15c * ((self->unk1e8 + 0.31f * self->unk1e8) / 416.0f));
        width = width > depth ? width : depth;

        if (wide)
        {
            eye.x = self->unk1dc;
            eye.y = 0.3f * self->unk1ec;
            eye.z = self->unk1e0 - 0.1f * width;
            eye.w = 1.0f;
        }
        else
        {
            eye.x = self->unk1dc;
            eye.y = 0.5f * self->unk1ec;
            eye.z = self->unk1e0 - 0.25f * width;
            eye.w = 1.0f;
        }

        self->unk30 = target;
        self->unk70 = eye;
        float zoom = self->unk1f4;
        place_on_orbit(self->unk20, self->unk30, 0.0f, -10.0f, 200.0f);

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

        place_on_orbit(self->unk60, self->unk70, 0.0f, 20.0f, width);

        if (wide)
        {
            self->unk70.z -= 150.0f;
        }
        else
        {
            self->unk70.z -= 350.0f;
        }

        offset = self->unk30;
        subtract_in_place(offset, self->unk70);
        offset_copy = offset;
        float distance = vector_length(&offset);
        self->unk184 = 32.0f * zoom;
        self->unk188 = 32.0f * zoom;
        self->unk18c = 42.0f * zoom;
        float delay = 0.019f * distance;

        if (!(delay <= 95.0f))
        {
            delay = 95.0f;
        }

        if (delay < 65.0f)
        {
            delay = 65.0f;
        }

        self->unk194 = 0.1f;
        float scale = 1.0f / zoom;
        self->unk198 = delay * scale;
        self->unk19c = 3.5f * scale;
        self->unk140++;
        break;
    case 1:
        moved = self->unk20;
        subtract_in_place(moved, self->unk60);
        moved_copy = moved;

        if (vector_length(&moved) < 90.0f)
        {
            self->unk209 = 1;
            self->unk142 = 0;
            self->unk140 = 0xFF;
        }

        break;
    }

    self->unk50 += 0.01f * ticks;

    if (!(self->unk50 < 1.0f))
    {
        self->unk50 = 1.0f;
    }
}

struct Battle24BFB0Object2
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    u8 unk40[0xC];
    float unk4c;
    float unk50;
    u8 unk54[0x1C];
    FieldVec4A unk70;
    u8 unk80[0xC0];
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    u8 unk148[0x1C];
    s32 unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    s32 unk194;
    s32 unk198;
    s32 unk19c;
    float unk1a0;
    u8 unk1a4[0x4];
    s32 unk1a8;
    s32 unk1ac;
    u8 unk1b0[0x55];
    s8 unk205;
    s8 unk206;
    u8 unk207[0x1];
    u8 unk208;
};

struct Battle24BFB0ObjectBits545
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle24BFB0Object
{
    u8 unk00[0x545];
    union
    {
    u8 unk545;
    Battle24BFB0ObjectBits545 unk545_bits;
    };
};

/**
 * @brief Run the battle introduction, then make all actors visible and hand over to the normal camera.
 * @param self Battle camera.
 */
void update_intro_camera(Battle24BFB0Object2* self)
{
    s32 i;

    if (g_battle->status->phase > 0)
    {
        switch (self->unk208)
        {
        case 3:
        case 0:
            update_intro_sweep((Battle24AD50Object3*)self);
            break;
        case 1:
            update_intro_fly_in((Battle24B3A0Object2*)self);
            break;
        case 2:
            update_intro_pull_back((Battle24B930Object2*)self);
            break;
        case 5:
            self->unk140 = 0xFF;
            break;
        case 4:
            update_enemy_shot((Battle247B30Object3*)self);
            break;
        }

        if (self->unk140 == 0xFF && g_battle->status->phase >= 3)
        {
            self->unk50 = 1.0f;
            self->unk194 = 0;
            self->unk198 = 0;
            self->unk19c = 0;
            self->unk164 = 0;
            self->unk4c = 1.0f;
            self->unk1a0 = 1.0f;
            self->unk1a8 = 0;
            self->unk1ac = 0;

            if (g_battle->unk2c_bits.is_versus != 0)
            {
                self->unk184 = 10.0f;
                self->unk188 = 10.0f;
                self->unk18c = 10.0f;
                self->unk190 = 10.0f;
                self->unk205 = 2;
                self->unk206 = 0;
                update_group_camera((Battle24CE20Object3*)self);
            }
            else
            {
                self->unk184 = 30.0f;
                self->unk188 = 35.0f;
                self->unk18c = 10.0f;
                self->unk190 = 10.0f;
                self->unk205 = 1;
                update_far_camera((Battle24D7A0Object*)self);
            }

            self->unk30 = self->unk70;
            self->unk20 = self->unk70;
            self->unk20.y -= 220.0f;
            self->unk20.z -= 500.0f;
            self->unk140 = 0;
            self->unk142 = 0;
            self->unk144 = 0;
            self->unk146 = 0;
            BattleCharacterManager* characters = g_battle->app->characters;

            for (i = 0; i < 0xB; i++)
            {
                Battle24BFB0Object* actor = (Battle24BFB0Object*)*(s32*)((u8*)characters + i * 4 + 120);

                if (actor != 0)
                {
                    actor->unk545_bits.bit5 = 1;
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

struct Battle24C1D0Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    Battle24C1D0Lens* unk40;
    u8 unk44[0x4];
    float unk48;
    float unk4c;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xA0];
    s16 unk140;
    u8 unk142[0x6];
    Battle24C1D0Actor* unk148;
    u8 unk14c[0x10];
    float unk15c;
    u8 unk160[0x4];
    s32 unk164;
    u8 unk168[0x2C];
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0xC];
    s32 unk1b0;
    u8 unk1b4[0x53];
    u8 unk207;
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
void update_closeup_camera(Battle24C1D0Object* self)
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

    if (self->unk140 == 0)
    {
        focus = self->unk148->unk60;
        float height = self->unk148->unk698;
        s32 character_id = self->unk148->unkb84->unk00;
        s32 kind = self->unk207;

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

        self->unk30 = focus;
        self->unk70 = focus;
        self->unk194 = D_3DC5F0[kind].unk00;
        self->unk198 = D_3DC5F0[kind].unk04;
        self->unk19c = D_3DC5F0[kind].unk08;
        self->unk164 = 0;
        self->unk4c = 1.0f;
        self->unk1a0 = D_3DC5F0[kind].unk0c;
        self->unk48 = 0.0f;
        self->unk1b0 = 0;
        depth = self->unk40->unk278 * (self->unk15c * ((height + 0.38f * height) / 416.0f));
        depth *= D_3DC5F0[kind].unk10;
        clear_vector((LibVector4*)&self->unk80);
        self->unk80.w = 1.0f;
        clear_vector((LibVector4*)&self->unk90);
        self->unk90.w = 1.0f;
        center = self->unk70;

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
                self->unk48 = 0.30543262f;

                if ((func_0010CF80() & 0xFFFF) >= 0x8000)
                {
                    self->unk48 = -self->unk48;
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
                self->unk4c = 1.5f;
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
            self->unk4c = 1.1f;
            break;
        }

        place_on_orbit(self->unk20, center, yaw, pitch, distance + depth);
        place_on_orbit(self->unk60, center, side_yaw, side_pitch, side_distance + depth);

        if (kind == 7)
        {
            if (g_battle->unk2c_bits.is_versus)
            {
                s32 side = self->unk148->unk558;

                if (side == 0)
                {
                    self->unk30.x += 150.0f;
                    self->unk20.x += 150.0f;
                }
                else if (side == 1)
                {
                    self->unk30.x -= 150.0f;
                    self->unk20.x -= 150.0f;
                }
                else
                {
                    self->unk30.y += 80.0f;
                    self->unk20.y += 80.0f;
                }

                self->unk198 = 14.0f;
                self->unk19c = 4.0f;
            }
            else
            {
                self->unk30.y += 60.0f;
                self->unk20.y += 60.0f;
            }
        }

        BattleStageHolder* ground = g_battle->app->stage_holder;

        if (ground != 0)
        {
            void* map = ground->stage;

            if (map != 0)
            {
                battle_sample_ground_height((BattleStage*)map, &self->unk60, (Battle265660Object3*)&ground_y);

                if (!(self->unk60.y <= ground_y - 45.0f))
                {
                    self->unk60.y = ground_y - 45.0f;
                }
            }
        }

        self->unk140++;
    }
    else if (self->unk140 == 1)
    {
        position = self->unk148->unk60;
        self->unk70.x = position.x;
        self->unk70.z = position.z;

        if (self->unk148->unkcd5 != 0)
        {
            self->unk140++;
        }
    }
}

struct Battle24CBA0Object
{
    u8 unk00[0x20];
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c[0x4];
    FieldVec4A unk30;
    u8 unk40[0x8];
    s32 unk48;
    s32 unk4c;
    u8 unk50[0x10];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xA0];
    s16 unk140;
    s16 unk142;
    u8 unk144[0x4];
    Battle24CBA0Object2* unk148;
    u8 unk14c[0x18];
    s32 unk164;
    u8 unk168[0x2C];
    s32 unk194;
    s32 unk198;
    s32 unk19c;
    s32 unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    s32 unk1ac;
    float unk1b0;
    u8 unk1b4[0x4];
    s32 unk1b8;
    s32 unk1bc;
};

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
void update_defeat_camera(Battle24CBA0Object* self)
{
    FieldVec4A focus;
    FieldVec4A center;
    FieldVec4A start_yaw;
    FieldVec4A start_pitch;
    FieldVec4A goal_yaw;
    FieldVec4A goal_pitch;
    s32 step = self->unk140;

    if (step == 0)
    {
        focus = self->unk148->unk60;
        focus.y -= 40.0f + 1.6f * self->unk148->unk698;
        self->unk30 = focus;
        self->unk70 = focus;
        self->unk194 = 0x3B23D70A;
        self->unk198 = 0x3EE66666;
        self->unk19c = 0x3C0B4396;
        self->unk164 = 0;
        self->unk4c = 0x3F733333;
        self->unk1a0 = 0x3F666666;
        self->unk1a4 = 0;
        self->unk1a8 = 0x3951B717;
        self->unk1ac = 0x37D1B717;
        self->unk48 = 0;
        self->unk1b8 = 0x3A83126F;
        self->unk1bc = 0x36A7C5AC;
        self->unk1b0 = 600.0f;
        clear_vector((LibVector4*)&self->unk80);
        self->unk80.w = 1.0f;
        clear_vector((LibVector4*)&self->unk90);
        self->unk90.w = 1.0f;
        center = self->unk70;
        func_004CC2D0(-1.5707964f, &start_yaw);
        func_004CC2D0(1.5446163f, &start_pitch);
        self->unk20 = center.x + start_yaw.z * (50.0f * start_pitch.z);
        float start_distance = 50.0f;
        self->unk24 = center.y - start_pitch.w * start_distance;
        self->unk28 = center.z + start_yaw.w * (start_distance * start_pitch.z);
        func_004CC2D0(-1.5707964f, &goal_yaw);
        func_004CC2D0(1.5446163f, &goal_pitch);
        self->unk60 = center.x + goal_yaw.z * (950.0f * goal_pitch.z);
        float goal_distance = 950.0f;
        self->unk64 = center.y - goal_pitch.w * goal_distance;
        self->unk68 = center.z + goal_yaw.w * (950.0f * goal_pitch.z);
        self->unk140++;
        goto block_5;
    }

    if (step == 1)
    {
        self->unk142++;

        if (self->unk142 > 20)
        {
            self->unk194 = 0x3B23D70A;
            self->unk142 = 0;
            self->unk140++;
        block_5:;
        }
    }
}

struct Battle24CE20Object3
{
    u8 unk00[0x40];
    Battle24CE20Object4* unk40;
    u8 unk44[0x1C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0xAC];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    u8 unk18c[0x14];
    float unk1a0;
    u8 unk1a4[0x38];
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    u8 unk1f0[0x16];
    u8 unk206;
};

struct Battle24CE20ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle24CE20Object
{
    u8 unk00[0x18];
    BattleData_18* unk18;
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
void update_group_camera(Battle24CE20Object3* self)
{
    float height;
    float height2;
    FieldVec4A direction;
    self->unk164 = 0.0f;
    self->unk1a0 = 1.0f;
    s32 kind = self->unk206;
    measure_fighter_bounds((Battle249820Object2*)self, kind, 0.0f, 0.0f, 0.0f);

    if (self->unk164 != 0.0f)
    {
        measure_fighter_bounds((Battle249820Object2*)self, kind, self->unk164, self->unk1dc, self->unk1e0);
    }

    self->unk70.x = self->unk1dc;
    self->unk70.z = self->unk1e0;
    self->unk70.w = 1.0f;
    self->unk70.y = -45.0f;
    BattleStageHolder* stage = ((Battle24CE20Object*)g_battle)->unk18->stage_holder;

    if (stage != 0)
    {
        void* ground = stage->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->unk70, (Battle265660Object3*)&height);
            self->unk70.y = height - 40.0f;
        }
    }

    clear_vector((LibVector4*)&self->unk90);
    self->unk90.w = 1.0f;
    float width = self->unk15c * ((self->unk1e4 + 0.31f * self->unk1e4) / 512.0f);
    float depth = self->unk40->unk278 * (self->unk15c * ((self->unk1e8 + 0.31f * self->unk1e8) / 416.0f));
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

        float rise = -self->unk1ec;
        distance += 0.1f * rise;

        if (distance < 2.4f * rise)
        {
            distance = 3.25f * rise;
        }

        self->unk184 = 6.0f;
        self->unk188 = 4.0f;
        float pitch = 16.0f + 0.007f * (distance - 560.0f);

        if (!(pitch < 32.0f))
        {
            pitch = 32.0f;
        }

        place_on_orbit(self->unk60, self->unk70, self->unk164, pitch, distance);
    }
    else
    {
        if (distance < 1100.0f)
        {
            distance = 1100.0f;
        }

        float bottom = self->unk1ec;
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
            self->unk184 = 12.0f;
            self->unk188 = 10.0f;
        }
        else
        {
            self->unk184 = 18.0f;
            self->unk188 = 17.0f;
        }

        place_on_orbit(self->unk60, self->unk70, self->unk164, 35.0f, distance);
    }

    func_004CC2D0(0.017453292f * self->unk164, &direction);
    float drop;

    if (((Battle24CE20Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        if (width > depth)
        {
            float shift = 0.1f * distance;
            self->unk70.x += shift * direction.w;
            self->unk70.z -= shift * direction.z;
        }
        else
        {
            float shift = 0.12f * distance;
            self->unk70.x += shift * direction.w;
            self->unk70.z -= shift * direction.z;
        }
    }
    else if (width > depth)
    {
        drop = -(0.25f * distance) - 50.0f;
        float shift = 0.085f * distance;
        self->unk70.x += shift * direction.w;
        self->unk70.z -= shift * direction.z;
    }
    else
    {
        drop = -(0.1f * distance) - 50.0f;
        float shift = 0.125f * distance;
        self->unk70.x += shift * direction.w;
        self->unk70.z -= shift * direction.z;
    }

    float cosine = direction.w;
    self->unk60.x += -(0.52f * self->unk1ec) * cosine + -drop * cosine;
    float sine = direction.z;
    self->unk60.z += 0.52f * self->unk1ec * sine + drop * sine;
    self->unk70.y = -55.0f + 0.25f * self->unk1ec;
    BattleStageHolder* stage2 = ((Battle24CE20Object*)g_battle)->unk18->stage_holder;

    if (stage2 != 0)
    {
        void* ground = stage2->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->unk70, (Battle265660Object3*)&height2);
            self->unk70.y = -30.0f + 0.25f * self->unk1ec + height2;
        }
    }

    if (((Battle24CE20Object*)g_battle)->unk2c_bits.bit7 != 0)
    {
        self->unka0 = self->unk70;
        self->unka0.y -= 62.9f;
    }
}

struct Battle24D4E0Object2
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0x98];
    Battle24D4E0Object* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0x38];
    float unk1a0;
    u8 unk1a4[0x61];
    u8 unk205;
};

struct Battle24D4E0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Look at the followed actor from close by, as when the battle menu is open.
 * @param self Battle camera.
 */
void update_near_camera(Battle24D4E0Object2* self)
{
    FieldVec4A side;
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float pitch;
    float distance;
    func_004CC2D0(0.017453292f * self->unk164, &side);
    Battle24D4E0Object* actor = self->unk148;
    float height = actor->unk698;

    if (character_flags(actor->unkb84) & 1)
    {
        height = 85.0f;
    }

    self->unk1a0 = 1.0f;

    if (self->unk205 == 7)
    {
        self->unk90 = 100.0f * side.w;
        self->unk94 = -height;
        self->unk98 = -100.0f * side.z;
    }
    else
    {
        self->unk90 = -40.0f * side.w;
        self->unk94 = 0.38f * -height;
        self->unk98 = 40.0f * side.z;
    }

    self->unk9c = 1.0f;
    self->unk70 = self->unk148->unk60;
    self->unka0 = self->unk148->unk60;
    self->unka0.y -= 0.74f * self->unk148->unk698;
    center = self->unk70;
    center.x += self->unk90;
    center.y += self->unk94;
    center.z += self->unk98;

    if (self->unk205 == 7)
    {
        pitch = 16.0f;
        distance = 610.0f + 1.2f * height;
    }
    else
    {
        pitch = 7.5f;
        distance = 350.0f + 1.3f * height;
    }

    func_004CC2D0(0.017453292f * (self->unk164 - 90.0f), &yaw);
    func_004CC2D0(0.017453292f * pitch, &slope);
    self->unk60 = center.x + yaw.z * (distance * slope.z);
    self->unk64 = center.y - slope.w * distance;
    self->unk68 = center.z + yaw.w * (distance * slope.z);
}

struct Battle24D7A0Object
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0x98];
    Battle24D7A0Object2* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0x38];
    float unk1a0;
};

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
void update_far_camera(Battle24D7A0Object* self)
{
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float distance;
    self->unk164 = 0.0f;
    self->unk1a0 = 1.0f;
    self->unk90 = 0.0f;
    self->unk94 = -100.0f;
    self->unk98 = 200.0f;
    self->unk9c = 1.0f;
    self->unk70 = self->unk148->unk60;
    self->unka0 = self->unk148->unk60;
    self->unka0.y -= 0.74f * self->unk148->unk698;
    center = self->unk70;
    center.x += self->unk90;
    center.y += self->unk94;
    center.z += self->unk98;

    if (g_battle->status->unk07_bits.is_escaping != 0)
    {
        distance = 2160.0f;
    }
    else
    {
        distance = 2400.0f;
    }

    func_004CC2D0(0.017453292f * (self->unk164 - 90.0f), &yaw);
    func_004CC2D0(0.2617994f, &slope);
    self->unk60 = center.x + yaw.z * (distance * slope.z);
    self->unk64 = center.y - slope.w * distance;
    self->unk68 = center.z + yaw.w * (distance * slope.z);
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

struct Battle24D940Object2
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4];
    FieldVec4A unk70;
    u8 unk80[0x10];
    s32 unk90;
    s32 unk94;
    s32 unk98;
    float unk9c;
    FieldVec4A unka0;
    u8 unkb0[0x90];
    s16 unk140;
    s16 unk142;
    u8 unk144[0x4];
    Battle24D940Object4* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0xC];
    float unk174;
    u8 unk178[0x8];
    float unk180;
    u8 unk184[0x1C];
    s32 unk1a0;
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
void update_swinging_camera(Battle24D940Object2* self)
{
    FieldVec4A start_yaw;
    FieldVec4A start_slope;
    FieldVec4A current_yaw;
    FieldVec4A current_slope;

    if (!(((Battle24D940Object*)g_battle)->unk68->pause_flags & 1))
    {
        switch (self->unk140)
        {
        case 0:
            self->unk174 += ((Battle24D940Object*)g_battle)->get_unk58();

            if (!(self->unk174 <= 30.0f))
            {
                self->unk174 = 0.0f;
                self->unk164 = -40.0f;
                self->unk1a0 = 0x3F51EB85;
                self->unk90 = 0;
                self->unk94 = 0;
                self->unk98 = 0;
                self->unk9c = 1.0f;
                self->unk70 = self->unk148->unk60;
                self->unka0 = self->unk148->unk60;
                self->unka0.y -= 0.74f * self->unk148->unk698;
                float start_distance = self->unk180;
                func_004CC2D0(0.017453292f * (self->unk164 - 90.0f), &start_yaw);
                func_004CC2D0(0.7330383f, &start_slope);
                self->unk60 = self->unk70.x + start_yaw.z * (start_distance * start_slope.z);
                self->unk64 = self->unk70.y - start_slope.w * start_distance;
                self->unk68 = self->unk70.z + start_yaw.w * (start_distance * start_slope.z);
                self->unk140++;
                return;
            }

            break;
        case 1:
            if (self->unk142 == 0)
            {
                float x = 0.1f * ((Battle24D940Object*)g_battle)->get_unk58();
                x = (float)(self->unk164 + x);
                self->unk164 = x;

                if (!(x < 40.0f))
                {
                    self->unk164 = 40.0f;
                    self->unk142 = 1;
                }
            }
            else
            {
                float lowered_yaw = 0.1f * ((Battle24D940Object*)g_battle)->get_unk58();
                lowered_yaw = self->unk164 - lowered_yaw;
                self->unk164 = lowered_yaw;

                if (lowered_yaw <= -40.0f)
                {
                    self->unk164 = -40.0f;
                    self->unk142 = 0;
                }
            }

            float distance = self->unk180;
            func_004CC2D0(0.017453292f * (self->unk164 - 90.0f), &current_yaw);
            func_004CC2D0(0.7330383f, &current_slope);
            self->unk60 = self->unk70.x + current_yaw.z * (distance * current_slope.z);
            self->unk64 = self->unk70.y - current_slope.w * distance;
            self->unk68 = self->unk70.z + current_yaw.w * (distance * current_slope.z);
            break;
        }
    }
}

struct ByteClearOwnertext_0024DBF0
{
    u8 unk00[0x64A];
    u8 unk64a;
};

struct Battle24DBF0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0x10];
    FieldVec4A unkc0;
    u8 unkd0[0x72];
    s16 unk142;
    u8 unk144[0x4];
    Battle24DBF0Object* unk148;
    u8 unk14c[0x18];
    float unk164;
    u8 unk168[0x38];
    float unk1a0;
    u8 unk1a4[0x30];
    float unk1d4;
    float unk1d8;
    u8 unk1dc[0x29];
    u8 unk205;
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
void update_follow_camera(Battle24DBF0Object3* self)
{
    FieldVec4A goal;
    FieldVec4A delta;
    FieldVec4A motion;
    FieldVec4A last_motion;
    FieldVec4A step;
    self->unk164 = 0.0f;
    Battle24DBF0Object* actor = self->unk148;
    s32 kind = actor->unk573;

    if (g_battle->unk2c_bits.is_versus == 0 && is_active_member(g_battle->status, actor->unk558) && actor->unk55e == 0xB && kind >= 0 && kind <= 2)
    {
        self->unk1a0 = 0.8f;
        self->unk142 = 0x18;
    }
    else
    {
        self->unk142 = self->unk142 - (s16)(s32)g_battle->frame_ticks;

        if (self->unk142 <= 0)
        {
            self->unk142 = 0;
            self->unk1a0 = 1.0f;
        }
    }

    goal = self->unk148->unk60;
    self->unka0 = goal;
    float height = self->unk148->unk698;
    self->unka0.y -= 0.74f * height;

    if (self->unk205 == 0)
    {
        motion = self->unk148->unka50;
        last_motion = self->unk148->unka60;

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

        if (!(change < 5.0f) || change <= 0.01f || self->unk148->unk55e == 0)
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
        step.x -= self->unkc0.x;
        step.y -= self->unkc0.y;
        step.z -= self->unkc0.z;
        step.x *= ratio;
        step.y *= ratio;
        step.z *= ratio;
        self->unkc0.x += step.x;
        self->unkc0.y += step.y;
        self->unkc0.z += step.z;
        goal.x += self->unkc0.x;
        goal.y += self->unkc0.y;
        goal.z += self->unkc0.z;
    }

    clear_vector((LibVector4*)&self->unk90);
    self->unk90.w = 1.0f;

    if (!(g_battle->settings->unk24_bits.bit2 & 0xFF))
    {
        self->unk90.y = -160.0f;
        self->unk90.z = -150.0f;
    }
    else
    {
        self->unk90.y = -150.0f;
        self->unk90.z = -250.0f;
    }

    delta = self->unk70 = goal;
    delta.x += self->unk90.x;
    delta.y += self->unk90.y;
    delta.z += self->unk90.z;
    float distance = self->unk1d4;

    if (!(self->unk1d8 <= 0.0f))
    {
        distance = 2200.0f;
    }

    if ((g_battle->settings->unk24 & 3) == 1)
    {
        distance += 350.0f;
    }

    if (!(distance <= 2200.0f))
    {
        distance = 2200.0f;
    }

    float pitch;

    if (!(g_battle->settings->unk24_bits.bit2 & 0xFF))
    {
        pitch = 38.0f;
    }
    else
    {
        pitch = 19.0f;
    }

    place_on_orbit(self->unk60, delta, self->unk164, pitch, distance);
}

struct Battle24E280Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    FieldVec4A unka0;
    u8 unkb0[0x10];
    FieldVec4A unkc0;
    u8 unkd0[0x78];
    Battle24E280Object5* unk148;
    u8 unk14c[0x18];
    float unk164;
    float unk168;
    float unk16c;
    u8 unk170[0x30];
    float unk1a0;
};

struct Battle24E280Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x394];
    FieldVec4A unka30;
    u8 unka40[0x10];
    FieldVec4A unka50;
    FieldVec4A unka60;
    u8 unka70[0x118];
    Battle24E280Object3* unkb88;
};

struct Battle24E280Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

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
void update_target_camera(Battle24E280Object2* self)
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
    motion = self->unk148->unka50;
    target_motion = self->unk148->unka60;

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
    subtract_in_place(step, self->unkc0);
    step_copy = step;
    step.x *= ratio;
    step.y *= ratio;
    step.z *= ratio;
    step.w *= ratio;
    scaled_copy = step;
    add_in_place(self->unkc0, step);
    shake_copy = self->unkc0;
    position = self->unk148->unk60;
    Battle24E280Object3* target = self->unk148->unkb88;

    if (target == 0)
    {
        target_position = self->unk148->unka30;
    }
    else
    {
        target_position = target->unk60;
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

    self->unk168 = yaw;
    float goal = self->unk168;
    float turn = self->unk164 - goal;
    float amount = ee_abs(turn);

    if (!(amount <= 25.0f))
    {
        self->unk16c += g_battle->frame_step;

        if (self->unk16c < 50.0f)
        {
            amount *= 0.25f;
        }
    }
    else
    {
        self->unk16c = 0.0f;
    }

    float move = 0.1f * amount;

    if (!(move <= 2.25f))
    {
        move = 2.25f;
    }

    move *= g_battle->frame_step;

    if (!(turn <= 0.0f))
    {
        self->unk164 -= move;

        if (self->unk164 < goal)
        {
            self->unk164 = goal;
        }
    }
    else
    {
        self->unk164 += move;

        if (!(self->unk164 <= goal))
        {
            self->unk164 = goal;
        }
    }

    float size;

    if (target != 0 && target->unk698 > self->unk148->unk698)
    {
        size = target->unk698;
    }
    else
    {
        size = self->unk148->unk698;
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
        self->unk1a0 = 1200.0f / distance;
        distance = 1200.0f;

        if (!(self->unk1a0 <= 1.4634147f))
        {
            self->unk1a0 = 1.4634147f;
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

        self->unk1a0 = 1.0f;
    }

    func_004CC2D0(0.017453292f * self->unk164, &direction);
    float side = 30.0f * direction.w;
    float forward = -30.0f * direction.z;
    self->unk90.x = side;
    self->unk90.y = rise;
    self->unk90.z = forward;
    self->unk90.w = 1.0f;
    self->unka0 = position;
    float height2 = self->unk148->unk698;
    self->unka0.y -= 0.74f * height2;
    add_in_place(position, self->unkc0);
    position_copy = position;
    view = sum_vectors(self->unk70 = position, self->unk90);
    last = view;
    place_on_orbit(self->unk60, view, self->unk164, 6.0f + tilt, distance);

    BattleStageHolder* stage = g_battle->app->stage_holder;

    if (stage != 0)
    {
        void* ground = stage->stage;

        if (ground != 0)
        {
            battle_sample_ground_height((BattleStage*)ground, &self->unk60, (Battle265660Object3*)&height);

            if (!(self->unk60.y <= height - 30.0f))
            {
                self->unk60.y = height - 30.0f;
            }
        }
    }
}

struct Battle24EB80Lens
{
    u8 unk00[0x278];
    float unk278;
};

struct Battle24EB80Object
{
    u8 unk00[0x40];
    Battle24EB80Lens* unk40;
    u8 unk44[0x8];
    float unk4c;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4B unk70;
    u8 unk80[0x10];
    FieldVec4B unk90;
    FieldVec4A unka0;
    u8 unkb0[0x40];
    FieldVec4A unkf0;
    u8 unk100[0x48];
    Battle24EB80Actor* unk148;
    u8 unk14c[0x4];
    float unk150;
    float unk154;
    u8 unk158[0x4];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    float unk168;
    u8 unk16c[0x18];
    float unk184;
    float unk188;
    float unk18c;
    u8 unk190[0x10];
    float unk1a0;
    u8 unk1a4[0x28];
    float unk1cc;
    float unk1d0;
    u8 unk1d4[0x24];
    float unk1f8;
    s32 unk1fc;
    s32 unk200;
    u8 unk204;
    u8 unk205;
    u8 unk206[0x4];
    u8 unk20a;
};

struct Battle24EB80Actor
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
    u8 unk69c[0x394];
    FieldVec4A unka30;
    u8 unka40[0x148];
    Battle24EB80Actor* unkb88;
};

/**
 * @brief Keep the acting actor, its target and the focus position on the screen during a skill or a spell.
 * @param self Battle camera.
 */
void update_action_camera(Battle24EB80Object* self)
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
    Battle24EB80Actor* near = self->unk148;
    near_position.set(near->unk60);

    if (self->unk205 == 4 || self->unk1fc == 0)
    {
        if (near->unkb88 == 0)
        {
            far_position.set(near->unka30);
        }
        else
        {
            far_position.set(near->unkb88->unk60);
        }
    }
    else
    {
        far_position.set(self->unkf0);
    }

    float goal = self->unk168;
    float change = self->unk164 - goal;
    turn_size = ee_abs(change);
    float step = 0.1f * turn_size;

    if (!(step <= 8.0f))
    {
        step = 8.0f;
    }

    step *= g_battle->frame_step;

    if (!(change <= 0.0f))
    {
        self->unk164 -= step;

        if (self->unk164 < goal)
        {
            self->unk164 = goal;
        }
    }
    else
    {
        self->unk164 += step;

        if (!(self->unk164 <= goal))
        {
            self->unk164 = goal;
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
            radius = near->unk520;
            bottom = point.y - near->unk698;
        }
        else if (i == 1 && (self->unk205 == 4 || (self->unk200 & 1)))
        {
            Battle24EB80Actor* far = near->unkb88;

            if (far != 0)
            {
                point = far->unk60;
                radius = far->unk520;
                bottom = point.y - far->unk698;
            }
            else
            {
                point = near->unka30;
                radius = 0.0f;
                bottom = point.y;
            }
        }
        else if (i == 2 && self->unk205 != 4 && (self->unk200 & 2))
        {
            point = self->unkf0;

            if (self->unk204 == 1)
            {
                radius = self->unk154;
                bottom = point.y - self->unk150;
            }
            else
            {
                radius = self->unk154;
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
    distance = self->unk15c * ((width + 0.45f * width) / 512.0f);
    float size = 1.5f * height;
    float depth = self->unk40->unk278 * (self->unk15c * ((size + 0.32f * size) / 416.0f));
    distance = distance > depth ? distance : depth;

    if (self->unk205 == 5)
    {
        distance += self->unk1f8;
    }

    tilt = 0.0f;

    if (distance < 1200.0f)
    {
        self->unk1a0 = 1200.0f / distance;
        distance = 1200.0f;

        if (!(self->unk1a0 <= 1.7910448f))
        {
            self->unk1a0 = 1.7910448f;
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

        self->unk1a0 = 1.1f;
    }

    if (self->unk205 == 5)
    {
        tilt += 6.0f;
    }

    if ((self->unk20a == 0 && turn_size < 3.5f && !(distance * (1.0f / self->unk1a0) - self->unk1cc <= 10.0f)) || !(self->unk1d0 - self->unk1a0 <= 0.02f))
    {
        self->unk184 = 10.0f;
        self->unk188 = 10.0f;
        self->unk18c = 12.0f;
    }
    else
    {
        self->unk184 = 22.0f;
        self->unk188 = 22.0f;
        self->unk18c = 24.0f;
    }

    func_004CC2D0(0.017453292f * self->unk164, &side_turn);
    float side_x = 30.0f * side_turn.w;
    float side_z = -30.0f * side_turn.z;
    self->unk90.x = side_x;
    self->unk90.y = rise;
    self->unk90.z = side_z;
    self->unk90.w = 1.0f;
    self->unk70.x = center.x;
    self->unk70.y = center.y;
    self->unk70.z = center.z;
    self->unk70.w = center.w;
    self->unka0 = *(FieldVec4A*)&center;
    float target_height = self->unk148->unk698;
    self->unka0.y -= 0.74f * target_height;
    delta = self->unk70 + self->unk90;
    place_on_orbit(self->unk60, delta, self->unk164, 6.0f + tilt, distance);
    self->unk1cc = distance * (1.0f / self->unk4c);
    self->unk1d0 = self->unk4c;
    self->unk20a = 0;

    BattleStageHolder* ground = g_battle->app->stage_holder;

    if (ground != 0)
    {
        void* map = ground->stage;

        if (map != 0)
        {
            battle_sample_ground_height((BattleStage*)map, &self->unk60, (Battle265660Object3*)&ground_y);

            if (!(self->unk60.y <= ground_y - 30.0f))
            {
                self->unk60.y = ground_y - 30.0f;
            }
        }
    }
}

struct Battle24F440Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
};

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
 * @param self Battle camera.
 * @param out Direction to turn.
 * @return The direction.
 */
FieldVec4A* rotate_by_camera_yaw(Battle24F440Object* self, FieldVec4A* out)
{
    FieldVec4A angles;
    FieldVec4A position;
    FieldVec4A direction;
    Battle24F440Matrix matrix;
    FieldVec4A copy;
    FieldVec4A result;
    position = self->unk30;
    angles.x = position.x - self->unk20.x;
    angles.z = position.z - self->unk20.z;
    float angle = angles.z == 0.0f ? 0.0f : func_00142148(-angles.x, angles.z);
    angles.y = angle;
    func_004CC2D0(0.5f * angle, &direction);
    float sine = direction.z;
    float cosine = direction.w;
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
    func_004CF6C0(&result, &matrix, out);
    copy = *out = result;
    return out;
}

struct Battle24F580Object2
{
    s32 unk00;
    u8 unk04[0x3C];
    LibCamera* unk40;
    u8 unk44[0x1C];
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    s32 unkb0;
    s32 unkb4;
    u8 unkb8[0x8];
    FieldVec4A unkc0;
    FieldVec4A unkd0;
    u8 unke0[0x20];
    u8 unk100[64];
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s32 unk148;
    s32 unk14c;
    u8 unk150[0x8];
    float unk158;
    float unk15c;
    u8 unk160[0x4];
    s32 unk164;
    s32 unk168;
    s32 unk16c;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17c;
    s32 unk180;
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    s32 unk194;
    s32 unk198;
    s32 unk19c;
    float unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    s32 unk1ac;
    s32 unk1b0;
    s32 unk1b4;
    s32 unk1b8;
    s32 unk1bc;
    s32 unk1c0;
    s32 unk1c4;
    s32 unk1c8;
    u8 unk1cc[0xC];
    s32 unk1d8;
    u8 unk1dc[0x18];
    float unk1f4;
    s32 unk1f8;
    u8 unk1fc[0x9];
    s8 unk205;
    s8 unk206;
    s8 unk207;
    s8 unk208;
    s8 unk209;
    s8 unk20a;
    s8 unk20b;
    s8 unk20c;
};

/**
 * @brief Create the battle camera in the introduction mode, without an actor to follow.
 * @param self Battle camera.
 * @param display Display the camera draws to.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* construct_battle_camera(Battle24F580Object2* self, void* display)
{
    construct_camera_element((Battle244A00Object3*)self, display);
    self->unk00 = (s32)D_15E860;
    self->unk60 = 0;
    self->unk64 = -1000.0f;
    self->unk68 = -2000.0f;
    self->unk6c = 1.0f;
    clear_vector((LibVector4*)&self->unk70);
    clear_vector((LibVector4*)&self->unk80);
    clear_vector((LibVector4*)&self->unk90);
    clear_vector((LibVector4*)&self->unka0);
    clear_vector((LibVector4*)&self->unkc0);
    clear_vector((LibVector4*)&self->unkd0);
    ((LibMatrix44Value*)self->unk100)->set_identity();
    self->unk140 = 0;
    self->unk142 = 0;
    self->unk144 = 0;
    self->unk146 = 0;
    self->unk148 = 0;
    self->unk158 = 2.9f;
    LibCamera* camera = self->unk40;
    float aperture = self->unk158;

    if (aperture < 1.0f)
    {
        aperture = 1.0f;
    }

    if (!(aperture <= 44.0f))
    {
        aperture = 44.0f;
    }

    camera->aperture = aperture;
    camera->track_focus_distance = 1;
    camera->focus_distance = self->unk40->projection_distance;
    self->unk15c = 0.5f * (camera->screen_max.x - camera->screen_min.x) / tanf(0.5f * camera->horizontal_fov);
    self->unk164 = 0;
    self->unk168 = 0;
    self->unk16c = 0;
    self->unk184 = 1.0f;
    self->unk188 = 1.0f;
    self->unk18c = 8.0f;
    self->unk190 = 8.0f;
    self->unk194 = 0;
    self->unk198 = 0;
    self->unk19c = 0;
    self->unk1a0 = 1.0f;
    self->unk1a4 = 0;
    self->unk1a8 = 0;
    self->unk1ac = 0;
    self->unk1b0 = 0;
    self->unk1b4 = 0;
    self->unk1b8 = 0;
    self->unk1bc = 0;
    self->unk170 = 0;
    self->unk174 = 0;
    self->unk178 = 0;
    self->unk1c0 = 0;
    self->unk1c4 = 0;
    self->unk1c8 = 0;
    self->unkb0 = 0;
    self->unkb4 = 0;
    self->unk17c = 0;
    self->unk1f4 = 1.0f;
    self->unk1f8 = 0;
    self->unk180 = 0;
    self->unk1d8 = 0;
    self->unk209 = 0;
    self->unk20a = 0;
    self->unk20b = 0;
    self->unk20c = 1;
    self->unk205 = 10;
    self->unk206 = 0;
    self->unk207 = 0;
    self->unk208 = 0;
    self->unk14c = 0;
    return self;
}
