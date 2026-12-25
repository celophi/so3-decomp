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
#include "overlays/3454-00/interface/effect_manager.h"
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

struct Battle31ABB0Object;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle24FFF0Object;
struct Battle2603B0Object;
struct Battle270480Object4;
struct Battle319840Object14;
class Battle319840Object5;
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

struct Battle319840Timing
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
    u8 unk06[0x2];
};

struct Battle319840Object8
{
    u8 unk00[0x20];
    Battle319840Timing unk20[3];
    u8 unk38[0x1A];
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u8 unk58[0xC];
    u16 unk64;
};

class Battle319840Object5
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle319840Object10
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

struct Battle319840Object14
{
    u8 unk00[0x91];
    s8 unk91;

    void set_unk91(s8 value)
    {
    unk91 = value;
    }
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

void set_model_render_mode(Battle270480Object4* self, u8 value);

s32 func_00100AC0(u32 value0, s32 value1);

void* func_0024FFF0(Battle24FFF0Object* self);

/**
 * @brief Run Lightning Feather. When a hit counted, go on with True Judgment: vanish in a white fade, appear in front
 *        of the caught actor and strike.
 */
void BattleGabrielCelestaActor::update_skill_2()
{
    Battle319840Object10 fade_settings;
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
        this->skill_effect.object = (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E3010, (Battle27BD10Object4*)(void*)get_position(),
                                                                             (Battle27BD10Object5*)(void*)get_rotation(), (s32)model,
                                                                             (Battle27BD10Object6*)&this->skill_effect.slot, (float)0.0f);
        this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
            (BattleEnemyActor*)((void*)this), (Battle27BF90Object6*)((void*)D_3E3000), (s32)4, (Battle27BF90Object7*)((void*)&this->target->position),
            (Battle27BF90Object8*)((void*)0), (s32)0, (Battle27BF90Object9*)((void*)&this->attack.slot), (float)60.0f);

        if (battle_is_effect_loaded((Battle243D50Object*)((void*)(Battle319840Object14*)g_battle->app->effects), this->attack.pool, this->attack.slot,
                                    this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            start_effect_sequencer((BattleGeneralAttack*)((void*)attack),
                                   (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)&effect_records), (s32)0x2E), (s32)0);
            has_caught_actor = 0;
        }

        action_step++;
        action_counter2 = 0;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)this->action_data[this->action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < (float)(u32)timing->end_frame))
        {
            start_next_state();
            action_step = 100;
            action_counter2 = 1;
        }
        else if (has_caught_actor != 0)
        {
            if (!(battle_get_part_frame((BattlePartSet*)((void*)part_set.parts)) < (float)(u32)timing->end_frame - 90.0f))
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
        set_model_render_mode((Battle270480Object4*)this, (s32)2);

        if (battle_is_effect_loaded((Battle243D50Object*)((void*)(Battle319840Object14*)g_battle->app->effects), this->skill_effect.pool,
                                    this->skill_effect.slot, this->skill_effect.serial) == 0)
        {
            this->skill_effect.slot = -1;
            this->skill_effect.serial = -1;
            this->skill_effect.pool = -1;
            this->skill_effect.object = 0;
        }

        BattleEffect* skill_effect = this->skill_effect.object;

        if (is_other_object(skill_effect, 0) != 0)
        {
            skill_effect->is_fading = 1;
            skill_effect->fade_rate = 0.035714287f;
            this->skill_effect.object = 0;
        }

        Battle319840Object5* white_fade = (Battle319840Object5*)func_00100AC0(0x130, 0);

        if (white_fade != 0)
        {
            white_fade = (Battle319840Object5*)(s32)func_0024FFF0((Battle24FFF0Object*)((void*)white_fade));
        }

        Battle319840Object5* white_fade2 = white_fade;

        if (white_fade2 != 0)
        {
            fade_settings.unk00 = 2;
            fade_settings.unk10 = 10.0f;
            fade_settings.unk14 = 10.0f;
            fade_settings.unk04 = 0xE0F0F0;
            fade_settings.unk18 = 10.0f;
            fade_settings.unk1c = 10.0f;
            fade_settings.unk08 = 0x60E0F0F0;
            bool is_added = 0;
            fade_settings.unk20 = 0;
            fade_settings.unk0c = 0;

            if (set_up_screen_fade((Battle24FE90Object*)((void*)white_fade), &fade_settings, (s32)0xFFEE6B, (s32)3) != 0)
            {
                ((Battle319840Object14*)g_battle->app->effects)->set_unk91(1);
                s32 slot = battle_add_effect((Battle243E90Object3*)(void*)(Battle319840Object14*)g_battle->app->effects, white_fade2, (s32)0, (s32)2);

                if (slot >= 0)
                {
                    screen_fade_slot = slot;
                    screen_fade_pool = 2;
                    is_added = 1;
                }

                ((Battle319840Object14*)g_battle->app->effects)->unk91 = 0;
            }

            if (!is_added)
            {
                if (white_fade2 != 0)
                {
                    white_fade2->func_slot08(1);
                }

                white_fade2 = 0;
                func_00121FE0(0);
            }
        }

        screen_fade = (Battle31ABB0Object*)white_fade2;
        action_step++;
        action_timer = 0.0f;
        break;
    case 3:
        action_timer += D_1B6688;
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
            battle_actor_turn_to((BattleActor*)((void*)this), &direction, (float)0.0f);
            float radius = 400.0f + (this->radius + this->target->radius);
            vu0_begin_move_along_xyz(&direction, &destination, radius);
            vu0_store_scaled_vf1(&direction, &this->destination);
            BattleActor* target_actor = this->target;
            this->target = 0;

            if (find_reachable_place((BattleActor*)((void*)this), &destination, (s32)1) != 0)
            {
                position = destination;
                this->target = target_actor;
            }
            else
            {
                this->target = target_actor;
                max_reach = 20.0f;

                if (find_reachable_place((BattleActor*)((void*)this), &destination, (s32)1) != 0)
                {
                    float x = destination.x;
                    direction.x = x - position.x;
                    direction.y = destination.y - position.y;
                    direction.z = destination.z - position.z;
                    direction.w = destination.w;
                    direction.y = 0.0f;
                    func_004CF5E0(&direction);
                    battle_actor_turn_to((BattleActor*)((void*)this), &direction, (float)0.0f);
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
        action_timer += D_1B6688;
        color2 = this->scale;
        float timer2 = action_timer;

        if (!(timer2 < 20.0f))
        {
            set_model_render_mode((Battle270480Object4*)this, (s32)0);
            BattleState* battle = g_battle;
            color2.w = 1.0f;

            if (battle_is_effect_loaded((Battle243D50Object*)((void*)(Battle319840Object14*)battle->app->effects), this->attack.pool, this->attack.slot,
                                        this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack2 = this->attack.object;

            if (is_other_object(attack2, 0) != 0)
            {
                attack2->is_fading = 1;
                attack2->fade_rate = 0.035714287f;
            }

            set_motion(0xC4, 0.0f, 0, 0);
            u8 action = this->action;
            this->action = 20;
            this->attack.object = (BattleGeneralAttack*)(s32)battle_enemy_create_attack(
                (BattleEnemyActor*)((void*)this), (Battle27BF90Object6*)((void*)D_3E3020), (s32)4, (Battle27BF90Object7*)((void*)get_position()),
                (Battle27BF90Object8*)((void*)get_rotation()), (s32)0, (Battle27BF90Object9*)((void*)&this->attack.slot), (float)36.0f);
            this->action = action;

            if (battle_is_effect_loaded((Battle243D50Object*)((void*)(Battle319840Object14*)g_battle->app->effects), this->attack.pool, this->attack.slot,
                                        this->attack.serial) == 0)
            {
                this->attack.slot = -1;
                this->attack.serial = -1;
                this->attack.pool = -1;
                this->attack.object = 0;
            }

            BattleGeneralAttack* attack3 = this->attack.object;

            if (is_other_object(attack3, 0) != 0)
            {
                Battle319840Object8* action_data = (Battle319840Object8*)this->action_data[20];
                set_attack_windows_enabled((Battle3C8350Object*)((void*)attack3), (s32)0);
                attack3->window_count = 0;
                const Battle319840Timing* timing2 = &action_data->unk20[0];
                BattleGeneralAttack* attack4 = this->attack.object;
                add_attack_window((Battle3C8390Object2*)attack4, (s32)4, (float)(u32)timing2->unk02, (float)(u32)timing2->unk04);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)((void*)this->attack.object), (s32)0, (u32)action_data->unk52);
                const Battle319840Timing* timing3 = &action_data->unk20[1];
                BattleGeneralAttack* attack5 = this->attack.object;
                add_attack_window((Battle3C8390Object2*)attack5, (s32)4, (float)(u32)timing3->unk02, (float)(u32)timing3->unk04);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)((void*)this->attack.object), (s32)1, (u32)action_data->unk54);
                const Battle319840Timing* timing4 = &action_data->unk20[2];
                BattleGeneralAttack* attack6 = this->attack.object;
                add_attack_window((Battle3C8390Object2*)attack6, (s32)8, (float)(u32)timing4->unk02, (float)(u32)timing4->unk04);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)((void*)this->attack.object), (s32)2, (u32)action_data->unk56);
                BattleGeneralAttack* attack7 = this->attack.object;
                attack7->attack_kind = 1;
                attack7->attack_index = 20;
                BattleGeneralAttack* effect = this->attack.object;
                start_effect_sequencer((BattleGeneralAttack*)((void*)effect),
                                       (void*)battle_get_indexed_entry((BattleIndexedData*)((void*)&effect_records), (s32)0x2F), (s32)0);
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
        if ((battle_part_is_finished((BattlePartSet*)((void*)part_set.parts)) & 0xFF) == 1)
        {
            start_next_state();
            action_step++;
        }

        break;
    }

    if (action_step != 100)
    {
        if (action_counter2 == 0 && (battle_part_is_finished((BattlePartSet*)((void*)part_set.parts)) & 0xFF) == 1)
        {
            set_motion(0, 0.0f, 1, 0);
            action_counter2++;
        }

        test_attack_hits((Battle2916B0Object4*)this);
    }
}

struct Battle31A2F0Object5
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x19C];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x146];
    float unk6b8;
    u8 unk6bc[0x53C];
    BattleActionData* unkbf8[50];
    u8 unkcc0[8916];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    BattleGeneralAttack* unk2fa0;
    u8 unk2fa4[0x20];
    s32 unk2fc4[3];
    s32 unk2fd0[3];
    s32 unk2fdc;
};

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
static inline s32 create_effect(Battle31A2F0Object5* self, const void* name, s32 kind, float x, float y, float z, s32 model, s32* slot, float time)
{
    FieldVec4A position(x, y, z, 1.0f);
    return (s32)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)name, kind, (Battle27BF90Object7*)&position, 0, model,
                                           (Battle27BF90Object9*)slot, time);
}

/** @brief Run Dragons: hold the motion while the dragons fly and play their sounds. He cannot be hit meanwhile. */
void BattleGabrielCelestaActor::update_skill_1()
{
    Battle31A2F0Object5* self = (Battle31A2F0Object5*)this;

    if (g_battle->status->phase >= 5)
    {
        void* skill_sequencer = (void*)self->unk2fdc;

        if (skill_sequencer != 0 && skill_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, skill_sequencer, 0);
            self->unk2fdc = 0;
        }

        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2fdc = (s32)start_actor_sequencer((BattleEnemyActor*)self, (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 0x2C));
        self->unk570++;
        self->unk571 = 0;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 155.0f))
        {
            self->unk2fa0 = (BattleGeneralAttack*)create_effect(self, D_3E2FD0, 4, -34.265f, -25.0f, 1155.0f, self->unk50, &self->unk2f94, 30.0f);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            BattleGeneralAttack* attack = self->unk2fa0;

            if (is_other_object(attack, 0) != 0)
            {
                BattleActionData* action_data = self->unkbf8[self->unk561];
                BattleActionTiming* timing = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                add_attack_window((Battle3C8390Object2*)attack, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)self->unk2fa0, 1, action_data->unk54);
                loop_motion_section((BattleActor*)self, 0x3E7, 3, 3, 0);
                BattleGeneralAttack* effect = self->unk2fa0;
                start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)effect,
                                       (void*)battle_get_indexed_entry((BattleIndexedData*)self->unkcc0, 0x2D), 0);

                for (s32 index = 0; index < 3; index++)
                {
                    D_3DDADE[0] = index + 0x30;
                    D_3DDADC[0] = 0x41;
                    self->unk2fc4[index] = func_00473390(self->unk2fa0->model, D_3DDAD0);
                    D_3DDADC[0] = 0x42;
                    self->unk2fd0[index] = func_00473390(self->unk2fa0->model, D_3DDAD0);
                }

                self->unk570++;
            }
            else
            {
                self->unk570 = 100;
            }
        }

        break;
    case 2:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        BattleGeneralAttack* attack2 = self->unk2fa0;

        if (is_other_object(attack2, 0) != 0)
        {
            if ((battle_part_is_finished((BattlePartSet*)attack2->part_set.parts) & 0xFF) == 1)
            {
                loop_motion_section((BattleActor*)self, 0, 3, 3, 0);
                self->unk570++;
            }
            else if (!(battle_get_part_frame((BattlePartSet*)self->unk2fa0->part_set.parts) < D_3E2FE0[self->unk571]))
            {
                resident_sound_play_at(g_sound, 0x1EB, (ResidentSoundEmitter*)self->unk2fc4[0], 0, 0, 40, 0);
                resident_sound_play_at(g_sound, 0x1EB, (ResidentSoundEmitter*)self->unk2fc4[1], 0, 0, 40, 0);
                resident_sound_play_at(g_sound, 0x1EB, (ResidentSoundEmitter*)self->unk2fc4[2], 0, 0, 40, 0);
                self->unk571++;
            }
        }
        else
        {
            loop_motion_section((BattleActor*)self, 0, 3, 3, 0);
            self->unk570++;
        }

        break;
    }

    if (self->unk570 == 2 && self->unk6b8 < 10.0f)
    {
        self->unk6b8 = 10.0f;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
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
        store_model_direction(this);
        this->attack.object =
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2FC0, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 65535.0f);

        void* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            BattleActionData* action_data = this->action_data[action];
            BattleActionTiming* timing = &action_data->timings[1];
            s32 start_frame = timing->start_frame;
            float start_time = (float)(u32)start_frame;
            s32 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;
            add_attack_window((Battle3C8390Object2*)attack, 8, start_time, end_time);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            void* attack2 = this->attack.object;
            start_effect_sequencer((BattleGeneralAttack*)(Battle3B3060Object3*)attack2, (void*)battle_get_indexed_entry(&effect_records, 0x2B), 0);
        }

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
            (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)settings, 4, (Battle27BF90Object7*)&position,
                                                             (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, duration);

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->attack.pool, this->attack.slot, this->attack.serial) == 0)
        {
            this->attack.slot = -1;
            this->attack.serial = -1;
            this->attack.pool = -1;
            this->attack.object = 0;
        }

        BattleGeneralAttack* attack = this->attack.object;

        if (is_other_object(attack, 0) != 0)
        {
            if (action == 6)
            {
                attack->shape_follows_node = 1;
                attack->shape_node = (void*)func_00473390(attack->model, D_3E3A50);
                BattleActionData* action_data = this->action_data[action];
                BattleActionTiming* range = (BattleActionTiming*)&action_data->timings[1].shape_mask;
                add_attack_window((Battle3C8390Object2*)this->attack.object, 4, (float)(u32)range->start_frame, (float)(u32)range->end_frame);
                set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)this->attack.object, 1, action_data->unk54);
            }

            BattleGeneralAttack* attack2 = this->attack.object;
            start_effect_sequencer(attack2, (void*)battle_get_indexed_entry(&effect_records, id), 0);
        }

        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

struct Battle31ABB0ObjectBits126
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle31ABB0Object
{
    u8 unk00[0x126];
    union
    {
    u8 unk126;
    Battle31ABB0ObjectBits126 unk126_bits;
    };
};

/** @brief Update him once per frame and remove the white fade when it is over. */
void BattleGabrielCelestaActor::update()
{
    if (unk544_bits.is_countered)
    {
        BattleState* battle = g_battle;
        Battle31ABB0Object* screen_fade = this->screen_fade;

        if (screen_fade != 0 && screen_fade->unk126_bits.bit2 != 0)
        {
            battle_remove_effect((Battle2440D0Object3*)battle->app->effects, screen_fade_pool, screen_fade_slot);
            this->screen_fade = 0;
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

void set_model_render_mode(Battle270480Object4* self, u8 value);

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
        set_model_render_mode((Battle270480Object4*)this, 0);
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

    void* skill_sequencer = (void*)this->skill_sequencer;

    if (skill_sequencer != 0 && skill_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, skill_sequencer, 0);
        this->skill_sequencer = 0;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}
