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
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Run Albel's Aura Wall. The wall stays after the motion is over, and a new battle skill ends it.
 */
void BattleAlbelActor::update_albel_aura_wall()
{
    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (60, g_masyouheki_cpp_name) BattleDebugText, g_masyouheki_sequencer_text);
        }

        BattleGeneralAttack* wall = new (62, g_masyouheki_cpp_name) BattleGeneralAttack;

        if (wall != 0)
        {
            wall->set_actors(target, this);
            wall->set_attack(2, ability);
            FieldVec4A position = this->position;
            wall->position = position;
            FieldVec4A rotation = this->rotation;
            wall->rotation = rotation;
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                wall->unk458[0] = 0;

                if (wall->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
                {
                    s32 slot;
                    BattleEffectManager* manager = g_battle->app->effects;
                    slot = manager->add(wall, 1, 2);

                    if (slot >= 0)
                    {
                        wall->pool = 2;
                        wall->slot = slot;
                        wall->hit_interval = 10.0f;
                        has_failed = 0;
                        wall->add_window(4, 30.0f, 300.0f);
                        aura_wall.pool = 2;
                        aura_wall.slot = slot;
                        aura_wall.serial = manager->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                wall->destroy();
                wall = 0;
                FlushCache(0);
            }
        }

        aura_wall.object = wall;

        if (wall == 0)
        {
            battle_show_debug_text(new (112, g_masyouheki_cpp_name) BattleDebugText, g_masyouheki_object_text);
        }

        action_step++;
        break;
    }
    case 1:
        if (motion_player.is_finished())
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        break;
    }
}
