#include "overlays/3253-00/enemies/porcupine.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/status_effect.h"

class BattleActor;
class BattleEffect;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;

struct Battle34EFA0Object2;
struct Battle34EFA0Object3;

extern u8 D_3E5530[];
extern const char D_3E7A68[];
extern u8 D_3E5540[];
extern u8 D_3E5580[];

struct Battle34EB00Object6 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
};

class Battle34EB00Object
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
    u8 unk62[0x2E];
    u8 unk90[1];
};

struct Battle34EB00Object2
{
    u8 unk00[0xC];
    float unk0c;
    u8 unk10[1];
};

class Battle34EB00Object4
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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70(void* value0);

    u8 unk04[0xCC];
    u8 unkd0[32];
    FieldVec4A unkf0;
    u8 unk100[0xD6];
    s8 unk1e2;
    u8 unk1e3[0xBD];
    s32 unk2a4;
    float unk2a8;
    u8 unk2ac[0xD];
    s8 unk2b9;
};

struct Battle34EB00Object5
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle34EB00Object7
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Shoot one needle upward from a random place on the porcupine's back.
 * @param self Enemy that acts.
 * @param unused Unused.
 */
void shoot_porcupine_needle(Battle34EB00Object6* self, s32 unused)
{
    FieldVec4A start;
    FieldVec4A rotation;
    FieldVec4A direction;
    Battle34EB00Object7 tail_settings;

    if (g_battle->status->phase <= 4)
    {
        Battle34EB00Object* node = (Battle34EB00Object*)self->control_joint3;

        if (node == 0)
        {
            func_115C20(409, D_3E7A68, 0x18A89, 0, 0, 0, 0);
        }

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        Battle34EB00Object2* rows = (Battle34EB00Object2*)node->unk90;
        start.y = 0.0f;
        start.w = 0.0f;
        start.x = 30.0f * battle_random_fraction() - 15.0f;
        start.z = 60.0f * battle_random_fraction() - 30.0f;
        vu0_dot_matrix_rows(rows, &start, &start);
        const FieldVec4A* row0 = (const FieldVec4A*)rows;
        const FieldVec4A* row1 = row0 + 1;
        const FieldVec4A* row2 = row0 + 2;
        start.x += row0->w;
        start.y += row1->w;
        start.z += row2->w;
        clear_vector((LibVector4*)&rotation);
        rotation.w = 1.0f;
        Battle34EB00Object4* flight = (Battle34EB00Object4*)battle_enemy_create_flight_model((Battle27B870Object5*)self, (Battle27B870Object6*)D_3E5580, 150.0f,
                                                                                             (Battle27B870Object7*)&start, (Battle27B870Object8*)&rotation,
                                                                                             (Battle27B870Object9*)D_3E5530, 0);

        if (flight != 0)
        {
            direction.x = 0.0f;
            direction.y = -1.0f;
            direction.z = 0.0f;
            direction.w = 0.0f;
            vu0_dot_matrix_rows(rows, &direction, &direction);
            func_004EA000(&direction);
            flight->unkf0 = direction;
            flight->unk1e2 = 0;
            flight->unk2a4 = 0x3DCCCCCD;
            flight->unk2a8 = 30.0f;
            flight->unk2b9 = 1;
            set_hit_flash((Battle3B4160Object*)flight->unkd0, 0, 0);
            s32 kind = self->unk2f94;
            s32 color_offset = kind * 0xC;
            Battle34EB00Object5* tail_color = (Battle34EB00Object5*)((s32)D_3E5540 + color_offset);
            float red = tail_color->unk00;
            tail_settings.unk10 = red;
            tail_settings.unk00 = red;
            float green = tail_color->unk04;
            tail_settings.unk14 = green;
            tail_settings.unk04 = green;
            float blue = tail_color->unk08;
            tail_settings.unk0c = 96.0f;
            tail_settings.unk18 = blue;
            tail_settings.unk20 = 3.0f;
            tail_settings.unk08 = blue;
            tail_settings.unk24 = 2.0f;
            tail_settings.unk28 = 2;
            tail_settings.unk1c = 0;
            tail_settings.unk2c = 1;
            tail_settings.unk30 = 1;
            flight->func_slot70(&tail_settings);
        }
    }
}

/** @brief Run skill 2: loop the motion 9 to 18 times. Only the kind that shoots needles does this. */
void BattlePorcupineActor::update_skill_2()
{
    if (g_battle->status->phase > 4 || is_needle_kind == 0)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        loop_motion_section(this, battle_random() % 10 + 9, 1, 1, 0);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle34EFA0Object2
{
    u8 unk00[0x90];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle34EFA0Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Run skill 1: roll at the target for a random number of loops, with dust and a rolling sound. Only the kind that shoots needles does this.
 */
void BattlePorcupineActor::update_skill_1()
{
    float marker;
    FieldVec4A own_position;
    FieldVec4A direction;
    FieldVec4A step;

    if (g_battle->status->phase > 4 || is_needle_kind == 0)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        loop_motion_section(this, (battle_random() & 3) + 3, 1, 1, 0);
        action_timer = 0.0f;
        action_step++;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 2.0f))
        {
            s32 sound = roll_sound;

            if (sound >= 0)
            {
                func_001114E0(D_1B6624, sound, 10);
                roll_sound = -1;
            }

            action_step++;
        }
        else if (!(marker < 1.0f))
        {
            Battle34EFA0Object2* own_node = (Battle34EFA0Object2*)sound_emitter;
            own_position.x = own_node->unk9c;
            own_position.y = own_node->unkac;
            own_position.z = own_node->unkbc;
            own_position.w = 1.0f;
            Battle34EFA0Object3* target_node = (Battle34EFA0Object3*)this->target->sound_emitter;
            direction.x = target_node->unk9c;
            direction.y = target_node->unkac;
            direction.z = target_node->unkbc;
            direction.w = 1.0f;
            subtract_xyz(&direction, &direction, &own_position);
            func_004EA000(&direction);
            direction.y = 0.0f;
            battle_actor_turn_to(this, &direction, 0.5f);
            step.x = 0.0f;
            step.y = 0.0f;
            step.z = 17.0f;
            step.w = 0.0f;
            vu0_dot_matrix_rows(((Battle34EFA0Object2*)sound_emitter)->unk90, &step, (u8*)&velocity);
            action_timer += g_frame_ticks;

            if (!(action_timer < 8.0f))
            {
                func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&position, 0, 40.0f);
                action_timer = 0.0f;
            }

            if (roll_sound < 0)
            {
                roll_sound = play_emitter_sound(sound_emitter, 0x19, 40, -0x1770);
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle34F290Object2
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x30];
    FieldVec4A unk90;
    float unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x144];
    u8 unk1f0[0x37A];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x8E];
    s32 unk600[386];
    s32 unkc10;
    u8 unkc14[0x2390];
    s32 unk2f94;
    s32 unk2f98;
    float unk2f9c;
    u8 unk2fa0[0x10];
    s32 unk2fb0;
};

struct Battle34F290Object
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/**
 * @brief Run a normal attack. For attack 6 one kind rolls around and bounces off what it hits, the other shoots needles while the hit window is open.
 */
void BattlePorcupineActor::update_attack()
{
    Battle34F290Object2* self = (Battle34F290Object2*)this;
    float marker;
    FieldVec4A rotation;
    FieldVec4A new_angles;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A angles_copy;
    FieldVec4A old_angles;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    if (self->unk2f94 == 0)
    {
        if (self->unk561 == 6)
        {
            switch (self->unk570)
            {
            case 0:
                loop_motion_section((BattleActor*)self, battle_random() % 3 + 3, 1, 1, 0);
                self->unk2f98 = 0;
                self->unk570++;
                ((LibVector4*)&angles)->func_004CDA40((LibVector4*)&self->unk90);
                self->unk2f9c = angles.y;
                break;
            case 1:
                s32 is_section_end = get_motion_marker((BattlePartSet*)self->unk1f0, &marker) & 0xFF;

                if (!(marker < 2.0f))
                {
                    self->unk570++;
                }
                else if (!(marker < 1.0f))
                {
                    s32 has_turned = 0;

                    if (self->unk2f98 == 0)
                    {
                        for (s32 i = 0; i < 0xB; i++)
                        {
                            if (self->unk600[i] != 0)
                            {
                                has_turned = 1;
                                self->unk2f9c *= -1.0f;
                                self->unk2f98 = 1;
                                break;
                            }
                        }
                    }

                    if (is_section_end != 0)
                    {
                        if (battle_random() % 6 == 0)
                        {
                            float new_yaw = battle_random_below(6.2831855f) - 3.1415927f;
                            self->unk2f9c = new_yaw;
                            has_turned = 1;
                        }

                        for (s32 j = 0; j < 0xB; j++)
                        {
                            self->unk600[j] = 0;
                        }

                        self->unk2f98 = 0;
                    }

                    if (has_turned != 0)
                    {
                        ((LibVector4*)&old_angles)->func_004CDA40((LibVector4*)&self->unk90);
                        new_angles = old_angles;
                        angles_copy = old_angles;
                        new_angles.y = self->unk2f9c;
                        lib_quaternion_from_euler((FieldVec4B*)&rotation, (float*)&new_angles);
                        self->unk90 = rotation;
                    }

                    func_004E6CF0(self->unk2f9c, &direction);
                    direction.z *= 4.0f;
                    float step_x = direction.w * 4.0f;
                    self->unka0 = direction.w = step_x;
                    self->unka8 = direction.z;
                }

                break;
            }
        }
    }
    else if (self->unk561 == 6)
    {
        switch (self->unk570)
        {
        case 0:
            Battle34F290Object* timing = (Battle34F290Object*)(self->unkc10 + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk04))
            {
                s32 sound = self->unk2fb0;

                if (sound >= 0)
                {
                    resident_sound_stop(g_sound, sound, 10);
                    self->unk2fb0 = -1;
                }

                self->unk570++;
            }
            else if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
            {
                if (self->unk2fb0 < 0)
                {
                    self->unk2fb0 = resident_sound_play_at(g_sound, 0x1D5, self->unk58, 0, 0, 0x7F, 0x1000);
                }

                shoot_porcupine_needle((Battle34EB00Object6*)self, 6);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/**
 * @brief Handle a state change: let the effect of the old action fade and stop the sound.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattlePorcupineActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    s32 roll_sound = this->roll_sound;

    if (roll_sound >= 0)
    {
        resident_sound_stop(g_sound, roll_sound, 10);
        this->roll_sound = -1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the kind and the variant from the character id, then look up the joints. */
void BattlePorcupineActor::on_model_created()
{
    switch (record->character_id)
    {
    case 30:
        is_needle_kind = 1;
        variant = 0;
        break;
    case 0xEE:
        is_needle_kind = 1;
        variant = 1;
        break;
    case 0xEF:
        is_needle_kind = 1;
        variant = 2;
        break;
    case 240:
        is_needle_kind = 1;
        variant = 3;
        break;
    case 0xF1:
        is_needle_kind = 1;
        variant = 4;
        break;
    case 0x61:
        is_needle_kind = 0;
        variant = 0;
        break;
    case 0xF2:
        is_needle_kind = 0;
        variant = 1;
        break;
    case 0xF3:
        is_needle_kind = 0;
        variant = 2;
        break;
    case 0xF4:
        is_needle_kind = 0;
        variant = 3;
        break;
    case 0xF5:
        is_needle_kind = 0;
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
