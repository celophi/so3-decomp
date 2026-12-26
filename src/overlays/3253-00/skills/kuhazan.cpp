#include "overlays/3253-00/skills/kuhazan.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleGeneralAttack;
struct BattleIndexedData;

float func_004E7600(void* object0, void* object1);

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

/**
 * @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target.
 * @param self Actor to work on.
 */
void update_albel_kuhazan(BattleAlbelActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        prepare_albel_skill(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (59, D_3E4788) BattleDebugText, D_3E47A0);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 40.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.1f);
            self->action_step++;
        }

        break;
    case 2:
    {
        float marker;
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            Battle2B2050Object* hand_node = (Battle2B2050Object*)self->control_joint2;
            check_joint(hand_node, 83, D_3E4788);

            if (hand_node->unk61 == 0)
            {
                hand_node->func_slot60();
            }

            FieldVec4A position;
            position.x = hand_node->unk9c;
            position.y = hand_node->unkac;
            position.z = hand_node->unkbc;
            position.w = 1.0f;
            FieldVec4A rotation = self->rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            BattleEffect* smoke = new (97, D_3E4788) BattleEffect;

            if (smoke != 0)
            {
                smoke->position = position;
                smoke->rotation = rotation;
                smoke->unk458[0] = 0;

                if (smoke->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, smoke, 1, 2);

                    if (slot >= 0)
                    {
                        start_effect_sequencer((BattleGeneralAttack*)smoke, (void*)battle_get_indexed_entry(data, 7), 0);
                        smoke->ends_itself = 1;
                        smoke->set_range(3, 0);
                        smoke->unk290 = 2;
                        smoke->unk294 = slot;
                        smoke->waits_for_particles = 1;
                    }
                    else
                    {
                        delete smoke;
                        smoke = 0;
                        FlushCache(0);
                    }
                }
                else
                {
                    delete smoke;
                    smoke = 0;
                    FlushCache(0);
                }
            }

            if (smoke == 0)
            {
                battle_show_debug_text(new (124, D_3E4788) BattleDebugText, D_3E47C0);
            }

            BattleKuhazanEffect* wave = new (127, D_3E4788) BattleKuhazanEffect;

            if (wave != 0)
            {
                set_effect_actors(*wave, self->target, self);
                set_effect_attack(*wave, 2, self->ability);
                wave->position = position;
                FieldVec4A direction;
                func_004E7600(&rotation, &direction);
                turn_direction_by_yaw_pitch(&position, &self->target->position, (Battle3AE190Object*)&direction, 0.05235988f, 0.0f);
                wave->direction = direction;
                wave->takes_rotation_direction = 0;
                FieldVec4A angles;
                clear_vector((LibVector4*)&angles);
                func_004E9850(&angles, &direction, 0.0f);
                func_004E8EE0(&wave->rotation, &angles);
                s32 shape_source = battle_get_indexed_entry(data, 1);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && wave->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, wave, 1, 2);

                    if (slot >= 0)
                    {
                        start_model_effect_sequencer((BattleFireBoltEffect*)wave, (void*)battle_get_indexed_entry(data, 8), 0);
                        has_failed = 0;
                        wave->unk290 = 2;
                        wave->unk294 = slot;
                    }
                }

                if (has_failed)
                {
                    wave->destroy();
                    wave = 0;
                    FlushCache(0);
                }
            }

            if (wave == 0)
            {
                battle_show_debug_text(new (168, D_3E4788) BattleDebugText, D_3E47D0);
            }

            self->action_step++;
        }

        break;
    }
    default:
    {
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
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
}
