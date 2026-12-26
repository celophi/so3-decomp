#include "overlays/3253-00/enemies/dragoon.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/magic_charge_effect.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/enemies/enemy_inlines.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleDragoonActor;
class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle2647C0Object3;
struct Battle361930Object2;
class Battle361A40Object17;
class Battle361A40Object3;
class Battle3626D0Object14;
struct Battle3A1B60Object2;
struct Battle3A1C20Object2;
struct Battle3A3460Object2;

extern u8 D_3E5000[];
extern const char D_3E7F20[];
extern u8 D_3E4FA0[];
extern u8 D_3E4FC0[];
extern u8 D_3E4FE0[];
extern u8 D_3E5020[];
extern u8 D_3E5030[];
extern u8 D_3E5048[];
extern u8 D_3E5060[];
extern u8 D_3E5070[];
extern u8 D_3E5080[];
extern u8 D_3E5090[];

struct Battle361930Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle361930Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleDragoonActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/**
 * @brief Start a breath and store it in one of the two slots.
 * @param self Enemy that acts.
 * @param record Numbers of the settings, the texture and the sequence.
 * @param slot Slot 0, or 1 for the one that distorts the picture.
 */
void start_dragoon_breath(BattleDragoonActor* self, Battle361930Object2* record, s32 slot)
{
    Battle361930Object3 settings;
    ResidentSoundEmitter* node = get_muzzle_joint(self);

    if (node == 0)
    {
        func_115C20(734, D_3E7F08, 0x18A89, 0, 0, 0, 0);
    }

    BattleIndexedData* records = &self->effect_records;
    memcpy(&settings, (void*)battle_get_indexed_entry(records, record->unk00), 0x160);

    if (slot == 0)
    {
        settings.unkb8 = battle_get_indexed_entry(records, record->unk04);
    }
    else
    {
        settings.unkb8 = get_effect_texture(g_battle->app->clut_changer);
    }

    settings.unk124 = self;
    settings.unk128 = 1;
    settings.unk12c = self->action;
    BattleBreathObject* breath = battle_create_breath(self, &settings, (s32)node, 1, 1, 0.0f);

    if (breath != 0)
    {
        s32 sequence_index = record->unk08;

        if (sequence_index >= 0)
        {
            start_breath_sequencer((Battle3B6630Object*)breath, (void*)battle_get_indexed_entry(records, sequence_index));
        }
    }

    self->breaths[slot] = breath;

    if (breath == 0)
    {
        battle_show_debug_text(new (754, D_3E7F08) BattleDebugText, D_3E7F20);
    }
}

class Battle361A40Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x40];
    float unk5c;
    float unk60;
    u8 unk64[0x6];
    s8 unk6a;
    s8 unk6b;
};

class Battle361A40Object17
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

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Run skill 3. One kind casts: it breathes a charge and starts a spell on a random character. The other jumps on the target.
 */
void BattleDragoonActor::update_skill_3()
{
    s32 chosen[2];
    s32 candidates[3];
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = breaths[0];

        if (breath != 0)
        {
            breath->stop();
            breaths[0] = 0;
        }

        action_step = 100;
        void* charge = (void*)cast_effect;

        if (charge != 0)
        {
            end_magic_charge((Battle3A1B60Object2*)charge);
            cast_effect = 0;
        }
    }

    if (variant >> 4 == 0)
    {
        switch (action_step)
        {
        case 0:
            effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5090, (Battle27BD10Object4*)&position,
                                                                     (Battle27BD10Object5*)&rotation, (s32)model, (Battle27BD10Object6*)&effect.slot, 0.0f);
            action_step++;
            break;
        case 1:
            BattleActionTiming* breath_timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)breath_timing->start_frame))
            {
                start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)D_3E5000 + (variant >> 4) * 0xC)), 0);
                action_step++;
            }

            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)target->sound_emitter, &direction);
            battle_actor_turn_to(this, &direction, 0.5f);
            break;
        case 2:
            BattleActionTiming* charge_timing = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)charge_timing->start_frame))
            {
                Battle361A40Object3* new_charge = (Battle361A40Object3*)func_00100E70(0x6C, 546, D_3E7F08);

                if (new_charge != 0)
                {
                    new_charge = (Battle361A40Object3*)func_0039D3F0((Battle3A3460Object2*)new_charge, this);
                }

                if (new_charge != 0)
                {
                    new_charge->unk5c = 3.0f;
                    new_charge->unk60 = 0.1f;
                    new_charge->unk6a = 0;
                    new_charge->unk6b = 0;
                    s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), new_charge, 1, 2);

                    if (slot >= 0)
                    {
                        new_charge->unk14 = 2;
                        new_charge->unk18 = slot;
                    }
                    else if (new_charge != 0)
                    {
                        new_charge->func_slot10();
                        new_charge = 0;
                    }
                }

                cast_effect = (s32)new_charge;
                action_step++;
            }

            break;
        case 3:
            BattleActionTiming* breath_end_timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)breath_end_timing->end_frame))
            {
                BattleBreathObject* breath2 = breaths[0];

                if (breath2 != 0)
                {
                    breath2->stop();
                    breaths[0] = 0;
                    void* charge2 = (void*)cast_effect;

                    if (charge2 != 0)
                    {
                        release_magic_charge((Battle3A1C20Object2*)charge2);
                    }
                }

                action_step++;
            }

            break;
        case 4:
            BattleActionTiming* charge_end_timing = &action_data[action]->timings[1];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)charge_end_timing->end_frame))
            {
                void* charge3 = (void*)cast_effect;

                if (charge3 != 0)
                {
                    end_magic_charge((Battle3A1B60Object2*)charge3);
                    cast_effect = 0;
                }

                if (magic_slot < 0)
                {
                    s32 candidate_count = 0;
                    BattleCharacterManager* characters = g_battle->app->characters;

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        BattleActor* actor = (BattleActor*)characters->actors[i];

                        if (actor != 0 && actor->is_enemy == 0 && !battle_actor_is_down(actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                        {
                            candidates[candidate_count++] = (s32)actor;
                        }
                    }

                    chosen[0] = candidates[resident_random_below(candidate_count)];
                    magic_slot = start_magic((Battle2647C0Object3*)(g_battle->app->magic), 1, this, chosen, 1,
                                             (void*)battle_get_indexed_entry(&effect_records, 0x1A), 0);
                }

                action_step++;
            }

            break;
        }
    }
    else
    {
        switch (action_step)
        {
        case 0:
            battle_enemy_play_voice(this, battle_random() % 100 < 50 ? 0x1107 : 0x1108);
            unk541_bits.touches_ground = 1;
            unk542_bits.ignores_invincibility = 1;
            unk542_bits.overrides_silent_hit = 1;
            *(s32*)&knockback_forward = 0;
            knockback_up = 150.0f;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            Battle361A40Object17* target_node = (Battle361A40Object17*)target->body_joint;

            if (target_node->unk61 == 0)
            {
                target_node->func_slot60();
            }

            jump_end.x = target_node->unk9c;
            jump_end.y = target_node->unkac;
            jump_end.z = target_node->unkbc;
            jump_end.w = 1.0f;
            action_step++;
            break;
        case 1:
            BattleActionTiming* strike_timing = &action_data[action]->timings[2];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)strike_timing->start_frame))
            {
                attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5060, 4, (Battle27BF90Object7*)&position,
                                                                                 (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                 (Battle27BF90Object9*)&attack.slot, 40.0f);
                resident_sound_play_at(g_sound, 0x1CC, body_joint, 0, 0, 0x7F, 0);
                strike_step = 0;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* strike_end_timing = &action_data[action]->timings[2];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)strike_end_timing->end_frame))
            {
                this->attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5070, 4, (Battle27BF90Object7*)&position,
                                                                                       (Battle27BF90Object8*)&rotation, (s32)model,
                                                                                       (Battle27BF90Object9*)&this->attack.slot, 40.0f);

                BattleGeneralAttack* attack = this->attack.get();

                if (is_other_object(attack, 0) != 0)
                {
                    BattleActionData* action_data = this->action_data[action];
                    BattleActionTiming* window_timing = &action_data->timings[1];
                    set_attack_windows_enabled((Battle3C8350Object*)attack, 0);
                    attack->window_count = 0;
                    add_attack_window((Battle3C8390Object2*)this->attack.object, 8, (float)(u32)window_timing->start_frame,
                                      (float)(u32)window_timing->end_frame);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 0, action_data->unk54);
                }

                knockback_forward = 30.0f;
                knockback_up = 60.0f;
                knockback_power = (void*)0x20;
                knockback_resistance = 0;
                action_step++;
            }
            else if (strike_step == 1)
            {
                jump_start = target->position;
                jump_end = position;
                jump_frame = battle_get_part_frame(&part_set);
                strike_step++;
            }

            break;
        case 3:
            BattleGeneralAttack* attack3 = this->attack.get();

            if (is_other_object(attack3, 0) != 0)
            {
                BattleActionTiming* sound_timing = &action_data[action]->timings[1];

                if (!(battle_get_part_frame(&attack3->part_set) < (float)(u32)sound_timing->start_frame))
                {
                    resident_sound_play_at(g_sound, 0x1CF, body_joint, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x1D2, body_joint, 0, 0, 0x7F, 0);
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

struct Battle362470Object5
{
    u8 unk00[0x10];
};

/** @brief Run skill 2: breathe with two breaths while the hit window is open and turn to the target. */
void BattleDragoonActor::update_skill_2()
{
    Battle362470Object5 direction;

    if (g_battle->status->phase >= 5)
    {
        for (s32 i = 0; i < 2; i++)
        {
            BattleBreathObject* breath = breaths[i];

            if (breath != 0)
            {
                breath->stop();
                breaths[i] = 0;
            }
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (variant >> 4 == 1)
        {
            battle_enemy_play_voice(this, 0x1103);
        }

        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            s32 record_offset = (variant >> 4) * 0xC;
            start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)D_3E4FC0 + record_offset)), 0);
            start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)D_3E4FE0 + record_offset)), 1);
            action_step++;
        }

        get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)this->target->sound_emitter, (FieldVec4A*)&direction);
        battle_actor_turn_to(this, &direction, 0.5f);
        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
        {
            for (s32 j = 0; j < 2; j++)
            {
                BattleBreathObject* breath2 = breaths[j];

                if (breath2 != 0)
                {
                    breath2->stop();
                    breaths[j] = 0;
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

class Battle3626D0Object14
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

    virtual float func_slot38(s32 value0, s32 value1);
};

struct Battle3626D0Object9
{
    u8 unk00[0x298];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x246];
    s8 unk4f6;
};

/**
 * @brief Run skill 1. One kind leaps and hits the ground after it touched someone, the other sends two waves over the ground.
 */
void BattleDragoonActor::update_skill_1()
{
    FieldVec4A impact;
    FieldVec4A effect_position;
    FieldVec4A wave_start;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    if (variant >> 4 == 0)
    {
        switch (action_step)
        {
        case 0:
            unk541_bits.touches_ground = 1;
            unk542_bits.ignores_invincibility = 1;
            unk542_bits.overrides_silent_hit = 1;
            *(s32*)&knockback_forward = 0;
            knockback_up = 97.0f;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                resident_sound_play_at(g_sound, 0x20E, sound_emitter, 0, 0, 0x7F, 0);
                strike_step = 0;
                action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                action_step = 100;
            }
            else if (strike_step != 0)
            {
                action_step++;
            }

            break;
        case 3:
            BattleActionTiming* impact_timing = (BattleActionTiming*)((s32)action_data[action] + 0x30);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)impact_timing->start_frame))
            {
                impact = position;
                impact.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5080, 4,
                                                                                            (Battle27BF90Object7*)&impact, (Battle27BF90Object8*)&rotation,
                                                                                            (s32)model, (Battle27BF90Object9*)&this->attack.slot, 0.0f);

                knockback_forward = 80.0f;
                *(s32*)&knockback_up = 0;
                knockback_power = (void*)0x20;
                knockback_resistance = 0;
                action_step++;
            }

            break;
        case 4:
            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            if (is_other_object(this->attack.object, 0) != 0)
            {
                BattleActionTiming* sound_timing = (BattleActionTiming*)((s32)action_data[action] + 0x30);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 30.0f + (float)(u32)sound_timing->start_frame))
                {
                    resident_sound_play_at(g_sound, 0x1CF, body_joint, 0, 0, 0x7F, 0);
                    action_step++;
                }
            }
            else
            {
                action_step++;
            }

            break;
        }
    }
    else
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
            battle_enemy_play_voice(this, battle_random() % 100 < 50 ? 0x1104 : 0x1105);
            action_step++;
            break;
        case 1:
            BattleActionTiming* effect_timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)effect_timing->start_frame))
            {
                effect_position = position;
                effect_position.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E5048, (Battle27BD10Object4*)&effect_position,
                                                                         (Battle27BD10Object5*)&rotation, 0, (Battle27BD10Object6*)&effect.slot, 0.0f);
                action_step++;
            }

            break;
        case 2:
        case 3:
            BattleActionTiming* wave_timing = (BattleActionTiming*)((s32)action_data[action] + 40);

            if (step == 2)
            {
                if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)wave_timing->start_frame)
                {
                    goto block_63;
                }

                goto block_69;
            }

        block_63:

            if (action_step == 3)
            {
                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)wave_timing->end_frame))
                {
                block_69:
                    wave_start = position;
                    wave_start.y = ((Battle3626D0Object14*)g_battle->app->stage_holder->stage)->func_slot38((s32)&position, 0);
                    wave_start.y -= 20.0f;
                    Battle3626D0Object9* wave = (Battle3626D0Object9*)battle_enemy_create_flight(
                        (Battle27B490Object5*)this, (Battle27B490Object6*)D_3E5030, 2000.0f, (Battle27B490Object7*)&wave_start, (Battle27B490Object8*)&rotation,
                        (const FieldVec4A*)D_3E5020, 0);

                    if (wave != 0)
                    {
                        wave->unk298 = 2;
                        wave->unk29c = 0x3F977777;
                        wave->unk4f6 = 0;
                        resident_sound_play_at(g_sound, 0x1CF, body_joint, 0, 0, 0x7F, 0);
                    }

                    action_step++;
                }
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleDragoonActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        resident_sound_play_at(g_sound, 0x20E, sound_emitter, 0, 0, 0x7F, 0);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle362F20Object6
{
    u8 unk00[0xC];
};

struct Battle362F20Object3
{
    Battle362F20Object6 unk00[1];
};

/** @brief Run a normal attack. Attack 0 plays a sound, attack 6 breathes while the hit window is open. */
void BattleDragoonActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* breath = breaths[0];

        if (breath != 0)
        {
            breath->stop();
            breaths[0] = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            resident_sound_play_at(g_sound, 0x20E, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
            break;
        }
    }
    else if (action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
            {
                start_dragoon_breath(this, (Battle361930Object2*)((void*)((s32)((Battle362F20Object3*)D_3E4FA0) + (variant >> 4) * 0xC)), 0);
                action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &action_data[action]->timings[0];

            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->end_frame))
            {
                BattleBreathObject* breath2 = breaths[0];

                if (breath2 != 0)
                {
                    breath2->stop();
                    breaths[0] = 0;
                }

                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: drop the fixed knockback, the breaths, the effects and the magic charge.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleDragoonActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        flag54b = 1;
        flag54c = 1;
    }

    unk541_bits.touches_ground = 0;
    unk542_bits.ignores_invincibility = 0;
    unk542_bits.overrides_silent_hit = 0;

    for (s32 i = 0; i < 2; i++)
    {
        BattleBreathObject* breath = breaths[i];

        if (breath != 0)
        {
            breath->stop();
            breaths[i] = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* effect = this->effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.035714287f;
        this->effect.object = 0;
    }

    if (variant >> 4 == 0 && previous_state == 0xC)
    {
        void* charge = (void*)cast_effect;

        if (charge != 0)
        {
            end_magic_charge((Battle3A1B60Object2*)charge);
            cast_effect = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Update the dragoon and free the magic slot when its spell is over. */
void BattleDragoonActor::update()
{
    update_enemy_actor((Battle27F800Object4*)this);

    if (variant >> 4 == 0 && magic_slot >= 0 && is_magic_slot_finished((s32)g_battle->app->magic, (void*)magic_slot) != 0)
    {
        release_magic_slot((Battle264740Object*)g_battle->app->magic, magic_slot);
        magic_slot = -1;
    }
}

/** @brief Pick the kind and the variant from the character id, then look up the joints. */
void BattleDragoonActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x5B:
        variant = 0;
        break;
    case 0x1F6:
        variant = 1;
        break;
    case 0x1F7:
        variant = 2;
        break;
    case 0x1F8:
        variant = 3;
        break;
    case 0x1F9:
        variant = 4;
        break;
    case 0x1FC:
        variant = 5;
        break;
    case 510:
        variant = 6;
        break;
    case 0x1FD:
        variant = 0x10;
        break;
    case 0x21E:
        variant = 0x11;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
