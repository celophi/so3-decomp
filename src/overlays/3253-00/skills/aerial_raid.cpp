#include "overlays/3253-00/skills/aerial_raid.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;

u32 func_0010DA50();

/**
 * @brief Start one of the two endings of the Aerial Raid attack and place it at the actor.
 * @param self Effect to work on.
 * @param step New step of the attack. Ten holds the attack at its next stop, any other value jumps to the second ending.
 */
void start_aerial_raid_ending(BattleAerialRaidEffect* self, u8 step)
{
    self->unk36f = step;

    if (step == 10)
    {
        set_motion_hold(&self->part_set, 1);
        enable_attack_window(self, 0);
    }
    else
    {
        battle_set_part_frame(&self->part_set, 155.0f);
        enable_attack_window(self, 1);
    }

    FieldVec4A position;
    vu0_move_against_xyz(&position, &((BattleActor*)self->unk338)->position, &self->direction, 313.558f);
    position.y = get_ground_height(&position);
    self->position = position;
}

/** @brief Update the attack. In the held ending it waits for its last frame, then for its particles. */
void BattleAerialRaidEffect::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        func_003C38B0((Battle3C83D0Object6*)this);

        switch (unk36f)
        {
        case 10:
            if (is_motion_held(&part_set) != 0)
            {
                advances_motion = 0;
                stop_effect_emitters(&unk290);
                unk36f++;
                return;
            }

            break;
        case 0xB:
            if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
            {
                is_finished = 1;
                static_cast<BattleEffectOwner&>(*this).release();
            }

            break;
        }
    }
}

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_aerial_raid(BattleCliffActor* self)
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
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

struct Battle2DB2C0Object4
{
    u8 unk00[0x6];
    u16 unk06;
};

/**
 * @brief Run Cliff's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 * @param self Actor to work on.
 */
void update_cliff_aerial_raid(BattleCliffActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step = 1;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (75, D_3E3E30) BattleDebugText, D_3E3E40);
        }

        BattleAerialRaidEffect* effect = new (79, D_3E3E30) BattleAerialRaidEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->emitter_count = 6;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), (s32)shape_or_effects, 1) & 0xFF)
            {
                shape_or_effects = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)shape_or_effects, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, D_3E3E58);
                    effect->hit_interval = 10.0f;
                    add_attack_window(effect, 4, 69.0f, 77.0f);
                    add_attack_window(effect, 4, 183.0f, 202.0f);
                    set_attack_windows_enabled((Battle3C8350Object*)effect, 0);
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)shape_or_effects, 2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
                FlushCache(0);
            }
        }

        self->skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (135, D_3E3E30) BattleDebugText, D_3E3E70);
        }

        break;
    case 1:
    {
        if (self->action_counter2 == 0 && check_chain_input(self, 0x16, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        float marker;

        if (get_motion_marker(&self->part_set, &marker))
        {
            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }

            u8 is_controlled = self->player_controlled;
            BattleActionData* action_data = self->action_data[22];
            BattleActionTiming* timing;
            u8 step;

            if ((is_controlled != 0 && self->action_counter2 == 0) || (is_controlled == 0 && (func_0010DA50() & 0xFF) < 0xC0))
            {
                self->action_step = 2;
                set_motion_hold(&self->part_set, 1);
                timing = &action_data->timings[0];
                step = 10;
                play_emitter_sound(self->sound_emitter, 0x1D6, 0x7F, 0);
            }
            else
            {
                self->action_step = 4;
                battle_set_part_frame(&self->part_set, 155.0f);
                timing = &action_data->timings[1];
                step = 20;
            }

            BattleAerialRaidEffect* effect = (BattleAerialRaidEffect*)self->skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    effect->power = timing->unk06;
                    start_aerial_raid_ending(effect, step);
                }
                else
                {
                    self->skill_effect.object = 0;
                }
            }
        }

        break;
    }
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 76.0f))
        {
            play_emitter_sound(self->sound_emitter, 0x17D, 100, 0);
            self->action_step = 3;
        }

        break;
    case 3:
        if (is_motion_held(&self->part_set) != 0)
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame(&self->part_set) < 175.0f))
        {
            play_emitter_sound(self->sound_emitter, 0x17E, 0x7F, 0);
            self->action_step = 5;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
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
