#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

/** @brief Destroy the object. */
BattleKuhazanEffect::~BattleKuhazanEffect()
{
}

#pragma push
#pragma auto_inline on
/** @brief Construct a blade of air. */
BattleKuhazanEffect::BattleKuhazanEffect()
{
    state = 0;
}
#pragma pop

struct PointBattle2E6C20Object3
{
    float unk00[4];

    PointBattle2E6C20Object3()
    {
    }
};

/** @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target. */
void BattleAlbelActor::update_albel_kuhazan()
{
    BattleSequencer* old_sequencer;
    s32 ability;
    s32 shape_start;
    LibTransform* hand_node;
    void* effect;
    BattleIndexedData* skill_data;
    bool has_failed;
    s32 slot;
    BattleKuhazanEffect* wave;
    BattleSequencer* running_sequencer;
    BattleSequencer* finished_sequencer;
    s32 shape_data;
    float marker;
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
        prepare_skill();

        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        action_step++;
        release_sequencer(3);

        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&ability_data[find_ability_slot(this->ability)]), (s32)6)));
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 40.0f))
        {
            turn_to_actor(target, (float)0.1f);
            action_step++;
        }

        break;
    case 2:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            hand_node = (LibTransform*)control_joint2;

            if (hand_node->matrix_ready == 0)
            {
                hand_node->update_transform_matrix();
            }

            position.x = hand_node->transform.m[0][3];
            position.y = hand_node->transform.m[1][3];
            position.z = hand_node->transform.m[2][3];
            position.w = 1.0f;
            rotation = this->rotation;
            skill_data = &ability_data[find_ability_slot(this->ability)];
            BattleEffectSettings settings;
            settings.model_entry = 2;
            settings.animation_entry = 3;
            settings.position = &position;
            settings.data = skill_data;
            settings.rotation = &rotation;
            settings.attacker = this;
            settings.target = this;
            effect = create_effect_from_settings(&settings);

            if (effect != 0)
            {
                ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(skill_data, (s32)7), 0);
            }

            wave = new (0) BattleKuhazanEffect;

            if (wave != 0)
            {
                wave->set_actors(target, this);
                ability = this->ability;
                wave->set_attack(2, ability);
                wave->position = position;
                FieldVec4A direction;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
                turn_direction_by_yaw_pitch(&position, (void*)((s32)target + 0x60), (FieldVec4A*)&direction, (float)0.05235988f, (float)0.0f);
                wave->direction = direction;
                wave->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)&wave->rotation, (const float*)&angles);
                shape_start = battle_get_indexed_entry(skill_data, (s32)1);
                shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry(skill_data, (s32)2) - shape_start);
                has_failed = 1;

                if (shape_data != 0 && wave->load((void*)(battle_get_indexed_entry(skill_data, (s32)0)), shape_data, 1) & 0xFF)
                {
                    slot = g_battle->app->effects->add(wave, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        wave->power_rate = from_sixteenths(get_chain_bonus());
                        ((BattleFireBoltEffect*)wave)->start_model_effect_sequencer((void*)battle_get_indexed_entry(skill_data, (s32)8), 0);
                        has_failed = 0;
                        wave->pool = 2;
                        wave->slot = slot;
                    }
                }

                if (has_failed)
                {
                    wave->destroy();
                    FlushCache(0);
                }
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
