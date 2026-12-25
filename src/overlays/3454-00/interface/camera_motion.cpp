#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"

struct Battle248220Object2
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    u8 unk40[0x20];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0xC0];
    s16 unk140;
    u8 unk142[0x6];
    s32 unk148;
    u8 unk14c[0x18];
    float unk164;
    float unk168;
    u8 unk16c[0x28];
    float unk194;
    float unk198;
    s32 unk19c;
    u8 unk1a0[0x70];
    Battle2485E0Object2* unk210;
    Battle2485E0Object2* unk214;
    u8 unk218[0x10];
    s32 unk228;
    float unk22c;
    float unk230;
    Battle2485E0Object2* unk234;
    s32 unk238;
};

struct Battle248220Object
{
    Battle2485E0Object2* unk00;
    u8 unk04[0x210];
};

/**
 * @brief Show a dying boss: first together with the player, then past a player's shoulder, then from the front while turning.
 * @param self Battle camera.
 */
void update_boss_dying_camera(Battle248220Object2* self)
{
    FieldVec4A direction;
    self->unk22c -= g_battle->frame_ticks;

    switch (self->unk140)
    {
    case 0:
        collect_closeup_players((Battle249180Object*)self);
        self->unk238 = self->unk148;
        self->unk230 = 1200.0f;
        self->unk22c = 280.0f;
        self->unk140++;
    case 1:
        if (self->unk22c < 0.0f)
        {
            self->unk22c = 400.0f;
            self->unk140++;
        }

        self->unk234 = self->unk210;
        turn_camera_to_goal((Battle2484F0Object*)self);
        frame_closeup_actors((Battle248AA0Object*)self, 0.0f, 1.0f);
        break;
    case 2:
        switch (self->unk228)
        {
        case 1:
            self->unk234 = self->unk210;
            break;
        case 2:
            self->unk234 = self->unk214;
            break;
        case 3:
            Battle248220Object* choice = (Battle248220Object*)resident_random_below(2);
            choice = (Battle248220Object*)((s32)choice * 4);
            choice = (Battle248220Object*)((s32)choice + (s32)self);
            choice++;
            self->unk234 = choice->unk00;
            break;
        }

        frame_two_actors((Battle2485E0Object*)self, self->unk234, (Battle2485E0Object2*)self->unk238, 0.35f, 0.56f, -0.14f, 0.7f, 0.5f);
        self->unk30 = self->unk70;
        self->unk20 = self->unk60;
        self->unk20.y -= 300.0f;
        float speed = 450.0f / self->unk22c;
        self->unk194 = speed;
        self->unk198 = speed;
        self->unk19c = 0;
        self->unk140++;
    case 3:
        if (self->unk22c < 0.0f)
        {
            self->unk22c = 1400.0f;
            self->unk140++;
            return;
        }
    default:
        break;
    case 4:
        func_004CCBE0((void*)(self->unk238 + 0x90), &direction);
        float facing = 180.0f * atan2f(direction.z, direction.x) / 3.1415927f;
        facing += 90.0f;
        float yaw = facing - 5.0f;
        self->unk164 = yaw;
        self->unk168 = 20.0f + yaw;
        place_camera_around_actor((Battle2488C0Object*)self, (BattleActor*)self->unk238, 1);
        self->unk30 = self->unk70;
        self->unk20 = self->unk60;
        self->unk140++;
        break;
    case 5:
        turn_camera_to_goal((Battle2484F0Object*)self);
        place_camera_around_actor((Battle2488C0Object*)self, (BattleActor*)self->unk238, 0);
        break;
    }
}

struct Battle2484F0Object
{
    u8 unk00[0x164];
    float unk164;
    float unk168;
    float unk16c;
};

/**
 * @brief Turn the camera's yaw towards its goal, slowly at first when the goal is far away.
 * @param self Battle camera.
 */
void turn_camera_to_goal(Battle2484F0Object* self)
{
    float goal = self->unk168;
    float difference = self->unk164 - goal;
    float distance = ee_abs(difference);

    if (!(distance <= 25.0f))
    {
        self->unk16c += g_battle->frame_step;

        if (self->unk16c < 50.0f)
        {
            distance *= 0.25f;
        }
    }
    else
    {
        self->unk16c = 0.0f;
    }

    float step = 0.1f * distance;

    if (!(step <= 2.25f))
    {
        step = 2.25f;
    }

    float scaled_step = step * g_battle->frame_step;

    if (!(difference <= 0.0f))
    {
        float lowered_yaw = self->unk164 - scaled_step;
        self->unk164 = lowered_yaw;

        if (lowered_yaw < goal)
        {
            self->unk164 = goal;
        }
    }
    else
    {
        float raised_yaw = self->unk164 + scaled_step;
        self->unk164 = raised_yaw;

        if (!(raised_yaw <= goal))
        {
            self->unk164 = goal;
        }
    }
}

struct Battle2485E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    inline const FieldVec4A& get_unk60() const
    {
    return unk60;
    }
};

struct Battle2485E0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xBC];
    float unk15c;
};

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
void frame_two_actors(Battle2485E0Object* self, Battle2485E0Object2* near, Battle2485E0Object2* far, float width, float near_side, float far_side,
                      float near_height, float far_height)
{
    // TODO: Keeps the distance on the stack; the original probably passed its address somewhere.
    volatile float far_distance;
    FieldVec4A delta;
    delta.x = far->unk60.x - near->unk60.x;
    delta.y = far->unk60.y - near->unk60.y;
    delta.z = far->unk60.z - near->unk60.z;
    delta.w = far->unk60.w;
    float length = vector_length(&delta);
    scale_vector(delta, 1.0f / length);
    float near_distance = 2.0f * (self->unk15c * (float)near->unk520) / (512.0f * width);
    float near_offset = 256.0f * near_side * near_distance / self->unk15c;
    float slope = 256.0f * far_side / self->unk15c;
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
    self->unk60 = near->get_unk60();
    self->unk60.x += delta.z * side + delta.x * depth;
    self->unk60.z += -delta.x * side + delta.z * depth;
    self->unk70 = near->get_unk60();
    self->unk70.x += delta.z * target_side + delta.x * target_depth;
    self->unk70.z += -delta.x * target_side + delta.z * target_depth;
    float target_y = far->get_unk60().y - far_height * far->unk698;
    self->unk70.y = target_y;
    float top = near->get_unk60().y - near_height * near->unk698;
    self->unk60.y = top - near_distance * ((target_y - top) / (far_distance - near_distance));
    clear_vector((LibVector4*)&self->unk80);
    self->unk80.w = 1.0f;
    clear_vector((LibVector4*)&self->unk90);
    self->unk90.w = 1.0f;
}

struct Battle2488C0Object
{
    u8 unk00[0x40];
    Battle2488C0Object3* unk40;
    u8 unk44[0x1C];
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
    u8 unkb0[0xAC];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x38];
    s32 unk1a0;
};

struct Battle2488C0Object3
{
    u8 unk00[0x278];
    float unk278;
};

/**
 * @brief Place the camera's goal around an actor at the current yaw, far enough away to fit the actor's height.
 * @param self Battle camera.
 * @param actor Actor to look at.
 * @param preset Entry of the pitch and distance tables.
 */
void place_camera_around_actor(Battle2488C0Object* self, BattleActor* actor, s32 preset)
{
    FieldVec4A center;
    FieldVec4A yaw;
    FieldVec4A slope;
    float height = actor->height;
    self->unk1a0 = 0x3F99999A;
    float added_distance = D_3DC8A8[preset];
    float pitch = D_3DC8B8[preset];
    self->unk90 = 0.0f;
    self->unk94 = 0.55f * -height;
    self->unk98 = 0.0f;
    self->unk9c = 1.0f;
    self->unk70 = actor->position;
    self->unka0 = actor->position;
    self->unka0.y -= 0.74f * height;
    center = self->unk70;
    center.x += self->unk90;
    center.y += self->unk94;
    center.z += self->unk98;
    float fit_distance = self->unk40->unk278 * (self->unk15c * ((height + 0.38f * height) / 416.0f));
    func_004CC2D0(0.017453292f * (self->unk164 - 90.0f), &yaw);
    func_004CC2D0(0.017453292f * pitch, &slope);
    float distance = fit_distance + added_distance;
    self->unk60 = center.x + yaw.z * (distance * slope.z);
    self->unk64 = center.y - slope.w * distance;
    self->unk68 = center.z + yaw.w * (distance * slope.z);
}

struct Battle248AA0Object
{
    u8 unk00[0x40];
    Battle248AA0Object5* unk40;
    u8 unk44[0x8];
    float unk4c;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4B unk70;
    u8 unk80[0x10];
    FieldVec4B unk90;
    FieldVec4A unka0;
    u8 unkb0[0x98];
    Battle248AA0Object2* unk148;
    u8 unk14c[0x10];
    float unk15c;
    u8 unk160[0x4];
    float unk164;
    u8 unk168[0x1C];
    float unk184;
    float unk188;
    float unk18c;
    u8 unk190[0x10];
    float unk1a0;
    u8 unk1a4[0x28];
    float unk1cc;
    float unk1d0;
    u8 unk1d4[0x36];
    u8 unk20a;
    u8 unk20b[0x29];
    Battle248AA0Object2* unk234;
    Battle248AA0Object2* unk238;
};

struct Battle248AA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle248AA0Object5
{
    u8 unk00[0x278];
    float unk278;
};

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
    func_004CC2D0(0.017453292f * (yaw - 90.0f), &direction);
    func_004CC2D0(0.017453292f * pitch, &slope);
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
void frame_closeup_actors(Battle248AA0Object* self, float tilt_offset, float margin)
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
    Battle248AA0Object2* near = self->unk234;
    near_position.set(near->unk60);
    Battle248AA0Object2* far = self->unk238;
    far_position.set(far->unk60);
    delta.set(near_position);
    delta -= far_position;
    center = near_position - delta * 0.5f;
    min_side = 3.4028235e38f;
    max_side = -3.4028235e38f;
    min_y = 3.4028235e38f;
    max_y = -3.4028235e38f;
    yaw = func_00142148(far_position.z - near_position.z, far_position.x - near_position.x);
    func_004CC2D0(-yaw, &turn);

    for (s32 i = 0; i < 2; i++)
    {
        float bottom;
        float radius;

        if (i == 0)
        {
            point = *(FieldVec4A*)&near_position;
            radius = near->unk520;
            bottom = point.y - near->unk698;
        }
        else
        {
            point = far->unk60;
            radius = far->unk520;
            bottom = point.y - far->unk698;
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
    func_004CC2D0(yaw, &turn);
    float middle = min_side + 0.5f * width;
    // TODO: going through a reference for this one coordinate looks odd, but it keeps the stores in order.
    float& center_z = center.z;
    float moved_x = center.x + middle * turn.z;
    float moved_z = center_z + middle * turn.w;
    center.x = moved_x;
    center.y = max_y;
    center_z = moved_z;
    center.w = 1.0f;
    distance = self->unk15c * (width * (1.0f + 0.45f * margin) / 512.0f);
    float size = 1.5f * height;
    float depth = self->unk40->unk278 * (self->unk15c * ((size + 0.32f * size) / 416.0f));
    distance = distance > depth ? distance : depth;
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

        self->unk1a0 = 1.2f;
    }

    tilt += tilt_offset;

    if ((self->unk20a == 0 && !(distance * (1.0f / self->unk1a0) - self->unk1cc <= 10.0f)) || !(self->unk1d0 - self->unk1a0 <= 0.02f))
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
}

struct Battle249180Object
{
    u8 unk00[0x210];
    BattleData_18_118* unk210[6];
    BattleCharacterManager* unk228;
};

/**
 * @brief Collect the players a boss defeat shot can show, starting with the one that ended the battle.
 * @param self Battle camera.
 */
void collect_closeup_players(Battle249180Object* self)
{
    BattleData_18_118* actor;
    BattleCharacterManager* characters;
    self->unk228 = 0;
    BattleData_18_118* result_actor = g_battle->app->result_actor;

    if (result_actor != 0)
    {
        if ((battle_get_side((BattleActor*)result_actor, 0) & 0xFF) == 1)
        {
            actor = result_actor->unkb88;

            if (actor != 0)
            {
                BattleCharacterManager* first_index = self->unk228;
                self->unk228 = (BattleCharacterManager*)((s32)first_index + 1);
                self->unk210[(s32)first_index] = actor;
            }
        }
        else
        {
            characters = self->unk228;
            self->unk228 = (BattleCharacterManager*)((s32)characters + 1);
            self->unk210[(s32)characters] = result_actor;
        }
    }

    characters = g_battle->app->characters;
    s32 actor_count = characters->party_count + characters->enemy_count;

    for (s32 i = 0; i < actor_count; i++)
    {
        actor = (BattleData_18_118*)*(s32*)((u8*)characters + i * 4 + 120);

        if (actor != 0 && result_actor != actor && !(battle_get_side((BattleActor*)actor, 0) & 0xFF))
        {
            BattleCharacterManager* index = self->unk228;
            self->unk228 = (BattleCharacterManager*)((s32)index + 1);
            self->unk210[(s32)index] = actor;
        }
    }
}

struct Battle2492C0Object6
{
    u8 unk00[0x140];
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    u8 unk148[0x28];
    s32 unk170;
    s32 unk174;
    u8 unk178[0x4];
    s32 unk17c;
    float unk180;
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    float unk194;
    float unk198;
    float unk19c;
    float unk1a0;
    u8 unk1a4[0x4];
    s32 unk1a8;
    s32 unk1ac;
    u8 unk1b0[0x8];
    s32 unk1b8;
    s32 unk1bc;
    u8 unk1c0[0x45];
    u8 unk205;
    u8 unk206[0x4];
    s8 unk20a;
};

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

extern Battle2492C0Object3 D_3DC6A0[];

struct Battle2492C0Object4
{
    float unk00;
    u8 unk04[0x18];
};

extern Battle2492C0Object4 D_3DC6A4[];

struct Battle2492C0Object5
{
    float unk00;
    u8 unk04[0x18];
};

extern Battle2492C0Object5 D_3DC6A8[];

/**
 * @brief Switch the battle camera to another mode and load the mode's delays and speeds.
 * Versus battles, the player's camera setting and an escape can change or block the request.
 * @param self Battle camera.
 */
void set_camera_mode(Battle2492C0Object6* self, s32 value, s32 value2)
{
    s32 state2 = value;
    BattleState* manager = g_battle;
    s32 value1 = manager->status->phase;

    if (manager->unk2c_bits.is_versus != 0 && value1 >= 4 && value1 <= 4)
    {
        state2 = 2;
    }
    else if ((manager->settings->unk24 & 3) == 1 && (state2 == 0xD || (u32)(state2 - 3) <= 2 || state2 == 6))
    {
        if ((u32)(state2 - 4) <= 1 || state2 == 6)
        {
            state2 = 0xC;
        }
        else
        {
            state2 = 0;
        }
    }

    if (manager->status->unk07_bits.is_escaping == 0 || value1 > 4 || state2 == 0xB)
    {
        if (self->unk205 != state2 || value2 != 0)
        {
            if (state2 != 0x12)
            {
                self->unk140 = 0;
                Battle2492C0Object2* target = (Battle2492C0Object2*)((s32)D_3DC690 + state2 * 0x1C);
                self->unk184 = target->unk00;
                self->unk142 = 0;
                self->unk188 = target->unk04;
                self->unk144 = 0;
                self->unk18c = target->unk08;
                self->unk146 = 0;
                self->unk190 = target->unk0c;
                self->unk194 = D_3DC6A0[state2].unk00;
                self->unk198 = D_3DC6A4[state2].unk00;
                self->unk19c = D_3DC6A8[state2].unk00;
                self->unk1a8 = 0;
                self->unk1ac = 0;
                self->unk1b8 = 0;
                self->unk1bc = 0;

                if (state2 != 0x10)
                {
                    self->unk1a0 = 1.0f;
                }

                self->unk170 = 0;
                self->unk174 = 0;
                self->unk17c = 0;
                self->unk180 = 4000.0f;
                self->unk20a = 1;
            }

            self->unk205 = state2;
        }
    }
}

struct Battle249480Object2
{
    FieldVec4A unk00;
};

struct Battle249480Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Shake the battle camera, unless a longer shake is running.
 * @param self Battle camera.
 */
void start_battle_camera_shake(BattleCamera* self, Battle249480Object2* object, Battle249480Object3* object2, float amount, float amount2)
{
    float scale = amount2;

    if (!(self->shake_time_left < amount))
    {
        if (amount <= 0.0f)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:

        if (amount <= 0.0f)
        {
            clear_vector((LibVector4*)&self->shake_amplitude);
            self->shake_time_left = 0.0f;
            self->shake_duration = 0.0f;
            return;
        }

        self->shake_amplitude = object->unk00;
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

        if (object2 != 0 && object2->unk00.w != 999.9f)
        {
            self->shake_origin = object2->unk00;
            return;
        }

        *(s32*)((u8*)self + 0xEC) = 0x4479F99A;
    }
}

class Battle249560Object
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

/**
 * @brief Shake the battle camera from the place of a node.
 * @param self Battle camera.
 */
void start_battle_camera_shake_at(void* self, void* object, Battle249560Object* object2, float amount, float amount2)
{
    FieldVec4A vector;

    if (object2 != 0)
    {
        if (object2->unk61 == 0)
        {
            object2->func_slot60();
        }

        vector.x = object2->unk9c;
        vector.y = object2->unkac;
        vector.z = object2->unkbc;
        vector.w = 1.0f;
    }
    else
    {
        vector.w = 999.9f;
    }

    start_battle_camera_shake((BattleCamera*)self, (Battle249480Object2*)object, (Battle249480Object3*)&vector, amount, amount2);
}

struct Battle249620Object
{
    u8 unk00[0x148];
    s32 unk148;
};

/**
 * @brief Let the camera follow an actor.
 * @param self Battle camera.
 * @param actor Actor to follow; null keeps the current one.
 */
void set_camera_actor(Battle249620Object* self, s32 actor)
{
    if (actor != 0)
    {
        self->unk148 = actor;
    }
}

struct Battle249640Object
{
    u8 unk00[0x148];
    BattleActor* unk148;
};

/**
 * @brief Let the camera follow an actor if it is the controlled one, or a standing one during an escape.
 * @param self Battle camera.
 */
void follow_actor_with_camera(Battle249640Object* self, BattleActor* object)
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
        self->unk148 = object;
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

struct Battle2497F0Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Give the action camera a place to keep on the screen.
 * @param self Battle camera.
 * @param position Center of the place; null keeps the current one.
 * @param shape 1 for an upright cylinder, otherwise a sphere.
 * @param radius Radius of the place.
 * @param height Height of the cylinder.
 */
void set_camera_focus(BattleCamera* self, Battle2497F0Object2* position, s8 shape, float radius, float height)
{
    if (position != 0)
    {
        self->focus_position = position->unk00;
        self->focus_shape = shape;
        self->focus_radius = radius;
        self->focus_height = height;
    }
}

struct Battle249820Object2
{
    u8 unk00[0x1DC];
    float unk1dc;
    float unk1e0;
    float unk1e4;
    float unk1e8;
    float unk1ec;
    float unk1f0;
};

/**
 * @brief Measure the area the standing actors cover: its center, width, depth, top and bottom.
 * @param self Battle camera.
 * @param side 0 for all actors, 1 for the players or 2 for the enemies.
 * @param yaw Degrees to turn the positions by before measuring.
 * @param pivot_x X of the point to turn around.
 * @param pivot_z Z of the point to turn around.
 */
void measure_fighter_bounds(Battle249820Object2* self, s32 side, float yaw, float pivot_x, float pivot_z)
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
    bool has_actor;
    bool is_unturned;
    s32 i;
    s32 actor_side;
    BattleCharacterManager* characters;
    BattleActor* actor;
    FieldVec4A turn;
    max_x = -3.4028235e38f;
    min_x = 3.4028235e38f;
    is_unturned = 0;
    max_z = -3.4028235e38f;
    max_y = -3.4028235e38f;
    min_z = 3.4028235e38f;
    characters = g_battle->app->characters;
    min_y = 3.4028235e38f;

    if (yaw == 0.0f)
    {
        is_unturned = 1;
    }

    if (!is_unturned)
    {
        func_004CC2D0(0.017453292f * yaw, &turn);
    }

    has_actor = 0;

    for (i = 0; i < 0xB; i++)
    {
        actor = (BattleActor*)*(s32*)((u8*)characters + i * 4 + 120);

        if (actor != 0 && ((actor_side = battle_get_side(actor, 0) & 0xFF, side == 0) || actor_side + 1 == side) &&
            (!battle_actor_is_down(actor) || (actor_side != 1 && g_battle->unk2c_bits.is_versus == 0)))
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
    self->unk1e4 = width;
    depth = max_z - min_z;
    self->unk1dc = min_x + 0.5f * width;
    self->unk1e8 = depth;
    self->unk1e0 = min_z + 0.5f * depth;
    self->unk1ec = min_y;
    self->unk1f0 = max_y;
}

struct Battle249AD0Object
{
    u8 unk00[0x48];
    float unk48;
    float unk4c;
    u8 unk50[0x13C];
    float unk18c[5];
    float unk1a0;
    float unk1a4;
    float unk1a8;
    float unk1ac;
    float unk1b0;
    float unk1b4;
    float unk1b8;
    float unk1bc;
    u8 unk1c0[0x45];
    u8 unk205;
};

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
void move_camera_scale_and_roll(Battle249AD0Object* self)
{
    float ticks;
    float max_speed;
    float speed;
    float goal;
    float current;
    float acceleration;
    u8 mode = self->unk205;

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
            goal = self->unk1a0;
            current = self->unk4c;
            speed = self->unk1a4;
            max_speed = self->unk1a8;
            acceleration = self->unk1ac;
        }
        else
        {
            goal = self->unk1b0;
            current = self->unk48;
            speed = self->unk1b4;
            max_speed = self->unk1b8;
            acceleration = self->unk1bc;
        }

        if (!(max_speed <= 0.0f))
        {
            if (acceleration <= 0.0f)
            {
                speed = max_speed * ticks;
            }
            else
            {
                speed += acceleration;
                float limit = max_speed * ticks;

                if (!(speed <= limit))
                {
                    speed = limit;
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
            float ratio = 1.0f / self->unk18c[pass] * ticks;

            if (ratio < 1.0f)
            {
                step *= ratio;
            }

            float distance = ee_abs(step);

            if (!(max_speed <= 0.0f))
            {
                if (!(distance <= max_speed))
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

            current = current + step;
        }

        if (pass == 0)
        {
            self->unk4c = current;
            self->unk1a4 = speed;
        }
        else
        {
            self->unk48 = current;
            self->unk1b4 = speed;
        }

        pass++;
    }
}

struct Battle249C70Object3
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    FieldVec4A unk30;
    u8 unk40[0x20];
    FieldVec4A unk60;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    u8 unka0[0xE4];
    float unk184[4];
    float unk194;
    float unk198;
    float unk19c;
    u8 unk1a0[0x65];
    u8 unk205;
};

/**
 * @brief Move the camera's position and target towards their goals, limited by the current speed.
 * @param self Battle camera.
 */
void move_camera_to_goal(Battle249C70Object3* self)
{
    float limits[2];
    FieldVec4A delta;
    FieldVec4A goal;
    FieldVec4A step;
    float ticks;

    if (self->unk205 == 0xE || self->unk205 == 0xF)
    {
        ticks = g_battle->frame_ticks;
    }
    else
    {
        ticks = g_battle->frame_step;
    }

    if (!(self->unk198 <= 0.0f))
    {
        if (self->unk19c <= 0.0f)
        {
            self->unk194 = self->unk198 * ticks;
        }
        else
        {
            self->unk194 += self->unk19c * ticks;

            if (!(self->unk194 <= self->unk198 * ticks))
            {
                self->unk194 = self->unk198 * ticks;
            }
        }

        delta = self->unk60;
        delta.x += self->unk80.x;
        delta.y += self->unk80.y;
        delta.z += self->unk80.z;
        delta.x -= self->unk20.x;
        delta.y -= self->unk20.y;
        delta.z -= self->unk20.z;
        float first = vector_length(&delta);
        delta = self->unk70;
        delta.x += self->unk90.x;
        delta.y += self->unk90.y;
        delta.z += self->unk90.z;
        delta.x -= self->unk30.x;
        delta.y -= self->unk30.y;
        delta.z -= self->unk30.z;
        float second = vector_length(&delta);
        float scale = ee_rsqrt(1.0f, first * first + second * second);
        limits[0] = self->unk194 * (first * scale);
        limits[1] = self->unk194 * (second * scale);

        if (limits[0] < 0.005f && limits[1] < 0.005f)
        {
            self->unk194 = 0.0f;
        }
    }

    for (s32 i = 0; i < 2; i++)
    {
        FieldVec4A* position;

        if (i == 0)
        {
            position = &self->unk20;
            goal = self->unk60;
            goal.x += self->unk80.x;
            goal.y += self->unk80.y;
            goal.z += self->unk80.z;
        }
        else
        {
            position = &self->unk30;
            goal = self->unk70;
            goal.x += self->unk90.x;
            goal.y += self->unk90.y;
            goal.z += self->unk90.z;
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
            float ratio = 1.0f / self->unk184[i] * ticks;

            if (ratio < 1.0f)
            {
                step.x *= ratio;
                step.y *= ratio;
                step.z *= ratio;
            }

            if (!(self->unk198 <= 0.0f))
            {
                step.w = 1.0f;
                float length = vector_length(&step);
                float limit = limits[i];

                if (!(ee_abs(length) <= limit))
                {
                    func_004CF5E0(&step);
                    step.x *= limit;
                    step.y *= limit;
                    step.z *= limit;
                }
            }

            position->x += step.x;
            position->y += step.y;
            position->z += step.z;
        }
    }
}

struct Battle24A140Object
{
    u8 unk00[0x4C];
    float unk4c;
    u8 unk50[0x10];
    FieldVec4A unk60;
    u8 unk70[0x30];
    FieldVec4A unka0;
    float unkb0;
    float unkb4;
    u8 unkb8[0x48];
    u8 unk100[1];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move the camera's goal around or over parts of the stage that block the view of the followed actor.
 * @param self Battle camera.
 */
void avoid_camera_obstacles(Battle24A140Object* self)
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
            lib_transform_vector(self->unk100, &self->unk60, &position);
            height = 0.0f;
            yaw = 0.0f;
            sight = self->unka0;
            g_shape_test_mask = 0xC0;
            g_second_shape_test_mask = 0xFF;
            probe = position;
            g_ground_test_radius = 10.0f;

            if (collision_hits_segment(ground, &probe, &sight) != 0)
            {
                s32 step;
                s32 flags = *((u8*)*(s32*)0x50CB34 + 8);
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
                                func_004CC2D0(0.017453292f * yaw, &turn);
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
                            float distance_scale = self->unk4c;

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
            float current_height = self->unkb0;
            float ticks = g_battle->frame_ticks;

            if (height < current_height)
            {
                float lowered_height = current_height - 22.5f * ticks;
                self->unkb0 = lowered_height;

                if (lowered_height < height)
                {
                    self->unkb0 = height;
                }
            }
            else
            {
                float raised_height = current_height + 10.8f * ticks;
                self->unkb0 = raised_height;

                if (!(raised_height <= height))
                {
                    self->unkb0 = height;
                }
            }

            float current_yaw = self->unkb4;

            if (yaw < current_yaw)
            {
                float lowered_yaw = current_yaw - 0.54f * ticks;
                self->unkb4 = lowered_yaw;

                if (lowered_yaw < yaw)
                {
                    self->unkb4 = yaw;
                }
            }
            else
            {
                float raised_yaw = current_yaw + 0.54f * ticks;
                self->unkb4 = raised_yaw;

                if (!(raised_yaw <= yaw))
                {
                    self->unkb4 = yaw;
                }
            }

            func_004CC2D0(0.017453292f * self->unkb4, &turn);
            float turned_x = sight.x + (turn.z * (position.x - sight.x) - turn.w * (position.z - sight.z));
            position.x = turned_x;
            position.z = sight.z + (turn.w * (turned_x - sight.x) + turn.z * (position.z - sight.z));
            position.y += self->unkb0;
            self->unk60 = position;
        }
    }
}
#pragma pop
