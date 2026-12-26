#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/fate_enchant_weapon.h"
#include "overlays/3454-00/skills/fayt.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle278C40Object2;
class Battle2A0720Object4;

extern float D_3E0590[];
extern u8 D_3E05E0[];

struct N57Owner2F0C
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2EB8];
    u32 unk2f0c;
};

struct N57Owner2F24
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2ED0];
    u32 unk2f24;
};

extern u8 D_15BE40[];

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

// TODO: this one only matches with these pragmas; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

/** @brief Destroy the object. */
BattleDivineWeaponAngel::~BattleDivineWeaponAngel()
{
}

/**
 * @brief Stop the side step attack: end its sounds and fade its hit effect out if it has not hit yet.
 */
void BattleFaytActor::stop_sidestep_attack()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded && battle_get_part_frame((BattlePartSet*)effect->part_set.parts) <= 50.0f)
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
}

struct Battle2B17D0Object5
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct Battle2B17D0Object4
{
    u8 unk00[0x10];
};

struct Battle2B17D0Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Get the radius of an actor's body.
 * @param actor Actor to read.
 * @return Radius.
 */
static inline float body_radius(const BattleActor* actor)
{
    return actor->radius;
}

/**
 * @brief Update the ability in which Fayt steps to one side of his target and then strikes.
 *
 * The side with more free room is chosen, or a random one when both are free.
 *
 */
void BattleFaytActor::update_sidestep_attack()
{
    FieldVec4A origin;
    Battle2B17D0Object4 forward;
    FieldVec4A left_direction;
    FieldVec4A right_direction;
    FieldVec4A zero;
    Battle2B17D0Object5 sine_cosine;
    Battle2B17D0Object6 hit;
    FieldVec4A velocity;
    u8 dodge_motion;

    switch (action_counter2)
    {
    case 0:
        ((BattleFaytActor*)((void*)this))->end_enchant_weapon();
        ability_effect.object = 0;
        ability_active = 1;
        action_counter2++;
        origin = position;
        float height = this->height;
        origin.y -= 0.25f * height;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction((FieldVec4A*)&forward);
        clear_vector((LibVector4*)&zero);
        float angle = battle_get_angle_between(&zero, (FieldVec4A*)&forward, 0);
        float step = 0.80285144f;
        float left = angle - step;
        float right = step + angle;
        lib_compute_sine_cosine_pair_degree9(left, (LibVector4*)&sine_cosine);
        clear_vector((LibVector4*)&left_direction);
        left_direction.x = sine_cosine.unk08;
        left_direction.z = sine_cosine.unk0c;
        lib_normalize_vector3((float*)&left_direction);
        lib_compute_sine_cosine_pair_degree9(right, (LibVector4*)&sine_cosine);
        clear_vector((LibVector4*)&right_direction);
        right_direction.x = sine_cosine.unk08;
        right_direction.z = sine_cosine.unk0c;
        lib_normalize_vector3((float*)&right_direction);
        g_ground_test_radius = 5.0f;
        float left_distance = cast_battle_ray(&origin, &left_direction, &hit, 1, this, 1, 500.0f, 100.0f);
        float right_distance = cast_battle_ray(&origin, &right_direction, &hit, 1, this, 1, 500.0f, 100.0f);
        *(s32*)&g_ground_test_radius = 0;

        if (left_distance == -1.0f && right_distance == -1.0f)
        {
            if ((resident_next_random_word() & 0xFF) <= 0x7F)
            {
                dodge_motion = 0xE;
                velocity = left_direction;
            }
            else
            {
                dodge_motion = 0xD;
                velocity = right_direction;
            }
        }
        else if (left_distance == -1.0f)
        {
            dodge_motion = 0xE;
            velocity = left_direction;
        }
        else if (right_distance == -1.0f)
        {
            dodge_motion = 0xD;
            velocity = right_direction;
        }
        else if (!(left_distance < right_distance))
        {
            dodge_motion = 0xE;
            velocity = left_direction;
        }
        else
        {
            dodge_motion = 0xD;
            velocity = right_direction;
        }

        float speed = 0.5f * body_radius(target);
        speed = ee_max(speed, 12.0f);
        speed = ee_min(speed, 30.0f);
        velocity.x *= speed;
        velocity.y = -8.5f;
        velocity.z *= speed;
        dodge_velocity = velocity;
        this->dodge_motion = dodge_motion;

        if (brief_invincibility_timer < 60.0f)
        {
            brief_invincibility_timer = 60.0f;
            has_dodge_invincibility = 0;
        }
    case 1:
        if (update_dodge_step((Battle278C40Object2*)this) != 0)
        {
            set_motion(((BattlePlayerActor*)((void*)this))->find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
            action_counter2++;
            BattleIndexedData* record = &ability_data[((BattlePlayerActor*)((void*)this))->find_ability_slot(ability)];
            release_sequencer(3);

            sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, (s32)5)));
            BattleAttackSettings settings;
            settings.data = record;
            settings.model_entry = 0;
            settings.shape_entry = 1;
            settings.animation_entry = 2;
            settings.position = &position;
            settings.rotation = &rotation;
            settings.attacker = this;
            settings.target = target;
            settings.attack_kind = 2;
            settings.attack_index = ability;
            settings.hit_interval = 8.0f;
            BattleGeneralAttack* attack = create_attack_from_settings(&settings);

            if (attack != 0)
            {
                attack->power_rate = from_sixteenths(get_chain_bonus());
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E05D0);
                attack->add_window((s32)4, (float)26.0f, (float)45.0f);
                ability_effect.pool = settings.pool;
                ability_effect.slot = settings.slot;
                ability_effect.serial = settings.serial;
            }

            ability_effect.object = (BattleGeneralAttack*)attack;
        }

        ((BattleActor*)((void*)this))->turn_to_actor((BattleActor*)((void*)target), (float)0.0f);
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)((void*)this), (s32)0);
            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet.
 */
void BattleFaytActor::func_002B1CE0()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded && battle_get_part_frame((BattlePartSet*)effect->part_set.parts) <= 57.0f)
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
}

/**
 * @brief Update the ability in which Fayt hits twice in one motion. The second hit pushes harder.
 *
 * TODO: My guess is that this is the skill Side Kick.
 */
void BattleFaytActor::func_002B1DD0()
{
    switch (action_step)
    {
    case 0:
    {
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* record = &ability_data[find_ability_slot(ability)];

        release_sequencer(3);

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 5));
        BattleAttackSettings settings;
        settings.model_entry = 0;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.position = &position;
        settings.data = record;
        settings.rotation = &rotation;
        settings.emitter_count = 9;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 8.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 21.0f, 41.0f);
            s32 window = attack->add_window(8, 57.0f, 87.0f);
            attack->set_window_knockback_resistance(window, 0x20);
            attack->set_window_sound(window, 0x18D);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);
        }

        break;
    }
}

struct Battle2B2050Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle2B2050Object2 D_3E05A0[];

/**
 * @brief Create the hit effect of one of the three strikes.
 * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
 */
void BattleFaytActor::create_blade_reactor_attack(s32 strike)
{
    float height;
    float distance;
    FieldVec4A position;
    FieldVec4A forward;
    s32 second;
    s32 third;
    s32 first = strike * 3;
    second = first + 1;
    third = second + 1;
    position = this->position;

    if (strike != 0)
    {
        height = position.y;
        ((FieldVec4B*)&this->rotation)->lib_quaternion_inverse_z_direction(&forward);
        LibTransform* node = (LibTransform*)lib_find_named_entry(model, (char*)D_3E05E0);

        if (node->matrix_ready == 0)
        {
            node->update_transform_matrix();
        }

        position.x = node->transform.m[0][3];
        position.y = node->transform.m[1][3];
        position.z = node->transform.m[2][3];
        position.w = 1.0f;

        if (strike == 1)
        {
            distance = 90.1f;
        }

        if (strike == 2)
        {
            distance = 238.4f;
        }

        position.x -= forward.x * distance;
        position.y = height;
        position.z -= forward.z * distance;
    }

    const Battle2B2050Object2* row = &D_3E05A0[strike];
    s32 life = row->unk0c;
    float start_frame = row->unk00;
    float end_frame = row->unk04;
    float radius = row->unk08;
    BattleAttackSettings settings;
    s32 slot = find_ability_slot(ability);
    settings.model_entry = first;
    settings.animation_entry = second;
    settings.shape_entry = third;
    settings.data = (BattleIndexedData*)&ability_data[slot];
    settings.position = &position;
    settings.rotation = &rotation;
    settings.parent = model;
    settings.attacker = this;
    settings.target = target;
    settings.attack_kind = 2;
    settings.attack_index = ability;
    settings.hit_interval = radius;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        attack->power_rate = from_sixteenths(get_chain_bonus());

        if (strike != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E05E8);
        }

        attack->add_window((s8)4, start_frame, end_frame);
        attack->power = life;
    }
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Update the ability with three strikes that are chained by a button and paid with fury.
 *
 * The wait before a strike gets shorter with the level of the ability. Without a player the later strikes need an earlier hit and some luck.
 *
 */
void BattleFaytActor::update_blade_reactor()
{
    float wait_time;
    float last_wait_time;
    u8 step = action_step;
    bool has_ended = 0;

    switch (step)
    {
    case 0:
        end_enchant_weapon();
        has_hit_target = 0;
        ability_active = 1;
        set_motion(find_ability_slot((s32)ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        this->sequencer = 0;
        create_blade_reactor_attack(0);
        void* record = &ability_data[find_ability_slot((s32)ability)];

        release_sequencer(3);

        BattleSequencer* sequencer2 = (BattleSequencer*)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB));

        if (sequencer2 != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer2, 300);
        }

        break;
    case 1:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&part_set) < 18.0f))
        {
            action_step = 2;
            unkcc0 = 0.0f;
        }

        break;
    case 2:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        s32 level = get_ability_level(ability);

        if (level <= 9)
        {
            wait_time = 34.0f - 3.4f * (level - 1);
        }
        else
        {
            wait_time = 0.0f;
        }

        if (action_counter3 == 0)
        {
            turn_to_actor((BattleActor*)((void*)target), (0.016666668f * wait_time));
            action_counter3 = 1;
        }

        float timer = unkcc0 + g_frame_ticks;
        unkcc0 = timer;

        if (!(timer < wait_time))
        {
            u8 is_controlled = func_003AC860();
            bool goes_on = 0;

            if (is_controlled != 0)
            {
                if (action_counter2 != 0 && pay_skill_step_fury(0x13, 0, 1) != 0)
                {
                    goes_on = 1;
                }
            }
            else if ((action_counter2 != 0 || (has_hit_target != 0 && resident_random_fraction() <= 0.5f)) && pay_skill_step_fury(0x13, 0, 1) != 0)
            {
                goes_on = 1;
            }

            if (goes_on)
            {
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, (float)97.0f);
                action_step = 5;
                action_counter2 = 0;
                action_counter3 = 0;
                create_blade_reactor_attack(1);
                BattleSequencer* sequencer3 = battle_start_sequencer(
                    this,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xC));

                if (sequencer3 != 0)
                {
                    g_battle->app->sequencers->schedule_release(sequencer3, 300);
                }
            }
            else
            {
                action_step = 3;
            }
        }

        break;
    case 3:
        if (check_chain_input(0x13, 0, -1) != 0 && pay_skill_step_fury(0x13, 0, 1) != 0)
        {
            skip_motion_movement(&part_set);
            battle_set_part_frame(&part_set, (float)97.0f);
            action_step = 5;
            action_counter2 = 0;
            action_counter3 = 0;
            create_blade_reactor_attack(1);
            BattleSequencer* sequencer4 = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xC));

            if (sequencer4 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer4, 300);
            }
        }
        else if (!(battle_get_part_frame(&part_set) < 59.0f))
        {
            action_step = 4;
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&part_set) < 85.0f))
        {
            has_ended = 1;
        }

        break;
    case 5:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame(&part_set) < 114.0f))
        {
            action_step = 6;
            unkcc0 = 0.0f;
        }

        break;
    case 6:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        get_ability_level(ability);

        if (action_counter3 == 0)
        {
            turn_to_actor((BattleActor*)((void*)target), (float)0.0f);
            action_counter3 = 1;
        }

        float timer2 = unkcc0 + g_frame_ticks;
        unkcc0 = timer2;

        if (!(timer2 < 0.0f))
        {
            if (action_counter2 != 0 && pay_skill_step_fury(0x13, 0, 1) != 0)
            {
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, (float)115.0f);
                action_step = 8;
                action_counter2 = 0;
                action_counter3 = 0;
                BattleSequencer* sequencer5 = battle_start_sequencer(
                    this,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xD));

                if (sequencer5 != 0)
                {
                    g_battle->app->sequencers->schedule_release(sequencer5, 300);
                }
            }
            else
            {
                action_step = 7;
            }
        }

        break;
    case 7:
        if (check_chain_input(0x13, 0, -1) != 0 && pay_skill_step_fury(0x13, 0, 1) != 0)
        {
            action_step = 8;
            action_counter2 = 0;
            action_counter3 = 0;
            BattleSequencer* sequencer6 = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xD));

            if (sequencer6 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer6, 300);
            }
        }
        else if (!(battle_get_part_frame(&part_set) < 151.0f))
        {
            has_ended = 1;
        }

        break;
    case 8:
        if (!(battle_get_part_frame(&part_set) < 140.0f))
        {
            action_step = 9;
            unkcc0 = 0.0f;
        }

        break;
    case 9:
        s32 level2 = get_ability_level(ability);

        if (level2 <= 9)
        {
            last_wait_time = 18.0f - 1.8f * (level2 - 1);
        }
        else
        {
            last_wait_time = 0.0f;
        }

        float timer3 = unkcc0 + g_frame_ticks;
        unkcc0 = timer3;

        if (!(timer3 < last_wait_time))
        {
            skip_motion_movement(&part_set);
            battle_set_part_frame(&part_set, (float)158.0f);
            action_step = 10;
            create_blade_reactor_attack(2);
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            has_ended = 1;
        }

        break;
    }

    if (has_ended)
    {
        ability_active = 0;
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);
    }
}
