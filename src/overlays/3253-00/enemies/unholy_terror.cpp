#include "overlays/3253-00/enemies/unholy_terror.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/enemies/lesser_eye.h"
#include "overlays/3253-00/interface/damage_draw.h"
#include "overlays/3253-00/system/battle_setup.h"

/** @brief Run skill 3: show a wave of rings that close in on the enemy. */
void BattleUnholyTerrorActor::update_skill_3()
{
    FieldVec4A size;
    FieldVec4A end_size;
    BattleMultiWaveSettings particles;
    BattleWaveHitSettings hit_settings;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            particles.rings[0].color = 0xC0FFFFFF;
            clear_vector((LibVector4*)&size);
            particles.rings[0].radius = 30.0f;
            clear_vector((LibVector4*)&end_size);
            particles.rings[0].alpha_speed = -200.0f;
            particles.rings[0].alpha_acceleration = -120.0f;
            particles.rings[0].height = 0;
            size.x = size.y = 800.0f;
            end_size.x = end_size.y = 400.0f;
            particles.rings[1].alpha_speed = -200.0f;
            particles.rings[1].alpha_acceleration = -120.0f;
            particles.rings[1].radius = 0.0f;
            particles.rings[1].height = 0;
            particles.rings[1].color = 0x10FFFFFF;
            particles.rings[0].velocity = size;
            particles.rings[0].acceleration = end_size;
            size.x = size.y = 800.0f;
            end_size.x = end_size.y = 400.0f;
            particles.rings[1].velocity = size;
            particles.rings[1].acceleration = end_size;
            particles.position = position;
            particles.position.y = -50.0f;
            particles.segment_count = 36;
            particles.texture_region = -1;
            particles.end_mode = 0;
            particles.end_limit = 0;
            hit_settings.attack_kind = 1;
            hit_settings.attack_index = 20;
            hit_settings.interval = 65535.0f;
            hit_settings.attacker = this;
            (s32) battle_create_multi_wave(&particles, 0, &hit_settings);
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle335240Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[0x37A];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x60A];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[50];
    u8 unkcc0_old[0x10];
    u8 unkcc0[8916];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
};

struct Battle335240Object
{
    u8 unk00[0x2];
    u16 unk02;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Take a tenth of the HP or MP of the target and give it to the enemy.
 * @param self Enemy.
 * @param kind Zero for HP, one for MP.
 */
void drain_unholy_terror_target(Battle335240Object2* self, s32 kind)
{
    s32 drained;
    s32 stored1;
    s32 stored2;
    s32 stored3;
    s32 stored4;
    LibCharacterRecord* record1;
    LibCharacterRecord* record2;
    LibCharacterRecord* record3;
    LibCharacterRecord* record4;
    void* effect_files;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        if (kind == 0)
        {
            effect_files = D_3E5FE0;
        }
        else
        {
            effect_files = D_3E5FF0;
        }

        self->unk2fa0 = (s32)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)effect_files, (FieldVec4A*)self->unk60,
                                                       (FieldVec4A*)self->unk90, self->unk50, (Battle27BD10Object6*)&self->unk2f94, 0.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        void* effect = (void*)self->unk2fa0;

        if (is_other_object(effect, 0) != 0)
        {
            void* files = self->unkcc0;
            start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry((BattleIndexedData*)files, kind == 0 ? 0x1B : 0x1C), 0);
        }

        self->unk570++;
        break;
    case 1:
        Battle335240Object* timing = (Battle335240Object*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            s32 damage_numbers = g_battle->app->damage_numbers;

            if (kind == 0)
            {
                s32 old_hp = character_hp(self->unkb88->record);
                drained = old_hp / 10;
                old_hp -= drained;
                record1 = self->unkb88->record;

                if (record1->hp_checksum != (record1->checksum_salt ^ (record1->encoded_hp ^ (record1->encoded_base_hp + record1->encoded_max_hp))))
                {
                    lib_character_add_flags(record1, 1);
                }
                else
                {
                    stored1 = lib_character_limit_hp(record1, old_hp);

                    if (stored1 > decoded_max_hp(record1))
                    {
                        stored1 = decoded_max_hp(record1);
                    }

                    if (stored1 == 0)
                    {
                        lib_character_add_flags(record1, 1);
                    }

                    if (stored1 != 0 && (record1->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record1, ~1);
                    }

                    record1->encoded_hp = stored1 ^ LIB_CHARACTER_XOR_WORD;
                    record1->hp_checksum = record1->checksum_salt ^ (record1->encoded_hp ^ (record1->encoded_base_hp + record1->encoded_max_hp));
                }

                s32 own_hp = character_hp(self->unkb84);
                own_hp += drained;
                record2 = self->unkb84;

                if (record2->hp_checksum != (record2->checksum_salt ^ (record2->encoded_hp ^ (record2->encoded_base_hp + record2->encoded_max_hp))))
                {
                    lib_character_add_flags(record2, 1);
                }
                else
                {
                    stored2 = lib_character_limit_hp(record2, own_hp);

                    if (stored2 > decoded_max_hp(record2))
                    {
                        stored2 = decoded_max_hp(record2);
                    }

                    if (stored2 == 0)
                    {
                        lib_character_add_flags(record2, 1);
                    }

                    if (stored2 != 0 && (record2->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record2, ~1);
                    }

                    record2->encoded_hp = stored2 ^ LIB_CHARACTER_XOR_WORD;
                    record2->hp_checksum = record2->checksum_salt ^ (record2->encoded_hp ^ (record2->encoded_base_hp + record2->encoded_max_hp));
                }

                add_damage_number((Battle2510E0Object6*)damage_numbers, (BattleLesserEyeActor*)self->unkb88, drained, 0);
                add_damage_number((Battle2510E0Object6*)damage_numbers, (BattleLesserEyeActor*)self, drained, 2);
            }
            else
            {
                s32 old_mp = character_mp(self->unkb88->record);
                drained = old_mp / 10;
                old_mp -= drained;
                record3 = self->unkb88->record;

                if (record3->mp_checksum != (record3->checksum_salt ^ (record3->encoded_mp ^ (record3->encoded_base_mp + record3->encoded_max_mp))))
                {
                    lib_character_add_flags(record3, 1);
                }
                else
                {
                    stored3 = lib_character_limit_mp(record3, old_mp);

                    if (stored3 > decoded_max_mp(record3))
                    {
                        stored3 = decoded_max_mp(record3);
                    }

                    if (stored3 == 0)
                    {
                        lib_character_add_flags(record3, 1);
                    }

                    if (stored3 != 0 && (record3->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record3, ~1);
                    }

                    record3->encoded_mp = stored3 ^ LIB_CHARACTER_XOR_WORD;
                    record3->mp_checksum = record3->checksum_salt ^ (record3->encoded_mp ^ (record3->encoded_base_mp + record3->encoded_max_mp));
                }

                s32 own_mp = character_mp(self->unkb84);
                own_mp += drained;
                record4 = self->unkb84;

                if (record4->mp_checksum != (record4->checksum_salt ^ (record4->encoded_mp ^ (record4->encoded_base_mp + record4->encoded_max_mp))))
                {
                    lib_character_add_flags(record4, 1);
                }
                else
                {
                    stored4 = lib_character_limit_mp(record4, own_mp);

                    if (stored4 > decoded_max_mp(record4))
                    {
                        stored4 = decoded_max_mp(record4);
                    }

                    if (stored4 == 0)
                    {
                        lib_character_add_flags(record4, 1);
                    }

                    if (stored4 != 0 && (record4->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
                    {
                        lib_character_mask_flags(record4, ~1);
                    }

                    record4->encoded_mp = stored4 ^ LIB_CHARACTER_XOR_WORD;
                    record4->mp_checksum = record4->checksum_salt ^ (record4->encoded_mp ^ (record4->encoded_base_mp + record4->encoded_max_mp));
                }

                add_damage_number((Battle2510E0Object6*)damage_numbers, (BattleLesserEyeActor*)self->unkb88, drained, 1);
                add_damage_number((Battle2510E0Object6*)damage_numbers, (BattleLesserEyeActor*)self, drained, 3);
            }

            self->unk2fa0 = 0;
            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}
#pragma pop

class Battle335A80Object3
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
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle335A80Object6
{
    u8 unk00[0x10];
};

void set_model_render_mode(BattleModelObject* self, u8 value);

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Vanish and appear at another place before the hit.
 * @param self Enemy.
 * @param turns_around Zero to appear behind the target, nonzero to stay and turn around.
 */
void teleport_unholy_terror(BattleUnholyTerrorActor* self, s32 turns_around)
{
    FieldVec4A color;
    FieldVec4A joint_position;
    FieldVec4A direction;
    FieldVec4A turned_rotation;
    Battle335A80Object6 rotation;
    FieldVec4A new_direction;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
        return;
    }

    BattleActionTiming* timing = (BattleActionTiming*)((int)self->action_data[self->action] + 0x20);
    float frame = battle_get_part_frame(&self->part_set);

    switch (self->action_step)
    {
    case 0:
        if (!(frame < (float)(u32)timing->start_frame - self->fade_out_start))
        {
            set_model_render_mode((BattleModelObject*)self, 2);
            self->action_step++;
        }

        break;
    case 1:
        color = self->scale;

        if (!(frame < (float)(u32)timing->start_frame - (self->fade_out_start - self->fade_out_time)))
        {
            if (turns_around == 0)
            {
                Battle335A80Object3* body = (Battle335A80Object3*)self->target->body_joint;

                if (body->unk61 == 0)
                {
                    body->func_slot60();
                }

                joint_position.x = body->unk9c;
                joint_position.y = body->unkac;
                joint_position.z = body->unkbc;
                joint_position.w = 1.0f;
                direction.x = 0.0f;
                direction.y = 0.0f;
                direction.z = -1.0f;
                direction.w = 0.0f;
                vu0_dot_matrix_rows(body->unk90, &direction, &direction);
                battle_actor_turn_to(self, &direction, 0.0f);
                float spacing = 100.0f + (self->radius + self->target->radius);
                direction.x *= spacing;
                direction.y *= spacing;
                direction.z *= spacing;
                direction.w *= spacing;
                new_direction = direction;
                self->destination.x = joint_position.x - direction.x;
                self->destination.y = joint_position.y - direction.y;
                self->destination.z = joint_position.z - direction.z;
                self->destination.w = joint_position.w;
                BattleActor* opponent = self->target;
                self->target = 0;

                if (find_reachable_place(self, &joint_position, 1) != 0)
                {
                    self->position = joint_position;
                    self->target = opponent;
                }
                else
                {
                    self->target = opponent;
                    self->max_reach = 20.0f;

                    if (find_reachable_place(self, &joint_position, 1) != 0)
                    {
                        FieldVec4A* origin = &self->position;
                        direction.x = joint_position.x - origin->x;
                        direction.y = joint_position.y - origin->y;
                        direction.z = joint_position.z - origin->z;
                        direction.y = 0.0f;
                        direction.w = joint_position.w;
                        func_004EA000(&direction);
                        battle_actor_turn_to(self, &direction, 0.0f);
                        self->position = joint_position;
                    }
                }
            }
            else
            {
                turned_rotation = self->rotation;
                func_004E8EE0(&rotation, &FieldVec4A(0.0f, 3.1415927f, 0.0f, 1.0f));
                func_004E9500(&turned_rotation, &rotation);
                func_004E82C0(&turned_rotation);
                self->rotation = turned_rotation;
            }

            color.w = 0.0f;
            self->action_step++;
        }
        else
        {
            color.w = 1.0f - (frame - ((float)(u32)timing->start_frame - self->fade_out_start)) / self->fade_out_time;
        }

        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        break;
    case 2:
        if (!(frame < (float)(u32)timing->start_frame - self->fade_in_start))
        {
            self->action_step++;
        }

        break;
    case 3:
        color = self->scale;

        if (!(frame < (float)(u32)timing->start_frame - (self->fade_in_start - self->fade_in_time)))
        {
            set_model_render_mode((BattleModelObject*)self, 0);
            color.w = 1.0f;
            self->action_step++;
        }
        else
        {
            color.w = (frame - ((float)(u32)timing->start_frame - self->fade_in_start)) / self->fade_in_time;
        }

        battle_effect_body_set_color((Battle270810Object6*)self, &color);
        break;
    }

    battle_enemy_update_action(self);
}

/**
 * @brief Check whether an actor can be hit and stands within a distance on the ground.
 * @param self Actor that looks for a target.
 * @param target Actor to check.
 * @param reach Distance.
 * @param direction Receives the vector to the target; may be null.
 * @return Whether the target is in reach.
 */
static inline s32 is_in_reach(BattleUnholyTerrorActor* self, BattleActor* other, float reach, FieldVec4A* direction)
{
    if (other != 0 && ((BattleActor*)other)->is_enemy == 0 && !battle_actor_is_down((BattleActor*)other) &&
        !is_out_of_battle((const BattleObjectB84*)other))
    {
        FieldVec4A offset = other->position;
        offset.y = 0.0f;
        const FieldVec4A* origin = &self->position;
        subtract_xyz(&offset, &offset, origin);
        float distance = vector_length(&offset);
        distance -= reach + other->radius;

        if (distance < 0.0f)
        {
            if (direction != 0)
            {
                *direction = offset;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Update the enemy and answer an approaching attacker with skill 3 by chance.
 *
 * The chance is rolled once for each approach.
 *
 */
void BattleUnholyTerrorActor::update()
{
    u8 next_state;

    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            u8 state = this->state;

            if (state == 0 || state == 1)
            {
                if (has_reacted == 0)
                {
                    BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
                    s32 i = 0;

                    while (i < 0xB)
                    {
                        BattleActor* member = (BattleActor*)characters->actors[i];

                        if (is_in_reach(this, member, 800.0f, 0) && member->state == 1 && ((next_state = member->next_state, next_state == 5) || next_state == 10))
                        {
                            if (battle_random() % 100 < 20)
                            {
                                set_action(20);
                                battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                                begin_skill(1);
                            }

                            has_reacted++;
                            break;
                        }

                        i++;
                    }
                }
            }
            else
            {
                has_reacted = 0;
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

void set_model_render_mode(BattleModelObject* self, u8 value);

/**
 * @brief Make the enemy visible again and fade out the effect.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleUnholyTerrorActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state & 0xFF;

    if (old_state == 5 || old_state == 0xD)
    {
        set_model_render_mode((BattleModelObject*)this, 0);
        FieldVec4A color = scale;
        color.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and set the times of the teleport. */
void BattleUnholyTerrorActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x42:
        variant = 0;
        break;
    case 0x192:
        variant = 1;
        break;
    case 0x193:
        variant = 2;
        break;
    case 0x194:
        variant = 3;
        break;
    case 0x195:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
