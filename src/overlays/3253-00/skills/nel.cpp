#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/ally_plan.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_placement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/dash_effect.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_flight_object.h"
#include "overlays/3253-00/effects/status_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/fugasumi.h"
#include "overlays/3253-00/skills/fujin.h"
#include "overlays/3253-00/skills/kokuyousen.h"
#include "overlays/3253-00/skills/kyoumensatsu.h"
#include "overlays/3253-00/skills/raikouha.h"
#include "overlays/3253-00/skills/shadow_wave.h"
#include "overlays/3253-00/skills/shisentou.h"
#include "overlays/3253-00/skills/splitting_sky.h"
#include "overlays/3253-00/skills/touga.h"
#include "overlays/3253-00/skills/uraouka_sakkou.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class LibTransform;
struct BattleIndexedDataBlock;
class Battle274A90Object3;
struct Battle275090Object4;
struct Battle290590Object3;
struct Battle2916B0Object4;
class Battle2D1E70Object6;
struct ObjAE500;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Note that the attack has hit somebody, and whether it was the target.
 * @param self Nel.
 * @param target_actor Actor that was hit.
 * @param unused Unused here.
 * @param unused2 Unused here.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_nel_damage_dealt(BattleNelActor* self, void* target_actor, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    self->has_hit = 1;

    if ((s32)target_actor == (s32)self->target)
    {
        self->has_hit_target = 1;
    }

    record_failed_player_hit(self, (Battle286650Object*)target_actor, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/** @brief Update the ability Nel is using, unless the player cancels it into another one. */
void BattleNelActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x3F:
            update_fugasumi_skill(this);
            return;
        case 0x40:
            update_shisentou_skill(this);
            return;
        case 0x41:
            update_shadow_wave_skill(this);
            return;
        case 0x42:
            update_raikouha_skill(this);
            return;
        case 0x43:
            update_fujin_skill(this);
            return;
        case 0x44:
            update_touga_skill(this);
            return;
        case 0x45:
            update_kokuyousen_skill(this);
            return;
        case 70:
            update_kyoumensatsu_skill(this);
            return;
        case 0x47:
            update_splitting_sky_skill(this);
            return;
        case 0x48:
            update_uraouka_sakkou_skill(this);
            break;
        }
    }
}

/**
 * @brief Stop what is left of Nel's earlier skills: the sounds, the lightning, the whirlwind and the flying blade.
 * @param self Nel.
 */
void stop_nel_skill_effects(BattleNelActor* self)
{
    self->ability_active = 0;
    self->unkcda = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    BattleRaikouhaEffect* raikouha = self->raikouha_effect.object;

    if (raikouha != 0)
    {
        bool is_raikouha_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->raikouha_effect.pool, self->raikouha_effect.slot,
                                                          self->raikouha_effect.serial);

        if (is_raikouha_loaded != 0)
        {
            raikouha->is_homing = 0;
            raikouha->is_finished = 1;
        }

        self->raikouha_effect.object = 0;
        self->raikouha_effect.pool = -1;
        self->raikouha_effect.slot = -1;
        self->raikouha_effect.serial = -1;
    }

    BattleFujinEffect* fujin = self->fujin_effect.object;

    if (fujin != 0)
    {
        bool is_fujin_loaded =
            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->fujin_effect.pool, self->fujin_effect.slot, self->fujin_effect.serial);

        if (is_fujin_loaded != 0)
        {
            fujin->is_fading = 1;
            fujin->fade_rate = 0.035714287f;
            fujin->releases_itself = 1;
        }

        self->fujin_effect.object = 0;
        self->fujin_effect.pool = -1;
        self->fujin_effect.slot = -1;
        self->fujin_effect.serial = -1;
    }

    BattleEffect* kokuyousen = (BattleEffect*)self->kokuyousen_effect;

    if (kokuyousen != 0)
    {
        bool is_kokuyousen_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->kokuyousen_effect_pool,
                                                            self->kokuyousen_effect_slot, self->kokuyousen_effect_serial);

        if (is_kokuyousen_loaded != 0)
        {
            kokuyousen->is_fading = 1;
            kokuyousen->fade_rate = 0.035714287f;
        }

        self->kokuyousen_effect = 0;
        self->kokuyousen_effect_pool = -1;
        self->kokuyousen_effect_slot = -1;
        self->kokuyousen_effect_serial = -1;
    }
}

/**
 * @brief Update the attack in which Nel hits the ground around her and throws five daggers in a fan.
 * @param self Nel.
 */
void update_nel_dagger_throw(BattleNelActor* self)
{
    float ground_height;
    BattleIndexedData ground_record;
    BattleIndexedData dagger_record;
    FieldVec4A ground_position;
    FieldVec4A hand_position;
    FieldVec4A target_position;
    FieldVec4A aim;
    FieldVec4A zero;
    FieldVec4A speed;
    Battle2B17D0Object5 sine_cosine;
    FieldVec4A dagger_direction;
    FieldVec4A dagger_angles;
    FieldVec4A dagger_position;

    if (self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        switch (self->action_step)
        {
        case 0:
            if (!(battle_get_part_frame(&self->part_set) < 96.0f))
            {
                self->action_step++;
                BattleGeneralAttack* attack = new (1237, D_3E3418) BattleGeneralAttack;

                if (attack != 0)
                {
                    attack->target = self->target;
                    attack->unk338 = self;
                    static_cast<BattleEffectOwner&>(*attack).link_owner();
                    set_effect_origin(attack, 1, self->action);
                    const BattleState* battle = g_battle;
                    ground_position = self->position;
                    battle_sample_ground_height(battle->app->stage_holder->stage, &ground_position, (Battle265660Object3*)&ground_height);
                    ground_position.y = ground_height;
                    attack->position = ground_position;
                    attack->rotation = self->rotation;
                    set_indexed_data((CachedDescriptorF2520*)&ground_record, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
                    s32 shape = battle_get_indexed_entry(&ground_record, 0x20);
                    shape = battle_copy_aligned(shape, battle_get_indexed_entry(&ground_record, 0x21) - shape);
                    bool has_failed = 1;

                    if (shape != 0)
                    {
                        if (attack->load((void*)battle_get_indexed_entry(&ground_record, 0x1F), battle_get_indexed_entry(&ground_record, 0x21), shape, 1) &
                            0xFF)
                        {
                            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

                            if (slot >= 0)
                            {
                                attack->unk290 = 2;
                                has_failed = 0;
                                attack->unk294 = slot;
                                attack->hit_interval = 20.0f;
                                add_attack_window((Battle3C8390Object2*)attack, 4, 0.0f, 23.0f);
                            }
                        }
                    }

                    if (has_failed)
                    {
                        attack->destroy();
                        attack = 0;
                        FlushCache(0);
                    }
                }

                if (attack == 0)
                {
                    battle_show_debug_text(new (1283, D_3E3418) BattleDebugText, D_3E3420);
                }
            }

            break;
        case 1:
            if (!(battle_get_part_frame(&self->part_set) < 99.0f))
            {
                self->action_step++;
                LibTransform* hand_node = (LibTransform*)self->control_joint2;

                if (!hand_node->matrix_ready)
                {
                    hand_node->update_transform_matrix();
                }

                hand_position.x = hand_node->transform.m[0][3];
                hand_position.y = hand_node->transform.m[1][3];
                hand_position.z = hand_node->transform.m[2][3];
                hand_position.w = 1.0f;
                BattleActor* target_actor = self->target;
                LibTransform* target_node = (LibTransform*)target_actor->body_joint;

                if (!target_node->matrix_ready)
                {
                    target_node->update_transform_matrix();
                }

                target_position.x = target_node->transform.m[0][3];
                target_position.y = target_node->transform.m[1][3];
                target_position.z = target_node->transform.m[2][3];
                target_position.w = 1.0f;
                func_004E7600(&self->rotation, &aim);
                clear_vector((LibVector4*)&zero);
                float angle = battle_get_angle_between(&zero, &aim, 0) - 0.2617994f;
                float angle_step = 0.1308997f;
                speed.x = 50.0f;
                speed.y = -0.5f;
                speed.z = 42.0f;
                speed.w = 0.0f;
                set_indexed_data((CachedDescriptorF2520*)&dagger_record, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
                s32 shape_source = battle_get_indexed_entry(&dagger_record, 0x23);
                s32 shape_size = battle_get_indexed_entry(&dagger_record, 0x24) - shape_source;

                for (s32 i = 0; i < 5; i++)
                {
                    BattleGeneralFlightModel* dagger = new (1333, D_3E3418) BattleGeneralFlightModel;

                    if (dagger != 0)
                    {
                        dagger->target = target_actor;
                        dagger->unk338 = self;
                        static_cast<BattleEffectOwner&>(*dagger).link_owner();
                        set_effect_origin(dagger, 1, self->action);
                        set_skill_flight_homing(dagger, 0, 0, 0.0f);
                        get_skill_flight(dagger)->unk95 = 1;
                        dagger->unk298 = 1;
                        dagger->unk29c = 800.0f;
                        *(FieldVec4A*)dagger->unk460 = speed;
                        func_004E6CF0(angle, &sine_cosine);
                        clear_vector((LibVector4*)&dagger_direction);
                        dagger_direction.x = sine_cosine.unk08;
                        dagger_direction.z = sine_cosine.unk0c;
                        func_004EA000(&dagger_direction);
                        dagger_direction.y += 0.4f + 0.1f * i;
                        func_004EA000(&dagger_direction);
                        clear_vector((LibVector4*)&dagger_angles);
                        func_004E9850(&dagger_angles, &dagger_direction, 0.0f);
                        func_004E8EE0(&dagger->rotation, &dagger_angles);
                        dagger->direction = dagger_direction;
                        dagger->takes_rotation_direction = 0;
                        vu0_move_along_xyz(&dagger_position, &hand_position, &dagger_direction, 30.0f);
                        dagger->position = dagger_position;
                        s32 shape_data = battle_copy_aligned(shape_source, shape_size);
                        bool has_dagger_failed = 1;

                        if (shape_data != 0 && dagger->load((void*)battle_get_indexed_entry(&dagger_record, 0x22), shape_data, 1) & 0xFF)
                        {
                            s32 dagger_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, dagger, 1, 2);

                            if (dagger_slot >= 0)
                            {
                                get_skill_flight(dagger)->unk88 = 20.0f;
                                get_skill_flight(dagger)->unk99 = 1;
                                dagger->hit_mode = 2;
                                has_dagger_failed = 0;
                                dagger->unk290 = 2;
                                dagger->unk294 = dagger_slot;
                            }
                        }

                        if (has_dagger_failed)
                        {
                            dagger->destroy();
                            dagger = 0;
                            FlushCache(0);
                        }
                    }

                    if (dagger == 0)
                    {
                        battle_show_debug_text(new (1399, D_3E3418) BattleDebugText, D_3E3430);
                    }

                    angle += angle_step;
                }
            }

            break;
        }
    }
}

/**
 * @brief Get the distance between two places without their height.
 * @param from First place.
 * @param to Second place.
 * @return Distance on the ground.
 */
static inline float ground_distance(const FieldVec4A& from, const FieldVec4A& to)
{
    float x = to.x - from.x;
    float z = to.z - from.z;
    float distance = x * x + z * z;
    distance = ee_sqrt(distance);
    return distance;
}

/**
 * @brief Update the heavy attack: rush at the target in a straight line and jump back from the hit.
 *
 * If the button was pressed and the target was hit, Nel goes on with the nearest other opponent within 600 units.
 *
 * @param self Nel.
 */
void update_nel_rush_attack(BattleNelActor* self)
{
    s32 marker;
    FieldVec4A dash_position;
    FieldVec4A dash_direction;
    FieldVec4A direction;
    FieldVec4A own_position;
    FieldVec4A goal;
    FieldVec4A previous_position;
    FieldVec4A movement;
    FieldVec4A movement_angles;
    FieldVec4A saved_destination;
    FieldVec4A angles;
    FieldVec4A new_rotation;
    FieldVec4A search_center;
    FieldVec4A actor_position;
    FieldVec4A no_movement;

    if (self->action_counter2 == 0)
    {
        u8 step = self->action_step;

        if (step > 0 && step <= 3 && check_chain_input(self, 4, 0, 2) != 0)
        {
            self->action_counter2 = 1;
        }
    }

    switch (self->action_step)
    {
    case 0:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            set_motion_hold(&self->part_set, 1);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 52.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
            return;
        }

        break;
    case 2:
        if (is_motion_held(&self->part_set) != 0)
        {
            if (g_battle->status->phase >= 5)
            {
                set_motion_hold(&self->part_set, 0);
                resume_motion(&self->part_set);
                skip_motion_movement(&self->part_set);
                battle_set_part_frame(&self->part_set, 82.0f);
                self->action_step = 100;
                return;
            }

            set_motion_hold(&self->part_set, 0);
            resume_motion(&self->part_set);
            skip_motion_movement(&self->part_set);
            self->action_step++;
            self->has_hit_target = 0;
            self->has_hit = 0;

            s32 section;

            if (self->action == 6)
            {
                self->unk2f40 = 16.0f;
                self->unk2f44 = 20.0f;
                self->unk2f48 = 35.0f;
                section = 0;
            }
            else
            {
                self->unk2f40 = 32.0f;
                self->unk2f44 = 30.0f;
                self->unk2f48 = 58.0f;
                section = 1;
            }

            loop_motion_section(self, section, 2, 2, 0);
            create_dash_effect((Battle275090Object4*)self, 0);

            if (self->dash_effect == 0)
            {
                battle_show_debug_text(new (960, D_3E3418) BattleDebugText, D_3E3440);
            }

            BattleDashEffect* dash_effect = (BattleDashEffect*)self->dash_effect;

            if (dash_effect != 0)
            {
                dash_position = dash_effect->position;
                dash_direction = dash_effect->direction;
                dash_position.x += 30.0f * dash_direction.x;
                dash_position.z += 30.0f * dash_direction.z;
                dash_effect->position = dash_position;
                dash_direction.x *= 50.0f;
                dash_direction.y *= 50.0f;
                dash_direction.z *= 50.0f;
                *(FieldVec4A*)&dash_effect->offset_x = dash_direction;
                dash_effect->has_offset = 1;
                lib_scene_set_hidden(dash_effect->model, true);
                return;
            }
        }

        break;
    case 3:
        BattleDashEffect* hidden_dash_effect = (BattleDashEffect*)self->dash_effect;

        if (hidden_dash_effect != 0)
        {
            lib_scene_set_hidden(hidden_dash_effect->model, false);
        }

        self->action_step++;
    case 4:
        BattleActor* target_actor = self->target;
        func_004E7600(&self->rotation, &direction);
        own_position = self->position;
        goal = target_actor->position;
        float radius = target_actor->radius;
        float gap = self->radius + radius;
        goal.x -= direction.x * gap;
        float height = target_actor->height;
        goal.y -= 0.65f * height;
        goal.z -= direction.z * gap;
        turn_direction_by_yaw_pitch(&own_position, &goal, (Battle3AE190Object*)&direction, 0.034906585f, 0.0f);
        float portion = g_frame_ticks / self->unk2f40;
        float distance = ground_distance(own_position, goal);
        float rate;
        float speed = distance * portion;
        speed = ee_max(speed, self->unk2f44);
        speed = ee_min(speed, self->unk2f48);
        rate = 1.0f / (distance / speed);
        rate = ee_min(rate, 0.5f);
        previous_position = own_position;
        own_position.x += direction.x * speed;
        own_position.y += rate * (goal.y - own_position.y);
        own_position.z += direction.z * speed;
        BattleDashEffect* moving_dash_effect = (BattleDashEffect*)self->dash_effect;

        if (moving_dash_effect != 0)
        {
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->dash_effect_list, self->dash_effect_slot,
                                                     self->dash_effect_resource);

            if (is_loaded)
            {
                vu0_subtract_xyz(&movement, &own_position, &previous_position);
                func_004EA000(&movement);
                clear_vector((LibVector4*)&movement_angles);
                func_004E9850(&movement_angles, &movement, 0.0f);
                moving_dash_effect->direction = movement;
                moving_dash_effect->takes_rotation_direction = 0;
                func_004E8EE0(&moving_dash_effect->rotation, &movement_angles);
                movement.x *= 50.0f;
                movement.y *= 50.0f;
                movement.z *= 50.0f;
                *(FieldVec4A*)&moving_dash_effect->offset_x = movement;
                moving_dash_effect->has_offset = 1;
            }
        }

        self->target = 0;
        saved_destination = self->destination;
        self->destination = own_position;
        self->max_reach = 0;
        u8 is_reachable = find_reachable_place(self, &own_position, 1);
        self->target = target_actor;
        self->destination = saved_destination;

        if (is_reachable)
        {
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &direction, 0.0f);
            func_004E8EE0(&new_rotation, &angles);
            self->position = own_position;
            self->rotation = new_rotation;
            place_transform((LibTransform*)self->sound_emitter, &own_position);

            if (self->has_hit)
            {
                direction.x *= -5.0f;
                direction.y = -2.5f;
                direction.z *= -5.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, 0, 1);
                stop_motion_section_loop((ObjAE500*)self);
                battle_set_part_frame(&self->part_set, 65.0f);
                release_dash_effect(self);

                if (self->has_hit_target)
                {
                    self->has_hit_target = 0;
                    self->action_step++;
                }
                else
                {
                    self->action_step = 100;
                }

                self->has_hit = 0;
                return;
            }
        }
        else
        {
            direction.x *= -5.0f;
            direction.y = -2.5f;
            direction.z *= -5.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, 0, 1);
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame(&self->part_set, 65.0f);
            release_dash_effect(self);
            self->action_step = 100;
            return;
        }

        self->unk2f40 -= g_frame_ticks;

        if (self->unk2f40 <= 0.0f)
        {
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame(&self->part_set, 82.0f);
            release_dash_effect(self);
            self->action_step = 100;
            return;
        }

        break;
    case 5:
        if (self->action_counter2 != 0)
        {
            self->action_counter2 = 0;
            float nearest_distance;
            BattleActor* nearest = 0;
            nearest_distance = 500000.0f;
            float own_radius = self->radius;
            search_center = self->position;
            const BattleState* battle = g_battle;
            BattleActor* old_target = self->target;
            s32 side = get_actor_side(old_target);
            BattleCharacterManager* characters = battle->app->characters;

            for (s32 index = 0; index < 0xB; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && (side & 0xFF) == get_actor_side(actor) && actor != old_target && !battle_actor_is_down(actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    const FieldVec4A* position = &actor->position;
                    actor_position = *position;
                    float actor_distance = vector_distance(&search_center, &actor_position);
                    actor_distance -= (own_radius + actor->radius);

                    if (actor_distance < nearest_distance)
                    {
                        nearest_distance = actor_distance;
                        nearest = actor;
                    }
                }
            }

            if (nearest != 0 && nearest_distance <= 600.0f)
            {
                self->action = 4;
                self->target = nearest;

                if (func_0027F830((Battle277C90Object4*)self, (Battle277C90Object5*)nearest, 4) != 0)
                {
                    func_00278300(self, 0, 0);
                    clear_vector((LibVector4*)&no_movement);
                    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&no_movement, 0, 1);
                    self->action_step = 0;
                    float time = 0.033333335f * nearest_distance;
                    self->unk2f40 = ee_min(time, 30.0f);
                    self->unk2f44 = 25.0f;
                    self->unk2f48 = 35.0f;
                    return;
                }
            }
        }

        if (battle_part_is_finished(&self->part_set))
        {
            self->start_next_state();
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->start_next_state();
        }

        break;
    }
}

/**
 * @brief Update the attack against a crowd: at frame 36 create an attack on the ground below Nel's hand.
 * @param self Nel.
 */
void update_nel_crowd_attack(BattleNelActor* self)
{
    BattleIndexedData attack_record;
    FieldVec4A ground_position;
    s32 step = self->action_step;

    switch (step)
    {
    case 0:
        if (!(battle_get_part_frame(&self->part_set) < 36.0f))
        {
            self->action_step++;
        }

        break;
    case 1:
        self->action_step = step + 1;
        BattleGeneralAttack* attack = new (823, D_3E3418) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            set_effect_origin(attack, 1, self->action);
            LibTransform* hand_node = (LibTransform*)self->control_joint2;

            if (hand_node == 0)
            {
                func_115C20(833, D_3E3418, 0x18A88, 0, 0, 0, 0);
            }

            if (!hand_node->matrix_ready)
            {
                hand_node->update_transform_matrix();
            }

            ground_position.x = hand_node->transform.m[0][3];
            ground_position.y = hand_node->transform.m[1][3];
            ground_position.z = hand_node->transform.m[2][3];
            ground_position.w = 1.0f;
            ground_position.y = get_ground_height(&ground_position);
            attack->position = ground_position;
            attack->rotation = self->rotation;
            set_indexed_data((CachedDescriptorF2520*)&attack_record, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
            s32 shape_source = battle_get_indexed_entry(&attack_record, 0x25);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(&attack_record, 0x26) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(&attack_record, 0x24), battle_get_indexed_entry(&attack_record, 0x26), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->unk290 = 2;
                        has_failed = 0;
                        attack->unk294 = slot;
                        attack->hit_interval = 20.0f;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 2.0f, 14.0f);
                        resident_sound_play_at(g_sound, 382, self->sound_emitter, 0, 0, 0x7F, 0);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        if (attack == 0)
        {
            battle_show_debug_text(new (875, D_3E3418) BattleDebugText, D_3E3420);
        }

        break;
    }
}

/**
 * @brief Update the attack in which Nel rises into the air and dives at the target. The dive ends with a hit, an obstacle or its time.
 * @param self Nel.
 */
void update_nel_dive_attack(BattleNelActor* self)
{
    s32 marker;
    s32 rise_marker;
    BattleIndexedData effect_record;
    FieldVec4A rise_position;
    FieldVec4A rise_direction;
    FieldVec4A saved_destination;
    FieldVec4A dive_direction;
    FieldVec4A dive_position;
    FieldVec4A goal;
    FieldVec4A old_destination;
    FieldVec4A angles;
    FieldVec4A new_rotation;

    switch (self->action_step)
    {
    case 0:
        BattleEffect* effect = new (594, D_3E3418) BattleEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            set_effect_origin(effect, 1, self->action);
            effect->position = self->position;
            effect->rotation = self->rotation;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->model->linked = (LibEntryManager*)self->model;
            set_indexed_data((CachedDescriptorF2520*)&effect_record, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(&effect_record, 0x1D), battle_get_indexed_entry(&effect_record, 0x1E), 0, 0) & 0xFF)
            {
                Battle243E90Object3* effects = get_effect_manager();
                s32 slot = battle_add_effect(effects, effect, 1, 4);

                if (slot >= 0)
                {
                    set_motion_hold(&effect->part_set, 1);
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->unk298 = 3;
                    has_failed = 0;
                    effect->unk29c = 0.0f;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->attack_effect.pool = 4;
                    self->attack_effect.slot = slot;
                    self->attack_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->attack_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (634, D_3E3418) BattleDebugText, D_3E3480);
        }

        self->action_step++;
        break;
    case 1:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 2:
        rise_position = self->position;
        func_004E7600(&self->rotation, &rise_direction);
        rise_position.x -= rise_direction.x * g_frame_ticks;
        rise_position.y -= 15.0f * g_frame_ticks;
        rise_position.z -= rise_direction.z * g_frame_ticks;
        BattleActor* target_actor = self->target;
        self->target = 0;
        saved_destination = self->destination;
        self->destination = rise_position;
        self->max_reach = 0.0f;
        u8 can_rise = find_reachable_place(self, &rise_position, 1);
        self->target = target_actor;
        self->destination = saved_destination;

        if (can_rise)
        {
            self->position = rise_position;
            place_transform((LibTransform*)self->sound_emitter, &rise_position);

            if (get_motion_marker(&self->part_set, (float*)&rise_marker))
            {
                set_motion_repeat(&self->part_set, 1);
                self->action_step++;
                return;
            }
        }
        else
        {
            battle_set_part_frame(&self->part_set, 20.0f);
            set_motion_repeat(&self->part_set, 1);
            self->action_step++;
            return;
        }

        break;
    case 3:
        BattleActor* dive_target = self->target;
        func_004E7600(&self->rotation, &dive_direction);
        dive_position = self->position;
        goal = dive_target->position;
        float target_radius = dive_target->radius;
        float gap = 25.0f + (self->radius + target_radius);
        goal.x -= dive_direction.x * gap;
        float height = dive_target->height;
        goal.y -= 0.1f * height;
        goal.z -= dive_direction.z * gap;
        turn_direction_by_yaw_pitch(&dive_position, &goal, (Battle3AE190Object*)&dive_direction, 0.03926991f, 0.0f);
        float rate = g_frame_ticks / self->unk2f40;
        float offset_x = goal.x - dive_position.x;
        float offset_z = goal.z - dive_position.z;
        float distance = offset_x * offset_x + offset_z * offset_z;
        distance = ee_sqrt(distance);
        float height_rate;
        float step = distance * rate;
        step = ee_max(step, self->unk2f44);
        step = ee_min(step, self->unk2f48);
        step *= g_frame_ticks;
        height_rate = 1.0f / (distance / step);
        height_rate = ee_min(height_rate, 0.5f);
        dive_position.x += dive_direction.x * step;
        dive_position.y += height_rate * (goal.y - dive_position.y);
        dive_position.z += dive_direction.z * step;
        self->target = 0;
        old_destination = self->destination;
        self->destination = dive_position;
        self->max_reach = 0.0f;
        u8 can_dive = find_reachable_place(self, &dive_position, 1);
        self->target = dive_target;
        bool has_ended = 0;
        self->destination = old_destination;

        if (can_dive)
        {
            clear_vector((LibVector4*)&angles);
            func_004E9850(&angles, &dive_direction, 0.0f);
            func_004E8EE0(&new_rotation, &angles);
            self->position = dive_position;
            self->rotation = new_rotation;
            place_transform((LibTransform*)self->sound_emitter, &dive_position);

            if (test_attack_hits((Battle2916B0Object4*)self))
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }

        float time_left = self->unk2f40 - g_frame_ticks;
        self->unk2f40 = time_left;

        if (time_left <= 0.0f)
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            stop_motion_section_loop((ObjAE500*)self);
            set_motion_repeat(&self->part_set, 0);
            battle_set_part_frame(&self->part_set, 29.0f);
            BattleEffect* effect = self->attack_effect.object;

            if (effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack_effect.pool, self->attack_effect.slot,
                                                         self->attack_effect.serial);

                if (is_loaded)
                {
                    set_motion_hold(&effect->part_set, 0);
                    resume_motion(&effect->part_set);
                    effect->is_fading = 1;
                    effect->fade_rate = 0.035714287f;
                }

                self->attack_effect.object = 0;
                self->attack_effect.pool = -1;
                self->attack_effect.slot = -1;
                self->attack_effect.serial = -1;
            }

            self->action_step++;
        }

        break;
    }
}

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust.
 * @param self Nel.
 */
void update_nel_long_light_attack(BattleNelActor* self)
{
    FieldVec4A movement;
    s32 marker;

    switch (self->action_step)
    {
    case 0:
        if (!get_motion_marker(&self->part_set, (float*)&marker))
        {
            return;
        }

        self->action_step++;
        func_004E7600(&self->rotation, &movement);
        movement.y = 0.0f;
        movement.x *= 40.0f;
        movement.z *= 40.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&movement, 0, 1);
        battle_set_part_frame(&self->part_set, 26.0f);
        return;
    case 1:
        if (battle_get_part_frame(&self->part_set) <= 50.0f)
        {
            func_003B7F70((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->position, 2, self->radius);
            return;
        }

        self->action_step++;
        break;
    }
}

/**
 * @brief Change to the attack against a crowd when three or more opponents are within 350 units.
 * @param self Nel.
 * @return 1 if the attack was started.
 */
s32 start_nel_crowd_attack(BattleNelActor* self)
{
    s32 near_count = 0;
    s32 i;
    FieldVec4A center = self->position;
    u8 side = get_actor_side(self->target);
    BattleCharacterManager* characters = g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && side == get_actor_side(actor) && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
            is_actor_in_range(&center, actor, 350.0f))
        {
            near_count++;
        }
    }

    if (near_count >= 3)
    {
        self->action = 5;
        func_0027F830((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, 5);
        return 1;
    }

    return 0;
}

/**
 * @brief Update the light attack at close range. The second blow pushes more, and after a hit the button starts a rush at the nearest other opponent.
 * @param self Nel.
 *
 * TODO: My guess is that the byte set before the second blow is the chance to knock the target down.
 */
void update_nel_short_light_attack(BattleNelActor* self)
{
    FieldVec4A own_position;
    FieldVec4A actor_position;
    FieldVec4A saved_destination;
    FieldVec4A place;
    FieldVec4A direction;

    switch (self->action_step)
    {
    case 0:
        if (start_nel_crowd_attack(self) == 0)
        {
            self->has_hit_target = 0;
            self->has_hit = 0;
            BattleActionData* attack_data = self->action_data[self->action];
            attack_data->down_chance = 0;
            attack_data->knockback_forward = 0xC;
            attack_data->knockback_up = 0x23;
            self->action_step++;
        }

        break;
    case 1:
        if (self->action_counter2 == 0 && check_chain_input(self, 6, 0, 2) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&self->part_set) < 30.0f))
        {
            BattleActionData* second_attack_data = self->action_data[self->action];
            second_attack_data->down_chance = 0xFF;
            second_attack_data->knockback_forward = 50;
            second_attack_data->knockback_up = 20;
            self->action_step++;
            return;
        }

        break;
    default:
        if (self->action_counter2 == 0 && check_chain_input(self, 6, 0, 2) != 0)
        {
            self->action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&self->part_set) < 50.0f))
        {
            self->action_step++;

            if (self->has_hit_target != 0 && self->action_counter2 != 0)
            {
                BattleActor* nearest = 0;
                float nearest_distance = 500000.0f;
                const BattleState* battle = g_battle;
                float own_radius = self->radius;
                own_position = self->position;
                BattleActor* old_target = self->target;
                s32 side = get_actor_side(old_target);
                BattleCharacterManager* characters = battle->app->characters;
                s32 index = 0;

                while (index < 0xB)
                {
                    BattleActor* actor = characters->actors[index];

                    if (actor != 0 && (side & 0xFF) == get_actor_side(actor) && actor != old_target && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor))
                    {
                        actor_position = actor->position;
                        float distance = vector_distance(&own_position, &actor_position);
                        distance -= own_radius + actor->radius;

                        if (distance < nearest_distance)
                        {
                            nearest_distance = distance;
                            nearest = actor;
                        }
                    }

                    index++;
                }

                if (nearest_distance <= 600.0f &&
                    can_pay_attack_fury((Battle290590Object3*)self, 6, 0, 0, roll_attack_effects((Battle274A90Object3*)self, 6, 0)) != 0)
                {
                    self->action = 6;
                    self->target = nearest;
                    self->begin_attack();
                    skip_motion_movement(&self->part_set);
                    battle_set_part_frame(&self->part_set, 58.0f);
                    func_00278300(self, 1, 0);
                    self->has_hit_target = 0;
                    self->has_hit = 0;
                    set_motion_hold(&self->part_set, 1);
                    self->action_step = 2;
                    self->action_counter2 = 0;
                    self->unk2f40 = 16.0f;
                    self->unk2f44 = 20.0f;
                    self->unk2f48 = 35.0f;
                    BattleActor* new_target = self->target;
                    self->target = 0;
                    saved_destination = self->destination;
                    place = self->position;
                    place.y -= 150.0f;
                    self->destination = place;
                    self->max_reach = 0.0f;

                    if (find_reachable_place(self, &place, 1) & 0xFF)
                    {
                        self->position = place;
                        place_transform((LibTransform*)self->sound_emitter, &place);
                    }

                    func_004E7600(&self->rotation, &direction);
                    place = self->position;
                    place.x += 50.0f * direction.x;
                    place.z += 50.0f * direction.z;
                    self->destination = place;
                    self->max_reach = 0.0f;

                    if (find_reachable_place(self, &place, 1) & 0xFF)
                    {
                        self->position = place;
                        place_transform((LibTransform*)self->sound_emitter, &place);
                    }

                    self->target = new_target;
                    self->destination = saved_destination;
                    battle_actor_turn_to_actor(self, nearest, 0.1f);
                }
            }
        }

        break;
    }
}

/** @brief Update the attack Nel is using, unless the player cancels it into an ability. */
void BattleNelActor::update_attack()
{
    BattleNelActor* self = this;
    u8 action = self->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)self, 4) != 0)
    {
        self->can_cancel = 1;
        return;
    }

    switch (self->action)
    {
    case 0xC:
        update_dash_attack(self, 28.0f);
        break;
    case 0:
        update_nel_short_light_attack(self);
        break;
    case 1:
        if (self->action_step == 0 && start_nel_crowd_attack(self) == 0)
        {
            self->action_step++;
        }

        break;
    case 0xD:
        update_nel_dagger_throw(self);
        break;
    case 5:
        update_nel_crowd_attack(self);
        break;
    case 2:
        update_nel_long_light_attack(self);
        break;
    case 4:
        update_nel_dive_attack(self);
        break;
    case 6:
    case 8:
        update_nel_rush_attack(self);
        return;
    }

    self->BattlePlayerActor::update_attack();
}

struct N57Owner600text_002CF600
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x57C];
    u32 unk600;
};

/**
 * @brief Stop the running ability when Nel is hurt, pushed or disabled or its button is used to cancel, and end the effect of an attack.
 * @param self Nel.
 * @param state New state.
 * @param previous_state State she leaves.
 */
void change_nel_state(BattleNelActor* self, u8 state, s32 previous_state)
{
    if (self->ability_active != 0)
    {
        u32 new_state = state & 0xFF;

        if (new_state - 6 > 1 && new_state != 0x10)
        {
            if (self->cancel_buttons != 0 && new_state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 ability = self->ability;

            switch (ability)
            {
            case 0x3F:
                stop_fugasumi(self);
                break;
            case 0x40:
                stop_shisentou(self);
                break;
            case 0x42:
                cancel_raikouha(self);
                break;
            case 0x43:
                if (g_battle->status->phase <= 5)
                {
                    BattleFujinEffect* fujin = self->fujin_effect.object;

                    if (fujin != 0 && fujin->has_started == 0)
                    {
                        fujin->state = 2;
                        fujin->advances_motion = 0;
                    }
                }

                break;
            case 0x47:
                stop_splitting_sky(self);
                break;
            case 0x48:
                stop_uraouka_sakkou(self);
                break;
            case 0x41:
            case 0x44:
            case 0x45:
            case 0x46:
                if (g_battle->status->phase <= 5)
                {
                    BattleEffect* effect = self->ability_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->ability_effect.is_registered();

                        if (is_loaded != 0)
                        {
                            effect->is_fading = 1;
                            effect->fade_rate = 0.035714287f;
                        }

                        self->ability_effect.object = 0;
                        self->ability_effect.pool = -1;
                        self->ability_effect.slot = -1;
                        self->ability_effect.serial = -1;
                    }
                }
                else
                {
                    self->ability_effect.object = 0;
                }

            default:
                self->ability_active = 0;
                void* sequencer = self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }

    if ((previous_state & 0xFF) == 5)
    {
        BattleEffect* attack_effect = self->attack_effect.object;

        if (attack_effect != 0)
        {
            bool is_attack_effect_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack_effect.pool,
                                                                   self->attack_effect.slot, self->attack_effect.serial);

            if (is_attack_effect_loaded != 0)
            {
                set_motion_hold(&attack_effect->part_set, 0);
                resume_motion(&attack_effect->part_set);
                attack_effect->is_fading = 1;
                attack_effect->fade_rate = 0.035714287f;
            }

            self->attack_effect.object = 0;
            self->attack_effect.pool = -1;
            self->attack_effect.slot = -1;
            self->attack_effect.serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, state, previous_state);
}

extern u8 D_15BDD0[];

/**
 * @brief Update Nel, and end the abilities that go on by themselves: the whirlwind, the lightning and the flying blade.
 */
void BattleNelActor::update()
{
    bool has_ended;

    if (flag546 != 0 && (this->BattlePlayerActor::update(), (g_battle->status->pause_flags & 0x13) == 0) && ability_active != 0)
    {
        switch (ability)
        {
        case 0x43:
            update_active_fujin(this);
            return;
        case 0x42:
            float elapsed = unk2f40;

            if (!(elapsed < 0.0f))
            {
                float time = elapsed;
                time += g_frame_ticks;

                if (!(time < raikouha_duration))
                {
                    ability_active = 0;
                    unkcda = 0;
                }

                unk2f40 = time;
                return;
            }

            break;
        case 0x45:
            BattleEffect* kokuyousen = (BattleEffect*)kokuyousen_effect;
            has_ended = 1;

            if (kokuyousen != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, kokuyousen_effect_pool, kokuyousen_effect_slot,
                                                         kokuyousen_effect_serial);

                if (is_loaded && kokuyousen->is_finished == 0)
                {
                    has_ended = 0;
                }
            }

            if (has_ended)
            {
                ability_active = 0;
                unkcda = 0;
            }

            break;
        }
    }
}

struct Battle2CF9D0Object
{
    s32 unk00;
    u8 unk04[0x2E9C];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
    u8 unk2f00[0x8];
    s32 unk2f08;
    u8 unk2f0c[0x8];
    s32 unk2f14;
};

/**
 * @brief Construct Nel without any skill effects.
 * @param self Memory of the actor.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002DB370(Battle2CF9D0Object* self)
{
    func_002826F0((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15BDD0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2efc = 0;
    self->unk2f08 = 0;
    self->unk2f14 = 0;
    return self;
}
