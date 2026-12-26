#include "overlays/3253-00/interface/enemy_intro_camera.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/interface/camera_motion.h"

struct Battle244BB0Object
{
    u8 unk00[0x18];
    Battle244BB0Object4* unk18;
    u8 unk1c[0x3C];
    float unk58;
};

struct Battle244BB0Object4
{
    u8 unk00[0x6C];
    Battle244BB0Object2* unk6c;
};

struct Battle244BB0Object2
{
    u8 unk00[0x78];
    s32 unk78;
};

/**
 * @brief Read the frame time of the battle clock.
 * @param root Battle root.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const Battle244BB0Object* root)
{
    return root->unk58;
}

/**
 * @brief Raise a position that is below the ground plus a margin.
 * @param position Position to correct.
 * @param margin Distance to keep above the ground.
 * @param height Receives the ground's height.
 */
static inline void keep_above_ground(FieldVec4A* position, float margin, float* height)
{
    BattleStageHolder* stage = g_battle->app->stage_holder;

    if (stage != 0)
    {
        BattleStage* ground = stage->stage;

        if (ground != 0)
        {
            battle_sample_ground_height(ground, position, (Battle265660Object3*)height);
            float y = position->y;
            float limit = *height - margin;

            if (!(y <= limit))
            {
                position->y = limit;
            }
        }
    }
}

/**
 * @brief Enemy introduction shot that starts high on one side of the enemy and swings around to a low view from the other.
 * @param self Battle camera.
 */
void update_enemy_shot_swing(BattleCamera* self)
{
    float height;
    FieldVec4A focus;
    FieldVec4A yaw;
    FieldVec4A pitch;
    FieldVec4A yaw2;
    FieldVec4A pitch2;
    FieldVec4A offset;
    FieldVec4A copy;
    FieldVec4A copy2;
    FieldVec4A length;
    float ticks = ((Battle244BB0Object*)g_battle)->unk58;

    switch (self->mode_substep)
    {
    case 0:
    {
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        self->display_scale = 0.4f;
        start_enemy_shot(self);
        self->goal_distance_scale = 1.5f;
        self->enemy_shot_distance *= 0.6f;
        focus = self->goal_target;
        float turn;
        float tilt;
        float turn2;
        float tilt2;

        if ((u16)(func_0010DA50() & 0xFFFF) >= 0x8000)
        {
            turn = -40.0f;
            turn2 = 75.0f;

            if ((u16)(func_0010DA50() & 0xFFFF) < 16000)
            {
                turn2 += -15.0f + ee_abs(30.0f) * func_0010D3B0();
            }
        }
        else
        {
            turn = -20.0f;
            turn2 = 105.0f;

            if ((u16)(func_0010DA50() & 0xFFFF) < 16000)
            {
                turn2 += -15.0f + ee_abs(30.0f) * func_0010D3B0();
            }
        }

        tilt = 15.0f;
        float reach = 690.0f;
        tilt2 = -12.0f;
        float reach2 = 280.0f;
        self->distance_scale = 1.1f;
        float distance = reach + self->enemy_shot_distance;
        func_004E6CF0(0.017453292f * (turn - 90.0f), &yaw);
        func_004E6CF0(0.017453292f * tilt, &pitch);
        self->position.x = focus.x + yaw.z * (distance * pitch.z);
        self->position.y = focus.y - pitch.w * distance;
        self->position.z = focus.z + yaw.w * (distance * pitch.z);
        distance = reach2 + self->enemy_shot_distance;
        func_004E6CF0(0.017453292f * (turn2 - 90.0f), &yaw2);
        func_004E6CF0(0.017453292f * tilt2, &pitch2);
        self->goal_position.x = focus.x + yaw2.z * (distance * pitch2.z);
        self->goal_position.y = focus.y - pitch2.w * distance;
        self->goal_position.z = focus.z + yaw2.w * (distance * pitch2.z);
        self->target.y += 20.0f;
        self->position.y += 20.0f;
        keep_above_ground(&self->goal_position, 35.0f, &height);
        self->mode_substep = 240;
        break;
    }
    }

    switch (self->mode_substep)
    {
    case 240:
        offset = self->position;
        offset.x -= self->goal_position.x;
        offset.y -= self->goal_position.y;
        offset.z -= self->goal_position.z;
        copy2 = offset;
        copy = offset;
        vu0_length_xyz(&length, &offset);

        if (length.x < 60.0f)
        {
            self->mode_substep++;
            self->mode_time = 0.0f;
        }

        break;
    case 0xF1:
        float elapsed = self->mode_time + static_cast<float>(ticks_of(((Battle244BB0Object*)g_battle)));
        self->mode_time = elapsed;

        if (!(elapsed < 50.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }

    float blend = self->display_scale + 0.01f * ticks;
    self->display_scale = blend;

    if (!(blend < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

/**
 * @brief Subtract a point from a vector.
 * @param vector Vector to change.
 * @param point Point to subtract.
 */
static inline void subtract_point(FieldVec4A* vector, const FieldVec4A* point)
{
    vector->x -= point->x;
    vector->y -= point->y;
    vector->z -= point->z;
}

/**
 * @brief Add an offset to a point.
 * @param vector Vector to change.
 * @param point Offset to add.
 */
static inline void add_point(FieldVec4A* vector, const FieldVec4A* point)
{
    vector->x += point->x;
    vector->y += point->y;
    vector->z += point->z;
}

/**
 * @brief Scale all four components of a vector.
 * @param vector Vector to change.
 * @param scale Factor.
 */
static inline void scale_point(FieldVec4A* vector, float scale)
{
    vector->x *= scale;
    vector->y *= scale;
    vector->z *= scale;
    vector->w *= scale;
}

/**
 * @brief Compute how far the camera sways.
 * @param rate Strength.
 * @param size Height of the character.
 * @param wave Sine of the phase.
 * @return Offset.
 */
static inline float sway(float rate, float size, float wave)
{
    return rate * (wave * size);
}

/**
 * @brief Enemy introduction shot from very far away that pans sideways past the enemy while the target sways a little.
 * @param self Battle camera.
 */
void update_enemy_shot_far_pan(BattleCamera* self)
{
    FieldVec4A focus;
    FieldVec4A base;
    FieldVec4A offset;
    FieldVec4A copy;
    FieldVec4A copy2;
    FieldVec4A step;
    FieldVec4A direction;
    FieldVec4A copy3;
    FieldVec4A copy4;
    FieldVec4A yaw;
    FieldVec4A pitch;
    FieldVec4A scaled;

    switch (self->mode_substep)
    {
    case 0:
    {
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        D_1B6460 = 0.0f;
        self->introduced_enemy->fades_when_blocking_view = 0;
        start_enemy_shot(self);
        func_004E7600(&self->introduced_enemy->rotation, &direction);
        float angle = func_00133158(direction.z, direction.x);
        angle = 180.0f * angle / 3.1415927f;
        angle += 90.0f;
        self->yaw = angle - 80.0f;
        BattleActor* actor = self->introduced_enemy;
        LibTransform* model = (LibTransform*)actor->head_joint;
        float scale = 2.0f * (self->projection_distance * actor->radius) / 256.0f;

        if (model != 0)
        {
            if (model->matrix_ready == 0)
            {
                model->update_transform_matrix();
            }

            focus.x = model->transform.m[0][3];
            focus.y = model->transform.m[1][3];
            focus.z = model->transform.m[2][3];
            focus.w = 1.0f;
            base = focus;
            base.y = self->introduced_enemy->position.y;
            offset = self->introduced_enemy->position;
            subtract_point(&offset, &focus);
            scaled = offset;
            copy3 = offset;
            copy = offset;
            scale_point(&scaled, 0.2f);
            step = scaled;
            add_point(&focus, &step);
            copy4 = focus;
            copy2 = focus;
        }
        else
        {
            focus = base = actor->position;
            focus.y -= 0.8f * self->introduced_enemy->height;
        }

        self->goal_target = focus;
        func_004E6CF0(0.017453292f * (self->yaw - 90.0f), &yaw);
        func_004E6CF0(0.27925268f, &pitch);
        float distance = 13000.0f;
        self->goal_position.x = focus.x + yaw.z * (distance * pitch.z);
        self->goal_position.y = focus.y - pitch.w * distance;
        self->goal_position.z = focus.z + yaw.w * (distance * pitch.z);
        self->target = self->goal_target;
        self->position = self->goal_position;
        self->position.x -= 10000.0f;
        self->goal_position.x += 27500.0f;
        self->goal_position.z += 17500.0f;
        self->speed = 0.0f;
        self->max_speed = (self->goal_position.x - self->position.x) / 200.0f;
        self->acceleration = self->max_speed / 10.0f;
        self->goal_distance_scale = 8.0f * (distance / (10.0f * scale));
        self->distance_scale = 1.0f;
        self->mode_time = 0.0f;
        self->mode_substep++;
        break;
    }
    case 1:
    {
        float elapsed = self->mode_time + static_cast<float>(ticks_of(g_battle));
        self->mode_time = elapsed;

        if (!(elapsed < 200.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        float size = self->introduced_enemy->height;
        self->target.y = self->goal_target.y + sway(0.005f, size, sinf_guess(D_1B6460));
        break;
    }
    }

    float ticks = g_battle->frame_ticks;
    float swing = 141.37167f * func_0010D3B0();
    swing *= ticks;
    float phase = D_1B6460 + swing;
    D_1B6460 = phase;

    if (!(phase < 6.2831855f))
    {
        D_1B6460 = phase - 6.2831855f;
    }
}

/** @brief Update the matrix, then multiply it by the extra matrix once if one has been set. */
void BattleMatrixTransform::update_transform_matrix()
{
    LibTransform::update_transform_matrix();
    LibMatrix44Value* matrix = &transform;

    if (extra_enabled != 0)
    {
        vu0_multiply_matrix_output_first(matrix, matrix, &extra_matrix);
        vu0_multiply_matrix_output_first(&base_transform, &base_transform, &extra_matrix);
        extra_enabled = 0;
    }
}

/**
 * @brief Enemy introduction shot that drops from high above to a low view of the enemy's front.
 * @param self Battle camera.
 */
void update_enemy_shot_descent(BattleCamera* self)
{
    float height;
    FieldVec4A direction;
    FieldVec4A yaw;
    FieldVec4A pitch;
    FieldVec4A offset;
    FieldVec4A copy;
    FieldVec4A copy2;
    FieldVec4A length;

    switch (self->mode_substep)
    {
    case 0:
        self->display_scale = 0.4f;
        start_enemy_shot(self);
        func_004E7600((void*)((s32)self->introduced_enemy + 0x90), &direction);
        float angle = func_00133158(direction.z, direction.x);
        angle = 180.0f * angle / 3.1415927f;
        angle += 90.0f;
        self->yaw = angle;
        float distance = self->enemy_shot_distance;
        func_004E6CF0(0.017453292f * (self->yaw - 90.0f), &yaw);
        func_004E6CF0(-0.17453292f, &pitch);
        self->goal_position.x = self->goal_target.x + yaw.z * (distance * pitch.z);
        self->goal_position.y = self->goal_target.y - pitch.w * distance;
        self->goal_position.z = self->goal_target.z + yaw.w * (distance * pitch.z);
        keep_above_ground(&self->goal_position, 0.0f, &height);
        self->speed = 250.0f;
        self->max_speed = 250.0f;
        self->position = self->goal_position;
        self->position.y -= 13000.0f;
        self->mode_substep = 240;
        break;
    case 0xF1:
        self->display_scale = 0.3f + 0.7f * self->mode_time / 120.0f;
        break;
    }

    switch (self->mode_substep)
    {
    case 240:
        offset = self->position;
        offset.x -= self->goal_position.x;
        offset.y -= self->goal_position.y;
        offset.z -= self->goal_position.z;
        copy2 = offset;
        copy = offset;
        vu0_length_xyz(&length, &offset);

        if (length.x < 60.0f)
        {
            self->mode_substep++;
            self->mode_time = 0.0f;
        }

        break;
    case 0xF1:
        self->mode_time += g_battle->frame_ticks;

        if (!(self->mode_time < 120.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }
}

struct Battle2458F0Object3
{
    u8 unk00[0x90];
    u8 unk90[1168];
    float unk520;
    u8 unk524[0x17C];
    float unk698;
};

struct Battle2458F0Object
{
    u8 unk00[0x18];
    Battle2458F0Object7* unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle2458F0Object8* unk68;
};

struct Battle2458F0Object7
{
    u8 unk00[0x6C];
    Battle2458F0Object2* unk6c;
    Battle2458F0Object6* unk70;
};

struct Battle2458F0Object2
{
    u8 unk00[0x78];
    s32 unk78;
};

struct Battle2458F0Object8
{
    u8 unk00[0x1];
    u8 unk01;
};

struct Battle2458F0Object6
{
    u8 unk00[0x78];
    s32 unk78[1];
};

/**
 * @brief Test whether a character's target is close compared with its size.
 * @param character Character.
 * @return True when it is close.
 */
static inline bool is_close(const Battle2458F0Object3* character)
{
    float size = character->unk520;
    float limit = character->unk698;

    return 2.0f * size > limit;
}

/**
 * @brief Read the frame time of the battle clock.
 * @param root Battle root.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const Battle2458F0Object* root)
{
    return root->unk58;
}

/**
 * @brief Enemy introduction shot that first shows the enemy from the side, then looks past it at a player.
 * @param self Battle camera.
 */
void update_enemy_shot_face_player(BattleCamera* self)
{
    float height;
    float height2;
    FieldVec4A direction;
    FieldVec4A yaw;
    FieldVec4A pitch;
    FieldVec4A yaw2;
    FieldVec4A pitch2;
    FieldVec4A offset;
    FieldVec4A copy;
    FieldVec4A copy2;
    FieldVec4A length;

    switch (self->mode_substep)
    {
    case 0:
    {
        start_enemy_shot(self);
        func_004E7600(((Battle2458F0Object3*)self->introduced_enemy)->unk90, &direction);
        float angle = func_00133158(direction.z, direction.x);
        angle = 180.0f * angle / 3.1415927f;
        angle += 90.0f;
        self->yaw = angle;
        float distance = self->enemy_shot_distance;
        func_004E6CF0(0.017453292f * (80.0f + self->yaw - 90.0f), &yaw);
        func_004E6CF0(0.17453292f, &pitch);
        self->position.x = self->goal_target.x + yaw.z * (distance * pitch.z);
        self->position.y = self->goal_target.y - pitch.w * distance;
        self->position.z = self->goal_target.z + yaw.w * (distance * pitch.z);
        distance = self->enemy_shot_distance;
        float turn = 90.0f + self->yaw;
        func_004E6CF0(0.017453292f * (turn - 90.0f), &yaw2);
        func_004E6CF0(0.17453292f, &pitch2);
        self->goal_position.x = self->goal_target.x + yaw2.z * (distance * pitch2.z);
        self->goal_position.y = self->goal_target.y - pitch2.w * distance;
        self->goal_position.z = self->goal_target.z + yaw2.w * (distance * pitch2.z);
        keep_above_ground(&self->position, 0.0f, &height);
        keep_above_ground(&self->goal_position, 0.0f, &height2);

        if (is_close((Battle2458F0Object3*)self->introduced_enemy))
        {
            self->goal_distance_scale = 1.0f;
        }
        else
        {
            self->goal_distance_scale = 1.5f;
        }

        self->distance_scale = 0.8f;
        self->mode_time = 0.0f;
        self->mode_substep++;
        break;
    }
    case 1:
    {
        float elapsed = self->mode_time + static_cast<float>(ticks_of(((Battle2458F0Object*)g_battle)));
        self->mode_time = elapsed;

        if (!(elapsed < 70.0f))
        {
            self->mode_substep++;
        }

        break;
    }
    case 2:
        if (((Battle2458F0Object*)g_battle)->unk68->unk01 >= 2)
        {
            self->mode_substep++;
        }

        break;
    case 3:
    {
        Battle2458F0Object6* party = ((Battle2458F0Object*)g_battle)->unk18->unk70;
        void* player;

        for (s32 i = 0; i < 0xB; i++)
        {
            player = (void*)party->unk78[i];

            if (((BattleActor*)player)->is_enemy == 0)
            {
                break;
            }
        }

        if (is_close((Battle2458F0Object3*)self->introduced_enemy))
        {
            self->goal_distance_scale = 1.7f;
            self->distance_scale = 1.3f;
            frame_two_actors(self, (BattleActor*)self->introduced_enemy, (BattleActor*)player, 0.5f, -0.25f, 0.1f, 0.6f, 0.5f);
        }
        else
        {
            frame_two_actors(self, (BattleActor*)self->introduced_enemy, (BattleActor*)player, 0.4f, 0.3f, -0.3f, 0.75f, 0.5f);
            self->goal_distance_scale = 1.0f;
            self->distance_scale = 1.0f;
        }

        self->max_speed = 20.0f;
        self->acceleration = 2.0f;
        self->position = self->goal_position;
        self->mode_substep = 240;
        break;
    }
    }

    switch (self->mode_substep)
    {
    case 240:
        offset = self->position;
        offset.x -= self->goal_position.x;
        offset.y -= self->goal_position.y;
        offset.z -= self->goal_position.z;
        copy2 = offset;
        copy = offset;
        vu0_length_xyz(&length, &offset);

        if (length.x < 60.0f)
        {
            self->mode_substep++;
            self->mode_time = 0.0f;
        }

        break;
    case 0xF1:
        float elapsed = self->mode_time + static_cast<float>(ticks_of(((Battle2458F0Object*)g_battle)));
        self->mode_time = elapsed;

        if (!(elapsed < 90.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }
}

struct Battle245E50Object
{
    u8 unk00[0x58];
    float unk58;
};

/**
 * @brief Read the frame time of the battle clock.
 * @param root Battle root.
 * @return Frame time in ticks.
 */
static inline float ticks_of(const Battle245E50Object* root)
{
    return root->unk58;
}

/**
 * @brief Read the height of a character.
 * @param target Character.
 * @return Height.
 */
static inline float height_of(const BattleActor* target)
{
    return target->height;
}

/**
 * @brief Enemy introduction shot that shows two enemies, one near the camera and one behind it.
 * @param self Battle camera.
 */
void update_enemy_shot_pair(BattleCamera* self)
{
    float height;
    FieldVec4A direction;
    FieldVec4A offset;
    FieldVec4A copy;
    FieldVec4A copy2;

    switch (self->mode_substep)
    {
    case 0:
    {
        if (self->is_shot_mirrored == 0)
        {
            self->is_shot_mirrored = (u32)func_0010D570(100) > 50 ? 1 : 0;
        }
        else if (self->is_shot_mirrored == -1)
        {
            self->is_shot_mirrored = 0;
        }

        if (self->is_shot_mirrored != 0)
        {
            func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 1, 4, 0xFFEA83);
        }
        else
        {
            func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        }

        self->display_scale = 0.1f;
        start_enemy_shot(self);
        BattleCharacterManager* party = g_battle->app->characters;
        BattleActor* partner;

        for (s32 i = 0; i < 0xB; i++)
        {
            partner = party->actors[i];

            if (partner != 0 && partner->is_enemy == 1 && self->introduced_enemy != partner)
            {
                break;
            }
        }

        func_004E7600(&self->introduced_enemy->rotation, &direction);
        offset = partner->position;
        subtract_point(&offset, &self->introduced_enemy->position);
        copy2 = offset;
        copy = offset;
        vu0_cross_xyz_unit_w(&direction, &direction, &offset);
        float side;
        float scale;

        if (!(direction.y <= 0.0f))
        {
            side = 1.0f;
        }
        else
        {
            side = -1.0f;
        }

        if (g_battle->status->unk08_bits.is_widescreen != 0)
        {
            scale = 0.78443676f;
        }
        else
        {
            scale = 1.0f;
        }

        if (self->is_shot_mirrored != 0)
        {
            frame_two_actors(self, (BattleActor*)partner, (BattleActor*)self->introduced_enemy, (0.41f * scale), (-0.45f * side),
                             (0.15f * side), (float)0.8f, (float)0.65f);
            self->goal_distance_scale = 1.8f;
            self->distance_scale = 1.6f;
            self->position = self->goal_position;
            self->target = self->goal_target;
            self->position.y = self->position.y + 0.5f * height_of(partner);
            keep_above_ground(&self->position, 25.0f, &height);
            partner->fades_when_blocking_view = 0;
        }
        else
        {
            frame_two_actors(self, (BattleActor*)self->introduced_enemy, (BattleActor*)partner, (0.39f * scale), (0.25f * side),
                             (-0.1f * side), (float)0.8f, (float)0.6f);
            self->goal_distance_scale = 1.4f;
            self->distance_scale = 0.5f;
            self->position = self->goal_position;
            self->target = self->goal_target;
            self->introduced_enemy->fades_when_blocking_view = 0;
        }

        self->mode_time = 0.0f;
        self->mode_substep++;
        break;
    }
    case 1:
    {
        float elapsed = self->mode_time + static_cast<float>(ticks_of(((Battle245E50Object*)g_battle)));
        self->mode_time = elapsed;

        if (!(elapsed < 200.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }
    }

    float blend = self->display_scale + 0.015f * ticks_of(((Battle245E50Object*)g_battle));
    self->display_scale = blend;

    if (!(blend < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

struct Battle2462E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[484];
    Battle2462E0Object3* unk274;
    u8 unk278[0x2A8];
    float unk520;
    u8 unk524[0x21];
    u8 slows_in_air;

    u8 is_ready;

    u8 touches_ground;

    u8 ignores_gravity;

    u8 skips_state_update;

    u8 has_vanished;

    u8 unk545_2;

    u8 aligns_to_model;

    u8 is_landing;

    u8 fades_when_blocking_view;

    u8 snaps_to_standing;

    u8 was_restarted;
    u8 unk546[0x14F];
    float unk698;
    u8 unk69c[0x8];
    float unk6a4;
    u8 unk6b0[0x10];
};

struct Battle2462E0Object
{
    u8 unk00[0x18];
    Battle2462E0Object6* unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle2462E0Object7* unk68;
};

struct Battle2462E0Object7
{
    u8 unk00[0x8];
    u8 unk08;
};

class Battle2462E0Object3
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

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2462E0Object6
{
    u8 unk00[0x6C];
    Battle2462E0Object4* unk6c;
};

struct Battle2462E0Object4
{
    u8 unk00[0x78];
    s32 unk78;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return the ticks of the current frame.
 * @param root Battle root.
 * @return Ticks of the frame.
 */
static inline float ticks_of(const Battle2462E0Object* root)
{
    return root->unk58;
}

/**
 * @brief Enemy introduction shot that rises from the enemy's feet to its head.
 * @param self Battle camera.
 */
void update_enemy_shot_rise(BattleCamera* self)
{
    float ground_y;
    FieldVec4A head;
    FieldVec4A feet;
    FieldVec4A front;
    FieldVec4A random_front;
    FieldVec4A goal_yaw;
    FieldVec4A goal_pitch;
    FieldVec4A start_yaw;
    FieldVec4A start_pitch;
    float screen_ratio;

    switch (self->mode_substep)
    {
    case 0:
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        self->display_scale = 0.1f;
        ((Battle2462E0Object2*)self->introduced_enemy)->fades_when_blocking_view = 0;
        start_enemy_shot(self);

        if (self->is_shot_mirrored != 0)
        {
            func_004E7600(((Battle2462E0Object2*)self->introduced_enemy)->unk90, &front);
            float angle = 180.0f * func_00133158(front.z, front.x) / 3.1415927f;
            angle += 90.0f;
            self->yaw = angle;
        }
        else
        {
            func_004E7600(((Battle2462E0Object2*)self->introduced_enemy)->unk90, &random_front);
            float angle = 180.0f * func_00133158(random_front.z, random_front.x) / 3.1415927f;
            angle += 90.0f;
            self->yaw = angle + 2.0f * (80.0f * (func_0010D3B0() - 0.5f));
        }

        if (((Battle2462E0Object*)g_battle)->unk68->unk08 & 1)
        {
            screen_ratio = 0.78443676f;
        }
        else
        {
            screen_ratio = 1.0f;
        }

        Battle2462E0Object2* enemy = (Battle2462E0Object2*)self->introduced_enemy;
        Battle2462E0Object3* head_joint = enemy->unk274;
        float distance = 2.0f * (self->projection_distance * enemy->unk520) / (204.8f * screen_ratio);

        if (head_joint != 0)
        {
            if (head_joint->unk61 == 0)
            {
                head_joint->func_slot60();
            }

            head.x = head_joint->unk9c;
            head.y = head_joint->unkac;
            head.z = head_joint->unkbc;
            head.w = 1.0f;
            feet = head;
            feet.y = ((Battle2462E0Object2*)self->introduced_enemy)->unk60.y;
            Battle2462E0Object4* stage = ((Battle2462E0Object*)g_battle)->unk18->unk6c;

            if (stage != 0 && ((Battle2462E0Object2*)self->introduced_enemy)->unk6a4 < 0.1f)
            {
                void* ground = (void*)stage->unk78;

                if (ground != 0)
                {
                    battle_sample_ground_height((BattleStage*)(Battle265660Object2*)ground, &feet, (Battle265660Object3*)&ground_y);
                    float rise = -(feet.y - ground_y);
                    feet.y += rise;
                    head.y += rise;
                }
            }
        }
        else
        {
            head = feet = enemy->unk60;
            head.y -= 0.8f * ((Battle2462E0Object2*)self->introduced_enemy)->unk698;
        }

        self->goal_target = head;
        func_004E6CF0(0.017453292f * (self->yaw - 90.0f), &goal_yaw);
        func_004E6CF0(0.0f, &goal_pitch);
        self->goal_position.x = head.x + goal_yaw.z * (distance * goal_pitch.z);
        self->goal_position.y = head.y - goal_pitch.w * distance;
        self->goal_position.z = head.z + goal_yaw.w * (distance * goal_pitch.z);
        self->target = feet;
        func_004E6CF0(0.017453292f * (self->yaw - 90.0f), &start_yaw);
        func_004E6CF0(0.0f, &start_pitch);
        self->position.x = feet.x + start_yaw.z * (distance * start_pitch.z);
        self->position.y = feet.y - start_pitch.w * distance;
        self->position.z = feet.z + start_yaw.w * (distance * start_pitch.z);
        self->position.y -= 30.0f;
        self->speed = 0.0f;
        float height = -(self->goal_position.y - self->position.y) / 100.0f;
        self->max_speed = height;
        self->acceleration = self->max_speed / 10.0f;
        self->goal_distance_scale = 1.8f;
        self->distance_scale = 4.0f;
        self->mode_time = 0.0f;
        self->mode_substep++;
        break;
    case 1:
        float elapsed = self->mode_time + static_cast<float>(ticks_of(((Battle2462E0Object*)g_battle)));
        self->mode_time = elapsed;

        if (!(elapsed < 230.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }

    float blend = self->display_scale + 0.025f * ticks_of(((Battle2462E0Object*)g_battle));
    self->display_scale = blend;

    if (!(blend < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}
#pragma pop

/**
 * @brief Place a point on a sphere around a center.
 * @param out Receives the point; w is not written.
 * @param center Center of the sphere.
 * @param yaw Yaw in degrees.
 * @param pitch Pitch in degrees; a positive pitch lowers y.
 * @param distance Distance from the center.
 */
static inline void place_on_orbit(FieldVec4B& out, const FieldVec4B& center, float yaw, float pitch, float distance)
{
    FieldVec4A direction;
    FieldVec4A slope;
    func_004E6CF0(0.017453292f * (yaw - 90.0f), &direction);
    func_004E6CF0(0.017453292f * pitch, &slope);
    out.x = center.x + direction.z * (distance * slope.z);
    out.y = center.y - slope.w * distance;
    out.z = center.z + direction.w * (distance * slope.z);
}

/**
 * @brief Return the yaw of the direction read from an object.
 * @param object Object the direction is read from.
 * @return Yaw in degrees, offset by 90.
 */
static inline float get_yaw(void* object)
{
    FieldVec4A direction;
    func_004E7600(object, &direction);
    float yaw = func_00133158(direction.z, direction.x);
    yaw = 180.0f * yaw / 3.1415927f;
    yaw += 90.0f;
    return yaw;
}

/**
 * @brief Enemy introduction shot that cuts between several close views and ends by zooming out from the head.
 * @param self Battle camera.
 */
void update_enemy_shot_cuts(BattleCamera* self)
{
    // TODO: These look like the guards of two function statics, D_3EC560 and D_3EC570; declare them here once the data can move.
    if (D_1B6454 == 0)
    {
        D_1B6454 = 1;
    }

    if (D_1B6458 == 0)
    {
        D_1B6458 = 1;
    }

    switch (self->mode_substep)
    {
    case 0:
    {
        func_004DD4E0(g_display_manager, D_1B667C, 1, 1, 0, 4, 0xFFEA83);
        self->introduced_enemy->fades_when_blocking_view = 0;
        start_enemy_shot(self);
        self->yaw = get_yaw(&self->introduced_enemy->rotation);
        D_1B645C = 2.0f * (self->projection_distance * self->introduced_enemy->radius) / 256.0f;
        LibTransform* head = (LibTransform*)self->introduced_enemy->head_joint;

        if (head != 0)
        {
            if (head->matrix_ready == 0)
            {
                head->update_transform_matrix();
            }

            D_3EC570.x = head->transform.m[0][3];
            D_3EC570.y = head->transform.m[1][3];
            D_3EC570.z = head->transform.m[2][3];
            D_3EC570.w = 1.0f;
            D_3EC560.set(D_3EC570);
            D_3EC560.y = self->introduced_enemy->position.y;
            BattleStageHolder* map = g_battle->app->stage_holder;

            if (map != 0 && self->introduced_enemy->default_flight_height < 0.1f)
            {
                void* ground = map->stage;

                if (ground != 0)
                {
                    float height;
                    battle_sample_ground_height((BattleStage*)ground, &D_3EC560, (Battle265660Object3*)&height);
                    float rise = -(D_3EC560.y - height);
                    D_3EC560.y += rise;
                    D_3EC570.y += rise;
                }
            }
        }
        else
        {
            *(unsigned __int128*)&D_3EC570 = *(unsigned __int128*)&D_3EC560 = *(unsigned __int128*)&self->introduced_enemy->position;
            D_3EC570.y -= 0.8f * self->introduced_enemy->height;
        }

        self->distance_scale = self->goal_distance_scale = 1.8f;
        self->mode_time = 0.0f;
        self->mode_substep++;
    }
    case 1:
        if (!(self->mode_time < 130.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep++;
        }
        else
        {
            float amount = 0.2f + 0.25f * (self->mode_time / 130.0f);
            (FieldVec4B&)self->target = D_3EC570 * amount + D_3EC560 * (1.0f - amount);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, self->yaw, 0.0f, D_1B645C);
            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 2:
        if (!(self->mode_time < 30.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep++;
        }
        else
        {
            (FieldVec4B&)self->target = D_3EC570 * 0.71f + D_3EC560 * (1.0f - 0.71f);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, 40.0f + self->yaw, 16.0f, D_1B645C);
            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 3:
        if (!(self->mode_time < 100.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep++;
        }
        else
        {
            self->distance_scale = self->goal_distance_scale = 1.8f;
            float amount = 0.55f + 0.25f * (self->mode_time / 130.0f);
            (FieldVec4B&)self->target = D_3EC570 * amount + D_3EC560 * (1.0f - amount);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, self->yaw, 0.0f, D_1B645C);
            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 4:
        if (!(self->mode_time < 35.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep = 7;
        }
        else
        {
            self->distance_scale = self->goal_distance_scale = 1.6f;
            (FieldVec4B&)self->target = D_3EC570 * 0.5f + D_3EC560 * (1.0f - 0.5f);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, self->yaw - 110.0f, -16.0f, 1.2f * D_1B645C);
            BattleStageHolder* map = g_battle->app->stage_holder;

            if (map != 0)
            {
                void* ground = map->stage;

                if (ground != 0)
                {
                    float height;
                    float margin = 0.0f;
                    battle_sample_ground_height((BattleStage*)ground, &self->position, (Battle265660Object3*)&height);

                    if (self->position.y > height - margin)
                    {
                        self->position.y = height - margin;
                    }
                }
            }

            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 7:
        if (!(self->mode_time < 5.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep++;
        }
        else
        {
            self->distance_scale = self->goal_distance_scale = 4.6f;
            (FieldVec4B&)self->target = D_3EC570 * 0.97f + D_3EC560 * (1.0f - 0.97f);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, self->yaw, 6.0f, 1.5f * D_1B645C);
            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 8:
        if (!(self->mode_time < 65.0f))
        {
            self->mode_time = 0.0f;
            self->mode_substep++;
        }
        else
        {
            float amount = self->mode_time / 30.0f;

            if (amount > 1.0f)
            {
                amount = 1.0f;
            }

            self->display_scale = 0.5f + 0.5f * amount;
            float zoom = sinf_guess(0.5f * (3.1415927f * amount));
            self->distance_scale = self->goal_distance_scale = 1.5f + 3.1f * (1.0f - zoom);
            (FieldVec4B&)self->target = D_3EC570 * 0.97f + D_3EC560 * (1.0f - 0.97f);
            place_on_orbit((FieldVec4B&)self->position, (FieldVec4B&)self->target, self->yaw, 6.0f, 1.5f * D_1B645C);
            ((FieldVec4B&)self->goal_target).set(self->target);
            ((FieldVec4B&)self->goal_position).set(self->position);
        }

        break;
    case 9:
        self->is_intro_over = 1;
        self->mode_substep = 0xFF;
        break;
    }

    self->mode_time += g_battle->frame_ticks;
}

struct Battle247670Object
{
    u8 unk00[0x18];
    BattleApp* unk18;
    u8 unk1c[0x3C];
    float unk58;

    float get_unk58() const
    {
        return unk58;
    }
};

/**
 * @brief Return the distance between two points.
 * @param first First point.
 * @param second Second point.
 * @return Distance.
 */
static inline float get_distance(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A delta = first;
    FieldVec4A copy;
    copy = subtract_vector(delta, second);
    return vector_length(&delta);
}

/**
 * @brief Place a point on a sphere around a center.
 * @param out Receives the point; w is not written.
 * @param center Center of the sphere.
 * @param yaw Yaw in degrees.
 * @param pitch Pitch in degrees; a positive pitch lowers y.
 * @param distance Distance from the center.
 */
static inline void place_on_orbit(FieldVec4A& out, const FieldVec4A& center, float yaw, float pitch, float distance)
{
    FieldVec4A direction;
    FieldVec4A slope;
    func_004E6CF0(0.017453292f * (yaw - 90.0f), &direction);
    func_004E6CF0(0.017453292f * pitch, &slope);
    out.x = center.x + direction.z * (distance * slope.z);
    out.y = center.y - slope.w * distance;
    out.z = center.z + direction.w * (distance * slope.z);
}

/**
 * @brief Return the yaw of a direction.
 * @param direction Direction; only x and z are used.
 * @return Yaw in degrees, offset by 90.
 */
static inline float get_yaw(const FieldVec4A& direction)
{
    float yaw = func_00133158(direction.z, direction.x);
    yaw = 180.0f * yaw / 3.1415927f;
    yaw += 90.0f;
    return yaw;
}

/**
 * @brief Enemy introduction shot that moves around the enemy's front from a close view to a wider one.
 * @param self Battle camera.
 */
void update_enemy_shot_turn(BattleCamera* self)
{
    float ground_y;
    FieldVec4A direction;

    switch (self->mode_substep)
    {
    case 0:
        self->display_scale = 0.1f;
        start_enemy_shot(self);
        func_004E7600((void*)((s32)self->introduced_enemy + 0x90), &direction);
        self->yaw = get_yaw(direction);
        place_on_orbit(self->goal_position, self->goal_target, 20.0f + self->yaw, 15.0f, 2.5f * self->enemy_shot_distance);

        BattleStageHolder* stage = ((Battle247670Object*)g_battle)->unk18->stage_holder;

        if (stage != 0)
        {
            void* ground = stage->stage;

            if (ground != 0)
            {
                battle_sample_ground_height((BattleStage*)ground, &self->goal_position, (Battle265660Object3*)&ground_y);

                if (self->goal_position.y > ground_y - 15.0f)
                {
                    self->goal_position.y = ground_y - 15.0f;
                }
            }
        }

        place_on_orbit(self->position, self->goal_target, self->yaw - 35.0f, 5.0f, 2.0f * self->enemy_shot_distance);
        self->goal_distance_scale = 1.0f;
        self->distance_scale = 0.8f;
        self->mode_substep = 240;
        break;
    }

    switch (self->mode_substep)
    {
    case 240:
        if (get_distance(self->position, self->goal_position) < 60.0f)
        {
            self->mode_substep++;
            self->mode_time = 0.0f;
        }

        break;
    case 0xF1:
        self->mode_time += ((Battle247670Object*)g_battle)->unk58;

        if (!(self->mode_time < 100.0f))
        {
            self->is_intro_over = 1;
            self->mode_substep = 0xFF;
        }

        break;
    }

    float speed = self->display_scale + 0.025f * ((Battle247670Object*)g_battle)->get_unk58();
    self->display_scale = speed;

    if (!(speed < 1.0f))
    {
        self->display_scale = 1.0f;
    }
}

struct Battle247A00Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x630];
    float unk698;
};

struct Battle247A00Object2
{
    u8 unk00[0x274];
    float unk278;
};

/**
 * @brief Aim at the upper body of the introduced enemy, reset the camera's delays and speeds and work out the distance at which the enemy fits the screen.
 * @param self Battle camera.
 */
void start_enemy_shot(BattleCamera* self)
{
    FieldVec4A focus = ((Battle247A00Object3*)self->introduced_enemy)->unk60;
    float height = 25.0f + ((Battle247A00Object3*)self->introduced_enemy)->unk698;

    if (!(height <= 190.0f))
    {
        focus.y -= 0.64f * height;
    }
    else
    {
        focus.y -= 0.56f * height;
    }

    self->target = focus;
    self->goal_target = focus;
    self->move_delays[0] = 24.0f;
    self->move_delays[1] = 24.0f;
    self->scale_delays[0] = 40.0f;
    self->scale_delays[1] = 40.0f;
    self->speed = 0.2f;
    self->max_speed = 24.0f;
    self->acceleration = 2.0f;
    self->yaw = 0.0f;
    self->distance_scale = 1.0f;
    self->goal_distance_scale = 1.0f;
    self->roll = 0.0f;
    self->goal_roll = 0.0f;
    self->enemy_shot_distance = ((Battle247A00Object2*)self->camera)->unk278 * (self->projection_distance * ((height + 0.38f * height) / 416.0f));
    clear_vector((LibVector4*)&self->position_offset);
    self->position_offset.w = 1.0f;
    clear_vector((LibVector4*)&self->target_offset);
    self->target_offset.w = 1.0f;
}

/**
 * @brief Introduce an enemy: pick a shot by the enemy's id, size and the number of enemies, then run it until it ends. Buttons held on the first
 * pad choose the shot directly.
 * @param self Battle camera.
 */
void update_enemy_shot(BattleCamera* self)
{
    switch (self->mode_step)
    {
    case 0:
        self->mode_substep = 0;
        self->is_shot_mirrored = 0;
        self->is_shot_random = 0;
        const BattlePad* pad = &g_battle->pads->pads[0];
        // TODO: My guess is that a pad helper read the held buttons; the operands only come out in this order with the pointer.
        u32 held = *reinterpret_cast<const u32*>(&pad->held) & pad->button_mask;

        if (held & 0x10)
        {
            self->mode_step = 1;
            break;
        }

        if (held & 0x20)
        {
            self->mode_step = 2;
            break;
        }

        if (held & 0x40)
        {
            self->mode_step = 3;
            break;
        }

        if (held & 0x80)
        {
            self->mode_step = 4;
            break;
        }

        if (held & 0x1000)
        {
            self->mode_step = 6;
            break;
        }

        if (held & 0x2000)
        {
            self->mode_step = 7;
            break;
        }

        if ((held & 0x8000) && g_battle->app->characters->enemy_count >= 2)
        {
            if (held & 0x4000)
            {
                self->is_shot_mirrored = 1;
            }
            else
            {
                self->is_shot_mirrored = -1;
            }

            self->mode_step = 5;
            break;
        }

        if (held & 0x4000)
        {
            self->mode_step = 8;
            break;
        }

        s16 kind = self->introduced_enemy->record->character_id;
        s32 random_number = func_0010D570(100);

        switch (kind)
        {
        case 0x211:
        case 0x212:
        case 0x213:
        case 0x22E:
            if (g_battle->app->characters->enemy_count >= 2)
            {
                self->mode_step = 5;
            }

            break;
        case 0x1FF:
        case 0x16A:
        case 0x14C:
        case 0x1FB:
            if (g_battle->app->characters->enemy_count >= 2)
            {
                self->is_shot_mirrored = 1;
                self->mode_step = 5;
            }

            break;
        case 0x205:
        case 0x38:
        case 0x56:
        case 0x4E:
        case 0x53:
        case 0x165:
        case 0x1EC:
            self->mode_step = 3;
            break;
        case 0x34:
        case 0x15A:
        case 0x15B:
        case 0x15C:
        case 0x15D:
        case 0x1A:
        case 0x1F9:
            self->mode_step = 8;
            break;
        case 0x1EB:
        case 0x1EA:
            if (g_battle->app->characters->enemy_count >= 2)
            {
                self->is_shot_mirrored = 1;
                self->mode_step = 5;
            }
            else
            {
                self->mode_step = 7;
            }

            break;
        case 0x7:
        case 0x57:
        case 0x19:
        case 0x51:
        case 0x1CE:
        case 0x1CF:
        case 0x1D0:
        case 0x1D1:
        case 0xC5:
        case 0x1ED:
            self->mode_step = 1;
            break;
        case 0x21E:
        case 0x1FA:
        case 0x3C:
        case 0x1BA:
            self->mode_step = 4;
            break;
        case 0x4C:
        case 0x204:
        case 0x33:
            self->mode_step = 6;
            break;
        case 0x23A:
            self->mode_step = 6;
            break;
        case 0x18:
        case 0x50:
        case 0x14:
        case 0x236:
        case 0x58:
        case 0x192:
        case 0x10:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
            self->mode_step = 7;
            break;
        case 0x2E:
            self->is_shot_random = 1;
            self->mode_step = D_1B6070[random_number % 5];
            break;
        case 0x55:
        case 0x1DE:
        case 0x1DF:
        case 0x1E0:
        case 0x1E1:
            self->mode_step = D_1B6078[random_number % 4];
            break;
        case 0x203:
        case 0x23B:
            self->mode_step = D_1B607C[random_number % 2];
            break;
        case 0x4D:
            self->mode_step = D_1B6080[random_number % 3];
            break;
        case 0x23F:
        case 0x240:
            self->mode_step = D_1B6088[random_number % 5];
            break;
        default:
            s32 enemy_count = g_battle->app->characters->enemy_count;

            if (enemy_count == 2)
            {
                self->mode_step = 5;
            }
            else if (enemy_count >= 3 && (u32)func_0010D570(100) < 20)
            {
                self->mode_step = 5;
            }
            else
            {
                BattleActor* enemy = self->introduced_enemy;
                float radius = enemy->radius;

                if (radius < 65.0f && !(enemy->height <= 100.0f))
                {
                    self->mode_step = D_1B6090[(u32)random_number % 3];
                }
                else if (2.0f * radius < enemy->height)
                {
                    if (enemy->default_flight_height < 0.1f && (s32)enemy->head_joint != 0)
                    {
                        self->mode_step = D_1B6094[(u32)random_number % 3];
                    }
                    else
                    {
                        self->mode_step = D_1B6098[(u32)random_number % 3];
                    }
                }
                else
                {
                    self->mode_step = D_1B609C[(u32)random_number & 1];
                }
            }

            break;
        }

        break;
    case 1:
        update_enemy_shot_swing(self);
        break;
    case 2:
        update_enemy_shot_far_pan(self);
        break;
    case 3:
        update_enemy_shot_descent(self);
        break;
    case 4:
        update_enemy_shot_face_player(self);
        break;
    case 5:
        update_enemy_shot_pair(self);
        break;
    case 6:
        update_enemy_shot_rise(self);
        break;
    case 7:
        update_enemy_shot_cuts(self);
        break;
    case 8:
        update_enemy_shot_turn(self);
        break;
    }

    if (self->mode_substep == 0xFF)
    {
        self->mode_step = 0xFF;
        self->display_scale = 1.0f;
    }
}
