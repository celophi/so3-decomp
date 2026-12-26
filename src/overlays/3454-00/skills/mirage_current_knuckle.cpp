#include "overlays/3454-00/skills/mirage_current_knuckle.h"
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
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Mirage's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_mirage_current_knuckle(BattleMirageActor* self)
{

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->skill_effect.object = 0;
        self->release_sequencer(3);

        self->sequencer = (BattleSequencer*)((int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)]),
                                                  (s32)5)));
        break;
    case 1:
    {
        BattleAttackSettings settings;
        BattleIndexedData* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        settings.model_entry = 0;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.data = skill_data;
        settings.position = &self->position;
        settings.rotation = &self->rotation;
        s32 owner_model = (s32)self->model;
        settings.parent = (BattleScene*)owner_model;
        settings.emitter_count = 7;
        settings.attacker = self;
        settings.target = self->target;
        settings.attack_kind = 2;
        settings.attack_index = self->ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E0CE0);
            s32 first_window = attack->add_window(4, 19.0f, 30.0f);
            s32 second_window = attack->add_window(4, 44.0f, 52.0f);
            s32 last_window = attack->add_window(4, 77.0f, 85.0f);
            attack->set_window_knockback_resistance(first_window, (u32)0x20);
            attack->set_window_knockback_resistance(second_window, (u32)0x20);
            attack->set_window_knockback(last_window, (float)60.0f, (float)25.0f);
            attack->set_window_knockback_resistance(last_window, (u32)0x20);
            attack->set_window_down_chance(last_window, (u32)0xFF);
            self->skill_effect.pool = settings.pool;
            self->skill_effect.slot = settings.slot;
            self->skill_effect.serial = settings.serial;
        }

        self->skill_effect.object = (BattleGeneralAttack*)attack;
        self->action_step++;
        break;
    }
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 33.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.050000004f);
            self->action_step++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 36.0f))
        {
            self->action_step++;
            BattleEffect* running_attack = (BattleEffect*)self->skill_effect.object;

            if (running_attack != 0)
            {
                bool is_loaded = g_battle->app->effects->is_loaded((s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_loaded)
                {
                    FieldVec4A first_position;
                    FieldVec4A first_direction;
                    ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&first_direction);
                    vu0_move_against_xyz(&first_position, &self->position, &first_direction, 229.761f);
                    const FieldVec4A* direction = &self->rotation;
                    running_attack->position = first_position;
                    running_attack->rotation = *direction;
                    return;
                }

                self->skill_effect.object = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 68.0f))
        {
            ((BattleActor*)self)->turn_to_actor(self->target, (float)0.083333336f);
            self->action_step++;
            return;
        }

        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 73.0f))
        {
            self->action_step++;
            BattleEffect* turned_attack = (BattleEffect*)self->skill_effect.object;

            if (turned_attack != 0)
            {
                bool is_still_loaded =
                    g_battle->app->effects->is_loaded((s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                if (is_still_loaded)
                {
                    FieldVec4A second_position;
                    FieldVec4A second_direction;
                    ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&second_direction);
                    vu0_move_against_xyz(&second_position, &self->position, &second_direction, 295.834f);
                    const FieldVec4A* direction2 = &self->rotation;
                    turned_attack->position = second_position;

                    turned_attack->rotation = *direction2;
                    return;
                }

                self->skill_effect.object = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->release_sequencer(3);
        }

        break;
    }
}
