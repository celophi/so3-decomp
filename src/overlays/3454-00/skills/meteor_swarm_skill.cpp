#include "overlays/3454-00/skills/meteor_swarm_skill.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle264740Object;

struct Battle2E86C0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleSophiaActor* unk20;
    BattleSophiaActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

/**
 * @brief Run Sophia's cast of Meteor Swarm. Her motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_sophia_meteor_swarm(BattleSophiaActor* self)
{
    s32 marker;
    Battle2E86C0Object2 settings;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = (void*)((s32)self + find_ability_slot(self, self->ability) * 8 + 0xDA4);
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 3;
        settings.unk08 = 4;
        settings.unk0c = (s32)&self->position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&self->rotation;
        settings.unk18 = (s32)self->model;
        settings.unk20 = self;
        settings.unk24 = self;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            self->skill_effect[0].pool = settings.unk2a;
            self->skill_effect[0].slot = settings.unk28;
            self->skill_effect[0].serial = settings.unk2c;
        }

        self->skill_effect[0].object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 458.0f))
        {
            s32 started_slot = start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target,
                                                     (void*)*(s32*)((u8*)self + 8 * find_ability_slot(self, self->ability) + 0xDA4), 0);

            if (started_slot >= 0)
            {
                self->action_counter2 = started_slot;
            }
            else
            {
                self->action_counter2 = 0xFF;
            }

            self->action_step++;
            self->skill_effect[0].object = 0;
        }

        break;
    case 2:
        if (get_motion_marker(&self->part_set, (float*)&marker))
        {
            set_motion_repeat(&self->part_set, 1);
            self->action_step++;
            return;
        }

        break;
    case 3:
        void* magic_slot = (void*)self->action_counter2;

        if ((s32)magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, magic_slot) != 0)
            {
                release_magic_slot((Battle264740Object*)g_battle->app->magic, (s32)magic_slot);
                set_motion_repeat(&self->part_set, 0);
                self->action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&self->part_set, 0);
            self->action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}
