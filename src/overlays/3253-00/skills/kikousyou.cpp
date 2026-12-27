#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/kikousyou_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
struct BattleIndexedData;

extern const char g_dummy08_text[];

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
 */
void BattleAlbelActor::update_albel_kikousyou()
{
    float marker;

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 7));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (56, g_kikousyou_cpp_name) BattleDebugText, g_kikousyou_sequencer_text);
        }

        BattleEffect* effect = new (59, g_kikousyou_cpp_name) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)sound_emitter)->orientation;
            effect->rotation = rotation;
            effect->set_actors(this, this);
            effect->model->linked = model;
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    effect->ends_itself = 1;
                    effect->waits_for_particles = 1;
                    effect->set_range(3, 0);
                    has_failed = 0;
                    effect->pool = 4;
                    effect->slot = slot;
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(4, slot);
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
            battle_show_debug_text(new (98, g_kikousyou_cpp_name) BattleDebugText, g_kikousyou_emitter_text);
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        action_step++;
        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 30.0f))
        {
            turn_to_actor(target, 0.2f);
            action_step++;
        }

        break;
    case 2:
        motion_player.get_marker(&marker);

        if (!(marker < 1.0f))
        {
            skill_effect.object = 0;

            if (g_battle->status->phase <= 5)
            {
                BattleKikousyouEffect* shot = new (123, g_kikousyou_cpp_name) BattleKikousyouEffect;

                if (shot != 0)
                {
                    shot->set_actors(target, this);
                    shot->set_attack(2, ability);
                    Battle2B2050Object* node = (Battle2B2050Object*)lib_find_named_entry(model, g_dummy08_text);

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
                    FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)sound_emitter)->orientation;
                    shot->rotation = rotation;
                    BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
                    s32 shape_source = battle_get_indexed_entry(data, 4);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 5) - shape_source);
                    shot->unk458[0] = 0;
                    bool has_failed = 1;

                    if (shape_data != 0 && shot->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), shape_data, 1) & 0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(shot, 1, 2);

                        if (slot >= 0)
                        {
                            has_failed = 0;
                            shot->pool = 2;
                            shot->slot = slot;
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
                    battle_show_debug_text(new (172, g_kikousyou_cpp_name) BattleDebugText, g_kikousyou_object_text);
                }
            }

            action_step++;
        }

        break;
    default:
    {
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
