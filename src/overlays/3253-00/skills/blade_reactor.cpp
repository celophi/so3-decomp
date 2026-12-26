#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/fate_enchant_weapon.h"
#include "overlays/3253-00/skills/fayt.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

class Battle278C40Object2;
class Battle2A0720Object4;

extern float D_3E1F20[];

float func_004E7600(void* object0, void* object1);

struct N57Owner2F0C
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2E98];
    u32 unk2f0c;
};

struct N57Owner2F24
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2EB0];
    u32 unk2f24;
};

extern u8 D_1575F0[];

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

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

struct Battle2B17D0Object3Bits546
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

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
 *
 * TODO: My guess is that this is the skill Reflection.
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
    FieldVec4A position;
    FieldVec4A rotation;
    u8 dodge_motion;

    switch (action_counter2)
    {
    case 0:
        end_enchant_weapon();
        ability_effect.object = 0;
        ability_active = 1;
        action_counter2++;
        origin = this->position;
        float height = this->height;
        origin.y -= 0.25f * height;
        func_004E7600(&this->rotation, &forward);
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
        }
    case 1:
        if (update_dodge_step((Battle278C40Object2*)this) != 0)
        {
            set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
            action_counter2++;
            BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];
            BattleSequencer* sequencer = this->sequencer;

            release_sequencer(3);

            this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 5));

            if (this->sequencer == 0)
            {
                battle_show_debug_text(new (170, D_3E1F60) BattleDebugText, D_3E1F80);
            }

            BattleGeneralAttack* attack = new (174, D_3E1F60) BattleGeneralAttack;

            if (attack != 0)
            {
                attack->set_actors(target, this);
                s32 ability = this->ability;
                attack->set_attack(2, ability);
                position = this->position;
                attack->position = position;
                rotation = this->rotation;
                attack->rotation = rotation;
                s32 shape_source = battle_get_indexed_entry(record, 1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0)
                {
                    if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 2), shape_data, 1) & 0xFF)
                    {
                        BattleEffectManager* effects = g_battle->app->effects;
                        s32 slot = effects->add(attack, 1, 2);

                        if (slot >= 0)
                        {
                            attack->pool = 2;
                            attack->slot = slot;
                            attack->hit_interval = 8.0f;
                            has_failed = 0;
                            attack->add_window(4, 26.0f, 45.0f);
                            ability_effect.pool = 2;
                            ability_effect.slot = slot;
                            ability_effect.serial = effects->get_serial(2, slot);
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

            ability_effect.object = attack;

            if (attack == 0)
            {
                battle_show_debug_text(new (222, D_3E1F60) BattleDebugText, D_3E1FA0);
            }
        }

        turn_to_actor((BattleActor*)(target), 0.0f);
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet.
 */
void BattleFaytActor::func_002B7190()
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

            ability_effect.object = 0;
            ability_effect.pool = -1;
            ability_effect.slot = -1;
            ability_effect.serial = -1;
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
void BattleFaytActor::func_002B7280()
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
        end_enchant_weapon();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* record = &ability_data[find_ability_slot(this->ability)];

        release_sequencer(3);

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(record, 5));

        if (this->sequencer == 0)
        {
            battle_show_debug_text(new (64, D_3E1FC0) BattleDebugText, D_3E1FE0);
        }

        BattleGeneralAttack* attack = new (68, D_3E1FC0) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            attack->position = position = this->position;
            attack->rotation = rotation = this->rotation;
            attack->emitter_count = 9;
            s32 shape_source = battle_get_indexed_entry(record, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(record, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        attack->slot = slot;
                        attack->hit_interval = 8.0f;
                        has_failed = 0;
                        attack->add_window(4, 21.0f, 41.0f);
                        s32 window = attack->add_window(8, 57.0f, 87.0f);
                        attack->set_window_knockback_resistance(window, 0x20);
                        attack->set_window_sound(window, 0x153);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = effects->get_serial(2, slot);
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

        ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (121, D_3E1FC0) BattleDebugText, D_3E2000);
        }

        break;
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

class Battle2B2050Object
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

struct Battle2B2050Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/** When one strike of the blade reactor hits, and how often. */
struct BladeReactorTiming
{
    float start_frame;
    float end_frame;
    float hit_interval;
};

extern BladeReactorTiming D_3E1F30[];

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
    FieldVec4A rotation;
    s32 second;
    s32 third;
    s32 first = strike * 3;
    second = first + 1;
    third = second + 1;
    position = this->position;

    if (strike != 0)
    {
        height = position.y;
        func_004E7600(&this->rotation, &forward);
        Battle2B2050Object* node = (Battle2B2050Object*)lib_find_named_entry(model, D_3E2020);

        if (node->unk61 == 0)
        {
            node->func_slot60();
        }

        position.x = node->unk9c;
        position.y = node->unkac;
        position.z = node->unkbc;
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

    const BladeReactorTiming* row = &D_3E1F30[strike];
    float start_frame = row->start_frame;
    float end_frame = row->end_frame;
    float hit_interval = row->hit_interval;
    BattleGeneralAttack* attack = new (404, D_3E2030) BattleGeneralAttack;

    if (attack != 0)
    {
        attack->set_actors(target, this);
        s32 ability = this->ability;
        attack->set_attack(2, ability);
        attack->position = position;
        attack->rotation = rotation = this->rotation;
        attack->model->linked = model;
        BattleIndexedData* data = &ability_data[find_ability_slot(this->ability)];
        s32 shape_source = battle_get_indexed_entry(data, third);
        s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, third + 1) - shape_source);
        bool has_failed = 1;

        if (shape_data != 0)
        {
            if (attack->load((void*)battle_get_indexed_entry(data, first), battle_get_indexed_entry(data, second), shape_data, 1) & 0xFF)
            {
                s32 slot = g_battle->app->effects->add(attack, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    attack->pool = 4;
                    attack->slot = slot;

                    if (strike != 0)
                    {
                        attack->shape_follows_node = 1;
                        attack->shape_node = (void*)lib_find_named_entry(attack->model, D_3E2048);
                    }

                    attack->hit_interval = hit_interval;
                    attack->add_window(4, start_frame, end_frame);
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

    switch (strike)
    {
    case 0:
        if (attack == 0)
        {
            battle_show_debug_text(new (453, D_3E2030) BattleDebugText, D_3E2060);
        }

        break;
    case 1:
        if (attack == 0)
        {
            battle_show_debug_text(new (456, D_3E2030) BattleDebugText, D_3E2080);
        }

        break;
    default:
        if (attack == 0)
        {
            battle_show_debug_text(new (459, D_3E2030) BattleDebugText, D_3E20A0);
        }

        break;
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
        ability_active = 1;
        set_motion(find_ability_slot((s32)ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step = 1;
        this->sequencer = 0;
        create_blade_reactor_attack(0);
        void* record = &ability_data[find_ability_slot((s32)ability)];

        release_sequencer(3);

        BattleSequencer* last_sequencer = (BattleSequencer*)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)record, 0xB));

        if (last_sequencer == 0)
        {
            battle_show_debug_text(new (116, D_3E2030) BattleDebugText, D_3E20C0);
        }

        if (last_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(last_sequencer, 300);
        }

        break;
    case 1:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 18.0f))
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
            if (action_counter2 != 0 && pay_skill_step_fury(0x13, 0, 1) != 0)
            {
                skip_motion_movement((BattlePartSet*)part_set.parts);
                battle_set_part_frame((BattlePartSet*)((void*)part_set.parts), (float)97.0f);
                action_step = 5;
                action_counter2 = 0;
                action_counter3 = 0;
                create_blade_reactor_attack(1);
                BattleSequencer* sequencer3 = battle_start_sequencer(
                    this,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xC));

                if (sequencer3 == 0)
                {
                    battle_show_debug_text(new (173, D_3E2030) BattleDebugText, D_3E20E0);
                }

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
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)((void*)part_set.parts), (float)97.0f);
            action_step = 5;
            action_counter2 = 0;
            action_counter3 = 0;
            create_blade_reactor_attack(1);
            BattleSequencer* sequencer4 = battle_start_sequencer(
                this, (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xC));

            if (sequencer4 == 0)
            {
                battle_show_debug_text(new (201, D_3E2030) BattleDebugText, D_3E20E0);
            }

            if (sequencer4 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer4, 300);
            }
        }
        else if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 59.0f))
        {
            action_step = 4;
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 85.0f))
        {
            has_ended = 1;
        }

        break;
    case 5:
        if (action_counter2 == 0 && check_chain_input(0x13, 0, -1) != 0)
        {
            action_counter2 = 1;
        }

        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 114.0f))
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
                skip_motion_movement((BattlePartSet*)part_set.parts);
                battle_set_part_frame((BattlePartSet*)((void*)part_set.parts), (float)115.0f);
                action_step = 8;
                action_counter2 = 0;
                action_counter3 = 0;
                BattleSequencer* sequencer5 = battle_start_sequencer(
                    this,
                    (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)(&ability_data[find_ability_slot((s32)ability)])), 0xD));

                if (sequencer5 == 0)
                {
                    battle_show_debug_text(new (275, D_3E2030) BattleDebugText, D_3E2100);
                }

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

            if (sequencer6 == 0)
            {
                battle_show_debug_text(new (299, D_3E2030) BattleDebugText, D_3E2100);
            }

            if (sequencer6 != 0)
            {
                g_battle->app->sequencers->schedule_release(sequencer6, 300);
            }
        }
        else if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 151.0f))
        {
            has_ended = 1;
        }

        break;
    case 8:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < 140.0f))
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
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)((void*)part_set.parts), (float)158.0f);
            action_step = 10;
            create_blade_reactor_attack(2);
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)part_set.parts)))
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
