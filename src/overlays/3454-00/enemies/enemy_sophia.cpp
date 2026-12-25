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

struct Battle264740Object;
class Battle308D70Object;
struct Battle308D70Object4;
struct Battle309190Object;
struct Battle309190Object2;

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
                release_magic_slot((Battle264740Object*)g_battle->app->magic, (s32)counter);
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
            battle_actor_turn_to_actor(this, this->target, 0.25f);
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
                release_magic_slot((Battle264740Object*)g_battle->app->magic, (s32)counter);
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
 * @param self Enemy that acts.
 */
void update_enemy_sophia_close_heavy_attack(BattleEnemySophiaActor* self)
{
    Battle308BE0Object3 settings;
    s32 step = self->action_step;

    switch (step)
    {
    case 0:
        self->action_step = step + 1;
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)&self->effect_records;
        settings.unk04 = 0x18;
        settings.unk08 = 0x1A;
        settings.unk0c = 0x19;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk1c = (s32)self->model;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 1;
        settings.unk30 = self->action;
        settings.unk34 = 15.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
            add_attack_window((Battle3C8390Object2*)attack, 4, 119.0f, 162.0f);
            self->swing_attack.pool = settings.unk3a;
            self->swing_attack.slot = settings.unk38;
            self->swing_attack.serial = settings.unk3c;
        }

        self->swing_attack.object = attack;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 162.0f))
        {
            self->swing_attack.object = 0;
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

class Battle308D70Object
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleEnemySophiaActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    u8 unk36c;
    u8 unk36d[0x32];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0xBE];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s8 unk470;
};

struct Battle308D70Object4
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

class Battle308D70Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

/**
 * @brief Run a slingshot attack: charge the shot, turn to the target and let it go.
 * @param self Enemy that acts.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void update_enemy_sophia_slingshot_attack(BattleEnemySophiaActor* self)
{
    FieldVec4A position;
    FieldVec4A rotation;
    u8 step;
    Battle308D70Object* effect;
    Battle308D70Object* effect2;
    void* records;
    s32 action;
    s32 entry;
    s32 entry2;
    s32 charge_kind;
    bool is_strong;
    bool has_failed;
    void* effects;
    s32 slot;
    Battle308D70Object* slingshot_charge;
    step = self->action_step;

    switch (step)
    {
    case 0:
        effect = (Battle308D70Object*)new (0) BattleSophiaPachinkoCharge;
        effect2 = effect;

        if (effect2 != 0)
        {
            battle_actor_turn_to_actor(self, self->target, 0.25f);
            effect2->unk60 = position = self->position;
            effect2->unk90 = rotation = ((Battle308D70Object4*)self->sound_emitter)->unk30;
            effect2->unk334 = (s32)self->target;
            effect2->unk338 = self;
            ((Battle308D70Object2*)&effect2->unk290)->func_slot2C();
            records = &self->effect_records;
            action = self->action;
            effect2->unk358 = 1;
            effect2->unk35c = action;
            entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x1B);

            if (self->action == 2)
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

            if (effect2->func_slot54(entry, entry2, 0, 0) & 0xFF)
            {
                effects = g_battle->app->effects;
                slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 2);

                if (slot >= 0)
                {
                    effect2->unk39f = 1;
                    effect2->unk3a1 = 1;
                    effect2->unk298 = 3;
                    effect2->unk29c = 0;
                    effect2->unk290 = 2;
                    has_failed = 0;
                    effect2->unk294 = slot;
                    effect2->unk460 = (s32)records;
                    effect2->unk464 = 30;
                    effect2->unk468 = charge_kind;
                    effect2->unk46c = 0x1F;
                    effect2->unk470 = is_strong;
                    self->slingshot_charge.pool = 2;
                    self->slingshot_charge.slot = slot;
                    self->slingshot_charge.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                }
            }

            if (has_failed)
            {
                if (effect2 != 0)
                {
                    effect2->func_slot08(1);
                }

                effect2 = 0;
                FlushCache(0);
            }
        }

        self->slingshot_charge.object = (BattleEffect*)effect2;
        self->action_step++;
        break;
    case 1:
        slingshot_charge = (Battle308D70Object*)self->slingshot_charge.object;

        if (slingshot_charge != 0)
        {
            if (slingshot_charge->unk36c == 0)
            {
                return;
            }

            self->slingshot_charge.object = 0;
            self->action_step++;
            return;
        }

        self->action_step = step + 1;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->part_set.parts))
        {
            self->start_next_state();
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
        update_enemy_sophia_close_heavy_attack(this);
        return;
    case 2:
    case 7:
        update_enemy_sophia_slingshot_attack(this);
        return;
    default:
        this->BattleEnemyActor::update_attack();
        return;
    }
}

/**
 * @brief Release the sequence of the skill and end the cast effect.
 * @param self Enemy that acts.
 * @param fades Nonzero to let the effect fade, zero to let it finish on its own.
 */
void end_enemy_sophia_cast_effect(BattleEnemySophiaActor* self, u8 fades)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* magic_effect = self->magic_effect.object;

        if (magic_effect != 0)
        {
            bool is_loaded = self->magic_effect.is_registered();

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

            self->magic_effect.clear();
        }
    }
    else
    {
        self->magic_effect.object = 0;
    }
}

struct Battle309190Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle309190Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Clean up the running skill or attack when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemySophiaActor::on_state_change(u8 new_state, u8 previous_state)
{
    u8 action = this->action;

    if (action >= 0x12)
    {
        u32 new_state2 = new_state;

        if (new_state2 - 6 > 1)
        {
            if (new_state2 == 0x10)
            {
                goto block_4;
            }

            goto block_12;
        }

    block_4:

        switch (action)
        {
        case 0x16:
            end_enemy_sophia_cast_effect(this, (u8)0);
            break;
        case 0x17:
            end_enemy_sophia_cast_effect(this, (u8)1);
            break;
        }
    }
    else
    {
    block_12:

        if (previous_state == 5 && g_battle->status->phase <= 5)
        {
            Battle309190Object* slingshot_charge = (Battle309190Object*)this->slingshot_charge.object;

            if (slingshot_charge != 0)
            {
                bool is_loaded = this->slingshot_charge.is_registered();

                if (is_loaded)
                {
                    slingshot_charge->unk3a9 = 1;
                    slingshot_charge->unk360 = 0x3D124925;
                }

                this->slingshot_charge.object = 0;
                this->slingshot_charge.pool = -1;
                this->slingshot_charge.slot = -1;
                this->slingshot_charge.serial = -1;
            }

            Battle309190Object2* swing_attack = (Battle309190Object2*)this->swing_attack.object;

            if (swing_attack != 0)
            {
                bool is_loaded2 = this->swing_attack.is_registered();

                if (is_loaded2)
                {
                    swing_attack->unk3a9 = 1;
                    swing_attack->unk360 = 0x3D124925;
                }

                this->swing_attack.object = 0;
                this->swing_attack.pool = -1;
                this->swing_attack.slot = -1;
                this->swing_attack.serial = -1;
            }
        }
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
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
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
    swing_attack.object = 0;
    slingshot_charge.object = 0;
}
