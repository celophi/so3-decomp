#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/tri_funnel_object.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class Battle2B2050Object;
struct Battle2BF720Object2;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

float func_004E7600(void* object0, void* object1);

/**
 * @brief Tell the fish, the ball and the bee to leave, and forget them.
 * @param self Roger.
 */
void end_tri_funnel(BattleRogerActor* self)
{
    BattleTriFunnelFish* fish = self->tri_funnel_fish.object;

    if (fish != 0)
    {
        bool is_loaded = self->tri_funnel_fish.is_registered();

        if (is_loaded)
        {
            fish->is_ending = 1;
        }
    }

    BattleTriFunnelBall* ball = self->tri_funnel_ball.object;

    if (ball != 0)
    {
        bool is_loaded = self->tri_funnel_ball.is_registered();

        if (is_loaded)
        {
            ball->is_ending = 1;
        }
    }

    BattleTriFunnelBee* bee = self->tri_funnel_bee.object;

    if (bee != 0)
    {
        bool is_loaded = self->tri_funnel_bee.is_registered();

        if (is_loaded)
        {
            bee->is_ending = 1;
        }
    }

    self->tri_funnel_fish.clear();
    self->tri_funnel_ball.clear();
    self->tri_funnel_bee.clear();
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
        self->unkcda = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->unkcda = 0;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->unkcc0 = 0;
        void* last_sequencer = self->sequencer;

        if (last_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[find_ability_slot(self, self->ability)]), 0xC));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (66, D_3E2A58) BattleDebugText, D_3E2A70);
        }

        break;
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->action_step = step + 1;
            return;
        }

        if (!(battle_get_part_frame(&self->part_set) < 58.0f))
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

            BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
            LibTransform* hand_node = (LibTransform*)self->left_hand_joint;

            if (hand_node == 0)
            {
                func_115C20(114, D_3E2A58, 0x18A88, 0, 0, 0, 0);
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
            func_004E7600(&rotation, &forward);
            size.x = 1.5f;
            size.y = 1.5f;
            size.z = 1.5f;
            size.w = 1.0f;
            Battle243E90Object3* effects = get_effect_manager();
            BattleTriFunnelFish* fish = new (130, D_3E2A58) BattleTriFunnelFish;

            if (fish != 0)
            {
                fish->target = self;
                fish->unk338 = self;
                static_cast<BattleEffectOwner&>(*fish).link_owner();
                bool has_failed = 1;
                s32 ability = self->ability;
                fish->attack_kind = 2;
                fish->attack_index = ability;
                fish->position = position;
                fish->direction = forward;
                fish->takes_rotation_direction = 0;
                fish->rotation = rotation;
                fish->record = record;
                fish->model_scale = size;
                fish->duration = duration;

                if (fish->load((void*)battle_get_indexed_entry(record, 4), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect(effects, fish, 1, 2);

                    if (slot >= 0)
                    {
                        fish->unk290 = 2;
                        has_failed = 0;
                        fish->unk294 = slot;
                        self->tri_funnel_fish.pool = 2;
                        self->tri_funnel_fish.slot = slot;
                        self->tri_funnel_fish.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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
                battle_show_debug_text(new (162, D_3E2A58) BattleDebugText, D_3E2A90);
            }

            BattleTriFunnelBall* ball = new (167, D_3E2A58) BattleTriFunnelBall;

            if (ball != 0)
            {
                ball->target = self;
                ball->unk338 = self;
                static_cast<BattleEffectOwner&>(*ball).link_owner();
                bool has_failed = 1;
                s32 ability = self->ability;
                ball->attack_kind = 2;
                ball->attack_index = ability;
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
                    s32 slot = battle_add_effect(effects, ball, 1, 2);

                    if (slot >= 0)
                    {
                        ball->unk290 = 2;
                        has_failed = 0;
                        ball->unk294 = slot;
                        self->tri_funnel_ball.pool = 2;
                        self->tri_funnel_ball.slot = slot;
                        self->tri_funnel_ball.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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
                battle_show_debug_text(new (199, D_3E2A58) BattleDebugText, D_3E2AB0);
            }

            BattleTriFunnelBee* bee = new (204, D_3E2A58) BattleTriFunnelBee;

            if (bee != 0)
            {
                bee->target = self;
                bee->unk338 = self;
                static_cast<BattleEffectOwner&>(*bee).link_owner();
                bool has_failed = 1;
                s32 ability = self->ability;
                bee->attack_kind = 2;
                bee->attack_index = ability;
                bee->position = position;
                bee->direction = forward;
                bee->takes_rotation_direction = 0;
                bee->rotation = rotation;
                bee->record = record;
                bee->model_scale = size;
                bee->duration = duration;

                if (bee->load((void*)battle_get_indexed_entry(record, 2), battle_get_indexed_entry(record, 3), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect(effects, bee, 1, 2);

                    if (slot >= 0)
                    {
                        bee->unk290 = 2;
                        has_failed = 0;
                        bee->unk294 = slot;
                        self->tri_funnel_bee.pool = 2;
                        self->tri_funnel_bee.slot = slot;
                        self->tri_funnel_bee.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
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
                battle_show_debug_text(new (236, D_3E2A58) BattleDebugText, D_3E2AD0);
            }

            self->tri_funnel_duration = 30.0f + duration;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* sequencer3 = self->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
