#include "overlays/3454-00/enemies/polyhedron.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"

class BattleActor;
class BattleGeneralAttack;
struct ResidentSoundEmitter;

class BattleEnemyActor;

struct Battle34BA30Object3;
struct Battle34C0A0Object;

extern u8 D_3E1C60[];
extern u8 D_3E1CE0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle34BA30Object6
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[35];
    u8 unk213;
    u8 unk214[0x34D];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x107];
    float unk678;
    u8 unk67c[0x57C];
    Battle34BA30Object3* unkbf8[199];
    u8 unkf14[0x2];
    s8 unkf16;
    u8 unkf17[0x2079];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
};

struct Battle34BA30Object
{
    s32 unk00[1];
};

struct Battle34BA30Object2
{
    u8 unk00[0x202];
    s8 unk202;
};

struct Battle34BA30Object3
{
    u8 unk00[0x20];
    u8 unk20[8];
    u8 unk28[2];
    u16 unk2a;
};

struct Battle34BA30Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle34BA30Object5
{
    u8 unk00[0x2];
    u16 unk02;
};

/**
 * @brief Let the polyhedron blow itself up: make the explosion, then take the polyhedron out of the battle without a reward.
 * @param self Enemy that acts.
 */
void explode_polyhedron(Battle34BA30Object6* self)
{
    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        Battle34BA30Object* motion = (Battle34BA30Object*)self->unk1f0;
        motion = (Battle34BA30Object*)((s32)motion + self->unk213 * 4);
        ((Battle34BA30Object2*)*(s32*)((u8*)motion))->unk202 = 1;
        self->unk678 = 0.0f;
        self->unk570++;
        break;
    case 1:
        s32 is_due = 0;
        Battle34BA30Object3* action_data = self->unkbf8[self->unk561];
        Battle34BA30Object4* first_timing = (Battle34BA30Object4*)action_data->unk20;
        Battle34BA30Object5* second_timing = (Battle34BA30Object5*)action_data->unk28;

        if (self->unk2f90 >> 4 == 0)
        {
            if (!(self->unk678 < second_timing->unk02 - first_timing->unk02))
            {
                is_due = 1;
            }
        }
        else if (!(self->unk678 < second_timing->unk02 - first_timing->unk02))
        {
            is_due = 1;
        }

        if (is_due != 0)
        {
            void* record = (void*)~0xF;
            record = (void*)(self->unk2f90 & (s32)record);
            record = (void*)((s32)D_3E1CE0 + (s32)record);
            self->unk2fa0 = battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)record, 4, (Battle27BF90Object7*)self->unk60,
                                                       (Battle27BF90Object8*)self->unk90, self->unk50, (Battle27BF90Object9*)&self->unk2f94, 15.0f);

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            if (is_other_object(self->unk2fa0, 0) != 0)
            {
                resident_sound_play_at(g_sound, 460, self->unk58, 0, 0, 0x7F, -0xBB8);
            }

            self->unk570++;
        }

        break;
    case 2:
        if (!(self->unk678 < (float)(u32)self->unkbf8[self->unk561]->unk2a))
        {
            resident_sound_play_at(g_sound, 0x1B7, self->unk58, 0, 0, 0x7F, 0);
            self->unk2fa0 = 0;
            self->unkf16 = 1;
            try_instant_defeat((BattleActor*)self, 1, 0.0f);
            self->unk570++;
        }

        break;
    }

    self->unk678 += g_frame_ticks;
}

struct Battle34BCD0Object2
{
    u8 unk00[0x10];
};

/**
 * @brief Turn the polyhedron to its target between two moments of the motion, then finish the skill like a normal action.
 * @param self Enemy that acts.
 * TODO: My guess is that this is a charge at the target.
 */
void func_0034BCD0(BattlePolyhedronActor* self)
{
    Battle34BCD0Object2 direction;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&self->part_set) < 48.0f))
        {
            resident_sound_play_at(g_sound, 0x210, self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
        }

        break;
    case 1:
        func_004CCBE0(&self->rotation, &direction);
        turn_direction_by_yaw_pitch(&self->position, (void*)((s32)self->target + 0x60), (Battle3AE190Object*)&direction, 0.12217305f, 0.0f);
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);

        if (!(battle_get_part_frame(&self->part_set) < 82.0f))
        {
            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Play a motion. The second kind of polyhedron replaces most motions by the standing one.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 * @param blend_frames Frames to blend from the old motion.
 */
void set_polyhedron_motion(BattlePolyhedronActor* self, s32 motion, bool is_looping, s32 keeps_time, float blend_frames)
{
    s32 new_motion = motion;

    if (self->variant >> 4 != 0)
    {
        switch (new_motion)
        {
        case 2:
        case 1:
        case 3:
        case 4:
        case 5:
        case 6:
        case 10:
        case 190:
        case 196:
        case 202:
            new_motion = 0;
            break;
        }
    }

    set_actor_motion(self, new_motion, blend_frames, is_looping, keeps_time);
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattlePolyhedronActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant and the kind from the character id, then look up the joints. */
void BattlePolyhedronActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x3E:
        variant = 0;
        break;
    case 0x182:
        variant = 1;
        break;
    case 0x183:
        variant = 2;
        break;
    case 0x184:
        variant = 3;
        break;
    case 0x185:
        variant = 4;
        break;
    case 0x251:
        variant = 5;
        break;
    case 0x11:
        variant = 0x10;
        break;
    case 0xBA:
        variant = 0x11;
        break;
    case 0xBB:
        variant = 0x12;
        break;
    case 0xBC:
        variant = 0x13;
        break;
    case 0xBD:
        variant = 20;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
