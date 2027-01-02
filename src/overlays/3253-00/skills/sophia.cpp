#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/sophia_attack_long_effect.h"
#include "overlays/3253-00/system/Init.h"

/**
 * @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished.
 */
void BattleSophiaActor::update_sophia_spell()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(10, 0.0f, 0, 0);
        motion_player.set_repeat(0);
        action_step++;
        break;
    case 1:
        if (!(motion_player.get_frame() < 35.0f))
        {
            motion_player.set_frame(66.0f);
            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 118.0f))
        {
            action_step++;
            motion_player.set_repeat(1);
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 slot = g_battle->app->magic->start_on_target(ability, this, target, data->block, 0);

            if (slot >= 0)
            {
                action_counter2 = slot;
            }
            else
            {
                action_counter2 = 0xFF;
            }
        }

        break;
    case 3:
    {
        s32 magic_slot = action_counter2;

        if (magic_slot != 0xFF)
        {
            if (g_battle->app->magic->is_slot_finished(magic_slot) != 0)
            {
                g_battle->app->magic->release_slot(magic_slot);
                motion_player.set_repeat(0);
                action_step++;
            }
        }
        else
        {
            action_step++;
        }

        break;
    }
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run the spell in use by its number, unless it was canceled into another one. */
void BattleSophiaActor::update_ability()
{
    switch (ability)
    {
    case 4:
        update_sophia_lightning_blast();
        return;
    case 0xB:
        update_sophia_laser_beams();
        return;
    case 0xC:
        update_sophia_explosion();
        return;
    case 8:
        update_sophia_efreet();
        return;
    case 0xF:
        update_sophia_blood_scylla();
        return;
    case 7:
        update_sophia_gremlins();
        return;
    default:
        update_sophia_spell();
        break;
    }
}

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
class BattlePlayerActor;

/**
 * @brief Run Sophia's dash attack. The dash effect is hidden until the next step.
 */
void BattleSophiaActor::update_sophia_dash_attack()
{
    if (can_cancel == 0 || !check_ability_cancel((BattlePlayerActor*)this, 0))
    {
        switch (action_step)
        {
        case 0:
            if (!(motion_player.get_frame() < 40.0f))
            {
                create_dash_effect((Battle275090Object4*)this, 0);

                if (dash_effect.object == 0)
                {
                    battle_show_debug_text(new (419, g_sophia_cpp_name) BattleDebugText, g_sophia_charge_effect_text);
                }

                action_step++;
                BattleEffect* effect = (BattleEffect*)dash_effect.object;

                if (effect != 0)
                {
                    FieldVec4A scale = effect->model_scale;
                    scale.z = 0.4f;
                    effect->model_scale = scale;
                    lib_scene_set_hidden(effect->model, 1);
                }
            }

            break;
        case 1:
        {
            BattleEffect* effect = (BattleEffect*)dash_effect.object;

            if (effect != 0)
            {
                lib_scene_set_hidden(effect->model, 0);
            }

            action_step++;
            break;
        }
        case 2:
            if (!(motion_player.get_frame() < 52.0f))
            {
                release_dash_effect();
                action_step++;
            }

            break;
        default:
            if (motion_player.is_finished())
            {
                start_next_state();
            }

            break;
        }
    }
}

/**
 * @brief Run Sophia's strong attack at short range, which creates one attack at her position.
 */
void BattleSophiaActor::update_sophia_strong_short_attack()
{
    switch (action_step)
    {
    case 0:
    {
        action_step++;
        BattleGeneralAttack* attack = new (328, g_sophia_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            attack->set_attack(1, action);
            attack->model->linked = model;
            FieldVec4A position = this->position;
            attack->position = position;
            FieldVec4A rotation = this->rotation;
            attack->rotation = rotation;
            BattleIndexedData data;
            set_indexed_data(&data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[battle_slot]));
            bool has_failed = 1;

            if (attack->load((void*)battle_get_indexed_entry(&data, 0x1B), battle_get_indexed_entry(&data, 0x1D), battle_get_indexed_entry(&data, 0x1C), 0) & 0xFF)
            {
                s32 slot;
                BattleEffectManager* manager = g_battle->app->effects;
                slot = manager->add(attack, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    attack->pool = 4;
                    attack->slot = slot;
                    attack->shape_follows_node = 1;
                    attack->shape_node = (LibTransform*)lib_find_named_entry(attack->model, g_adummy01_text);
                    attack->hit_interval = 15.0f;
                    attack->add_window(4, 119.0f, 162.0f);
                    attack_effect.pool = 4;
                    attack_effect.slot = slot;
                    attack_effect.serial = manager->get_serial(4, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        attack_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (375, g_sophia_cpp_name) BattleDebugText, g_sophia_attack_high_short_text);
        }

        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 162.0f))
        {
            attack_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            start_next_state();
        }

        break;
    }
}

/**
 * @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion.
 */
void BattleSophiaActor::update_sophia_shot_attack()
{
    if (action != 0xD || can_cancel == 0 || !check_ability_cancel((BattlePlayerActor*)this, 0))
    {
        switch (action_step)
        {
        case 0:
        {
            BattleSophiaPachinkoCharge* charge = new (229, g_sophia_cpp_name) BattleSophiaPachinkoCharge;

            if (charge != 0)
            {
                turn_to_actor(target, 0.25f);
                FieldVec4A position = this->position;
                charge->position = position;
                FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)sound_emitter)->orientation;
                charge->rotation = rotation;
                charge->set_actors(target, this);
                charge->set_attack(1, action);
                BattleIndexedData data;
                set_indexed_data(&data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[battle_slot]));
                s32 model_data = battle_get_indexed_entry(&data, 0x1E);
                s32 animation_data;

                if (action == 2)
                {
                    animation_data = battle_get_indexed_entry(&data, 0x1F);
                }
                else if (action == 8)
                {
                    animation_data = battle_get_indexed_entry(&data, 0x20);
                }
                else
                {
                    animation_data = battle_get_indexed_entry(&data, 0x25);
                }

                bool has_failed = 1;

                if (charge->load((void*)model_data, animation_data, 0, 0) & 0xFF)
                {
                    BattleEffectManager* manager = g_battle->app->effects;
                    s32 slot = manager->add(charge, 1, 2);

                    if (slot >= 0)
                    {
                        charge->ends_itself = 1;
                        charge->waits_for_particles = 1;
                        charge->set_range(3, 0);
                        has_failed = 0;
                        charge->pool = 2;
                        charge->slot = slot;
                        charge_effect.pool = 2;
                        charge_effect.slot = slot;
                        charge_effect.serial = manager->get_serial(2, slot);
                    }
                }

                if (has_failed)
                {
                    delete charge;
                    charge = 0;
                    FlushCache(0);
                }
            }

            if (charge == 0)
            {
                battle_show_debug_text(new (286, g_sophia_cpp_name) BattleDebugText, g_pachinko_charge_text);
            }

            charge_effect.object = charge;
            action_step++;
            break;
        }
        case 1:
        {
            BattleEffect* charge = charge_effect.object;

            if (charge != 0)
            {
                if (charge->state != 0)
                {
                    charge_effect.object = 0;
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }
        default:
            if (motion_player.is_finished())
            {
                start_next_state();
            }

            break;
        }
    }
}

/** @brief Destroy the object. */
BattleSophiaPachinkoCharge::~BattleSophiaPachinkoCharge()
{
}

/** @brief Run Sophia's normal attacks by action number. */
void BattleSophiaActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action < 6)
    {
        s32 is_cancelled = check_ability_cancel((BattlePlayerActor*)this, 4);

        if (is_cancelled != 0)
        {
            can_cancel = 1;
            return;
        }
    }

    switch (action)
    {
    case 0xC:
        update_sophia_dash_attack();
        return;
    case 2:
    case 8:
    case 0xD:
        update_sophia_shot_attack();
        return;
    case 6:
        update_sophia_strong_short_attack();
        return;
    default:
        this->BattlePlayerActor::update_attack();
        return;
    }
}

/**
 * @brief Stop a spell early and end its effect.
 */
void BattleSophiaActor::stop_sophia_spell()
{
    ability_active = 0;

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect[0].object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect[0].is_registered();

            if (is_loaded)
            {
                effect->is_finished = 1;
                effect->stops_emitters_at_end = 1;
            }

            skill_effect[0].object = 0;
            skill_effect[0].pool = -1;
            skill_effect[0].slot = -1;
            skill_effect[0].serial = -1;
        }
    }
    else
    {
        skill_effect[0].object = 0;
    }
}

/**
 * @brief Clean up after a spell or attack that was interrupted, then do what every player character does on a state change.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void BattleSophiaActor::change_sophia_state(u8 new_state, s32 old_state)
{
    if (ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if (state == 6 || state == 7 || state == 0x10)
        {
            switch (ability)
            {
            case 4:
                stop_sophia_spell();
                break;
            default:
                ability_active = 0;

                release_sequencer(3);

                break;
            }
        }
    }
    else if ((old_state & 0xFF) == 5 && g_battle->status->phase <= 5)
    {
        BattleEffect* charge = charge_effect.object;

        if (charge != 0)
        {
            bool is_loaded = charge_effect.is_registered();

            if (is_loaded)
            {
                charge->is_fading = 1;
                charge->fade_rate = 0.035714287f;
            }

            charge_effect.clear();
        }

        BattleGeneralAttack* attack = attack_effect.object;

        if (attack != 0)
        {
            bool is_loaded = attack_effect.is_registered();

            if (is_loaded)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
            }

            attack_effect.clear();
        }
    }

    update_player_on_state_change((Battle276C80Actor*)this, new_state, old_state);
}

/** @brief Update the actor, unless the battle is paused. */
void BattleSophiaActor::update()
{
    if (is_ready != 0 && (g_battle->status->pause_flags & 0x13) == 0)
    {
        BattlePlayerActor::update();
    }
}

/** @brief Construct Sophia with no running effects. */
BattleSophiaActor::BattleSophiaActor()
{
    skill_effect[0].reset();
    skill_effect[1].reset();
    skill_effect[2].reset();
    skill_effect[3].reset();
    attack_effect.object = 0;
    charge_effect.object = 0;
}

/**
 * @brief Run Sophia's cast of Laser Beams. Her motion loops until the spell is finished.
 */
void BattleSophiaActor::update_sophia_laser_beams()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(motion_player.get_frame() < 97.0f))
        {
            action_step++;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            g_battle->app->magic->start_on_target(ability, this, target, data->block, 0);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Let the running sequencer play its end and release it soon after.
 * @param self Actor to work on.
 */
static inline void end_sophia_charge(BattleSophiaActor* self)
{
    if (self->sequencer != 0)
    {
        self->sequencer->signals[7] = 1;

        self->release_sequencer(20);
    }
}

/**
 * @brief Run Sophia's cast of Lightning Blast: an effect while she prepares, then a turn to the target and the spell.
 */
void BattleSophiaActor::update_sophia_lightning_blast()
{
    if (action_step <= 2 && g_battle->status->phase >= 6)
    {
        end_sophia_charge(this);
        action_step = 3;
    }

    switch (action_step)
    {
    case 0:
    {
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 6));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (75, g_lightning_blast_skill_cpp_name) BattleDebugText, g_lightning_blast_skill_sequencer_text);
        }

        BattleEffect* effect = new (78, g_lightning_blast_skill_cpp_name) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)sound_emitter)->orientation;
            effect->rotation = rotation;
            effect->model->linked = model;
            effect->set_actors(this, this);
            effect->set_attack(2, ability);
            bool has_failed = 1;
            effect->loops_motion = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 3), battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    effect->pool = 4;
                    effect->slot = slot;
                    has_failed = 0;
                    effect->set_range(3, 0);
                    skill_effect[0].pool = 4;
                    skill_effect[0].slot = slot;
                    skill_effect[0].serial = manager->get_serial(4, slot);
                }
            }

            if (has_failed)
            {
                delete effect;
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (121, g_lightning_blast_skill_cpp_name) BattleDebugText, g_lightning_blast_skill_emitter_text);
        }

        skill_effect[0].object = effect;
        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 121.0f))
        {
            turn_to_actor(target, 0.25f);
            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 136.0f))
        {
            action_step++;
            end_sophia_charge(this);
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            g_battle->app->magic->start_on_target(ability, this, target, data->block, 0);
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
}

/**
 * @brief Run Sophia's cast of Gremlins. The spell starts in the middle of the motion.
 */
void BattleSophiaActor::update_sophia_gremlins()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(motion_player.get_frame() < 90.0f))
        {
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            g_battle->app->magic->start_on_target(ability, this, target, data->block, 0);
            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
