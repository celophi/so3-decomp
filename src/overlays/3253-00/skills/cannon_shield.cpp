#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Update Cannon Shield: create the cannon with the files for its missiles and explosions, and wait for the end of the motion.
 */
void BattleRogerActor::update_cannon_shield_skill()
{
    s32 kept_burst_data;
    s32 kept_trail_data;
    s32 kept_explosion_model;
    s32 kept_explosion_animation;

    switch (action_step)
    {
    case 0:
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 0xC));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (59, g_canon_shield_cpp_name) BattleDebugText, g_canon_shield_sequencer_text);
        }

        BattleCannonShieldEffect* effect = new (62, g_canon_shield_cpp_name) BattleCannonShieldEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            bool has_failed = 1;
            set_effect_origin(effect, 2, ability);
            effect->unk458[0] = 0;
            effect->model->linked = model;
            effect->caster = this;

            if (effect->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), 0, 0) & 0xFF)
            {
                s32 effect_slot;
                BattleEffectManager* effects = get_effect_manager();
                effect_slot = effects->add(effect, 1, 4);

                if (effect_slot >= 0)
                {
                    s32 shape_start = battle_get_indexed_entry(ability_data, 4);
                    s32 missile_shape_size = battle_get_indexed_entry(ability_data, 5) - shape_start;
                    s32 missile_model = battle_get_indexed_entry(ability_data, 2);
                    s32 missile_animation = battle_get_indexed_entry(ability_data, 3);
                    s32 missile_shape = battle_get_indexed_entry(ability_data, 4);
                    s32 burst_data = battle_get_indexed_entry(ability_data, 6);
                    kept_burst_data = burst_data;
                    s32 trail_data = battle_get_indexed_entry(ability_data, 5);
                    kept_trail_data = trail_data;
                    s32 explosion_model = battle_get_indexed_entry(ability_data, 7);
                    kept_explosion_model = explosion_model;
                    s32 explosion_animation = battle_get_indexed_entry(ability_data, 9);
                    kept_explosion_animation = explosion_animation;
                    s32 explosion_shape = battle_get_indexed_entry(ability_data, 8);
                    s32 explosion_shape_end = battle_get_indexed_entry(ability_data, 9);
                    effect->missile_model_data = missile_model;
                    effect->missile_animation_data = missile_animation;
                    effect->missile_shape_data = missile_shape;
                    effect->missile_shape_size = missile_shape_size;
                    effect->burst_data = burst_data;
                    effect->trail_data = trail_data;
                    effect->explosion_model_data = explosion_model;
                    effect->explosion_animation_data = explosion_animation;
                    effect->explosion_shape_data = explosion_shape;
                    effect->explosion_shape_size = explosion_shape_end - explosion_shape;
                    effect->pool = 4;
                    effect->slot = effect_slot;
                    ((BattleEffectOwner*)(&effect->pool))->allocate_sound_slots(9);
                    ability_effect.pool = 4;
                    has_failed = 0;
                    ability_effect.slot = effect_slot;
                    ability_effect.serial = effects->get_serial(4, effect_slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (105, g_canon_shield_cpp_name) BattleDebugText, g_canon_shield_object_text);
        }

        ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    default:

        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);
        }

        break;
    }
}
