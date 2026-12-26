#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/effects/common_battle_skill_effect.h"

class BattleEnemyActor;

struct Battle2705C0Object6;
class Battle27CAD0Object2;
struct Battle27CAD0Object4;
struct Battle3BF890Object3;

/**
 * @brief Try to add an item of an enemy to the items the party gets after the battle.
 *
 * A battle gives up to six items and an enemy up to two.
 *
 * @param self Enemy.
 * @param retry_count How often to try again.
 * @param shows_effect Nonzero to show the item falling from the enemy.
 * @param uses_chance Nonzero to roll the chance of the item.
 * @return 1 if an item was added.
 */
s32 drop_enemy_item(BattleEnemyActor* self, s32 retry_count, s32 shows_effect, s32 uses_chance)
{
    if (g_battle->status->phase != 4)
    {
        return 0;
    }

    s32 count = g_battle->dropped_item_count;

    if (count >= 6)
    {
        return 0;
    }

    if (self->dropped_item_count >= 2)
    {
        return 0;
    }

    s32 limit;

    if (uses_chance != 0)
    {
        if (is_status_immune((const BattleObjectB84*)self) && (s32)(resident_next_random_word() & 0xFFFF) > 0xBB8)
        {
            return 0;
        }

        limit = 2;
    }
    else
    {
        limit = 1;
    }

    for (s32 j = 0; j < retry_count + 1; j++)
    {
        for (s32 i = 0; i < limit; i++)
        {
            if (self->get_drop_item(i) != 0 && self->get_drop_chance(i) != 0)
            {
                if (uses_chance != 0)
                {
                    s32 chance = self->get_drop_chance(i);

                    if (resident_random_below(0xFF) >= chance)
                    {
                        continue;
                    }
                }

                g_battle->dropped_items[count] = self->get_drop_item(i);
                g_battle->dropped_item_count = count + 1;
                self->dropped_item_count++;

                if (shows_effect != 0)
                {
                    BattleDroppedItemEffect* effect = new (1437, D_3E17F0) BattleDroppedItemEffect;

                    if (effect != 0 && start_dropped_item_effect((Battle3BF890Object3*)effect, self) == 0)
                    {
                        delete effect;
                    }
                }

                return 1;
            }
        }
    }

    return 0;
}

/**
 * @brief Derive the ability mastery of an enemy from its level.
 * @param self Enemy.
 * @return Mastery from 1 to 10.
 */
s32 get_enemy_ability_mastery(BattleActor* self)
{
    s32 level = lib_character_level(self->record);
    s32 mastery;

    if (level < 60)
    {
        mastery = level / 9 + 1;
    }
    else
    {
        mastery = level / 22 + 3;
    }

    if (mastery > 10)
    {
        mastery = 10;
    }

    return mastery;
}

class Battle27CAD0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x1EC];
    Battle27CAD0Object4* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x32C];
    u8 is_looking_at_target : 1;
    u8 unk540_1 : 1;
    u8 can_appear : 1;
    u8 has_appeared : 1;
    u8 are_effects_released : 1;
    u8 has_left_battle : 1;
    u8 resists_status_effects : 1;
    u8 has_skills : 1;
    u8 unk541[0x4];
    u8 slows_in_air;

    u8 is_ready;

    u8 touches_ground;

    u8 ignores_gravity;

    u8 skips_state_update;

    u8 has_vanished;

    u8 unk545_2;

    u8 aligns_to_model;

    u8 is_landing;

    u8 fades_when_blocking_view;

    u8 snaps_to_standing;

    u8 was_restarted;
    u8 unk546[0x28];
    u8 unk570;
    u8 unk571;
    u8 unk572[0xE9];
    s32 unk65c;
    u8 unk660[0x18];
    float unk678;
    float unk67c;
    float unk680;
    u8 unk684[0x89B];
    s8 unkf17;
    u8 unkf18[0x4];
    Battle27CAD0Object2* unkf1c;
};

class Battle27CAD0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    Battle27CAD0Object5* unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x4];
    s32 unk2c;
    u8 unk30[0xC];
    u8 unk3c;
    u8 unk3d[0x23];
    u8 unk60[48];
    u8 unk90[16];
};

struct Battle27CAD0Object4
{
    u8 unk00[0x90];
    float unk90;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/** Object with vtable D_15AC00 in main data; the battle state points at the one in use. */
class BattleBossDyingProcess : public LibListObject
{
public:
    BattleBossDyingProcess(void* owner)
    {
        g_battle->dying_boss = owner;
        boss = owner;
        effect = 0;
        effect_file = 0;
        voice_file = 0;
        step = 0;
        voice_handle = -1;
        is_finished = 0;
        member_count = 0;
    }

    virtual ~BattleBossDyingProcess();

    virtual void update();

    void* boss;
    s32 effect;
    s32 effect_file;
    s32 voice_file;
    s32 step;
    u8 unk28[0x4];
    s32 voice_handle;
    u8 unk30[0xC];
    s8 is_finished;
    u8 unk3d[0x23];
    FieldVec4B dodge_velocities[3];
    u8 unk90[0x10];
    s32 member_count;
    u8 unka4[0xC];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the length of the frame.
 * @param battle Battle.
 * @return Frame time.
 */
static inline float frame_step(const BattleState* const& battle)
{
    return battle->frame_step;
}

/**
 * @brief Update the defeat of a boss: start its dying process, then let the hidden model shake.
 *
 * With three bosses dying at once it falls back to the usual defeat.
 *
 * @param self Boss.
 */
void update_boss_defeat(Battle27CAD0Object5* self)
{
    switch (self->unk570)
    {
    case 0:
    {
        if (g_battle->dying_boss_count >= 3)
        {
            g_battle->dying_boss_count--;
            g_battle->pending_boss_file_count--;
            self->unkf17 = 1;
            return;
        }

        BattleBossDyingProcess* process = new (1316, D_3E17F0) BattleBossDyingProcess(self);

        if (process != 0)
        {
            g_update_list->append_node(process, -1);
            self->unkf1c = (Battle27CAD0Object2*)process;
            self->unk570++;
            return;
        }

        g_battle->dying_boss_count--;
        g_battle->pending_boss_file_count--;
        self->resists_status_effects = 0;
        play_defeat_voice((BattleEnemyActor*)self, 0);
        break;
    }
    case 1:
    {
        if (self->unkf1c->unk3c != 0)
        {
            if (self->unkf1c != 0)
            {
                func_004D7EB0(self->unkf1c);
                self->unkf1c->func_slot10();
                self->unkf1c = 0;
            }

            g_battle->dying_boss_count--;
            battle_effect_body_set_visible((BattleEffectBody*)self, 0);
            self->has_vanished = 1;
            self->skips_state_update = 1;
            self->unk570++;
        }

        if (self->unk571 == 0)
        {
            self->func_slot20(7, 0.0f, 0, 0);
            Battle27CAD0Object4* model = self->unk1f0[self->unk213];

            if (model != 0)
            {
                model->unk90 = 0.0f;
            }

            self->unk65c = 0;
            self->unk571++;
            return;
        }

        float angle = self->unk678;
        float shake_width = self->unk67c;
        float height = self->unk680;

        if (shake_width < 1.0f)
        {
            shake_width += 0.075f * (float)g_battle->frame_step;
        }

        height += 0.5f * frame_step(g_battle);

        if (!(height <= 12.0f))
        {
            height = 12.0f;
        }

        angle += (float)g_battle->frame_step * (0.9f + battle_random_below(0.3f));
        float offset = height + shake_width * (0.9f * func_004E70B0(angle));
        Battle27CAD0Object4* model = self->unk1f0[self->unk213];

        if (model != 0)
        {
            model->unk90 = offset;
        }

        self->unk678 = angle;
        self->unk67c = shake_width;
        self->unk680 = height;
        break;
    }
    }
}
#pragma pop

void set_model_render_mode(BattleModelObject* self, u8 value);

void set_model_color_factor(Battle2705C0Object6* self, const FieldVec4A* color, s32 index);

/**
 * @brief Update the defeat of an enemy: play its motion, then fade and flatten the model until it is gone.
 * @param self Enemy.
 */
void update_plain_defeat(BattleEnemyActor* self)
{
    FieldVec4A start_color;
    FieldVec4A color;
    FieldVec4A scale_vector;
    FieldVec4A end_color;

    switch (self->action_step)
    {
    case 0:
        self->set_motion(9, 0.0f, 0, 0);
        BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

        if (motion != 0)
        {
            motion->holds_at_section_end = 1;
        }

        set_model_render_mode((BattleModelObject*)self, 2);
        start_color.x = 1.0f;
        start_color.y = 1.0f;
        start_color.z = 1.0f;
        start_color.w = 1.0f;
        self->model_scale = start_color;
        start_color.x = 0.7f;
        start_color.y = 0.1f;
        start_color.z = 0.25f;
        set_model_color_factor((Battle2705C0Object6*)self, (const FieldVec4A*)&start_color, 1);
        play_defeat_voice(self, 0);
        resident_sound_play_at(g_sound, 0x187, self->sound_emitter, 0, 0, 0x60, 0);
        self->action_step++;
        break;
    case 1:
        color = self->color_factor;
        scale_vector = self->model_scale;
        float ticks = g_battle->frame_ticks;
        color.w -= 0.01f * ticks;
        float growth = 0.0024f * ticks;
        scale_vector.x += growth;
        scale_vector.y -= 0.001f * ticks;
        scale_vector.z += growth;

        if (!(color.w <= 0.0f))
        {
            set_model_color_factor((Battle2705C0Object6*)self, (const FieldVec4A*)&color, 1);
            self->model_scale = scale_vector;
            return;
        }

        end_color.x = 1.0f;
        end_color.y = 1.0f;
        end_color.z = 1.0f;
        end_color.w = 1.0f;
        set_model_color_factor((Battle2705C0Object6*)self, (const FieldVec4A*)&end_color, 1);
        self->model_scale = end_color;
        battle_effect_body_set_visible(self, 0);
        self->has_vanished = 1;
        self->skips_state_update = 1;
        self->action_step++;
        break;
    }
}

/**
 * @brief Return the state of a tactical skill. Enemies only have skill 5, the aura.
 * @param self Enemy.
 * @param number Number of the skill, starting at 1.
 * @return Kind of the aura for skill 5, 0 for the others.
 */
u8 get_enemy_tactical_skill_state(BattleEnemyActor* self, s32 number)
{
    u8 skill_state = 0;

    if (number == 5)
    {
        skill_state = self->aura_kind;
    }

    return skill_state;
}

/** @brief Test the hits of skill 8 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_8()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of skill 7 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_7()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of skill 6 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_6()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of skill 5 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_5()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of skill 4 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_4()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of skill 3 until its motion ends, then start the next state. */
void BattleEnemyActor::update_skill_3()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Update the hit windows of an enemy's skill until its motion ends. */
void BattleEnemyActor::update_skill_2()
{
    u8 state;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        state = 1;
    }
    else
    {
        state = motion->is_finished;
    }

    if ((state & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Update the hit windows of an enemy's skill until its motion ends. */
void BattleEnemyActor::update_skill_1()
{
    u8 state;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        state = 1;
    }
    else
    {
        state = motion->is_finished;
    }

    if ((state & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Call the handler of the skill an enemy uses. */
void BattleEnemyActor::update_skill()
{
    switch (action)
    {
    case 0x12:
        update_skill_1();
        return;
    case 0x13:
        update_skill_2();
        return;
    case 20:
        update_skill_3();
        return;
    case 0x15:
        update_skill_4();
        return;
    case 0x16:
        update_skill_5();
        return;
    case 0x17:
        update_skill_6();
        return;
    case 0x18:
        update_skill_7();
        return;
    case 0x19:
        update_skill_8();
    default:
        return;
    }
}

/** @brief Test the hits of special attack 3 until its motion ends, then start the next state. */
void BattleEnemyActor::update_special_attack_3()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Test the hits of special attack 2 until its motion ends, then start the next state. */
void BattleEnemyActor::update_special_attack_2()
{
    u8 is_finished;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Update the hit windows of an enemy's skill until its motion ends. */
void BattleEnemyActor::update_special_attack_1()
{
    u8 state;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        state = 1;
    }
    else
    {
        state = motion->is_finished;
    }

    if ((state & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

/** @brief Call the handler of the special attack an enemy uses. */
void BattleEnemyActor::update_special_attack()
{
    switch (action)
    {
    case 0xF:
        update_special_attack_1();
        break;
    case 0x10:
        update_special_attack_2();
        break;
    case 0x11:
        update_special_attack_3();
        break;
    }
}

/** @brief Update the defeat of an enemy, with a process of its own for a boss. */
void BattleEnemyActor::update_defeated()
{
    if (is_status_immune((const BattleObjectB84*)this) && uses_plain_defeat == 0)
    {
        update_boss_defeat((Battle27CAD0Object5*)this);
        return;
    }

    update_plain_defeat(this);
}

/** @brief Update an enemy that was pushed, and let it stand again once that is over. */
void BattleEnemyActor::update_pushed()
{
    if (update_hit_reaction(this))
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

/** @brief Update a hit reaction or a launch and go back to standing once it is over. */
void BattleEnemyActor::update_hurt()
{
    u8 is_over;

    if (knockback_kind == 1)
    {
        is_over = update_launch();
    }
    else
    {
        is_over = update_hit_reaction(this);
    }

    if (is_over & 0xFF)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

/**
 * @brief Update the state in which an enemy cannot act.
 * @param actor Enemy.
 * @return Whether the state is over.
 */
s32 update_enemy_disabled(void* actor)
{
    return update_disabled_actor((Battle2AB490Object3*)actor);
}

/**
 * @brief Test the hits of the current action until its motion ends, then start the next state.
 * @param self Enemy.
 * @return 1 while the motion runs, 0 once it has ended.
 */
s32 battle_enemy_update_action(BattleEnemyActor* self)
{
    u8 is_finished;
    BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        self->start_next_state();
        return 0;
    }

    test_attack_hits((Battle2916B0Object4*)self);
    return 1;
}

/** @brief Update the hit windows of an enemy's attack until its motion ends. */
void BattleEnemyActor::update_attack()
{
    u8 state;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        state = 1;
    }
    else
    {
        state = motion->is_finished;
    }

    if ((state & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}
