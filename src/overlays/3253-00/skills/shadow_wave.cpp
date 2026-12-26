#include "overlays/3253-00/skills/shadow_wave.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/raikouha.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel.
 * @param self Nel.
 */
void update_shadow_wave_skill(BattleNelActor* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    if (g_battle->status->phase >= 6)
    {
        self->ability_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        stop_nel_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (63, D_3E3240) BattleDebugText, D_3E3250);
        }

        BattleGeneralAttack* attack = new (66, D_3E3240) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->target = self->target;
            attack->unk338 = self;
            static_cast<BattleEffectOwner&>(*attack).link_owner();
            s32 ability = self->ability;
            attack->attack_kind = 2;
            attack->attack_index = ability;
            start_position = self->position;
            attack->position = start_position;
            start_rotation = self->rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->unk290 = 2;
                        attack->unk294 = slot;
                        attack->hit_interval = 12.0f;
                        has_failed = 0;
                        add_attack_window((Battle3C8390Object2*)attack, 4, 38.0f, 77.0f);
                        self->ability_effect.pool = 2;
                        self->ability_effect.slot = slot;
                        self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        if (attack == 0)
        {
            battle_show_debug_text(new (112, D_3E3240) BattleDebugText, D_3E3270);
        }

        self->ability_effect.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 77.0f))
        {
            self->ability_effect.object = 0;
            self->action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = self->sequencer;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
