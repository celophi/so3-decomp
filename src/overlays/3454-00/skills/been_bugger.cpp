
class LibScene;

#include "overlays/3454-00/skills/been_bugger.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2E0910Object3
{
    FieldVec4A unk00;
};

/**
 * @brief Hit an actor with the current uppercut. The upward push varies a little.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void BattleBeenBuggerEffect::hit_actor_with_been_bugger(void* origin, Battle2E0910Object3* point, void* hit_actor)
{
    FieldVec4A position = point->unk00;
    BattleActor* attacker = (BattleActor*)this->attacker;
    attacker->overrides_knockback_resistance = 1;
    attacker->knockback_resistance = (void*)0x20;
    bool enabled = 1;
    float extra_lift = battle_random_scaled(6.0f);

    switch (window_index)
    {
    case 1:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 15.0f;
        attacker->knockback_up = 68.0f + extra_lift;
        attacker->hit_sound = 360;
        break;
    case 2:
        attacker->overrides_knockback = enabled;
        attacker->knockback_forward = 20.0f;
        attacker->knockback_up = 62.0f + extra_lift;
        break;
    case 3:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 35.0f;
        attacker->knockback_up = 30.0f + extra_lift;
        attacker->hit_sound = 360;
        break;
    case 4:
        attacker->overrides_knockback = enabled;
        attacker->overrides_hit_sound = enabled;
        attacker->knockback_forward = 10.0f;
        attacker->knockback_up = 70.0f + extra_lift;
        attacker->hit_sound = 0x169;
        break;
    }

    attacker->battle_apply_attack_hit((BattleActor*)hit_actor, &position, attack_kind, attack_index, (const FieldVec4A*)origin, (s32)(power_rate * power), 0, 0);
    is_finished = 1;
    has_hit = 1;
    attacker->overrides_knockback = 0;
    attacker->overrides_hit_sound = 0;
    attacker->overrides_knockback_resistance = 0;
}

/**
 * @brief Load the attack and choose how it hits.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleGeneralAttack::load_been_bugger_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    hit_mode = 2;
    hit_target_flags = 3;
    return (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF) != 0;
}

/**
 * @brief Stop Been Bugger early and fade out its attack.
 */
void BattleCliffActor::stop_cliff_been_bugger()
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
        BattleEffect* effect = skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            skill_effect.clear();
        }
    }
    else
    {
        skill_effect.object = 0;
    }
}

class Battle2B2050Object;
class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

class Battle2E0CF0Object2;

extern float D_3E03B0[];
extern const u8 D_3E0DA8[];

u32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

struct Battle2E0CF0Object7
{
    u8 unk00[0x8];
};

class Battle2E0CF0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual u8 func_slotC8();

    u8 unk04[0x4C];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[853];
    u8 skips_state_update : 1;
    u8 has_vanished : 1;
    u8 unk545_2 : 1;
    u8 aligns_to_model : 1;
    u8 is_landing : 1;
    u8 fades_when_blocking_view : 1;
    u8 snaps_to_standing : 1;
    u8 was_restarted : 1;
    u8 unk546[0x2A];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E0CF0Object7 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E0CF0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2E0CF0Object11
{
    s8 unk00;
    u8 unk01[0x27];
};

class Battle2E0CF0Object2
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

    u8 unk04[0x4C];
    BattleScene* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    Battle2E0CF0Object5* unk338;
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    float unk360;
    u8 unk364[0x30];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0x6];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0xDB];
    Battle2E0CF0Object11 unk486[9];
    u8 unk5ee[0xA];
    s8 unk5f8;
};

/**
 * @brief Sets where a target comes from.
 * @param target The target.
 * @param kind The kind of the origin.
 * @param index The index of the origin.
 */
static inline void set_origin(Battle2E0CF0Object2* target, s32 kind, s32 index)
{
    target->unk358 = kind;
    target->unk35c = index;
}

/**
 * @brief Run Cliff's Been Bugger. Each time the player chains it, the next uppercut depends on how high the target is.
 * @param self Actor to work on.
 */
void update_cliff_been_bugger(Battle2E0CF0Object5* self)
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;
    FieldVec4A heading;
    FieldVec4A rotation;
    FieldVec4A target_position;
    FieldVec4A new_position;
    FieldVec4A new_rotation;
    FieldVec4A new_direction;
    s32 section;
    s32 sequence;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf) * 8 + 0xB8, 0.0f, 1, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (s32)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), (s32)5));
        Battle2E0CF0Object2* new_effect = (Battle2E0CF0Object2*)new (0) BattleBeenBuggerEffect;

        Battle2E0CF0Object2* effect = new_effect;

        if (effect != 0)
        {
            effect->unk334 = self->unkb88;
            effect->unk338 = self;
            ((Battle2B2F50Object2*)&effect->unk290)->func_slot2C();
            set_origin(effect, 2, self->unkcdf);
            effect->unk50->linked = self->unk50;
            start_position = self->unk60;
            effect->unk60 = start_position;
            start_rotation = self->unk90;
            effect->unk90 = start_rotation;
            void* skill_data = &self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)];
            s32 shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2);
            s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)3) - shape_start);
            bool has_failed = 1;

            if (shape_data != 0)
            {
                if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0),
                                        battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1), shape_data, 1) &
                    0xFF)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, (s32)1, (s32)4);

                    if (slot >= 0)
                    {
                        effect->unk394 = from_sixteenths(self->func_slotC8());
                        effect->unk290 = 4;
                        effect->unk294 = slot;
                        effect->unk3aa = 1;
                        has_failed = 0;
                        effect->unk33c = func_00473390(effect->unk50, D_3E06E0);
                        effect->unk350 = 8.0f;
                        add_attack_window((Battle3C8390Object2*)effect, (s8)4, (float)39.0f, (float)43.0f);
                        add_attack_window((Battle3C8390Object2*)effect, (s8)4, (float)104.0f, (float)109.0f);
                        add_attack_window((Battle3C8390Object2*)effect, (s8)4, (float)170.0f, (float)176.0f);
                        add_attack_window((Battle3C8390Object2*)effect, (s8)4, (float)222.0f, (float)226.0f);
                        add_attack_window((Battle3C8390Object2*)effect, (s8)4, (float)238.0f, (float)242.0f);
                        ((BattleGeneralAttack*)effect)->set_attack_windows_enabled((s8)0);
                        effect->unk486[0].unk00 = 1;
                        self->unk2ec6 = 4;
                        self->unk2ec4 = slot;
                        self->unk2ec8 = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)4, slot);
                    }
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        self->unk2ec0 = effect;
        ((BattleActor*)self)->store_model_direction();
        break;
    case 1:
        ((BattleActor*)self)->battle_actor_turn_to_actor(self->unkb88, (float)0.0f);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 33.0f))
        {
            Battle2E0CF0Object2* running_effect = self->unk2ec0;

            if (running_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_loaded)
                {
                    func_004CCBE0(&self->unk90, &heading);
                    vu0_move_against_xyz(&running_effect->unk60, &self->unk60, &heading, 102.284f);
                    const FieldVec4A* direction = &self->unk90;
                    rotation = *direction;
                    running_effect->unk90 = rotation;
                    running_effect->unk2b0 = heading;
                    running_effect->unk3a2 = 0;
                }
                else
                {
                    self->unk2ec0 = 0;
                }
            }

            self->unk570++;
        }

        break;
    default:
        if (self->unk571 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x18, (s32)0, (u32)-1) != 0)
        {
            self->unk571 = 1;
        }

        if (is_motion_held((BattlePartSet*)self->unk1f0) != 0)
        {
            skip_motion_movement((BattlePartSet*)self->unk1f0);

            if (g_battle->status->phase <= 5)
            {
                if (self->unk571 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury(0x18, 0, 1) != 0)
                {
                    self->unk571 = 0;
                    ((BattleActor*)self)->battle_actor_turn_to_actor(self->unkb88, (float)0.0f);
                    target_position = self->unkb88->position;
                    float target_height = get_ground_height(&target_position) - target_position.y;
                    sequence = 5;

                    if (!(target_height < 660.0f))
                    {
                        section = 2;
                        sequence += 1;
                    }
                    else if (target_height <= 500.0f)
                    {
                        if (!((s32)func_0010CF80() & 3))
                        {
                            section = 3;
                            sequence += 3;
                        }
                        else
                        {
                            section = 1;
                            sequence += 2;
                        }
                    }
                    else if (target_height <= 550.0f)
                    {
                        section = 3;
                        sequence += 3;
                    }
                    else if ((s32)func_0010CF80() & 1)
                    {
                        section = 1;
                        sequence += 2;
                    }
                    else
                    {
                        section = 2;
                        sequence += 1;
                    }

                    float section_frame = D_3E03B0[section];
                    battle_set_part_frame((BattlePartSet*)self->unk1f0, section_frame);
                    void* running_sequencer = (void*)self->unkbb8;

                    if (running_sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 20);
                        self->unkbb8 = 0;
                    }

                    self->unkbb8 = (s32)battle_start_sequencer(
                        self, (void*)battle_get_indexed_entry(
                                  (BattleIndexedData*)(&self->unkda4[((BattlePlayerActor*)self)->find_ability_slot((s32)self->unkcdf)]), sequence));
                    Battle2E0CF0Object2* chained_effect = self->unk2ec0;

                    if (chained_effect != 0)
                    {
                        bool is_still_loaded =
                            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_still_loaded)
                        {
                            battle_set_part_frame((BattlePartSet*)chained_effect->unk1f0, section_frame);
                            ((BattleGeneralAttack*)chained_effect)->set_attack_windows_enabled((s8)0);
                            chained_effect->unk486[section].unk00 = 1;

                            if (section == 3)
                            {
                                chained_effect->unk486[section + 1].unk00 = 1;
                            }

                            new_position = self->unk60;
                            chained_effect->unk60 = new_position;
                            new_rotation = self->unk90;
                            chained_effect->unk90 = new_rotation;
                            func_004CCBE0(&new_rotation, &new_direction);
                            chained_effect->unk2b0 = new_direction;
                            chained_effect->unk3a2 = 0;
                        }
                        else
                        {
                            self->unk2ec0 = 0;
                        }
                    }
                }
                else
                {
                    self->unk545_2 = 1;
                    self->aligns_to_model = 1;
                    battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
                    self->unkcd1 = 0;
                    void* finished_sequencer = (void*)self->unkbb8;

                    if (finished_sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                        self->unkbb8 = 0;
                    }

                    Battle2E0CF0Object2* ended_effect = self->unk2ec0;

                    if (ended_effect != 0)
                    {
                        bool is_ended_effect_loaded =
                            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                        if (is_ended_effect_loaded)
                        {
                            ended_effect->unk3a9 = 1;
                            ended_effect->unk360 = 0.25f;
                        }

                        self->unk2ec0 = 0;
                    }
                }

                resume_motion((BattlePartSet*)self->unk1f0);
                return;
            }

            self->unk545_2 = 1;
            self->aligns_to_model = 1;
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
            void* ended_sequencer = (void*)self->unkbb8;

            if (ended_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, ended_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
