
class LibTransform;

#include "overlays/3454-00/enemies/crystal_statue.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"

struct Battle33AC30Settings
{
    u8 unk00[0x1];
    u8 unk01;
};

struct Battle33AC30World
{
    u8 unk00[0xB4];
    void* unkb4;
};

struct Battle33AC30Manager
{
    u8 unk00[0x18];
    Battle33AC30World* unk18;
    u8 unk1c[0x4C];
    Battle33AC30Settings* unk68;
};

struct Battle33AC30Timing
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
};

struct Battle33AC30Data
{
    u8 unk00[0x20];
    Battle33AC30Timing unk20;
    u8 unk26[0x2];
    Battle33AC30Timing unk28;
};

struct Battle33AC30Slot
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    BattleGeneralAttack* unk0c;
};

struct Battle33AC30Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    LibTransform* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[0x371];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle33AC30Data* unkbf8[2280];
    Battle33AC30Slot unk2f98[3];
    u8 unk2fc8[0x18];
    s32 unk2fe0[2];
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run skill 2: three attacks side by side, 45 degrees apart. */
void BattleCrystalStatueActor::update_skill_2()
{
    Battle33AC30Object* self = (Battle33AC30Object*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk2f98[0].unk0c = 0;
        self->unk2f98[1].unk0c = 0;
        self->unk2f98[2].unk0c = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
    {
        const Battle33AC30Timing* timing = &self->unkbf8[self->unk561]->unk28;

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02 - 31.0f))
        {
            FieldVec4A rotation;
            FieldVec4A rotation2;
            func_004CE4C0((void*)&rotation2, &(const FieldVec4A&)(FieldVec4A(0.0f, -0.7853982f, 0.0f, 1.0f)));
            rotation = self->unk90;
            func_004CEAE0(&rotation, &rotation2);
            func_004CD8A0(&rotation);
            func_004CE4C0((void*)&rotation2, &(const FieldVec4A&)(FieldVec4A(0.0f, 0.7853982f, 0.0f, 1.0f)));

            for (s32 i = 0; i < 3; i++)
            {
                self->unk2f98[i].unk0c = (BattleGeneralAttack*)((BattleEnemyActor*)self)->enemy_create_attack((Battle27BF90Object6*)D_3E22B0, 4,
                                                                                          (Battle27BF90Object7*)&self->unk60, (Battle27BF90Object8*)&rotation,
                                                                                          self->unk50, (Battle27BF90Object9*)&self->unk2f98[i], 30.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f98[i].unk08, self->unk2f98[i].unk00,
                                            self->unk2f98[i].unk04) == 0)
                {
                    self->unk2f98[i].unk00 = -1;
                    self->unk2f98[i].unk04 = -1;
                    self->unk2f98[i].unk08 = -1;
                    self->unk2f98[i].unk0c = 0;
                }

                BattleGeneralAttack* effect = self->unk2f98[i].unk0c;

                if (is_other_object(effect, 0) != 0)
                {
                    ((BattleActor*)effect)->loop_motion_section((s32)6, (s32)1, (s32)1, (s32)0);
                    self->unk2f98[i].unk0c->hit_mode = 2;
                }

                func_004CEAE0(&rotation, &rotation2);
                func_004CD8A0(&rotation);
            }

            self->unk570++;
        }

        break;
    }
    case 1:
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f98[0].unk08, self->unk2f98[0].unk00, self->unk2f98[0].unk04) == 0)
        {
            self->unk2f98[0].unk00 = -1;
            self->unk2f98[0].unk04 = -1;
            self->unk2f98[0].unk08 = -1;
            self->unk2f98[0].unk0c = 0;
        }

        BattleGeneralAttack* effect = self->unk2f98[0].unk0c;

        if (is_other_object(effect, 0) != 0)
        {
            const Battle33AC30Timing* timing = &self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame(&effect->part_set) < (float)(u32)timing->unk02))
            {
                self->unk2fe0[0] = resident_sound_play_at(g_sound, 0x1EE, self->unk58, 0, 0, 0x40, 0);
                self->unk2fe0[1] = resident_sound_play_at(g_sound, 0x201, self->unk58, 0, 0, 0x40, 0xE10);
                self->unk570++;
            }
        }
        else
        {
            self->unk570++;
        }

        break;
    }
    case 2:
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f98[0].unk08, self->unk2f98[0].unk00, self->unk2f98[0].unk04) == 0)
        {
            self->unk2f98[0].unk00 = -1;
            self->unk2f98[0].unk04 = -1;
            self->unk2f98[0].unk08 = -1;
            self->unk2f98[0].unk0c = 0;
        }

        BattleGeneralAttack* effect = self->unk2f98[0].unk0c;

        if (is_other_object(effect, 0) != 0)
        {
            const Battle33AC30Timing* timing = &self->unkbf8[self->unk561]->unk20;

            if (!(battle_get_part_frame(&effect->part_set) < (float)(u32)timing->unk04))
            {
                for (s32 i = 0; i < 2; i++)
                {
                    s32 sound = self->unk2fe0[i];

                    if (sound >= 0)
                    {
                        func_00110920(D_1B65F8, sound, 20);
                        self->unk2fe0[i] = -1;
                    }
                }

                self->unk570++;
            }
        }
        else
        {
            self->unk570++;
        }

        break;
    }
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/** @brief Run the special attack with its own knockback, first up and then forward. */
void BattleCrystalStatueActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        store_model_direction();
        overrides_knockback = 1;
        overrides_knockback_power = 1;
        overrides_knockback_resistance = 1;
        knockback_forward = 30.0f;
        knockback_up = 105.0f;
        knockback_power = (void*)0x20;
        knockback_resistance = 0;
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 end_frame = timing->end_frame;
        float last_hit_frame = (float)(u32)end_frame;

        if (!(frame < last_hit_frame))
        {
            knockback_forward = 100.0f;
            *(s32*)&knockback_up = 0;
            knockback_power = (void*)0x20;
            knockback_resistance = 0;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_2 = 1;
            aligns_to_model = 1;
        }

        break;
    }

    enemy_update_action();
}

struct Battle33B250Object14
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle33B250Object12
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle33B250Object15
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle33B250Object11
{
    u8 unk00[0x10];
};

struct Battle33B250Object13
{
    u8 unk00[0x10];
};

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run the attacks and the answer to a hit. */
void BattleCrystalStatueActor::update_attack()
{
    BattleCrystalStatueActor* self = (BattleCrystalStatueActor*)this;
    FieldVec4A angles;
    Battle33B250Object11 rotation;
    Battle33B250Object12 direction;
    FieldVec4A forward;
    FieldVec4A angles2;
    Battle33B250Object13 rotation2;
    Battle33B250Object14 homing;
    FieldVec4A forward2;
    Battle33B250Object15 homing2;

    if (g_battle->status->phase >= 5)
    {
        self->skill_attacks[0].object = 0;
        self->skill_attacks[1].object = 0;
        self->skill_attacks[2].object = 0;
        self->action_step = 100;
    }

    u8 action = self->action;

    if (action == 0)
    {
        switch (self->action_step)
        {
        case 0:
            BattleActionTiming* target5 = (BattleActionTiming*)((int)self->action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < (float)(u32)target5->start_frame))
            {
                homing.unk00 = 0x3FC90FDB;
                clear_vector((LibVector4*)&angles);
                homing.unk0c = 1.0f;
                homing.unk04 = 0;
                homing.unk08 = 0;
                func_004CE4C0(&rotation, &homing);
                self->attack.object = (BattleGeneralAttack*)(s32)((BattleEnemyActor*)self)->enemy_create_attack((Battle27BF90Object6*)D_3E22A0, 4,
                                                                                      (Battle27BF90Object7*)&angles, (Battle27BF90Object8*)&rotation,
                                                                                      (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                s32 kind3;
                BattleGeneralAttack* target3 = self->attack.object;

                if (is_other_object(target3, 0) != 0)
                {
                    kind3 = (s32)self->control_joint4;
                    target3->unk458[0] = 1;
                    self->attack.object->sound_emitter->parent_transform = (LibTransform*)kind3;
                    self->sound_handles[0] = resident_sound_play_at(g_sound, 0x234, self->sound_emitter, 0, 0, 120, 0x1000);
                    self->sound_handles[1] = resident_sound_play_at(g_sound, 0x23, self->sound_emitter, 0, 0, 0x23, 0x1000);
                }

                self->action_step++;
            }

            if (self->counter_step == 2)
            {
                get_direction_between_nodes(self, self->sound_emitter, self->target->sound_emitter, (FieldVec4A*)&direction);
                direction.unk04 = 0;
                ((BattleActor*)self)->turn_to(&direction, 0.5f);
                self->counter_step = 0;
            }

            break;
        case 1:
            BattleActionTiming* target6 = (BattleActionTiming*)((int)self->action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < (float)(u32)target6->end_frame))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                BattleGeneralAttack* target = self->attack.object;

                if (is_other_object(target, 0) != 0)
                {
                    target->is_fading = 1;
                    target->fade_rate = 0.33333334f;
                    self->attack.object = 0;
                }

                s32 i = 0;

                do
                {
                    s32 sound = self->sound_handles[i];

                    if (sound >= 0)
                    {
                        func_00110920(D_1B65F8, sound, 20);
                        self->sound_handles[i] = -1;
                    }

                    i++;
                } while (i < 2);

                self->action_step++;
            }
            else
            {
                func_004CCBE0(&self->rotation, &forward);
                forward.x *= 14.0f;
                forward.y *= 14.0f;
                forward.z *= 14.0f;
                forward.w *= 14.0f;
                self->velocity = forward2 = forward;
            }

            break;
        }
    }
    else
    {
        switch (self->action_step)
        {
        case 0:
            ((BattleActor*)self)->store_model_direction();
            self->overrides_knockback = 1;
            self->overrides_knockback_power = 1;
            self->overrides_knockback_resistance = 1;
            self->knockback_forward = 35.0f;
            self->knockback_up = 105.0f;
            self->knockback_power = (void*)0x20;
            self->knockback_resistance = 0;
            self->last_hit_actor = 0;
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = (BattleActionTiming*)((int)self->action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < (float)(u32)timing->end_frame))
            {
                self->knockback_forward = 50.0f;
                self->knockback_up = 30.0f;
                self->knockback_power = (void*)0x20;
                self->knockback_resistance = 0;
                self->action_step++;
            }

            break;
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 100.0f))
            {
                BattleActor* last_hit_actor = (BattleActor*)self->last_hit_actor;

                if (last_hit_actor != 0)
                {
                    self->target = last_hit_actor;
                }

                ((BattleActor*)self)->turn_to_actor(self->target, 0.15f);
                self->action_step++;
            }

            break;
        case 3:
            BattleActionTiming* timing2 = (BattleActionTiming*)((int)self->action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < (float)(u32)timing2->start_frame))
            {
                clear_vector((LibVector4*)&angles2);
                angles2.z = -90.0f;
                homing2.unk08 = 0;
                homing2.unk00 = 0x4032B8C2;
                homing2.unk04 = 0xBF490FDB;
                homing2.unk0c = 1.0f;
                func_004CE4C0(&rotation2, &homing2);
                self->attack.object = (BattleGeneralAttack*)(s32)((BattleEnemyActor*)self)->enemy_create_attack((Battle27BF90Object6*)D_3E22A0, 4,
                                                                                      (Battle27BF90Object7*)&angles2, (Battle27BF90Object8*)&rotation2,
                                                                                      (s32)self->model, (Battle27BF90Object9*)&self->attack.slot, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                s32 kind4;
                BattleGeneralAttack* target4 = self->attack.object;

                if (is_other_object(target4, 0) != 0)
                {
                    kind4 = (s32)self->control_joint4;
                    target4->unk458[0] = 1;
                    self->attack.object->sound_emitter->parent_transform = (LibTransform*)kind4;
                    self->sound_handles[0] = resident_sound_play_at(g_sound, 0x234, self->sound_emitter, 0, 0, 0x7F, 0x1000);
                }

                self->action_step++;
            }

            break;
        case 4:
            BattleActionTiming* timing3 = (BattleActionTiming*)((int)self->action_data[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < (float)(u32)timing3->end_frame))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->attack.pool, self->attack.slot, self->attack.serial) == 0)
                {
                    self->attack.slot = -1;
                    self->attack.serial = -1;
                    self->attack.pool = -1;
                    self->attack.object = 0;
                }

                BattleGeneralAttack* attack = self->attack.object;

                if (is_other_object(attack, 0) != 0)
                {
                    attack->is_fading = 1;
                    attack->fade_rate = 0.33333334f;
                    self->attack.object = 0;
                }

                s32 sound_handle = self->sound_handles[0];

                if (sound_handle >= 0)
                {
                    func_00110920(D_1B65F8, sound_handle, 20);
                    self->sound_handles[0] = -1;
                }

                self->action_step++;
            }

            break;
        }
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/** @brief Update the enemy and start its answer to a hit. */
void BattleCrystalStatueActor::update()
{
    if (counter_step == 1)
    {
        target = last_attacker;
        set_action(0);
        battle_actor_set_state((Battle2A0720Object4*)this, 5);
        begin_attack();

        if (brief_invincibility_timer < 40.0f)
        {
            brief_invincibility_timer = 40.0f;
            has_dodge_invincibility = 0;
        }

        counter_step = 2;
    }

    if (is_idle_variation != 0 && battle_part_is_finished((BattlePartSet*)part_set.parts))
    {
        set_motion(0, 0.0f, 1, 0);
    }

    update_enemy_actor((Battle27F800Object4*)this);
}

/**
 * @brief Start a motion. The idle motion is sometimes replaced with a variation.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void BattleCrystalStatueActor::set_crystal_statue_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 played_motion = motion;
    u8 has_replaced = 0;

    if (played_motion == 0 && is_idle_variation == 0)
    {
        if (battle_random_fraction() <= 0.3f)
        {
            played_motion = 0x12;
            is_looping = 0;
            has_replaced = 1;
        }
    }

    set_actor_motion(played_motion, blend_frames, is_looping, keeps_time);
    is_idle_variation = has_replaced;
}

/**
 * @brief Remember the last actor the enemy has hit.
 * @param victim Actor that was hit.
 */
void BattleCrystalStatueActor::record_damage_dealt(void* victim, s32, s32, s32, s32, u8)
{
    last_hit_actor = (u32)victim;
}

/**
 * @brief Remember the attacker and decide by chance to answer the hit.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param can_counter Nonzero if the enemy may answer the hit.
 */
void BattleCrystalStatueActor::record_damage_taken(void* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 can_counter)
{
    if (hp_damage > 0 || mp_damage > 0)
    {
        if (can_counter != 0 && (resident_next_random_word() & 0xFF) <= 0x4F)
        {
            last_attacker = (BattleActor*)attacker;
            counter_step = 1;
        }
    }

    record_enemy_damage((Battle28BEC0Object18*)this, (BattleActor*)attacker, unused, unused2, hp_damage, mp_damage, can_counter);
}

/**
 * @brief Fade out the attacks, stop the sounds and end the special knockback.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleCrystalStatueActor::on_state_change(u8 new_state, u8 previous_state)
{
    s32 old_state = previous_state;

    if (old_state == 0xD || old_state == 5)
    {
        overrides_knockback = 0;
        overrides_knockback_power = 0;
        overrides_knockback_resistance = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        BattleEffect* effect = skill_attacks[i].get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->is_fading = 1;
            effect->fade_rate = 0.035714287f;
            skill_attacks[i].object = 0;
        }
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.33333334f;
        this->attack.object = 0;
    }

    for (s32 j = 0; j < 2; j++)
    {
        s32 sound_handle = sound_handles[j];

        if (sound_handle >= 0)
        {
            resident_sound_stop(g_sound, sound_handle, 10);
            sound_handles[j] = -1;
        }
    }

    ((BattleEnemyActor*)((Obj27E060*)this))->reset_enemy_plan_on_state_change(new_state, previous_state);
    is_idle_variation = 0;
}

/** @brief Pick the variant from the character number and clear the attacks. */
void BattleCrystalStatueActor::on_model_created()
{
    switch (record->character_id)
    {
    case 60:
        variant = 0;
        break;
    case 0x17A:
        variant = 1;
        break;
    case 0x17B:
        variant = 2;
        break;
    case 380:
        variant = 3;
        break;
    case 0x17D:
        variant = 4;
        break;
    case 0x25C:
    case 0x261:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
