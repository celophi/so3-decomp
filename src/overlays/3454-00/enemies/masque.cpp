#include "overlays/3454-00/enemies/masque.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"

/**
 * @brief Start a skill if it fits the present situation.
 *
 * While a victim is replaced, skills 1 and 2 are refused. Skills 3 and 4 need such a victim.
 *
 * @param action Skill to start.
 * @param opponent Target of the skill.
 */
void BattleMasqueActor::start_skill(s32 action, s32 opponent)
{
    if (action == 0x12 || action == 0x13)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
        {
            replacement_slot = -1;
            replacement_serial = -1;
            replacement_pool = -1;
            replacement = 0;
        }

        if (is_other_object(replacement, 0) != 0 || victim_alpha_step != 0.0f)
        {
            return;
        }
    }

    if (action == 0x14 || action == 0x15)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
        {
            replacement_slot = -1;
            replacement_serial = -1;
            replacement_pool = -1;
            replacement = 0;
        }

        if (is_equal((s32)replacement, 0))
        {
            return;
        }
    }

    start_enemy_skill((Battle27E740Object2*)(void*)((s32)this), action, (BattleActor*)opponent);
}

/** @brief Run skill 6: wait for the start frame of the attack. */
void BattleMasqueActor::update_skill_6()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing->start_frame))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 5: wait for the start frame of the attack. */
void BattleMasqueActor::update_skill_5()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];

        if (!(battle_get_part_frame(&part_set) <= (float)(u32)timing->start_frame))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31EEC0Object4
{
    float unk00;
    u8 unk04[0xC];
};

struct Battle31EEC0Object3
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

/** @brief Run skill 4: run to the victim and strike when it is close. */
void BattleMasqueActor::update_skill_4()
{
    FieldVec4A offset;
    FieldVec4A forward;
    FieldVec4A velocity;
    Battle31EEC0Object3 forward2;
    FieldVec4A velocity2;
    Battle31EEC0Object4 distance_squared;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        unk542_bits.has_experience_bonus = 1;
        loop_motion_section(this, 0x270F, 1, 1, 0);
        action_step++;
        break;
    case 1:
        subtract_xyz(&offset, &((BattleMasqueActor*)victim)->position, &position);
        vu0_length_squared_xyz(&offset, &distance_squared);

        if (distance_squared.unk00 <= 52900.0f)
        {
            set_motion(0xCB, 0.0f, 0, 0);
            unk542_bits.has_experience_bonus = 0;
            action_step++;
        }
        else
        {
            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = 1.0f;
            forward.w = 0.0f;
            vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &forward, &this->velocity);
            this->velocity.x *= 15.0f;
            this->velocity.y *= 15.0f;
            this->velocity.z *= 15.0f;
            this->velocity.w *= 15.0f;
            velocity = this->velocity;
        }

        offset.y = 0.0f;
        func_004CF5E0(&offset);
        battle_actor_turn_to(this, &offset, 0.1f);
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= 0.0f))
        {
            battle_enemy_update_action(this);
            return;
        }

        forward2.unk00 = 0.0f;
        forward2.unk04 = 0.0f;
        forward2.unk08 = 1.0f;
        forward2.unk0c = 0.0f;
        vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &forward2, &this->velocity);
        this->velocity.x *= 15.0f;
        this->velocity.y *= 15.0f;
        this->velocity.z *= 15.0f;
        this->velocity.w *= 15.0f;
        velocity2 = this->velocity;
        break;
    }
}

/** @brief Run skill 3: jump to a place in front of the victim. */
void BattleMasqueActor::update_skill_3()
{
    float marker;
    FieldVec4A offset;
    FieldVec4A offset2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f) && marker < 2.0f)
        {
            subtract_xyz(&offset, &((BattleMasqueActor*)victim)->position, &position);
            float distance = vector_length(&offset);
            float speed = 0.1f * (distance - 180.0f);
            offset.y = 0.0f;
            func_004CF5E0(&offset);
            battle_actor_turn_to(this, &offset, 0.05f);
            offset.x *= speed;
            offset.y *= speed;
            offset.z *= speed;
            offset.w *= speed;
            offset2 = offset;
            velocity = offset2;
        }
        else if (!(marker < 3.0f))
        {
            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31F440Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x1DB];
    s8 unk1df;
    u8 unk1e0[0x3];
    s8 unk1e3;
};

struct Battle31F440Object5
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Run skill 2: show an effect in place of the opponent for a while.
 *
 * Works within 700 units. The opponent fades out while the effect fades in.
 *
 */
void BattleMasqueActor::update_skill_2()
{
    FieldVec4A offset;
    Battle31F440Object5 color;
    FieldVec4A distance_squared;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        Battle31F440Object2* timing = (Battle31F440Object2*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) <= (float)(u32)timing->unk02))
        {
            BattleActor* opponent = this->target;
            offset.x = position.x - opponent->position.x;
            offset.y = position.y - opponent->position.y;
            offset.z = position.z - opponent->position.z;
            offset.w = position.w;

            if (get_actor_disable_flags(this->target) == 0)
            {
                vu0_length_squared_xyz(&offset, &distance_squared);

                if (distance_squared.x <= 490000.0f)
                {
                    this->victim = this->target;
                    BattleActor* victim = (BattleActor*)this->victim;
                    void* rotation = &victim->rotation;
                    replacement = (Battle31F440Object2*)create_enemy_effect(this, 0x17, (Battle27C2A0Object4*)&victim->position.x,
                                                                            (Battle27C2A0Object5*)rotation, 0, 0, (Battle27C2A0Object7*)&replacement_slot);

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
                    {
                        replacement_slot = -1;
                        replacement_serial = -1;
                        replacement_pool = -1;
                        replacement = 0;
                    }

                    Battle31F440Object2* effect = (Battle31F440Object2*)replacement;

                    if (is_other_object(effect, 0) != 0)
                    {
                        effect->unk1df = 0;
                        effect = (Battle31F440Object2*)replacement;
                        effect->unk1e3 = 1;
                        set_model_render_mode((Battle270480Object4*)replacement, 2);
                        color.unk0c = 0;
                        color.unk00 = 1.0f;
                        color.unk04 = 1.0f;
                        color.unk08 = 1.0f;
                        battle_effect_body_set_color((Battle270810Object6*)replacement, (const FieldVec4A*)&color);
                        create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2E58, (Battle27BD10Object4*)&((BattleActor*)this->victim)->position.x, 0, 0,
                                                  0, 0.0f);
                        s32 emitter = (s32)sound_emitter;
                        resident_sound_play_at(g_sound, 0x236, (ResidentSoundEmitter*)emitter, 0, 0, 0x7F, 0);
                    }

                    replacement_time = 600.0f;
                    victim_alpha_step = -0.1f;
                    set_model_render_mode((Battle270480Object4*)this->victim, 2);
                }
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31F6D0Object5
{
    u8 unk00[0x58];
    s32 unk58;

    s32 get_unk58() const
    {
    return unk58;
    }

    u8 unk5c[0x4];
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    u8 unk70[0x180];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle31F6D0Object3* unk2fa0;
    BattleActor* unk2fa4;
    float unk2fa8;
    u8 unk2fac[0x8];
    s32 unk2fb4;
};

struct Battle31F6D0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle31F6D0Object3
{
    u8 unk00[0x1DF];
    s8 unk1df;
    u8 unk1e0[0x3];
    u8 unk1e3[1];
};

struct Battle31F6D0Object4
{
    s8 unk00;
};

struct Battle31F6D0Object6
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Run skill 1: show an effect in place of the opponent for a while.
 *
 * Same as skill 2 with another effect.
 *
 */
void BattleMasqueActor::update_skill_1()
{
    Battle31F6D0Object5* self = (Battle31F6D0Object5*)this;
    FieldVec4A offset;
    Battle31F6D0Object6 color;
    FieldVec4A distance_squared;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        Battle31F6D0Object* timing = (Battle31F6D0Object*)(self->unkbf8[self->unk561] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) <= (float)(u32)timing->unk02))
        {
            BattleActor* opponent = self->unkb88;
            offset.x = self->unk60 - opponent->position.x;
            offset.y = self->unk64 - opponent->position.y;
            offset.z = self->unk68 - opponent->position.z;
            offset.w = self->unk6c;

            if (get_actor_disable_flags((BattleActor*)(Battle290B90Object*)self->unkb88) == 0)
            {
                vu0_length_squared_xyz(&offset, &distance_squared);

                if (distance_squared.x <= 490000.0f)
                {
                    self->unk2fa4 = self->unkb88;
                    self->unk2fa0 = (Battle31F6D0Object3*)create_enemy_effect((BattleEnemyActor*)self, 0x16, (Battle27C2A0Object4*)&self->unk2fa4->position.x,
                                                                              0, 0, 0, (Battle27C2A0Object7*)&self->unk2f94);

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
                    {
                        self->unk2f94 = -1;
                        self->unk2f98 = -1;
                        self->unk2f9c = -1;
                        self->unk2fa0 = 0;
                    }

                    Battle31F6D0Object3* effect = self->unk2fa0;

                    if (is_other_object(effect, 0) != 0)
                    {
                        effect->unk1df = 0;
                        Battle31F6D0Object4* effect_flags = (Battle31F6D0Object4*)self->unk2fa0->unk1e3;
                        effect_flags->unk00 = 1;
                        set_model_render_mode((Battle270480Object4*)self->unk2fa0, 2);
                        color.unk0c = 0;
                        color.unk00 = 1.0f;
                        color.unk04 = 1.0f;
                        color.unk08 = 1.0f;
                        battle_effect_body_set_color((Battle270810Object6*)self->unk2fa0, (const FieldVec4A*)&color);
                        create_enemy_model_effect((BattleEnemyActor*)self, (Battle27BD10Object3*)D_3E2E58, (Battle27BD10Object4*)&self->unk2fa4->position.x, 0,
                                                  0, 0, 0.0f);
                        resident_sound_play_at(g_sound, 0x236, (ResidentSoundEmitter*)self->get_unk58(), 0, 0, 0x7F, 0);
                    }

                    self->unk2fa8 = 600.0f;
                    self->unk2fb4 = 0xBDCCCCCD;
                    set_model_render_mode((Battle270480Object4*)self->unk2fa4, 2);
                }
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleMasqueActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    default:
        if (!!battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31FA20Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x100];
    s32 unk1a0;
    u8 unk1a4[0x3B];
    s8 unk1df;
    u8 unk1e0[0x9];
    s8 unk1e9;
};

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Update the enemy and the victim it has replaced.
 *
 * The replacement follows the victim, which cannot act and loses its fury. The enemy starts a follow-up skill toward it every 45 ticks. The victim comes back
 * when the time is over or when it is down.
 *
 */
void BattleMasqueActor::update()
{
    FieldVec4A offset;
    FieldVec4A color;
    FieldVec4A color2;
    FieldVec4A distance_squared;

    if (unk544_bits.is_countered != 0)
    {
        BattleState* battle = g_battle;
        BattleStatus* status = battle->status;

        if (status->pause_flags == 0 && status->phase <= 8)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
            {
                replacement_slot = -1;
                replacement_serial = -1;
                replacement_pool = -1;
                replacement = 0;
            }

            if (is_other_object((Battle31FA20Object5*)replacement, 0) != 0)
            {
                if (battle_actor_is_down((BattleActor*)this->victim) == 0)
                {
                    ((Battle31FA20Object5*)replacement)->unk60 = ((BattleActor*)this->victim)->position;
                    ((Battle31FA20Object5*)replacement)->unk90 = ((BattleActor*)this->victim)->rotation;
                    func_002AAA10((Battle2AAA10Object*)this->victim);
                    BattleActor* victim = (BattleActor*)this->victim;
                    float excess_fury = 0.0625f * victim->record->scaled_fury;

                    if (!(excess_fury <= 1.0f))
                    {
                        battle_actor_use_fury(victim, excess_fury - 1.0f);
                    }

                    if (state == 0)
                    {
                        float scale3 = follow_up_delay - D_1B6688;
                        follow_up_delay = scale3;

                        if (scale3 < 0.0f)
                        {
                            FieldVec4A* origin = &((BattleActor*)this->victim)->position;
                            offset.x = position.x - origin->x;
                            offset.y = position.y - origin->y;
                            offset.z = position.z - origin->z;
                            offset.w = position.w;
                            vu0_length_squared_xyz(&offset, &distance_squared);
                            float target_distance_squared = distance_squared.x;

                            if (!(target_distance_squared < 22500.0f) && target_distance_squared <= 250000.0f)
                            {
                                set_action(20);
                                battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                                begin_skill(1);
                            }
                            else if (!(target_distance_squared < 490000.0f))
                            {
                                set_action(0x15);
                                battle_actor_set_state((Battle2A0720Object4*)this, 0xC);
                                begin_skill(1);
                            }

                            follow_up_delay = 45.0f;
                        }
                    }
                }
                else
                {
                    create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2E58, (Battle27BD10Object4*)&((BattleActor*)this->victim)->position, 0, 0, 0,
                                              0.0f);
                    this->victim_alpha_step = 0.1f;
                    this->replacement_time = 0.0f;
                }
            }

            if (state != 0xC)
            {
                float replacement_time = this->replacement_time;

                if (replacement_time != 0.0f)
                {
                    float ticks = replacement_time - D_1B6688;
                    this->replacement_time = ticks;

                    if (!(ticks <= 0.0f) && (battle_actor_is_down((BattleActor*)this->victim) & 0xFF) != 1)
                    {
                        if (g_battle->status->phase >= 5)
                        {
                            goto block_25;
                        }
                    }
                    else
                    {
                    block_25:
                        create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2E58, (Battle27BD10Object4*)&((BattleActor*)this->victim)->position, 0, 0, 0,
                                                  0.0f);
                        this->victim_alpha_step = 0.1f;
                        this->replacement_time = 0.0f;
                    }
                }
            }

            float victim_alpha_step = this->victim_alpha_step;

            if (victim_alpha_step != 0.0f)
            {
                float new_alpha = this->victim_alpha + victim_alpha_step;
                this->victim_alpha = new_alpha;

                if (!(new_alpha < 1.0f))
                {
                    set_model_render_mode((Battle270480Object4*)this->victim, 0);
                    this->victim_alpha = 1.0f;
                    this->victim_alpha_step = 0.0f;

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
                    {
                        replacement_slot = -1;
                        replacement_serial = -1;
                        replacement_pool = -1;
                        replacement = 0;
                    }

                    Battle31FA20Object5* target2 = (Battle31FA20Object5*)replacement;

                    if (is_other_object(target2, 0) != 0)
                    {
                        target2->unk1df = 1;
                        Battle31FA20Object5* effect2 = (Battle31FA20Object5*)replacement;
                        effect2->unk1e9 = 1;
                        effect2->unk1a0 = 0x3EAAAAAB;
                        replacement = 0;
                    }
                }
                else if (new_alpha <= 0.0f)
                {
                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
                    {
                        replacement_slot = -1;
                        replacement_serial = -1;
                        replacement_pool = -1;
                        replacement = 0;
                    }

                    Battle31FA20Object5* effect = (Battle31FA20Object5*)replacement;

                    if (is_other_object(effect, 0) != 0)
                    {
                        set_model_render_mode((Battle270480Object4*)effect, 0);
                    }

                    this->victim_alpha = 0.0f;
                    this->victim_alpha_step = 0.0f;
                }

                float victim_alpha = this->victim_alpha;
                float replacement_alpha = 1.0f - victim_alpha;
                color.w = victim_alpha;
                color.x = 1.0f;
                color.y = 1.0f;
                color.z = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)this->victim, &color);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, replacement_pool, replacement_slot, replacement_serial) == 0)
                {
                    replacement_slot = -1;
                    replacement_serial = -1;
                    replacement_pool = -1;
                    replacement = 0;
                }

                if (is_other_object((Battle31FA20Object5*)replacement, 0) != 0)
                {
                    color2.w = replacement_alpha;
                    color2.x = 1.0f;
                    color2.y = 1.0f;
                    color2.z = 1.0f;
                    battle_effect_body_set_color((Battle270810Object6*)replacement, &color2);
                }
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/** @brief Pick the variant from the character number. */
void BattleMasqueActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x2A:
        variant = 0;
        break;
    case 0x126:
        variant = 1;
        break;
    case 0x127:
        variant = 2;
        break;
    case 0x128:
        variant = 3;
        break;
    case 0x129:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
