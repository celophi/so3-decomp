#include "overlays/3454-00/skills/crescent_locus.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

class Battle2B7820Object12;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class Battle2D5310Object;

extern u8 D_3E0BC0[];
extern u8 D_3E0BD0[];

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

struct Battle2D4D70Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleMariaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update Crescent Locus: create an attack that can hit from frame 20 to 50 and wait for the end of the motion.
 * @param self Maria.
 */
void update_crescent_locus_skill(BattleMariaActor* self)
{
    Battle2D4D70Object3 settings;

    switch (self->action_step)
    {
    case 0:
        stop_maria_skill_effects(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;
        void* old_sequencer = self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        void* ability_data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, 5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk04 = 0;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 10.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            add_attack_window((Battle3C8390Object2*)attack, 4, 20.0f, 50.0f);
            self->ability_effect.pool = settings.unk3a;
            self->ability_effect.slot = settings.unk38;
            self->ability_effect.serial = settings.unk3c;
        }

        self->ability_effect.object = attack;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->ability_effect.object = 0;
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
