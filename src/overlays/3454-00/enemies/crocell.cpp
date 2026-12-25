#include "overlays/3454-00/enemies/crocell.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle270480Object4;
class Battle27C5C0Object;
class Battle27C5C0Object2;
class Battle291410Object2;
class Battle31DF90Object5;
struct Battle31F440Object2;
struct Battle31F6D0Object3;
struct Battle31FA20Object5;
struct Battle3203E0Object;
struct Battle320710Object;

extern u8 D_3DDA10[];
extern s8 D_3DDA18[];
extern u8 D_3E2E20[];
extern u8 D_3E2E30[];
extern s32 D_3E2E40[];
extern u8 D_3E2E58[];
extern u8 D_3E2E70[];
extern u8 D_3E2E80[];
extern u8 D_3E2E90[];
extern u8 D_3E2E94[];
extern u8 D_3E2E98[];
extern u8 D_3E2E9C[];
extern u8 D_3E3CA0[];

u32 func_0010CF80();

struct Battle31DD20Object2
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object3
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object7
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleCrocellActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x38];
};

struct Battle31DD20Object4
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object5
{
    s32 unk00;
    u8 unk04[0xC];
};

/**
 * @brief Breathe with one of the crocell's breaths during a skill.
 * @param self Enemy.
 * @param breath_index Row of the breath tables: files, voice and sequencer.
 */
void update_crocell_breath(BattleCrocellActor* self, s32 breath_index)
{
    s32 marker;
    Battle31DD20Object7 settings;
    float marker2;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = self->breath;

        if (target != 0)
        {
            target->stop();
            self->breath = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)((void*)((s32)self + 0x1F0)), (float*)&marker))
        {
            self->action_step++;
            battle_enemy_play_voice(self, ((Battle31DD20Object2*)D_3E2E9C)[breath_index].unk00);
            BattleIndexedData* records = &self->effect_records;
            s32 joint = (s32)self->control_joint3;
            memcpy(&settings, (void*)battle_get_indexed_entry(records, ((Battle31DD20Object3*)D_3E2E90)[breath_index].unk00), 0x160);
            settings.unkb8 = battle_get_indexed_entry(records, ((Battle31DD20Object4*)D_3E2E94)[breath_index].unk00);
            settings.unk124 = self;
            settings.unk128 = 1;
            settings.unk12c = self->action;
            self->breath = battle_create_breath(self, &settings, joint, 2, 1, 600.0f);

            if (self->breath != 0)
            {
                start_breath_sequencer((Battle3B6630Object*)self->breath,
                                       (void*)battle_get_indexed_entry(records, ((Battle31DD20Object5*)D_3E2E98)[breath_index].unk00));
            }

            self->unk2f9c = 0;
        }

        break;
    case 1:
        get_motion_marker((BattlePartSet*)((void*)((s32)self + 0x1F0)), &marker2);

        if (!(marker2 < 2.0f))
        {
            self->action_step++;
            BattleBreathObject* breath = self->breath;

            if (breath != 0)
            {
                breath->stop();
                self->breath = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)self + 0x1F0))))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
        }

        break;
    }
}

/** @brief Run skill 4: the third breath. */
void BattleCrocellActor::update_skill_4()
{
    update_crocell_breath(this, 2);
}

/** @brief Run skill 3: the second breath. */
void BattleCrocellActor::update_skill_3()
{
    update_crocell_breath(this, 1);
}

/** @brief Run skill 2: the first breath. */
void BattleCrocellActor::update_skill_2()
{
    update_crocell_breath(this, 0);
}

struct Battle31DF90Object7
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

class Battle31DF90Object5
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

/** @brief Run skill 1: a chain of strikes on the ground that shake the camera, with a last effect at a joint. */
void BattleCrocellActor::update_skill_1()
{
    Battle31DF90Object7 shake_range;
    FieldVec4A position;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        if (stance == 0)
        {
            set_motion(0xB8, 8.0f, 0, 0);
        }
        else
        {
            set_motion(0xEF, 8.0f, 0, 0);
        }

        unk542_bits.has_experience_bonus = 1;
        battle_enemy_play_voice(this, 0x15BB);
        action_step++;
        break;
    case 1:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            set_motion(0xB9, 0.0f, 0, 0);
            action_step++;
            action_counter2 = 0;
        }

        break;
    case 2:
        if (action_counter2 == 0 && !(battle_get_part_frame((BattlePartSet*)part_set.parts) < 125.0f))
        {
            BattleGeneralAttack* target = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2E70, 4,
                                                                                           (Battle27BF90Object7*)&this->position, 0, 0, 0, 60.0f);

            if (target != 0)
            {
                resident_sound_play_at(g_sound, 0x24F, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x20C, (ResidentSoundEmitter*)(s32)target->sound_emitter, 0, 0, 0x7F, 0);
            }

            action_counter2++;
        }

        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            set_motion(0xBA, 0.0f, 0, 0);
            action_step++;
            action_counter2 = 0;
        }

        break;
    case 3:
        if (action_counter2 == 0 && !(battle_get_part_frame((BattlePartSet*)part_set.parts) < 40.0f))
        {
            BattleGeneralAttack* target2 = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2E70, 4,
                                                                                            (Battle27BF90Object7*)&this->position, 0, 0, 0, 60.0f);

            if (target2 != 0)
            {
                resident_sound_play_at(g_sound, 0x24F, sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at(g_sound, 0x20C, (ResidentSoundEmitter*)(s32)target2->sound_emitter, 0, 0, 0x7F, 0);
            }

            action_counter2++;
        }

        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            set_motion(0xBB, 0.0f, 0, 0);
            action_step++;
            action_counter2 = 0;
        }

        break;
    case 4:
        switch (action_counter2)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 40.0f))
            {
                BattleGeneralAttack* target3 = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2E70, 4,
                                                                                                (Battle27BF90Object7*)&this->position, 0, 0, 0, 0.0f);

                if (target3 != 0)
                {
                    resident_sound_play_at(g_sound, 0x24F, sound_emitter, 0, 0, 0x7F, 0);
                    resident_sound_play_at(g_sound, 0x20C, (ResidentSoundEmitter*)(s32)target3->sound_emitter, 0, 0, 0x7F, 0);
                }

                action_counter2++;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 106.0f))
            {
                BattleGeneralAttack* attack = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2E70, 4,
                                                                                               (Battle27BF90Object7*)&this->position, 0, 0, 0, 0.0f);

                if (attack != 0)
                {
                    resident_sound_play_at(g_sound, 0x20C, (ResidentSoundEmitter*)(s32)attack->sound_emitter, 0, 0, 0x7F, 0);
                }

                shake_range.unk00 = 25.0f;
                shake_range.unk04 = 30.0f;
                shake_range.unk08 = 0.0f;
                shake_range.unk0c = 1.0f;
                start_battle_camera_shake_at(g_battle->app->camera, &shake_range, 0, 20.0f, 0.0f);
                resident_sound_play_at(g_sound, 0x19C, sound_emitter, 0, 0, 0x7F, -0xBB8);
                action_counter2++;
            }

            break;
        }

        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            set_motion(0xBC, 0.0f, 0, 0);
            action_step++;
            action_counter2 = 0;
        }

        break;
    case 5:
        if (action_counter2 == 0)
        {
            Battle31DF90Object5* joint = (Battle31DF90Object5*)control_joint3;

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            position.x = joint->unk9c;
            position.y = joint->unkac;
            position.z = joint->unkbc;
            position.w = 1.0f;
            create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2E80, (Battle27BD10Object4*)&position, 0, 0, 0, 0.4f);
            action_counter2++;
        }

        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            if (stance == 0)
            {
                set_motion(0xBD, 0.0f, 0, 0);
            }
            else
            {
                set_motion(240, 0.0f, 0, 0);
            }

            action_step++;
        }

        break;
    case 6:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            start_next_state();
            action_step++;
        }

        break;
    }

    test_attack_hits((Battle2916B0Object4*)(void*)((s32)this));
}

struct Battle31E5F0Object4
{
    s32 unk00[6];
};

extern Battle31E5F0Object4 D_3DDA20;

/**
 * @brief Run the attacks: one motion for the short attack, a combo from a table for the others.
 *
 * Some motions of the combo leave the crocell in its other stance. It turns to its target between them.
 *
 */
void BattleCrocellActor::update_attack()
{
    Battle31E5F0Object4 combo_motions;
    FieldVec4A direction;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    if (action == 0)
    {
        switch (action_step)
        {
        case 0:
            if (stance == 0)
            {
                set_motion(40, 8.0f, 0, 0);
            }
            else
            {
                set_motion(0x29, 8.0f, 0, 0);
            }

            action_step++;
            break;
        }

        battle_enemy_update_action(this);
        return;
    }

    if (action_step <= 0x63)
    {
        combo_motions = D_3DDA20;
        u8 step = action_step;
        s32 motion_kind = combo_motions.unk00[step >> 1];

        if (!(step & 1))
        {
            set_motion(motion_kind + (stance * 3 + 0x58), 0.0f, 0, 0);

            if (motion_kind == 1)
            {
                unk542_bits.has_experience_bonus = 0;
            }
            else
            {
                unk542_bits.has_experience_bonus = 1;
            }

            action_step++;
        }
        else if (battle_part_is_finished((BattlePartSet*)part_set.parts) != 0)
        {
            action_step++;

            if (motion_kind == 1 && combo_motions.unk00[action_step >> 1] != 2)
            {
                stance ^= 1;
            }

            if (motion_kind == 2)
            {
                stance ^= 1;
                start_next_state();
                action_step = 100;
            }
        }
        else
        {
            get_direction_between_nodes(this, (Battle27C5C0Object*)sound_emitter, (Battle27C5C0Object2*)target->sound_emitter, &direction);
            direction.y = 0.0f;
            battle_actor_turn_to(this, &direction, 0.25f);
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}

/**
 * @brief End the breath when a skill is over.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleCrocellActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and find the two step nodes of the model. */
void BattleCrocellActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x4C:
        variant = 0;
        break;
    case 0x1BA:
        variant = 1;
        break;
    case 0x1BB:
        variant = 2;
        break;
    case 0x1BC:
        variant = 3;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
    left_step_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3C90);
    right_step_node = (s32)lib_find_named_entry((LibEntryManager*)model, (char*)D_3E3CA0);
}

/**
 * @brief Start a motion in the version for the current stance.
 *
 * Walking switches the stance with each step.
 *
 * @param self Enemy.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void set_crocell_motion(BattleCrocellActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 played_motion = motion;
    float blend = blend_frames;
    bool is_walk_step = 0;

    switch (played_motion)
    {
    case 0:
        if (self->stance != 0)
        {
            played_motion = 0xE8;
        }

        break;
    case 2:
        if (self->stance != 0)
        {
            played_motion = 0xE9;
        }

        break;
    case 3:
        if (self->last_motion == 0xE9)
        {
            played_motion++;
            self->step_motion++;
            self->stance = 0;
        }
        else
        {
            self->stance = 1;
        }

        break;
    case 4:
        if (self->last_motion == 2)
        {
            played_motion--;
            self->step_motion--;
            self->stance = 1;
        }
        else
        {
            self->stance = 0;
        }

        break;
    case 5:
        self->stance = 1;
        blend = 8.0f;
        break;
    case 6:
        blend = 8.0f;
        self->stance = 0;
        break;
    case 7:
        if (self->stance != 0)
        {
            played_motion = 0xEA;
        }

        break;
    case 8:
        if (self->stance != 0)
        {
            played_motion = 0xEB;
        }

        break;
    case 9:
        if (self->stance != 0)
        {
            played_motion = 0xEC;
        }

        break;
    case 10:
        if (self->stance != 0)
        {
            played_motion = 0xED;
        }

        break;
    case 190:
    case 0xC4:
    case 0xCA:
        is_walk_step = 1;

        if (self->stance != 0)
        {
            played_motion = 0xEE;
        }
        else
        {
            played_motion = 190;
        }

        break;
    }

    self->last_motion = played_motion;
    set_actor_motion(self, played_motion, blend, is_looping, keeps_time);

    if (is_walk_step)
    {
        loop_motion_section(self, 2, 1, 1, 0);
    }
}
