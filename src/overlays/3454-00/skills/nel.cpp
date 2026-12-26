#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/fugasumi.h"
#include "overlays/3454-00/skills/fujin.h"
#include "overlays/3454-00/skills/kokuyousen.h"
#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/skills/shisentou.h"
#include "overlays/3454-00/skills/uraouka_sakkou.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;
class LibTransform;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

class Battle274A90Object3;
struct Battle275090Object4;
struct Battle290590Object3;
struct Battle2916B0Object4;
struct Battle2CDCA0Object2;
struct BattleEffect;
struct Battle2CEFE0Object2;
struct ObjAE500;

/**
 * @brief Note that the attack has hit somebody, and whether it was the target.
 * @param target_actor Actor that was hit.
 * @param unused Unused here.
 * @param unused2 Unused here.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void BattleNelActor::record_nel_damage_dealt(void* target_actor, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    has_hit = 1;

    if ((s32)target_actor == (s32)target)
    {
        has_hit_target = 1;
    }

    record_failed_player_hit((BattleActor*)target_actor, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/** @brief Update the ability Nel is using, unless the player cancels it into another one. */
void BattleNelActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x3F:
            update_fugasumi_skill();
            return;
        case 0x40:
            update_shisentou_skill();
            return;
        case 0x41:
            update_shadow_wave_skill();
            return;
        case 0x42:
            update_raikouha_skill();
            return;
        case 0x43:
            update_fujin_skill();
            return;
        case 0x44:
            update_touga_skill();
            return;
        case 0x45:
            update_kokuyousen_skill();
            return;
        case 70:
            update_kyoumensatsu_skill();
            return;
        case 0x47:
            update_splitting_sky_skill();
            return;
        case 0x48:
            update_uraouka_sakkou_skill();
            break;
        }
    }
}

struct Battle2CD5C0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
    u8 unk1de[0xD5];
    s8 unk2b3;
};

/**
 * @brief Stop what is left of Nel's earlier skills: the sounds, the lightning, the whirlwind and the flying blade.
 */
void BattleNelActor::stop_nel_skill_effects()
{
    ability_active = 0;
    has_placed_object = 0;
    release_sequencer(3);

    Battle2CD5C0Object* raikouha = (Battle2CD5C0Object*)raikouha_effect.object;

    if (raikouha != 0)
    {
        bool is_raikouha_loaded = raikouha_effect.is_registered();

        if (is_raikouha_loaded != 0)
        {
            raikouha->unk2b3 = 0;
            raikouha->unk1dd = 1;
        }

        raikouha_effect.clear();
    }

    BattleFujinEffect* fujin = fujin_effect.object;

    if (fujin != 0)
    {
        bool is_fujin_loaded =
            fujin_effect.is_registered();

        if (is_fujin_loaded != 0)
        {
            fujin->is_fading = 1;
            fujin->fade_rate = 0.035714287f;
            fujin->releases_itself = 1;
        }

        fujin_effect.clear();
    }

    BattleEffect* kokuyousen = (BattleEffect*)kokuyousen_effect.object;

    if (kokuyousen != 0)
    {
        bool is_kokuyousen_loaded = kokuyousen_effect.is_registered();

        if (is_kokuyousen_loaded != 0)
        {
            kokuyousen->is_fading = 1;
            kokuyousen->fade_rate = 0.035714287f;
        }

        kokuyousen_effect.clear();
    }
}

struct Battle2CD730Object12
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Battle2CD730Object9
{
    u8 unk00[0xC];
};

struct Battle2CD730Object10
{
    u8 unk00[0x8];
};

static inline void set_origin(BattleGeneralFlightModel* object, s32 kind, s32 index)
{
    object->set_attack(kind, index);
}

/** @brief Update the attack in which Nel hits the ground around her and throws three objects in a fan. */
void BattleNelActor::update_nel_dagger_throw()
{
    float angle;
    s32 shape_size;
    bool has_failed;
    float ground_height;
    Battle2CD730Object9 ground_attack_data;
    Battle2CD730Object10 dagger_data;

    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 96.0f))
            {
                action_step++;
                BattleAttackSettings settings;
                set_indexed_data((CachedDescriptorF2520*)&ground_attack_data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[battle_slot]));
                settings.data = (BattleIndexedData*)&ground_attack_data;
                settings.model_entry = 31;
                settings.animation_entry = 33;
                settings.shape_entry = 32;
                BattleState* battle = g_battle;
                FieldVec4A ground_position;
                ground_position = position;
                battle->app->stage_holder->stage->sample_ground_height(&ground_position, (Battle265660Object3*)&ground_height);
                settings.position = &ground_position;
                settings.attacker = this;
                settings.rotation = &rotation;
                ground_position.y = ground_height;
                settings.target = target;
                settings.attack_kind = 1;
                settings.attack_index = action;
                settings.hit_interval = 20.0f;
                BattleGeneralAttack* ground_attack = create_attack_from_settings(&settings);

                if (ground_attack != 0)
                {
                    ground_attack->add_window((s8)4, (float)0.0f, (float)23.0f);
                }
            }

            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 99.0f))
            {
                action_step++;
                LibTransform* hand_node = (LibTransform*)control_joint2;

                if (hand_node->matrix_ready == 0)
                {
                    hand_node->update_transform_matrix();
                }

                FieldVec4A hand_position;
                hand_position.x = hand_node->transform.m[0][3];
                hand_position.y = hand_node->transform.m[1][3];
                hand_position.z = hand_node->transform.m[2][3];
                hand_position.w = 1.0f;
                BattleActor* target_actor = target;
                LibTransform* target_node = (LibTransform*)target_actor->body_joint;

                if (target_node->matrix_ready == 0)
                {
                    target_node->update_transform_matrix();
                }

                Battle2CD730Object12 aim;
                aim.unk10 = target_node->transform.m[0][3];
                aim.unk14 = target_node->transform.m[1][3];
                aim.unk18 = target_node->transform.m[2][3];
                aim.unk1c = 1.0f;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&aim);
                FieldVec4A zero;
                clear_vector((LibVector4*)&zero);
                float yaw = battle_get_angle_between(&zero, (FieldVec4A*)&aim, (u8)0);
                float angle_step = 0.2617994f;
                angle = yaw - angle_step;
                FieldVec4A speed_settings;
                speed_settings.x = 50.0f;
                speed_settings.y = -0.5f;
                speed_settings.z = 42.0f;
                speed_settings.w = 0.0f;
                set_indexed_data((CachedDescriptorF2520*)&dagger_data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[battle_slot]));
                s32 shape_source = battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x23);
                shape_size = battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x24) - shape_source;
                s32 index = 0;

                while (index < 3)
                {
                    BattleGeneralFlightModel* dagger = new (0) BattleGeneralFlightModel;

                    if (dagger != 0)
                    {
                        dagger->set_actors(target_actor, this);
                        set_origin(dagger, 1, action);
                        dagger->set_homing(0, 0, 0.0f);
                        dagger->deletes_itself = 1;
                        dagger->end_mode = 1;
                        dagger->end_limit = 800.0f;
                        dagger->speed = speed_settings;
                        Battle2B17D0Object5 sine_cosine;
                        lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_cosine);
                        FieldVec4A dagger_direction;
                        clear_vector((LibVector4*)&dagger_direction);
                        dagger_direction.x = sine_cosine.unk08;
                        dagger_direction.z = sine_cosine.unk0c;
                        lib_normalize_vector3((float*)&dagger_direction);
                        dagger_direction.y += 0.4f + 0.1f * index;
                        lib_normalize_vector3((float*)&dagger_direction);
                        FieldVec4A dagger_angles;
                        clear_vector((LibVector4*)&dagger_angles);
                        lib_direction_angles_xz((LibVector4*)&dagger_angles, (const LibVector4*)&dagger_direction, 0.0f);
                        lib_quaternion_from_euler((FieldVec4B*)&dagger->rotation, (const float*)&dagger_angles);
                        dagger->direction = dagger_direction;
                        dagger->takes_rotation_direction = 0;
                        FieldVec4A dagger_position;
                        vu0_move_along_xyz(&dagger_position, &hand_position, &dagger_direction, 30.0f);
                        dagger->position = dagger_position;
                        s32 shape_data = battle_copy_aligned(shape_source, shape_size);
                        has_failed = 1;

                        if (shape_data != 0 && dagger->load((void*)battle_get_indexed_entry((BattleIndexedData*)&dagger_data, (s32)0x22), shape_data, 1) & 0xFF)
                        {
                            s32 effect_slot = g_battle->app->effects->add(dagger, (s32)1, (s32)2);

                            if (effect_slot >= 0)
                            {
                                dagger->hit_line_radius = 20.0f;
                                dagger->hits_along_path = 1;
                                dagger->hit_mode = 2;
                                has_failed = 0;
                                dagger->pool = 2;
                                dagger->slot = effect_slot;
                            }
                        }

                        if (has_failed)
                        {
                            dagger->destroy();
                            FlushCache(0);
                        }
                    }

                    index++;
                    angle += angle_step;
                }
            }

            break;
        }
    }
}

struct Battle2CDCA0Object2
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[544];
    FieldVec4A unk2b0;
    u8 unk2c0[0xE2];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
};

static inline float divide(float value, float divisor)
{
    return divisor != 0.0f ? value / divisor : 0.0f;
}

static inline float radius_of(const BattleActor* target)
{
    return target->radius;
}

static inline float height_of(const BattleActor* target)
{
    return target->height;
}

static inline float ground_distance(const FieldVec4A& from, const FieldVec4A& to)
{
    float x = to.x - from.x;
    float z = to.z - from.z;
    float distance = x * x + z * z;
    distance = ee_sqrt(distance);
    return distance;
}

static inline bool is_same(u8 left, u8 right)
{
    return left == right;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Update the heavy attack: rush at the target in a straight line and jump back from the hit.
 *
 * If the button was pressed and the target was hit, Nel goes on with the nearest other opponent within 600 units.
 *
 */
void BattleNelActor::update_nel_rush_attack()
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

    if (action_counter2 == 0)
    {
        u8 step = action_step;

        if (step > 0 && step <= 3 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)4, (s32)0, (s32)2) != 0)
        {
            action_counter2 = 1;
        }
    }

    switch (action_step)
    {
    case 0:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_hold(&part_set, (u8)1);
            action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 52.0f))
        {
            turn_to_actor(target, (float)0.2f);
            action_step++;
            return;
        }

        break;
    case 2:
        if (is_motion_held(&part_set) != 0)
        {
            if (g_battle->status->phase >= 5)
            {
                set_motion_hold(&part_set, (u8)0);
                resume_motion(&part_set);
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, (float)82.0f);
                action_step = 100;
                return;
            }

            set_motion_hold(&part_set, (u8)0);
            resume_motion(&part_set);
            skip_motion_movement(&part_set);
            action_step++;
            has_hit_target = 0;
            has_hit = 0;

            s32 section;

            if (action == 6)
            {
                unk2f40 = 16.0f;
                unk2f44 = 20.0f;
                unk2f48 = 35.0f;
                section = 0;
            }
            else
            {
                unk2f40 = 32.0f;
                unk2f44 = 30.0f;
                unk2f48 = 58.0f;
                section = 1;
            }

            loop_motion_section(section, 2, 2, 0);
            create_dash_effect((Battle275090Object4*)this, 0);
            Battle2CDCA0Object2* dash_effect = (Battle2CDCA0Object2*)this->dash_effect.object;

            if (dash_effect != 0)
            {
                dash_position = dash_effect->unk60;
                dash_direction = dash_effect->unk2b0;
                dash_position.x += 30.0f * dash_direction.x;
                dash_position.z += 30.0f * dash_direction.z;
                dash_effect->unk60 = dash_position;
                dash_direction.x *= 50.0f;
                dash_direction.y *= 50.0f;
                dash_direction.z *= 50.0f;
                dash_effect->unk460 = dash_direction;
                dash_effect->unk475 = 1;
                lib_scene_set_hidden(dash_effect->unk50, true);
                return;
            }
        }

        break;
    case 3:
        Battle2CDCA0Object2* hidden_dash_effect = (Battle2CDCA0Object2*)this->dash_effect.object;

        if (hidden_dash_effect != 0)
        {
            lib_scene_set_hidden(hidden_dash_effect->unk50, false);
        }

        action_step++;
    case 4:
        BattleActor* target_actor = target;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
        own_position = this->position;
        goal = target_actor->position;
        float radius = target_actor->radius;
        float gap = this->radius + radius;
        goal.x -= direction.x * gap;
        float height = target_actor->height;
        goal.y -= 0.65f * height;
        goal.z -= direction.z * gap;
        turn_direction_by_yaw_pitch(&own_position, &goal, (FieldVec4A*)&direction, (float)0.034906585f, (float)0.0f);
        float portion = g_frame_ticks / unk2f40;
        float distance = ground_distance(own_position, goal);
        float rate;
        float speed = distance * portion;
        speed = ee_max(speed, unk2f44 * g_frame_ticks);
        speed = ee_min(speed, unk2f48 * g_frame_ticks);
        rate = divide(1.0f, divide(distance, speed));
        rate = ee_min(rate, 0.5f);
        previous_position = own_position;
        own_position.x += direction.x * speed;
        own_position.y += rate * (goal.y - own_position.y);
        own_position.z += direction.z * speed;
        Battle2CDCA0Object2* moving_dash_effect = (Battle2CDCA0Object2*)this->dash_effect.object;

        if (moving_dash_effect != 0)
        {
            bool is_loaded = this->dash_effect.is_registered();

            if (is_loaded)
            {
                vu0_subtract_xyz(&movement, &own_position, &previous_position);
                lib_normalize_vector3((float*)&movement);
                clear_vector((LibVector4*)&movement_angles);
                lib_direction_angles_xz((LibVector4*)&movement_angles, (const LibVector4*)&movement, 0.0f);
                moving_dash_effect->unk2b0 = movement;
                moving_dash_effect->unk3a2 = 0;
                lib_quaternion_from_euler((FieldVec4B*)moving_dash_effect->unk90, (const float*)&movement_angles);
                movement.x *= 50.0f;
                movement.y *= 50.0f;
                movement.z *= 50.0f;
                moving_dash_effect->unk460 = movement;
                moving_dash_effect->unk475 = 1;
            }
        }

        target = 0;
        saved_destination = destination;
        destination = own_position;
        max_reach = 0.0f;
        u8 is_reachable = find_reachable_place(&own_position, 1);
        target = target_actor;
        destination = saved_destination;

        if (is_reachable)
        {
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&new_rotation, (const float*)&angles);
            this->position = own_position;
            rotation = new_rotation;
            LibTransform* model = sound_emitter;
            model->set_translation_vector((const LibVector4*)&own_position);
            model->update_transform_matrix();
            model->unk20e_0 = 1;
            model->unk20e_1 = 0;
            ee_transpose_matrix(&model->transposed_transform, &model->transform);

            if (has_hit)
            {
                direction.x *= -5.0f;
                direction.y = -2.5f;
                direction.z *= -5.0f;
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&direction, (s32)0, (s32)1);
                stop_motion_section_loop((ObjAE500*)this);
                battle_set_part_frame(&part_set, (float)65.0f);
                release_dash_effect();

                if (has_hit_target)
                {
                    has_hit_target = 0;
                    action_step++;
                }
                else
                {
                    action_step = 100;
                }

                has_hit = 0;
                return;
            }
        }
        else
        {
            direction.x *= -5.0f;
            direction.y = -2.5f;
            direction.z *= -5.0f;
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&direction, (s32)0, (s32)1);
            stop_motion_section_loop((ObjAE500*)this);
            battle_set_part_frame(&part_set, (float)65.0f);
            release_dash_effect();
            action_step = 100;
            return;
        }

        unk2f40 -= g_frame_ticks;

        if (unk2f40 <= 0.0f)
        {
            stop_motion_section_loop((ObjAE500*)this);
            battle_set_part_frame(&part_set, (float)82.0f);
            release_dash_effect();
            action_step = 100;
            return;
        }

        break;
    case 5:
        if (action_counter2 != 0)
        {
            action_counter2 = 0;
            float nearest_distance;
            float own_radius = this->radius;
            BattleActor* nearest = 0;
            nearest_distance = 500000.0f;
            search_center = this->position;
            BattleActor* old_target = target;
            s32 side = battle_get_side(old_target, this) & 0xFF;
            BattleCharacterManager* characters = g_battle->app->characters;

            for (s32 index = 0; index < 0xB; index++)
            {
                BattleActor* actor = characters->actors[index];

                if (actor != 0 && (side & 0xFF) == battle_get_side(actor, this) && actor != old_target && !actor->is_down() &&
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
                action = 4;
                target = nearest;

                if (func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)nearest, (s32)4) != 0)
                {
                    ((BattleEffectBody*)this)->func_002709E0((s32)0, (s32)0);
                    clear_vector((LibVector4*)&no_movement);
                    knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&no_movement, (s32)0, (s32)1);
                    action_step = 0;
                    float time = 0.033333335f * nearest_distance;
                    unk2f40 = ee_min(time, 30.0f);
                    unk2f44 = 25.0f;
                    unk2f48 = 35.0f;
                    return;
                }
            }
        }

        if (battle_part_is_finished(&part_set))
        {
            start_next_state();
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            start_next_state();
        }

        break;
    }
}
#pragma pop

struct Battle2CE680Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Update the attack against a crowd: at frame 36 create an attack on the ground below Nel's hand.
 */
void BattleNelActor::update_nel_crowd_attack()
{
    Battle2CE680Object4 attack_data;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 36.0f))
        {
            action_step++;
        }

        break;
    case 1:
    {
        action_step = step + 1;
        BattleAttackSettings settings;
        set_indexed_data((CachedDescriptorF2520*)&attack_data, (BattleIndexedDataBlock*)g_battle->app->characters->files[battle_slot]);
        settings.data = (BattleIndexedData*)&attack_data;
        settings.model_entry = 36;
        settings.animation_entry = 38;
        settings.shape_entry = 37;
        LibTransform* hand_node = (LibTransform*)control_joint2;

        if (!hand_node->matrix_ready)
        {
            hand_node->update_transform_matrix();
        }

        FieldVec4A ground_position;
        ground_position.x = hand_node->transform.m[0][3];
        ground_position.y = hand_node->transform.m[1][3];
        ground_position.z = hand_node->transform.m[2][3];
        ground_position.w = 1.0f;
        ground_position.y = get_ground_height(&ground_position);
        settings.position = &ground_position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 20.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->add_window(4, 2.0f, 14.0f);
            resident_sound_play_at(g_sound, 440, sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }
    }
}

struct Battle2CE840Object6
{
    u8 unk00[0x8];
};

/**
 * @brief Update the attack in which Nel rises into the air and dives at the target. The dive ends with a hit, an obstacle or its time.
 */
void BattleNelActor::update_nel_dive_attack()
{
    s32 marker;
    s32 rise_marker;
    Battle2CE840Object6 effect_data;

    switch (action_step)
    {
    case 0:
    {
        set_indexed_data((CachedDescriptorF2520*)&effect_data, (BattleIndexedDataBlock*)(void*)g_battle->app->characters->files[battle_slot]);
        BattleEffectSettings settings;
        settings.data = (BattleIndexedData*)&effect_data;
        settings.model_entry = 29;
        settings.animation_entry = 30;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = target;
        BattleEffect* effect = (BattleEffect*)create_effect_from_settings(&settings);

        if (effect != 0)
        {
            set_motion_hold(&effect->part_set, 1);
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            this->attack_effect.pool = settings.pool;
            this->attack_effect.slot = settings.slot;
            this->attack_effect.serial = settings.serial;
        }

        this->attack_effect.object = effect;
        action_step++;
        break;
    }
    case 1:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            turn_to_actor(target, 0.1f);
            action_step++;
        }

        break;
    case 2:
        FieldVec4A rise_position;
        rise_position = position;
        FieldVec4A rise_direction;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&rise_direction);
        rise_position.x -= rise_direction.x * g_frame_ticks;
        rise_position.y -= 15.0f * g_frame_ticks;
        rise_position.z -= rise_direction.z * g_frame_ticks;
        BattleActor* target_actor = target;
        target = 0;
        FieldVec4A saved_destination;
        saved_destination = destination;
        destination = rise_position;
        max_reach = 0.0f;
        u8 can_rise = find_reachable_place(&rise_position, 1);
        target = target_actor;
        destination = saved_destination;

        if (can_rise & 0xFF)
        {
            position = rise_position;
            LibTransform* risen_model = sound_emitter;
            risen_model->set_translation_vector((const LibVector4*)((s32)&rise_position));
            risen_model->update_transform_matrix();
            risen_model->unk20e_0 = 1;
            risen_model->unk20e_1 = 0;
            ee_transpose_matrix(&risen_model->transposed_transform, &risen_model->transform);

            if (get_motion_marker(&part_set, (float*)&rise_marker))
            {
                set_motion_repeat(&part_set, 1);
                action_step++;
                return;
            }
        }
        else
        {
            battle_set_part_frame(&part_set, 20.0f);
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 3:
        BattleActor* dive_target = target;
        FieldVec4A dive_direction;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&dive_direction);
        FieldVec4A dive_position;
        dive_position = position;
        FieldVec4A goal;
        goal = dive_target->position;
        float target_radius = dive_target->radius;
        float gap = 25.0f + (radius + target_radius);
        goal.x -= dive_direction.x * gap;
        float height = dive_target->height;
        goal.y -= 0.1f * height;
        goal.z -= dive_direction.z * gap;
        turn_direction_by_yaw_pitch(&dive_position, &goal, (FieldVec4A*)&dive_direction, 0.03926991f, 0.0f);
        float rate = g_frame_ticks / unk2f40;
        float offset_x = goal.x - dive_position.x;
        float offset_z = goal.z - dive_position.z;
        float distance = offset_x * offset_x + offset_z * offset_z;
        distance = ee_sqrt(distance);
        float height_rate;
        float step = distance * rate;
        step = ee_max(step, unk2f44);
        step = ee_min(step, unk2f48);
        step *= g_frame_ticks;
        height_rate = 1.0f / (distance / step);
        height_rate = ee_min(height_rate, 0.5f);
        dive_position.x += dive_direction.x * step;
        dive_position.y += height_rate * (goal.y - dive_position.y);
        dive_position.z += dive_direction.z * step;
        target = 0;
        FieldVec4A old_destination;
        old_destination = destination;
        destination = dive_position;
        max_reach = 0.0f;
        u8 can_dive = find_reachable_place(&dive_position, 1);
        target = dive_target;
        bool has_ended = 0;
        destination = old_destination;

        if (can_dive & 0xFF)
        {
            FieldVec4A angles;
            clear_vector((LibVector4*)&angles);
            lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&dive_direction, 0.0f);
            FieldVec4A new_rotation;
            lib_quaternion_from_euler((FieldVec4B*)&new_rotation, (const float*)&angles);
            position = dive_position;
            rotation = new_rotation;
            LibTransform* dive_model = sound_emitter;
            dive_model->set_translation_vector((const LibVector4*)((s32)&dive_position));
            dive_model->update_transform_matrix();
            dive_model->unk20e_0 = 1;
            dive_model->unk20e_1 = 0;
            ee_transpose_matrix(&dive_model->transposed_transform, &dive_model->transform);

            if (test_attack_hits((Battle2916B0Object4*)this))
            {
                has_ended = 1;
            }
        }
        else
        {
            has_ended = 1;
        }

        float time_left = unk2f40 - g_frame_ticks;
        unk2f40 = time_left;

        if (time_left <= 0.0f)
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            stop_motion_section_loop((ObjAE500*)this);
            set_motion_repeat(&part_set, 0);
            battle_set_part_frame(&part_set, 29.0f);
            BattleEffect* attack_effect = this->attack_effect.object;

            if (attack_effect != 0)
            {
                bool is_loaded = this->attack_effect.is_registered();

                if (is_loaded)
                {
                    set_motion_hold(&attack_effect->part_set, 0);
                    resume_motion(&attack_effect->part_set);
                    attack_effect->is_fading = 1;
                    attack_effect->fade_rate = 0.035714287f;
                }

                this->attack_effect.clear();
            }

            action_step++;
        }

        break;
    }
}

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust.
 */
void BattleNelActor::update_nel_long_light_attack()
{
    FieldVec4A movement;
    s32 marker;

    switch (action_step)
    {
    case 0:
        if (!get_motion_marker(&part_set, (float*)&marker))
        {
            return;
        }

        action_step++;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&movement);
        movement.y = 0.0f;
        movement.x *= 40.0f;
        movement.z *= 40.0f;
        knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&movement, 0, 1);
        battle_set_part_frame(&part_set, 26.0f);
        return;
    case 1:
        if (battle_get_part_frame(&part_set) <= 50.0f)
        {
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&position, 2, radius);
            return;
        }

        action_step++;
        break;
    }
}

struct Battle2CEFE0Object2
{
    u8 unk00[0x78];
    void* unk78[11];

    void* get(s32 index)
    {
    return unk78[index];
    }

    void** list()
    {
    return unk78;
    }
};

/**
 * @brief Change to the attack against a crowd when three or more opponents are within 350 units.
 * @return 1 if the attack was started.
 */
s32 BattleNelActor::start_nel_crowd_attack()
{
    FieldVec4A center = position;
    s32 side = battle_get_side(target, this) & 0xFF;
    s32 near_count = 0;
    s32 i;
    Battle2CEFE0Object2* characters = (Battle2CEFE0Object2*)g_battle->app->characters;

    for (i = 0; i < 11; i++)
    {
        void* actor = characters->unk78[i];

        if (actor != 0 && side == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !((BattleActor*)actor)->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, (BattleActor*)actor, 350.0f))
        {
            near_count++;
        }
    }

    if (near_count >= 3)
    {
        action = 5;
        func_00277C90((Battle277C90Object4*)this, (Battle277C90Object5*)target, 5);
        return 1;
    }

    return 0;
}

struct Battle2CF100Object2
{
    u8 unk00;
};

/**
 * @brief Update the light attack at close range. The second blow pushes more, and after a hit the button starts a rush at the nearest other opponent.
 *
 * TODO: My guess is that the byte set before the second blow is the chance to knock the target down.
 */
void BattleNelActor::update_nel_short_light_attack()
{
    FieldVec4A own_position;
    FieldVec4A actor_position;

    switch (action_step)
    {
    case 0:
        if (start_nel_crowd_attack() == 0)
        {
            has_hit_target = 0;
            has_hit = 0;
            BattleActionData* attack_data = action_data[action];
            attack_data->down_chance = 0;
            attack_data->knockback_forward = 0xC;
            attack_data->knockback_up = 0x23;
            action_step++;
        }

        break;
    case 1:
        if (action_counter2 == 0 && check_chain_input(6, 0, 2) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&part_set) < 30.0f))
        {
            BattleActionData* second_attack_data = action_data[action];
            Battle2CF100Object2* down_chance = (Battle2CF100Object2*)&second_attack_data->down_chance;
            down_chance->unk00 = 0xFF;
            second_attack_data->knockback_forward = 50;
            second_attack_data->knockback_up = 20;
            action_step++;
            return;
        }

        break;
    default:
        if (action_counter2 == 0 && check_chain_input(6, 0, 2) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            action_step++;

            if (has_hit_target != 0 && action_counter2 != 0)
            {
                BattleActor* nearest = 0;
                float nearest_distance = 500000.0f;
                float own_radius = radius;
                own_position = position;
                BattleActor* old_target = target;
                s32 side = battle_get_side(old_target, this) & 0xFF;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 index = 0;

                while (index < 0xB)
                {
                    BattleActor* actor = characters->actors[index];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, this) & 0xFF) && actor != old_target && !actor->is_down() &&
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
                    can_pay_attack_fury((Battle290590Object3*)this, 6, 0, 0, roll_attack_effects((Battle274A90Object3*)this, 6, 0)) != 0)
                {
                    action = 6;
                    target = nearest;
                    begin_attack();
                    skip_motion_movement(&part_set);
                    battle_set_part_frame(&part_set, 31.0f);
                    func_002709E0(1, 0);
                    has_hit_target = 0;
                    has_hit = 0;
                    set_motion_hold(&part_set, 1);
                    action_step = 1;
                    action_counter2 = 0;
                    unk2f40 = 16.0f;
                    unk2f44 = 20.0f;
                    unk2f48 = 35.0f;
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
        self->update_dash_attack(28.0f);
        break;
    case 0:
        self->update_nel_short_light_attack();
        break;
    case 1:
        if (self->action_step == 0 && self->start_nel_crowd_attack() == 0)
        {
            self->action_step++;
        }

        break;
    case 0xD:
        ((BattleNelActor*)self)->update_nel_dagger_throw();
        break;
    case 5:
        self->update_nel_crowd_attack();
        break;
    case 2:
        self->update_nel_long_light_attack();
        break;
    case 4:
        ((BattleNelActor*)self)->update_nel_dive_attack();
        break;
    case 6:
    case 8:
        ((BattleNelActor*)self)->update_nel_rush_attack();
        return;
    }

    self->BattlePlayerActor::update_attack();
}

struct N57Owner600text_002CF600
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
};

/**
 * @brief Stop the running ability when Nel is hurt, pushed or disabled or its button is used to cancel, and end the effect of an attack.
 * @param state New state.
 * @param previous_state State she leaves.
 */
void BattleNelActor::change_nel_state(u8 state, s32 previous_state)
{
    if (ability_active != 0)
    {
        u32 new_state = state & 0xFF;

        if ((new_state == 6 || new_state == 7 || new_state == 0x10) || (cancel_buttons != 0 && new_state == 0xFF))
        {
            u8 ability = this->ability;

            switch (ability)
            {
            case 0x3F:
                stop_fugasumi();
                break;
            case 0x40:
                stop_shisentou();
                break;
            case 0x42:
                cancel_raikouha();
                break;
            case 0x43:
                if (g_battle->status->phase <= 5)
                {
                    BattleFujinEffect* fujin = fujin_effect.object;

                    if (fujin != 0 && fujin->has_started == 0)
                    {
                        fujin->state = 2;
                        fujin->advances_motion = 0;
                    }
                }

                break;
            case 0x47:
                stop_splitting_sky();
                break;
            case 0x48:
                stop_uraouka_sakkou();
                break;
            default:
                ability_active = 0;
                release_sequencer(3);

                if (g_battle->status->phase <= 5)
                {
                    BattleEffect* effect = ability_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = ability_effect.is_registered();

                        if (is_loaded != 0)
                        {
                            effect->is_fading = 1;
                            effect->fade_rate = 0.035714287f;
                        }

                        ability_effect.clear();
                    }
                }
                else
                {
                    ability_effect.object = 0;
                }

                break;
            }
        }
    }

    if ((previous_state & 0xFF) == 5)
    {
        BattleEffect* attack_effect = this->attack_effect.object;

        if (attack_effect != 0)
        {
            bool is_attack_effect_loaded = this->attack_effect.is_registered();

            if (is_attack_effect_loaded != 0)
            {
                set_motion_hold(&attack_effect->part_set, 0);
                resume_motion(&attack_effect->part_set);
                attack_effect->is_fading = 1;
                attack_effect->fade_rate = 0.035714287f;
            }

            this->attack_effect.clear();
        }
    }

    update_player_on_state_change((Battle276C80Actor*)this, state, previous_state);
}

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

extern u8 D_1607B0[];
extern float D_3E0478[];
extern u8 D_3E0B18[];
extern u8 D_3E0B20[];
extern u8 D_3E0B28[];
extern u8 D_3E0B38[];

/**
 * @brief Update Nel, and end the abilities that go on by themselves: the whirlwind, the lightning and the flying blade.
 */
void BattleNelActor::update()
{
    bool has_ended;

    if (is_ready != 0 && (this->BattlePlayerActor::update(), (g_battle->status->pause_flags & 0x13) == 0) && ability_active != 0)
    {
        switch (ability)
        {
        case 0x43:
            update_active_fujin();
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
                    has_placed_object = 0;
                }

                unk2f40 = time;
                return;
            }

            break;
        case 0x45:
            BattleEffect* kokuyousen = (BattleEffect*)kokuyousen_effect.object;
            has_ended = 1;

            if (kokuyousen != 0)
            {
                bool is_loaded = kokuyousen_effect.is_registered();

                if (is_loaded && kokuyousen->is_finished == 0)
                {
                    has_ended = 0;
                }
            }

            if (has_ended)
            {
                ability_active = 0;
                has_placed_object = 0;
            }

            break;
        }
    }
}

struct Battle2CF9D0Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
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
void* func_002CF9D0(Battle2CF9D0Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_1607B0;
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
