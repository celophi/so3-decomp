#include "overlays/3253-00/skills/roger.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/ally_plan.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/skills/cannon_shield.h"
#include "overlays/3253-00/skills/cannon_shield_object.h"
#include "overlays/3253-00/skills/heat_axe.h"
#include "overlays/3253-00/skills/heat_whip.h"
#include "overlays/3253-00/skills/last_ditch.h"
#include "overlays/3253-00/skills/piercing_claw.h"
#include "overlays/3253-00/skills/raging_helmet.h"
#include "overlays/3253-00/skills/star_fall.h"
#include "overlays/3253-00/skills/stream_attack.h"
#include "overlays/3253-00/skills/stream_attack_object.h"
#include "overlays/3253-00/skills/tri_funnel.h"
#include "overlays/3253-00/skills/turrell_mine.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

class Battle2B2050Object;
struct Battle2BF720Object2;
class BattleActor;
class BattleEffect;
class LibTransform;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

class Battle2C80E0Object5;
class Battle2C86F0Object3;
class Battle2C9920Object11;
class Battle2CA9D0Object4;
struct Battle3ADD30Object;
struct Battle3B5870Object;

extern u8 D_15B980[];
extern u8 D_3E2D78[];
extern u8 D_3E2D88[];
extern u8 D_3E2D98[];
extern u8 D_3E2DA0[];

u32 func_0010DA50();

float func_004E7600(void* object0, void* object1);

/** @brief Update the ability Roger is using, unless the player cancels it into another one. */
void BattleRogerActor::update_ability()
{
    if (can_cancel == 0 || !check_ability_cancel((Battle278710Object4*)this, 0))
    {
        switch (ability)
        {
        case 0x55:
            update_heat_axe_skill(this);
            return;
        case 0x56:
            update_turrell_mine_skill(this);
            return;
        case 0x57:
            update_heat_whip_skill(this);
            return;
        case 0x58:
            update_stream_attack_skill(this);
            return;
        case 0x59:
            update_piercing_claw_skill(this);
            return;
        case 90:
            update_last_ditch_skill(this);
            return;
        case 0x5B:
            update_raging_helmet_skill(this);
            return;
        case 0x5C:
            update_tri_funnel(this);
            return;
        case 0x5D:
            update_cannon_shield_skill(this);
            return;
        case 0x5E:
            update_star_fall_skill(this);
            break;
        }
    }
}

/**
 * @brief Make an actor spin when Roger's long heavy attack hits it from behind.
 * @param self Roger.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_roger_damage_dealt(BattleRogerActor* self, void* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored)
{
    if (self->action == 8 && is_ignored == 0)
    {
        if (hp_damage <= 0)
        {
            if (mp_damage > 0)
            {
                goto block_5;
            }
        }
        else
        {
        block_5:

            if (!battle_actor_is_down((BattleActor*)target) && !get_actor_disable_flags((BattleActor*)target) &&
                !(battle_get_angle_to((Battle3AD460Object*)target, (Battle3AD460Object2*)self) < 2.3561945f) &&
                !get_actor_disable_flags((BattleActor*)target) && g_battle->status->phase < 5)
            {
                spin_actor((BattleActor*)target, 5.0f, 0.6981317f);
            }
        }
    }

    record_failed_player_hit(self, (Battle286650Object*)target, unused, unused2, hp_damage, mp_damage, is_ignored);
}

/**
 * @brief Update the heavy attack from a distance: turn to the target and rush at it.
 * @param self Roger.
 */
void update_roger_long_heavy_attack(BattleRogerActor* self)
{
    FieldVec4A position;
    FieldVec4A target_position;
    FieldVec4A forward;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A zero;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 110.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)self + 0x1F0))) < 122.0f))
        {
            self->rush_timer = 8.0f;
            self->action_step++;
            return;
        }

        break;
    case 2:
        position = self->position;
        target_position = self->target->position;
        target_position.y = 0.0f;
        position.y = 0.0f;
        func_004E7600(&self->rotation, &forward);
        turn_direction_toward(&position, &target_position, (Battle3ADD30Object*)&forward, 0.08726646f, 0);
        clear_vector((LibVector4*)&angles);
        angles.w = 1.0f;
        func_004E9850(&angles, &forward, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        float speed = vector_distance(&position, &target_position);
        speed /= self->rush_timer;
        speed = ee_min(speed, 50.0f);
        vu0_scale_xyz(&velocity, &forward, speed);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        float timer = self->rush_timer - g_frame_ticks;
        self->rush_timer = timer;

        if (timer <= 0.0f)
        {
            self->action_step++;
            return;
        }

        break;
    case 3:
        clear_vector((LibVector4*)&zero);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&zero, 0, 1);
        self->action_step++;
        break;
    }
}

/**
 * @brief Update the close light attack and its heavy variant, which can follow each other as long as the buttons are pressed.
 * @param self Roger.
 * @return Nonzero if another action was started.
 */
s32 update_roger_light_chain(BattleRogerActor* self)
{
    BattleIndexedData records;

    if (self->action == 0)
    {
        u8 step = self->action_step;

        if (step == 0)
        {
            self->action_step = step + 1;
            BattleEffect* effect = new (283, D_3E2D18) BattleEffect;

            if (effect != 0)
            {
                FieldVec4A place = self->position;
                effect->position = place;
                effect->rotation = self->rotation;
                effect->target = self;
                effect->unk338 = self;
                static_cast<BattleEffectOwner&>(*effect).link_owner();
                bool has_failed = 1;
                set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)g_battle->app->characters->files[self->battle_slot]);

                if (effect->load((void*)battle_get_indexed_entry(&records, 0x1B), battle_get_indexed_entry(&records, 0x1C), 0, 0) & 0xFF)
                {
                    Battle243E90Object3* effects = get_effect_manager();
                    s32 slot = battle_add_effect(effects, effect, 1, 2);

                    if (slot >= 0)
                    {
                        effect->ends_itself = 1;
                        effect->waits_for_particles = 1;
                        effect->unk298 = 3;
                        effect->unk29c = 0;
                        effect->unk290 = 2;
                        has_failed = 0;
                        effect->unk294 = slot;
                        self->attack_effect.pool = 2;
                        self->attack_effect.slot = slot;
                        self->attack_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
                    }
                }

                if (has_failed)
                {
                    delete effect;
                    effect = 0;
                    FlushCache(0);
                }
            }

            self->attack_effect.object = effect;

            if (effect == 0)
            {
                battle_show_debug_text(new (321, D_3E2D18) BattleDebugText, D_3E2D30);
            }
        }
    }

    if (self->action_counter2 == 0 && self->action_counter3 == 0 && !(battle_get_part_frame(&self->part_set) < 20.0f))
    {
        if (self->player_controlled)
        {
            if (check_chain_input(self, (s32)0, (s32)0, (s32)1) != 0)
            {
                self->action_counter2 = 1;
            }
            else if (check_chain_input(self, (s32)10, (s32)0, (s32)2) != 0)
            {
                self->action_counter3 = 1;
            }
        }
        else
        {
            if (self->action_counter4 == 0)
            {
                if ((resident_next_random_word() & 0xFF) <= 0x7F)
                {
                    self->action_counter4 = 1;
                }
                else
                {
                    self->action_counter4 = 2;
                }
            }
            else if (self->action_counter4 == 1 && check_chain_input(self, (s32)0, (s32)0, (s32)1) != 0)
            {
                self->action_counter2 = 1;
            }
            else if (self->action_counter4 == 2 && check_chain_input(self, (s32)10, (s32)0, (s32)2) != 0)
            {
                self->action_counter3 = 1;
            }
        }
    }

    bool can_go_on = 0;

    if (self->action == 0)
    {
        if (battle_part_is_finished(&self->part_set))
        {
            self->attack_effect.object = 0;
            can_go_on = 1;
        }
    }
    else if (!(battle_get_part_frame(&self->part_set) < 80.0f) && !battle_actor_is_down(self->target) &&
             !is_out_of_battle((const BattleObjectB84*)self->target))
    {
        can_go_on = 1;
    }

    if (can_go_on && !battle_actor_is_down(self->target) && !is_out_of_battle((const BattleObjectB84*)self->target))
    {
        bool goes_on = 0;
        u8 next_action;

        if (self->action_counter2 != 0)
        {
            goes_on = 1;
            next_action = 0;
        }
        else if (self->action_counter3 != 0)
        {
            goes_on = 1;
            next_action = 10;
        }

        if (goes_on)
        {
            self->action_step = 0;
            self->action_counter2 = 0;
            self->action_counter3 = 0;
            self->action_counter4 = 0;
            self->action = next_action;

            if (func_0027F830((Battle277C90Object4*)self, (Battle277C90Object5*)self->target, next_action & 0xFF) != 0)
            {
                battle_actor_turn_to_actor(self, self->target, (float)0.1f);

                if ((u8)next_action == 10)
                {
                    func_00278300((BattleEffectBody*)self, (s32)1, (s32)0);
                }
                else
                {
                    func_00278300((BattleEffectBody*)self, (s32)0, (s32)0);
                }

                return 1;
            }
        }
    }

    return 0;
}

/** @brief Update the attack Roger is using, unless the player cancels it into an ability. */
void BattleRogerActor::update_attack()
{
    u8 action = this->action;

    if (0 <= action && action <= 5 && check_ability_cancel((Battle278710Object4*)this, 4) != 0)
    {
        can_cancel = 1;
        return;
    }

    switch (this->action)
    {
    case 0xC:
        update_dash_attack_loop(this, 10.0f, 12.0f);
        break;
    case 0xD:
        if (can_cancel != 0 && check_ability_cancel((Battle278710Object4*)this, 0))
        {
            return;
        }

        break;
    case 0:
    case 10:
        if (update_roger_light_chain(this) != 0)
        {
            return;
        }

        break;
    case 8:
        update_roger_long_heavy_attack(this);
        break;
    }

    this->BattlePlayerActor::update_attack();
}

/**
 * @brief Stop the running ability and the effect of the attack when Roger changes his state.
 * @param self Roger.
 * @param new_state State to enter.
 * @param previous_state State to leave.
 */
void change_roger_state(BattleRogerActor* self, u8 new_state, s32 previous_state)
{
    if (self->ability_active != 0)
    {
        s32 state = new_state & 0xFF;

        if ((u32)(state - 6) > 1 && state != 0x10)
        {
            if (self->cancel_buttons != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->ability)
            {
            case 0x55:
                stop_heat_axe(self);
                break;
            case 0x56:
                stop_turrell_mine(self);
                break;
            case 0x57:
                stop_heat_whip(self);
                break;
            case 0x58:
                stop_stream_attack(self);
                break;
            case 0x59:
                stop_piercing_claw(self);
                break;
            case 90:
                self->ability_active = 0;
                void* sequencer = self->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    self->sequencer = 0;
                }

                Battle2BF720Object2* effect = (Battle2BF720Object2*)self->ability_effect.object;

                if (effect != 0)
                {
                    bool is_loaded = self->ability_effect.is_registered();

                    if (is_loaded)
                    {
                        effect->unk3a9 = 1;
                        effect->unk360 = 0x3D124925;
                    }

                    self->ability_effect.object = 0;
                    self->ability_effect.pool = -1;
                    self->ability_effect.slot = -1;
                    self->ability_effect.serial = -1;
                }

                break;
            case 0x5B:
                stop_raging_helmet(self);
                break;
            case 0x5C:
                break;
            case 0x5D:
                stop_cannon_shield(self);
                break;
            default:
                self->ability_active = 0;
                void* last_sequencer = self->sequencer;

                if (last_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                    self->sequencer = 0;
                }

                break;
            }
        }
    }

    if ((previous_state & 0xFF) == 5)
    {
        self->attack_effect.release(0.035714287f);
    }

    update_player_on_state_change((Battle276C80Actor*)self, new_state, previous_state);
}

/** @brief Update Roger, drop his mines and count down the abilities that go on without him. */
void BattleRogerActor::update()
{
    if (flag546 != 0 && (this->BattlePlayerActor::update(), (g_battle->status->pause_flags & 0x13) == 0) && ability_active != 0)
    {
        switch (ability)
        {
        case 0x56:
            drop_turrell_mines(this);
            break;
        case 0x5C:
            float timer = unkcc0 + g_frame_ticks;
            unkcc0 = timer;

            if (!(timer < tri_funnel_duration))
            {
                ability_active = 0;
                unkcda = 0;
                return;
            }

            break;
        case 0x5E:
            float timer2 = unkcc0 + g_frame_ticks;
            unkcc0 = timer2;

            if (!(timer2 < 435.0f))
            {
                ability_active = 0;
                unkcda = 0;
            }

            break;
        }
    }
}

/** @brief Find the joints of the model and the two shapes of the axe. */
void BattleRogerActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    axe_shapes[0] = (void*)func_004A1120(model, (const char*)D_3E2D78);
    axe_shapes[1] = (void*)func_004A1120(model, (const char*)D_3E2D88);
}

struct Battle2C5B80Object2
{
    s32 unk00;
    u8 unk04[0x8];
};

struct Battle2C5B80Object
{
    s32 unk00;
    u8 unk04[0x2E9C];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    s32 unk2ef4;
    Battle2C5B80Object2 unk2ef8[10];
    s32 unk2f70;
    u8 unk2f74[0x8];
    s32 unk2f7c;
    u8 unk2f80[0x8];
    s32 unk2f88;
    u8 unk2f8c[0x8];
    s32 unk2f94;
    u8 unk2f98[0x8];
    s32 unk2fa0;
    u8 unk2fa4[0x3A];
    s8 unk2fe0;
    u8 unk2fbf_old[0x5];
};

/**
 * @brief Create Roger with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002CEB40(Battle2C5B80Object* self)
{
    func_002826F0((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_15B980;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;

    for (s32 i = 0; i < 10; i++)
    {
        self->unk2ef8[i].unk00 = 0;
    }

    self->unk2f70 = 0;
    self->unk2f7c = 0;
    self->unk2f88 = 0;
    self->unk2f94 = 0;
    self->unk2fa0 = 0;
    self->unk2ef0 = 0;
    self->unk2ef4 = 0;
    self->unk2fe0 = 0;
    return self;
}
