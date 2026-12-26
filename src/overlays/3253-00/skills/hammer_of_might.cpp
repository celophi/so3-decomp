#include "overlays/3253-00/skills/hammer_of_might.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/battle_field.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_cliff_hammer_of_might(BattleCliffActor* self)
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

/**
 * @brief Run Cliff's Hammer of Might: an effect that follows him, then an attack on the ground in front of him.
 * @param self Actor to work on.
 */
void update_cliff_hammer_of_might(BattleCliffActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 7));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (63, D_3E41C0) BattleDebugText, D_3E41D0);
        }

        BattleEffect* effect = new (66, D_3E41C0) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = self->position;
            effect->position = position;
            effect->model->linked = self->model;
            set_effect_actors(*effect, self, self);
            set_effect_attack(*effect, 2, self->ability);
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    has_failed = 0;
                    effect->set_range(3, 0);
                    self->skill_effect.pool = 4;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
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
            battle_show_debug_text(new (106, D_3E41C0) BattleDebugText, D_3E41F0);
        }

        break;
    }
    case 1:
        if (g_battle->status->phase >= 6)
        {
            self->action_step++;
        }
        else if (!(battle_get_part_frame(&self->part_set) < 69.0f))
        {
            self->action_step++;
            FieldVec4A hit_position;
            bool has_position = 0;
            BattleEffect* emitters = self->skill_effect.object;

            if (emitters != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded && get_effect_emitter((u8*)&emitters->unk290, 2) != 0)
                {
                    Battle2B2050Object* node = (Battle2B2050Object*)get_effect_emitter((u8*)&emitters->unk290, 2);

                    if (node->unk61 == 0)
                    {
                        node->func_slot60();
                    }

                    has_position = 1;
                    hit_position.x = node->unk9c;
                    hit_position.y = node->unkac;
                    hit_position.z = node->unkbc;
                    hit_position.w = 1.0f;
                }
            }

            if (!has_position)
            {
                FieldVec4A direction;
                func_004E7600(&self->rotation, &direction);
                hit_position = self->position;
                hit_position.x += 530.0f * direction.x;
                hit_position.z += 530.0f * direction.z;
            }

            self->skill_effect.object = 0;
            float ground_height;
            battle_sample_ground_height((g_battle->app->stage_holder->stage), &hit_position, (Battle265660Object3*)&ground_height);
            hit_position.y = ground_height;
            BattleGeneralAttack* attack = new (153, D_3E41C0) BattleGeneralAttack;

            if (attack != 0)
            {
                set_effect_actors(*attack, self->target, self);
                set_effect_attack(*attack, 2, self->ability);
                attack->position = hit_position;
                FieldVec4A rotation = self->rotation;
                attack->rotation = rotation;
                BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
                s32 shape_source = battle_get_indexed_entry(data, 4);
                s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 5) - shape_source);
                bool has_failed = 1;

                if (shape_data != 0 && attack->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), shape_data, 1) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->unk290 = 2;
                        attack->unk294 = slot;
                        has_failed = 0;
                        attack->hit_interval = 15.0f;
                        add_attack_window(attack, 4, 0.0f, 30.0f);
                    }
                }

                if (has_failed)
                {
                    attack->destroy();
                    attack = 0;
                    FlushCache(0);
                }
            }

            if (attack == 0)
            {
                battle_show_debug_text(new (193, D_3E41C0) BattleDebugText, D_3E4210);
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
