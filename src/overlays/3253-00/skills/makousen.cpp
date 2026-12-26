#include "overlays/3253-00/skills/makousen.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/makousen_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

/**
 * @brief Run Albel's Makousen. Each time the player chains it, he goes on draining.
 * @param self Actor to work on.
 */
void update_albel_makousen(BattleAlbelActor* self)
{
    s32 marker;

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
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 4));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (60, D_3E4720) BattleDebugText, D_3E4730);
        }

        BattleMakousenEffect* effect = new (63, D_3E4720) BattleMakousenEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            bool has_failed = 1;
            set_effect_attack(*effect, 2, self->ability);
            effect->model->linked = self->model;
            effect->unk458[0] = 0;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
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
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (102, D_3E4720) BattleDebugText, D_3E4750);
        }

        self->skill_effect.object = (BattleGeneralAttack*)effect;
        self->action_step++;
        break;
    }
    case 1:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            self->action_step++;
            set_motion_hold(&self->part_set, 1);
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x19, 0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        if (g_battle->status->phase <= 5)
        {
            if (is_motion_held(&self->part_set) != 0)
            {
                if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x19, 0, 1) != 0)
                {
                    battle_set_part_frame(&self->part_set, 64.0f);
                    BattleGeneralAttack* effect = self->skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->skill_effect.is_registered();

                        if (is_loaded)
                        {
                            battle_set_part_frame(&effect->part_set, 64.0f);
                        }
                        else
                        {
                            self->skill_effect.object = 0;
                        }
                    }

                    self->action_counter2 = 0;
                }
                else
                {
                    set_motion_hold(&self->part_set, 0);
                    self->action_step++;
                }

                resume_motion(&self->part_set);
            }
        }
        else
        {
            set_motion_hold(&self->part_set, 0);
            resume_motion(&self->part_set);
            self->skill_effect.object = 0;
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
