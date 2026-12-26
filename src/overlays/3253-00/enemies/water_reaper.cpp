#include "overlays/3253-00/enemies/water_reaper.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"

struct Battle339B00Object5
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x8];
    Battle339B00Object3* unk58;
    u8 unk60[48];
    u8 unk90[16];
    u8 unka0[336];

    u8* get_unk60()
    {
        return unk60;
    }

    u8* get_unk90()
    {
        return unk90;
    }

    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x30D];
    u8 unk570;
    u8 unk571[0x60E];
    Battle339B00Object5* unkb88;
    u8 unkb8c[0x2418];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle339B00Object2* unk2fa0;
};

struct Battle339B00Object2
{
    u8 unk00[0x5C];
    Battle339B00Object10* unk58;
    u8 unk5c[0x10];
    FieldVec4A unk70;
    u8 unk80[0x2E0];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle339B00Object10
{
    u8 unk00[0x208];
    s32 unk208;
};

struct Battle339B00Object3
{
    u8 unk00[0x90];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Return the position of an actor's body.
 * @param out Receives the position.
 * @param actor Actor.
 */
static inline void get_position(FieldVec4A* out, const Battle339B00Object5* actor)
{
    const Battle339B00Object3* model = actor->unk58;

    out->x = model->unk9c;
    out->y = model->unkac;
    out->z = model->unkbc;
    out->w = 1.0f;
}

/** @brief Run skill 1: rush at the target. */
void BattleWaterReaperActor::update_skill_1()
{
    Battle339B00Object5* self = (Battle339B00Object5*)this;
    float marker;
    float marker2;
    FieldVec4A position;
    FieldVec4A position2;
    FieldVec4A own_position;
    FieldVec4A offset2;
    FieldVec4A offset_value;

    if (g_battle->status->phase >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        loop_motion_section((BattleActor*)self, 1, 1, 1, 0);
        create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E5EA0, (Battle27BD10Object4*)self->get_unk60(),
                                  (Battle27BD10Object5*)self->get_unk90(), self->unk50, 0, 0.0f);
        self->unk570++;
        break;
    case 1:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker);

        if (!(marker < 1.0f))
        {
            clear_vector((LibVector4*)&position2);
            position2.w = 1.0f;
            clear_vector((LibVector4*)&position);
            self->unk2fa0 =
                (Battle339B00Object2*)create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E5EB0, (Battle27BD10Object4*)&position,
                                                                (Battle27BD10Object5*)&position2, 0, (Battle27BD10Object6*)&self->unk2f94, -1.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            if (is_other_object(self->unk2fa0, 0) != 0)
            {
                s32 named47 = self->unk268;
                position.x = 0.8f;
                position.z = 2.0f;
                position.y = 0.8f;
                self->unk2fa0->unk70 = position;
                self->unk2fa0->unk58->unk208 = named47;
                resident_sound_play_at(g_sound, 0x1D6, (ResidentSoundEmitter*)self->unk2fa0->unk58, 0, 0, 0x7F, 0xBB8);
            }

            self->unk570++;
        }

        break;
    case 2:
        get_motion_marker((BattlePartSet*)self->unk1f0, &marker2);

        if (marker2 < 2.0f)
        {
            ::get_position(&own_position, self);
            ::get_position(&offset2, self->unkb88);
            subtract_xyz(&offset2, &offset2, &own_position);
            func_004EA000(&offset2);
            offset2.y = 0.0f;
            battle_actor_turn_to((BattleActor*)self, &offset2, 0.5f);
            offset_value.x = 0.0f;
            offset_value.y = 0.0f;
            offset_value.z = 30.0f;
            offset_value.w = 0.0f;
            FieldVec4A* offset = &offset_value;
            u8* out = self->unka0;
            vu0_dot_matrix_rows(self->unk58->unk90, offset, out);
        }
        else
        {
            if (battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle339B00Object2* effect = self->unk2fa0;

            if (is_other_object(effect, 0) != 0)
            {
                ((BattleEffect*)effect)->release();
                self->unk2fa0 = 0;
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack. */
void BattleWaterReaperActor::update_special_attack_1()
{
    u8 next_step;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E5E90, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&attack.slot, 30.0f);
        action_timer = 0.0f;
        next_step = action_step + 1;
        action_step = next_step;
        break;
    case 1:
        float ticks = action_timer + g_frame_ticks;
        action_timer = ticks;

        if (!(ticks < 15.0f))
        {
            resident_sound_play_at(g_sound, 0x1CF, sound_emitter, 0, 0, 100, 0x1000);
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    case 2:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 end_frame = timing->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame < last_hit_frame))
        {
            attack.object = 0;
            next_step = action_step + 1;
            action_step = next_step;
            break;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run the long attacks: move forward during a part of the motion. */
void BattleWaterReaperActor::update_attack()
{
    FieldVec4A forward;
    float marker;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 6 || action == 7)
    {
        u8 step = action_step;

        switch (step)
        {
        case 0:
            action_step = step + 1;
            break;
        case 1:
            get_motion_marker(&part_set, &marker);

            if (!(marker < 2.0f))
            {
                action_step++;
            }
            else if (!(marker < 1.0f))
            {
                forward.x = 0.0f;
                forward.z = 20.0f;
                forward.y = 0.0f;
                forward.w = 0.0f;
                vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &forward, &velocity);
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the effect and the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleWaterReaperActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = mouth_effect.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        mouth_effect.object = 0;
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleWaterReaperActor::on_model_created()
{
    switch (record->character_id)
    {
    case 4:
        variant = 0;
        break;
    case 0x72:
        variant = 1;
        break;
    case 0x73:
        variant = 2;
        break;
    case 0x74:
        variant = 3;
        break;
    case 0x75:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
