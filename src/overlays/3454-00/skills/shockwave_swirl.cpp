#include "overlays/3454-00/skills/shockwave_swirl.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2B5C60Object;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;

class Battle2E3160Object11;
class Battle2E3160Object3;
struct FieldArgumentStore12;

extern u8 D_3E0E00[];

/**
 * @brief Run Albel's Shockwave Swirl: one attack around him with two hit windows.
 * @param self Actor to work on.
 */
void update_albel_shockwave_swirl(BattleAlbelActor* self)
{
    Battle2E29B0Object3 settings;

    if (g_battle->status->phase >= 6)
    {
        self->skill_effect.object = 0;
    }

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        s32 aura_wall = self->aura_wall;

        if (aura_wall != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->aura_wall_pool, self->aura_wall_slot, self->aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), 300.0f);
            }

            self->aura_wall = 0;
            self->aura_wall_pool = -1;
            self->aura_wall_slot = -1;
            self->aura_wall_serial = -1;
        }

        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* running_sequencer = self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 9.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 61.0f, 97.0f);
            add_attack_window((Battle3C8390Object2*)attack, 8, 66.0f, 90.0f);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
