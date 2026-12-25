#include "overlays/3454-00/enemies/azazel.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/general_attack_object.h"

/**
 * @brief Start a skill. Skill 2 is refused while an actor is still held by it.
 * @param action Skill to start.
 * @param opponent Target of the skill.
 */
void BattleAzazelActor::start_skill(s32 action, s32 opponent)
{
    if (action == 0x13)
    {
        if (is_other_object(bind_effect.get(), 0) != 0)
        {
            return;
        }
    }

    start_enemy_skill((Battle27E740Object2*)this, action, (BattleActor*)opponent);
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
class LibTransform;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

class Battle33C010Object3;
struct Battle33C7F0Object;
struct Battle33C7F0Object2;
struct Battle33CC30Object2;

extern u8 D_3E2200[];
extern u8 D_3E2210[];
extern u8 D_3E2220[];
extern u8 D_3E2230[];
extern u8 D_3E2240[];
extern u8 D_3E2250[];
extern u8 D_3E2264[];
extern u8 D_3E2278[];
extern u8 D_3E2288[];

struct Battle33C010Object6
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

class Battle33C010Object3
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

struct Battle33C010Object4
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x2FC];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x188];
    float unk4e8;
    u8 unk4ec[0xD];
    s8 unk4f9;
};

/** @brief Run skill 2: turn to the target and shoot the flight that binds. */
void BattleAzazelActor::update_skill_2()
{
    Battle33C010Object6 direction;
    FieldVec4A joint_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        u32 roll = battle_random();
        s32 voice_id = 0x15F3;

        if ((roll & 0xFF) <= 0x7F)
        {
            voice_id = 0x15F2;
        }

        battle_enemy_play_voice(this, voice_id);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);
        float frame = battle_get_part_frame((BattlePartSet*)part_set.parts);

        if (frame < (float)(u32)timing->start_frame - 3.0f)
        {
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)this->target->sound_emitter, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(this, &direction, 0.016666668f * ((float)(u32)timing->start_frame - 3.0f - frame));
        }
        else
        {
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->start_frame))
        {
            create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2288, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)model, 0,
                                      0.0f);
            s32 action = this->action;

            if (g_battle->status->phase < 5)
            {
                Battle33C010Object3* joint = (Battle33C010Object3*)control_joint3;

                if (joint->unk61 == 0)
                {
                    joint->func_slot60();
                }

                joint_position.x = joint->unk9c;
                joint_position.y = joint->unkac;
                joint_position.z = joint->unkbc;
                joint_position.w = 1.0f;
                Battle33C010Object4* flight = (Battle33C010Object4*)battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2264,
                                                                                               300.0f, (Battle27B490Object7*)&joint_position,
                                                                                               (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2240, 0);

                if (flight != 0)
                {
                    flight->unk4e8 = 30.0f;
                    flight->unk4f9 = 1;
                    flight->unk358 = 1;
                    flight->unk35c = action;
                    resident_sound_play_at(g_sound, 0x1A9, flight->unk58, 0, 0, 0x7F, 0);
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33C360Object6
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle33C360Object4
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x2FC];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x188];
    float unk4e8;
    u8 unk4ec[0xD];
    s8 unk4f9;
};

/** @brief Run skill 1: turn to the target and shoot. */
void BattleAzazelActor::update_skill_1()
{
    Battle33C360Object6 direction;
    FieldVec4A joint_position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x15EE);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[this->action]->timings[0];
        float frame = battle_get_part_frame(&part_set);

        if (frame < (float)(u32)timing->start_frame - 3.0f)
        {
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)this->target->sound_emitter, (FieldVec4A*)&direction);
            direction.unk04 = 0;
            battle_actor_turn_to(this, &direction, 0.016666668f * ((float)(u32)timing->start_frame - 3.0f - frame));
        }
        else
        {
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = &action_data[this->action]->timings[0];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing2->start_frame))
        {
            create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2288, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation, (s32)model, 0,
                                      0.0f);
            s32 action = this->action;

            if (g_battle->status->phase < 5)
            {
                LibTransform* joint = (LibTransform*)control_joint3;

                if (!joint->matrix_ready)
                {
                    joint->update_transform_matrix();
                }

                joint_position.x = joint->transform.m[0][3];
                joint_position.y = joint->transform.m[1][3];
                joint_position.z = joint->transform.m[2][3];
                joint_position.w = 1.0f;
                Battle33C360Object4* flight = (Battle33C360Object4*)battle_enemy_create_flight((Battle27B490Object5*)this, (Battle27B490Object6*)D_3E2250,
                                                                                               800.0f, (Battle27B490Object7*)&joint_position,
                                                                                               (Battle27B490Object8*)&rotation, (const FieldVec4A*)D_3E2230, 0);

                if (flight != 0)
                {
                    flight->unk4e8 = 30.0f;
                    flight->unk4f9 = 1;
                    flight->unk358 = 1;
                    flight->unk35c = action;
                    resident_sound_play_at(g_sound, 0x1A9, flight->unk58, 0, 0, 0x7F, 0);
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the special attack. */
void BattleAzazelActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2220, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 30.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)(s32)lib_find_named_entry((LibEntryManager*)attack->model, (char*)D_3E3860);
        }

        resident_sound_play_at(g_sound, 0x1EF, control_joint3, 0, 0, 0x7F, 0);
        store_model_direction(this);
        action_step++;
        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33C7F0Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[120];
    s32 unk268;

    s32 get_unk268() const
    {
    return unk268;
    }

    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle33C7F0Object2* unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle33C7F0Object* unk2fa0;
    u8 unk2fa4[0x1C];
    u8 unk2fc0[1];
};

struct Battle33C7F0Object
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    u8 unk60[732];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

struct Battle33C7F0Object2
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle33C7F0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

/** @brief Run the attacks. In the long one the attack jumps ahead at a later frame. */
void BattleAzazelActor::update_attack()
{
    Battle33C7F0Object4* self = (Battle33C7F0Object4*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    u8 action = self->unk561;

    if (action == 0)
    {
        switch (self->unk570)
        {
        case 0:
            void* rotation = self->unk90;
            void* origin = self->unk60;
            self->unk2fa0 = (Battle33C7F0Object*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E2200, (s32)4,
                                                                                 (Battle27BF90Object7*)origin, (Battle27BF90Object8*)rotation, self->unk50,
                                                                                 (Battle27BF90Object9*)&self->unk2f94, (float)30.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle33C7F0Object* target = self->unk2fa0;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry(target->unk50, (char*)D_3E3860);
            }

            resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)self->get_unk268(), 0, 0, 0x7F, 0);
            self->unk570++;
            break;
        }
    }
    else if (action == 6)
    {
        switch (self->unk570)
        {
        case 0:
            void* rotation = self->unk90;
            void* origin = self->unk60;
            self->unk2fa0 = (Battle33C7F0Object*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E2210, (s32)4,
                                                                                 (Battle27BF90Object7*)origin, (Battle27BF90Object8*)rotation, self->unk50,
                                                                                 (Battle27BF90Object9*)&self->unk2f94, (float)30.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle33C7F0Object* effect = self->unk2fa0;

            if (is_other_object(effect, 0) != 0)
            {
                effect->unk3aa = 1;
                effect->unk33c = (s32)lib_find_named_entry(effect->unk50, (char*)D_3E3860);
                Battle33C7F0Object2* effect2 = (Battle33C7F0Object2*)self->unk2fa0;
                Battle33C7F0Object2* timing = self->unkbf8[self->unk561];
                Battle33C7F0Object3* entry = (Battle33C7F0Object3*)timing->unk28;
                add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)(u32)entry->unk02, (float)(u32)entry->unk04);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->unk2fa0, (s32)1, (u32)timing->unk54);
            }

            FieldVec4A forward;
            clear_vector((LibVector4*)&forward);
            forward.w = 1.0f;
            forward.z = 282.0f;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &forward, self->unk2fc0);
            resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)self->get_unk268(), 0, 0, 0x7F, 0);
            self->unk570++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f))
            {
                self->unk570++;

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
                {
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = 0;
                }

                if (is_other_object(self->unk2fa0, 0) != 0)
                {
                    vu0_shape_load_plane(self->unk60, self->unk2fc0, self->unk2fa0->unk60);
                    vu0_store_moved_point_vf1_vf2_vf3(self->unk2fa0->unk60);
                }

                resident_sound_play_at(g_sound, 0x1EF, (ResidentSoundEmitter*)self->get_unk268(), 0, 0, 0x7F, 0);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle33CC30Object2
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x194];
    u8 unk1f0[1];
};

/** @brief Keep the bound actor from acting until the effect ends. */
void BattleAzazelActor::update()
{
    float marker;

    if (unk544_bits.is_countered != 0)
    {
        if (is_other_object((Battle33CC30Object2*)bind_effect.get(), 0) != 0 && !battle_actor_is_down((BattleActor*)bound_actor))
        {
            get_motion_marker((BattlePartSet*)(((Battle33CC30Object2*)bind_effect.object)->unk1f0), &marker);

            if (!(marker < 2.0f))
            {
                resident_sound_play_at(g_sound, 0x1E2, ((Battle33CC30Object2*)bind_effect.object)->unk58, 0, 0, 0x7F, 0);
                bind_effect.object = 0;
            }
            else
            {
                func_002AAA10((Battle2AAA10Object*)bound_actor);
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Bind the actor that skill 2 has hit.
 * @param victim Actor that was hit.
 * @param attack_kind Kind of the attack. One for an enemy action.
 * @param action Action of the hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param was_blocked Nonzero if the hit had no effect.
 * TODO: My guess is that was_blocked tells that the hit was guarded or dodged.
 */
void BattleAzazelActor::record_damage_dealt(void* victim, s32 attack_kind, s32 action, s32 hp_damage, s32 mp_damage, u8 was_blocked)
{
    if (attack_kind == 1 && action == 0x13 && !(get_actor_disable_flags((BattleActor*)(Battle290B90Object*)victim) & 0xFF) && was_blocked == 0 &&
        (hp_damage != 0 || mp_damage != 0))
    {
        bind_effect.object = (BattleEffect*)(BattleActor*)create_enemy_model_effect(
            this, (Battle27BD10Object3*)D_3E2278, (Battle27BD10Object4*)&((BattleActor*)victim)->position, 0, 0, (Battle27BD10Object6*)&bind_effect.slot, 0.0f);
        bound_actor = (s32)victim;

        BattleActor* effect = (BattleActor*)bind_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            loop_motion_section(effect, 1, 1, 1, 0);
            resident_sound_play_at(g_sound, 0x1CF, ((BattleActor*)bind_effect.object)->sound_emitter, 0, 0, 0x7F, 0);
        }
    }
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleAzazelActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.25f;
        attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the effects. */
void BattleAzazelActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x200:
        variant = 0;
        break;
    case 0x238:
        variant = 1;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
