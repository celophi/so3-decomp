#include "overlays/3454-00/skills/radiation_device.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_laser_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2D3390Object2;

struct Battle2D30A0Object4
{
    s32 unk00[164];
    u8 unk290[1];
};

struct Battle2D30A0Object8
{
    u8 unk00[0x10];
};

/**
 * @brief Fire a laser from one of the floating bits, with a flash and a sound.
 * @param target_actor Actor to shoot at.
 */
void BattleRadiationDeviceBit::shoot_radiation_bit_laser(s32 target_actor)
{
    FieldVec4A start_position;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A laser_position;
    BattleIndexedData* ability_data = (BattleIndexedData*)this->ability_data;
    start_position = position;
    direction = this->direction;
    clear_vector((LibVector4*)&angles);
    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
    BattleGeneralLaser* laser = new (0) BattleGeneralLaser;

    if (laser != 0)
    {
        laser->target = (void*)target_actor;
        laser->attacker = attacker;
        static_cast<BattleEffectOwner&>(*laser).link_owner();
        laser->set_attack(attack_kind, attack_index);
        laser->stretches = 1;
        laser->max_length = 450.0f;
        laser->inverse_max_length = 0.0022222223f;
        set_hit_flash((BattleEffectOwner*)&laser->pool, 20, 0);
        laser->speed = 150.0f;
        laser->range = 1000.0f;
        laser->ray_radius = 333.33334f;
        laser->step_count = 3;
        lib_quaternion_from_euler((FieldVec4B*)&laser->rotation, (const float*)&angles);
        vu0_move_along_xyz(&laser_position, &start_position, &direction, 80.0f);
        bool has_failed = 1;
        laser->position = laser_position;

        if (laser->load((void*)battle_get_indexed_entry(ability_data, 4), 0, 0) & 0xFF)
        {
            s32 effect_slot = g_battle->app->effects->add(laser, 1, 2);

            if (effect_slot >= 0)
            {
                has_failed = 0;
                laser->power_rate = power_rate;
                laser->pool = 2;
                laser->slot = effect_slot;
            }
        }

        if (has_failed)
        {
            laser->destroy();
            FlushCache(0);
        }
    }

    BattleEffectSettings settings;
    settings.model_entry = 5;
    settings.animation_entry = 6;
    settings.data = ability_data;
    settings.position = &start_position;
    Battle2D30A0Object8 flash_rotation;
    lib_quaternion_from_euler((FieldVec4B*)&flash_rotation, (const float*)&angles);
    settings.rotation = (FieldVec4A*)&flash_rotation;
    settings.attacker = (BattleActor*)attacker;
    settings.target = (BattleActor*)target_actor;
    Battle2D30A0Object4* flash = (Battle2D30A0Object4*)create_effect_from_settings(&settings);

    if (flash != 0)
    {
        FieldVec4A flash_color;
        flash_color.x = 0.0f;
        s32 index;
        flash_color.y = 255.0f;
        flash_color.z = 255.0f;
        flash_color.w = 128.0f;

        for (index = 0; index < 2; index++)
        {
            Battle2B7510Object4* emitter = (Battle2B7510Object4*)get_effect_emitter(flash->unk290, index & 0xFF);

            if (emitter != 0)
            {
                emitter->unk270 = flash_color;
            }
        }
    }

    s32 sound_index = find_free_sound_slot();

    if (sound_index >= 0)
    {
        s32 sound = play_emitter_sound(sound_emitter, 0x1A7, 0x7F, 0);
        s32* sounds = this->sounds;

        if (sounds != 0)
        {
            sounds[sound_index] = sound;
        }
    }
}

struct Battle2D3390Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[352];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xB];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    BattleActor* unk338;
    u8 unk33c[0x2C];
    float unk368;
    u8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    u8 unk470[0x4];
    s32 unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    u8 unk488[0x4];
    u8 unk48c;
    u8 unk48d;
    u8 unk48e;
};

struct Battle2D3390Object2
{
    u8 unk00[0x10];
    BattleCharacterManager* unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1230];
    u8 unk55e;
    u8 unk55f[0x139];
    float unk698;
};

/**
 * @brief Gets the height of a target.
 * @param target The target.
 * @return The height.
 */
static inline float get_height(Battle2D3390Object2* target)
{
    return target->unk698;
}

static inline float get_height(BattleActor* target)
{
    return target->height;
}

/**
 * @brief Update one of the floating bits of Radiation Device.
 *
 * It floats around near Maria. While she attacks it flies to its place in the formation and shoots once at a random opponent. It ends when its time is up.
 *
 */
void BattleRadiationDeviceBit::update()
{
    Battle2D3390Object5* self = (Battle2D3390Object5*)this;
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

    if (!has_missing_bits(g_battle->status->pause_flags, self->unk2a4))
    {
        if (g_battle->status->phase >= 6 && self->unk36c <= 1)
        {
            self->unk36c = 2;
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
        }

        BattleEffect::update();
        time = self->unk368;
        self->unk368 = time + g_frame_ticks;

        switch (self->unk36c)
        {
        case 0:
            if (battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f)
            {
                start_position = self->unk60;
                start_direction = self->unk2b0;
                start_position.x += 2.0f * start_direction.x;
                start_position.z += 2.0f * start_direction.z;

                if (self->unk474 == 3)
                {
                    start_position.x += 0.5f * start_direction.z;
                    start_position.z -= 0.5f * start_direction.x;
                }
                else if (self->unk474 == 0)
                {
                    start_position.x -= 0.5f * start_direction.z;
                    start_position.z += 0.5f * start_direction.x;
                }

                self->unk60 = start_position;
                return;
            }

            get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

            if (!(marker < 1.0f))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk36c = 1;
                ((BattleEffectOwner*)self->unk290)->allocate_sound_slots(2);
                return;
            }

            break;
        case 1:
            u8 caster_state = self->unk338->state;

            if (caster_state == 5 || caster_state == 0xD)
            {
                if (self->unk48c == 0)
                {
                    self->unk48c = 1;
                    self->unk48e = 0;
                    ((FieldVec4B*)&self->unk338->rotation)->lib_quaternion_inverse_z_direction(&caster_direction);
                    formation_point = self->unk338->position;
                    formation_point.y -= 25.0f + get_height(self->unk338);

                    switch (self->unk474)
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

                    self->unk460 = formation_point;
                    vu0_difference_xyz_vf1(&formation_direction, &self->unk60, &formation_point);
                    lib_normalize_vector3((float*)&formation_direction);
                    self->unk2b0 = formation_direction;
                    clear_vector((LibVector4*)&formation_angles);
                    lib_direction_angles_xz((LibVector4*)&formation_angles, (const LibVector4*)&formation_direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)self->unk90, (const float*)&formation_angles);
                    own_position = &self->unk60;
                    current_position = *own_position;
                    float exact_time = 0.04f * vector_distance(&current_position, &formation_point);
                    s32 whole_time = exact_time;

                    if (exact_time - whole_time != 0.0f)
                    {
                        whole_time++;
                    }

                    self->unk47c = whole_time;
                    self->unk480 = 0.0f;
                    self->unk478 = 0.0f;
                    self->unk48d = 0;
                }
            }
            else
            {
                self->unk48c = 0;
                self->unk48d = 0;
            }

            if (self->unk48c == 0 || self->unk48e != 0)
            {
                speed = 16.0f * g_frame_ticks;
                float time_left = self->unk478 - g_frame_ticks;
                self->unk478 = time_left;

                if (!(time_left <= 0.0f))
                {
                    goal = self->unk460;
                }
                else
                {
                    self->unk478 = 10.0f;
                    BattleActor* followed_caster = self->unk338;
                    goal = followed_caster->position;
                    goal.x += 250.0f - 400.0f * battle_random_unit();
                    goal.y -= 100.0f + get_height(followed_caster) + 80.0f * battle_random_unit();
                    goal.z += 250.0f - 400.0f * battle_random_unit();
                    self->unk460 = goal;
                }
            }
            else
            {
                if (!(self->unk480 < self->unk47c))
                {
                    speed = 0.0f;

                    if (self->unk48d == 0)
                    {
                        opponent_count = 0;
                        self->unk48d = 1;
                        shot_position = self->unk460;
                        self->unk60 = shot_position;
                        BattleActor* caster = self->unk338;
                        side = battle_get_side((BattleActor*)caster, caster) & 0xFF;
                        characters = (BattleCharacterManager*)self->unk338->owner;
                        index = 0;

                        while (index < 0xB)
                        {
                            actor = characters->actors[index];

                            if (actor != 0 && (side & 0xFF) != (battle_get_side(actor, self->unk338) & 0xFF) && !actor->is_down() &&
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
                            lib_normalize_vector3((float*)&shot_direction);
                            self->unk2b0 = shot_direction;
                            clear_vector((LibVector4*)&shot_angles);
                            lib_direction_angles_xz((LibVector4*)&shot_angles, (const LibVector4*)&shot_direction, 0.0f);
                            lib_quaternion_from_euler((FieldVec4B*)self->unk90, (const float*)&shot_angles);
                            ((BattleRadiationDeviceBit*)self)->shoot_radiation_bit_laser((s32)chosen_actor);
                        }
                    }

                    if (!(self->unk480 < 14.0f + self->unk47c))
                    {
                        self->unk48e = 1;
                        return;
                    }
                }
                else
                {
                    speed = 25.0f * g_frame_ticks;
                }

                self->unk480 += g_frame_ticks;
            }

            if (self->unk48d == 0 || self->unk48e != 0)
            {
                direction = self->unk2b0;

                if (self->unk48c == 0 || self->unk48e != 0)
                {
                    turn_direction_toward(&self->unk60, &goal, (FieldVec4A*)&direction, 0.1134464f, 0);
                    self->unk2b0 = direction;
                    clear_vector((LibVector4*)&angles);
                    lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)self->unk90, (const float*)&angles);
                }

                vu0_move_along_xyz(&new_position, &self->unk60, &direction, speed);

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
                        lib_normalize_vector3((float*)&direction);
                        direction.y = -0.1f;
                        lib_normalize_vector3((float*)&direction);
                        self->unk2b0 = direction;
                        clear_vector((LibVector4*)&ground_angles);
                        lib_direction_angles_xz((LibVector4*)&ground_angles, (const LibVector4*)&direction, 0.0f);
                        lib_quaternion_from_euler((FieldVec4B*)self->unk90, (const float*)&ground_angles);
                    }
                }

                self->unk60 = new_position;
            }

            if (!(time < self->unk484))
            {
                self->unk36c = 2;
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
                set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
                return;
            }

            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)self->unk1f0) && !((BattleEffectOwner*)self->unk290)->has_live_particles())
            {
                ((BattleEffectOwner*)self->unk290)->release();
            }

            break;
        }
    }
}

/** @brief Destroy the object. */
BattleRadiationDeviceBit::~BattleRadiationDeviceBit()
{
}

struct BattleIndexedData;

struct BattlePartSet;

class BattleRadiationDeviceBit;

extern u8 D_160B30[];
extern u8 D_160B54[];

/**
 * @brief Stop Radiation Device if Maria is interrupted before the bits are out.
 */
void BattleMariaActor::cancel_radiation_device()
{
    if (g_battle->status->phase <= 5 && unkcc0 < 29.0f)
    {
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        if (g_battle->status->phase <= 5)
        {
            ability_effect.release(0.035714287f);
        }
    }
}

struct Battle2D4100Object2Layout
{
    const void* unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    const void* unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleMariaActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0xB5];
    s8 unk458;
    u8 unk459[0x17];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    u8 unk47c[0x8];
    float unk484;
    u8 unk488[0x4];
    s8 unk48c;
    s8 unk48d;
};

struct Battle2D4100Object2LayoutInit : Battle2D4100Object2Layout
{
    Battle2D4100Object2LayoutInit()
    {
    (s32) func_003B3430(this);
    }

    ~Battle2D4100Object2LayoutInit();
};

struct Battle2D4100Object2LayoutMade : Battle2D4100Object2LayoutInit
{
    Battle2D4100Object2LayoutMade()
    {
    unk00 = D_160B30;
    unk2a8 = D_160B54;
    unk36c = 0;
    unk478 = 0;
    unk48c = 0;
    unk48d = 0;
    }
};

/**
 * @brief Update Radiation Device: release four bits in front of Maria at frame 29. They stay 300, 480 or 720 frames by the level of the ability.
 */
void BattleMariaActor::update_radiation_device_skill()
{
    bool has_failed;
    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        stop_maria_skill_effects();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, 0);
        action_step++;
        unkcc0 = 0;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 9));
        BattleEffectSettings settings;
        settings.data = ability_data;
        settings.animation_entry = 1;
        settings.position = &position;
        settings.model_entry = 0;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = this;
        BattleEffect* start_effect = create_effect_from_settings(&settings);

        if (start_effect != 0)
        {
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = start_effect;
        s32 level = get_ability_level(50);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            radiation_bit_duration = 0.0f;
            return;
        case 3:
        case 2:
        case 1:
            radiation_bit_duration = 300.0f;
            return;
        case 7:
        case 6:
        case 5:
        case 4:
            radiation_bit_duration = 480.0f;
            return;
        default:
            radiation_bit_duration = 720.0f;
            return;
        }

        break;
    }
    case 1:
        if (g_battle->status->phase >= 6)
        {
            action_step = step + 1;
            return;
        }

        if (!(battle_get_part_frame(&part_set) < 29.0f))
        {
            action_step++;
            FieldVec4A center;
            center = position;
            center.y -= 0.7f * height;
            FieldVec4A direction;
            FieldVec4A new_rotation;
            new_rotation = rotation;
            ((FieldVec4B*)&new_rotation)->lib_quaternion_inverse_z_direction(&direction);
            center.x += 80.0f * direction.x;
            center.z += 80.0f * direction.z;
            void* bit_data = &this->ability_data[find_ability_slot(this->ability)];

            for (s32 i = 0; i < 4; i++)
            {
                BattleRadiationDeviceBit* made = (BattleRadiationDeviceBit*)new (0) Battle2D4100Object2LayoutMade;
                BattleRadiationDeviceBit* effect = made;

                if (effect != 0)
                {
                    effect->set_actors(target, this);
                    s32 ability = this->ability;
                    effect->set_attack(2, ability);
                    effect->duration = radiation_bit_duration;
                    FieldVec4A bit_position;
                    bit_position = center;

                    switch (i)
                    {
                    case 0:
                        bit_position.x -= 45.0f * direction.z;
                        bit_position.z += 45.0f * direction.x;
                        break;
                    case 1:
                        bit_position.x -= 15.0f * direction.z;
                        bit_position.x += 40.0f * direction.x;
                        float left_bit_z = bit_position.z + 15.0f * direction.x;
                        bit_position.z = left_bit_z;
                        bit_position.z = left_bit_z + 40.0f * direction.z;
                        break;
                    case 2:
                        bit_position.x += 15.0f * direction.z;
                        bit_position.x += 40.0f * direction.x;
                        float right_bit_z = bit_position.z - 15.0f * direction.x;
                        bit_position.z = right_bit_z;
                        bit_position.z = right_bit_z + 40.0f * direction.z;
                        break;
                    default:
                        bit_position.x += 45.0f * direction.z;
                        bit_position.z -= 45.0f * direction.x;
                        break;
                    }

                    effect->position = bit_position;
                    effect->rotation = new_rotation;
                    effect->direction = direction;
                    effect->takes_rotation_direction = 0;
                    has_failed = 1;
                    effect->unk458[0] = 0;
                    effect->ability_data = (s32)bit_data;
                    effect->bit_index = i;

                    if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)bit_data, 2),
                                            battle_get_indexed_entry((BattleIndexedData*)bit_data, 3), 0, 0) &
                        0xFF)
                    {
                        BattleEffectManager* manager = g_battle->app->effects;
                        s32 effect_slot = manager->add(effect, 1, 2);

                        if (effect_slot >= 0)
                        {
                            float chain_bonus = from_sixteenths(get_chain_bonus());
                            has_failed = 0;
                            effect->power_rate = chain_bonus;
                            effect->pool = 2;
                            effect->slot = effect_slot;
                            radiation_bits[i].pool = 2;
                            radiation_bits[i].slot = effect_slot;
                            radiation_bits[i].serial = manager->get_serial(2, effect_slot);
                        }
                    }

                    if (has_failed)
                    {
                        effect->destroy();
                        effect = 0;
                        FlushCache(0);
                    }
                }

                radiation_bits[i].object = effect;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
