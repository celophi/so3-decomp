#include "overlays/3454-00/skills/mirage_acrobat_locus.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/acrobat_locus_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleAcrobatLocusEffect;

/**
 * @brief Run Mirage's Acrobat Locus: one attack with nine hit windows.
 * @param self Actor to work on.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_mirage_acrobat_locus(BattleMirageActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot(self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleSequencer* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(old_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)]), 5));
        BattleAcrobatLocusEffect* new_effect = new (0) BattleAcrobatLocusEffect;
        BattleAcrobatLocusEffect* effect = new_effect;

        if (effect != 0)
        {
            effect->set_actors((void*)((s32)self->target), self);
            void* ability_or_effects = (void*)self->ability;
            effect->set_attack(2, (s32)ability_or_effects);
            effect->emitter_count = 7;
            effect->position = position = self->position;
            effect->rotation = rotation = self->rotation;
            void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot(self->ability)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, 1);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, 2) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->load((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, 2), shape_data, 1) &
                    0xFF)
                {
                    s32 slot;
                    BattleEffectManager* effects = g_battle->app->effects;
                    slot = effects->add(effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->power_rate = from_sixteenths(self->get_chain_bonus());
                        effect->pool = 2;
                        effect->slot = slot;
                        effect->is_mirage = 1;
                        effect->shape_follows_node = 1;
                        has_failed = 0;
                        effect->shape_node = (void*)lib_find_named_entry(effect->model, g_adummy050_text);
                        effect->hit_interval = 6.0f;
                        effect->add_window(8, 36.0f, 41.0f);
                        effect->add_window(4, 50.0f, 55.0f);
                        effect->add_window(8, 99.0f, 105.0f);
                        effect->add_window(8, 111.0f, 117.0f);
                        effect->add_window(8, 132.0f, 137.0f);
                        effect->add_window(8, 143.0f, 148.0f);
                        effect->add_window(8, 164.0f, 166.0f);
                        effect->add_window(4, 204.0f, 209.0f);
                        effect->add_window(8, 246.0f, 274.0f);
                        self->skill_effect.pool = 2;
                        self->skill_effect.slot = slot;
                        self->skill_effect.serial = effects->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->skill_effect.object = effect;
        break;
    default:
        if (((BattleEffectBody*)self)->motion_player.is_finished())
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            BattleSequencer* finished_sequencer = self->sequencer;

            if (finished_sequencer != 0)
            {
                g_battle->app->sequencers->schedule_release(finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
