#include "overlays/3454-00/enemies/proclaimer.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle364E70Object7
{
    u8 unk00[0x60];
    float unk60;
    u8 unk64[0x59C];
    s32 unk600[2688];
    s32 unk3000;
    s32 unk3004;
    s32 unk3008;
    Battle364E70Object2* unk300c;
    u8 unk3010[0x10];
    float unk3020[1];
};

struct Battle364E70Object2
{
    u8 unk00[0x50];
    void* unk50;
};

struct Battle364E70Object4
{
    u8 unk00[0x78];
    Battle364E70Object5* unk78[1];
};

struct Battle364E70Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x21C];
    Battle364E70Object6* unk28c;
    u8 unk290[0x290];
    float unk520;
};

class Battle364E70Object6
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
 * @brief Hit every character within a radius of the effect, each one again only after 30 ticks.
 * @param self Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param radius Radius of the area.
 */
void hit_actors_near_proclaimer_effect(Battle364E70Object7* self, s32 hit_kind, s32 action, float radius)
{
    FieldVec4A center;
    FieldVec4A contact;
    FieldVec4A node_position;

    if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk3008, self->unk3000, self->unk3004) == 0)
    {
        self->unk3000 = -1;
        self->unk3004 = -1;
        self->unk3008 = -1;
        self->unk300c = 0;
    }

    Battle364E70Object2* effect = self->unk300c;

    if (is_other_object(effect, 0) != 0)
    {
        LibTransform* node = (LibTransform*)func_00473390(effect->unk50, D_3E3F08);

        if (node != 0)
        {
            if (!node->matrix_ready)
            {
                node->update_transform_matrix();
            }

            center.x = node->transform.m[0][3];
            center.y = node->transform.m[1][3];
            center.z = node->transform.m[2][3];
            center.w = 1.0f;
            goto block_9;
        }
    }
    else
    {
        center = *(FieldVec4A*)&self->unk60;
    block_9:
        Battle364E70Object4* target3 = (Battle364E70Object4*)g_battle->app->characters;
        s32 i = 0;

        while (i < 0xB)
        {
            Battle364E70Object5* actor = target3->unk78[i];

            if (actor != 0 && battle_get_side((BattleActor*)actor, 0) == 0)
            {
                bool is_enabled = 1;

                if (self->unk600[i] == 0 || self->unk3020[i] <= 0.0f)
                {
                    if (is_enabled && !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                    {
                        contact = actor->unk60;
                        subtract_xyz(&contact, &contact, &center);
                        float distance = vector_length(&contact);
                        float actor_radius = actor->unk520;
                        distance -= radius + actor_radius;

                        if (distance < 0.0f)
                        {
                            func_004CF5E0(&contact);
                            contact.x *= actor_radius;
                            contact.y *= actor_radius;
                            contact.z *= actor_radius;
                            LibTransform* actor_node = (LibTransform*)actor->unk28c;

                            if (!actor_node->matrix_ready)
                            {
                                actor_node->update_transform_matrix();
                            }

                            node_position.x = actor_node->transform.m[0][3];
                            node_position.y = actor_node->transform.m[1][3];
                            node_position.z = actor_node->transform.m[2][3];
                            node_position.w = 1.0f;
                            add_xyz(&contact, &contact, &node_position);
                            battle_apply_attack_hit(self, actor, &contact, hit_kind, action, 0, 0x100, 0, 0);
                            self->unk600[i]++;
                            self->unk3020[i] = 30.0f;
                        }
                    }

                    goto block_22;
                }

                break;
            }

        block_22:
            i++;
        }
    }
}

class Battle3651C0Object3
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
 * @brief Run skill 4: vanish, appear behind the target and turn to it. If the target can be hit, go on with an attack.
 */
void BattleProclaimerActor::update_skill_4()
{
    FieldVec4A effect_position;
    FieldVec4A effect_rotation;
    FieldVec4A place;
    FieldVec4A direction;
    FieldVec4A target_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
        {
            battle_enemy_play_voice(this, 0x15CF);
            effect_position = this->position;
            effect_position.y -= 75.0f;
            clear_vector((LibVector4*)&effect_rotation);
            effect_rotation.w = 1.0f;
            loop_motion_section(this, 0x63, 1, 1, 0);
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E13D0, (Battle27BD10Object4*)&effect_position,
                                                                     (Battle27BD10Object5*)&effect_rotation, 0, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_timer = 0.0f;
            action_step++;
        }

        break;
    case 1:
        float time = action_timer + D_1B6688;
        action_timer = time;

        if (!(time < 40.0f))
        {
            Battle3651C0Object3* target_node = (Battle3651C0Object3*)this->target->body_joint;

            if (target_node->unk61 == 0)
            {
                target_node->func_slot60();
            }

            place.x = target_node->unk9c;
            place.y = target_node->unkac;
            place.z = target_node->unkbc;
            place.w = 1.0f;
            func_004CCBE0(&this->target->rotation, &direction);
            battle_actor_turn_to(this, &direction, 0.0f);
            float distance = 20.0f + (radius + this->target->radius);
            vu0_load_bounds_vf1_vf2(&direction, &place);
            vu0_set_vf3(distance);

            vu0_store_scaled_and_moved_back_vf1_vf2_vf3(&direction, (u8*)&destination);
            BattleActor* saved_target = this->target;
            this->target = 0;

            if (find_reachable_place(this, &place, 1) != 0)
            {
                this->position = place;
                this->target = saved_target;
            }
            else
            {
                this->target = saved_target;
                max_reach = 20.0f;

                if (find_reachable_place(this, &place, 1) != 0)
                {
                    direction.x = (float)place.x - this->position.x;
                    direction.y = place.y - this->position.y;
                    direction.z = place.z - this->position.z;
                    direction.w = place.w;
                    direction.y = 0.0f;
                    func_004CF5E0(&direction);
                    battle_actor_turn_to(this, &direction, 0.0f);
                    this->position = place;
                }
            }

            s32 node = (s32)sound_emitter;
            resident_sound_play_at(g_sound, 0x233, (ResidentSoundEmitter*)node, 0, 0, 0x7F, -0x7D0);
            effect.object = 0;
            loop_motion_section(this, 0, 1, 1, 0);
            action_step++;
        }

        break;
    case 2:
        if (!battle_actor_is_down(this->target) && !is_out_of_battle((const BattleObjectB84*)this->target))
        {
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 124.0f))
            {
                BattleActor* opponent = this->target;
                bool is_close = true;

                if (0.0625f * ((LibCharacterRecord*)opponent->record)->scaled_fury == 100.0f || is_actor_invincible(opponent) != 0)
                {
                    is_close = false;
                }

                if (is_close)
                {
                    const FieldVec4A* own_position = (const FieldVec4A*)&this->position;
                    target_position = this->target->position;

                    if (!(vector_distance(&target_position, own_position) < 220.0f))
                    {
                        is_close = false;
                    }
                }

                if (is_close || (func_0010CF80() & 0xFF) <= 0x54)
                {
                    battle_actor_set_state((Battle2A0720Object4*)this, 5);

                    if (is_close)
                    {
                        action = 0;
                        set_motion(40, 0, 0, 0.0f);
                    }
                    else
                    {
                        action = 6;
                        set_motion(0x58, 0, 0, 0.0f);
                    }

                    action_step = 0;
                    return;
                }

                action_step++;
                break;
            }

            break;
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

class Battle3656B0Object5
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

struct Battle3656B0Layer
{
    FieldVec4A size;
    FieldVec4A end_size;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    u32 color;
    u8 unk48[0x8];
};

struct Battle3656B0Particles
{
    Battle3656B0Layer layers[2];
    FieldVec4A position;
    s32 unkb0;
    s16 unkb4;
    s32 unkb8;
    s32 unkbc;
};

/** @brief Run skill 1: create a large effect that hits everyone near it and makes rings, every six ticks. */
void BattleProclaimerActor::update_skill_1()
{
    FieldVec4A second_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->effect.object = (BattleEffect*)(s32)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E13C0, (Battle27BD10Object4*)&this->position,
                                                                            (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&this->effect.slot, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
        {
            this->effect.slot = -1;
            this->effect.serial = -1;
            this->effect.pool = -1;
            this->effect.object = 0;
        }

        BattleEffect* effect = this->effect.object;

        if (is_other_object(effect, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(&effect_records, 0x20), 0);
        }

        second_position = this->position;
        second_position.y -= 10.0f;
        ground_effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E13B0, (Battle27BD10Object4*)&second_position,
                                                                        (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&ground_effect.slot, 0.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->start_frame))
        {
            for (s32 i = 0; i < 11; i++)
            {
                hit_delays[i] = 0.0f;
            }

            action_timer = 0.0f;
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing2->end_frame))
        {
            this->effect.object = 0;
            ground_effect.object = 0;
            action_step++;
        }
        else
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                if (!(hit_delays[i] <= 0.0f))
                {
                    hit_delays[i] -= g_frame_ticks;
                }
            }

            float time = action_timer + g_frame_ticks;
            action_timer = time;

            if (!(time < 6.0f))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->effect.pool, this->effect.slot, this->effect.serial) == 0)
                {
                    this->effect.slot = -1;
                    this->effect.serial = -1;
                    this->effect.pool = -1;
                    this->effect.object = 0;
                }

                BattleEffect* effect2 = this->effect.object;

                if (is_other_object(effect2, 0) != 0)
                {
                    Battle3656B0Object5* node = (Battle3656B0Object5*)lib_find_named_entry((LibEntryManager*)effect2->model, (char*)D_3E3F08);

                    if (node != 0)
                    {
                        if (node->unk61 == 0)
                        {
                            node->func_slot60();
                        }

                        FieldVec4A size;
                        FieldVec4A end_size;
                        FieldVec4A position;
                        Battle3656B0Particles particles;
                        position.x = node->unk9c;
                        position.y = node->unkac;
                        position.z = node->unkbc;
                        position.w = 1.0f;
                        clear_vector((LibVector4*)&size);
                        clear_vector((LibVector4*)&end_size);
                        particles.layers[0].unk30 = -250.0f;
                        particles.layers[0].unk34 = -150.0f;
                        particles.layers[0].unk38 = 50.0f;
                        particles.layers[0].unk3c = 0;
                        particles.layers[0].color = 0xC0FFFFFF;
                        size.x = size.y = 500.0f;
                        end_size.x = end_size.y = 2000.0f;
                        particles.layers[1].unk30 = -250.0f;
                        particles.layers[1].unk34 = -150.0f;
                        particles.layers[1].unk38 = 0.0f;
                        particles.layers[1].unk3c = 0;
                        particles.layers[1].color = 0x10FFFFFF;
                        particles.layers[0].size = size;
                        particles.layers[0].end_size = end_size;
                        size.x = size.y = 500.0f;
                        end_size.x = end_size.y = 1000.0f;
                        particles.layers[1].size = size;
                        particles.layers[1].end_size = end_size;
                        particles.position = position;
                        particles.unkb0 = 0x24;
                        particles.unkb4 = -1;
                        particles.unkb8 = 0;
                        particles.unkbc = 0;
                        (s32) battle_create_multi_wave((Battle39FAD0Object6*)&particles, 1, 0);
                    }
                }

                hit_actors_near_proclaimer_effect((Battle364E70Object7*)this, 1, action, 400.0f);
                action_timer = 0.0f;
            }
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run a normal attack. Attack 0 makes an attack that follows a node, all others one with a sequence of its own.
 */
void BattleProclaimerActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E1390, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

            BattleGeneralAttack* target = this->attack.get();

            if (is_other_object(target, 0) != 0)
            {
                target->shape_follows_node = 1;
                target->shape_node = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing->start_frame))
            {
                resident_sound_play_at(g_sound, 0x20D, sound_emitter, 0, 0, 0x7F, -0x7D0);
                this->attack.object = 0;
                action_step++;
            }

            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E13A0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, 0, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                start_effect_sequencer(attack, (void*)battle_get_indexed_entry(&effect_records, 0x1F), 0);
            }

            action_step++;
            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: let the attack and the effect of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleProclaimerActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    BattleEffect* ground_effect = this->ground_effect.get();

    if (is_other_object(ground_effect, 0) != 0)
    {
        ground_effect->is_fading = 1;
        ground_effect->fade_rate = 0.035714287f;
        this->ground_effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleProclaimerActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x4F:
        variant = 0;
        break;
    case 0x1C6:
        variant = 1;
        break;
    case 0x1C7:
        variant = 2;
        break;
    case 0x1C8:
        variant = 3;
        break;
    case 0x1C9:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
