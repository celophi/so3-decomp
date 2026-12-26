#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/aiming_device_object.h"
#include "overlays/3454-00/skills/maria.h"
#include "overlays/3454-00/system/battle_setup.h"

struct BattleIndexedData;

struct Battle2D9A30Object5
{
    s32 unk00;
    float unk04;
    float unk08;
    float unk0c;
    u8 unk10[0xC];
};

/**
 * @brief Sets where a target comes from.
 * @param target The target.
 * @param kind The kind of the origin.
 * @param index The index of the origin.
 */
static inline void set_origin(BattleAimingDeviceEffect* target, s32 kind, s32 index)
{
    target->set_attack(kind, index);
}

/**
 * @brief Update Aiming Device: aim with the beam at the target until the marker of the motion, then fire one laser.
 */
void BattleMariaActor::update_aiming_device_skill()
{
    s32 marker;
    Battle2D9A30Object5 flash_color;

    switch (action_step)
    {
    case 0:
        stop_maria_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_repeat(&part_set, (u8)0);
        release_sequencer(3);

        void* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = (BattleSequencer*)((int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)4)));
        BattleAimingDeviceEffect* made = new (0) BattleAimingDeviceEffect;
        BattleAimingDeviceEffect* effect = made;

        if (effect != 0)
        {
            effect->model->linked = (LibEntryManager*)model;
            effect->set_actors(target, this);
            set_origin(effect, 2, ability);
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->max_length = 1500.0f;

            if (effect->load((void*)(battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)0)),
                                    battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)1), 0, 0) &
                0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 effect_slot = manager->add(effect, (s32)1, (s32)4);

                if (effect_slot >= 0)
                {
                    effect->end_mode = 3;
                    effect->end_limit = 0.0f;
                    has_failed = 0;
                    effect->pool = 4;
                    effect->slot = effect_slot;
                    ability_effect.pool = 4;
                    ability_effect.slot = effect_slot;
                    ability_effect.serial = manager->get_serial((s32)4, effect_slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        ability_effect.object = (BattleEffect*)effect;
        action_step++;
        skill_timer = 0.0f;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 8.0f))
        {
            action_step++;
            is_aiming = 1;
            aim_flags = 0x11;
        }

        break;
    case 2:
        if (g_battle->status->phase >= 6)
        {
            ability_effect.object = 0;
            action_step++;
            return;
        }

        is_aiming = 1;
        aim_flags = 0x11;

        if (get_motion_marker(&part_set, (float*)&marker))
        {
            turn_to_actor(target, (float)0.0f);
            action_step++;
            create_laser_shot((s32)5, (s32)2, (float)150.0f, (float)800.0f, (float)1500.0f, ability,
                              (FieldVec4A*)&aim_direction, (s32)(get_chain_bonus()));
            flash_color.unk04 = 255.0f;
            flash_color.unk08 = 255.0f;
            flash_color.unk0c = 128.0f;
            flash_color.unk00 = 0;
            create_muzzle_flash((Battle2D6F30Object5*)&flash_color);
            ability_effect.object = 0;
            return;
        }

        float turn_timer = skill_timer - g_frame_ticks;
        skill_timer = turn_timer;

        if (turn_timer <= 0.0f)
        {
            skill_timer = 6.0f;
            turn_to_actor(target, (float)0.1f);
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
