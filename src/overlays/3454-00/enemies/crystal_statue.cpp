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
    ResidentSoundEmitter* unk58;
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
                self->unk2f98[i].unk0c = (BattleGeneralAttack*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E22B0, 4,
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
                    loop_motion_section((BattleActor*)effect, (s32)6, (s32)1, (s32)1, (s32)0);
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

    battle_enemy_update_action((BattleEnemyActor*)self);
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
        store_model_direction(this);
        unk541_bits.touches_ground = 1;
        unk542_bits.ignores_invincibility = 1;
        unk542_bits.overrides_silent_hit = 1;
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
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle33B250Object6
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    void* unk58;
    u8 unk5c[0x34];
    u8 unk90[16];
    FieldVec4A unka0;
    u8 unkb0[0x140];
    u8 unk1f0[124];
    s32 unk26c;
    u8 unk270[0x2D1];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    union
    {
    u8 unk542;
    BattleFlagBits unk542_bits;
    };
    u8 unk543[0x1E];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x4F];
    s32 unk5c0;
    s32 unk5c4;
    u8 unk5c8[0x16C];
    float unk734;
    float unk738;
    u8 unk73c[0x44C];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[2279];
    s32 unk2f94;
    u8 unk2f98[0xC];
    s32 unk2fa4;
    u8 unk2fa8[0xC];
    s32 unk2fb4;
    u8 unk2fb8[0xC];
    s32 unk2fc4;
    s32 unk2fc8;
    s32 unk2fcc;
    s32 unk2fd0;
    Battle33B250Object3* unk2fd4;
    u8 unk2fd8[0x4];
    BattleActor* unk2fdc;
    s32 unk2fe0[2];
};

struct Battle33B250Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle33B250Object14
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle33B250Object3
{
    u8 unk00[0x58];
    Battle33B250Object18* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xAE];
    s8 unk458;
};

struct Battle33B250Object12
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle33B250Object5
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle33B250Object7
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle33B250Object9
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle33B250Object15
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle33B250Object18
{
    u8 unk00[0x208];
    s32 unk208;
};

struct Battle33B250Object10
{
    u8 unk00[0x4];
    u16 unk04;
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
    Battle33B250Object6* self = (Battle33B250Object6*)this;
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
        self->unk2fa4 = 0;
        self->unk2fb4 = 0;
        self->unk2fc4 = 0;
        self->unk570 = 100;
    }

    u8 action = self->unk561;

    if (action == 0)
    {
        switch (self->unk570)
        {
        case 0:
            Battle33B250Object2* target5 = (Battle33B250Object2*)(self->unkbf8[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)target5->unk02))
            {
                homing.unk00 = 0x3FC90FDB;
                clear_vector((LibVector4*)&angles);
                homing.unk0c = 1.0f;
                homing.unk04 = 0;
                homing.unk08 = 0;
                func_004CE4C0(&rotation, &homing);
                self->unk2fd4 = (Battle33B250Object3*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E22A0, 4,
                                                                                      (Battle27BF90Object7*)&angles, (Battle27BF90Object8*)&rotation,
                                                                                      self->unk50, (Battle27BF90Object9*)&self->unk2fc8, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fd0, self->unk2fc8, self->unk2fcc) == 0)
                {
                    self->unk2fc8 = -1;
                    self->unk2fcc = -1;
                    self->unk2fd0 = -1;
                    self->unk2fd4 = 0;
                }

                s32 kind3;
                Battle33B250Object3* target3 = self->unk2fd4;

                if (is_other_object(target3, 0) != 0)
                {
                    kind3 = self->unk26c;
                    target3->unk458 = 1;
                    self->unk2fd4->unk58->unk208 = kind3;
                    self->unk2fe0[0] = resident_sound_play_at(g_sound, 0x234, (ResidentSoundEmitter*)self->unk58, 0, 0, 120, 0x1000);
                    self->unk2fe0[1] = resident_sound_play_at(g_sound, 0x23, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x23, 0x1000);
                }

                self->unk570++;
            }

            if (self->unk2f94 == 2)
            {
                get_direction_between_nodes(self, (Battle27C5C0Object*)self->unk58, (Battle27C5C0Object2*)self->unkb88->sound_emitter, (FieldVec4A*)&direction);
                direction.unk04 = 0;
                battle_actor_turn_to((BattleActor*)self, &direction, 0.5f);
                self->unk2f94 = 0;
            }

            break;
        case 1:
            Battle33B250Object5* target6 = (Battle33B250Object5*)(self->unkbf8[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)target6->unk04))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fd0, self->unk2fc8, self->unk2fcc) == 0)
                {
                    self->unk2fc8 = -1;
                    self->unk2fcc = -1;
                    self->unk2fd0 = -1;
                    self->unk2fd4 = 0;
                }

                Battle33B250Object3* target = self->unk2fd4;

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3a9 = 1;
                    target->unk360 = 0x3EAAAAAB;
                    self->unk2fd4 = 0;
                }

                s32 i = 0;

                do
                {
                    s32 sound = self->unk2fe0[i];

                    if (sound >= 0)
                    {
                        func_00110920(D_1B65F8, sound, 20);
                        self->unk2fe0[i] = -1;
                    }

                    i++;
                } while (i < 2);

                self->unk570++;
            }
            else
            {
                func_004CCBE0(self->unk90, &forward);
                forward.x *= 14.0f;
                forward.y *= 14.0f;
                forward.z *= 14.0f;
                forward.w *= 14.0f;
                self->unka0 = forward2 = forward;
            }

            break;
        }
    }
    else
    {
        switch (self->unk570)
        {
        case 0:
            store_model_direction((BattleActor*)self);
            self->unk541_bits.touches_ground = 1;
            self->unk542_bits.ignores_invincibility = 1;
            self->unk542_bits.overrides_silent_hit = 1;
            self->unk734 = 35.0f;
            self->unk738 = 105.0f;
            self->unk5c0 = 0x20;
            self->unk5c4 = 0;
            self->unk2fdc = 0;
            self->unk570++;
            break;
        case 1:
            Battle33B250Object7* timing = (Battle33B250Object7*)(self->unkbf8[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk04))
            {
                self->unk734 = 50.0f;
                self->unk738 = 30.0f;
                self->unk5c0 = 0x20;
                self->unk5c4 = 0;
                self->unk570++;
            }

            break;
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 100.0f))
            {
                BattleActor* last_hit_actor = self->unk2fdc;

                if (last_hit_actor != 0)
                {
                    self->unkb88 = last_hit_actor;
                }

                battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.15f);
                self->unk570++;
            }

            break;
        case 3:
            Battle33B250Object9* timing2 = (Battle33B250Object9*)(self->unkbf8[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing2->unk02))
            {
                clear_vector((LibVector4*)&angles2);
                angles2.z = -90.0f;
                homing2.unk08 = 0;
                homing2.unk00 = 0x4032B8C2;
                homing2.unk04 = 0xBF490FDB;
                homing2.unk0c = 1.0f;
                func_004CE4C0(&rotation2, &homing2);
                self->unk2fd4 = (Battle33B250Object3*)(s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E22A0, 4,
                                                                                      (Battle27BF90Object7*)&angles2, (Battle27BF90Object8*)&rotation2,
                                                                                      self->unk50, (Battle27BF90Object9*)&self->unk2fc8, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fd0, self->unk2fc8, self->unk2fcc) == 0)
                {
                    self->unk2fc8 = -1;
                    self->unk2fcc = -1;
                    self->unk2fd0 = -1;
                    self->unk2fd4 = 0;
                }

                s32 kind4;
                Battle33B250Object3* target4 = self->unk2fd4;

                if (is_other_object(target4, 0) != 0)
                {
                    kind4 = self->unk26c;
                    target4->unk458 = 1;
                    self->unk2fd4->unk58->unk208 = kind4;
                    self->unk2fe0[0] = resident_sound_play_at(g_sound, 0x234, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0x1000);
                }

                self->unk570++;
            }

            break;
        case 4:
            Battle33B250Object10* timing3 = (Battle33B250Object10*)(self->unkbf8[action] + 40);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing3->unk04))
            {
                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fd0, self->unk2fc8, self->unk2fcc) == 0)
                {
                    self->unk2fc8 = -1;
                    self->unk2fcc = -1;
                    self->unk2fd0 = -1;
                    self->unk2fd4 = 0;
                }

                Battle33B250Object3* attack = self->unk2fd4;

                if (is_other_object(attack, 0) != 0)
                {
                    attack->unk3a9 = 1;
                    attack->unk360 = 0x3EAAAAAB;
                    self->unk2fd4 = 0;
                }

                s32 sound_handle = self->unk2fe0[0];

                if (sound_handle >= 0)
                {
                    func_00110920(D_1B65F8, sound_handle, 20);
                    self->unk2fe0[0] = -1;
                }

                self->unk570++;
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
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
            unk546_bits.overrides_silent_hit = 0;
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
 * @param self Enemy.
 * @param motion Motion number.
 * @param blend_frames Frames to blend from the last motion.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to keep the time of the last motion.
 */
void set_crystal_statue_motion(BattleCrystalStatueActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time)
{
    s32 played_motion = motion;
    u8 has_replaced = 0;

    if (played_motion == 0 && self->is_idle_variation == 0)
    {
        if (battle_random_fraction() <= 0.3f)
        {
            played_motion = 0x12;
            is_looping = 0;
            has_replaced = 1;
        }
    }

    set_actor_motion(self, played_motion, blend_frames, is_looping, keeps_time);
    self->is_idle_variation = has_replaced;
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

    record_enemy_damage((Battle28BEC0Object18*)this, (Battle28BEC0Object19*)attacker, unused, unused2, hp_damage, mp_damage, can_counter);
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
        unk541_bits.touches_ground = 0;
        unk542_bits.ignores_invincibility = 0;
        unk542_bits.overrides_silent_hit = 0;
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

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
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
