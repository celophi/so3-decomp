#include "overlays/3454-00/enemies/earth_pluto.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/battle_field_modifier.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/multi_wave_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;

struct Battle3B1520Object;
struct Battle3B1590Object2;

struct Battle35E4E0Object4
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleEarthPlutoActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 2: breathe with a visible breath and a second one that hits, from frame 100 to 175. */
void BattleEarthPlutoActor::update_skill_2()
{
    Battle35E4E0Object4 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* hit_breath = this->hit_breath;

        if (hit_breath != 0)
        {
            hit_breath->stop();
            this->hit_breath = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        enemy_play_voice(0x1685);
        action_step++;
        break;
    case 1:
        if (battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 100.0f)
        {
            return;
        }
        else
        {
            BattleIndexedData* records = &effect_records;
            s32 i = 0;
            action_step++;
            s32 node = (s32)control_joint3;

            do
            {
                memcpy(&settings, (void*)battle_get_indexed_entry((BattleIndexedData*)records, i + 0x16), 0x160);
                settings.unkb8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x15);

                if (i == 0)
                {
                    this->breath = battle_create_breath(this, &settings, node, 0, 0, 0.0f);
                }
                else
                {
                    settings.unk124 = this;
                    settings.unk128 = 1;
                    settings.unk12c = 0x13;
                    this->hit_breath = battle_create_breath(this, &settings, node, 1, 0, 500.0f);
                }

                i++;
            } while (i < 2);

            if (this->breath != 0)
            {
                this->breath->start_breath_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x1A));
                return;
            }
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 175.0f))
        {
            action_step++;
            BattleBreathObject* breath2 = this->breath;

            if (breath2 != 0)
            {
                breath2->stop();
                this->breath = 0;
            }

            BattleBreathObject* hit_breath2 = this->hit_breath;

            if (hit_breath2 != 0)
            {
                hit_breath2->stop();
                this->hit_breath = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Make the attack in front of the enemy that spreads in three hit windows. */
void BattleEarthPlutoActor::create_earth_pluto_ground_attack()
{
    FieldVec4A* rotation = &this->rotation;
    BattleIndexedData* records = &effect_records;
    BattleAttackSettings settings;
    settings.model_entry = 18;
    settings.rotation = rotation;
    settings.animation_entry = 19;
    settings.shape_entry = 20;
    settings.data = records;
    FieldVec4A direction;
    ((FieldVec4B*)rotation)->lib_quaternion_inverse_z_direction(&direction);
    settings.direction = &direction;
    FieldVec4A position;
    position = this->position;
    position.y = 0.0f;
    vu0_move_along_xyzw(&position, &position, &direction, radius);
    settings.position = &position;
    settings.attacker = this;
    settings.target = target;
    settings.attack_kind = 1;
    settings.attack_index = 18;
    settings.hit_interval = 20.0f;
    BattleGeneralAttack* attack = create_attack_from_settings(&settings);

    if (attack != 0)
    {
        BattleActionData* action_data = (BattleActionData*)this->action_data[action];
        attack->set_window_sound(attack->add_window(4, 32.0f, 80.0f), action_data->hit_sound);
        attack->set_window_sound(attack->add_window(8, 50.0f, 80.0f), action_data->hit_sound);
        attack->set_window_sound(attack->add_window(0x10, 65.0f, 80.0f), action_data->hit_sound);
        ((BattleGeneralAttack*)attack)->start_effect_sequencer((void*)battle_get_indexed_entry(records, 0x1B), 0);
    }

    ground_attack = (Battle35EDF0Object3*)((s32)attack);
}

struct Battle35E930Object3
{
    s32 unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x24];
    s8 unk54;
    u8 unk55[0xB];
    float unk60;
    float unk64;
    s32 unk68;
    float unk6c;
    u8 unk70[0x4];
    s8 unk74;
};

struct Battle35E930Object3Init : Battle35E930Object3
{
    Battle35E930Object3Init()
    {
    func_003B1520((Battle3B1520Object*)this);
    }

    ~Battle35E930Object3Init();
};

struct Battle35E930Object3Made : Battle35E930Object3Init
{
    Battle35E930Object3Made()
    {
    unk00 = (s32)D_16F450;
    *(s32*)&unk60 = 0;
    *(s32*)&unk64 = 0;
    unk68 = 0;
    unk74 = 0;
    }
};

/** @brief Run skill 1: hit the ground, then make rings on it and bend the field at that place. */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleEarthPlutoActor::update_skill_1()
{
    FieldVec4A impact;
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        ground_attack = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        enemy_play_voice(0x1688);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 56.0f))
        {
            action_step++;
            create_earth_pluto_ground_attack();
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 77.0f))
        {
            action_step++;
            ground_attack = 0;
            s32 node = (s32)sound_emitter;
            resident_sound_play_at(g_sound, 0x23E, (LibTransform*)node, 0, 0, 0x7F, 0x5DC);
            impact = position;
            impact.y = 0.0f;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
            vu0_move_along_xyzw(&impact, &impact, &direction, 250.0f);
            FieldVec4A size;
            clear_vector((LibVector4*)&size);
            FieldVec4A end_size;
            clear_vector((LibVector4*)&end_size);
            size.x = size.y = 1500.0f;
            end_size.x = end_size.y = 2000.0f;
            BattleMultiWaveSettings particles;
            BattleWaveRing* layer = particles.rings;
            layer->alpha_speed = -400.0f;
            layer->alpha_acceleration = -250.0f;
            layer->radius = 200.0f;
            layer->height = 0;
            layer->color = 0x70FFFFFF;
            layer->velocity = size;
            layer->acceleration = end_size;
            layer++;
            layer->alpha_speed = -400.0f;
            layer->alpha_acceleration = -250.0f;
            layer->radius = 0.0f;
            layer->height = 0;
            layer->color = 0;
            size.x = size.y = 500.0f;
            end_size.x = end_size.y = 1000.0f;
            layer->velocity = size;
            layer->acceleration = end_size;
            particles.position = impact;
            particles.position.y = -15.0f;
            particles.segment_count = 0x24;
            particles.texture_region = -1;
            particles.end_mode = 0;
            particles.end_limit = 0;
            (s32) battle_create_multi_wave(&particles, 1, 0);
            void* field_model = (void*)g_battle->app->stage_holder->stage->field_modifier;
            Battle35E930Object3* modifier = new (0) Battle35E930Object3Made;

            if (modifier != 0)
            {
                modifier->unk10 = impact;
                modifier->unk20 = 500.0f;
                modifier->unk24 = 100.0f;
                modifier->unk28 = 30.0f;
                modifier->unk2c = 170.0f;
                modifier->unk54 = 2;
                modifier->unk60 = 2.0f;
                modifier->unk64 = 150.0f;
                modifier->unk68 = 0x3E20D97C;
                modifier->unk6c = 152.0f;
                add_field_modifier((Battle3B1590Object2*)field_model, (BattleFieldModifier*)modifier);
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Walk to the target and play a footstep every 40 ticks. */
void BattleEarthPlutoActor::update_approach()
{
    if (g_battle->status->phase <= 6)
    {
        switch (action_step)
        {
        case 0:
            action_timer = 20.0f;
            action_step++;
        case 1:
            float timer = action_timer;

            if (timer <= 0.0f)
            {
                float roll = battle_random_fraction();
                s32 volume = 0x7F - (s32)(48.0f * roll);
                s32 pan = 0x600 - (s32)(3072.0f * roll);

                if (footstep_sound != 0)
                {
                    resident_sound_play_at(g_sound, footstep_sound, sound_emitter, 0, 0, volume, pan);
                }

                timer = 40.0f;
            }

            timer -= g_frame_ticks;
            action_timer = timer;
            break;
        }
    }

    this->BattleEnemyActor::update_approach();
}

struct Battle35EDF0Object3
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Handle a state change: stop both breaths and let the ground attack fade.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleEarthPlutoActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }

        BattleBreathObject* hit_breath = this->hit_breath;

        if (hit_breath != 0)
        {
            hit_breath->stop();
            this->hit_breath = 0;
        }

        Battle35EDF0Object3* attack = ground_attack;

        if (attack != 0)
        {
            attack->unk3a9 = 1;
            attack->unk360 = 0.25f;
            ground_attack = 0;
        }
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}
