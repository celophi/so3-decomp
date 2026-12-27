#include "overlays/3454-00/enemies/blair.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattleMotionPlayer;

class LibTransform;

extern u8 D_3E15B0[];
extern u8 D_3E15C0[];
extern u8 D_3E15D0[];
extern FieldVec4A D_3E15E0[];
extern u8 D_3E15F0[];
extern u8 D_3E1600[];
extern u8 D_3E1610[];

/**
 * @brief Make two dark rings on the ground at a place.
 * @param unused Unused.
 * @param position Place of the rings.
 * @param inner_height Inner height of the rings.
 * @param outer_height Outer height of the rings.
 * @param start_size Size at the start.
 * @param end_radius Size at the end.
 */
void create_blair_ripple(void* unused, FieldVec4A* position, float inner_height, float outer_height, float start_size, float end_radius)
{
    FieldVec4A size;
    FieldVec4A end_size;
    BattleMultiWaveSettings particles;
    clear_vector((LibVector4*)&size);
    clear_vector((LibVector4*)&end_size);
    particles.rings[0].alpha_speed = inner_height;
    particles.rings[0].alpha_acceleration = outer_height;
    particles.rings[0].radius = 0.0f;
    particles.rings[0].height = 0;
    particles.rings[0].color = 0x80404040;
    size.x = size.y = start_size;
    end_size.x = end_size.y = end_radius;
    particles.rings[1].alpha_speed = inner_height;
    particles.rings[1].alpha_acceleration = outer_height;
    particles.rings[1].radius = 0.0f;
    particles.rings[1].height = 0;
    particles.rings[1].color = 0;
    particles.rings[0].velocity = size;
    particles.rings[0].acceleration = end_size;
    size.x = size.y = start_size - 10.0f;
    end_size.x = end_size.y = end_radius;
    particles.rings[1].velocity = size;
    particles.rings[1].acceleration = end_size;
    particles.position = (*position);
    particles.position.y = -15.0f;
    particles.segment_count = 0x12;
    particles.texture_region = -1;
    particles.end_mode = 0;
    particles.end_limit = 0;
    (s32) battle_create_multi_wave(&particles, 1, 0);
}

class Battle360650Object2
{
public:
    u8 unk00[0x18];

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
};

struct Battle360650Object5
{
    FieldVec4A unk00;
};

struct Battle360650Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Shoot the wave of attack 6.
 * @param records Records of the shot.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param handle Receives the effect slot and the shot, or null.
 * @param range Distance it flies.
 * @return Shot, or null if it could not be created.
 */
void* BattleBlairActor::shoot_blair_wave(Battle360650Object3* records, FieldVec4A* position, Battle360650Object5* direction,
                       FieldVec4A* handle, float range)
{
    BattleGeneralFlight* new_flight = (BattleGeneralFlight*)new (0) BattleGeneralFlight;
    BattleGeneralFlight* flight = new_flight;

    if (flight != 0)
    {
        flight->target = (void*)((s32)target);
        flight->attacker = this;
        ((Battle360650Object2*)&flight->pool)->func_slot2C();
        s32 action = this->action;
        flight->attack_kind = 1;
        flight->attack_index = action;
        ((BattleFlightState*)&flight->speed)->set_homing(0, 0, 0.0f);
        BattleIndexedData* records_table = &effect_records;
        flight->end_mode = 1;
        flight->end_limit = range;
        flight->deletes_itself = 1;
        flight->speed = D_3E15E0[0];
        flight->position = (*position);
        flight->rotation = (*handle);
        flight->direction = direction->unk00;
        flight->takes_rotation_direction = 0;
        s32 shape_data = battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08);
        s32 copied_shape_data = battle_copy_aligned(shape_data, battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk08 + 1) - shape_data);
        bool has_failed = 1;

        if (copied_shape_data != 0)
        {
            if (flight->load((void*)(battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk00)),
                                    battle_get_indexed_entry((BattleIndexedData*)records_table, records->unk04), copied_shape_data, 1) &
                0xFF)
            {
                s32 slot = g_battle->app->effects->add(flight, 1, 2);

                if (slot >= 0)
                {
                    flight->hit_mode = 1;
                    flight->pool = 2;
                    has_failed = 0;
                    flight->slot = slot;
                }
            }
        }

        if (has_failed)
        {
            flight->destroy();
            flight = 0;
            FlushCache(0);
        }
    }

    return flight;
}

/** @brief Run skill 2: make an attack with a sequence of its own. */
void BattleBlairActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            ((BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E1610, 4, (Battle27BF90Object7*)&position,
                                                              (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f));

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x27), 0);
        }

        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            this->attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run skill 1: make an attack with two hit windows and a sequence of its own. */
void BattleBlairActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E1600, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = action_data->timings;
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            attack->add_window(8, start_time, end_time);
            BattleActionTiming* timing2 = (BattleActionTiming*)((u8*)action_data + 0x28);
            s32 start_frame2 = timing2->start_frame;
            float start_time2 = (float)(u32)start_frame2;
            s32 end_frame2 = timing2->end_frame;
            float end_time2 = (float)(u32)end_frame2;
            this->attack.object->add_window(4, start_time2, end_time2);
            BattleGeneralAttack* attack3 = this->attack.object;
            attack3->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x26), 0);
        }

        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            this->attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

struct Battle360CA0Point
{
    float x;
    float z;
};

struct Battle360CA0Points
{
    Battle360CA0Point point[4];
} __attribute__((aligned(16)));

extern const Battle360CA0Points D_3DD690;

/** @brief Run the special attack: make rings at eight places around her and play the sounds of the attack. */
void BattleBlairActor::update_special_attack_1()
{
    FieldVec4A position;
    FieldVec4A matrix[4];
    FieldVec4A rotation[4];
    Battle360CA0Points points;

    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        const u8* own_rotation = (const u8*)&this->rotation;
        const u8* own_position = (const u8*)&this->position;
        this->attack.object = (BattleGeneralAttack*)(s32)enemy_create_attack((Battle27BF90Object6*)D_3E15F0, 4, (Battle27BF90Object7*)((void*)own_position), (Battle27BF90Object8*)((void*)own_rotation), (s32)model,
            (Battle27BF90Object9*)&this->attack.slot, 20.0f);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
        {
            s32 i = 0;
            action_step++;
            points = D_3DD690;

            while (i < 4)
            {
                const Battle360CA0Point* point = &points.point[i];
                place(&position, point->x, 0.0f, point->z, 1.0f);
                const FieldVec4A* rows = (FieldVec4A*)&((LibTransform*)sound_emitter)->transform;
                matrix[0] = rows[0];
                matrix[1] = rows[1];
                matrix[2] = rows[2];
                matrix[3] = rows[3];
                vu0_dot_matrix_rows(matrix, &position, &position);
                create_blair_ripple(this, &position, -140.0f, -15.0f, 150.0f, 100.0f);
                i++;
            }

            ((LibMatrix44Value*)rotation)->set_identity();
            func_004CFEE0(rotation, 0.19198622f);
            s32 j = 0;

            while (j < 4)
            {
                const Battle360CA0Point* point = &points.point[j];
                place(&position, point->x, 0.0f, point->z, 1.0f);
                vu0_dot_matrix_rows(rotation, &position, &position);
                const FieldVec4A* rows = (FieldVec4A*)&((LibTransform*)sound_emitter)->transform;
                matrix[0] = rows[0];
                matrix[1] = rows[1];
                matrix[2] = rows[2];
                matrix[3] = rows[3];
                vu0_dot_matrix_rows(matrix, &position, &position);
                create_blair_ripple(this, &position, -150.0f, -15.0f, 150.0f, 100.0f);
                j++;
            }
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            this->attack.object = 0;
        }

        break;
    }

    if (action_counter2 == 0)
    {
        BattleActionTiming* sound_timing = &action_data[action]->timings[0];

        if (!(motion_player.get_frame() < (float)(u32)sound_timing->start_frame))
        {
            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                s32 node = (s32)lib_find_named_entry(attack->model, g_adummy00_text);
                resident_sound_play_at(g_sound, 0x1CD, (LibTransform*)node, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x1CE, (LibTransform*)node, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x206, (LibTransform*)node, 0, 0, 0x7F, 0);
            }

            action_counter2++;
        }
    }

    enemy_update_action();
}

/** @brief Run a normal attack. Attack 0 swings, attack 6 swings and shoots a wave. */
void BattleBlairActor::update_attack()
{
    Battle360650Object5 direction;
    FieldVec4A start;

    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = this->attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            BattleActionData* action_data = this->action_data[action];

            if (!(motion_player.get_frame() < (float)(u32)action_data->timings[2].start_frame))
            {
                action_step++;
                this->attack.object = (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E15B0, 8, (Battle27BF90Object7*)&position,
                                                                                       (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                       (Battle27BF90Object9*)&this->attack.slot, 20.0f);

                BattleGeneralAttack* target2 = this->attack.get();

                if (is_other_object(target2, 0) != 0)
                {
                    target2->shape_follows_node = 1;
                    target2->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)target2->model, g_adummy00_text);
                    BattleActionTiming* window_timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                    this->attack.object->set_window_sound(this->attack.object->add_window(4, (float)(u32)window_timing->start_frame, (float)(u32)window_timing->end_frame), action_data->unk54);
                    resident_sound_play_at(g_sound, 0x209,
                                           (LibTransform*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, g_emitter02_text), 0, 0,
                                           0x7F, 0);
                    resident_sound_play_at(g_sound, 0x207,
                                           (LibTransform*)lib_find_named_entry((LibEntryManager*)this->attack.object->model, g_emitter00_text_4), 0, 0,
                                           0x7F, -0x3E8);
                }
            }

            break;
        default:
            if (motion_player.is_finished())
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    u8 action2 = this->action;

    if (action2 == 6)
    {
        switch (action_step)
        {
        case 0:
            this->attack.object =
                (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E15C0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 10.0f);

            BattleGeneralAttack* attack = this->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, g_adummy00_text);
            }

            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)&this->action_data[action2]->timings[1].shape_mask;

            if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
            {
                action_step++;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&direction);
                start = position;
                start.y -= 150.0f;
                BattleEffect* wave = (BattleEffect*)shoot_blair_wave((Battle360650Object3*)D_3E15D0, &start, &direction,
                                                                     &rotation, 700.0f);

                if (wave != 0)
                {
                    resident_sound_play_at(g_sound, 0x20D, wave->sound_emitter, 0, 0, 0x7F, 0);
                }

                resident_sound_play_at(g_sound, 0x206, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x210, sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
        default:
            if (motion_player.is_finished())
            {
                this->attack.object = 0;
            }

            break;
        }
    }

    enemy_update_action();
}

/**
 * @brief Handle a state change: let the attack of the old action fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleBlairActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Update Blair and make rings on the ground when a foot comes down while she walks. */
void BattleBlairActor::update()
{
    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0)
        {
            u8 phase = status->phase;

            if (phase < 9 && phase == 4)
            {
                if (state == 1)
                {
                    for (s32 foot = 0; foot < 2; foot++)
                    {
                        if (are_feet_down[foot] != 0 && were_feet_down[foot] == 0)
                        {
                            create_blair_ripple(this, &position, -150.0f, -15.0f, 150.0f, 100.0f);
                        }
                    }
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleBlairActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x203:
        variant = 0;
        break;
    case 0x23B:
        variant = 1;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
