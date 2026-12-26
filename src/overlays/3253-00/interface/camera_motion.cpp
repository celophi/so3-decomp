#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"

extern s32 D_1B6450;
extern const char D_3E0F78[];
extern const char D_3E0F80[];
extern const char D_3E0F88[];
extern const char D_3E0F90[];
extern const char D_3E0F98[];
extern const char D_3E0FA0[];

/**
 * @brief Show a dying boss: first together with the player, then past a player's shoulder, then from the front while turning.
 * The last state stays on the boss and lets the two sticks tune the framing, with the numbers printed on the screen.
 * @param self Battle camera.
 */
void update_boss_dying_camera(BattleCamera* self)
{
    self->shot_time_left -= g_battle->frame_ticks;

    switch (self->mode_step)
    {
    case 0:
        collect_closeup_players(self);
        self->far_actor = self->followed_actor;
        self->shot_distance = 1200.0f;
        self->shot_time_left = 280.0f;
        self->mode_step++;
    case 1:
        if (self->shot_time_left < 0.0f)
        {
            self->shot_time_left = 400.0f;
            self->mode_step++;
        }

        self->near_actor = self->closeup_players[0];
        turn_camera_to_goal(self);
        frame_closeup_actors(self, 0.0f, 1.0f);
        break;
    case 2:
        switch (self->closeup_player_count)
        {
        case 1:
            self->near_actor = self->closeup_players[0];
            break;
        case 2:
            self->near_actor = self->closeup_players[1];
            break;
        case 3:
            self->near_actor = self->closeup_players[resident_random_below(2) + 1];
            break;
        }

        frame_two_actors(self, self->near_actor, self->far_actor, 0.35f, 0.56f, -0.14f, 0.7f, 0.5f);
        self->target = self->goal_target;
        self->position = self->goal_position;
        self->position.y -= 300.0f;
        float speed = 450.0f / self->shot_time_left;
        self->speed = speed;
        self->max_speed = speed;
        self->acceleration = 0.0f;
        self->mode_step++;
    case 3:
        if (self->shot_time_left < 0.0f)
        {
            self->shot_time_left = 1400.0f;
            self->mode_step++;
        }

        break;
    case 4:
    {
        float facing = get_yaw(&self->far_actor->rotation);
        float yaw = facing - 5.0f;
        self->yaw = yaw;
        self->goal_yaw = 20.0f + yaw;
        place_camera_around_actor(self, self->far_actor, 1);
        self->target = self->goal_target;
        self->position = self->goal_position;
        self->mode_step++;
        break;
    }
    case 5:
        if (self->shot_time_left < 0.0f)
        {
            self->mode_step++;
        }

        turn_camera_to_goal(self);
        place_camera_around_actor(self, self->far_actor, 0);
        break;
    default:
        self->mode_step = 0xFF;
        break;
    case 0xFF:
    {
        clear_vector((LibVector4*)&self->position_offset);
        self->position_offset.w = 1.0f;
        clear_vector((LibVector4*)&self->target_offset);
        self->target_offset.w = 1.0f;
        self->speed = 0.0f;
        self->max_speed = 0.0f;
        self->acceleration = 0.0f;
        s32 right_y = g_battle->pads->pads[0].sticks_disabled != 0 ? 0 : g_battle->pads->pads[0].right_y;
        // TODO: My guess is that this slowed something down in an earlier version; the result isn't used, but the original still compares it.
        float range = 80.0f;
        float turn = right_y / range;

        if (turn > 0.0f)
        {
            turn *= range;
        }

        s32 stick_x;
        s32 stick_y;
        const BattlePads* pads = g_battle->pads;

        if (pads->pads[1].sticks_disabled != 0)
        {
            stick_x = 0;
            stick_y = 0;
        }
        else
        {
            stick_x = pads->pads[1].right_x;
            stick_y = pads->pads[1].left_x;
        }

        float near_side = static_cast<float>(stick_x) / 80.0f;
        float far_side = static_cast<float>(stick_y) / 80.0f;
        const BattleState* battle = g_battle;
        s32 pressed = battle->pads->pads[0].pressed & battle->pads->pads[0].button_mask;

        if (pressed & 0x10)
        {
            D_1B6450--;

            if (D_1B6450 < 0)
            {
                D_1B6450 = 0;
            }
        }
        else if (pressed & 0x40)
        {
            D_1B6450++;

            if (self->closeup_player_count + 3 <= D_1B6450)
            {
                D_1B6450 = self->closeup_player_count + 2;
            }
        }

        float distance = 0.0f;

        if (D_1B6450 < self->closeup_player_count)
        {
            const BattleActor* actor = self->closeup_players[D_1B6450];
            const BattleActor* boss = self->far_actor;
            distance = vector_distance(&actor->position, &boss->position);
        }

        char actor_text[16];
        char distance_text[16];
        char near_text[16];
        char far_text[16];
        func_004D9980(D_1B6644, 350, 50);
        func_004D91E0(D_1B6644, 0x80808080, 24, 24);
        func_004D9590(D_1B6644, D_3E0F78);
        func_004D9590(D_1B6644, D_3E0F80);
        func_004D9590(D_1B6644, func_0010E1E0(actor_text, D_1B6450, 0, 0x20));
        func_004D9590(D_1B6644, D_3E0F88);
        func_004D9590(D_1B6644, D_3E0F90);
        func_004D9590(D_1B6644, D_3E0F80);
        func_004D9590(D_1B6644, func_0010E1E0(distance_text, distance, 0, 0x20));
        func_004D9590(D_1B6644, D_3E0F88);
        func_004D9590(D_1B6644, D_3E0F98);
        func_004D9590(D_1B6644, D_3E0F80);
        func_004D9590(D_1B6644, func_0010E1E0(near_text, 100.0f * near_side, 0, 0x20));
        func_004D9590(D_1B6644, D_3E0F88);
        func_004D9590(D_1B6644, D_3E0FA0);
        func_004D9590(D_1B6644, D_3E0F80);
        func_004D9590(D_1B6644, func_0010E1E0(far_text, 100.0f * far_side, 0, 0x20));
        func_004D9590(D_1B6644, D_3E0F88);
        func_004D91E0(D_1B6644, 0x80808080, 16, 16);

        if (D_1B6450 < self->closeup_player_count)
        {
            frame_two_actors(self, self->closeup_players[D_1B6450], self->far_actor, 0.35f, near_side, far_side, 0.7f, 0.5f);
        }
        else
        {
            self->yaw = self->goal_yaw = get_yaw(&self->far_actor->rotation);
            place_camera_around_actor(self, self->far_actor, D_1B6450 - self->closeup_player_count);
        }

        break;
    }
    }
}

/**
 * @brief Turn the camera's yaw towards its goal, slowly at first when the goal is far away.
 * @param self Battle camera.
 */
void turn_camera_to_goal(BattleCamera* self)
{
    float goal = self->goal_yaw;
    float difference = self->yaw - goal;
    float distance = ee_abs(difference);

    if (!(distance <= 25.0f))
    {
        self->turn_delay += g_battle->frame_step;

        if (self->turn_delay < 50.0f)
        {
            distance *= 0.25f;
        }
    }
    else
    {
        self->turn_delay = 0.0f;
    }

    float step = 0.1f * distance;

    if (!(step <= 2.25f))
    {
        step = 2.25f;
    }

    float scaled_step = step * g_battle->frame_step;

    if (!(difference <= 0.0f))
    {
        float lowered_yaw = self->yaw - scaled_step;
        self->yaw = lowered_yaw;

        if (lowered_yaw < goal)
        {
            self->yaw = goal;
        }
    }
    else
    {
        float raised_yaw = self->yaw + scaled_step;
        self->yaw = raised_yaw;

        if (!(raised_yaw <= goal))
        {
            self->yaw = goal;
        }
    }
}

/**
 * @brief Place the camera's goal so that a near actor and a far actor sit at given places on the screen.
 * @param self Battle camera.
 * @param near Actor close to the camera.
 * @param far Actor further away.
 * @param width Part of the screen width the near actor fills.
 * @param near_side Sideways place of the near actor, 0 for the middle.
 * @param far_side Sideways place of the far actor, 0 for the middle.
 * @param near_height Part of the near actor's height the camera sits at.
 * @param far_height Part of the far actor's height the camera looks at.
 */
void frame_two_actors(BattleCamera* self, BattleActor* near, BattleActor* far, float width, float near_side, float far_side,
                      float near_height, float far_height)
{
    // TODO: Keeps the distance on the stack; the original probably passed its address somewhere.
    volatile float far_distance;
    FieldVec4A delta;
    delta.x = far->position.x - near->position.x;
    delta.y = far->position.y - near->position.y;
    delta.z = far->position.z - near->position.z;
    delta.w = far->position.w;
    float length = vector_length(&delta);
    scale_vector(delta, 1.0f / length);
    float near_distance = 2.0f * (self->projection_distance * near->get_radius()) / (512.0f * width);
    float near_offset = 256.0f * near_side * near_distance / self->projection_distance;
    float slope = 256.0f * far_side / self->projection_distance;
    float ratio = (near_offset - slope * near_distance) / length;
    float root = ee_sqrt_in_place(1.0f + (slope * slope - ratio * ratio));
    float cosine = (root + slope * ratio) / (1.0f + slope * slope);
    far_distance = near_distance + cosine * length;
    float far_offset = slope * far_distance;
    float sine = ratio + -slope * cosine;
    float side = -cosine * near_offset + -sine * near_distance;
    float depth = -sine * near_offset + -cosine * near_distance;
    float target_side = side + sine * far_distance;
    float target_depth = depth + cosine * far_distance;
    self->goal_position = *near->get_position();
    self->goal_position.x += delta.z * side + delta.x * depth;
    self->goal_position.z += -delta.x * side + delta.z * depth;
    self->goal_target = *near->get_position();
    self->goal_target.x += delta.z * target_side + delta.x * target_depth;
    self->goal_target.z += -delta.x * target_side + delta.z * target_depth;
    float target_y = far->get_position()->y - far_height * far->height;
    self->goal_target.y = target_y;
    float top = near->get_position()->y - near_height * near->height;
    self->goal_position.y = top - near_distance * ((target_y - top) / (far_distance - near_distance));
    clear_vector((LibVector4*)&self->position_offset);
    self->position_offset.w = 1.0f;
    clear_vector((LibVector4*)&self->target_offset);
    self->target_offset.w = 1.0f;
}

struct Battle2488C0Object3
{
    u8 unk00[0x274];
    float unk278;
};

/**
 * @brief Place the camera's goal around an actor at the current yaw, far enough away to fit the actor's height.
 * @param self Battle camera.
 * @param actor Actor to look at.
 * @param preset Entry of the pitch and distance tables.
 */
void place_camera_around_actor(BattleCamera* self, BattleActor* actor, s32 preset)
{
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float height = actor->height;
    self->goal_distance_scale = 1.2f;
    float added_distance = D_3DCFC8[preset];
    float pitch = D_3DCFD8[preset];
    self->target_offset.x = 0.0f;
    self->target_offset.y = 0.55f * -height;
    self->target_offset.z = 0.0f;
    self->target_offset.w = 1.0f;
    self->goal_target = actor->position;
    self->sight_point = actor->position;
    self->sight_point.y -= 0.74f * height;
    center = self->goal_target;
    center.x += self->target_offset.x;
    center.y += self->target_offset.y;
    center.z += self->target_offset.z;
    float fit_distance = ((Battle2488C0Object3*)self->camera)->unk278 * (self->projection_distance * ((height + 0.38f * height) / 416.0f));
    func_004E6CF0(0.017453292f * (self->yaw - 90.0f), &yaw);
    func_004E6CF0(0.017453292f * pitch, &slope);
    float distance = fit_distance + added_distance;
    self->goal_position.x = center.x + yaw.z * (distance * slope.z);
    self->goal_position.y = center.y - slope.w * distance;
    self->goal_position.z = center.z + yaw.w * (distance * slope.z);
}

/**
 * @brief Place a point on a sphere around a center.
 * @param out Receives the point; w is not written.
 * @param center Center of the sphere.
 * @param yaw Yaw in degrees.
 * @param pitch Pitch in degrees; a positive pitch lowers y.
 * @param distance Distance from the center.
 */
static inline void place_on_orbit(FieldVec4A& out, FieldVec4B& center, float yaw, float pitch, float distance)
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
 * @brief Place the camera's goal so that both actors of a boss defeat shot fit on the screen.
 * @param self Battle camera.
 * @param tilt_offset Pitch added to the computed one, in degrees.
 * @param margin Extra width kept around the actors; 1 adds 45 percent.
 */
void frame_closeup_actors(BattleCamera* self, float tilt_offset, float margin)
{
    FieldVec4B near_position;
    FieldVec4B far_position;
    FieldVec4B center;
    FieldVec4B delta;
    FieldVec4A point;
    FieldVec4A turn;
    FieldVec4A side_turn;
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
    BattleActor* near = self->near_actor;
    near_position.set(near->position);
    BattleActor* far = self->far_actor;
    far_position.set(far->position);
    delta.set(near_position);
    delta -= far_position;
    center = near_position - delta * 0.5f;
    min_side = 3.4028235e38f;
    max_side = -3.4028235e38f;
    min_y = 3.4028235e38f;
    max_y = -3.4028235e38f;
    yaw = func_00133158(far_position.z - near_position.z, far_position.x - near_position.x);
    func_004E6CF0(-yaw, &turn);

    for (s32 i = 0; i < 2; i++)
    {
        float bottom;
        float radius;

        if (i == 0)
        {
            point = *(FieldVec4A*)&near_position;
            radius = near->radius;
            bottom = point.y - near->height;
        }
        else
        {
            point = far->position;
            radius = far->radius;
            bottom = point.y - far->height;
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
        float edge = side - radius;

        if (!(min_side <= edge))
        {
            min_side = edge;
        }

        edge = side + radius;

        if (max_side < edge)
        {
            max_side = edge;
        }
    }

    width = max_side - min_side;
    height = max_y - min_y;
    func_004E6CF0(yaw, &turn);
    float middle = min_side + 0.5f * width;
    // TODO: going through a reference for this one coordinate looks odd, but it keeps the stores in order.
    float& center_z = center.z;
    float moved_x = center.x + middle * turn.z;
    float moved_z = center_z + middle * turn.w;
    center.x = moved_x;
    center.y = max_y;
    center_z = moved_z;
    center.w = 1.0f;
    distance = self->projection_distance * (width * (1.0f + 0.45f * margin) / 512.0f);
    float size = 1.5f * height;
    float depth = self->camera->pixel_aspect * (self->projection_distance * ((size + 0.32f * size) / 416.0f));
    distance = distance > depth ? distance : depth;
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

        self->goal_distance_scale = 1.2f;
    }

    tilt += tilt_offset;

    if ((self->is_mode_new == 0 && !(distance * (1.0f / self->goal_distance_scale) - self->last_distance <= 10.0f)) || !(self->last_distance_scale - self->goal_distance_scale <= 0.02f))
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

    func_004E6CF0(0.017453292f * self->yaw, &side_turn);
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
}

/**
 * @brief Collect the players a boss defeat shot can show, starting with the one that ended the battle.
 * @param self Battle camera.
 */
void collect_closeup_players(BattleCamera* self)
{
    s32 actor_count;
    s32 i;
    BattleCharacterManager* characters;
    BattleActor* actor;
    self->closeup_player_count = 0;
    BattleActor* result_actor = (BattleActor*)g_battle->app->result_actor;

    if (result_actor != 0)
    {
        if (result_actor->is_enemy == 1)
        {
            BattleActor* target = result_actor->target;

            if (target != 0)
            {
                self->closeup_players[self->closeup_player_count++] = target;
            }
        }
        else
        {
            self->closeup_players[self->closeup_player_count++] = result_actor;
        }
    }

    characters = g_battle->app->characters;
    actor_count = characters->party_count + characters->enemy_count;

    for (i = 0; i < actor_count; i++)
    {
        actor = characters->actors[i];

        if (actor != 0 && result_actor != actor && !actor->is_enemy)
        {
            self->closeup_players[self->closeup_player_count++] = actor;
        }
    }
}

struct Battle2492C0Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle2492C0Object3
{
    float unk00;
    u8 unk04[0x18];
};

extern Battle2492C0Object3 D_3DCDE0[];
extern Battle2492C0Object3 D_3DCDE4[];
extern Battle2492C0Object3 D_3DCDE8[];

/**
 * @brief Switch the battle camera to another mode and load the mode's delays and speeds.
 * Versus battles and an escape can change or block the request.
 * @param self Battle camera.
 * @param mode New mode.
 * @param restarts Nonzero to load the mode again when it is already active.
 */
void set_camera_mode(BattleCamera* self, s32 mode, s32 restarts)
{
    BattleState* battle = g_battle;

    if (battle->settings->unk22 == 1 && (mode == 0xD || (u32)(mode - 3) <= 2 || mode == 6))
    {
        if ((u32)(mode - 4) <= 1 || mode == 6)
        {
            mode = 0xC;
        }
        else
        {
            mode = 0;
        }
    }

    if (battle->status->unk07_bits.is_escaping == 0 || status_of(battle)->phase > 4 || mode == 0xB)
    {
        if (self->mode != mode || restarts != 0)
        {
            Battle2492C0Object2* speeds = (Battle2492C0Object2*)((s32)D_3DCDD0 + mode * 0x1C);
            self->mode_step = 0;
            self->move_delays[0] = speeds->unk00;
            self->mode_substep = 0;
            self->move_delays[1] = speeds->unk04;
            self->is_shot_mirrored = 0;
            self->scale_delays[0] = speeds->unk08;
            self->is_shot_random = 0;
            self->scale_delays[1] = speeds->unk0c;
            self->speed = D_3DCDE0[mode].unk00;
            self->max_speed = D_3DCDE4[mode].unk00;
            self->acceleration = D_3DCDE8[mode].unk00;
            self->max_scale_speed = 0.0f;
            self->scale_acceleration = 0.0f;
            self->max_roll_speed = 0.0f;
            self->roll_acceleration = 0.0f;

            if (mode != 0x10)
            {
                self->goal_distance_scale = 1.0f;
            }

            self->mode = mode;
            self->is_mode_new = 1;
            self->mode_time = 0.0f;
            self->swing_time = 0.0f;
            self->mode_time_left = 0.0f;
            self->swing_distance = 4000.0f;
        }
    }
}

/**
 * @brief Shake the battle camera, unless a longer shake is running.
 * @param self Battle camera.
 */
void start_battle_camera_shake(BattleCamera* self, FieldVec4A* object, FieldVec4A* object2, float amount, float amount2)
{
    float scale = amount2;

    if (self->shake_time_left < amount || amount <= 0.0f)
    {
        if (amount <= 0.0f)
        {
            clear_vector((LibVector4*)&self->shake_amplitude);
            self->shake_time_left = 0.0f;
            self->shake_duration = 0.0f;
            return;
        }

        self->shake_amplitude = (*object);
        self->shake_time_left = amount;
        self->shake_duration = amount;

        if (scale < 0.0f)
        {
            scale = 0.0f;
        }
        else if (!(scale <= 1.0f))
        {
            scale = 1.0f;
        }

        self->shake_falloff = scale;

        if (object2 != 0 && (*object2).w != 999.9f)
        {
            self->shake_origin = (*object2);
            return;
        }

        *(s32*)((u8*)self + 0xEC) = 0x4479F99A;
    }
}

/**
 * @brief Shake the battle camera from the place of a node.
 * @param self Battle camera.
 */
void start_battle_camera_shake_at(void* self, void* object, LibTransform* object2, float amount, float amount2)
{
    FieldVec4A vector;

    if (object2 != 0)
    {
        if (object2->matrix_ready == 0)
        {
            object2->update_transform_matrix();
        }

        vector.x = object2->transform.m[0][3];
        vector.y = object2->transform.m[1][3];
        vector.z = object2->transform.m[2][3];
        vector.w = 1.0f;
    }
    else
    {
        vector.w = 999.9f;
    }

    start_battle_camera_shake((BattleCamera*)self, (FieldVec4A*)object, (FieldVec4A*)&vector, amount, amount2);
}

/**
 * @brief Let the camera follow an actor.
 * @param self Battle camera.
 * @param actor Actor to follow; null keeps the current one.
 */
void set_camera_actor(BattleCamera* self, s32 actor)
{
    if (actor != 0)
    {
        self->followed_actor = (BattleActor*)actor;
    }
}

/**
 * @brief Let the camera follow an actor if it is the controlled one, or a standing one during an escape.
 * @param self Battle camera.
 */
void follow_actor_with_camera(BattleCamera* self, BattleActor* object)
{
    bool state = 0;

    if (g_battle->status->controlled_member == object->battle_slot)
    {
        state = 1;
    }
    else if (g_battle->get_unk68()->unk07_bits.is_escaping != 0 && !battle_actor_is_down(object) && !is_out_of_battle((const BattleObjectB84*)object))
    {
        state = 1;
    }

    if (state)
    {
        self->followed_actor = object;
    }
}

/**
 * @brief Choose what the action camera shows and turn it sideways to the line between the actor and its subject.
 * @param self Battle camera.
 * @param uses_focus_position Nonzero to aim at the focus position, 0 to aim at the actor's target.
 * @param framed_objects Bit 0 keeps the target on the screen, bit 1 the focus position.
 * @param added_distance Distance added to the computed one.
 */
void set_camera_framing(BattleCamera* self, s32 uses_focus_position, s32 framed_objects, float added_distance)
{
    FieldVec4A position;
    BattleActor* actor_target;
    FieldVec4A subject;
    self->uses_focus_position = uses_focus_position;
    self->framed_objects = framed_objects;
    self->focus_distance = added_distance;
    position = self->followed_actor->position;

    if (uses_focus_position == 0)
    {
        BattleActor* actor = self->followed_actor;
        actor_target = actor->target;

        if (actor_target != 0)
        {
            subject = actor_target->position;
        }
        else
        {
            subject = actor->destination;
        }
    }
    else
    {
        subject = self->focus_position;
    }

    float yaw = 180.0f * atan2f(subject.z - position.z, subject.x - position.x) / 3.1415927f;
    yaw -= 60.0f;

    if (yaw < -90.0f)
    {
        yaw += 180.0f;
    }
    else if (!(yaw <= 90.0f))
    {
        yaw -= 180.0f;
    }

    self->goal_yaw = yaw;
}

/**
 * @brief Give the action camera a place to keep on the screen.
 * @param self Battle camera.
 * @param position Center of the place; null keeps the current one.
 * @param shape 1 for an upright cylinder, otherwise a sphere.
 * @param radius Radius of the place.
 * @param height Height of the cylinder.
 */
void set_camera_focus(BattleCamera* self, FieldVec4A* position, s8 shape, float radius, float height)
{
    if (position != 0)
    {
        self->focus_position = (*position);
        self->focus_shape = shape;
        self->focus_radius = radius;
        self->focus_height = height;
    }
}

/**
 * @brief Measure the area the standing actors cover: its center, width, depth, top and bottom.
 * @param self Battle camera.
 * @param side 0 for all actors, 1 for the players or 2 for the enemies.
 * @param yaw Degrees to turn the positions by before measuring.
 * @param pivot_x X of the point to turn around.
 * @param pivot_z Z of the point to turn around.
 */
void measure_fighter_bounds(BattleCamera* self, s32 side, float yaw, float pivot_x, float pivot_z)
{
    float max_x;
    float max_z;
    float min_x;
    float min_z;
    float min_y;
    float max_y;
    float x;
    float y;
    float top;
    float offset_z;
    float cosine;
    float depth;
    float sine;
    float z;
    float width;
    bool is_unturned;
    bool has_actor;
    s32 i;
    BattleCharacterManager* characters;
    BattleActor* actor;
    FieldVec4A turn;
    max_x = -3.4028235e38f;
    min_x = 3.4028235e38f;
    characters = g_battle->app->characters;
    is_unturned = 0;
    max_z = -3.4028235e38f;
    max_y = -3.4028235e38f;
    min_z = 3.4028235e38f;
    min_y = 3.4028235e38f;

    if (yaw == 0.0f)
    {
        is_unturned = 1;
    }

    if (!is_unturned)
    {
        func_004E6CF0(0.017453292f * yaw, &turn);
    }

    has_actor = 0;

    for (i = 0; i < 0xB; i++)
    {
        actor = characters->actors[i];

        if (actor == 0)
        {
            continue;
        }

        s32 actor_side = actor->is_enemy;

        if ((side == 0 || actor_side + 1 == side) && (actor_side != 1 || !battle_actor_is_down(actor)))
        {
            y = actor->position.y;
            x = actor->position.x;
            z = actor->position.z;
            top = y - actor->height;

            if (!is_unturned)
            {
                offset_z = z - pivot_z;
                sine = turn.w;
                cosine = turn.z;
                x = pivot_x + (cosine * (x - pivot_x) - sine * offset_z);
                z = pivot_z + (sine * (x - pivot_x) + cosine * offset_z);
            }

            if (!(x <= max_x))
            {
                max_x = x;
            }

            if (x < min_x)
            {
                min_x = x;
            }

            if (!(z <= max_z))
            {
                max_z = z;
            }

            if (z < min_z)
            {
                min_z = z;
            }

            if (top < min_y)
            {
                min_y = top;
            }

            if (!(y <= max_y))
            {
                max_y = y;
            }

            has_actor = 1;
        }
    }

    if (!has_actor)
    {
        max_x = 100.0f;
        min_x = -100.0f;
        max_z = 100.0f;
        min_y = 100.0f;
        min_z = -100.0f;
        max_y = -100.0f;
    }

    width = max_x - min_x;
    self->bounds_width = width;
    depth = max_z - min_z;
    self->bounds_center_x = min_x + 0.5f * width;
    self->bounds_depth = depth;
    self->bounds_center_z = min_z + 0.5f * depth;
    self->bounds_top = min_y;
    self->bounds_bottom = max_y;
}

/**
 * @brief Test whether a value is within 0.00005 of zero.
 * @param value Value to test.
 * @return 1 if it is, otherwise 0.
 */
static inline u8 is_near_zero(float value)
{
    float distance = ee_abs(value);
    bool result = false;

    if (distance < 0.00005f)
    {
        result = true;
    }

    return result;
}

/**
 * @brief Move the camera's distance scale and its roll towards their goals.
 * @param self Battle camera.
 */
void move_camera_scale_and_roll(BattleCamera* self)
{
    float ticks;
    float max_speed;
    float speed;
    float goal;
    float current;
    float acceleration;
    u8 mode = self->mode;

    if (mode == 0xE || mode == 0xF)
    {
        ticks = g_battle->frame_ticks;
    }
    else
    {
        ticks = g_battle->frame_step;
    }

    s32 pass = 0;

    while (pass < 2)
    {
        if (pass == 0)
        {
            goal = self->goal_distance_scale;
            current = self->distance_scale;
            speed = self->scale_speed;
            max_speed = self->max_scale_speed;
            acceleration = self->scale_acceleration;
        }
        else
        {
            goal = self->goal_roll;
            current = self->roll;
            speed = self->roll_speed;
            max_speed = self->max_roll_speed;
            acceleration = self->roll_acceleration;
        }

        if (!(max_speed <= 0.0f))
        {
            if (acceleration <= 0.0f)
            {
                speed = max_speed;
            }
            else
            {
                speed += acceleration;

                if (!(speed <= max_speed))
                {
                    speed = max_speed;
                }
            }
        }

        float step = goal - current;

        if (is_near_zero(step))
        {
            current = goal;
        }
        else
        {
            step /= self->scale_delays[pass];

            if (!(max_speed <= 0.0f))
            {
                if (!(ee_abs(step) <= max_speed))
                {
                    speed = max_speed;
                }

                if (!(step <= 0.0f))
                {
                    step = speed;
                }
                else
                {
                    step = -speed;
                }
            }
            else
            {
                speed = step;
            }

            current += step * ticks;
        }

        if (pass == 0)
        {
            self->distance_scale = current;
            self->scale_speed = speed;
        }
        else
        {
            self->roll = current;
            self->roll_speed = speed;
        }

        pass++;
    }
}

/**
 * @brief Move the camera's position and target towards their goals, limited by the current speed.
 * @param self Battle camera.
 */
void move_camera_to_goal(BattleCamera* self)
{
    float limits[2];
    FieldVec4A delta;
    FieldVec4A goal;
    FieldVec4A step;
    float ticks;

    if (self->mode == 0xE || self->mode == 0xF)
    {
        ticks = g_battle->frame_ticks;
    }
    else
    {
        ticks = g_battle->frame_step;
    }

    if (!(self->max_speed <= 0.0f))
    {
        if (self->acceleration <= 0.0f)
        {
            self->speed = self->max_speed;
        }
        else
        {
            self->speed += self->acceleration;

            if (!(self->speed <= self->max_speed))
            {
                self->speed = self->max_speed;
            }
        }

        delta = self->goal_position;
        delta.x += self->position_offset.x;
        delta.y += self->position_offset.y;
        delta.z += self->position_offset.z;
        delta.x -= self->position.x;
        delta.y -= self->position.y;
        delta.z -= self->position.z;
        float first = vector_length(&delta);
        delta = self->goal_target;
        delta.x += self->target_offset.x;
        delta.y += self->target_offset.y;
        delta.z += self->target_offset.z;
        delta.x -= self->target.x;
        delta.y -= self->target.y;
        delta.z -= self->target.z;
        float second = vector_length(&delta);
        float scale = ee_rsqrt(1.0f, first * first + second * second);
        limits[0] = self->speed * (first * scale);
        limits[1] = self->speed * (second * scale);

        if (limits[0] < 0.005f && limits[1] < 0.005f)
        {
            self->speed = 0.0f;
        }
    }

    for (s32 i = 0; i < 2; i++)
    {
        FieldVec4A* position;

        if (i == 0)
        {
            position = &self->position;
            goal = self->goal_position;
            goal.x += self->position_offset.x;
            goal.y += self->position_offset.y;
            goal.z += self->position_offset.z;
        }
        else
        {
            position = &self->target;
            goal = self->goal_target;
            goal.x += self->target_offset.x;
            goal.y += self->target_offset.y;
            goal.z += self->target_offset.z;
        }

        step = goal;
        step.x -= position->x;
        step.y -= position->y;
        step.z -= position->z;

        if (vector_length(&step) < 0.05f)
        {
            *position = goal;
        }
        else
        {
            float rate = 1.0f / self->move_delays[i];
            step.x = rate * (step.x * ticks);
            step.y = rate * (step.y * ticks);
            step.z = rate * (step.z * ticks);

            if (!(self->max_speed <= 0.0f))
            {
                step.w = 1.0f;
                float length = vector_length(&step);

                if (!(ee_abs(length) <= limits[i]))
                {
                    float distance = ticks * limits[i];
                    func_004EA000(&step);
                    step.x *= distance;
                    step.y *= distance;
                    step.z *= distance;
                }
            }

            position->x += step.x;
            position->y += step.y;
            position->z += step.z;
        }
    }
}

/** Surface the last collision test hit. */
struct CollisionSurface
{
    u8 unk00[0x8];
    u8 flags;
};

struct CollisionHit
{
    s32 unk00;
    CollisionSurface* surface;
    u8 unk08[0x10];
};

extern CollisionHit D_51DEB0;

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move the camera's goal around or over parts of the stage that block the view of the followed actor.
 * @param self Battle camera.
 */
void avoid_camera_obstacles(BattleCamera* self)
{
    float height;
    float yaw;
    bool found;
    void* ground;
    FieldVec4A position;
    FieldVec4A sight;
    FieldVec4A probe;
    FieldVec4A turn;
    BattleStage* stage = g_battle->app->stage_holder->stage;

    if (stage != 0)
    {
        ground = stage->ground;

        if (ground != 0)
        {
            lib_transform_vector(&self->orientation_matrix, &self->goal_position, &position);
            height = 0.0f;
            yaw = 0.0f;
            sight = self->sight_point;
            g_shape_test_mask = 0xC0;
            g_second_shape_test_mask = 0xFF;
            probe = position;
            g_ground_test_radius = 10.0f;

            if (collision_hits_segment(ground, &probe, &sight) != 0)
            {
                s32 step;
                s32 flags = D_51DEB0.surface->flags;
                found = false;

                if (flags & 0x40)
                {
                    g_shape_test_mask = 0x40;
                    g_second_shape_test_mask = 0xFF;
                    g_ground_test_radius = 30.0f;
                    float angle = 0.0f;

                    for (step = 0; step < 8; step++)
                    {
                        angle += 3.5f;

                        for (s32 k = 0; k < 2; k++)
                        {
                            yaw = -angle;

                            if (k == 1)
                            {
                                yaw = angle;
                            }

                            if (collision_hits_segment(ground, &probe, &sight) != 0)
                            {
                                func_004E6CF0(0.017453292f * yaw, &turn);
                                float offset_x = position.x - sight.x;
                                probe.x = sight.x + (turn.z * offset_x - turn.w * (position.z - sight.z));
                                probe.z = sight.z + (turn.z * (position.z - sight.z) + turn.w * offset_x);
                            }
                            else
                            {
                                found = true;
                                break;
                            }
                        }

                        if (found)
                        {
                            break;
                        }
                    }
                }

                if (flags & 0x80 || !found)
                {
                    g_shape_test_mask = 0x80;
                    g_second_shape_test_mask = 0xFF;
                    probe = position;

                    for (s32 i = 0; i < 20; i++)
                    {
                        height -= 40.0f;
                        probe.y -= 40.0f;

                        if (collision_hits_segment(ground, &probe, &sight) == 0)
                        {
                            float distance_scale = self->distance_scale;

                            if (!(distance_scale <= 1.5f))
                            {
                                distance_scale = 1.5f;
                            }
                            else if (distance_scale < 0.95f)
                            {
                                distance_scale = 0.95f;
                            }

                            height -= 35.0f * distance_scale;
                            break;
                        }
                    }
                }
            }

            g_ground_test_radius = 0.0f;
            float current_height = self->obstacle_height;
            float ticks = g_battle->frame_ticks;

            if (height < current_height)
            {
                float lowered_height = current_height - 22.5f * ticks;
                self->obstacle_height = lowered_height;

                if (lowered_height < height)
                {
                    self->obstacle_height = height;
                }
            }
            else
            {
                float raised_height = current_height + 10.8f * ticks;
                self->obstacle_height = raised_height;

                if (!(raised_height <= height))
                {
                    self->obstacle_height = height;
                }
            }

            float current_yaw = self->obstacle_yaw;

            if (yaw < current_yaw)
            {
                float lowered_yaw = current_yaw - 0.54f * ticks;
                self->obstacle_yaw = lowered_yaw;

                if (lowered_yaw < yaw)
                {
                    self->obstacle_yaw = yaw;
                }
            }
            else
            {
                float raised_yaw = current_yaw + 0.54f * ticks;
                self->obstacle_yaw = raised_yaw;

                if (!(raised_yaw <= yaw))
                {
                    self->obstacle_yaw = yaw;
                }
            }

            func_004E6CF0(0.017453292f * self->obstacle_yaw, &turn);
            float turned_x = sight.x + (turn.z * (position.x - sight.x) - turn.w * (position.z - sight.z));
            position.x = turned_x;
            position.z = sight.z + (turn.w * (turned_x - sight.x) + turn.z * (position.z - sight.z));
            position.y += self->obstacle_height;
            self->goal_position = position;
        }
    }
}
#pragma pop
