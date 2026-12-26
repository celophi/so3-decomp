#include "overlays/3253-00/skills/aura_wall.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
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
 * @param self Actor to work on.
 */
void update_albel_aura_wall(BattleAlbelActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        prepare_albel_skill(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (60, D_3E45C8) BattleDebugText, D_3E45E0);
        }

        BattleGeneralAttack* wall = new (62, D_3E45C8) BattleGeneralAttack;

        if (wall != 0)
        {
            set_effect_actors(*wall, self->target, self);
            set_effect_attack(*wall, 2, self->ability);
            FieldVec4A position = self->position;
            wall->position = position;
            FieldVec4A rotation = self->rotation;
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
                    void* manager = g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)manager, wall, 1, 2);

                    if (slot >= 0)
                    {
                        wall->pool = 2;
                        wall->slot = slot;
                        wall->hit_interval = 10.0f;
                        has_failed = 0;
                        add_attack_window(wall, 4, 30.0f, 300.0f);
                        self->aura_wall.pool = 2;
                        self->aura_wall.slot = slot;
                        self->aura_wall.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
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

        self->aura_wall.object = wall;

        if (wall == 0)
        {
            battle_show_debug_text(new (112, D_3E45C8) BattleDebugText, D_3E4600);
        }

        self->action_step++;
        break;
    }
    case 1:
        if (battle_part_is_finished(&self->part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->action_step++;
        }

        break;
    }
}
