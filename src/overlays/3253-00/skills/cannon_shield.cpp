#include "overlays/3253-00/skills/cannon_shield.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Update Cannon Shield: create the cannon with the files for its missiles and explosions, and wait for the end of the motion.
 * @param self Roger.
 */
void update_cannon_shield_skill(BattleRogerActor* self)
{
    s32 kept_burst_data;
    s32 kept_trail_data;
    s32 kept_explosion_model;
    s32 kept_explosion_animation;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->unkcda = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* current_sequencer = self->sequencer;

        if (current_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(ability_data, 0xC));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (59, D_3E2F20) BattleDebugText, D_3E2F30);
        }

        BattleCannonShieldEffect* effect = new (62, D_3E2F20) BattleCannonShieldEffect;

        if (effect != 0)
        {
            effect->target = self->target;
            effect->unk338 = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            bool has_failed = 1;
            set_effect_origin(effect, 2, self->ability);
            effect->unk458[0] = 0;
            effect->model->linked = (LibEntryManager*)self->model;
            effect->caster = self;

            if (effect->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 1), 0, 0) & 0xFF)
            {
                s32 effect_slot;
                Battle243E90Object3* effects = get_effect_manager();
                effect_slot = battle_add_effect(effects, effect, 1, 4);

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
                    effect->unk290 = 4;
                    effect->unk294 = effect_slot;
                    allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, 9);
                    self->ability_effect.pool = 4;
                    has_failed = 0;
                    self->ability_effect.slot = effect_slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, effect_slot);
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
            battle_show_debug_text(new (105, D_3E2F20) BattleDebugText, (const char*)D_3E2F50);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        break;
    default:

        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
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
