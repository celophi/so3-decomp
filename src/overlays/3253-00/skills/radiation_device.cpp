#include "overlays/3253-00/skills/radiation_device.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

float func_004E7600(void* object0, void* object1);

/**
 * @brief Fire a laser from one of the floating bits, with a flash and a sound.
 * @param bit Floating bit.
 * @param target Actor to shoot at.
 */
void shoot_radiation_bit_laser(BattleRadiationDeviceBit* bit, BattleActor* target)
{
    BattleIndexedData* data = bit->ability_data;
    FieldVec4A start_position = bit->position;
    FieldVec4A direction = bit->direction;
    FieldVec4A angles;
    clear_vector((LibVector4*)&angles);
    func_004E9850(&angles, &direction, 0.0f);
    BattleGeneralLaser* laser = create_laser(436, D_3E3730);

    if (laser != 0)
    {
        laser->target = target;
        laser->attacker = bit->attacker;
        link_effect(*laser);
        set_effect_attack(*laser, bit->attack_kind, bit->attack_index);
        laser->stretches = 1;
        laser->max_length = 450.0f;
        laser->inverse_max_length = 1.0f / 450.0f;
        set_hit_flash((Battle3B4160Object*)&laser->pool, 20, 0);
        laser->speed = 150.0f;
        get_laser_aim(laser)->range = 1000.0f;
        get_laser_aim(laser)->unk4 = 1000.0f / 3.0f;
        laser->step_count = 3;
        func_004E8EE0(&laser->rotation, &angles);
        FieldVec4A laser_position;
        vu0_move_along_xyz(&laser_position, &start_position, &direction, 80.0f);
        laser->position = laser_position;
        bool has_failed = 1;

        if (laser->load((void*)battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, laser, 1, 2);

            if (slot >= 0)
            {
                has_failed = 0;
                laser->pool = 2;
                laser->slot = slot;
            }
        }

        if (has_failed)
        {
            laser->destroy();
            laser = 0;
            FlushCache(0);
        }
    }

    if (laser == 0)
    {
        battle_show_debug_text(new (486, D_3E3730) BattleDebugText, D_3E3750);
    }

    BattleEffect* flash = new (493, D_3E3730) BattleEffect;

    if (flash != 0)
    {
        bool has_failed = 1;
        flash->target = target;
        flash->attacker = bit->attacker;
        link_effect(*flash);
        flash->ends_itself = 1;
        flash->position = start_position;
        func_004E8EE0(&flash->rotation, &angles);

        if (flash->load((void*)battle_get_indexed_entry(data, 5), battle_get_indexed_entry(data, 6), 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, flash, 1, 2);

            if (slot >= 0)
            {
                flash->pool = 2;
                flash->slot = slot;
                flash->waits_for_particles = 1;
                flash->set_range(3, 0);
                has_failed = 0;
                FieldVec4A color(0.0f, 255.0f, 255.0f, 128.0f);

                for (s32 i = 0; i < 2; i++)
                {
                    Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter((u8*)&flash->pool, i);

                    if (emitter != 0)
                    {
                        emitter->unk270 = color;
                    }
                }
            }
        }

        if (has_failed)
        {
            delete flash;
            flash = 0;
            FlushCache(0);
        }
    }

    if (flash == 0)
    {
        battle_show_debug_text(new (530, D_3E3730) BattleDebugText, D_3E3770);
    }

    s32 sound_slot = find_free_sound_slot((BattleEffectOwner*)&bit->pool);

    if (sound_slot >= 0)
    {
        set_effect_sound(*bit, sound_slot, play_emitter_sound(bit->sound_emitter, 0x16D, 0x7F, 0));
    }
}

/**
 * @brief Update one of the floating bits of Radiation Device.
 *
 * It floats around near Maria. While she attacks it flies to its place in the formation and shoots once at a random opponent. It ends when its time is up.
 *
 */
void BattleRadiationDeviceBit::update()
{
    float time;
    float speed;
    const FieldVec4A* own_position;
    s32 side;
    u8 opponent_count;
    BattleCharacterManager* characters;
    s32 index;
    BattleActor* actor;
    BattleActor* chosen_actor;
    float marker;
    u8 opponents[11];

    FieldVec4A start_position;
    FieldVec4A start_direction;
    FieldVec4A formation_point;
    FieldVec4A caster_direction;
    FieldVec4A formation_direction;
    FieldVec4A formation_angles;
    FieldVec4A current_position;
    FieldVec4A goal;
    FieldVec4A shot_position;
    FieldVec4A actor_center;
    FieldVec4A shot_direction;
    FieldVec4A shot_angles;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A new_position;
    FieldVec4A ground_angles;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        if (g_battle->status->phase >= 6 && state <= 1)
        {
            state = 2;
            battle_set_part_frame(&part_set, 82.0f);
            set_motion_repeat(&part_set, 0);
        }

        BattleEffect::update();
        time = timer;
        timer = time + g_frame_ticks;

        switch (state)
        {
        case 0:
            if (battle_get_part_frame(&part_set) < 50.0f)
            {
                start_position = position;
                start_direction = this->direction;
                start_position.x += 2.0f * start_direction.x;
                start_position.z += 2.0f * start_direction.z;

                if (bit_index == 3)
                {
                    start_position.x += 0.5f * start_direction.z;
                    start_position.z -= 0.5f * start_direction.x;
                }
                else if (bit_index == 0)
                {
                    start_position.x -= 0.5f * start_direction.z;
                    start_position.z += 0.5f * start_direction.x;
                }

                position = start_position;
                return;
            }

            get_motion_marker(&part_set, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat(&part_set, 1);
                state = 1;
                allocate_sound_slots((BattleEffectOwner*)&pool, 2);
                return;
            }

            break;
        case 1:
            u8 caster_state = ((BattleActor*)attacker)->state;

            if (caster_state == 5 || caster_state == 0xD)
            {
                if (is_in_formation == 0)
                {
                    is_in_formation = 1;
                    is_shot_done = 0;
                    func_004E7600(&((BattleActor*)attacker)->rotation, &caster_direction);
                    formation_point = ((BattleActor*)attacker)->position;
                    formation_point.y -= 25.0f + get_height((BattleActor*)attacker);

                    switch (bit_index)
                    {
                    case 0:
                        formation_point.x -= 60.0f * caster_direction.x;
                        formation_point.y -= 30.0f;
                        formation_point.z -= 60.0f * caster_direction.z;
                        formation_point.x -= 120.0f * caster_direction.z;
                        formation_point.z += 120.0f * caster_direction.x;
                        break;
                    case 1:
                        formation_point.x += 100.0f * caster_direction.x;
                        formation_point.z += 100.0f * caster_direction.z;
                        formation_point.x -= 60.0f * caster_direction.z;
                        formation_point.z += 60.0f * caster_direction.x;
                        break;
                    case 2:
                        formation_point.x += 100.0f * caster_direction.x;
                        formation_point.z += 100.0f * caster_direction.z;
                        formation_point.x += 60.0f * caster_direction.z;
                        formation_point.z -= 60.0f * caster_direction.x;
                        break;
                    default:
                        formation_point.x -= 60.0f * caster_direction.x;
                        formation_point.y -= 30.0f;
                        formation_point.z -= 60.0f * caster_direction.z;
                        formation_point.x += 120.0f * caster_direction.z;
                        formation_point.z -= 120.0f * caster_direction.x;
                        break;
                    }

                    this->goal = formation_point;
                    vu0_difference_xyz_vf1(&formation_direction, &position, &formation_point);
                    func_004EA000(&formation_direction);
                    this->direction = formation_direction;
                    clear_vector((LibVector4*)&formation_angles);
                    func_004E9850(&formation_angles, &formation_direction, 0.0f);
                    func_004E8EE0(&rotation, &formation_angles);
                    own_position = &position;
                    current_position = *own_position;
                    float exact_time = 0.04f * vector_distance(&current_position, &formation_point);
                    s32 whole_time = exact_time;

                    if (exact_time - whole_time != 0.0f)
                    {
                        whole_time++;
                    }

                    formation_time = whole_time;
                    formation_timer = 0.0f;
                    goal_timer = 0.0f;
                    has_shot = 0;
                }
            }
            else
            {
                is_in_formation = 0;
                has_shot = 0;
            }

            if (is_in_formation == 0 || is_shot_done != 0)
            {
                speed = 16.0f * g_frame_ticks;
                float time_left = goal_timer - g_frame_ticks;
                goal_timer = time_left;

                if (!(time_left <= 0.0f))
                {
                    goal = this->goal;
                }
                else
                {
                    goal_timer = 10.0f;
                    BattleActor* followed_caster = (BattleActor*)attacker;
                    goal = followed_caster->position;
                    goal.x += 250.0f - 400.0f * battle_random_unit();
                    goal.y -= 100.0f + get_height(followed_caster) + 80.0f * battle_random_unit();
                    goal.z += 250.0f - 400.0f * battle_random_unit();
                    this->goal = goal;
                }
            }
            else
            {
                if (!(formation_timer < formation_time))
                {
                    speed = 0.0f;

                    if (has_shot == 0)
                    {
                        opponent_count = 0;
                        has_shot = 1;
                        shot_position = this->goal;
                        position = shot_position;
                        BattleActor* caster = (BattleActor*)attacker;
                        side = get_side(caster) & 0xFF;
                        characters = (BattleCharacterManager*)caster->owner;
                        index = 0;

                        while (index < 0xB)
                        {
                            actor = characters->actors[index];

                            if (actor != 0 && (side & 0xFF) != (get_side(actor) & 0xFF) && !battle_actor_is_down(actor) &&
                                !is_out_of_battle((const BattleObjectB84*)actor))
                            {
                                opponents[opponent_count] = index;
                                opponent_count++;
                            }

                            index++;
                        }

                        if (opponent_count > 0)
                        {
                            float random = battle_random_unit();
                            s32 choice = opponent_count * random;

                            if (choice >= opponent_count)
                            {
                                choice = opponent_count - 1;
                            }

                            chosen_actor = characters->actors[opponents[choice]];
                            const FieldVec4A* actor_position = &chosen_actor->position;
                            actor_center = *actor_position;
                            actor_center.y -= 0.5f * get_height(chosen_actor);
                            vu0_difference_xyz_vf1(&shot_direction, &shot_position, &actor_center);
                            func_004EA000(&shot_direction);
                            this->direction = shot_direction;
                            clear_vector((LibVector4*)&shot_angles);
                            func_004E9850(&shot_angles, &shot_direction, 0.0f);
                            func_004E8EE0(&rotation, &shot_angles);
                            shoot_radiation_bit_laser(this, chosen_actor);
                        }
                    }

                    if (!(formation_timer < 14.0f + formation_time))
                    {
                        is_shot_done = 1;
                        return;
                    }
                }
                else
                {
                    speed = 25.0f * g_frame_ticks;
                }

                formation_timer += g_frame_ticks;
            }

            if (has_shot == 0 || is_shot_done != 0)
            {
                direction = this->direction;

                if (is_in_formation == 0 || is_shot_done != 0)
                {
                    turn_direction_toward(&position, &goal, (FieldVec4A*)&direction, 0.1134464f, 0);
                    this->direction = direction;
                    clear_vector((LibVector4*)&angles);
                    func_004E9850(&angles, &direction, 0.0f);
                    func_004E8EE0(&rotation, &angles);
                }

                vu0_move_along_xyz(&new_position, &position, &direction, speed);

                BattleState* battle = g_battle;
                float ground_max_y = battle->ground_max_y;
                float ground_y = battle->ground_y;

                if (!(new_position.y < ground_y))
                {
                    float lowest_y = get_ground_height(&new_position) - 25.0f;

                    if (!(new_position.y < lowest_y))
                    {
                        new_position.y = lowest_y;
                        direction.y = 0.0f;
                        func_004EA000(&direction);
                        direction.y = -0.1f;
                        func_004EA000(&direction);
                        this->direction = direction;
                        clear_vector((LibVector4*)&ground_angles);
                        func_004E9850(&ground_angles, &direction, 0.0f);
                        func_004E8EE0(&rotation, &ground_angles);
                    }
                }

                position = new_position;
            }

            if (!(time < duration))
            {
                state = 2;
                battle_set_part_frame(&part_set, 82.0f);
                set_motion_repeat(&part_set, 0);
                return;
            }

            break;
        default:
            if (battle_part_is_finished(&part_set) && !has_live_particles((BattleEffectOwner*)&pool))
            {
                release();
            }

            break;
        }
    }
}

/** @brief Destroy the object. */
BattleRadiationDeviceBit::~BattleRadiationDeviceBit()
{
}

/**
 * @brief Stop Radiation Device if Maria is interrupted before the bits are out.
 * @param self Maria.
 */
void cancel_radiation_device(BattleMariaActor* self)
{
    if (g_battle->status->phase <= 5 && self->unkcc0 < 29.0f)
    {
        self->ability_active = 0;
        self->has_placed_object = 0;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        if (g_battle->status->phase <= 5)
        {
            self->ability_effect.release(0.035714287f);
        }
    }
}

/**
 * @brief Update Radiation Device: release four bits in front of Maria at frame 29. They stay 300, 480 or 720 frames by the level of the ability.
 * @param self Maria.
 */
void update_radiation_device_skill(BattleMariaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;
        self->unkcc0 = 0.0f;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 9));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (65, D_3E3790) BattleDebugText, D_3E37B0);
        }

        BattleEffect* effect = new (69, D_3E3790) BattleEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self, self);
            set_effect_attack(*effect, 2, self->ability);
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->pool = 2;
                    effect->slot = slot;
                    effect->set_range(3, 0);
                    self->ability_effect.pool = 2;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (112, D_3E3790) BattleDebugText, D_3E37D0);
        }

        s32 level = self->get_ability_level(50);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->radiation_bit_duration = 0.0f;
            break;
        case 1:
        case 2:
        case 3:
            self->radiation_bit_duration = 300.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            self->radiation_bit_duration = 480.0f;
            break;
        default:
            self->radiation_bit_duration = 720.0f;
            break;
        }

        break;
    }
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->action_step++;
        }
        else if (!(battle_get_part_frame(&self->part_set) < 29.0f))
        {
            self->action_step++;
            FieldVec4A center = self->position;
            center.y -= 0.7f * self->height;
            FieldVec4A direction;
            FieldVec4A rotation = self->rotation;
            func_004E7600(&rotation, &direction);
            center.x += 80.0f * direction.x;
            center.z += 80.0f * direction.z;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];

            for (s32 i = 0; i < 4; i++)
            {
                BattleRadiationDeviceBit* bit = new (169, D_3E3790) BattleRadiationDeviceBit;

                if (bit != 0)
                {
                    set_effect_actors(*bit, self->target, self);
                    set_effect_attack(*bit, 2, self->ability);
                    bit->duration = self->radiation_bit_duration;
                    FieldVec4A position = center;

                    switch (i)
                    {
                    case 0:
                        position.x -= 45.0f * direction.z;
                        position.z += 45.0f * direction.x;
                        break;
                    case 1:
                        position.x -= 15.0f * direction.z;
                        position.x += 40.0f * direction.x;
                        position.z += 15.0f * direction.x;
                        position.z += 40.0f * direction.z;
                        break;
                    case 2:
                        position.x += 15.0f * direction.z;
                        position.x += 40.0f * direction.x;
                        position.z -= 15.0f * direction.x;
                        position.z += 40.0f * direction.z;
                        break;
                    default:
                        position.x += 45.0f * direction.z;
                        position.z -= 45.0f * direction.x;
                        break;
                    }

                    bit->position = position;
                    bit->rotation = rotation;
                    bit->direction = direction;
                    bit->takes_rotation_direction = 0;
                    bit->unk458[0] = 0;
                    bit->ability_data = data;
                    bit->bit_index = i;
                    bool has_failed = 1;

                    if (bit->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), 0, 0) & 0xFF)
                    {
                        void* manager = g_battle->app->effects;
                        s32 slot = battle_add_effect((Battle243E90Object3*)manager, bit, 1, 2);

                        if (slot >= 0)
                        {
                            has_failed = 0;
                            bit->pool = 2;
                            bit->slot = slot;
                            self->radiation_bits[i].pool = 2;
                            self->radiation_bits[i].slot = slot;
                            self->radiation_bits[i].serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                        }
                    }

                    if (has_failed)
                    {
                        bit->destroy();
                        bit = 0;
                        FlushCache(0);
                    }
                }

                if (bit == 0)
                {
                    battle_show_debug_text(new (238, D_3E3790) BattleDebugText, D_3E37F0);
                }

                self->radiation_bits[i].object = bit;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
