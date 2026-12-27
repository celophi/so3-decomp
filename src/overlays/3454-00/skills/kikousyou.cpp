#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/kikousyou_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern const char g_dummy08_text[];
extern const char g_adummy03_text[];

/** @brief Destroy the effect with its burst of sparks. */
BattleKikousyouEffect::~BattleKikousyouEffect()
{
    if (burst != 0)
    {
        delete burst;
        burst = 0;
    }
}

/** @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand. */
void BattleAlbelActor::update_albel_kikousyou()
{
    bool is_loaded;
    void* palm_data;
    s32 shape_data;
    float chain_rate;
    bool has_failed;
    s32 slot;
    BattleIndexedData* skill_data;
    BattleSequencer* finished_sequencer;
    BattleSequencer* old_sequencer;
    s32 shape_start;
    LibTransform* node;
    float marker;

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();

        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        release_sequencer(3);

        skill_data = &ability_data[find_ability_slot(this->ability)];
        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 7)));
        BattleEffectSettings settings;
        settings.data = skill_data;
        settings.animation_entry = 1;
        settings.position = &this->position;
        settings.model_entry = 0;
        settings.rotation = &this->rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = this;
        BattleEffect* start_effect = create_effect_from_settings(&settings);

        if (start_effect != 0)
        {
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = (BattleGeneralAttack*)start_effect;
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
                BattleKikousyouEffect* palm = new (0) BattleKikousyouEffect;

                if (palm != 0)
                {
                    palm->set_actors(target, this);
                    s32 ability = this->ability;
                    palm->set_attack(2, ability);
                    node = (LibTransform*)lib_find_named_entry(model, g_dummy08_text);

                    if (node->matrix_ready == 0)
                    {
                        node->update_transform_matrix();
                    }

                    FieldVec4A position;
                    position.x = node->transform.m[0][3];
                    position.y = node->transform.m[1][3];
                    position.z = node->transform.m[2][3];
                    position.w = 1.0f;
                    palm->position = position;
                    FieldVec4A rotation;
                    palm->rotation = rotation = *(FieldVec4A*)&sound_emitter->orientation;
                    palm_data = &ability_data[find_ability_slot(this->ability)];
                    shape_start = battle_get_indexed_entry((BattleIndexedData*)palm_data, 4);
                    shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)palm_data, 5) - shape_start);
                    palm->unk458[0] = 0;
                    has_failed = 1;

                    if (shape_data != 0)
                    {
                        if (palm->load((void*)(battle_get_indexed_entry((BattleIndexedData*)palm_data, 2)),
                                              battle_get_indexed_entry((BattleIndexedData*)palm_data, 3), shape_data, 1) &
                            0xFF)
                        {
                            slot = g_battle->app->effects->add(palm, 1, 2);

                            if (slot >= 0)
                            {
                                chain_rate = from_sixteenths(get_chain_bonus());
                                has_failed = 0;
                                palm->power_rate = chain_rate;
                                palm->pool = 2;
                                palm->slot = slot;
                            }
                        }
                    }

                    if (has_failed)
                    {
                        palm->destroy();
                        FlushCache(0);
                    }
                }
            }

            action_step++;
            return;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
