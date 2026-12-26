#include "overlays/3253-00/skills/magnetic_field.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/magnetic_field_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern u8 D_3E3A68[];
extern u8 D_3E3A78[];

/** @brief Destroy the object. */
BattleMagneticFieldEffect::~BattleMagneticFieldEffect()
{
}

/**
 * @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion.
 * @param actor Maria.
 */
void update_magnetic_field_skill(BattleMariaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->unkcc0 = 0;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleMagneticFieldEffect* effect = new (67, D_3E3A30) BattleMagneticFieldEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->unk458[0] = 0;
            effect->has_filters = 1;
            FieldVec4A position = self->position;
            effect->position = position;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            bool has_failed = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->pool = 2;
                    effect->slot = slot;
                    self->magnetic_field_effect.pool = 2;
                    self->magnetic_field_effect.slot = slot;
                    self->magnetic_field_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                    start_effect_sequencer((BattleGeneralAttack*)effect, (void*)battle_get_indexed_entry(data, 4), 0);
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
            battle_show_debug_text(new (106, D_3E3A30) BattleDebugText, D_3E3A50);
        }

        self->magnetic_field_effect.object = effect;
        break;
    }
    default:
    {
        if (battle_part_is_finished(&self->part_set))
        {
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
