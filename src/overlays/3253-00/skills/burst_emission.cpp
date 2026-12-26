#include "overlays/3253-00/skills/burst_emission.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/maria.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

struct Battle3B5870Object;

/**
 * @brief Update the burst: it hits as long as Maria keeps firing, then plays the end of its motion and is released after its last particle.
 */
void BattleBurstEmissionEffect::update()
{
    float marker;
    FieldVec4A center;
    u8 pause_mask = unk2a4;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);
    update_effect_shape_lines((BattleEffectOwner*)&unk290);

    switch (state)
    {
    case 0:
        if (is_looping != 0 || is_canceled != 0)
        {
            state = 1;
            hit_interval = 25.0f;
        }

        break;
    case 1:
        if (g_battle->status->phase > 5 || is_canceled != 0)
        {
            state = 2;
            set_motion_repeat(&part_set, 0);
            battle_set_part_frame(&part_set, 50.0f);
            return;
        }

        center = position;
        test_effect_hit((Battle3B5870Object*)&unk290, &center, 0xF, 4);

        if (is_looping == 0)
        {
            get_motion_marker(&part_set, &marker);

            if (!(marker < 2.0f))
            {
                state = 2;
                return;
            }
        }

        break;
    case 2:
        BattleRootParticle* particles = hit_particles;

        if (particles != 0)
        {
            particles->is_finished = 1;
            hit_particles = 0;
        }

        if (battle_part_is_finished(&part_set))
        {
            state = 3;
            return;
        }

        break;
    case 3:
        if (!has_live_particles((Battle3B5CC0Object7*)&unk290))
        {
            static_cast<BattleEffectOwner&>(*this).release();
            return;
        }

        break;
    default:
        static_cast<BattleEffectOwner&>(*this).release();
        break;
    }
}

/** @brief Destroy the object. */
BattleBurstEmissionEffect::~BattleBurstEmissionEffect()
{
}

struct Battle2D5790Object2
{
    u8 unk00[0x469];
    s8 unk479;
};

/**
 * @brief Stop Burst Emission: end its sounds and tell the burst to end.
 * @param self Maria.
 */
void stop_burst_emission(BattleMariaActor* self)
{
    self->ability_active = 0;
    BattleSequencer* running_sequencer = self->sequencer;

    if (running_sequencer != 0)
    {
        running_sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2D5790Object2* effect = (Battle2D5790Object2*)self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk479 = 1;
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
 * @brief Update Burst Emission. The firing part repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Maria.
 */
void update_burst_emission_skill(BattleMariaActor* self)
{
    float marker;
    BattleBurstEmissionEffect* current_effect = (BattleBurstEmissionEffect*)self->ability_effect.object;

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

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (62, D_3E3950) BattleDebugText, D_3E3970);
        }

        BattleBurstEmissionEffect* effect = new (67, D_3E3950) BattleBurstEmissionEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->unk458[0] = 0;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            effect->hit_particle_data = battle_get_indexed_entry(data, 3);
            s32 shape_source = battle_get_indexed_entry(data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->hit_mode = 2;
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    self->ability_effect.pool = 2;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->ability_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (116, D_3E3950) BattleDebugText, D_3E3990);
        }

        break;
    }
    case 1:
        get_motion_marker(&self->part_set, &marker);

        if (!(marker < 1.0f))
        {
            self->action_step++;
            self->skill_timer = 0.0f;
            set_motion_repeat(&self->part_set, 1);

            if (current_effect != 0)
            {
                current_effect->is_looping = 1;
                set_motion_repeat(&current_effect->part_set, 1);
            }
        }

        break;
    case 2:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x1A, 0, -100) != 0)
        {
            self->action_counter2 = 1;
        }

        self->skill_timer += g_frame_ticks;

        if (!(self->skill_timer < 4.0f))
        {
            self->skill_timer = 0.0f;

            if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x1A, 0, 1) != 0)
            {
                self->action_counter2 = 0;
                return;
            }

            self->action_step++;
            set_motion_repeat(&self->part_set, 0);

            if (current_effect != 0)
            {
                current_effect->is_looping = 0;
                set_motion_repeat(&current_effect->part_set, 0);
                self->ability_effect.object = 0;
            }

            if (self->sequencer != 0)
            {
                self->sequencer->signal7 = 1;
            }
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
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
