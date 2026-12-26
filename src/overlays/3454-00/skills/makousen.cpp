#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/makousen_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

class BattlePlayerActor;

class BattleMakousenEffect;

/** @brief Run Albel's Makousen. Each time the player chains it, he goes on draining. */
void BattleAlbelActor::update_albel_makousen()
{
    s32 marker;

    switch (action_step)
    {
    case 0:
        prepare_skill();
        ability_active = 1;
        set_motion(((BattlePlayerActor*)((void*)this))->find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        release_sequencer(3);

        void* skill_data = &ability_data[((BattlePlayerActor*)((void*)this))->find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)4));
        BattleMakousenEffect* new_effect = new (0) BattleMakousenEffect;
        BattleMakousenEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            bool has_failed = 1;
            s32 ability = this->ability;
            effect->set_attack(2, ability);
            effect->model->linked = model;
            effect->unk458[0] = 0;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            u8 is_model_loaded = effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                                     battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), 0, 0);

            if (is_model_loaded)
            {
                s32 slot;
                BattleEffectManager* effects = g_battle->app->effects;
                slot = effects->add(effect, 1, 4);

                if (slot >= 0)
                {
                    float chain_rate = from_sixteenths(get_chain_bonus());
                    has_failed = 0;
                    effect->power_rate = chain_rate;
                    effect->pool = 4;
                    effect->slot = slot;
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = effects->get_serial((s32)4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        action_step++;
        break;
    case 1:
        if (get_motion_marker(&part_set, (float*)((void*)&marker)))
        {
            action_step++;
            set_motion_hold(&part_set, (u8)1);
        }

        break;
    case 2:
        if (action_counter2 == 0 && ((BattlePlayerActor*)((void*)this))->check_chain_input((s32)0x19, (s32)0, -100) != 0)
        {
            action_counter2 = 1;
        }

        if (g_battle->status->phase <= 5)
        {
            if (is_motion_held(&part_set) != 0)
            {
                if (action_counter2 != 0 && ((BattlePlayerActor*)((void*)this))->pay_skill_step_fury((s32)0x19, (s32)0, (s32)1) != 0)
                {
                    battle_set_part_frame(&part_set, (float)64.0f);
                    BattleMakousenEffect* running_effect = (BattleMakousenEffect*)skill_effect.object;

                    if (running_effect != 0)
                    {
                        bool is_still_loaded = skill_effect.is_registered();

                        if (is_still_loaded)
                        {
                            battle_set_part_frame(&running_effect->part_set, (float)64.0f);
                        }
                        else
                        {
                            skill_effect.object = 0;
                        }
                    }

                    action_counter2 = 0;
                }
                else
                {
                    set_motion_hold(&part_set, (u8)0);
                    action_step++;
                }

                resume_motion(&part_set);
                return;
            }
        }
        else
        {
            set_motion_hold(&part_set, (u8)0);
            resume_motion(&part_set);
            skill_effect.object = 0;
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
