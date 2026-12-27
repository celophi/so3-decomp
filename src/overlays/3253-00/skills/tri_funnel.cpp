#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/tri_funnel_object.h"
#include "overlays/3253-00/skills/skill_inlines.h"
#include "overlays/lib/vector.h"

struct BattleIndexedData;

/**
 * @brief Tell the fish, the ball and the bee to leave, and forget them.
 */
void BattleRogerActor::end_tri_funnel()
{
    BattleTriFunnelFish* fish = tri_funnel_fish.object;

    if (fish != 0)
    {
        bool is_loaded = tri_funnel_fish.is_registered();

        if (is_loaded)
        {
            fish->is_ending = 1;
        }
    }

    BattleTriFunnelBall* ball = tri_funnel_ball.object;

    if (ball != 0)
    {
        bool is_loaded = tri_funnel_ball.is_registered();

        if (is_loaded)
        {
            ball->is_ending = 1;
        }
    }

    BattleTriFunnelBee* bee = tri_funnel_bee.object;

    if (bee != 0)
    {
        bool is_loaded = tri_funnel_bee.is_registered();

        if (is_loaded)
        {
            bee->is_ending = 1;
        }
    }

    tri_funnel_fish.clear();
    tri_funnel_ball.clear();
    tri_funnel_bee.clear();
}

/**
 * @brief Update the ability that sends out the fish, the ball and the bee. They stay for 5 to 12 seconds, depending on the level.
 * @param actor Roger.
 */
void update_tri_funnel(void* actor)
{
    BattleRogerActor* self = (BattleRogerActor*)actor;
    FieldVec4A position;
    FieldVec4A forward;
    FieldVec4A rotation;
    FieldVec4A size;
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        BattleSequencer* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        self->end_tri_funnel();
        self->stop_roger_skill_effects();
        self->ability_active = 1;
        self->has_placed_object = 0;
        self->set_motion(self->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->unkcc0 = 0;
        self->release_sequencer(3);

        self->sequencer = battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[self->find_ability_slot(self->ability)]), 0xC));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (66, g_tri_funnel_cpp_name) BattleDebugText, g_tri_funnel_sequencer_text);
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->action_step = step + 1;
            return;
        }

        if (!(self->motion_player.get_frame() < 58.0f))
        {
            self->action_step++;
            s32 level = self->get_ability_level(0x5C);

            if (level < 0)
            {
                level = -level;
            }

            float duration;

            switch (level)
            {
            case 0:
                duration = 0.0f;
                break;
            case 3:
            case 2:
            case 1:
                duration = 300.0f;
                break;
            case 7:
            case 6:
            case 5:
            case 4:
                duration = 480.0f;
                break;
            default:
                duration = 720.0f;
                break;
            }

            BattleIndexedData* record = &self->ability_data[self->find_ability_slot(self->ability)];
            LibTransform* hand_node = (LibTransform*)self->left_hand_joint;

            if (hand_node == 0)
            {
                debug_report_error(114, g_tri_funnel_cpp_name, 0x18A88, 0, 0, 0, 0);
            }

            if (!hand_node->matrix_ready)
            {
                hand_node->update_transform_matrix();
            }

            position.x = hand_node->transform.m[0][3];
            position.y = hand_node->transform.m[1][3];
            position.z = hand_node->transform.m[2][3];
            position.w = 1.0f;
            rotation = self->rotation;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&forward);
            size.x = 1.5f;
            size.y = 1.5f;
            size.z = 1.5f;
            size.w = 1.0f;
            BattleEffectManager* effects = get_effect_manager();
            BattleTriFunnelFish* fish = new (130, g_tri_funnel_cpp_name) BattleTriFunnelFish;

            if (fish != 0)
            {
                fish->set_actors(self, self);
                bool has_failed = 1;
                s32 ability = self->ability;
                fish->set_attack(2, ability);
                fish->position = position;
                fish->direction = forward;
                fish->takes_rotation_direction = 0;
                fish->rotation = rotation;
                fish->record = record;
                fish->model_scale = size;
                fish->duration = duration;

                if (fish->load((void*)battle_get_indexed_entry(record, 4), 0, 0) & 0xFF)
                {
                    s32 slot = effects->add(fish, 1, 2);

                    if (slot >= 0)
                    {
                        fish->pool = 2;
                        has_failed = 0;
                        fish->slot = slot;
                        self->tri_funnel_fish.pool = 2;
                        self->tri_funnel_fish.slot = slot;
                        self->tri_funnel_fish.serial = effects->get_serial(2, slot);
                    }
                }

                if (has_failed)
                {
                    fish->destroy();
                    fish = 0;
                    FlushCache(0);
                }
            }

            self->tri_funnel_fish.object = fish;

            if (fish == 0)
            {
                battle_show_debug_text(new (162, g_tri_funnel_cpp_name) BattleDebugText, g_tri_funnel_fish_text);
            }

            BattleTriFunnelBall* ball = new (167, g_tri_funnel_cpp_name) BattleTriFunnelBall;

            if (ball != 0)
            {
                ball->set_actors(self, self);
                bool has_failed = 1;
                s32 ability = self->ability;
                ball->set_attack(2, ability);
                ball->position = position;
                ball->base_position = position;
                ball->direction = forward;
                ball->takes_rotation_direction = 0;
                ball->rotation = rotation;
                ball->record = record;
                ball->model_scale = size;
                ball->duration = duration;

                if (ball->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
                {
                    s32 slot = effects->add(ball, 1, 2);

                    if (slot >= 0)
                    {
                        ball->pool = 2;
                        has_failed = 0;
                        ball->slot = slot;
                        self->tri_funnel_ball.pool = 2;
                        self->tri_funnel_ball.slot = slot;
                        self->tri_funnel_ball.serial = effects->get_serial(2, slot);
                    }
                }

                if (has_failed)
                {
                    ball->destroy();
                    ball = 0;
                    FlushCache(0);
                }
            }

            self->tri_funnel_ball.object = ball;

            if (ball == 0)
            {
                battle_show_debug_text(new (199, g_tri_funnel_cpp_name) BattleDebugText, g_tri_funnel_ball_text);
            }

            BattleTriFunnelBee* bee = new (204, g_tri_funnel_cpp_name) BattleTriFunnelBee;

            if (bee != 0)
            {
                bee->set_actors(self, self);
                bool has_failed = 1;
                s32 ability = self->ability;
                bee->set_attack(2, ability);
                bee->position = position;
                bee->direction = forward;
                bee->takes_rotation_direction = 0;
                bee->rotation = rotation;
                bee->record = record;
                bee->model_scale = size;
                bee->duration = duration;

                if (bee->load((void*)battle_get_indexed_entry(record, 2), battle_get_indexed_entry(record, 3), 0, 0) & 0xFF)
                {
                    s32 slot = effects->add(bee, 1, 2);

                    if (slot >= 0)
                    {
                        bee->pool = 2;
                        has_failed = 0;
                        bee->slot = slot;
                        self->tri_funnel_bee.pool = 2;
                        self->tri_funnel_bee.slot = slot;
                        self->tri_funnel_bee.serial = effects->get_serial(2, slot);
                    }
                }

                if (has_failed)
                {
                    bee->destroy();
                    bee = 0;
                    FlushCache(0);
                }
            }

            self->tri_funnel_bee.object = bee;

            if (bee == 0)
            {
                battle_show_debug_text(new (236, g_tri_funnel_cpp_name) BattleDebugText, g_tri_funnel_bee_text);
            }

            self->tri_funnel_duration = 30.0f + duration;
        }

        break;
    default:
        if (self->motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->release_sequencer(3);
        }

        break;
    }
}
