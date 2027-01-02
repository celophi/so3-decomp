#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/Init.h"

struct BattleIndexedData;

extern Battle2D0EB0Object6 D_3E1DB0[];

/**
 * @brief Stop Trident Arts: release its sounds and fade the hit effect out.
 */
void BattleMariaActor::stop_trident_arts()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        ability_effect.release(0.035714287f);
    }
    else
    {
        ability_effect.object = 0;
    }
}

/**
 * @brief Update Trident Arts: create an attack with three hit windows. Maria turns to the target before the second and the third kick.
 */
void BattleMariaActor::update_trident_arts_skill()
{
    s32 kick;
    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        motion_player.set_repeat(0);
        action_step++;

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (76, g_trident_arts_cpp_name) BattleDebugText, g_trident_arts_sequencer_text);
        }

        BattleGeneralAttack* attack = new (80, g_trident_arts_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            attack->set_attack(2, ability);
            FieldVec4A position = this->position;
            attack->position = position;
            FieldVec4A rotation = this->rotation;
            attack->rotation = rotation;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), (s32)shape_or_effects, 1) & 0xFF)
            {
                s32 slot;
                // TODO: My guess is that the manager had a variable of its own; sharing this one is the only way I found to match.
                shape_or_effects = g_battle->app->effects;
                slot = ((BattleEffectManager*)shape_or_effects)->add(attack, 1, 2);

                if (slot >= 0)
                {
                    attack->pool = 2;
                    attack->slot = slot;
                    has_failed = 0;
                    attack->shape_follows_node = 1;
                    attack->shape_node = (LibTransform*)lib_find_named_entry(attack->model, g_adummy04_text);
                    attack->hit_interval = 15.0f;
                    s32 first_window = attack->add_window(4, 14.0f, 22.0f);
                    s32 second_window = attack->add_window(4, 50.0f, 59.0f);
                    s32 third_window = attack->add_window(4, 83.0f, 96.0f);
                    attack->set_window_knockback(first_window, 20.0f, 45.0f);
                    attack->set_window_knockback_resistance(first_window, 0x20);
                    attack->set_window_knockback(second_window, 40.0f, 50.0f);
                    attack->set_window_knockback_resistance(second_window, 0x20);
                    attack->set_window_knockback(third_window, 70.0f, 35.0f);
                    attack->set_window_knockback_resistance(third_window, 0x20);
                    ability_effect.pool = 2;
                    ability_effect.slot = slot;
                    ability_effect.serial = ((BattleEffectManager*)shape_or_effects)->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (140, g_trident_arts_cpp_name) BattleDebugText, g_trident_arts_object_text);
        }

        break;
    }
    case 1:
    case 3:
    {
        kick = step != 1;
        const Battle2D0EB0Object6* entry = &D_3E1DB0[kick];

        if (!(motion_player.get_frame() < entry->unk00))
        {
            turn_to_actor(target, entry->unk04);
            action_step++;
        }

        break;
    }
    case 2:
    case 4:
    {
        kick = step != 2;

        float frame = motion_player.get_frame();
        const Battle2D0EB0Object6* entry = &D_3E1DB0[kick];

        if (!(frame < entry->unk08))
        {
            BattleEffect* attack = ability_effect.object;

            if (attack != 0)
            {
                attack->rotation = this->rotation;
            }

            action_step++;
        }

        break;
    }
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}
