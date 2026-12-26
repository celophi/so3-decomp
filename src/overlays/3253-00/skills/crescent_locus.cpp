#include "overlays/3253-00/skills/crescent_locus.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

extern u8 D_3E38E8[];
extern u8 D_3E38F8[];

/**
 * @brief Stop Crescent Locus: release its sounds and fade the hit effect out if it can still hit.
 * @param self Maria.
 */
void stop_crescent_locus(BattleMariaActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded && battle_get_part_frame(&effect->part_set) < 50.0f)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            self->ability_effect.clear();
        }
    }
    else
    {
        self->ability_effect.object = 0;
    }
}

/**
 * @brief Update Crescent Locus: create an attack that can hit from frame 20 to 50 and wait for the end of the motion.
 * @param self Maria.
 */
void update_crescent_locus_skill(BattleMariaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (62, D_3E3880) BattleDebugText, D_3E38A0);
        }

        BattleGeneralAttack* attack = new (65, D_3E3880) BattleGeneralAttack;

        if (attack != 0)
        {
            set_effect_actors(*attack, self->target, self);
            set_effect_attack(*attack, 2, self->ability);
            FieldVec4A position = self->position;
            attack->position = position;
            FieldVec4A rotation = self->rotation;
            attack->rotation = rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(data, 2);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), (s32)shape_or_effects, 1) & 0xFF)
            {
                shape_or_effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, attack, 1, 2);

                if (slot >= 0)
                {
                    attack->unk290 = 2;
                    attack->unk294 = slot;
                    has_failed = 0;
                    attack->hit_interval = 10.0f;
                    add_attack_window(attack, 4, 20.0f, 50.0f);
                    self->ability_effect.pool = 2;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (115, D_3E3880) BattleDebugText, D_3E38C0);
        }

        break;
    }
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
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
