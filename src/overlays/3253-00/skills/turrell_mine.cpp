#include "overlays/3253-00/skills/turrell_mine.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/skills/turrell_mine_object.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

extern u8 D_3E2C88[];

/** @brief Keep the effect at its target and finish it at the frame 150. */
void BattleTurrellMineSetup::update()
{
    u8 pause_mask = effect_pause_mask;
    BattleStatus* status = g_battle->status;

    if (has_missing_bits(status->pause_flags, pause_mask) || status->phase >= 9)
    {
        return;
    }

    FieldVec4A position = ((BattleActor*)this->target)->position;
    this->position = position;
    FieldVec4A rotation = ((BattleActor*)this->target)->rotation;
    this->rotation = rotation;
    BattleEffect::update();

    if (!(battle_get_part_frame(&part_set) < 150.0f))
    {
        is_finished = 1;
    }
}

/**
 * @brief Stop the ability and let its setup effect finish.
 * @param self Roger.
 */
void stop_turrell_mine(BattleRogerActor* self)
{
    self->ability_active = 0;
    self->has_placed_object = 0;
    void* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleGeneralAttack* effect = self->ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded)
            {
                battle_set_part_frame(&effect->part_set, 150.0f);
            }

            self->ability_effect.object = 0;
            self->ability_effect.pool = -1;
            self->ability_effect.slot = -1;
            self->ability_effect.serial = -1;
        }
    }
}

/**
 * @brief Drop the mines one after the other while Roger moves, and end the ability three seconds after the last one.
 * @param self Roger.
 */
void drop_turrell_mines(BattleRogerActor* self)
{
    if (g_battle->status->phase >= 6)
    {
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        return;
    }

    switch (self->mine_step)
    {
    case 1:
        float timer = self->mine_timer;
        timer += g_frame_ticks;

        if (!(timer < self->mine_interval))
        {
            u8 mine_index = self->dropped_mine_count;
            timer -= self->mine_interval;
            BattleTurrellMine* mine = new (202, D_3E2BE0) BattleTurrellMine;

            if (mine != 0)
            {
                mine->target = self->mine_target;
                mine->attacker = self;
                static_cast<BattleEffectOwner&>(*mine).link_owner();
                s32 ability = self->ability;
                mine->attack_kind = 2;
                mine->attack_index = ability;
                FieldVec4A position = self->position;
                mine->position = position;
                FieldVec4A size;
                size.x = 1.6f;
                size.y = 1.6f;
                size.z = 1.6f;
                size.w = 1.0f;
                mine->model_scale = size;
                BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
                bool has_failed = 1;

                if (mine->load((void*)battle_get_indexed_entry(record, 2), battle_get_indexed_entry(record, 3), 0, 0) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, mine, 1, 2);

                    if (slot >= 0)
                    {
                        mine->ability_record = record;
                        mine->pool = 2;
                        mine->slot = slot;
                        has_failed = 0;
                        mine->hit_mode = 1;
                        self->mines[mine_index].pool = 2;
                        self->mines[mine_index].slot = slot;
                        self->mines[mine_index].serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }

                if (has_failed)
                {
                    mine->destroy();
                    mine = 0;
                    FlushCache(0);
                }
            }

            self->mines[mine_index].object = mine;

            if (mine == 0)
            {
                battle_show_debug_text(new (242, D_3E2BE0) BattleDebugText, D_3E2BF0);
            }

            self->dropped_mine_count++;

            if (self->dropped_mine_count >= self->mine_count)
            {
                self->mine_step = 2;
                timer = 0.0f;
                void* last_sequencer = self->sequencer;

                if (last_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                    self->sequencer = 0;
                }
            }
        }

        self->mine_timer = timer;
        break;
    case 2:
        float wait_timer = self->mine_timer + g_frame_ticks;
        self->mine_timer = wait_timer;

        if (!(wait_timer < 180.0f))
        {
            self->ability_active = 0;
            self->has_placed_object = 0;
        }

        break;
    }
}

/**
 * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
 * @param self Roger.
 */
void update_turrell_mine_skill(BattleRogerActor* self)
{
    u8 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* sequencer = self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        for (s32 i = 0; i < 10; i++)
        {
            self->mines[i].release(0.035714287f);
        }

        end_tri_funnel(self);
        stop_roger_skill_effects(self);
        self->ability_active = 1;
        self->has_placed_object = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        void* last_sequencer = self->sequencer;

        if (last_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* record = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(record, 9));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (68, D_3E2BE0) BattleDebugText, D_3E2C10);
        }

        self->mine_step = 0;
        self->dropped_mine_count = 0;
        self->mine_timer = 0;
        self->mine_target = self->target;
        BattleTurrellMineSetup* effect = new (75, D_3E2BE0) BattleTurrellMineSetup;

        if (effect != 0)
        {
            effect->target = self;
            effect->attacker = self;
            static_cast<BattleEffectOwner&>(*effect).link_owner();
            s32 ability = self->ability;
            effect->attack_kind = 2;
            effect->attack_index = ability;
            effect->model->linked = self->model;
            effect->unk458[0] = 0;
            bool has_failed = 1;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;

            if (effect->load((void*)battle_get_indexed_entry(record, 0), battle_get_indexed_entry(record, 1), 0, 0) & 0xFF)
            {
                Battle243E90Object3* effects = get_effect_manager();
                s32 slot = battle_add_effect(effects, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    effect->slot = slot;
                    effect->end_mode = 3;
                    has_failed = 0;
                    effect->end_limit = 0;
                    self->ability_effect.pool = 4;
                    self->ability_effect.slot = slot;
                    self->ability_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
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
            battle_show_debug_text(new (106, D_3E2BE0) BattleDebugText, D_3E2C30);
        }

        self->ability_effect.object = (BattleGeneralAttack*)effect;
        s32 level = self->get_ability_level(0x56);

        if (level < 0)
        {
            level = -level;
        }

        switch (level)
        {
        case 0:
            self->mine_interval = 0;
            self->mine_count = 0;
            return;
        case 2:
        case 1:
            self->mine_interval = 50.0f;
            self->mine_count = 4;
            return;
        case 5:
        case 4:
        case 3:
            self->mine_interval = 40.0f;
            self->mine_count = 6;
            return;
        case 7:
        case 6:
            self->mine_interval = 30.0f;
            self->mine_count = 8;
            return;
        default:
            self->mine_interval = 25.0f;
            self->mine_count = 10;
            return;
        }

        break;
    case 1:
        BattleGeneralAttack* effect2 = self->ability_effect.object;

        if (effect2 != 0)
        {
            bool is_loaded = self->ability_effect.is_registered();

            if (is_loaded)
            {
                if (effect2->is_finished == 0)
                {
                    return;
                }

                self->ability_effect.object = 0;
                self->action_step++;
                return;
            }

            self->ability_effect.object = 0;
            self->action_step++;
            return;
        }

        self->action_step = step + 1;
        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->mine_step = 1;
            self->ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}
