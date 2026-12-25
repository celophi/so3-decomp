#include "overlays/3454-00/enemies/will_o_wisp.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/effect_owner.h"

struct Battle326250Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0xDC];
    s32 unk600[1];
};

struct Battle326250Object
{
    u8 unk00[0x18];
    BattleData_18* unk18;

    BattleData_18* get_unk18() const
    {
    return unk18;
    }
};

struct Battle326250Object2
{
    u8 unk00[0x78];
    Battle326250Object3* unk78[1];
};

struct Battle326250Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle326250Object4* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle326250Object4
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

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent around the body once.
 * @param self Enemy.
 * @param reach Reach beyond the radius of the enemy.
 * @param attack_kind Kind of the attack.
 * @param action Action the hit belongs to.
 */
// TODO: the float comes before the last parameter; whether it is second is a guess.
void hit_actors_near_will_o_wisp(Battle326250Object5* self, float reach, s32 attack_kind, s32 action)
{
    FieldVec4A position;
    FieldVec4A offset;
    FieldVec4A joint_position;
    FieldVec4A offset2;
    float radius = reach + self->unk520;
    position = self->unk60;
    Battle326250Object2* characters = (Battle326250Object2*)((Battle326250Object*)g_battle)->get_unk18()->characters;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle326250Object3* member = characters->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0)
        {
            bool fresh = true;

            if (self->unk600[i] != 0)
            {
                break;
            }

            {
                if (fresh && !battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member))
                {
                    offset = member->unk60;
                    subtract_xyz(&offset, &offset, &position);

                    float gap = vector_length(&offset);
                    gap -= radius + member->unk520;

                    if (gap < 0.0f)
                    {
                        func_004CF5E0(&offset);
                        float radius2 = member->unk520;
                        offset.x *= radius2;
                        offset.y *= radius2;
                        offset.z *= radius2;
                        offset.w *= radius2;
                        offset2 = offset;
                        Battle326250Object4* body_joint = member->unk28c;

                        if (body_joint->unk61 == 0)
                        {
                            body_joint->func_slot60();
                        }

                        joint_position.x = body_joint->unk9c;
                        joint_position.y = body_joint->unkac;
                        joint_position.z = body_joint->unkbc;
                        joint_position.w = 1.0f;
                        add_xyz(&offset, &offset, &joint_position);
                        battle_apply_attack_hit(self, member, &offset, attack_kind, action, 0, 0x100, 0, 0);
                        self->unk600[i]++;
                    }
                }
            }
        }
    }
}

/** @brief Run skill 2: attack, with two sounds when the hit comes. */
void BattleWillOWispActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E29B0, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)&rotation, (s32)model, 0,
                                   30.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float hit_frame = (float)(u32)start_frame;

        if (!(frame <= hit_frame))
        {
            resident_sound_play_at(g_sound, 0x206, sound_emitter, 0, 0, 0x7F, 0);
            resident_sound_play_at(g_sound, 0x1CD, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: one big attack with two sounds. */
void BattleWillOWispActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        loop_motion_section(this, 5, 1, 1, 0);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame - 31.0f))
        {
            FieldVec4A position = this->position;
            position.y += 50.0f;
            attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E29A0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 45.0f);

            BattleGeneralAttack* effect = attack.get();

            if (is_other_object(effect, 0) != 0)
            {
                loop_motion_section((BattleActor*)effect, 3, 1, 1, 0);
                (attack.object)->hit_mode = 2;
            }

            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
        {
            if (is_other_object(attack.get(), 0) != 0)
            {
                *(s32*)((u8*)this + 0x2FEC) = resident_sound_play_at(g_sound, 0x1EE, sound_emitter, 0, 0, 0x40, 0);
                sound_handles[1] = resident_sound_play_at(g_sound, 0x201, sound_emitter, 0, 0, 0x40, 0xE10);
            }

            action_step++;
        }

        break;
    case 3:
        BattleGeneralAttack* effect2 = attack.get();

        if (is_other_object(effect2, 0) != 0)
        {
            BattleActionTiming* timing3 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&effect2->part_set) < (float)(u32)timing3->end_frame))
            {
                for (s32 i = 0; i < 2; i++)
                {
                    s32 sound_handle = *(s32*)((u8*)this + i * 4 + 0x2FEC);

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0xF);
                        *(s32*)((u8*)this + i * 4 + 0x2FEC) = -1;
                    }
                }

                action_step++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle326A40Object2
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

struct Battle326A40Object7
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

/** @brief Run the attacks: a burst around the body that hits everyone near it. */
void BattleWillOWispActor::update_attack()
{
    FieldVec4A position;
    Battle326A40Object7 position2;
    FieldVec4A position3;
    u8 next_step;
    float hit_reach;

    if (g_battle->status->phase >= 5)
    {
        burst_effect.object = 0;
        action_step = 100;
    }

    u8 action = this->action;

    if (action != 1)
    {
        switch (action_step)
        {
        case 0:
            loop_motion_section(this, 4, 1, 1, 0);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        case 1:
            BattleActionTiming* target3 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)target3->start_frame))
            {
                Battle326A40Object2* body_joint = (Battle326A40Object2*)this->body_joint;

                if (body_joint->unk61 == 0)
                {
                    body_joint->func_slot60();
                }

                position.x = body_joint->unk9c;
                position.y = body_joint->unkac;
                float named40 = body_joint->unkbc;
                clear_vector((LibVector4*)&position3);
                position.z = named40;
                position.w = 1.0f;
                position3.w = 1.0f;

                if (this->action == 0)
                {
                    position2.unk0c = 0;
                    position2.unk00 = 4.0f;
                    position2.unk04 = 4.0f;
                    position2.unk08 = 4.0f;
                }
                else
                {
                    position2.unk0c = 0;
                    position2.unk00 = 7.0f;
                    position2.unk04 = 7.0f;
                    position2.unk08 = 7.0f;
                }

                burst_effect.object = (BattleModelEffect*)create_enemy_effect(this, 0x13, (Battle27C2A0Object4*)&position, (Battle27C2A0Object5*)&position3,
                                                                              (Battle27C2A0Object6*)&position2, 0, (Battle27C2A0Object7*)&burst_effect.slot);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, burst_effect.pool, burst_effect.slot, burst_effect.serial) == 0)
                {
                    burst_effect.slot = -1;
                    burst_effect.serial = -1;
                    burst_effect.pool = -1;
                    burst_effect.object = 0;
                }

                BattleModelEffect* target2 = burst_effect.object;

                if (is_other_object(target2, 0) != 0)
                {
                    void* emitter_shape = (void*)get_effect_emitter((u8*)&target2->unk290, 0);

                    if (emitter_shape != 0)
                    {
                        func_0043AA50(emitter_shape, (unsigned __int128*)&position2);
                    }

                    sound_handles[0] = resident_sound_play_at(g_sound, 0x1B, (ResidentSoundEmitter*)body_joint, 0, 0, 0x7F, 0);
                }

                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing2->end_frame))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, burst_effect.pool, burst_effect.slot, burst_effect.serial) == 0)
                {
                    burst_effect.slot = -1;
                    burst_effect.serial = -1;
                    burst_effect.pool = -1;
                    burst_effect.object = 0;
                }

                BattleModelEffect* effect = burst_effect.object;

                if (is_other_object(effect, 0) != 0)
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.25f;
                    burst_effect.object = 0;
                    s32 sound_handle = sound_handles[0];

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0xF);
                        sound_handles[0] = -1;
                    }
                }

                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            u8 action2 = this->action;

            if (action2 == 0)
            {
                hit_reach = 150.0f;
            }
            else
            {
                hit_reach = 300.0f;
            }

            hit_actors_near_will_o_wisp((Battle326250Object5*)this, hit_reach, 1, action2 & 0xFF);
            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2990, 4, (Battle27BF90Object7*)&this->position, (Battle27BF90Object8*)&rotation,
                                       (s32)model, 0, 30.0f);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
            {
                resident_sound_play_at(g_sound, 0x1C3, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1CD, sound_emitter, 0, 0, 0x7F, 0);
                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle326ED0Object5
{
    u8 unk00[0x28C];
    ResidentSoundEmitter* unk28c;
    u8 unk290[0x2B4];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545[0x2A4B];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle326ED0Object6* unk2fa0;
    u8 unk2fa4[0x20];
    Battle326ED0Object2* unk2fc4[4];
    Battle326ED0Object3* unk2fd4[2];
    s32 unk2fdc;
    s32 unk2fe0;
    float unk2fe4;
    float unk2fe8;
};

struct Battle326ED0Object
{
    u8 unk00[0x2F0];
    s32 unk2f0;
};

class Battle326ED0Object2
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

    virtual void func_slot50(void* value0, float value1);
};

class Battle326ED0Object3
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

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

struct Battle326ED0Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

/**
 * @brief Update the colors and the effect at the body.
 *
 * One variant changes its colors along four color tracks. The effect ends with the defeat or the battle.
 *
 */
void BattleWillOWispActor::update()
{
    Battle326ED0Object5* self = (Battle326ED0Object5*)this;
    FieldVec4A track_color;
    FieldVec4A joint_position;

    if (self->unk544_bits.is_countered != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase <= 8)
            {
                if (phase >= 5)
                {
                    self->unk2fa0 = 0;
                    self->unk2fdc = 0;
                    self->unk2fe0 = 0;
                }

                if (self->unk2f90 == 5)
                {
                    Battle326ED0Object* model_part = (Battle326ED0Object*)find_model_part((BattleEnemyActor*)self, 0x100, 0);

                    if (model_part != 0)
                    {
                        model_part->unk2f0 = (s32)self->unk2fe8;
                        float ticks = self->unk2fe8 + 0.2f * g_frame_ticks;
                        self->unk2fe8 = ticks;

                        if (!(ticks < 64.0f))
                        {
                            self->unk2fe8 = ticks - 64.0f;
                        }
                    }

                    for (s32 i = 0; i < 4; i++)
                    {
                        Battle326ED0Object2* color_track = self->unk2fc4[i];

                        if (color_track != 0 && self->unk2fd4[i] != 0)
                        {
                            color_track->func_slot50(&track_color, self->unk2fe4);
                            track_color.w = self->unk2fd4[i]->unk570.w;
                            Battle326ED0Object3* body_node = self->unk2fd4[i];
                            body_node->unk570 = track_color;
                            body_node->func_slot8C();
                        }
                    }

                    float ticks2 = self->unk2fe4 + g_frame_ticks;
                    self->unk2fe4 = ticks2;

                    if (!(ticks2 < 60.0f))
                    {
                        self->unk2fe4 = 0.0f;
                    }
                }

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
                {
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = 0;
                }

                if (is_other_object(self->unk2fa0, 0) != 0)
                {
                    LibTransform* body_joint = (LibTransform*)self->unk28c;

                    if (!body_joint->matrix_ready)
                    {
                        body_joint->update_transform_matrix();
                    }

                    joint_position.x = body_joint->transform.m[0][3];
                    joint_position.y = body_joint->transform.m[1][3];
                    joint_position.z = body_joint->transform.m[2][3];
                    joint_position.w = 1.0f;
                    self->unk2fa0->unk60 = joint_position;
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

/**
 * @brief Fade out the effects and stop the sounds. The effect at the body stays unless the enemy is defeated.
 * @param new_state State that starts.
 */
void BattleWillOWispActor::on_state_change(u8 new_state, u8)
{
    BattleWillOWispActor* self2 = this;

    if (new_state == 8)
    {
        BattleModelEffect* effect = self2->body_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.25f;
            self2->body_effect.object = 0;
            self2->effect_emitter_node = 0;
            self2->effect_emitter_node2 = 0;
        }
    }

    BattleGeneralAttack* attack = self2->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.25f;
        self2->attack.object = 0;
    }

    BattleModelEffect* effect2 = self2->burst_effect.get();

    if (is_other_object(effect2, 0) != 0)
    {
        effect2->is_fading = 1;
        effect2->fade_rate = 0.25f;
        self2->burst_effect.object = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 sound_handle = self2->sound_handles[i];

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 10);
            self2->sound_handles[i] = -1;
        }
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle2A8300Object2;
class Battle3274C0Object;
class Battle327690Object;
class Battle327750Object;
struct Battle327750Object3;
struct Battle327750Object4;
class Battle327750Object5;
struct Battle327A20Object6;
struct Battle327E30Object15;
class Battle327E30Object4;
class Battle328B00Object3;

extern u8 D_164870[];
extern u8 D_3E2810[];
extern u8 D_3E2820[];
extern FieldVec4A D_3E29C0[];
extern float D_3E2B80[];
extern u8 D_3E3D08[];

struct Battle3272E0Object7
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

struct Battle3272E0Object3
{
    u8 unk00[0x3E4];
    s32 unk3e4;
};

struct Battle3272E0Object4
{
    u8 unk00[0x3E4];
    s32 unk3e4;
};

struct Battle3272E0Object5
{
    u8 unk00[0x3E4];
    s32 unk3e4;
};

s32 func_00473940(void* object0, const char* name);

/** @brief Create the effect at the body and find its emitters. */
void BattleWillOWispActor::update_appearance()
{
    FieldVec4A position;
    Battle3272E0Object7 position2;
    FieldVec4A position3;

    if (is_equal((s32)body_effect.get(), 0))
    {
        LibTransform* body_joint = (LibTransform*)this->body_joint;

        if (!body_joint->matrix_ready)
        {
            body_joint->update_transform_matrix();
        }

        position.x = body_joint->transform.m[0][3];
        position.y = body_joint->transform.m[1][3];
        position.z = body_joint->transform.m[2][3];
        clear_vector((LibVector4*)&position3);
        position.w = 1.0f;
        position3.w = 1.0f;
        position2.unk00 = 1.0f;
        position2.unk04 = 1.0f;
        position2.unk08 = 1.0f;
        position2.unk0c = 0;
        body_effect.object = (BattleModelEffect*)create_enemy_effect(this, 3, (Battle27C2A0Object4*)&position, (Battle27C2A0Object5*)&position3,
                                                                     (Battle27C2A0Object6*)&position2, 0, (Battle27C2A0Object7*)&body_effect.slot);

        BattleModelEffect* effect = body_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            Battle3272E0Object3* node = (Battle3272E0Object3*)((LibScene*)effect->model)->func_00473040((char*)D_3E3CE8);

            if (node != 0)
            {
                effect_emitter_node = node->unk3e4;
            }

            Battle3272E0Object4* node2 = (Battle3272E0Object4*)((LibScene*)body_effect.object->model)->func_00473040((char*)D_3E3CF8);

            if (node2 != 0)
            {
                effect_emitter_node2 = node2->unk3e4;
            }
        }
    }

    body_node = (void*)func_00473940(model, (const char*)D_3E3D08);
    Battle3272E0Object5* node3 = (Battle3272E0Object5*)((LibScene*)model)->func_00473040((char*)D_3E2F58);

    if (node3 != 0)
    {
        body_emitter_node = node3->unk3e4;
    }

    update_actor_appearance(this);
}

struct Battle3274C0Object2 : public BattleEnemyActor
{
    s32 unk2f90;
    u8 unk2f94[0x30];
    Battle3274C0Object* unk2fc4[1];
};

class Battle3274C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

    virtual void func_slot1C();

    virtual void func_slot20(const FieldVec4A& value0, s32 value1, s32 value2, float value3);
};

/** @brief Pick the variant from the character number, find the nodes and create the color tracks. */
void BattleWillOWispActor::on_model_created()
{
    Battle3274C0Object2* self = (Battle3274C0Object2*)this;

    switch (self->record->character_id)
    {
    case 0x3A:
        self->unk2f90 = 0;
        break;
    case 370:
        self->unk2f90 = 1;
        break;
    case 0x173:
        self->unk2f90 = 2;
        break;
    case 0x174:
        self->unk2f90 = 3;
        break;
    case 0x175:
        self->unk2f90 = 4;
        break;
    case 560:
        self->unk2f90 = 5;

        for (s32 j = 0; j < 4; j++)
        {
            self->unk2fc4[j] = (Battle3274C0Object*)func_003744C0(D_1B6668);
            Battle3274C0Object* color_track = self->unk2fc4[j];

            if (color_track != 0)
            {
                color_track->func_slot0C(7);
                self->unk2fc4[j]->func_slot18(0);

                for (s32 i = 0; i < 7; i++)
                {
                    self->unk2fc4[j]->func_slot20(D_3E29C0[i + j * 7], 0, 0, D_3E2B80[i]);
                }
            }
        }

        break;
    case 0x253:
    case 0x26F:
        self->unk2f90 = 6;
        break;
    }

    find_model_joints((Battle2A1390Object4*)self);
}
