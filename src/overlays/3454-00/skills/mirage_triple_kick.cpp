#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/mirage.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2EF230Object7
{
    float unk00;
};

struct Battle2EF230Object2
{
    u8 unk00[0x8];
    Battle2EF230Object7 unk08[1];
};

/**
 * @brief Run Mirage's Triple Kick: three kicks, turning to the target between them.
 */
void BattleMirageActor::update_mirage_triple_kick()
{
    u8 step = action_step;

    switch (step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E0FF8);
            s32 first_window = attack->add_window(4, 14.0f, 22.0f);
            s32 second_window = attack->add_window(4, 48.0f, 56.0f);
            s32 last_window = attack->add_window(4, 83.0f, 96.0f);
            attack->set_window_knockback(first_window, 20.0f, 45.0f);
            attack->set_window_knockback_resistance(first_window, 0x20);
            attack->set_window_knockback(second_window, 40.0f, 50.0f);
            attack->set_window_knockback_resistance(second_window, 0x20);
            attack->set_window_knockback(last_window, 70.0f, 35.0f);
            attack->set_window_knockback_resistance(last_window, 0x20);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = attack;
        break;
    }
    case 1:
    case 3:
        Battle2B7510Object* turn = (Battle2B7510Object*)((s32)((Battle2EF230Object2*)D_3E0160) + (step != 1) * 0xC);

        if (!(battle_get_part_frame(&part_set) < turn->unk00))
        {
            turn_to_actor(target, turn->unk04);
            action_step++;
        }

        break;
    case 2:
    case 4:
        s32 move_offset = step != 2;
        move_offset *= 0xC;

        if (!(battle_get_part_frame(&part_set) < *(float*)((u8*)D_3E0160 + move_offset + 8)))
        {
            BattleGeneralAttack* running_attack = skill_effect.object;

            if (running_attack != 0)
            {
                running_attack->rotation = rotation;
            }

            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
