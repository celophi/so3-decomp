#include "overlays/3454-00/enemies/enemy_sophia.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/sophia_attack_long_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

class BattleEnemyActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;

struct Battle308170Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemySophiaActor* unk20;
    BattleEnemySophiaActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xB];
};

/**
 * @brief Run Meteor Swarm: show the cast effect, start the magic on the target near the end of the motion and hold the
 *        pose until the magic is over.
 */
void BattleEnemySophiaActor::update_skill_6()
{
    s32 marker;
    Battle308170Object2 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x27));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x25;
        settings.unk08 = 0x26;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            magic_effect.pool = settings.unk2a;
            magic_effect.slot = settings.unk28;
            magic_effect.serial = settings.unk2c;
        }

        magic_effect.object = (BattleEffect*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 50.0f))
        {
            if (invincibility_timer < 450.0f)
            {
                invincibility_timer = 450.0f;
            }

            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 458.0f))
        {
            s32 entry = start_magic_on_target(g_battle->app->magic, 0x11, this, (s32)target, (void*)battle_get_indexed_entry(&effect_records, 0x2D), 0);

            if (entry >= 0)
            {
                action_counter2 = entry;
            }
            else
            {
                action_counter2 = 0xFF;
            }

            action_step++;
            magic_effect.object = 0;
            return;
        }

        break;
    case 3:
        if (get_motion_marker(&part_set, (float*)&marker))
        {
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 4:
        void* counter = (void*)action_counter2;

        if ((s32)counter != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, counter) != 0)
            {
                release_magic_slot((BattleMagicManager*)g_battle->app->magic, (s32)counter);
                set_motion_repeat(&part_set, 0);
                action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&part_set, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

struct Battle308440Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemySophiaActor* unk20;
    BattleEnemySophiaActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

/** @brief Run Lightning Blast: show the cast effect, turn to the target and start the magic. */
void BattleEnemySophiaActor::update_skill_5()
{
    Battle308440Object4 settings;

    if (action_step <= 2 && g_battle->status->phase >= 6)
    {
        BattleSequencer* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            sequencer->signal7 = 1;
            BattleSequencer* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 20);
                this->sequencer = 0;
            }
        }

        action_step = 3;
    }

    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        BattleSequencer* sequencer3 = this->sequencer;
        BattleIndexedData* records = &effect_records;

        if (sequencer3 != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
            this->sequencer = 0;
        }

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x24));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x22;
        settings.unk08 = 0x23;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this;
        BattleEffect* effect = (BattleEffect*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            magic_effect.pool = settings.unk2a;
            magic_effect.slot = settings.unk28;
            magic_effect.serial = settings.unk2c;
        }

        magic_effect.object = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 121.0f))
        {
            turn_to_actor(this->target, 0.25f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 136.0f))
        {
            action_step++;
            BattleSequencer* sequencer4 = this->sequencer;

            if (sequencer4 != 0)
            {
                sequencer4->signal7 = 1;
                BattleSequencer* sequencer5 = this->sequencer;

                if (sequencer5 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer5, 20);
                    this->sequencer = 0;
                }
            }

            start_magic_on_target(g_battle->app->magic, 4, this, (s32)this->target, (void*)battle_get_indexed_entry(&effect_records, 0x2C), 0);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer6 = this->sequencer;

            if (sequencer6 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer6, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle3086F0Object
{
    u8 unk00[0x8];
};

/**
 * @brief Run Blood Scylla: start the magic on the target at once, with the sequence from the data of that magic.
 */
void BattleEnemySophiaActor::update_skill_4()
{
    Battle3086F0Object records;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* entry = (void*)battle_get_indexed_entry(&effect_records, 0x2B);
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)entry);
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)battle_get_indexed_entry((BattleIndexedData*)&records, 0));
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)&records, 6));
        start_magic_on_target(g_battle->app->magic, 0xF, this, (s32)target, entry, 0);
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

/** @brief Run Gremlins: start the magic on the target at frame 90. */
void BattleEnemySophiaActor::update_skill_3()
{
    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 90.0f))
        {
            start_magic_on_target(g_battle->app->magic, 7, this, (s32)target, (void*)battle_get_indexed_entry(&effect_records, 0x2A), 0);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run Laser Beams: start the magic on the target at frame 97 and hold the pose until it is over. */
void BattleEnemySophiaActor::update_skill_2()
{
    float marker;

    switch (action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&part_set) < 97.0f))
        {
            action_step++;
            s32 entry = start_magic_on_target(g_battle->app->magic, 0xB, this, (s32)target, (void*)battle_get_indexed_entry(&effect_records, 0x29), 0);

            if (entry >= 0)
            {
                action_counter2 = entry;
                return;
            }

            action_counter2 = 0xFF;
        }

        break;
    case 1:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 3.0f))
        {
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 2:
        void* counter = (void*)action_counter2;

        if ((s32)counter != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, counter) != 0)
            {
                release_magic_slot((BattleMagicManager*)g_battle->app->magic, (s32)counter);
                set_motion_repeat(&part_set, 0);
                action_step++;
                return;
            }
        }
        else
        {
            set_motion_repeat(&part_set, 0);
            action_step++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = (void*)(s32)this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle308AB0Object
{
    u8 unk00[0x8];
};

/** @brief Run Efreet: start the magic on the target at once, with the sequence from the data of that magic. */
void BattleEnemySophiaActor::update_skill_1()
{
    Battle308AB0Object records;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* entry = (void*)battle_get_indexed_entry(&effect_records, 40);
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)entry);
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)battle_get_indexed_entry((BattleIndexedData*)&records, 0));
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)&records, 5));
        start_magic_on_target(g_battle->app->magic, 8, this, (s32)target, entry, 0);
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle308BE0Object3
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
    BattleEnemySophiaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run the heavy attack for the close distance: one attack whose shape follows a node of its model.
 */
void BattleEnemySophiaActor::update_enemy_sophia_close_heavy_attack()
{
    Battle308BE0Object3 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)&effect_records;
        settings.unk04 = 0x18;
        settings.unk08 = 0x1A;
        settings.unk0c = 0x19;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
            add_attack_window((Battle3C8390Object2*)attack, 4, 119.0f, 162.0f);
            swing_attack.pool = settings.unk3a;
            swing_attack.slot = settings.unk38;
            swing_attack.serial = settings.unk3c;
        }

        swing_attack.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 162.0f))
        {
            swing_attack.object = 0;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            start_next_state();
        }

        break;
    }
}

/**
 * @brief Run a slingshot attack: charge the shot, turn to the target and let it go.
 * @param self Enemy that acts.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void BattleEnemySophiaActor::update_enemy_sophia_slingshot_attack()
{
    FieldVec4A position;
    FieldVec4A rotation;
    u8 step;
    BattleSophiaPachinkoCharge* effect;
    BattleSophiaPachinkoCharge* effect2;
    void* records;
    s32 action;
    s32 entry;
    s32 entry2;
    s32 charge_kind;
    bool is_strong;
    bool has_failed;
    void* effects;
    s32 slot;
    BattleSophiaPachinkoCharge* slingshot_charge;
    step = action_step;

    switch (step)
    {
    case 0:
        effect = new (0) BattleSophiaPachinkoCharge;
        effect2 = effect;

        if (effect2 != 0)
        {
            turn_to_actor(target, 0.25f);
            effect2->position = position = this->position;
            effect2->rotation = rotation = *(FieldVec4A*)&((LibTransform*)sound_emitter)->orientation;
            effect2->target = (void*)((s32)target);
            effect2->attacker = this;
            ((BattleEffectOwner*)&effect2->pool)->link_owner();
            records = &effect_records;
            action = this->action;
            effect2->attack_kind = 1;
            effect2->attack_index = action;
            entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x1B);

            if (this->action == 2)
            {
                entry2 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1C);
                charge_kind = 0x20;
                is_strong = 0;
            }
            else
            {
                entry2 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1D);
                charge_kind = 0x21;
                is_strong = 1;
            }

            has_failed = 1;

            if (effect2->load((void*)entry, entry2, 0, 0) & 0xFF)
            {
                effects = g_battle->app->effects;
                slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 2);

                if (slot >= 0)
                {
                    effect2->ends_itself = 1;
                    effect2->waits_for_particles = 1;
                    effect2->end_mode = 3;
                    effect2->end_limit = 0.0f;
                    effect2->pool = 2;
                    has_failed = 0;
                    effect2->slot = slot;
                    effect2->shot_data = (s32)records;
                    effect2->shot_model_entry = 30;
                    effect2->shot_animation_entry = charge_kind;
                    effect2->shot_shape_entry = 0x1F;
                    effect2->shot_kind = is_strong;
                    this->slingshot_charge.pool = 2;
                    this->slingshot_charge.slot = slot;
                    this->slingshot_charge.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                }
            }

            if (has_failed)
            {
                delete effect2;

                effect2 = 0;
                FlushCache(0);
            }
        }

        this->slingshot_charge.object = effect2;
        action_step++;
        break;
    case 1:
        slingshot_charge = (BattleSophiaPachinkoCharge*)this->slingshot_charge.object;

        if (slingshot_charge != 0)
        {
            if (slingshot_charge->state == 0)
            {
                return;
            }

            this->slingshot_charge.object = 0;
            action_step++;
            return;
        }

        action_step = step + 1;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            start_next_state();
        }

        break;
    }
}

/** @brief Run the current attack. */
void BattleEnemySophiaActor::update_attack()
{
    switch (action)
    {
    case 6:
        update_enemy_sophia_close_heavy_attack();
        return;
    case 2:
    case 7:
        update_enemy_sophia_slingshot_attack();
        return;
    default:
        this->BattleEnemyActor::update_attack();
        return;
    }
}

/**
 * @brief Release the sequence of the skill and end the cast effect.
 * @param fades Nonzero to let the effect fade, zero to let it finish on its own.
 */
void BattleEnemySophiaActor::end_enemy_sophia_cast_effect(u8 fades)
{
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* magic_effect = this->magic_effect.object;

        if (magic_effect != 0)
        {
            bool is_loaded = this->magic_effect.is_registered();

            if (is_loaded != 0)
            {
                if (fades == 0)
                {
                    magic_effect->is_finished = 1;
                    magic_effect->stops_emitters_at_end = 1;
                }
                else
                {
                    magic_effect->is_fading = 1;
                    magic_effect->fade_rate = 0.06666667f;
                }
            }

            this->magic_effect.clear();
        }
    }
    else
    {
        this->magic_effect.object = 0;
    }
}

/**
 * @brief Clean up the running skill or attack when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemySophiaActor::on_state_change(u8 new_state, u8 previous_state)
{
    u8 action = this->action;

    if (action >= 0x12 && ((u32)(new_state - 6) <= 1 || new_state == 0x10))
    {
        switch (action)
        {
        case 0x16:
            end_enemy_sophia_cast_effect((u8)0);
            break;
        case 0x17:
            end_enemy_sophia_cast_effect((u8)1);
            break;
        }
    }
    else
    {
        if (previous_state == 5 && g_battle->status->phase <= 5)
        {
            BattleEffect* slingshot_charge = this->slingshot_charge.object;

            if (slingshot_charge != 0)
            {
                bool is_loaded = this->slingshot_charge.is_registered();

                if (is_loaded)
                {
                    slingshot_charge->is_fading = 1;
                    slingshot_charge->fade_rate = 0.035714287f;
                }

                this->slingshot_charge.object = 0;
                this->slingshot_charge.pool = -1;
                this->slingshot_charge.slot = -1;
                this->slingshot_charge.serial = -1;
            }

            BattleGeneralAttack* swing_attack = this->swing_attack.object;

            if (swing_attack != 0)
            {
                bool is_loaded2 = this->swing_attack.is_registered();

                if (is_loaded2)
                {
                    swing_attack->is_fading = 1;
                    swing_attack->fade_rate = 0.035714287f;
                }

                this->swing_attack.object = 0;
                this->swing_attack.pool = -1;
                this->swing_attack.slot = -1;
                this->swing_attack.serial = -1;
            }
        }
    }

    reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemySophiaActor::BattleEnemySophiaActor()
{
    magic_effect.object = 0;
    magic_effect.slot = -1;
    magic_effect.pool = -1;
    magic_effect.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.reset();
    swing_attack.object = 0;
    slingshot_charge.object = 0;
}
