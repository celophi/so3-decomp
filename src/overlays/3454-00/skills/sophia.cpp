#include "overlays/3454-00/skills/sophia.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/blood_scylla_skill.h"
#include "overlays/3454-00/skills/explosion_skill.h"
#include "overlays/3454-00/skills/ifrit_sword_skill.h"
#include "overlays/3454-00/skills/meteor_swarm_skill.h"
#include "overlays/3454-00/skills/sophia_attack_long_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2E8E20Object
{
    u8 unk00[0xDA4];
    void* unkda4;
};

/**
 * @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished.
 */
void BattleSophiaActor::update_sophia_spell()
{
    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(80, 0.0f, 0, 0);
        set_motion_repeat(&part_set, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 41.0f))
        {
            battle_set_part_frame(&part_set, 72.0f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 82.0f))
        {
            battle_actor_turn_to_actor(target, 0.2f);
            action_step++;
            return;
        }

        break;
    case 3:
        if (!(battle_get_part_frame(&part_set) < 102.0f))
        {
            action_step++;
            set_motion_repeat(&part_set, 1);
            Battle2E8E20Object* skill_data = (Battle2E8E20Object*)((s32)this + find_ability_slot(ability) * 8);
            s32 started_slot = start_magic_on_target(g_battle->app->magic, ability, this, (s32)target, skill_data->unkda4, 0);

            if (started_slot >= 0)
            {
                action_counter2 = started_slot;
                return;
            }

            action_counter2 = 0xFF;
            return;
        }

        break;
    case 4:
        void* magic_slot = (void*)action_counter2;

        if ((s32)magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, magic_slot) != 0)
            {
                g_battle->app->magic->release_magic_slot((s32)magic_slot);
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
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}

/** @brief Run the spell in use by its number, unless it was canceled into another one. */
void BattleSophiaActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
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
        case 0x11:
            update_sophia_meteor_swarm();
            return;
        default:
            update_sophia_spell();
            break;
        }
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

class Battle2E94A0Object;
struct Battle2E94A0Object6;

/**
 * @brief Run Sophia's dash attack. The dash effect is hidden until the next step.
 */
void BattleSophiaActor::update_sophia_dash_attack()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (action_step)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 40.0f))
            {
                create_dash_effect((Battle275090Object4*)this, 0);
                action_step++;
                BattleEffect* effect = (BattleEffect*)dash_effect.object;

                if (effect != 0)
                {
                    FieldVec4A scale = effect->model_scale;
                    scale.z = 0.4f;
                    effect->model_scale = scale;
                    lib_scene_set_hidden(effect->model, 1);
                    return;
                }
            }

            break;
        case 1:
            BattleEffect* hidden_effect = (BattleEffect*)dash_effect.object;

            if (hidden_effect != 0)
            {
                lib_scene_set_hidden(hidden_effect->model, 0);
            }

            action_step++;
            return;
        case 2:
            if (!(battle_get_part_frame(&part_set) < 52.0f))
            {
                release_dash_effect();
                action_step++;
                return;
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
}

struct Battle2E92E0Object4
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
    BattleSophiaActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle2E92E0Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Run Sophia's attack 6, which creates one attack at her position.
 * TODO: My guess is that this is an attack at short range, because the attack starts at her own position.
 */
void BattleSophiaActor::func_002E92E0()
{
    Battle2E92E0Object4 settings;
    Battle2E92E0Object5 resource;

    switch (action_step)
    {
    case 0:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[battle_slot]));
        settings.unk00 = (s32)&resource;
        settings.unk04 = 0x1C;
        settings.unk08 = 30;
        settings.unk0c = 0x1D;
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
            attack->shape_node = (void*)func_00473390(attack->model, D_3E06E0);
            add_attack_window((Battle3C8390Object2*)attack, 4, 119.0f, 162.0f);
            attack_effect.pool = settings.unk3a;
            attack_effect.slot = settings.unk38;
            attack_effect.serial = settings.unk3c;
        }

        attack_effect.object = attack;
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 162.0f))
        {
            attack_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            start_next_state();
        }

        break;
    }
}

class Battle2E94A0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    u8 unk04[0x54];
    Battle2E94A0Object6* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[872];
    u8 unk558;
    u8 unk559[0x8];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x144];
    u8 unkcd0;
    u8 unkcd1[0x222B];
    Battle2E94A0Object* unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

class Battle2E94A0Object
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
    Battle2E94A0Object4* unk338;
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

struct Battle2E94A0Object6
{
    u8 unk00[0x30];
    FieldVec4A unk30;
};

struct Battle2E94A0Object5
{
    u8 unk00[0x8];
};

/**
 * @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion.
 * @param self Actor to work on.
 */
void update_sophia_shot_attack(Battle2E94A0Object4* self)
{
    Battle2E94A0Object5 resource;
    FieldVec4A position;
    FieldVec4A rotation;
    u8 step;
    Battle2E94A0Object* new_charge;
    Battle2E94A0Object* charge;
    s32 action;
    s32 model_data;
    s32 animation_data;
    s32 shot_animation;
    u8 shot_kind;
    bool has_failed;
    void* effects;
    s32 slot;
    Battle2E94A0Object* running_charge;

    if (self->unk561 != 0xD || self->unkcd0 == 0 || !check_ability_cancel((Battle278710Object4*)self, 0))
    {
        step = self->unk570;

        switch (step)
        {
        case 0:
            new_charge = (Battle2E94A0Object*)new (0) BattleSophiaPachinkoCharge;
            charge = new_charge;

            if (charge != 0)
            {
                ((BattleActor*)self)->battle_actor_turn_to_actor(self->unkb88, 0.25f);
                charge->unk60 = position = self->unk60;
                charge->unk90 = rotation = self->unk58->unk30;
                charge->unk334 = (s32)self->unkb88;
                charge->unk338 = self;
                ((Battle2B2F50Object2*)&charge->unk290)->func_slot2C();
                action = self->unk561;
                charge->unk358 = 1;
                charge->unk35c = action;
                set_indexed_data((CachedDescriptorF2520*)&resource, (BattleIndexedDataBlock*)((void*)g_battle->app->characters->files[self->unk558]));
                model_data = battle_get_indexed_entry((BattleIndexedData*)&resource, 0x1F);

                if (self->unk561 == 2)
                {
                    animation_data = battle_get_indexed_entry((BattleIndexedData*)&resource, 0x20);
                    shot_animation = 0x24;
                    shot_kind = 0;
                }
                else if (self->unk561 == 8)
                {
                    animation_data = battle_get_indexed_entry((BattleIndexedData*)&resource, 0x21);
                    shot_animation = 0x25;
                    shot_kind = 1;
                }
                else
                {
                    animation_data = battle_get_indexed_entry((BattleIndexedData*)&resource, 0x26);
                    shot_animation = 0x25;
                    shot_kind = 2;
                }

                has_failed = 1;

                if (charge->func_slot54(model_data, animation_data, 0, 0) & 0xFF)
                {
                    effects = (void*)(s32)g_battle->app->effects;
                    slot = battle_add_effect((Battle243E90Object3*)effects, charge, 1, 2);

                    if (slot >= 0)
                    {
                        charge->unk39f = 1;
                        charge->unk3a1 = 1;
                        charge->unk298 = 3;
                        charge->unk29c = 0;
                        charge->unk290 = 2;
                        has_failed = 0;
                        charge->unk294 = slot;
                        charge->unk460 = 0;
                        charge->unk464 = 0x22;
                        charge->unk468 = shot_animation;
                        charge->unk46c = 0x23;
                        charge->unk470 = shot_kind;
                        self->unk2f02 = 2;
                        self->unk2f00 = slot;
                        self->unk2f04 = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }

                if (has_failed)
                {
                    if (charge != 0)
                    {
                        charge->func_slot08(1);
                    }

                    charge = 0;
                    func_00121FE0(0);
                }
            }

            self->unk2efc = charge;
            self->unk570++;
            break;
        case 1:
            running_charge = self->unk2efc;

            if (running_charge != 0)
            {
                if (running_charge->unk36c == 0)
                {
                    return;
                }

                self->unk2efc = 0;
                self->unk570++;
                return;
            }

            self->unk570 = step + 1;
            break;
        default:
            if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
            {
                self->func_slot28();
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
        update_sophia_dash_attack();
        return;
    case 2:
    case 8:
    case 0xD:
        update_sophia_shot_attack((Battle2E94A0Object4*)this);
        return;
    case 6:
        func_002E92E0();
        return;
    default:
        this->BattlePlayerActor::update_attack();
        return;
    }
}

/**
 * @brief Stop a spell early and end its effect.
 * @param fades Nonzero to fade out the effect, zero to end it at once and stop its emitters.
 */
void BattleSophiaActor::stop_sophia_spell(u8 fades)
{
    ability_active = 0;
    void* sequencer = (void*)(s32)this->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        this->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = skill_effect[0].object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect[0].is_registered();

            if (is_loaded != 0)
            {
                if (fades == 0)
                {
                    effect->is_finished = 1;
                    effect->stops_emitters_at_end = 1;
                }
                else
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.06666667f;
                }
            }

            skill_effect[0].clear();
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
                stop_sophia_spell(0);
                break;
            case 0x11:
                stop_sophia_spell(1);
                break;
            default:
                ability_active = 0;
                void* sequencer = (void*)(s32)this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                break;
            }
        }
    }
    else if ((old_state & 0xFF) == 5 && g_battle->status->phase <= 5)
    {
        charge_effect.release(0.035714287f);

        attack_effect.release(0.035714287f);
    }

    update_player_on_state_change((Battle276C80Actor*)this, new_state, old_state);
}

struct Battle2E9C20Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
};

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
    float marker;

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&part_set) < 97.0f))
        {
            action_step++;
            BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
            s32 started_slot = start_magic_on_target(g_battle->app->magic, ability, this, (s32)target, skill_data->block, 0);

            if (started_slot >= 0)
            {
                action_counter2 = started_slot;
                return;
            }

            action_counter2 = 0xFF;
        }

        break;
    case 2:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 3.0f))
        {
            set_motion_repeat(&part_set, 1);
            action_step++;
            return;
        }

        break;
    case 3:
        void* magic_slot = (void*)action_counter2;

        if ((s32)magic_slot != 0xFF)
        {
            if (is_magic_slot_finished((s32)g_battle->app->magic, magic_slot) != 0)
            {
                g_battle->app->magic->release_magic_slot((s32)magic_slot);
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
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* finished_sequencer = sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2E9ED0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleSophiaActor* unk20;
    BattleSophiaActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2E9ED0Object3
{
    void* unk00;
    u8 unk04[0xDA0];
};

/**
 * @brief Run Sophia's cast of Lightning Blast: an effect while she prepares, then a turn to the target and the spell.
 */
void BattleSophiaActor::update_sophia_lightning_blast()
{
    Battle2E9ED0Object5 settings;

    if (action_step <= 2 && g_battle->status->phase >= 6)
    {
        BattleSequencer* ending_sequencer = sequencer;

        if (ending_sequencer != 0)
        {
            ending_sequencer->signal7 = 1;
            BattleSequencer* released_sequencer = sequencer;

            if (released_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, released_sequencer, 20);
                sequencer = 0;
            }
        }

        action_step = 3;
    }

    switch (action_step)
    {
    case 0:
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        void* skill_data = (void*)((s32)this + find_ability_slot(ability) * 8);
        skill_data = (u8*)skill_data + 0xDA4;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, 6));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 3;
        settings.unk08 = 4;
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
            skill_effect[0].pool = settings.unk2a;
            skill_effect[0].slot = settings.unk28;
            skill_effect[0].serial = settings.unk2c;
        }

        skill_effect[0].object = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 121.0f))
        {
            battle_actor_turn_to_actor(target, 0.25f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 136.0f))
        {
            action_step++;
            BattleSequencer* charge_sequencer = sequencer;

            if (charge_sequencer != 0)
            {
                charge_sequencer->signal7 = 1;
                BattleSequencer* released_sequencer2 = sequencer;

                if (released_sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, released_sequencer2, 20);
                    sequencer = 0;
                }
            }

            Battle2E9ED0Object3* magic_data = (Battle2E9ED0Object3*)(find_ability_slot(ability) * 8);
            magic_data = (Battle2E9ED0Object3*)((s32)this + (s32)magic_data);
            magic_data++;
            start_magic_on_target(g_battle->app->magic, ability, this, (s32)target, magic_data->unk00, 0);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* finished_sequencer = sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                sequencer = 0;
            }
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
        if (!(battle_get_part_frame(&part_set) < 90.0f))
        {
            start_magic_on_target(g_battle->app->magic, ability, this, (s32)target,
                                  (void*)*(s32*)((u8*)this + 8 * find_ability_slot(ability) + 0xDA4), 0);
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
        }

        break;
    }
}
