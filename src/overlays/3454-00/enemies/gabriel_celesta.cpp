#include "overlays/3454-00/enemies/gabriel_celesta.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Remember an actor that Lightning Feather hit. About 5 percent of the hits count and lead to True Judgment.
 * @param hit_actor Actor that was hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 */
void BattleGabrielCelestaActor::record_damage_dealt(void* hit_actor, s32 attack_kind, s32 attack_index, s32, s32, u8)
{
    if (attack_kind == 1 && attack_index == 0x13)
    {
        if ((battle_random() & 0xFF) <= 0xD)
        {
            has_caught_actor = 1;
            caught_actor = (Battle319840Object13*)hit_actor;
        }
    }
}

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
class LibTransform;

class BattleEnemyActor;
struct BattlePartSet;

struct Battle2603B0Object;
class Battle319840Object6;
struct Battle319840Object8;

extern u8 D_3DDAD0[];
extern s8 D_3DDADC[];
extern s8 D_3DDADE[];
extern u8 D_3E2FA0[];
extern u8 D_3E2FB0[];
extern u8 D_3E2FC0[];
extern u8 D_3E2FD0[];
extern float D_3E2FE0[];
extern u8 D_3E3000[];
extern u8 D_3E3010[];
extern u8 D_3E3020[];

struct Battle319840Object8
{
    u8 unk00[0x20];
    BattleActionTiming unk20[3];
    u8 unk38[0x1A];
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u8 unk58[0xC];
    u16 unk64;
};

struct Battle319840Object13
{
    u8 unk00[0x28C];
    Battle319840Object6* unk28c;
};

class Battle319840Object6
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
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Run Lightning Feather. When a hit counted, go on with True Judgment: vanish in a white fade, appear in front
 *        of the caught actor and strike.
 */
void BattleGabrielCelestaActor::update_skill_2()
{
    BattleScreenFadeSettings fade_settings;
    FieldVec4A color;
    FieldVec4A destination;
    FieldVec4A direction;
    FieldVec4A color2;

    if (g_battle->status->phase >= 5)
    {
        this->skill_effect.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        this->skill_effect.object = (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E3010, (FieldVec4A*)(void*)get_position(),
                                                                             (FieldVec4A*)(void*)get_rotation(), (s32)model,
                                                                             (Battle27BD10Object6*)&this->skill_effect.slot, (float)0.0f);
        this->attack.object = (BattleGeneralAttack*)(s32)((BattleEnemyActor*)((void*)this))->enemy_create_attack((Battle27BF90Object6*)((void*)D_3E3000), (s32)4, (Battle27BF90Object7*)((void*)&this->target->position),
            (Battle27BF90Object8*)((void*)0), (s32)0, (Battle27BF90Object9*)((void*)&this->attack.slot), (float)60.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            ((BattleGeneralAttack*)((void*)attack))->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)((void*)&effect_records), (s32)0x2E), (s32)0);
            has_caught_actor = 0;
        }

        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)this->action_data[this->action] + 0x20);

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->end_frame))
        {
            start_next_state();
            action_step = 100;
            action_counter2 = 1;
        }
        else if (has_caught_actor != 0)
        {
            if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->end_frame - 90.0f))
            {
                action_step++;
                action_counter2 = 1;
            }
        }

        break;
    case 2:
        BattleState* battle = g_battle;
        s32 kind = ((Battle319840Object8*)this->action_data[20])->unk64;
        show_technique_name((Battle2603B0Object*)battle->app->technique_name, this, kind, 1);
        set_model_render_mode((s32)2);

        BattleEffect* skill_effect = this->skill_effect.get();

        if (is_other_object(skill_effect, 0) != 0)
        {
            skill_effect->is_fading = 1;
            skill_effect->fade_rate = 0.035714287f;
            this->skill_effect.object = 0;
        }

        BattleScreenFade* white_fade = new (0) BattleScreenFade();

        BattleScreenFade* white_fade2 = white_fade;

        if (white_fade2 != 0)
        {
            fade_settings.blend_mode = 2;
            fade_settings.start_delay = 10.0f;
            fade_settings.fade_in_time = 10.0f;
            fade_settings.start_color = 0xE0F0F0;
            fade_settings.fade_out_time = 10.0f;
            fade_settings.hold_time = 10.0f;
            fade_settings.end_color = 0x60E0F0F0;
            bool is_added = 0;
            fade_settings.end_delay = 0;
            fade_settings.skips_fade_in = 0;

            if (white_fade->start(&fade_settings, (s32)0xFFEE6B, (s32)3) != 0)
            {
                g_battle->app->effects->set_inserts_first(1);
                s32 slot = g_battle->app->effects->add(white_fade2, (s32)0, (s32)2);

                if (slot >= 0)
                {
                    screen_fade_slot = slot;
                    screen_fade_pool = 2;
                    is_added = 1;
                }

                g_battle->app->effects->inserts_first = 0;
            }

            if (!is_added)
            {
                delete white_fade2;

                white_fade2 = 0;
                FlushCache(0);
            }
        }

        screen_fade = (BattleScreenFade*)white_fade2;
        action_step++;
        action_timer = 0.0f;
        break;
    case 3:
        action_timer += g_frame_ticks;
        color = this->scale;
        float timer = action_timer;

        if (!(timer < 20.0f))
        {
            Battle319840Object6* body_node = (caught_actor)->unk28c;

            if (body_node->unk61 == 0)
            {
                body_node->func_slot60();
            }

            destination.x = body_node->unk9c;
            destination.y = body_node->unkac;
            destination.z = body_node->unkbc;
            clear_vector((LibVector4*)&direction);
            destination.w = 1.0f;
            direction.x = -1.0f;
            vu0_dot_matrix_rows(body_node->unk90, &direction, &direction);
            ((BattleActor*)((void*)this))->turn_to(&direction, (float)0.0f);
            float radius = 400.0f + (this->radius + this->target->radius);
            vu0_begin_move_along_xyz(&direction, &destination, radius);
            vu0_store_scaled_vf1(&direction, &this->destination);
            BattleActor* target_actor = this->target;
            this->target = 0;

            if (((BattleActor*)((void*)this))->find_reachable_place(&destination, (s32)1) != 0)
            {
                position = destination;
                this->target = target_actor;
            }
            else
            {
                this->target = target_actor;
                max_reach = 20.0f;

                if (((BattleActor*)((void*)this))->find_reachable_place(&destination, (s32)1) != 0)
                {
                    float x = destination.x;
                    direction.x = x - position.x;
                    direction.y = destination.y - position.y;
                    direction.z = destination.z - position.z;
                    direction.w = destination.w;
                    direction.y = 0.0f;
                    lib_normalize_vector3((float*)&direction);
                    ((BattleActor*)((void*)this))->turn_to(&direction, (float)0.0f);
                    position = destination;
                }
            }

            color.w = 0.0f;
            action_step++;
            action_timer = 0.0f;
        }
        else
        {
            float fade = 0.05f * timer;
            color.w = 1.0f - fade;
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        break;
    case 4:
        action_timer += g_frame_ticks;
        color2 = this->scale;
        float timer2 = action_timer;

        if (!(timer2 < 20.0f))
        {
            set_model_render_mode((s32)0);
            BattleState* battle = g_battle;
            color2.w = 1.0f;

            BattleGeneralAttack* attack2 = this->attack.get();

            if (is_other_object(attack2, 0) != 0)
            {
                attack2->is_fading = 1;
                attack2->fade_rate = 0.035714287f;
            }

            set_motion(0xC4, 0.0f, 0, 0);
            u8 action = this->action;
            this->action = 20;
            this->attack.object = (BattleGeneralAttack*)(s32)((BattleEnemyActor*)((void*)this))->enemy_create_attack((Battle27BF90Object6*)((void*)D_3E3020), (s32)4, (Battle27BF90Object7*)((void*)get_position()),
                (Battle27BF90Object8*)((void*)get_rotation()), (s32)0, (Battle27BF90Object9*)((void*)&this->attack.slot), (float)36.0f);
            this->action = action;

            BattleGeneralAttack* attack3 = this->attack.get();

            if (is_other_object(attack3, 0) != 0)
            {
                Battle319840Object8* action_data = (Battle319840Object8*)this->action_data[20];
                attack3->set_windows_enabled((s32)0);
                attack3->window_count = 0;
                const BattleActionTiming* timing2 = &action_data->unk20[0];
                BattleGeneralAttack* attack4 = this->attack.object;
                attack4->add_window((s32)4, (float)(u32)timing2->start_frame, (float)(u32)timing2->end_frame);
                this->attack.object->set_window_sound((s32)0, (u32)action_data->unk52);
                const BattleActionTiming* timing3 = &action_data->unk20[1];
                BattleGeneralAttack* attack5 = this->attack.object;
                attack5->add_window((s32)4, (float)(u32)timing3->start_frame, (float)(u32)timing3->end_frame);
                this->attack.object->set_window_sound((s32)1, (u32)action_data->unk54);
                const BattleActionTiming* timing4 = &action_data->unk20[2];
                BattleGeneralAttack* attack6 = this->attack.object;
                attack6->add_window((s32)8, (float)(u32)timing4->start_frame, (float)(u32)timing4->end_frame);
                this->attack.object->set_window_sound((s32)2, (u32)action_data->unk56);
                BattleGeneralAttack* attack7 = this->attack.object;
                attack7->set_attack(1, 20);
                BattleGeneralAttack* effect = this->attack.object;
                ((BattleGeneralAttack*)((void*)effect))->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)((void*)&effect_records), (s32)0x2F), (s32)0);
            }

            action_step++;
        }
        else
        {
            float fade2 = 0.05f * timer2;
            color2.w = 1.0f - (1.0f - fade2);
        }

        battle_effect_body_set_color((Battle270810Object6*)this, &color2);
        break;
    case 5:
        if ((battle_part_is_finished(&part_set) & 0xFF) == 1)
        {
            start_next_state();
            action_step++;
        }

        break;
    }

    if (action_step != 100)
    {
        if (action_counter2 == 0 && (battle_part_is_finished(&part_set) & 0xFF) == 1)
        {
            set_motion(0, 0.0f, 1, 0);
            action_counter2++;
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}

/**
 * @brief Create an attack at a position given by its three coordinates.
 * @param self Enemy that acts.
 * @param name File entries of the attack.
 * @param kind Kind of the attack.
 * @param x X of the position.
 * @param y Y of the position.
 * @param z Z of the position.
 * @param model Model the attack is tied to.
 * @param slot Receives the handle of the attack.
 * @param time Time the attack lasts.
 * @return The attack.
 */
static inline s32 create_effect(BattleGabrielCelestaActor* self, const void* name, s32 kind, float x, float y, float z, s32 model, s32* slot, float time)
{
    FieldVec4A position(x, y, z, 1.0f);
    return (s32)self->enemy_create_attack((Battle27BF90Object6*)name, kind, (Battle27BF90Object7*)&position, 0, model,
                                           (Battle27BF90Object9*)slot, time);
}

/** @brief Run Dragons: hold the motion while the dragons fly and play their sounds. He cannot be hit meanwhile. */
void BattleGabrielCelestaActor::update_skill_1()
{
    BattleGabrielCelestaActor* self = this;

    if (g_battle->status->phase >= 5)
    {
        BattleSequencer* skill_sequencer = self->skill_sequencer;

        if (skill_sequencer != 0 && skill_sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(skill_sequencer, 0);
            self->skill_sequencer = 0;
        }

        self->attack.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        self->skill_sequencer = self->start_actor_sequencer((void*)battle_get_indexed_entry(&self->effect_records, 0x2C));
        self->action_step++;
        self->action_counter2 = 0;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 155.0f))
        {
            self->attack.object = (BattleGeneralAttack*)create_effect(self, D_3E2FD0, 4, -34.265f, -25.0f, 1155.0f, (s32)self->model, &self->attack.slot, 30.0f);

            BattleGeneralAttack* attack = self->attack.get();

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionData* action_data = self->action_data[self->action];
                BattleActionTiming* timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                attack->add_window(8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
                self->attack.object->set_window_sound(1, action_data->unk54);
                self->loop_motion_section(0x3E7, 3, 3, 0);
                BattleGeneralAttack* effect = self->attack.object;
                ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(&self->effect_records, 0x2D), 0);

                for (s32 index = 0; index < 3; index++)
                {
                    D_3DDADE[0] = index + 0x30;
                    D_3DDADC[0] = 0x41;
                    self->first_sound_nodes[index] = (s32)lib_find_named_entry(self->attack.object->model, (const char*)D_3DDAD0);
                    D_3DDADC[0] = 0x42;
                    self->second_sound_nodes[index] = (s32)lib_find_named_entry(self->attack.object->model, (const char*)D_3DDAD0);
                }

                self->action_step++;
            }
            else
            {
                self->action_step = 100;
            }
        }

        break;
    case 2:
        BattleGeneralAttack* attack2 = self->attack.get();

        if (is_other_object(attack2, 0) != 0)
        {
            if ((battle_part_is_finished((BattlePartSet*)attack2->part_set.parts) & 0xFF) == 1)
            {
                self->loop_motion_section(0, 3, 3, 0);
                self->action_step++;
            }
            else if (!(battle_get_part_frame((BattlePartSet*)self->attack.object->part_set.parts) < D_3E2FE0[self->action_counter2]))
            {
                resident_sound_play_at(g_sound, 0x1EB, (LibTransform*)self->first_sound_nodes[0], 0, 0, 40, 0);
                resident_sound_play_at(g_sound, 0x1EB, (LibTransform*)self->first_sound_nodes[1], 0, 0, 40, 0);
                resident_sound_play_at(g_sound, 0x1EB, (LibTransform*)self->first_sound_nodes[2], 0, 0, 40, 0);
                self->action_counter2++;
            }
        }
        else
        {
            self->loop_motion_section(0, 3, 3, 0);
            self->action_step++;
        }

        break;
    }

    if (self->action_step == 2 && self->invincibility_timer < 10.0f)
    {
        self->invincibility_timer = 10.0f;
    }

    self->enemy_update_action();
}

/** @brief Run the special attack: create the attack with its hit window and its sequence. */
void BattleGabrielCelestaActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction();
        this->attack.object =
            (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E2FC0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 65535.0f);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = &action_data->timings[1];
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            attack->add_window(8, start_time, end_time);
            this->attack.object->set_window_sound(1, action_data->unk54);
            void* attack2 = this->attack.object;
            ((BattleGeneralAttack*)attack2)->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, 0x2B), 0);
        }

        action_step++;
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

/** @brief Run the current attack: create it with the files of the light or the heavy attack. */
void BattleGabrielCelestaActor::update_attack()
{
    void* settings;
    float duration;

    if (g_battle->status->phase >= 5)
    {
        this->attack.object = 0;
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        s32 id;

        if (action == 0)
        {
            duration = 65535.0f;
            settings = D_3E2FA0;
            id = 0x29;
        }
        else
        {
            id = 0x29;
            duration = 25.0f;
            settings = D_3E2FB0;
        }

        this->attack.object =
            (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)settings, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, duration);

        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            if (action == 6)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E3A50);
                BattleActionData* action_data = this->action_data[action];
                BattleActionTiming* range = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                this->attack.object->add_window(4, (float)(u32)range->start_frame, (float)(u32)range->end_frame);
                this->attack.object->set_window_sound(1, action_data->unk54);
            }

            BattleGeneralAttack* attack2 = this->attack.object;
            attack2->start_effect_sequencer((void*)battle_get_indexed_entry(&effect_records, id), 0);
        }

        action_step++;
        break;
    }

    enemy_update_action();
}

/** @brief Update him once per frame and remove the white fade when it is over. */
void BattleGabrielCelestaActor::update()
{
    if (is_ready)
    {
        BattleState* battle = g_battle;
        BattleScreenFade* screen_fade = this->screen_fade;

        if (screen_fade != 0 && screen_fade->is_finished != 0)
        {
            battle->app->effects->remove(screen_fade_pool, screen_fade_slot);
            this->screen_fade = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Make him visible again after a skill and end the attack, the effect and the sequence when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleGabrielCelestaActor::on_state_change(u8 new_state, u8 previous_state)
{
    FieldVec4A color;

    if (previous_state == 0xC)
    {
        set_model_render_mode(0);
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
    }

    BattleGeneralAttack* attack = this->attack.get();

    if (is_other_object(attack, 0) != 0)
    {
        attack->is_fading = 1;
        attack->fade_rate = 0.035714287f;
        this->attack.object = 0;
    }

    BattleEffect* skill_effect = this->skill_effect.get();

    if (is_other_object(skill_effect, 0) != 0)
    {
        skill_effect->is_fading = 1;
        skill_effect->fade_rate = 0.035714287f;
        this->skill_effect.object = 0;
    }

    BattleSequencer* skill_sequencer = this->skill_sequencer;

    if (skill_sequencer != 0 && skill_sequencer != 0)
    {
        g_battle->app->sequencers->schedule_release(skill_sequencer, 0);
        this->skill_sequencer = 0;
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}
