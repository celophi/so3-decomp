#include "overlays/3253-00/enemies/will_o_wisp.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"

struct Battle326250Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0xE4];
    s32 unk600[1];
    u8 unk60c_old[0x14];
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

        if (member != 0 && ((BattleActor*)member)->is_enemy == 0)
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
                        func_004EA000(&offset);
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
        battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6490, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)&rotation, (s32)model, 0,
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
            resident_sound_play_at(g_sound, 0x1CC, sound_emitter, 0, 0, 0x7F, 0);
            resident_sound_play_at(g_sound, 0x193, sound_emitter, 0, 0, 0x7F, 0);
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
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6480, 4, (Battle27BF90Object7*)&position,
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
                sound_handles[0] = resident_sound_play_at(g_sound, 0x1B4, sound_emitter, 0, 0, 0x40, 0);
                sound_handles[1] = resident_sound_play_at(g_sound, 0x1C7, sound_emitter, 0, 0, 0x40, 0xE10);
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
                    s32 sound_handle = sound_handles[i];

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0xF);
                        sound_handles[i] = -1;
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
                    effect->release();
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
            battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6470, 4, (Battle27BF90Object7*)&this->position, (Battle27BF90Object8*)&rotation,
                                       (s32)model, 0, 30.0f);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
            {
                resident_sound_play_at(g_sound, 0x189, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x193, sound_emitter, 0, 0, 0x7F, 0);
                next_step = action_step + 1;
                action_step = next_step;
                break;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Update the colors and the effect at the body.
 *
 * One variant changes its colors along four color tracks. The effect ends with the defeat or the battle.
 */
void BattleWillOWispActor::update()
{
    if (flag546 != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 8)
        {
            if (g_battle->status->phase >= 5)
            {
                body_effect.object = 0;
                color_nodes[2] = 0;
                color_nodes[3] = 0;
            }

            if (variant == 5)
            {
                LibBlendSubTarget* model_part = (LibBlendSubTarget*)find_model_part(this, 0x100, 0);

                if (model_part != 0)
                {
                    model_part->texture_offset_x = (s32)texture_offset;
                    texture_offset += 0.2f * g_frame_ticks;

                    if (!(texture_offset < 64.0f))
                    {
                        texture_offset -= 64.0f;
                    }
                }

                for (s32 i = 0; i < 4; i++)
                {
                    if (color_tracks[i] != 0 && color_nodes[i] != 0)
                    {
                        FieldVec4A track_color;
                        color_tracks[i]->evaluate(color_time, &track_color);
                        track_color.w = color_nodes[i]->get_color().w;
                        color_nodes[i]->set_color(track_color);
                    }
                }

                color_time += g_frame_ticks;

                if (!(color_time < 60.0f))
                {
                    color_time = 0.0f;
                }
            }

            if (is_other_object(body_effect.get(), 0) != 0)
            {
                LibTransform* body_joint = (LibTransform*)this->body_joint;

                if (!body_joint->matrix_ready)
                {
                    body_joint->update_transform_matrix();
                }

                FieldVec4A joint_position;
                joint_position.x = body_joint->transform.m[0][3];
                joint_position.y = body_joint->transform.m[1][3];
                joint_position.z = body_joint->transform.m[2][3];
                joint_position.w = 1.0f;
                body_effect.object->position = joint_position;
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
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
            effect->release();
            self2->body_effect.object = 0;
            self2->color_nodes[2] = 0;
            self2->color_nodes[3] = 0;
        }
    }

    BattleGeneralAttack* attack = self2->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->release();
        self2->attack.object = 0;
    }

    BattleModelEffect* effect2 = self2->burst_effect.get();

    if (is_other_object(effect2, 0) != 0)
    {
        effect2->release();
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
class Battle327690Object;
class Battle327750Object;
struct Battle327750Object3;
struct Battle327750Object4;
class Battle327750Object5;
struct Battle327A20Object6;
struct Battle327E30Object15;
class Battle327E30Object4;
class Battle328B00Object3;

extern u8 D_15EB80[];
extern u8 D_3E62F0[];
extern u8 D_3E6300[];
extern FieldVec4A D_3E64A0[];
extern float D_3E6660[];
extern u8 D_3E7478[];

struct Battle3272E0Object7
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

s32 func_004A1120(void* object0, const char* name);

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

        BattleColorNodeEntry* entry = (BattleColorNodeEntry*)((LibScene*)body_effect.object->model)->func_00473040((char*)D_3E7458);

        if (entry != 0)
        {
            color_nodes[2] = entry->node;
        }

        BattleColorNodeEntry* entry2 = (BattleColorNodeEntry*)((LibScene*)body_effect.object->model)->func_00473040((char*)D_3E7468);

        if (entry2 != 0)
        {
            color_nodes[3] = entry2->node;
        }
    }

    color_nodes[0] = (BattleColorNode*)func_004A1120(model, (const char*)D_3E7478);
    BattleColorNodeEntry* entry3 = (BattleColorNodeEntry*)((LibScene*)model)->func_00473040((char*)D_3E6A38);

    if (entry3 != 0)
    {
        color_nodes[1] = entry3->node;
    }

    update_actor_appearance(this);
}

/** @brief Pick the variant from the character number, find the nodes and create the color tracks. */
void BattleWillOWispActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x3A:
        variant = 0;
        break;
    case 0x172:
        variant = 1;
        break;
    case 0x173:
        variant = 2;
        break;
    case 0x174:
        variant = 3;
        break;
    case 0x175:
        variant = 4;
        break;
    case 0x230:
        variant = 5;

        for (s32 i = 0; i < 4; i++)
        {
            color_tracks[i] = vector_track_pool_allocate(g_vector_track_pool);

            if (color_tracks[i] != 0)
            {
                color_tracks[i]->allocate_keys(7);
                color_tracks[i]->set_after_mode(0);

                for (s32 j = 0; j < 7; j++)
                {
                    color_tracks[i]->append_key(&D_3E64A0[i * 7 + j], 0, 0, D_3E6660[j]);
                }
            }
        }

        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
