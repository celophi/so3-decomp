#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/acrobat_locus_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/Init.h"

struct BattleIndexedData;

/**
 * @brief Stop Acrobat Locus early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_acrobat_locus()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.object = 0;
            skill_effect.pool = -1;
            skill_effect.slot = -1;
            skill_effect.serial = -1;
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

/**
 * @brief Run Cliff's Acrobat Locus: one attack with nine hit windows.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleCliffActor::update_cliff_acrobat_locus()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (62, g_acrobat_locus_cpp_name) BattleDebugText, g_acrobat_locus_sequencer_text);
        }

        BattleAcrobatLocusEffect* effect = new (66, g_acrobat_locus_cpp_name) BattleAcrobatLocusEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            effect->set_attack(2, ability);
            effect->emitter_count = 7;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 2);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), (s32)shape_or_effects, 1) & 0xFF)
            {
                s32 slot;
                BattleEffectManager* effects = g_battle->app->effects;
                slot = effects->add(effect, 1, 2);

                if (slot >= 0)
                {
                    effect->pool = 2;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = (LibTransform*)lib_find_named_entry(effect->model, g_adummy05_text);
                    effect->hit_interval = 6.0f;
                    effect->add_window(8, 36.0f, 41.0f);
                    effect->add_window(4, 50.0f, 55.0f);
                    effect->add_window(8, 90.0f, 105.0f);
                    effect->add_window(8, 111.0f, 117.0f);
                    effect->add_window(8, 132.0f, 137.0f);
                    effect->add_window(8, 143.0f, 148.0f);
                    effect->add_window(8, 164.0f, 166.0f);
                    effect->add_window(4, 208.0f, 212.0f);
                    effect->add_window(8, 246.0f, 274.0f);
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = effects->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (127, g_acrobat_locus_cpp_name) BattleDebugText, g_acrobat_locus_effect_text);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
