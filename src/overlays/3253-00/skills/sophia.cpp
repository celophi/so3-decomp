#include "overlays/3253-00/skills/sophia.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/blood_scylla_skill.h"
#include "overlays/3253-00/skills/explosion_skill.h"
#include "overlays/3253-00/skills/ifrit_sword_skill.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/sophia_attack_long_effect.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_sophia_spell(BattleSophiaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(10, 0.0f, 0, 0);
        set_motion_repeat(&self->part_set, 0);
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 35.0f))
        {
            battle_set_part_frame(&self->part_set, 66.0f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 118.0f))
        {
            self->action_step++;
            set_motion_repeat(&self->part_set, 1);
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 slot = start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, data->block, 0);

            if (slot >= 0)
            {
                self->action_counter2 = slot;
            }
            else
            {
                self->action_counter2 = 0xFF;
            }
        }

        break;
    case 3:
    {
        s32 magic_slot = self->action_counter2;

        if (magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, (void*)magic_slot) != 0)
            {
                release_magic_slot((Battle264740Object*)g_battle->app->magic, magic_slot);
                set_motion_repeat(&self->part_set, 0);
                self->action_step++;
            }
        }
        else
        {
            self->action_step++;
        }

        break;
    }
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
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
        update_sophia_lightning_blast(this);
        return;
    case 0xB:
        update_sophia_laser_beams(this);
        return;
    case 0xC:
        update_sophia_explosion(this);
        return;
    case 8:
        update_sophia_efreet(this);
        return;
    case 0xF:
        update_sophia_blood_scylla(this);
        return;
    case 7:
        update_sophia_gremlins(this);
        return;
    default:
        update_sophia_spell(this);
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
 * @param self Actor to work on.
 */
void update_sophia_dash_attack(BattleSophiaActor* self)
{
    if (self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        switch (self->action_step)
        {
        case 0:
            if (!(battle_get_part_frame(&self->part_set) < 40.0f))
            {
                create_dash_effect((Battle275090Object4*)self, 0);

                if (self->dash_effect == 0)
                {
                    battle_show_debug_text(new (419, D_3E4A20) BattleDebugText, D_3E4A30);
                }

                self->action_step++;
                BattleEffect* effect = (BattleEffect*)self->dash_effect;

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
            BattleEffect* effect = (BattleEffect*)self->dash_effect;

            if (effect != 0)
            {
                lib_scene_set_hidden(effect->model, 0);
            }

            self->action_step++;
            break;
        }
        case 2:
            if (!(battle_get_part_frame(&self->part_set) < 52.0f))
            {
                release_dash_effect(self);
                self->action_step++;
            }

            break;
        default:
            if (battle_part_is_finished(&self->part_set))
            {
                self->start_next_state();
            }

            break;
        }
    }
}

/**
 * @brief Run Sophia's strong attack at short range, which creates one attack at her position.
 * @param self Actor to work on.
 */
void update_sophia_strong_short_attack(BattleSophiaActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        self->action_step++;
        BattleGeneralAttack* attack = new (328, D_3E4A20) BattleGeneralAttack;

        if (attack != 0)
        {
            set_effect_actors(*attack, self->target, self);
            set_effect_attack(*attack, 1, self->action);
            attack->model->linked = self->model;
            FieldVec4A position = self->position;
            attack->position = position;
            FieldVec4A rotation = self->rotation;
            attack->rotation = rotation;
            BattleIndexedData data;
            set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->battle_slot]));
            bool has_failed = 1;

            if (attack->load((void*)battle_get_indexed_entry(&data, 0x1B), battle_get_indexed_entry(&data, 0x1D), battle_get_indexed_entry(&data, 0x1C), 0) & 0xFF)
            {
                s32 slot;
                void* manager = g_battle->app->effects;
                slot = battle_add_effect((Battle243E90Object3*)manager, attack, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    attack->unk290 = 4;
                    attack->unk294 = slot;
                    attack->shape_follows_node = 1;
                    attack->shape_node = (void*)func_4A0B70((u32)attack->model, D_3E3390);
                    attack->hit_interval = 15.0f;
                    add_attack_window(attack, 4, 119.0f, 162.0f);
                    self->attack_effect.pool = 4;
                    self->attack_effect.slot = slot;
                    self->attack_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        self->attack_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (375, D_3E4A20) BattleDebugText, D_3E4A50);
        }

        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 162.0f))
        {
            self->attack_effect.object = 0;
            self->action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&self->part_set))
        {
            self->start_next_state();
        }

        break;
    }
}

/**
 * @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion.
 * @param self Actor to work on.
 */
void update_sophia_shot_attack(BattleSophiaActor* self)
{
    if (self->action != 0xD || self->can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        switch (self->action_step)
        {
        case 0:
        {
            BattleSophiaPachinkoCharge* charge = new (229, D_3E4A20) BattleSophiaPachinkoCharge;

            if (charge != 0)
            {
                battle_actor_turn_to_actor(self, self->target, 0.25f);
                FieldVec4A position = self->position;
                charge->position = position;
                FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)self->sound_emitter)->orientation;
                charge->rotation = rotation;
                set_effect_actors(*charge, self->target, self);
                set_effect_attack(*charge, 1, self->action);
                BattleIndexedData data;
                set_indexed_data((CachedDescriptorF2520*)&data, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->battle_slot]));
                s32 model_data = battle_get_indexed_entry(&data, 0x1E);
                s32 animation_data;

                if (self->action == 2)
                {
                    animation_data = battle_get_indexed_entry(&data, 0x1F);
                }
                else if (self->action == 8)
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
                    void* manager = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)manager, charge, 1, 2);

                    if (slot >= 0)
                    {
                        charge->ends_itself = 1;
                        charge->waits_for_particles = 1;
                        charge->set_range(3, 0);
                        has_failed = 0;
                        charge->unk290 = 2;
                        charge->unk294 = slot;
                        self->charge_effect.pool = 2;
                        self->charge_effect.slot = slot;
                        self->charge_effect.serial = battle_get_effect_serial((Battle243E00Object2*)manager, 2, slot);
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
                battle_show_debug_text(new (286, D_3E4A20) BattleDebugText, D_3E4A70);
            }

            self->charge_effect.object = charge;
            self->action_step++;
            break;
        }
        case 1:
        {
            BattleEffect* charge = self->charge_effect.object;

            if (charge != 0)
            {
                if (charge->state != 0)
                {
                    self->charge_effect.object = 0;
                    self->action_step++;
                }
            }
            else
            {
                self->action_step++;
            }

            break;
        }
        default:
            if (battle_part_is_finished(&self->part_set))
            {
                self->start_next_state();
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
        s32 is_cancelled = check_ability_cancel((Battle278710Object4*)this, 4);

        if (is_cancelled != 0)
        {
            can_cancel = 1;
            return;
        }
    }

    switch (action)
    {
    case 0xC:
        update_sophia_dash_attack(this);
        return;
    case 2:
    case 8:
    case 0xD:
        update_sophia_shot_attack(this);
        return;
    case 6:
        update_sophia_strong_short_attack(this);
        return;
    default:
        this->BattlePlayerActor::update_attack();
        return;
    }
}

/**
 * @brief Stop a spell early and end its effect.
 * @param self Actor to work on.
 */
void stop_sophia_spell(BattleSophiaActor* self)
{
    self->ability_active = 0;

    if (self->sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = self->skill_effect[0].object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect[0].is_registered();

            if (is_loaded)
            {
                effect->is_finished = 1;
                effect->stops_emitters_at_end = 1;
            }

            self->skill_effect[0].object = 0;
            self->skill_effect[0].pool = -1;
            self->skill_effect[0].slot = -1;
            self->skill_effect[0].serial = -1;
        }
    }
    else
    {
        self->skill_effect[0].object = 0;
    }
}

/**
 * @brief Clean up after a spell or attack that was interrupted, then do what every player character does on a state change.
 * @param self Actor to work on.
 * @param new_state State that begins.
 * @param old_state State that ends.
 */
void change_sophia_state(BattleSophiaActor* self, u8 new_state, s32 old_state)
{
    if (self->ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if (state == 6 || state == 7 || state == 0x10)
        {
            switch (self->ability)
            {
            case 4:
                stop_sophia_spell(self);
                break;
            default:
                self->ability_active = 0;

                if (self->sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }
    else if ((old_state & 0xFF) == 5 && g_battle->status->phase <= 5)
    {
        BattleEffect* charge = self->charge_effect.object;

        if (charge != 0)
        {
            bool is_loaded = self->charge_effect.is_registered();

            if (is_loaded)
            {
                charge->is_fading = 1;
                charge->fade_rate = 0.035714287f;
            }

            self->charge_effect.object = 0;
            self->charge_effect.pool = -1;
            self->charge_effect.slot = -1;
            self->charge_effect.serial = -1;
        }

        BattleGeneralAttack* attack = self->attack_effect.object;

        if (attack != 0)
        {
            bool is_loaded = self->attack_effect.is_registered();

            if (is_loaded)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
            }

            self->attack_effect.object = 0;
            self->attack_effect.pool = -1;
            self->attack_effect.slot = -1;
            self->attack_effect.serial = -1;
        }
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, old_state);
}

/** @brief Update the actor, unless the battle is paused. */
void BattleSophiaActor::update()
{
    if (flag546 != 0 && (g_battle->status->pause_flags & 0x13) == 0)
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
 * @param self Actor to work on.
 */
void update_sophia_laser_beams(BattleSophiaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 97.0f))
        {
            self->action_step++;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, data->block, 0);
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

/**
 * @brief Let the running sequencer play its end and release it soon after.
 * @param self Actor to work on.
 */
static inline void end_sophia_charge(BattleSophiaActor* self)
{
    if (self->sequencer != 0)
    {
        self->sequencer->signal7 = 1;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 20);
            self->sequencer = 0;
        }
    }
}

/**
 * @brief Run Sophia's cast of Lightning Blast: an effect while she prepares, then a turn to the target and the spell.
 * @param self Actor to work on.
 */
void update_sophia_lightning_blast(BattleSophiaActor* self)
{
    if (self->action_step <= 2 && g_battle->status->phase >= 6)
    {
        end_sophia_charge(self);
        self->action_step = 3;
    }

    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(data, 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (75, D_3E4A90) BattleDebugText, D_3E4AB0);
        }

        BattleEffect* effect = new (78, D_3E4A90) BattleEffect;

        if (effect != 0)
        {
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = *(const FieldVec4A*)&((LibTransformOwner*)self->sound_emitter)->orientation;
            effect->rotation = rotation;
            effect->model->linked = self->model;
            set_effect_actors(*effect, self, self);
            set_effect_attack(*effect, 2, self->ability);
            bool has_failed = 1;
            effect->unk458[0] = 0;
            effect->ends_itself = 1;
            effect->waits_for_particles = 1;
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;

            if (effect->load((void*)battle_get_indexed_entry(data, 3), battle_get_indexed_entry(data, 4), 0, 0) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    has_failed = 0;
                    effect->set_range(3, 0);
                    self->skill_effect[0].pool = 4;
                    self->skill_effect[0].slot = slot;
                    self->skill_effect[0].serial = battle_get_effect_serial((Battle243E00Object2*)manager, 4, slot);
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
            battle_show_debug_text(new (121, D_3E4A90) BattleDebugText, D_3E4AD0);
        }

        self->skill_effect[0].object = effect;
        break;
    }
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 121.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.25f);
            self->action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 136.0f))
        {
            self->action_step++;
            end_sophia_charge(self);
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, data->block, 0);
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

/**
 * @brief Run Sophia's cast of Gremlins. The spell starts in the middle of the motion.
 * @param self Actor to work on.
 */
void update_sophia_gremlins(BattleSophiaActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 90.0f))
        {
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            start_magic_on_target(g_battle->app->magic, self->ability, self, (s32)self->target, data->block, 0);
            self->action_step++;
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
