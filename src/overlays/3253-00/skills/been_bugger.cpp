#include "overlays/3253-00/skills/been_bugger.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/cliff.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

/**
 * @brief Hit an actor with the current uppercut.
 * @param self Effect to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void hit_actor_with_been_bugger(BattleBeenBuggerEffect* self, void* origin, const LibVector4* point, void* hit_actor)
{
    FieldVec4A position = *(const FieldVec4A*)point;
    BattleActor* attacker = (BattleActor*)self->unk338;
    attacker->unk542_bits.overrides_silent_hit = 1;
    attacker->knockback_resistance = (void*)0x20;
    bool enabled = 1;

    switch (self->window_index)
    {
    case 1:
        attacker->unk541_bits.touches_ground = enabled;
        attacker->unk541_bits.ignores_gravity = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 65.0f;
        attacker->hit_sound = 0x136;
        break;
    case 2:
        attacker->unk541_bits.touches_ground = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 62.0f;
        break;
    case 3:
        attacker->unk541_bits.touches_ground = enabled;
        attacker->unk541_bits.ignores_gravity = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 10.0f;
        attacker->hit_sound = 0x136;
        break;
    case 4:
        attacker->unk541_bits.touches_ground = enabled;
        attacker->unk541_bits.ignores_gravity = enabled;
        attacker->knockback_forward = 0.0f;
        attacker->knockback_up = 70.0f;
        attacker->hit_sound = 0x137;
        break;
    }

    check_attacker(attacker, 106, D_3E4290);
    check_attack_number(self->attack_kind, 107, D_3E4290);
    check_attack_number(self->attack_index, 108, D_3E4290);
    battle_apply_attack_hit(attacker, hit_actor, &position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
    self->is_finished = 1;
    self->has_hit = 1;
    attacker->unk541_bits.touches_ground = 0;
    attacker->unk541_bits.ignores_gravity = 0;
    attacker->unk542_bits.overrides_silent_hit = 0;
}

/**
 * @brief Load the attack and choose how it hits.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_been_bugger_effect(BattleGeneralAttack* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    self->hit_mode = 2;
    self->hit_target_flags = 3;
    return (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF) != 0;
}

/**
 * @brief Stop Been Bugger early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_been_bugger(BattleCliffActor* self)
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

struct Battle2BF720Object2;
class BattleActor;
struct BattleIndexedData;

struct Battle2E0CF0Object10;
class Battle2E0CF0Object2;

extern float D_3E1D60[];
extern const u8 D_3E42F8[];

u32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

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
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[853];
    u8 flag545;

    u8 flag546;

    u8 flag547;

    u8 flag548;

    u8 flag549;

    u8 flag54a;

    u8 flag54b;

    u8 flag54c;

    u8 flag54d;

    u8 flag54e;

    u8 flag54f;

    u8 flag550;
    u8 unk546[0x28];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x60D];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x125];
    s8 unkcd1;
    u8 unkcd2[0xC];
    u8 unkcdf;
    u8 unkce0[0xAD];
    Battle2E0CF0Object7 unkda4[1059];
    Battle2E0CF0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ec0_old[0x10];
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
    Battle2E0CF0Object10* unk50;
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
    u8 unk364[0x24];
    float unk394;
    u8 unk398[0xA];
    s8 unk3a2;
    u8 unk3a3[0x5];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0xD4];
    Battle2E0CF0Object11 unk486[9];
    u8 unk5ee[0xA];
    s8 unk5f8;
};

struct Battle2E0CF0Object10
{
    u8 unk00[0x7C];
    s32 unk7c;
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
void update_cliff_been_bugger(BattleCliffActor* self)
{
    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 1, 0);
        set_motion_hold(&self->part_set, 1);
        self->action_step++;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 5));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (79, D_3E42A8) BattleDebugText, D_3E42C0);
        }

        BattleBeenBuggerEffect* effect = new (83, D_3E42A8) BattleBeenBuggerEffect;

        if (effect != 0)
        {
            set_effect_actors(*effect, self->target, self);
            set_effect_attack(*effect, 2, self->ability);
            effect->model->linked = self->model;
            FieldVec4A position = self->position;
            effect->position = position;
            FieldVec4A rotation = self->rotation;
            effect->rotation = rotation;
            BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
            s32 shape_source = battle_get_indexed_entry(data, 2);
            s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 3) - shape_source);
            bool has_failed = 1;

            if (shape_data != 0 && effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), shape_data, 1) & 0xFF)
            {
                void* manager = g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)manager, effect, 1, 4);

                if (slot >= 0)
                {
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    has_failed = 0;
                    effect->shape_follows_node = 1;
                    effect->shape_node = lib_find_named_entry(effect->model, (const char*)D_3E3390);
                    effect->hit_interval = 8.0f;
                    add_attack_window(effect, 4, 39.0f, 43.0f);
                    add_attack_window(effect, 4, 104.0f, 109.0f);
                    add_attack_window(effect, 4, 170.0f, 176.0f);
                    add_attack_window(effect, 4, 222.0f, 226.0f);
                    add_attack_window(effect, 4, 238.0f, 242.0f);
                    set_attack_windows_enabled((Battle3C8350Object*)effect, 0);
                    enable_attack_window(effect, 0);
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
            }
        }

        self->skill_effect.object = effect;

        if (effect == 0)
        {
            battle_show_debug_text(new (141, D_3E42A8) BattleDebugText, D_3E42E0);
        }

        store_model_direction(self);
        break;
    case 1:
        battle_actor_turn_to_actor(self, self->target, 0.0f);

        if (!(battle_get_part_frame(&self->part_set) < 33.0f))
        {
            BattleEffect* effect = self->skill_effect.object;

            if (effect != 0)
            {
                bool is_loaded = self->skill_effect.is_registered();

                if (is_loaded)
                {
                    FieldVec4A direction;
                    func_004E7600(&self->rotation, &direction);
                    vu0_move_against_xyz(&effect->position, &self->position, &direction, 102.284f);
                    const FieldVec4A* own_rotation = &self->rotation;
                    FieldVec4A rotation = *own_rotation;
                    effect->rotation = rotation;
                    effect->direction = direction;
                    effect->takes_rotation_direction = 0;
                }
                else
                {
                    self->skill_effect.object = 0;
                }
            }

            self->action_step++;
        }

        break;
    default:
        if (self->action_counter2 == 0 && check_chain_input(self, 0x18, 0, -1) != 0)
        {
            self->action_counter2 = 1;
        }

        if (is_motion_held(&self->part_set) != 0)
        {
            skip_motion_movement(&self->part_set);

            if (g_battle->status->phase <= 5)
            {
                if (self->action_counter2 != 0 && pay_skill_step_fury(self, 0x18, 0, 1) != 0)
                {
                    self->action_counter2 = 0;
                    battle_actor_turn_to_actor(self, self->target, 0.0f);
                    FieldVec4A target_position = self->target->position;
                    float target_height = get_ground_height(&target_position) - target_position.y;
                    s32 sequence = 5;
                    s32 section;

                    if (!(target_height < 660.0f))
                    {
                        section = 2;
                        sequence += 1;
                    }
                    else if (target_height <= 500.0f)
                    {
                        if (!((s32)func_0010DA50() & 3))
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
                    else if ((s32)func_0010DA50() & 1)
                    {
                        section = 1;
                        sequence += 2;
                    }
                    else
                    {
                        section = 2;
                        sequence += 1;
                    }

                    float section_frame = D_3E1D60[section];
                    battle_set_part_frame(&self->part_set, section_frame);

                    if (self->sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 20);
                        self->sequencer = 0;
                    }

                    self->sequencer = battle_start_sequencer(
                        self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], sequence));
                    BattleGeneralAttack* effect = (BattleGeneralAttack*)self->skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->skill_effect.is_registered();

                        if (is_loaded)
                        {
                            battle_set_part_frame(&effect->part_set, section_frame);
                            set_attack_windows_enabled((Battle3C8350Object*)effect, 0);
                            enable_attack_window(effect, section);

                            if (section == 3)
                            {
                                enable_attack_window(effect, section + 1);
                            }

                            FieldVec4A position = self->position;
                            effect->position = position;
                            FieldVec4A rotation = self->rotation;
                            effect->rotation = rotation;
                            FieldVec4A direction;
                            func_004E7600(&rotation, &direction);
                            effect->direction = direction;
                            effect->takes_rotation_direction = 0;
                        }
                        else
                        {
                            self->skill_effect.object = 0;
                        }
                    }
                }
                else
                {
                    self->flag54b = 1;
                    self->flag54c = 1;
                    battle_actor_set_state((Battle2A0720Object4*)self, 0);
                    self->ability_active = 0;

                    if (self->sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                        self->sequencer = 0;
                    }

                    BattleEffect* effect = self->skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = self->skill_effect.is_registered();

                        if (is_loaded)
                        {
                            effect->is_fading = 1;
                            effect->fade_rate = 0.25f;
                        }

                        self->skill_effect.object = 0;
                    }
                }

                resume_motion(&self->part_set);
            }
            else
            {
                self->flag54b = 1;
                self->flag54c = 1;
                self->ability_active = 0;
                battle_actor_set_state((Battle2A0720Object4*)self, 0);

                if (self->sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                    self->sequencer = 0;
                }
            }
        }

        break;
    }
}
