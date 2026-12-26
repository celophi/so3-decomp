#include "overlays/3253-00/skills/infinity_arts.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_infinity_arts(BattleCliffActor* self)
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

struct BattleIndexedData;

/** When Infinity Arts turns Cliff to the target, and when it puts the attack back in front of him. */
struct InfinityArtsMove
{
    float turn_frame;
    float turn_angle;
    float place_frame;
    float distance;
};

extern InfinityArtsMove D_3E1CF0[];

float func_004E7600(void* object0, void* object1);

/**
 * @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_cliff_infinity_arts(BattleCliffActor* self)
{
    s32 step = self->action_step;

    switch (step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (82, D_3E4390) BattleDebugText, D_3E43B0);
        }

        BattleGeneralAttack* effect = new (84, D_3E4390) BattleGeneralAttack;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            effect->emitter_count = 10;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 2);

                if (slot >= 0)
                {
                    effect->unk290 = 2;
                    effect->unk294 = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, D_3E3E58);
                    effect->hit_interval = 12.0f;
                    add_attack_window(effect, 4, 21.0f, 28.0f);
                    s32 second_window = add_attack_window(effect, 4, 54.0f, 70.0f);
                    s32 third_window = add_attack_window(effect, 4, 94.0f, 100.0f);
                    s32 fourth_window = add_attack_window(effect, 4, 114.0f, 118.0f);
                    s32 fifth_window = add_attack_window(effect, 4, 131.0f, 134.0f);
                    s32 sixth_window = add_attack_window(effect, 4, 158.0f, 162.0f);
                    s32 seventh_window = add_attack_window(effect, 4, 175.0f, 180.0f);
                    s32 eighth_window = add_attack_window(effect, 4, 204.0f, 213.0f);
                    s32 ninth_window = add_attack_window(effect, 4, 234.0f, 242.0f);
                    s32 last_window = add_attack_window(effect, 4, 264.0f, 270.0f);
                    set_all_attack_windows_resistance((Battle3C8150Object2*)effect, 0x20);
                    set_attack_windows_down_chance((s32)effect, third_window, last_window, 0xFF);
                    set_attack_window_knockback(get_attack_windows(effect), second_window, 30.0f, 0.0f);
                    set_attack_window_knockback(get_attack_windows(effect), third_window, 24.0f, 38.0f);
                    set_attack_window_sound(get_attack_windows(effect), third_window, 0x137);
                    set_attack_window_knockback(get_attack_windows(effect), fourth_window, 22.0f, 30.0f);
                    set_attack_window_knockback(get_attack_windows(effect), fifth_window, 26.0f, 32.0f);
                    set_attack_window_knockback(get_attack_windows(effect), sixth_window, 26.0f, 25.0f);
                    set_attack_window_knockback(get_attack_windows(effect), seventh_window, 26.0f, 35.0f);
                    set_attack_window_knockback(get_attack_windows(effect), eighth_window, 35.0f, 45.0f);
                    set_attack_window_sound(get_attack_windows(effect), eighth_window, 0x137);
                    set_attack_window_knockback(get_attack_windows(effect), ninth_window, 30.0f, 0.0f);
                    set_attack_window_knockback(get_attack_windows(effect), last_window, 20.0f, 90.0f);
                    set_attack_window_sound(get_attack_windows(effect), last_window, 0x137);
                    self->skill_effect.pool = 2;
                    self->skill_effect.slot = slot;
                    self->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        self->skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (167, D_3E4390) BattleDebugText, D_3E43D0);
        }

        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    {
        const InfinityArtsMove* move = &D_3E1CF0[step >> 1];

        if (!(battle_get_part_frame(&self->part_set) < move->turn_frame))
        {
            battle_actor_turn_to_actor(self, self->target, move->turn_angle);
            self->action_step++;
        }

        break;
    }
    case 2:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    {
        const InfinityArtsMove* move = &D_3E1CF0[(step - 1) >> 1];

        if (!(battle_get_part_frame(&self->part_set) < move->place_frame))
        {
            BattleEffect* effect = self->skill_effect.object;

            if (effect != 0)
            {
                FieldVec4A direction;
                func_004E7600(&self->rotation, &direction);
                vu0_move_against_xyz(&effect->position, &self->position, &direction, move->distance);
                const FieldVec4A* rotation = &self->rotation;
                effect->rotation = *rotation;
            }

            self->action_step++;
        }

        break;
    }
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
