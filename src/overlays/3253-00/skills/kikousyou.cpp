#include "overlays/3253-00/skills/kikousyou.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/kikousyou_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
struct BattleIndexedData;

extern u8 D_3E45A8[];
extern u8 D_3E4688[];

float func_004E7600(void* object0, void* object1);

/** @brief Destroy the effect with its burst of sparks. */
BattleKikousyouEffect::~BattleKikousyouEffect()
{
    if (burst != 0)
    {
        delete burst;
        burst = 0;
    }
}

/**
 * @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand.
 * @param self Actor to work on.
 */
void update_albel_kikousyou(BattleAlbelActor* self)
{
    float marker;

    switch (self->action_step)
    {
    case 0:
    {
        prepare_albel_skill(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (56, D_3E4578) BattleDebugText, D_3E4590);
        }

        BattleEffect* effect = new (59, D_3E4578) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)self->sound_emitter)->orientation;
            effect->rotation = rotation;
            set_effect_actors(*effect, self, self);
            effect->model->linked = self->model;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    self->skill_effect.pool = 4;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (98, D_3E4578) BattleDebugText, D_3E2D30);
        }

        self->skill_effect.object = (BattleGeneralAttack*)effect;
        self->action_step++;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 30.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 2:
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            self->skill_effect.object = 0;

            if (g_battle->status->phase <= 5)
            {
                BattleKikousyouEffect* shot = new (123, D_3E4578) BattleKikousyouEffect;

                if (shot != 0)
                {
                    set_effect_actors(*shot, self->target, self);
                    set_effect_attack(*shot, 2, self->ability);
                    Battle2B2050Object* node = (Battle2B2050Object*)func_004A0B70(self->model, D_3E45A8);

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    FieldVec4A position;
                    position.x = node->unk9c;
                    position.y = node->unkac;
                    position.z = node->unkbc;
                    position.w = 1.0f;
                    shot->position = position;
                    FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)self->sound_emitter)->orientation;
                    shot->rotation = rotation;
                    BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
                    s32 shape_source = battle_get_indexed_entry(data, 4);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 5) - shape_source);
                    shot->unk458[0] = 0;
                    bool has_failed = 1;

                    if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, shot, 1, 2);

                        if (slot >= 0)
                        {
                            has_failed = 0;
                            shot->unk290 = 2;
                            shot->unk294 = slot;
                        }
                    }

                    if (has_failed)
                    {
                        shot->destroy();
                        shot = 0;
                        FlushCache(0);
                    }
                }

                if (shot == 0)
                {
                    battle_show_debug_text(new (172, D_3E4578) BattleDebugText, D_3E45B0);
                }
            }

            self->action_step++;
        }

        break;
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
